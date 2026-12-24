#!/usr/bin/env python3
"""ORRE's packs, ripped from Pokemon Colosseum's disc (unpacked by tools/orre/fsys.py), so the game needs no disc:

  orre/orre3d.pak    every map's model (all 174): meshes and textures for the 3D engine
  orre/orre_data.pak the rest the conversions read, as the game's own bytes: text (.msg), collision (.col), scripts
                     (.scd), floor data (.flr), camera shots (.cam), the map modules' tables (.rel), the character
                     and object models (.dat, HSD: for their sprites), and the music and sounds: the songs (.snd),
                     the MusyX projects (common/snd_*_proj / _pool / _sdir.bin) and their samples (sound/*.samp,
                     the disc's files/sound/, copied in by make_pack.sh), the world map's textures, index/ids.txt
                     (every member's resource id and file) and dol/menu_items.bin, dol/menu_sprites.bin,
                     dol/wm_desc_order.bin (main.dol's menu tables, as they are: copied in as sys/main.dol by make_pack.sh)

    python3 -I tools/orre/build_pack.py UNPACKED_DIR OUT_DIR

orre3d.pak (little endian): "ORZ3" u32 version, u32 textures, u32 maps, then
  textures: each u8 GX format, u8 TLUT format, u16 w, u16 h, u16 TLUT entries, u32 offset, u32 bytes (from the
            data start: the texels in the disc's own GX encoding, then the TLUT; src decodes them as tools/orre/gxtex.py)
  maps:     each char name[32] (the map file's), u32 offset, u32 deflated bytes, u32 bytes; the body zlib'd:
            u32 sets; each: u8 kind (0 the place, 2 the sky), u8 pad x3, u32 meshes; each mesh:
              s32 texture (-1 none), u32 render mode (HSD MObj), u8 flags (1 see-through, 2 cull back, 4 cull front,
              8 vertex colours, 16 / 32 / 48 added by its alpha / added as it is / taken away, 64 its texture's alpha unused,
              128 added and what's behind it times it), u8 wrap S, T (0 clamp, 1 repeat, 2 mirror), u8 pad, f32 uv scale S, T,
              u8 diffuse r g b a, f32 alpha, u32 vertices, u32 indices;
              vertices: f32 x y z, f32 u v, u8 r g b a, s8 nx ny nz, u8 pad (28 bytes); indices u16, or u32 past 65535
              vertices (triangles; Colosseum's units, Y up)
            (version 2) u32 grid (0: none; 1: the map is in the game, tools/orre/maps.py): u16 w, h (tiles, whole
              blocks of 32), f32 tile (Colosseum units a tile), x0, z0 (the grid's corner); then per tile (row by row):
              u8 flags (1 walkable, 2 a trigger), s8 the trigger's collision id (the game's event id: -1 none), u8 heights (0-3),
              u8 the tile's behavior (the field engine's: 0 plain, 0x60 a warp stepped on: tools/orre/maps.py warps),
              (2 too: the grid of every field room, all 121)
              f32 heights x3 (the ground's, lowest first; Colosseum units) (tools/orre/grid.py)
            then what moves (anim_bytes, after the grid, so a game from before reads none of it): u32 count; each
              u32 mesh (its record's place among the map's meshes, every set's in order), u8 kind (1 the texture
              slides: f32 du dv a sample, its coordinates' own; 2 the mesh moves with its joint: f32 x12 a sample, a
              3x4 matrix's rows from its rest place, Colosseum units), 3 pad, u32 period (frames, 60 a second, looped),
              u32 samples (at most ANIM_MAX, spread over the period), the samples (kinds 3 to 5: anim_bytes)
            then what the rooms' scripts move (tools/orre/cast.py), and the textures over the meshes' own (layer_bytes),
              each u32 how many, then each
  then the data: textures one after another.
orre_data.pak: "ORDT" u32 version, u32 files, each char name[48] ("<archive>/<member>.<type>"), u32 offset, u32 bytes,
  u32 deflated bytes (0: stored); offsets from the data start (files that are the same share one copy).
"""
import hashlib
import multiprocessing
import os
import struct
import sys
import zlib
from multiprocessing.pool import ThreadPool

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hsd  # noqa: E402
import grid  # noqa: E402
import maps as orre_maps  # noqa: E402
import hsd_anim  # noqa: E402
import hsd_cam  # noqa: E402

VERSION = 2
DATA_TYPES = ("msg", "col", "scd", "flr", "cam", "rel", "dat", "snd", "samp")


TEX_ARCHIVES = ("world_map",)   # archives whose textures (.tex) are kept: the screens ORRE draws from them


def prop_models():
    """The props' models (src/data/orre_props.h, tools/orre/gen_people.py), each once"""
    import re
    p = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), "src", "data",
                     "orre_props.h")
    return sorted(set(re.findall(r'\{\d+, "([^"]+)"\}', open(p).read()))) if os.path.exists(p) else []


# The treasures' models (src/orre/orre_treasure.c), posed: the red chest shut, its lid going up and open; the sparkle of
# an item on the ground (its 42 frames, six apart); EIN's FILE: "*<model>@<n>", (animation, frame) each
POSES = {"t_box_00": [(0, 0), (1, 3), (1, 6), (2, 0)], "kirari": [(0, 6 * i) for i in range(7)], "bbook": [(0, 0)]}


