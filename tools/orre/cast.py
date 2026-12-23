#!/usr/bin/env python3
"""What Colosseum's scripts and scenes move themselves (src/orre/o3d_cast.inc.c), baked as the pack is built
(build_pack.py):

  - a room's own pieces its scripts move, hide or show (std114-117, the lifts' floorEventCtrlElevator, the opening's):
    OBJECT_SETS, the room's model sets by number with every animation, not only the first one played in a loop;
  - models that move: MODELS, "@<model>" entries of orre3d.pak (the UFO, EVICE's helicopter, HO-OH, the opening's bike,
    UMBREON and SKARMORY, the truck), stiff ones by their joints, skinned ones by their vertices;
  - the paths actors ride (std070 to a model with nothing to see: the opening's cast, the arrival by bike, HO-OH's
    flight): "path/<resource id>.bin" of orre_data.pak.

A set's record (after the animations a room plays by itself: build_pack.py anim_bytes), all little-endian:
    u32 set, first mesh, meshes; u32 kind (1 stiff, 2 skinned); u32 joints; u32 parts, the parts' numbers;
    u32 vertices (kind 2: of every mesh, each as its record lists them); u32 animations;
    kind 1: s32 a joint for each mesh (-1: it never moves);
    each animation: u32 frames, u32 samples; the parts' places (f32 3x4, samples x parts); then
    kind 1: the joints' moves from their rest (f32 3x4, samples x joints; all 0: hidden);
    kind 2: the vertices (s16 x3, in 1/64 of a unit, samples x vertices).
A path: u32 frames, samples, joints; f32 3x4 (samples x joints). Frames are Colosseum's: 30 a second."""
import glob
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import hsd  # noqa: E402
import hsd_anim  # noqa: E402

# {room: {model set: the joints ("parts") something rides on}}: the scripts' own ids (resource 0xRRRR10NN: set NN of
# room file RRRR) and Colosseum's elevators (its door table's type 2: part number at + 8)
OBJECT_SETS = {
    "M1_gym_1F": {0: [0]}, "M4_subway_B2_1": {2: [1]}, "D4_tower_2F": {2: [1], 3: [1]},
    "D4_casino_colo": {0: [3], 1: [3]},
    "D1_garage_B2_2_ev_1": {1: [12]}, "D1_garage_B2_2_ev_2": {1: [12]},
    "M4_subway_B3_ev_1": {1: [12]}, "M4_subway_B3_ev_2": {1: [12]},
    "D1_garage_B2_2": {2: []}, "D4_dome_9": {1: [], 2: [], 3: [], 4: [], 8: []}, "M1_houseA_1F": {0: []},
    "M2_out": {9: []}, "M2_windmill_1F": {0: [], 1: [], 2: [], 3: [], 4: []},
    "D4_out": {1: []}, "D4_out_2": {0: []}, "S1_out": {0: []}, "S2_building_1F_2": {6: []},
    "S2_out_1": {0: []}, "S2_out_3": {0: [], 4: []},
}
OBJECT_SETS.update({"D2_rest_%d" % i: {3: []} for i in range(1, 10)})

# {model: (its animations (None: all of them), the parts something rides on)}
MODELS = {"ufo1": (None, [1]), "heli_a1": ([0], []), "houou": ([0], []), "truck_b1": ([0, 1, 2], [1]),
          "bike_c1": (None, [1]), "blacky_c1": ([0, 1, 2], []), "airmd": ([6], []), "scene_ending_seinaru": ([0], [4])}
# a model made of another without some of its meshes (the arrival's bike, its scripts' bike_pokemon: Colosseum's hero
# rides that one with both their POKeMON; the player's own look rides the opening's, nobody in its sidecar)
PARTS_OF = {"bike_ride": ("bike_c1", [9], [1], range(16, 24))}
SAMPLE = 3          # a skinned model's vertices every so many frames (the game draws the ones between)
STIFF_MAX = 600     # samples of a stiff set's animation at the most

J_NODE, J_BRANCH = 11, 12   # HSD's tracks: the joint's own meshes shown or not, and its children's


def tracks(f, j, a, out):
    """{joint: ({track type: its keys}, its length)}: hsd_anim.anim_tree with every kind of track"""
    first = True
    while a and (j or first):
        first = False
        ao, t = f.u32(a + 8), {}
        if ao:
            fo = f.u32(ao + 8)
            while fo:
                typ, keys = hsd_anim.decode_fobj(f, fo)
                t[typ] = keys
                fo = f.u32(fo)
            out[j] = (t, f.f32(ao + 4))
        jc, ac = f.u32(j + 8), f.u32(a)
        if jc and ac:
            tracks(f, jc, ac, out)
        j, a = f.u32(j + 0xC), f.u32(a + 4)
    return out


def joints_of(f, root):
    """The model's joints in order, parents first: a part's number is its place here (GSmodelGetPart)"""
    return [root] + hsd_anim.subtree(f, root, [])


def worlds(f, root, pose, frame):
    out = {}

    def walk(j, parent):
        out[j] = parent @ hsd_anim.posed_srt(f, j, pose, frame)
        if f.u32(j + 4) & hsd.JOBJ_INSTANCE:
            return
        c = f.u32(j + 8)
        while c:
            walk(c, out[j])
            c = f.u32(c + 0x0C)
    walk(root, np.eye(4))
    return out


