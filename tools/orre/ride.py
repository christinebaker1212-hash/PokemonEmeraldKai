#!/usr/bin/env python3
"""The bike ride between places (docs/ORRE_HANDOFF.md "The bike ride", the user's plan of 2026-11-07: the SS TIDAL's
porthole scene with Colosseum's bike and desert), drawn from the disc as the pack is built (build_pack.py):
"ride/scene.bin", for src/orre/orre_ride.c.

  - the desert all the way round (world_map/move_demo.map: the land its rides are filmed over), a strip PANO_W pixels
    for the full circle and PANO_H high, the horizon its last row: far off, so it slides by slowly;
  - its sand (the same map's ground picture), SAND x SAND, laid on the ground in perspective by the game;
  - the bike (world_map/bike_pokemon.dat without the hero and his POKeMON), side on and heading right, its wheel turned
    a quarter of a tread a frame; its sidecar apart, for the passenger to sit in.
Every colour is a GBA's (15 bits), a few dozen in the land, 15 on the bike.

    python3 -I tools/orre/ride.py UNPACKED OUT.png      (a picture of them)
"""
import copy
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import hsd  # noqa: E402
import hsd_anim  # noqa: E402
import people_sprites as ps  # noqa: E402

PANO_W, PANO_H, SAND = 1440, 94, 128
VIEWS, SS = 24, 2                  # the circle in 24 views of 15 degrees (60 pixels each)
SKY_EDGE = 40                      # rows above the horizon's 104 where the sky model ends: a gradient past it
BIKE_W, BIKE_H, BIKE_SS, WHEEL_FRAMES = 104, 56, 4, 4
BIKE_PARTS = {0, 1, 2, 3, 4, 5, 6, 7, 8, 27, 28, 29}   # the model's textures: the machine
CAR_PARTS = {9, 10, 11, 12, 13}                        # ... the sidecar
WHEEL = 29


def persp(f, meshes, eye, yaw, fov, W, H):
    """The meshes from EYE looking level toward YAW (degrees; 0 is -z), FOV across: (H, W, 3) floats. Triangles are cut
    at the near plane; the map's vertex colours are white at 255 (the rooms' at 128)."""
    cy, sy = np.cos(np.radians(yaw)), np.sin(np.radians(yaw))
    fwd, right, up = np.array([sy, 0, -cy]), np.array([cy, 0, sy]), np.array([0, 1.0, 0])
    foc = (W / 2) / np.tan(np.radians(fov) / 2)
    col, dep = np.zeros((H, W, 3)), np.full((H, W), 1e30)
    for m in meshes:
        if not len(m.pos):
            continue
        mat = m.material or {}
        p = np.asarray(m.pos, dtype=np.float64) - eye
        X, Y, Z = p @ right, p @ up, p @ fwd
        img = f.images[m.tex] if 0 <= m.tex < len(f.images) else None
        us, vs = mat.get("uvscale", (1, 1))
        uv = np.asarray(m.uv, dtype=np.float64) if img is not None and len(m.uv) else np.zeros((len(p), 2))
        c = np.asarray(m.col, dtype=np.float64)[:, :3] / 255.0
        verts = np.column_stack([X, Y, Z, uv, c])
        for t in range(0, len(p) - 2, 3):
            tri = verts[t:t + 3]
            if tri[:, 2].max() < 1:
                continue
            poly = []
            for i in range(3):
                a, b = tri[i], tri[(i + 1) % 3]
                if a[2] >= 1:
                    poly.append(a)
                if (a[2] >= 1) != (b[2] >= 1):
                    poly.append(a + (b - a) * ((1 - a[2]) / (b[2] - a[2])))
            for k in range(1, len(poly) - 1):
                q = np.array([poly[0], poly[k], poly[k + 1]])
                z = q[:, 2]
                sx, yy = W / 2 + foc * q[:, 0] / z, H / 2 - foc * q[:, 1] / z
                x0, x1 = int(max(np.floor(sx.min()), 0)), int(min(np.ceil(sx.max()), W - 1))
                y0, y1 = int(max(np.floor(yy.min()), 0)), int(min(np.ceil(yy.max()), H - 1))
                area = (sx[1] - sx[0]) * (yy[2] - yy[0]) - (sx[2] - sx[0]) * (yy[1] - yy[0])
                if x0 > x1 or y0 > y1 or abs(area) < 1e-9:
                    continue
                px, py = np.meshgrid(np.arange(x0, x1 + 1) + .5, np.arange(y0, y1 + 1) + .5)
                w0 = ((sx[1] - px) * (yy[2] - py) - (sx[2] - px) * (yy[1] - py)) / area
                w1 = ((sx[2] - px) * (yy[0] - py) - (sx[0] - px) * (yy[2] - py)) / area
                w2 = 1 - w0 - w1
                zz = 1 / np.maximum(w0 / z[0] + w1 / z[1] + w2 / z[2], 1e-12)
                ok = (w0 >= 0) & (w1 >= 0) & (w2 >= 0) & (zz < dep[y0:y1 + 1, x0:x1 + 1])
                if not ok.any():
                    continue

                def at(n):
                    return (w0 * q[0, n] / z[0] + w1 * q[1, n] / z[1] + w2 * q[2, n] / z[2]) * zz
                cc = np.stack([at(5), at(6), at(7)], -1)
                if img is not None:
                    ih, iw = img.shape[:2]
                    tx = img[np.mod(np.floor(at(4) * vs * ih).astype(np.int64), ih),
                             np.mod(np.floor(at(3) * us * iw).astype(np.int64), iw)].astype(np.float64)
                    ok &= tx[..., 3] >= 128
                    cc = cc * tx[..., :3] / 255
                col[y0:y1 + 1, x0:x1 + 1][ok] = np.clip(cc[ok], 0, 1) * 255
                dep[y0:y1 + 1, x0:x1 + 1][ok] = zz[ok]
    return col