def is_data(arc, fn):
    """A file orre_data.pak keeps: the types above, the sound projects (common's snd_*_proj / _pool / _sdir), and the
    textures of TEX_ARCHIVES."""
    ext = fn.rsplit(".", 1)[-1]
    return (ext in DATA_TYPES or (ext == "bin" and fn.startswith("snd_"))
            or (ext == "tex" and arc in TEX_ARCHIVES))


# main.dol's menu tables (the Colosseum decomp: src/game/menu/menu_bios_range_8005D7F8.c): (address, record size,
# the address of their count): every menu's items (position, size, two sprites, the next item) and sprites (a
# rectangle on a texture, by its resource id); a count under 0x80000000 is the count itself: the world map's order of
# its places' descriptions (lbl_802E4F58: src/game/gs_title.c wmapDrawInfo)
DOL_TABLES = {"menu_items": (0x802EF0A8, 0x1C, 0x80478968), "menu_sprites": (0x802E7CE8, 0x18, 0x80478908),
              "wm_desc_order": (0x802E4F58, 1, 9)}


def dol_tables(path):
    d = open(path, "rb").read()
    offs, addrs, sizes = (struct.unpack_from(">18I", d, o) for o in (0, 0x48, 0x90))

    def at(a):
        for o, ad, sz in zip(offs, addrs, sizes):
            if ad <= a < ad + sz:
                return o + a - ad
        raise KeyError(hex(a))
    out = {}
    for name, (addr, size, count) in DOL_TABLES.items():
        n = count if count < 0x80000000 else struct.unpack_from(">I", d, at(count))[0]
        out[name] = d[at(addr):at(addr) + n * size]
    return out


def scene_lights(f):
    """A map's lights, Colosseum's own (scene_data's third list: HSD LObjDescs): (ambient rgb 0..1, [(kind, xyz, rgb)]),
    kind 1 an infinite light (xyz the way to it), 2 a point light (xyz its place). Hidden ones and spots are left out."""
    sd = f.roots.get("scene_data")
    amb, lights = np.zeros(3), []
    if sd is None or not f.u32(sd + 8):
        return None
    for l in f.ptr_list(f.u32(sd + 8)):
        ld = f.u32(l)
        if not ld:
            continue
        flags = f.u16(ld + 8)
        col = np.array(list(f.raw(ld + 12, 3)), dtype=np.float64) / 255.0
        kind = flags & 3
        if flags & 0x20 or not flags & 4:   # (LOBJ_HIDDEN; not a diffuse light)
            continue
        if kind == 0:
            amb += col
            continue
        pos = f.u32(ld + 16)
        if not pos or kind == 3:
            continue
        p = np.array([f.f32(pos + 4 + 4 * i) for i in range(3)])
        if kind == 1:
            n = np.linalg.norm(p)
            if n < 1e-6:
                continue
            p = p / n
        lights.append((kind, p, col))
    return amb, lights


DEFAULT_LIGHTS = (np.array([0.45, 0.45, 0.45]),
                  [(1, np.array([-0.53, 0.72, 0.45]), np.array([1.0, 1.0, 1.0])),
                   (1, np.array([0.5, 0.3, -0.8]), np.array([0.35, 0.35, 0.35]))])   # (a model with no room: props)


def light_mesh(m, lights):
    """The vertex colours the engine draws a mesh with, 255 full strength, by HSD's own rules (mobj.c MObjMakeTExp,
    state.c HSD_SetupChannelMode): the material's colour, the vertices' or both (the render mode's bits 0-1; its alpha
    bits 13-14 the same way), the material's left out where the texture takes its place, and for a mesh its material
    asks light for (RENDER_DIFFUSE; the user, 2026-11-11: "keep Platinum's style, but add in Colosseum's lighting")
    the room's lights as GX works them out: the material's ambient under the ambient light plus every light's colour by
    how far the surface faces it. The material's alpha stays its own (mesh_bytes writes it)."""
    mat = m.material = dict(m.material or {})
    rm = mat.get("rendermode", 0)
    if not len(m.pos):
        return
    how, clear = rm & 3 or 1, rm >> 13 & 3 or rm & 3 or 1
    diffuse = np.array(mat.get("diffuse", (255,) * 4)[:3], dtype=np.float64) / 255.0
    vertex = m.col[:, :3].astype(np.float64) / 255.0 if m.has_clr else np.tile(diffuse, (len(m.pos), 1))
    lit = bool(rm & 4) and lights is not None
    if mat.get("replaces"):
        base = vertex if lit and how & 2 and m.has_clr else np.ones((len(m.pos), 3))   # (only the light on the texture)
    elif how == 1 or not m.has_clr:
        base = np.tile(diffuse, (len(m.pos), 1))
    else:
        base = vertex * diffuse if how == 3 else vertex
    if lit:
        amb, ls = lights
        n = m.nrm.astype(np.float64)
        ln = np.linalg.norm(n, axis=1, keepdims=True)
        n = np.where(ln > 1e-6, n / np.maximum(ln, 1e-6), np.array([[0.0, 1.0, 0.0]]))
        mamb = np.array(mat.get("ambient", (128, 128, 128, 255))[:3], dtype=np.float64) / 255.0
        total = np.tile(amb * mamb, (len(n), 1))
        for kind, p, col in ls:
            if kind == 1:
                d = np.clip(n @ p, 0.0, 1.0)[:, None]
            else:
                to = p[None, :] - m.pos.astype(np.float64)
                tl = np.linalg.norm(to, axis=1, keepdims=True)
                d = np.clip(np.sum(n * to / np.maximum(tl, 1e-6), axis=1), 0.0, 1.0)[:, None]
            total += d * col[None, :]
        base = base * np.clip(total, 0.0, 1.0)
    alpha = m.col[:, 3] if clear & 2 and m.has_clr else np.full(len(m.pos), 255, dtype=np.uint8)
    if clear == 2:
        mat["alpha"] = 1.0
    m.col = np.concatenate([np.clip(np.round(base * 255.0), 0, 255), alpha[:, None]], axis=1).astype(np.uint8)
    m.has_clr = True


