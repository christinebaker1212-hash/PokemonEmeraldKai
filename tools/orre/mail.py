#!/usr/bin/env python3
"""The P*DA's e-mails (Colosseum's mail module, common/mail.rel: src/game/mail.c in the decomp) for ORRE's data pack:

mail/mail.bin (little endian): "ORML", u16 mails, then for each: u16 sender, u16 subject, u16 words (message ids),
u16 the story flag reading it sets (0 none), u16 the shared script it runs (common bank function, 0 none), u8 photo (1-3,
0 none), u8 how many Shadow POKeMON it tells of, then MAX_SHADOWS pairs of u8 Shadow id, u8 how much is known of it.
mail/photoN.bin: 128 x 96 as the GBA draws a picture: three palettes of 16 colours (BGR555, the first unused), each of the
16 x 12 tiles' palette (u8), the tiles (4bpp).

    python3 -I tools/orre/mail.py UNPACKED OUT.png     (the photos, to look at)
"""
import os
import struct
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import colo_rooms  # noqa: E402
import gxtex  # noqa: E402

# main.dol's slots the module's tables are stored in: attachments (pairs, id << 0 | ...), their count, mails, their count
S_NODES, S_NODE_COUNT, S_MAILS, S_MAIL_COUNT = 0x80478EA4, 0x80478EA0, 0x80478E9C, 0x80478E98
PHOTOS = ('mail000', 'mail001', 'mail002')   # (the archives of the attachments: a TOGETIC, a MIROR look, a SHROOMISH)
MAX_SHADOWS = 32
PW, PH = 128, 96
PALS = 3


def tables(src):
    d = open(os.path.join(src, 'common', 'mail.rel'), 'rb').read()
    stores, secs = colo_rooms.rel_prolog_stores(d), colo_rooms.rel_sections(d)

    def at(slot):
        sec, off = stores[slot]
        return secs[sec][0] + off
    return d, at


def archive_of(src, group):
    """The archive holding a mail's attachment: by its group id (_archive_id.txt)"""
    for arc in PHOTOS:
        p = os.path.join(src, arc, '_archive_id.txt')
        if os.path.exists(p) and int(open(p).read().split()[0], 16) == group:
            return arc
    return None


def mails(src):
    d, at = tables(src)
    count = struct.unpack_from('>I', d, at(S_MAIL_COUNT))[0]
    nodes_n = struct.unpack_from('>I', d, at(S_NODE_COUNT))[0]
    base, nodes = at(S_MAILS), at(S_NODES)
    out = []
    for i in range(count):
        r = struct.unpack_from('>BBHHHHHIIIIiiii', d, base + i * 0x2C)
        shadows, k = [], r[2]
        while k < nodes_n:
            state, sid = struct.unpack_from('>BxH', d, nodes + 4 * k)
            if sid == 0:
                break
            shadows.append((sid, state))
            k += 1
        photo = 0
        if r[10]:
            arc = archive_of(src, r[10])
            photo = int(arc[-1]) + 1 if arc else 0
        out.append(dict(sender=r[7], subject=r[8], words=r[9], photo=photo, flag=max(r[12], 0),
                        script=r[13] & 0xFF if r[13] > 0 else 0, shadows=shadows))
    return out


def mail_bin(src):
    ms = mails(src)
    out = b'ORML' + struct.pack('<H', len(ms))
    for m in ms:
        assert len(m['shadows']) <= MAX_SHADOWS, len(m['shadows'])
        out += struct.pack('<HHHHHBB', m['sender'], m['subject'], m['words'], m['flag'], m['script'], m['photo'],
                           len(m['shadows']))
        out += b''.join(bytes(s) for s in m['shadows']).ljust(2 * MAX_SHADOWS, b'\0')
    return out


def photo(src, arc):
    """(palettes [PALS][15][3], each tile's palette, pixels 1-15): a GBA picture of PALS palettes, one to a tile"""
    raw = open(os.path.join(src, arc, arc + '_0.tex'), 'rb').read()
    w, h = struct.unpack_from('>HH', raw, 0)
    im = Image.fromarray(gxtex.decode(raw[0x80:], 14, w, h)[:h, :w, :3]).resize((PW, PH), Image.BOX)
    px = np.asarray(im, dtype=np.int32)
    tiles = px.reshape(PH // 8, 8, PW // 8, 8, 3).swapaxes(1, 2).reshape(-1, 64, 3)
    # by the tiles' own colours at first (their most coloured halves), then each to the palette that draws it best
    sat = tiles.max(2) - tiles.min(2)
    key = np.concatenate([tiles.mean(1), np.stack([t[np.argsort(s)[-16:]].mean(0) for t, s in zip(tiles, sat)])], 1)
    order = np.argsort(key.sum(1))
    cent = key[order[np.linspace(0, len(order) - 1, PALS).astype(int)]].astype(float)
    for _ in range(20):
        which = ((key[:, None] - cent) ** 2).sum(2).argmin(1)
        cent = np.stack([key[which == k].mean(0) if (which == k).any() else cent[k] for k in range(PALS)])
    pals = np.zeros((PALS, 15, 3), dtype=np.int32)
    for _ in range(12):
        for k in range(PALS):
            if (which == k).any():
                t = tiles[which == k].reshape(-1, 1, 3).astype(np.uint8)
                q = Image.fromarray(t).quantize(15, Image.Quantize.MEDIANCUT, kmeans=4, dither=Image.Dither.NONE)
                p = np.array((q.getpalette() + [0] * 45)[:45]).reshape(15, 3)
                pals[k] = np.minimum(31, (p + 4) >> 3) * 255 // 31
        dist = ((tiles[:, :, None, None] - pals[None, None]) ** 2).sum(4)      # tile, pixel, palette, colour
        now = dist.min(3).sum(1).argmin(1)
        if (now == which).all():
            break
        which = now
    index = np.stack([dist[i, :, which[i]].argmin(1) for i in range(len(tiles))]) + 1
    return pals, which, index


def photo_image(src, arc):
    pals, which, index = photo(src, arc)
    t = np.stack([pals[which[i]][index[i] - 1] for i in range(len(which))]).astype(np.uint8)
    return Image.fromarray(t.reshape(PH // 8, PW // 8, 8, 8, 3).swapaxes(1, 2).reshape(PH, PW, 3))


def photo_bin(src, arc):
    pals, which, index = photo(src, arc)
    out = b''
    for pal in pals:
        out += struct.pack('<H', 0)
        for r, g, b in (pal * 31 + 127) // 255:
            out += struct.pack('<H', int(r) | int(g) << 5 | int(b) << 10)
    out += bytes(which.astype(np.uint8))
    i = index.astype(np.uint8).reshape(-1, 64)
    return out + (i[:, 0::2] | i[:, 1::2] << 4).tobytes()


def files(src):
    out = [('mail/mail.bin', mail_bin(src))]
    for arc in PHOTOS:
        out.append(('mail/photo%d.bin' % (int(arc[-1]) + 1), photo_bin(src, arc)))
    return out


if __name__ == '__main__':
    src = sys.argv[1]
    for i, m in enumerate(mails(src)):
        print(i, m)
    sheet = Image.new('RGB', (3 * (PW + 4), PH))
    for i, arc in enumerate(PHOTOS):
        sheet.paste(photo_image(src, arc), (i * (PW + 4), 0))
    sheet.resize((sheet.width * 3, sheet.height * 3), 0).save(sys.argv[2])