def few_colours(a, n):
    from PIL import Image
    q = Image.fromarray(np.clip(a, 0, 255).astype(np.uint8)).quantize(n, dither=Image.Dither.NONE).convert("RGB")
    return np.array(q) // 8 * 8


def desert(unpacked):
    """(the strip, the sand), (h, w, 3) uint8"""
    f = hsd.HsdFile(open(os.path.join(unpacked, "world_map", "move_demo.map"), "rb").read())
    sets = [s for s in hsd.model_sets(f) if s]
    meshes = [m for s in sets for m in s]
    step = 360 // VIEWS
    p = np.concatenate([persp(f, meshes, np.array([0.0, 20.0, 0.0]), k * step + step / 2, step, PANO_W // VIEWS * SS, 200 * SS)
                        for k in range(VIEWS)], 1)
    p = p.reshape(200, SS, PANO_W, SS, 3).mean((1, 3))
    # past the sky's edge: its own colours, easing into the deep blue overhead in steps
    edge = SKY_EDGE + 4
    base, k = p[edge:edge + 3].mean(0), 61
    wide = np.concatenate([base[-k:], base, base[:k]])
    smooth = np.stack([np.convolve(wide[:, c], np.ones(k) / k, "same") for c in range(3)], -1)[k:-k]
    top = np.array([24, 64, 152.0])
    for y in range(edge):
        w = round(min(1.0, (edge - y) / 30) * 8) / 8
        p[y] = (smooth if w > 0.2 else p[2 * edge - y]) * (1 - w) + top * w
    ground = min(sets, key=lambda s: float(np.ptp(np.concatenate([m.pos for m in s])[:, 1])))[0]   # (the flat one)
    sand = f.images[ground.tex][..., :3].astype(np.float64)
    n = sand.shape[0] // SAND
    sand = sand.reshape(SAND, n, SAND, n, 3).mean((1, 3))
    return few_colours(p[104 - PANO_H:104], 64), few_colours(sand, 12)


def bike(unpacked):
    """[WHEEL_FRAMES of the machine, then the sidecar], (BIKE_H, BIKE_W, 4) uint8"""
    f, root, an = hsd_anim.model(os.path.join(unpacked, "world_map", "bike_pokemon.dat"))
    ms = hsd_anim.load_posed(f, root, an[0], 0)
    ppu = 96 / 33 * BIKE_SS

    def layer(parts, turn):
        sub = []
        for m in ms:
            if m.tex not in parts:
                continue
            if m.tex == WHEEL:
                c, a = (m.pos.max(0) + m.pos.min(0)) / 2, np.radians(turn)
                q, m = m.pos - c, copy.copy(m)
                m.pos = np.stack([q[:, 0], q[:, 1] * np.cos(a) - q[:, 2] * np.sin(a),
                                  q[:, 1] * np.sin(a) + q[:, 2] * np.cos(a)], 1) + c
            sub.append(m)
        big = ps.render_rgba(sub, f.images, BIKE_W * BIKE_SS, BIKE_H * BIKE_SS,
                             (BIKE_W * BIKE_SS / 2, (BIKE_H - 3) * BIKE_SS), ppu, 8, 270)[0]
        return ps.downsample(big, BIKE_SS)
    return ps.to_gba([layer(BIKE_PARTS, 9 * k) for k in range(WHEEL_FRAMES)] + [layer(CAR_PARTS, 0)])[0]


def rgb15(a):
    a = a.astype(np.uint16) >> 3
    return (a[..., 0] | a[..., 1] << 5 | a[..., 2] << 10).astype("<u2")


def scene(unpacked):
    pano, sand = desert(unpacked)
    frames = bike(unpacked)
    out = [b"RIDE", struct.pack("<8H", PANO_W, PANO_H, SAND, SAND, BIKE_W, BIKE_H, WHEEL_FRAMES, 1),
           rgb15(pano).tobytes(), rgb15(sand).tobytes()]
    for fr in frames:   # (bit 15: solid)
        out.append((rgb15(fr[..., :3]) | (fr[..., 3] > 0).astype(np.uint16) << 15).astype("<u2").tobytes())
    return b"".join(out)


if __name__ == "__main__":
    from PIL import Image
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(1)
    pano, sand = desert(sys.argv[1])
    o = Image.new("RGB", (PANO_W, PANO_H + SAND), (120, 184, 104))
    o.paste(Image.fromarray(pano), (0, 0))
    o.paste(Image.fromarray(sand), (0, PANO_H))
    for i, fr in enumerate(bike(sys.argv[1])):
        im = Image.fromarray(fr)
        o.paste(im, (SAND + 8 + i * (BIKE_W + 8), PANO_H + 20), im)
    o.save(sys.argv[2])