def blending(mat):
    """How the mesh goes onto the picture (state.c HSD_SetupPEMode: the material's PEDesc: type, source and destination
    factor; with none, RENDER_XLU by its alpha): None whole, 0 by its alpha, 1 its light added by its alpha, 2 added as
    it is, 3 taken away, 10 added and what's behind it times it (src/orre/o3d.c OMesh.glow)"""
    pe = mat.get("pe")
    if not pe:
        return 0 if mat.get("rendermode", 0) & 0x40000000 else None
    kind = tuple(pe[4:7])
    if kind[0] == 0 or kind == (1, 1, 0):
        return None
    if kind[0] == 3:
        return 3
    if kind == (1, 1, 2):
        return 10
    return 1 if kind == (1, 4, 1) else 2 if kind[0] == 1 and kind[1] in (1, 2) else 0


def mesh_bytes(m, tex_index):
    mat = m.material or {}
    how = blending(mat)
    flags = 0 if how is None else (how & 3) << 4 | 1 | (128 if how == 10 else 0)
    if m.flags & 0x8000:
        flags |= 2
    if m.flags & 0x4000:
        flags |= 4
    if m.has_clr:
        flags |= 8
    # (the texture's own alpha left alone by its alpha operation, or by a mesh drawn whole with no alpha test)
    base, pe = mat.get("base"), mat.get("pe")
    if base and (base["aop"] in (0, 5) or (how is None and not (pe and (pe[9], pe[11]) != (7, 7)))):
        flags |= 64
    ws, wt = mat.get("wrap", (1, 1))
    diff = mat.get("diffuse", (255, 255, 255, 255))
    # vertices, shared ones once
    nrm = np.clip(np.round(m.nrm * 127), -127, 127).astype(np.int8)
    rec = np.zeros(len(m.pos), dtype=[("p", "<f4", 3), ("uv", "<f4", 2), ("c", "u1", 4), ("n", "i1", 3), ("x", "u1")])
    rec["p"], rec["uv"], rec["c"], rec["n"] = m.pos, m.uv, m.col, nrm
    over = [(q, uv) for q, uv in zip(mat.get("layers", []), getattr(m, "over", []))]
    whole = np.concatenate([rec.view(np.uint8).reshape(len(rec), 28)]
                           + [uv.astype("<f4").copy().view(np.uint8).reshape(len(rec), 8) for _, uv in over if uv is not None], axis=1)
    _, first, inv = np.unique(whole.copy().view(np.dtype((np.void, whole.shape[1]))).ravel(), return_index=True, return_inverse=True)
    m.pack_first = first   # (which corner each kept vertex is: tools/orre/cast.py)
    m.pack_over = [(q, None if uv is None else uv[first].astype("<f4")) for q, uv in over]
    idx = inv.astype("<u4" if len(first) > 65535 else "<u2")
    head = struct.pack("<iIBBBBffBBBBfII", tex_index, mat.get("rendermode", 0), flags, ws & 3, wt & 3, 0, 1.0, 1.0, *diff,
                       mat.get("alpha", 1.0), len(first), len(idx))
    return head + rec[first].tobytes() + idx.tobytes()


def layer_bytes(m, number):
    """What goes over mesh NUMBER's surface texture, one after another (HSD's TObjs past the first), each (its texture, its
    bytes) as a mesh's: s32 texture, u32 mesh, u8 coordinates (0 its own, 1 a reflection: the surface's direction as
    the camera sees it), u8 operation (HSD's TEX_COLORMAP), u8 alpha's, u8 1 under the light, u8 wrap S, T, 2 pad, f32 how
    much (BLEND), then f32 x6 the reflection's matrix, or u32 vertices, f32 u v each"""
    mat = m.material or {}
    out = []
    for q, uv in m.pack_over:
        b = struct.pack("<iIBBBBBB2xf", -1, number, q["coord"], q["op"], q["aop"],
                        1 if mat.get("rendermode", 0) & 4 and not q["ext"] else 0, q["wrap"][0] & 3, q["wrap"][1] & 3, q["ratio"])
        if uv is None:
            a = q["mtx"]   # (tobj.c TObjMakeReflectionMtx)
            b += struct.pack("<6f", 0.5 * a[0], -0.5 * a[1], 0.5 * a[0] + 0.5 * a[1] + a[2],
                             0.5 * a[3], -0.5 * a[4], 0.5 * a[3] + 0.5 * a[4] + a[5])
        else:
            b += struct.pack("<I", len(uv)) + uv.tobytes()
        out.append((q["tex"], b))
    return out