def shown(f, root, trk, frame):
    """{joint: its meshes are drawn} at FRAME"""
    out = {}

    def walk(j, up):
        t = trk.get(j, ({}, 0))[0]
        on = up
        if J_BRANCH in t:
            on = on and (hsd_anim.sample(t[J_BRANCH], frame) or 0) >= 0.5
        own = on
        if J_NODE in t:
            own = own and (hsd_anim.sample(t[J_NODE], frame) or 0) >= 0.5
        out[j] = own
        if f.u32(j + 4) & hsd.JOBJ_INSTANCE:
            return
        c = f.u32(j + 8)
        while c:
            walk(c, on)
            c = f.u32(c + 0x0C)
    walk(root, True)
    return out


def rows(m):
    return np.asarray(m[:3, :], dtype="<f4")


def record(f, root, aj, meshes, number, first, parts, which=None, drop=()):
    """The set's record (see above): MESHES as the pack holds them"""
    joints = joints_of(f, root)
    lst = f.ptr_list(aj) if aj else []
    if which is not None:
        lst = [lst[i] if i in which else None for i in range(max(which) + 1)]
    skinned = any((m.flags & hsd.POBJ_TYPE_MASK) == hsd.POBJ_ENVELOPE for m in meshes)
    rest = worlds(f, root, None, 0)
    part_j = [joints[p] for p in parts]
    used = [] if skinned else sorted({joints.index(m.joint) for m in meshes if m.joint in joints})
    order, nverts = [], 0
    if skinned:
        for m in meshes:   # (mesh_bytes keeps one of each vertex: which corner of the mesh each is)
            order.append(m.pack_first)
            nverts += len(m.pack_first)
    body = [struct.pack("<IIIII", number, first, len(meshes), 2 if skinned else 1, len(used)),
            struct.pack("<I%dI" % len(parts), len(parts), *parts), struct.pack("<II", nverts, len(lst))]
    if not skinned:
        body.append(struct.pack("<%di" % len(meshes),
                                *[used.index(joints.index(m.joint)) if m.joint in joints else -1 for m in meshes]))
    inv = {j: np.linalg.inv(rest[j]) if abs(np.linalg.det(rest[j])) > 1e-9 else np.eye(4) for j in rest}
    for a in lst:
        if a is None:
            body.append(struct.pack("<II", 0, 0))
            continue
        pose, trk = hsd_anim.anim_tree(f, root, a, {}), tracks(f, root, a, {})
        end = max([e for _, e in trk.values()] or [0.0])
        period = max(1, int(round(end)))
        n = 1 if not trk else period // SAMPLE + 1 if skinned else min(period, STIFF_MAX - 1) + 1
        at = [k * period / max(1, n - 1) for k in range(n)]
        body.append(struct.pack("<II", period, n))
        ws = [worlds(f, root, pose, t) for t in at]
        for w in ws:
            for j in part_j:
                body.append(rows(w[j]).tobytes())
        if skinned:
            for t in at:
                posed = [m for i, m in enumerate(hsd_anim.load_posed(f, root, pose, t)) if i not in drop]
                if [len(m.pos) for m in posed] != [len(m.pos) for m in meshes]:
                    raise SystemExit("cast.py: a posed model's meshes changed")
                for m, o in zip(posed, order):
                    body.append(np.clip(np.round(m.pos[o] * 64), -32768, 32767).astype("<i2").tobytes())
        else:
            for t, w in zip(at, ws):
                on = shown(f, root, trk, t)
                for k in used:
                    j = joints[k]
                    body.append(rows(w[j] @ inv[j]).tobytes() if on[j] else bytes(48))
    return b"".join(body)


def path(f, ms):
    root, aj = f.u32(ms), f.u32(ms + 4)
    lst = f.ptr_list(aj) if aj else []
    joints = joints_of(f, root)[:4]
    pose = hsd_anim.anim_tree(f, root, lst[0], {}) if lst else {}
    end = max([e for _, e in pose.values()] or [0.0])
    period = max(1, int(round(end)))
    n = period + 1 if pose else 1
    out = [struct.pack("<III", period, n, len(joints))]
    for k in range(n):
        w = worlds(f, root, pose, k)
        out += [rows(w[j]).tobytes() for j in joints]
    return b"".join(out)


PATH_FILES = ("opening_characters_*.dat", "s1_out_chara_*.dat", "ending_houou_0*.dat")


def paths(src):
    """[(name, bytes)]: every path, by the ids the game calls them by (a file's own, and each of its sets' as a room's)"""
    out = {}
    ids = {}
    for p in glob.glob(os.path.join(src, "*", "_ids.txt")):
        for line in open(p):
            q = line.split()
            if len(q) >= 2:
                ids[q[1]] = int(q[0], 16)
    for pat in PATH_FILES:
        for p in sorted(glob.glob(os.path.join(src, "*", pat))):
            stem = os.path.basename(p)
            if stem not in ids:
                print("note: no resource id for the path %s" % stem)
                continue
            f = hsd.HsdFile(open(p, "rb").read(), decode_textures=False)
            rid = ids[stem]
            for k, ms in enumerate(f.ptr_list(f.u32(f.roots["scene_data"]))):
                d = path(f, ms)   # (a joint at offset 0 is a real one: the first of the file's data)
                out["path/%08x.bin" % ((rid & 0xFFFF0000) | 0x1000 | k)] = d
                if k == 0:
                    out["path/%08x.bin" % rid] = d
    return sorted(out.items())


if __name__ == "__main__":
    for name_, data_ in paths(sys.argv[1]):
        per, n_, nj = struct.unpack_from("<III", data_)
        print(name_, per, n_, nj)
