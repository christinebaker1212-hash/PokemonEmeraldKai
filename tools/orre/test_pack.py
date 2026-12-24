#!/usr/bin/env python3
"""ORRE's packs against the disc they came from: every map's triangles (positions, uvs, lit colours) and every texture
read back from orre3d.pak equal what tools/orre/hsd.py reads from the unpacked disc, and every file of orre_data.pak
is the disc's own bytes.

  python3 -I tools/orre/test_pack.py UNPACKED_DIR ORRE_DIR
"""
import hashlib
import multiprocessing
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hsd  # noqa: E402
import pak  # noqa: E402
import build_pack  # noqa: E402
import grid  # noqa: E402


P3 = None


def one(job):
    """One .map: [what's wrong], {pack texture: True checked}"""
    global P3
    path, fn, out, doors = job
    if P3 is None:
        P3 = pak.Pack3D(os.path.join(out, "orre3d.pak"))
    bad, textures = [], set()
    f = hsd.HsdFile(open(path, "rb").read())
    sets, got = hsd.model_sets(f), P3.map(fn[:-4])
    if len(got) != len(sets):
        return ["sets " + fn], textures
    ms = f.ptr_list(f.u32(f.roots["scene_data"])) if "scene_data" in f.roots else []
    for si, (s, (kind, g)) in enumerate(zip(sets, got)):
        if si < len(ms) and f.u32(ms[si]):   # (a colour that moves is kept apart, its mesh's own white)
            build_pack.mat_anims(f, f.u32(ms[si]), f.u32(ms[si] + 8), s, si in doors)
        if len(s) != len(g):
            bad.append("meshes " + fn)
            continue
        lights = build_pack.scene_lights(f) if kind != 2 else None
        for i, (a, b) in enumerate(zip(s, g)):
            build_pack.light_mesh(a, lights)   # (the pack's colours are lit as it's built)
            if not (np.array_equal(a.pos, b.pos) and np.array_equal(a.uv, b.uv)):
                bad.append("mesh %s %d" % (fn, i))
            elif b.tex >= 0 and not np.array_equal(a.col, b.col):   # (a dark screen has its own colour)
                bad.append("colours %s %d" % (fn, i))
            if a.tex >= 0 and b.tex >= 0 and b.tex not in textures:
                textures.add(b.tex)
                if not np.array_equal(f.images[a.tex], P3.image(b.tex)):
                    bad.append("texture %s %d" % (fn, a.tex))
    return bad, textures


def main(src, out):
    p3 = pak.Pack3D(os.path.join(out, "orre3d.pak"))
    pd = pak.PackData(os.path.join(out, "orre_data.pak"))
    bad = 0
    seen, jobs = set(), []
    import maps as orre_maps
    rooms = orre_maps.load(src)
    doors = {m["file"] + ".map": {d[6] & 0xFFF for d in m["doors"] if d[6]} for m in rooms}
    textures_checked = set()
    for arc in sorted(os.listdir(src)):
        for fn in sorted(os.listdir(os.path.join(src, arc))):
            path = os.path.join(src, arc, fn)
            if build_pack.is_data(arc, fn):
                if hashlib.sha1(pd.read("%s/%s" % (arc, fn))).digest() != hashlib.sha1(open(path, "rb").read()).digest():
                    print("FAIL data", arc, fn)
                    bad += 1
            if fn.endswith(".map") and fn not in seen:
                seen.add(fn)
                jobs.append((path, fn, out, doors.get(fn, ())))
    with multiprocessing.Pool() as pool:
        for wrong, tex in pool.imap_unordered(one, jobs):
            textures_checked |= tex
            for w in wrong:
                print("FAIL", w)
            bad += len(wrong)
    # the grids of the maps in the game, as grid.py makes them
    for m in rooms:
        g = orre_maps.build_grid(src, m)
        p3.map(m["file"])
        got = p3.grid
        if got is None or got["w"] != g["w"] or got["h"] != g["h"] or not np.array_equal(got["cells"]["f"] & 1, g["walk"].astype(np.uint8)):
            print("FAIL grid", m["file"])
            bad += 1
    print("%d maps, %d textures, %d data files checked: %s" % (len(seen), len(textures_checked), len(pd.files),
                                                              "OK" if not bad else "%d FAILED" % bad))
    return 1 if bad else 0


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    sys.exit(main(sys.argv[1], sys.argv[2]))