# ---- what moves in a map (Colosseum's model sets' animations, played in a loop by src/orre/o3d.c):
#   a mesh's texture sliding (its MatAnim's TexAnim for the colour map's GXTexMapID: TRAU / TRAV, the water) and a
#   mesh's joint moving (the set's AnimJoint: wheels, fans, machines). Sampled every frame (60 a second) of the
#   animation's length, at most ANIM_MAX samples (longer ones stretched over them)
ANIM_MAX = 600
HSD_A_T_TRAU, HSD_A_T_TRAV, HSD_A_T_KONST_R = 2, 3, 12   # (KONST r g b a, TEV0 r g b a)
HSD_A_M_MOVED = (4, 5, 6, 10)   # (a material's diffuse r g b, its alpha)


def _tex_anims(f, root, mat_list, field=8):
    """{dobj: [texanim, ...]}: the model set's first MatAnimJoint tree paired with its joints (FIELD 4: [aobj], the
    material's own)"""
    out = {}

    def pair(j, a):
        while j and a:
            d = f.u32(j + 0x10) if not f.u32(j + 4) & (hsd.JOBJ_PTCL | hsd.JOBJ_SPLINE) else 0
            m = f.u32(a + 8)
            while d and m:
                tas, ta = [], f.u32(m + field)
                while ta:
                    tas.append(ta)
                    ta = f.u32(ta) if field == 8 else 0
                if tas:
                    out[d] = tas
                d, m = f.u32(d + 4), f.u32(m)
            if f.u32(j + 8) and f.u32(a):
                pair(f.u32(j + 8), f.u32(a))
            j, a = f.u32(j + 0x0C), f.u32(a + 4)

    lst = f.ptr_list(mat_list) if mat_list else []
    if lst:
        pair(root, lst[0])
    return out


def _samples(end):
    period = max(1, int(round(end)))
    n = min(period, ANIM_MAX)
    return period, [k * period / n for k in range(n)]


def _tracks(f, aobj):
    """An AObj's (length, {track: keys})"""
    tracks, fo = {}, f.u32(aobj + 8)
    while fo:
        typ, keys = hsd_anim.decode_fobj(f, fo)
        tracks[typ] = keys
        fo = f.u32(fo)
    return f.f32(aobj + 4), tracks


def _layer_anims(f, tas, q):
    """A texture layer's own moves: [(kind, period, samples)]: 1 its slide (du, dv) in its coordinates, 4 its tint (the
    colour white becomes, then black's: HSD's KONST and TEV0)"""
    out = []
    ta = next((t for t in tas if f.u32(t + 4) == q["id"] and f.u32(t + 8)), None)
    end, tracks = _tracks(f, f.u32(ta + 8)) if ta else (1.0, {})
    if HSD_A_T_TRAU in tracks or HSD_A_T_TRAV in tracks:
        period, frames = _samples(end)
        slide = []
        for t in frames:
            tr = [hsd_anim.sample(tracks.get(k), t) for k in (HSD_A_T_TRAU, HSD_A_T_TRAV)]
            m = hsd.tex_matrix(q["rot"], q["scale"], [q["trans"][k] if v is None else v for k, v in enumerate(tr)],
                               q["repeat"], q["wrap"][1])
            slide.append((m[2] - q["mtx"][2], m[5] - q["mtx"][5]))
        still = all(abs(u - slide[0][0]) < 1e-6 and abs(v - slide[0][1]) < 1e-6 for u, v in slide)
        if not still:
            out.append((1, period, slide))
        elif max(abs(slide[0][0]), abs(slide[0][1])) > 1e-6:
            out.append((1, 1, slide[:1]))
    if q["tint"]:
        keys = [k for k in range(6) if HSD_A_T_KONST_R + k + (k > 2) in tracks]
        period, frames = _samples(end) if keys else (1, [0])
        tint = []
        for t in frames:
            c = list(q["tint"])
            for k in keys:
                v = hsd_anim.sample(tracks[HSD_A_T_KONST_R + k + (k > 2)], t)
                c[k] = c[k] if v is None else min(1.0, max(0.0, v))
            tint.append(tuple(c))
        if all(c == tint[0] for c in tint):
            period, tint = 1, tint[:1]
        if period > 1 or any(abs(v - w) > 0.002 for v, w in zip(tint[0], (1, 1, 1, 0, 0, 0))):
            out.append((4, period, tint))
    return out


def mat_anims(f, root, mat_list, meshes, door=False):
    """[(mesh index, 5, period, samples)]: a material's colour and alpha as its MatAnim's AObj moves them (screens and
    lamps coming and going), r g b a: the mesh's own then kept white and whole, for the engine to multiply. A colour or
    alpha that holds still (or a door's, as it stands shut) is the material's from the start. Before light_mesh."""
    out, aobjs = [], _tex_anims(f, root, mat_list, 4) if mat_list else {}
    for i, m in enumerate(meshes):
        ao = (aobjs.get(getattr(m, "dobj", None)) or [0])[0]
        if not ao:
            continue
        mat = m.material = dict(m.material or {})
        end, tracks = _tracks(f, ao)
        rest = [v / 255.0 for v in mat.get("diffuse", (255,) * 4)[:3]] + [mat.get("alpha", 1.0)]
        period, frames = _samples(end)
        got = []
        for t in frames:
            c = list(rest)
            for k, typ in enumerate(HSD_A_M_MOVED):
                v = hsd_anim.sample(tracks.get(typ), t)
                if v is not None:
                    c[k] = min(1.0, max(0.0, 1.0 - v if k == 3 else v))   # (alpha is kept as how clear it is)
            got.append(tuple(c))
        if door or all(max(abs(a - b) for a, b in zip(c, got[0])) < 0.002 for c in got):
            mat["diffuse"] = tuple(int(round(v * 255)) for v in got[0][:3]) + tuple(mat.get("diffuse", (255,) * 4)[3:])
            mat["alpha"] = got[0][3]
            continue
        rm = mat.get("rendermode", 0)
        moved = (0 if rm & 3 == 2 or mat.get("replaces") else 1, 0 if (rm >> 13 & 3 or rm & 3) == 2 else 1)
        if not any(moved):
            continue
        if moved[0]:
            mat["diffuse"] = (255, 255, 255) + tuple(mat.get("diffuse", (255,) * 4)[3:])
        if moved[1]:
            mat["alpha"] = 1.0
        out.append((i, 5, period, [(c[:3] if moved[0] else (1.0, 1.0, 1.0)) + ((c[3],) if moved[1] else (1.0,)) for c in got]))
    return out


def _joint_worlds(f, root, pose, frame):
    """{joint: world matrix} with the pose at FRAME (None: the rest pose)"""
    out = {}

    def walk(j, parent, path):
        while j and j not in path:
            m = parent @ (hsd_anim.posed_srt(f, j, pose, frame) if pose else hsd.srt(j, f))
            out.setdefault(j, m)
            c = f.u32(j + 8)
            if c and not f.u32(j + 4) & hsd.JOBJ_INSTANCE:
                walk(c, m, path + (j,))
            j = f.u32(j + 0x0C)

    walk(root, np.eye(4), ())
    return out


def set_anims(f, ms, meshes, door=None):
    """[(mesh index in the set, kind, period, samples, door)]: kind 1 a texture slide (du, dv), 2 a joint's move (3x4
    rows), 3 a door's leaf opening (DOOR: (its number in Colosseum's door table, its opening animation's number in the
    set): the joints' move through that animation, played once as the door opens: src/orre/o3d.c O3D_DoorMode)"""
    root, aj, mj = f.u32(ms), f.u32(ms + 4), f.u32(ms + 8)
    out = []
    tex = _tex_anims(f, root, mj) if mj else {}
    for i, m in enumerate(meshes):
        mat = m.material or {}
        tas = tex.get(getattr(m, "dobj", None)) or []
        for n, q in enumerate([mat.get("base")] + mat.get("layers", [])):
            if q:
                out += [(i, k, period, samples, n) for k, period, samples in _layer_anims(f, tas, q)]
    lst = f.ptr_list(aj) if aj else []
    if door and not 0 <= door[1] < len(lst):
        return out   # (a door with no opening animation: it stands as it is)
    if lst:
        pose = hsd_anim.anim_tree(f, root, lst[door[1] if door else 0], {})
        if pose:
            end = max(e for _, e in pose.values())
            period, frames = _samples(end)
            rest = _joint_worlds(f, root, None, 0)
            worlds = [_joint_worlds(f, root, pose, t) for t in frames]
            for i, m in enumerate(meshes):
                j = getattr(m, "joint", None)
                if j not in rest or (m.flags & hsd.POBJ_TYPE_MASK) == hsd.POBJ_ENVELOPE:
                    continue
                inv = np.linalg.inv(rest[j])
                mats = [w.get(j, rest[j]) @ inv for w in worlds]
                if all(np.allclose(x, np.eye(4), atol=1e-4) for x in mats):
                    continue
                out.append((i, 3 if door else 2, period, [tuple(x[:3, :].reshape(-1)) for x in mats], door[0] if door else 0))
    return out


def layers_of(meshes, number):
    """A prop's or a mover's textures over its meshes' own (NUMBER: a texture's place in the pack)"""
    got = [q for i, m in enumerate(meshes) for q in layer_bytes(m, i)]
    return struct.pack("<I", len(got)) + b"".join(struct.pack("<i", number(t)) + b[4:] for t, b in got)


def tints(f, meshes):
    """A prop's or a mover's textures' own colours, still, as set_anims gives a room's"""
    return [(i, k, p, smp, 0) for i, m in enumerate(meshes) if (m.material or {}).get("base")
            for k, p, smp in _layer_anims(f, [], m.material["base"])]


def anim_bytes(entries):
    """u32 count; each: u32 mesh (its record's place among the map's meshes), u8 kind, u8 door, 2 pad, u32 period,
    u32 samples, the samples (kind 1: f32 du dv; kinds 2 and 3: f32 x12, a 3x4 matrix's rows; 4: f32 x6 a texture's tint,
    white's colour and black's; 5: f32 x4 the material's r g b a). Kinds 1 and 4: "door" is which texture of the mesh
    (0 its surface, then layer_bytes' in turn)"""
    body = [struct.pack("<I", len(entries))]
    for mesh, kind, period, samples, door in entries:
        body.append(struct.pack("<IBB2xII", mesh, kind, door, period, len(samples)))
        body.append(np.array(samples, dtype="<f4").tobytes())
    return b"".join(body)


def room(job):
    """One room's .map (and its grid) as the pack has it: its textures, and its bytes in pieces, a mesh's as (its texture
    among them, the bytes): build() numbers the textures for the whole pack"""
    src, path, name, conf, tv_set = job
    import cast
    data = open(path, "rb").read()
    f = hsd.HsdFile(data, decode_textures=False)
    sets = hsd.model_sets(f)
    body = [struct.pack("<I", len(sets))]
    anims, objects, layers, first = [], [], [], 0
    ms_list = f.ptr_list(f.u32(f.roots["scene_data"])) if "scene_data" in f.roots else []
    # (the room's doors: a door's model is the room's model set 0x1000 + n: colo_rooms.py Room.doors)
    door_sets = {d[6] & 0xFFF: (d[0], d[7]) for d in (conf or {}).get("doors", []) if d[6]}
    for si, s in enumerate(sets):
        kind = 2 if hsd.is_sky(s) else 0
        body.append(struct.pack("<B3xI", kind, len(s)))
        lights = scene_lights(f)
        if si < len(ms_list) and f.u32(ms_list[si]):
            anims += [(first + i, k, p, smp, 0) for i, k, p, smp in
                      mat_anims(f, f.u32(ms_list[si]), f.u32(ms_list[si] + 8), s, si in door_sets)]
        for mi, m in enumerate(s):
            light_mesh(m, lights if kind != 2 else None)
            # (a wall screen: a set of one mesh with an 8 x 8 test card, red or a checkerboard, which
            # Colosseum draws its picture over at run time: a dark, switched-off screen here)
            if (len(s) == 1 and 0 <= m.tex < len(f.raw_images) and f.raw_images[m.tex][1:3] == (8, 8)) \
                    or si in tv_set:
                m.tex = -1
                m.material = dict(m.material or {}, diffuse=(28, 36, 52, 255), tex=-1, base=None, layers=[])
                m.has_clr = False   # (the material's colour alone)
                # (which set it is, for the game to put a TV's picture on it: -(2 + set), no texture to a
                # game from before: src/orre/o3d.c O3D_TvSet)
                body.append(mesh_bytes(m, -(2 + si)))
                continue
            body.append((m.tex if 0 <= m.tex < len(f.raw_images) else -1, mesh_bytes(m, -1)))
            layers += [(t if 0 <= t < len(f.raw_images) else -1, b) for t, b in layer_bytes(m, first + mi)]
        obj = cast.OBJECT_SETS.get(name, {})
        if si in obj and si < len(ms_list) and f.u32(ms_list[si]):
            # (a piece the room's scripts move themselves: tools/orre/cast.py)
            objects.append(cast.record(f, f.u32(ms_list[si]), f.u32(ms_list[si] + 4), s, si, first, obj[si]))
            anims += [(first + i, k, p, smp, dr) for i, k, p, smp, dr in set_anims(f, ms_list[si], s) if k in (1, 4)]
        elif si < len(ms_list) and f.u32(ms_list[si]):
            anims += [(first + i, k, p, smp, dr) for i, k, p, smp, dr in set_anims(f, ms_list[si], s, door_sets.get(si))]
        first += len(s)
    m_conf = conf
    if m_conf:
        g = orre_maps.build_grid(src, m_conf)
        body.append(struct.pack("<IHHfff", 1, g["w"], g["h"], g["tile"], g["x0"], g["z0"]))
        for y in range(g["h"]):
            for x in range(g["w"]):
                hs = (g["heights"][y][x] + [0.0, 0.0, 0.0])[:3]
                fl = (1 if g["walk"][y, x] else 0) | (2 if g["trigger"][y, x] >= 0 else 0) | (int(g["edges"][y, x]) << 4)
                tid = int(g["trigger"][y, x])
                beh = orre_maps.STEP_WARP if g["walk"][y, x] and tid in m_conf.get("warps", {}) else 0
                body.append(struct.pack("<BbBBfff", fl, tid, len(g["heights"][y][x][:3]), beh, *hs))
    else:
        body.append(struct.pack("<I", 0))
    body.append(anim_bytes(anims))   # (after the grid: a game from before reads none of it)
    body.append(struct.pack("<I", len(objects)) + b"".join(objects))   # (and what the scripts move)
    body.append(struct.pack("<I", len(layers)))   # (and the textures over the meshes' own)
    body += layers
    return f.raw_images, body


def build(src, out):
    os.makedirs(out, exist_ok=True)

    def texture(f, i):
        """A model's texture I among the pack's (-1 none)"""
        if not 0 <= i < len(f.raw_images):
            return -1
        raw = f.raw_images[i]
        k = hashlib.sha1(repr(raw[:3]).encode() + raw[3] + bytes([raw[4]]) + raw[5]).digest()
        if k not in tex_keys:
            tex_keys[k] = len(tex_list)
            tex_list.append(raw)
        return tex_keys[k]
    map_conf = {m["file"]: m for m in orre_maps.load(src)}
    tex_keys = {}
    tex_list = []
    maps = []
    seen = {}
    import cast
    import mail
    import ride
    import tv
    tv_sets = {room: {r[1] for r in rows} for room, (_n, rows) in tv.tables(src).items()}
    jobs = []
    for arc in sorted(os.listdir(src)):
        for fn in sorted(os.listdir(os.path.join(src, arc))):
            if not fn.endswith(".map"):
                continue
            data = open(os.path.join(src, arc, fn), "rb").read()
            h = hashlib.sha1(data).hexdigest()
            name = fn[:-4]
            if name in seen:
                if seen[name] != h:
                    print("note: %s/%s differs from the first %s; the first is kept" % (arc, fn, name))
                continue
            seen[name] = h
            jobs.append((src, os.path.join(src, arc, fn), name, map_conf.get(name), tv_sets.get(name, ())))
    # (the rooms one a core; their textures numbered in the rooms' order, so the pack is the same however many there are)
    with multiprocessing.get_context("fork").Pool() as pool, ThreadPool() as squeeze:
        bodies = []
        for job, (images, body) in zip(jobs, pool.imap(room, jobs)):
            remap = []
            for raw in images:
                k = hashlib.sha1(repr(raw[:3]).encode() + raw[3] + bytes([raw[4]]) + raw[5]).digest()
                if k not in tex_keys:
                    tex_keys[k] = len(tex_list)
                    tex_list.append(raw)
                remap.append(tex_keys[k])
            bodies.append((job[2], b"".join(
                c if isinstance(c, bytes) else struct.pack("<i", remap[c[0]] if c[0] >= 0 else -1) + c[1][4:] for c in body)))
        for (name, raw_body), z in zip(bodies, squeeze.imap(lambda b: zlib.compress(b[1], 9), bodies)):
            maps.append((name, z, len(raw_body)))
    # the props (src/data/orre_props.h: the rooms' people with no ORRE person: a sack, a truck, a statue, a POKeMON):
    # Colosseum's own model as a map entry "*<model>" with no grid, posed at its first animation's first frame, in its
    # own units about its feet (src/orre/o3d.c draws it where its person stands, turned as it's turned)
    for stem, pose, frame, name in ([(s, 0, 0, s) for s in prop_models()]
                                    + [(s, a, fr, "%s@%d" % (s, i)) for s, ps in POSES.items() for i, (a, fr) in enumerate(ps)]):
        found = sorted(p_ for arc in os.listdir(src) for p_ in [os.path.join(src, arc, stem + ".dat")] if os.path.exists(p_))
        if not found:
            print("note: no model %s.dat for a prop" % stem)
            continue
        f, root, anims = hsd_anim.model(found[0])
        ms = hsd_anim.load_posed(f, root, anims[min(pose, len(anims) - 1)], frame) if anims else [m for st in hsd.model_sets(f) for m in st]
        remap = []
        for raw in f.raw_images:
            k = hashlib.sha1(repr(raw[:3]).encode() + raw[3] + bytes([raw[4]]) + raw[5]).digest()
            if k not in tex_keys:
                tex_keys[k] = len(tex_list)
                tex_list.append(raw)
            remap.append(tex_keys[k])
        body = [struct.pack("<I", 1), struct.pack("<B3xI", 0, len(ms))]
        for m in ms:
            light_mesh(m, DEFAULT_LIGHTS)   # (a prop stands in any room: a sun and a fill of its own)
            body.append(mesh_bytes(m, remap[m.tex] if 0 <= m.tex < len(remap) else -1))
        body.append(struct.pack("<I", 0) + anim_bytes(tints(f, ms)) + struct.pack("<I", 0)
                    + layers_of(ms, lambda t: remap[t] if 0 <= t < len(remap) else -1))
        raw_body = b"".join(body)
        maps.append(("*" + name, zlib.compress(raw_body, 9), len(raw_body)))
    # the models that move (tools/orre/cast.py MODELS): "@<model>"
    movers = [(stem, stem, which, parts, ()) for stem, (which, parts) in sorted(cast.MODELS.items())]
    for name, stem, which, parts, drop in movers + [(k,) + v for k, v in sorted(cast.PARTS_OF.items())]:
        found = sorted(p_ for arc in os.listdir(src) for p_ in [os.path.join(src, arc, stem + ".dat")] if os.path.exists(p_))
        if not found:
            print("note: no model %s.dat to move" % stem)
            continue
        f, root, _anims = hsd_anim.model(found[0])
        ms_ = f.ptr_list(f.u32(f.roots["scene_data"]))[0]
        ms = [m for i, m in enumerate(hsd.load_model(f, root)) if i not in drop]
        body = [struct.pack("<I", 1), struct.pack("<B3xI", 0, len(ms))]
        for m in ms:
            light_mesh(m, DEFAULT_LIGHTS)
            body.append(mesh_bytes(m, texture(f, m.tex)))
        body.append(struct.pack("<I", 0) + anim_bytes(tints(f, ms)))
        body.append(struct.pack("<I", 1) + cast.record(f, root, f.u32(ms_ + 4), ms, 0, 0, parts, which, drop))
        body.append(layers_of(ms, lambda t: texture(f, t)))
        raw_body = b"".join(body)
        maps.append(("@" + name, zlib.compress(raw_body, 9), len(raw_body)))
    # orre3d.pak
    head = struct.pack("<4sIII", b"ORZ3", VERSION, len(tex_list), len(maps))
    tex_table, tex_data = [], []
    off = 0
    for fmt, w, h, texels, tfmt, lut in tex_list:
        blob = texels + lut
        tex_table.append(struct.pack("<BBHHHII", fmt, tfmt, w, h, len(lut) // 2, off, len(blob)))
        tex_data.append(blob)
        off += len(blob)
    map_table = []
    for name, z, size in maps:
        map_table.append(struct.pack("<32sIII", name.encode()[:31], off, len(z), size))
        tex_data.append(z)
        off += len(z)
    with open(os.path.join(out, "orre3d.pak"), "wb") as fo:
        fo.write(head + b"".join(tex_table) + b"".join(map_table) + b"".join(tex_data))
    # orre_data.pak
    files = []
    names = [(arc, fn) for arc in sorted(os.listdir(src)) for fn in sorted(os.listdir(os.path.join(src, arc))) if is_data(arc, fn)]

    def squeezed(n):
        data = open(os.path.join(src, *n), "rb").read()
        z = zlib.compress(data, 9)
        return "%s/%s" % n, data, z if len(z) < len(data) else None
    with ThreadPool() as pool:
        files += pool.map(squeezed, names)
    # the TVs' pictures (tools/orre/tv.py: a still of each programme, 64 x 64 RGBA)
    for name, pic in sorted(tv.pictures(src).items()):
        data = pic.tobytes()
        files.append(("tv/%s.bin" % name, data, zlib.compress(data, 9)))
    # the P*DA's e-mails and their photos (tools/orre/mail.py)
    for name, data in mail.files(src):
        files.append((name, data, zlib.compress(data, 9)))
    # the paths the scenes' actors ride (tools/orre/cast.py)
    for name, data in cast.paths(src):
        files.append((name, data, zlib.compress(data, 9)))
    # the bike ride between places (tools/orre/ride.py)
    data = ride.scene(src)
    files.append(("ride/scene.bin", data, zlib.compress(data, 9)))
    # every member's resource id (fsys.py's _ids.txt), and main.dol's menu tables
    ids = []
    for arc in sorted(os.listdir(src)):
        p = os.path.join(src, arc, "_ids.txt")
        if os.path.exists(p):
            ids += ["%s %s/%s" % (l.split()[0], arc, l.split()[1]) for l in open(p).read().split("\n") if l.strip()]
    # the train's rides: rooms with their shot in the .map itself (0xRRRR1800), as shots of their own
    for arc in ("M4_subway_B3_ev_1", "M4_subway_B3_ev_2", "D1_garage_B2_2_ev_1", "D1_garage_B2_2_ev_2"):
        p, res = os.path.join(src, arc, arc + ".map"), [i for i in ids if i.endswith("/%s.map" % arc)]
        if os.path.exists(p) and res:
            data = hsd_cam.extract(open(p, "rb").read())
            files.append(("%s/ride.cam" % arc, data, zlib.compress(data, 9)))
            ids.append("%s1800 %s/ride.cam" % (res[0][:4], arc))
    if ids:
        data = ("\n".join(ids) + "\n").encode()
        files.append(("index/ids.txt", data, zlib.compress(data, 9)))
    dol = os.path.join(src, "sys", "main.dol")
    if os.path.exists(dol):
        for name, data in dol_tables(dol).items():
            files.append(("dol/%s.bin" % name, data, zlib.compress(data, 9)))
    table, blobs, off, stored = [], [], 0, {}
    for name, data, z in files:
        if len(name.encode()) > 47:
            raise SystemExit("name too long for the pack: " + name)
        blob = z if z is not None else data
        k = hashlib.sha1(data).digest()
        if k not in stored:   # one copy of a file every map archive carries (the same model in many places)
            stored[k] = off
            blobs.append(blob)
            off += len(blob)
        table.append(struct.pack("<48sIII", name.encode(), stored[k], len(data), len(z) if z is not None else 0))
    with open(os.path.join(out, "orre_data.pak"), "wb") as fo:
        fo.write(struct.pack("<4sII", b"ORDT", VERSION, len(files)) + b"".join(table) + b"".join(blobs))
    tri = sum(s for _, _, s in maps)
    print("%d maps, %d textures, %d data files" % (len(maps), len(tex_list), len(files)))


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    build(sys.argv[1], sys.argv[2])
