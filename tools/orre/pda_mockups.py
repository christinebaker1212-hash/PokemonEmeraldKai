#!/usr/bin/env python3
"""Mock-ups of the P*DA's own screen in ORRE (the user, 2026-12-24: "Draw PDA mock-ups"), at the GBA's 240 x 160.

The pages, their pieces' places and their words are Colosseum's own: the menu tables in main.dol (menuDataBios 0x71-0x77,
0x2B-0x3F, 0x96-0x9F; menuItemBios; menuSpriteBios), the art menu_023 / 028 / 029 / 030 / 043 / 064.tex and the text
pda_menu.msg of the pda_menu archive. Everything here is drawn again as pixel art in one 32-colour set; the fonts and the
MOeMON / trainer pictures are the game's.

    python3 tools/orre/pda_mockups.py UNPACKED EXPORT OUT_DIR     (EXPORT: the game's MOEMON_EXPORT_APP folder)
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'moemon_coopmenu'), os.path.join(HERE, '..', 'ui_styles')]
import common  # noqa: E402
import forecast_mockup as fonts  # noqa: E402
import mail  # noqa: E402

W, H = 240, 160
# gunmetal, dark to light
M0, M1, M2, M3, M4, M5 = (16, 16, 16), (48, 48, 40), (80, 80, 72), (112, 112, 104), (144, 144, 136), (192, 192, 184)
# the glass and its frames, dark to light
G0, G1, G2, G3, G4, G5 = (0, 16, 8), (0, 32, 16), (0, 56, 16), (0, 88, 24), (0, 128, 32), (24, 232, 56)
BACK, WIRE, WIRE2 = (8, 32, 24), (8, 48, 32), (16, 72, 48)
INK, INKS = (232, 248, 232), (0, 56, 24)
LABEL, LABELS = (72, 240, 72), (0, 56, 0)
O0, O1, O2, O3 = (56, 16, 0), (136, 56, 0), (208, 104, 16), (248, 136, 40)      # chosen / the little screen
P0, P1, P2 = (48, 32, 96), (112, 88, 192), (176, 160, 240)                      # the page arrows
RED, REDL, BLUE = (208, 32, 32), (248, 128, 112), (72, 200, 232)
BEIGE, BEIGED, BEIGEL = (168, 160, 120), (96, 88, 56), (216, 208, 168)
WHITE = (248, 248, 248)
KEY = {'.': None, 'k': M0, 'w': WHITE, 'r': RED, 'R': REDL, 'g': M3, 'G': M5, 'd': M1, 'o': O2, 'O': O3, 'y': (248, 216, 96),
       'b': BLUE, 'n': G3, 'N': G5, 'p': P1, 'P': P2, 'q': P0, 't': (0, 128, 112), 'T': (56, 192, 168), 'l': M4}

NEW = ["kkkkkkkkkkk", "kOyyyyyyyOk", "kyOyyyyyOyk", "kyyOyyyOyyk", "kyyyOOOyyyk", "kyyOyyyOyyk", "kyOyyyyyOyk", "kkkkkkkkkkk"]
READ = ["....ggg....", "..ggdddgg..", "ggdddddddgg", "gGdddddddGg", "gGGdddddGGg", "gGGGdddGGGg", "gGGGGGGGGGg", "ggggggggggg"]
PIC = ["wwwwwww", "wbbbbbw", "wbbnbbw", "wnnnnnw", "wwwwwww"]
BALL = ["..kkkkk..", ".krrRRrk.", "krrRRrrrk", "krrkkkrrk", "kkkkwkkkk", "kwwkkkwwk", "kwwwwwwwk", ".kwwwwwk.", "..kkkkk.."]
DARKBALL = [r.replace('r', 'q').replace('R', 'p').replace('w', 'p').replace('kpk', 'kPk') for r in BALL]
UP = ["....k....", "...kPk...", "..kPppk..", ".kPpppqk.", "kPppppqqk", "kkkkkkkkk"]
SIDE = ["....kk", "..kkPk", "kkPppk", "kPpppk", "kqpppk", "kkqqpk", "..kkqk", "....kk"]
BTN = ["..kkkkk..", ".kCCCCck.", "kCCcccccK", "kCcccccck", "kcccccccd", "kcccccccd", "kcccccddk", ".kccdddk.", "..kkkkk.."]
LETTER = {'A': ["www", "w.w", "www", "w.w", "w.w"], 'B': ["ww.", "w.w", "ww.", "w.w", "ww."], 'X': ["w.w", "w.w", ".w.", "w.w", "w.w"]}


class Pic:
    def __init__(self, back='wire'):
        self.im = Image.new('RGBA', (W, H), BACK + (255,))
        self.px = self.im.load()
        self.wire(back)

    # ------------------------------------------------------------------------------------------------------- pieces
    def dot(self, x, y, c):
        if c and 0 <= x < W and 0 <= y < H:
            self.px[x, y] = c + (255,)

    def box(self, x, y, w, h, c):
        for j in range(y, y + h):
            for i in range(x, x + w):
                self.dot(i, j, c)

    def art(self, x, y, rows, flip=False, turn=False):
        for j, r in enumerate(reversed(rows) if turn else rows):
            for i, ch in enumerate(reversed(r) if flip else r):
                self.dot(x + i, y + j, KEY.get(ch))

    def cut(self, x, y, w, h, c, n=2, corners='abcd'):
        """a box with its corners cut off by N"""
        for j in range(h):
            top, bot = max(0, n - j), max(0, n - (h - 1 - j))
            a = max(top if 'a' in corners else 0, bot if 'c' in corners else 0)
            b = max(top if 'b' in corners else 0, bot if 'd' in corners else 0)
            self.box(x + a, y + j, w - a - b, 1, c)

    def text(self, x, y, s, font='n', ink=INK, shadow=INKS, align='l'):
        s = s.replace("'", '’')
        w = self.width(s, font)
        if align == 'c':
            x -= w // 2
        elif align == 'r':
            x -= w
        fonts.text(self.im, x, y, s, font, ink + (255,), shadow + (255,))
        return w

    @staticmethod
    def width(s, font='n'):
        wd = fonts.FONTS[font][1]
        return sum(wd[fonts.CM.get(ch, 0)] for ch in s)

    def button(self, x, y, letter, col, light, dark):
        for j, r in enumerate(BTN):
            for i, ch in enumerate(r):
                self.dot(x + i, y + j, {'k': M0, 'K': M0, 'c': col, 'C': light, 'd': dark}.get(ch))
        for j, r in enumerate(LETTER.get(letter, [])):
            for i, ch in enumerate(r):
                if ch == 'w':
                    self.dot(x + 3 + i, y + 2 + j, WHITE)

    # ------------------------------------------------------------------------------------------------------- the back
    def wire(self, kind):
        """the circuit board (pda2_bg.dat) every page has behind it, drawn in runs"""
        runs = [(0, 34, 46, 0), (46, 34, 0, 14), (46, 48, 26, 0), (72, 28, 0, 20), (72, 40, 40, 0), (112, 40, 0, 26),
                (112, 66, 30, 0), (142, 30, 0, 36), (142, 52, 50, 0), (192, 52, 0, 18), (192, 70, 48, 0), (176, 26, 0, 26),
                (0, 62, 20, 0), (20, 62, 0, 26), (20, 88, 60, 0), (80, 66, 0, 22), (80, 66, 32, 0), (56, 88, 0, 28),
                (0, 116, 56, 0), (96, 88, 0, 30), (80, 88, 62, 0), (142, 88, 0, 24), (96, 118, 74, 0), (170, 92, 0, 26),
                (170, 92, 70, 0), (206, 92, 0, 32), (206, 124, 34, 0), (36, 116, 0, 44), (36, 142, 80, 0), (116, 118, 0, 42),
                (116, 150, 60, 0), (176, 118, 0, 42), (176, 138, 64, 0), (0, 134, 36, 0)]
        for x, y, w, h in runs:
            self.box(x, y, max(w, 1), max(h, 1), WIRE)
        for x, y, w, h in runs[::3]:
            for i in range(-1, 2):
                for j in range(-1, 2):
                    self.dot(x + i, y + j, WIRE2)
        if kind == 'rings':   # (behind a POKeMON: pda_bg.dat's turning rings)
            cx, cy = 60, 88
            for r, c in ((46, WIRE2), (37, G3), (26, WIRE2)):
                for j in range(-r - 1, r + 2):
                    for i in range(-r - 1, r + 2):
                        if abs((i * i + j * j) ** .5 - r) < .55:
                            self.dot(cx + i, cy + j, c)
            for x, y in ((14, 88), (106, 88), (60, 51), (60, 125), (34, 88), (86, 88)):
                self.box(x - 1, y - 1, 3, 3, G5)
                self.dot(x, y, G1)

    def head(self, title, search=False):
        """the case's top: gunmetal, the glass strip with the page's name, what B (and SELECT) do"""
        self.box(0, 0, W, 9, M2)
        self.box(0, 0, W, 1, M0)
        for y, c in ((1, M3), (2, M2), (3, M0), (4, M3), (5, M2), (6, M1), (7, M0)):   # (its pipes, left)
            self.box(0, y, 74, 1, c)
        for x in (62, 66, 70):
            self.box(x, 1, 2, 7, M1)
        self.box(74, 0, 1, 9, M0)
        self.cut(75, 1, 20, 8, M4, 2, 'b')
        self.cut(76, 2, 18, 7, M3, 2, 'b')
        for x in range(98, 166, 4):   # (the grille)
            for y in (2, 5):
                self.dot(x + (y == 5) * 2, y, M0)
                self.dot(x + 1 + (y == 5) * 2, y, M1)
        self.box(170, 1, 60, 1, M4)
        self.box(170, 6, 50, 1, M1)
        self.cut(3, 8, 232, 18, M0, 3)
        self.cut(4, 9, 230, 16, M3, 3)
        self.cut(4, 9, 230, 15, M4, 3)
        self.cut(5, 10, 229, 14, M2, 3)
        self.box(13, 10, 214, 14, M0)
        self.box(14, 11, 212, 12, G1)
        for y in range(12, 23, 2):
            self.box(14, y, 212, 1, G0)
        self.cut(62, 24, 70, 3, M3, 2, 'cd')
        self.box(64, 26, 66, 1, M0)
        for x in (150, 155, 160, 165):
            self.box(x, 24, 3, 2, M1)
        self.box(196, 24, 24, 1, O1)
        for x, y in ((8, 12), (8, 20)):
            self.box(x, y, 2, 2, M0)
            self.dot(x, y, M5)
        for j in range(-4, 5):   # (the big screw)
            for i in range(-4, 5):
                if i * i + j * j < 18:
                    self.dot(233 + i, 9 + j, M0 if i * i + j * j > 10 else M5 if i + j < -1 else M4)
        for k in range(-2, 3):
            self.dot(233 + k, 9 + k, M1)
        if title == 'P*DA':   # (the star the font hasn't)
            w = self.text(20, 9, 'P')
            for shade in (1, 0):
                for j, row in enumerate(["...#...", "...#...", "#######", ".#####.", "..###..", ".##.##.", ".#...#."]):
                    for i, ch in enumerate(row):
                        if ch == '#':
                            self.dot(20 + w + i + shade, 13 + j + shade, INKS if shade else INK)
            self.text(28 + w, 9, 'DA')
        else:
            self.text(20, 9, title)
        x = 220 - self.width('CANCEL', 's')
        self.text(x, 9, 'CANCEL', 's')
        self.button(x - 11, 12, 'B', RED, REDL, (136, 16, 16))
        if search:
            w = self.width('SEARCH', 's')
            self.text(x - 20 - w, 9, 'SEARCH', 's')
            self.cut(x - 44 - w, 13, 22, 8, M0, 2)
            self.cut(x - 43 - w, 14, 20, 6, M4, 2)
            self.box(x - 39 - w, 16, 12, 2, M1)

    def foot(self, s):
        """the line at the bottom: what the cursor is on"""
        y = 140
        self.box(0, y, W, 17, G0)
        self.cut(10, y + 1, 220, 15, G2, 6, 'ab')
        self.box(16, y + 14, 208, 2, G1)
        for yy, flip in ((y - 1, False), (y + 16, True)):
            for k in range(5):
                x = k * 49 - 4
                bright = k > 2 if not flip else k < 2
                self.box(x, yy, 46, 1, G5 if bright else M3 if (k + flip) % 2 else G4)
        self.text(24, y + 1, s, 'n' if self.width(s) < 196 else 's')

    def glass(self, x, y, w, h, n=3):
        """a page's panel: a green frame round dark glass"""
        self.cut(x, y, w, h, M0, n)
        self.cut(x + 1, y + 1, w - 2, h - 2, G4, n)
        self.cut(x + 2, y + 2, w - 3, h - 3, G2, n)
        self.cut(x + 2, y + 2, w - 4, h - 4, G3, n)
        self.pane(x + 4, y + 4, w - 8, h - 8)

    def pane(self, x, y, w, h, c=G1):
        self.cut(x, y, w, h, M0, 1)
        self.box(x + 1, y + 1, w - 2, h - 2, c)
        self.box(x + 1, y + 1, w - 2, 1, G0)

    def scroll(self, x, y, h, at, size):
        self.box(x, y, 5, h, M0)
        self.box(x + 1, y + 1, 3, h - 2, G1)
        self.box(x + 1, y + at, 3, size, RED)
        self.box(x + 1, y + at, 1, size, REDL)

    def label(self, x, y, s, align='l', font='n'):
        self.text(x, y, s, font, LABEL, LABELS, align)

    def picture(self, pic, x, y):
        common.paste(self.im, pic, x, y)
        self.px = self.im.load()

    def dim(self):
        for y in range(27, H):
            for x in range(W):
                r, g, b, _ = self.px[x, y]
                self.dot(x, y, (r * 3 // 8 & ~7, g * 3 // 8 & ~7, b * 3 // 8 & ~7))


# ----------------------------------------------------------------------------------------------------------- the pages
def page_main(res):
    p = Pic()
    p.head('P*DA')
    rows = ['Snag List', 'Strategy Memo', "BRENDAN's e-mail", 'Cancel']
    for i, s in enumerate(rows):
        y = 38 + i * 24
        on = i == 2
        for r, c in ((6, G5 if on else G3), (3, G5 if on else G3)):
            for j in range(-r, r + 1):
                for k in range(-r, r + 1):
                    if abs((j * j + k * k) ** .5 - r) < .6:
                        p.dot(14 + k, y + 8 + j, c)
        p.dot(14, y + 8, G5 if on else G3)
        w = p.text(26, y, s)
        if on:
            for k in range(6):
                p.box(26 + w + 4 + k, y + 8 - k, 1, 2 * k + 1, G5)
            p.art(3, y - 3, NEW)
    # the owner: a gunmetal frame off the right edge
    x, y, w, h = 124, 34, 130, 100
    p.cut(x, y, w, h, M0, 8, 'ac')
    p.cut(x + 1, y + 1, w, h - 2, M4, 8, 'ac')
    p.cut(x + 2, y + 2, w, h - 4, M2, 8, 'ac')
    p.cut(x + 5, y + 7, w, h - 14, M0, 5, 'ac')
    p.cut(x + 6, y + 8, w, h - 16, G1, 5, 'ac')
    for k in range(5):
        p.box(188 + k * 7, y + 3, 4, 3, M1)
        p.box(196 + k * 7, y + h - 6, 4, 3, M1)
        p.box(x + 2, 66 + k * 5, 2, 3, M1)
    for sx, sy in ((x + 11, y + 4), (x + 11, y + h - 6)):
        p.box(sx, sy, 2, 2, M0)
        p.dot(sx, sy, M5)
    for j in range(-32, 33):   # (the POKe BALL in the glass)
        for i in range(-32, 33):
            r = (i * i + j * j) ** .5
            if (r < 32 and abs(j) > 2 and r > 11) or r < 7:
                if x + 7 < 214 + i < W and y + 8 < 76 + j < y + h - 9:
                    p.dot(214 + i, 76 + j, (8, 48, 32))
    p.picture(res['hero'].crop((8, 0, 56, 42)), 134, 42)
    p.text(184, 48, 'BRENDAN')
    p.text(184, 63, 'IDNo.02016', 's')
    p.box(132, 84, 108, 1, G3)
    for i, (a, b) in enumerate((('Poké Dollars', '¥48250'), ('Poké Coupons', '1200 pts'), ('Play Time', '31:07'))):
        p.text(134, 84 + i * 13, a, 's')
        p.text(236, 84 + i * 13, b, 's', align='r')
    p.foot('Read received e-mail.')
    return p


MAILS = [('LIST COMPLETED!', 'NETT FROM THE UNDER', 1, 0), ("WHO IS THIS?", 'BITT FROM THE UNDER', 1, 1),
         ('SHADOW PKMN LAB', 'MARCIA OF PYRITE TOWN', 0, 0), ('BAYLEEF TRAINER', 'SECC IN PYRITE TOWN', 0, 0),
         ('RECEIVE PHOTOS', 'NETT FROM THE UNDER', 0, 1), ('SHADOW POKéMON?', 'SECC IN PYRITE TOWN', 0, 0),
         ('GREETINGS', 'EAGUN OF AGATE VILLAGE', 0, 0)]


def page_mail(res):
    p = Pic()
    p.head("BRENDAN's e-mail")
    for x, f in ((3, False), (231, True)):   # (more pages: LEFT / RIGHT)
        p.art(x, 80, SIDE, f)
    p.cut(170, 28, 54, 12, G4, 4, 'ab')
    p.cut(171, 29, 52, 12, G2, 4, 'ab')
    p.text(218, 26, '1 / 12', 's', align='r')
    x0, xs, xt, x1 = 13, 31, 113, 227
    p.box(x0, 39, x1 - x0, 14, M0)
    for a, b in ((x0, xs), (xs, xt), (xt, x1)):
        p.box(a + 1, 40, b - a - 1, 12, G3)
        p.box(a + 1, 40, b - a - 1, 1, G4)
        p.box(a + 1, 50, b - a - 1, 2, G2)
    p.label((xs + xt) // 2, 38, 'Subject', 'c')
    p.label((xt + x1) // 2, 38, 'Sender', 'c')
    for i, (sub, who, new, photo) in enumerate(MAILS):
        y = 53 + i * 12
        on = i == 1
        p.box(x0, y, x1 - x0, 12, O2 if on else G3)
        for a, b in ((x0, xs), (xs, xt), (xt, x1)):
            p.box(a + 1, y + (0 if not on else 1), b - a - (1 if b < x1 else 2), 11 - on, O0 if on else G0)
        p.art(x0 + 3, y + 2, NEW if new else READ)
        if photo:
            p.art(x0 + 11, y + 6, PIC)
        p.text(xs + 4, y - 2, sub, 's', INK if new else (152, 200, 160))
        p.text(xt + 4, y - 2, who, 's', INK if new else (152, 200, 160))
    p.box(x0, 137, x1 - x0, 1, G3)
    for x, s in ((36, 'Sort'), (126, 'Alert Tone')):
        p.box(x, 142, 78, 14, G4)
        p.box(x + 1, 143, 76, 12, G1)
        p.text(x + 39, 141, s, align='c')
    return p


def page_read(res, photo=False):
    p = Pic()
    p.head("BRENDAN's e-mail")
    p.art(9, 33, READ)
    p.art(16, 39, PIC)
    for i, (a, b) in enumerate((('Subject', 'WHO IS THIS?'), ('Sender', 'BITT FROM THE UNDER'))):
        y = 28 + i * 14
        p.box(29, y, 151, 13, G4)
        p.box(30, y + 1, 45, 11, G3)
        p.box(30, y + 1, 45, 1, G4)
        p.box(76, y + 1, 103, 11, G0)
        p.label(52, y - 2, a, 'c')
        p.text(80, y - 1, b, 's')
    p.text(185, 26, 'Picture')
    p.button(202, 42, 'A', (0, 128, 112), (96, 216, 192), (0, 80, 72))
    p.glass(8, 56, 224, 90, 5)
    for i, s in enumerate(["It's BITT in THE UNDER.", 'BRENDAN, I caught you on film', "in an unbelievable scene that's",
                           'terrible and shocking.', "What's your problem?"]):
        p.text(20, 61 + i * 15, s)
    for k in range(4):
        p.box(217 - k, 135 - k, 1 + 2 * k, 1, RED if k > 1 else REDL)
    p.art(146, 149, UP)
    p.art(157, 149, UP, turn=True)
    p.text(170, 146, 'Prev/Next')
    if photo:
        p.dim()
        p.glass(45, 27, 150, 118, 6)
        p.picture(res['photo'], 56, 38)
        for x, f in ((39, False), (195, True)):
            p.box(x + 1, 62, 4, 48, G3)
            p.box(x + 2, 60, 2, 52, G4)
        p.button(98, 147, 'B', RED, REDL, (136, 16, 16))
        p.text(110, 144, 'Cancel')
    return p


SNAGS = [(335, 'MAKUHITA', 'MIROR B.PEON', 'TRUDLY', 2), (153, 'BAYLEEF', 'MYSTERY TROOP', 'VERDE', 1),
         (164, 'NOCTOWL', 'RIDER', 'NOVER', 1), (180, 'FLAAFFY', 'ST.PERFORMER', 'DIOGO', 2),
         (188, 'SKIPLOOM', 'RIDER', 'LEBA', 0), (195, 'QUAGSIRE', 'BANDANA GUY', 'DIVEL', 1),
         (0, '?????', '??????????', '', 0)]


def page_snag(res):
    p = Pic()
    p.head('Snag List')
    p.art(115, 28, UP)
    x, y, w, h = 12, 35, 216, 102
    p.cut(x, y, w, h, M0, 4)
    p.cut(x + 1, y + 1, w - 2, h - 2, G4, 4)
    p.cut(x + 2, y + 2, w - 3, h - 3, G2, 4)
    p.cut(x + 2, y + 2, w - 4, h - 4, G3, 4)
    p.box(60, y, 120, 2, M0)
    p.box(66, y + 2, 108, 1, G5)
    p.cut(17, 39, 84, 11, G1, 3)
    p.cut(105, 39, 110, 11, G1, 3)
    p.art(20, 40, BALL)
    p.label(38, 37, 'PKMN')
    p.label(114, 37, 'TRAINER')
    cols = ((17, 17), (36, 64), (102, 114))
    for a, b in cols:
        p.box(a - 1, 52, b + 1, 82, M0)
        p.box(a, 53, b - 1, 80, G0)
    for i, (sp, name, kind, who, state) in enumerate(SNAGS):
        yy = 53 + i * 11 + (i > 0)
        on = i == 1
        for a, b in cols:
            if on:
                p.box(a, yy, b - 1, 12, O2)
                p.box(a + 1, yy + 1, b - 3, 10, O0)
            elif i and i != 2:
                p.box(a, yy, b - 1, 1, G2)
        if state:
            p.art(21, yy + 1, BALL if state == 2 else DARKBALL)
        ink = INK if sp else (96, 152, 112)
        p.text(40, yy - 2, name, 's', ink)
        p.text(106, yy - 2, (kind + ' ' + who).strip(), 's', ink)
    p.scroll(218, 52, 82, 3, 22)
    p.art(115, 135, UP, turn=True)
    p.foot('Heart closed')
    return p


def page_snagged(res):
    p = Pic()
    p.head('Snag List')
    x, y, w, h = 12, 30, 216, 106
    p.cut(x, y, w, h, M0, 4)
    p.cut(x + 1, y + 1, w - 2, h - 2, G4, 4)
    p.cut(x + 2, y + 2, w - 3, h - 3, G2, 4)
    p.cut(x + 2, y + 2, w - 4, h - 4, G3, 4)
    p.cut(16, 34, 74, 68, M0, 4)       # (the picture's silver frame)
    p.cut(17, 35, 72, 66, M5, 4)
    p.cut(18, 36, 71, 65, M3, 4)
    p.cut(19, 37, 68, 62, M0, 3)
    p.cut(20, 38, 66, 60, (16, 40, 48), 3)
    for yy in range(39, 97, 3):
        p.box(22, yy, 62, 1, (16, 48, 56))
    p.picture(res[153].crop((0, 0, 64, 60)), 21, 38)
    p.cut(96, 34, 112, 16, M0, 5)
    p.cut(97, 35, 110, 14, G2, 5)
    p.cut(98, 36, 108, 12, G0, 5)
    p.text(108, 34, 'BAYLEEF')
    p.text(195, 34, '♀', ink=REDL, shadow=(96, 24, 24))
    p.cut(211, 35, 13, 13, M0, 3)
    p.art(213, 37, DARKBALL)
    for yy, a, b in ((52, 'TRAINER', 'MYSTERY TROOP VERDE'), (77, 'STATS', 'Heart closed')):
        p.cut(96, yy, 128, 24, M0, 3)
        p.box(98, yy + 1, 124, 10, G2)
        p.box(97, yy + 11, 126, 12, G1)
        p.label(102, yy - 1, a, font='s')
        p.text(106, yy + 10, b, 's' if len(b) > 14 else 'n')
    p.pane(16, 104, 208, 29)
    p.text(26, 104, 'SNAG succeeded in')
    p.text(26, 117, 'PHENAC CITY!')
    p.foot('Heart closed')
    return p


MET = ['CROCONAW', 'QUILAVA', 'MAKUHITA', 'BAYLEEF', 'NOCTOWL', 'FLAAFFY', 'SKIPLOOM']


def page_memo(res):
    p = Pic('rings')
    p.head('Strategy Memo', True)
    p.picture(res[153], 28, 58)
    p.label(172, 25, 'PKMN MET', 'c')
    p.text(217, 25, '48', align='r')
    x, y, w, h = 126, 40, 102, 97
    p.cut(x - 3, y, 14, 14, G2, 4)
    p.cut(x + w - 11, y, 14, 14, G2, 4)
    p.cut(x, y, w, h, M0, 5)
    p.cut(x + 1, y + 1, w - 2, h - 2, G4, 5)
    p.cut(x + 2, y + 2, w - 4, h - 4, G2, 5)
    for i, n in enumerate(MET):
        yy = 46 + i * 12
        if i == 3:
            continue
        edge = abs(i - 3)
        p.box(131, yy, 84, 11, M0)
        p.box(132, yy + 1, 82, 9, (G3, G2, G2, G1)[edge])
        p.text(142, yy - 2, n, 's', INK if edge < 3 else (144, 200, 152))
    p.cut(114, 80, 104, 15, M0, 5, 'ac')     # (the one the rings show)
    p.cut(115, 81, 102, 13, G5, 5, 'ac')
    p.cut(116, 83, 101, 11, G4, 5, 'ac')
    for k in range(3):
        for j in range(4):
            p.dot(119 + k * 4 + j, 87 - j, G1)
            p.dot(119 + k * 4 + j, 88 + j, G1)
    p.cut(134, 82, 80, 11, P0, 4)
    p.text(142, 79, MET[3])
    p.scroll(219, 46, 84, 30, 14)
    p.art(170, 40, UP)
    p.art(170, 131, UP, turn=True)
    p.foot('Display data on all POKéMON met so far.')
    return p


def chip(p, x, y, name, res):
    p.picture(res[name], x, y)


def page_memo_data(res):
    p = Pic('rings')
    p.head('Strategy Memo')
    p.picture(res[153], 28, 58)
    p.cut(116, 28, 118, 77, M0, 6)
    p.cut(117, 29, 116, 75, G4, 6)
    p.cut(118, 30, 114, 73, G2, 6)
    p.cut(121, 32, 108, 69, M0, 3)
    for j in range(67):
        c = G1 if j < 8 or j > 59 else G2 if j < 18 or j > 49 else (0, 72, 16)
        p.box(122, 33 + j, 106, 1, c)
    p.text(127, 31, 'BAYLEEF')
    p.text(222, 31, 'No153', 's', align='r')
    p.text(127, 43, 'LEAF POKéMON', 's')
    p.picture(res['type'], 127, 58)
    for i, (a, b) in enumerate((('ABILITY', 'OVERGROW'), ('HT', "3'11”"), ('WT', '34.8 lbs.'))):
        yy = 68 + i * 10
        p.text(127, yy, a, 's', LABEL, LABELS)
        p.text(170, yy, b, 's')
    # the little beige pad with its orange screen
    p.cut(128, 106, 96, 52, M0, 5)
    p.cut(129, 107, 94, 50, BEIGEL, 5)
    p.cut(130, 108, 93, 49, BEIGED, 5)
    p.cut(130, 108, 91, 47, BEIGE, 5)
    p.cut(135, 110, 82, 36, M0, 3)
    p.cut(136, 111, 80, 34, O1, 3)
    for i, s in enumerate(('Detail', 'View', 'Size')):
        yy = 112 + i * 11
        p.box(138, yy, 76, 10, O3 if i == 0 else O2)
        p.text(152, yy - 3, s, ink=(56, 16, 0), shadow=O3 if i else (248, 184, 104))
        if i == 0:
            for k in range(4):
                p.box(143 + k, yy + 2 + k, 1, 7 - 2 * k, RED)
    p.button(140, 147, 'A', (0, 128, 112), (96, 216, 192), (0, 80, 72))
    p.text(152, 144, 'OK', 's', (56, 48, 24), BEIGEL)
    return p


def page_search(res):
    p = Pic()
    p.head('Search')
    p.cut(8, 30, 130, 82, M0, 5)
    p.cut(9, 31, 128, 80, G4, 5)
    p.cut(10, 32, 126, 78, G2, 5)
    p.cut(13, 34, 120, 74, G1, 3)
    for i, (a, b) in enumerate((('Name', 'ABC'), ('Color', 'Green'), ('Type', 'None'), ('Order', 'A to Z'), ('OK', ''))):
        yy = 37 + i * 14
        on = i == 1
        p.cut(16, yy, 42, 12, M0, 2, 'd')
        p.cut(17, yy + 1, 40, 10, O3 if on else O1, 2, 'd')
        p.text(37, yy - 2, a, ink=WHITE, shadow=O0, align='c')
        if b:
            for k in range(4):
                p.box(62 + k, yy + 2 + k, 1, 7 - 2 * k, O3 if on else O1)
            p.text(72, yy - 2, b, ink=INK if b != 'None' else (112, 168, 128))
    p.glass(8, 117, 130, 36, 4)
    p.text(20, 126, 'List by body color.')
    p.glass(144, 30, 88, 123, 5)
    for i, s in enumerate(('None', 'Red', 'Blue', 'Yellow', 'Green', 'Black', 'Brown', 'Purple')):
        yy = 37 + i * 13
        if i == 4:
            p.box(149, yy + 1, 78, 13, O2)
            p.box(150, yy + 2, 76, 11, O0)
            for k in range(4):
                p.box(154 + k, yy + 4 + k, 1, 7 - 2 * k, O3)
        p.text(164, yy, s)
    p.art(184, 27, UP)
    p.art(184, 151, UP, turn=True)
    return p


PAGES = [('main', page_main), ('mail_list', page_mail), ('mail', page_read), ('mail_picture', lambda r: page_read(r, True)),
         ('snag_list', page_snag), ('snag_data', page_snagged), ('memo_list', page_memo), ('memo_data', page_memo_data),
         ('memo_search', page_search)]


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        sys.exit(1)
    src, exp, out = sys.argv[1:4]
    os.makedirs(out, exist_ok=True)
    tr = Image.open(os.path.join(exp, 'trainers.png')).convert('RGBA')
    ty = Image.open(os.path.join(exp, 'types.png')).convert('RGBA')
    res = {'hero': tr.crop((0, 71 * 64, 64, 72 * 64)), 153: common.creature(exp, 153),
           'photo': mail.photo_image(src, mail.PHOTOS[0]).convert('RGBA'), 'type': ty.crop((0, 12 * 16, 32, 12 * 16 + 12)) if ty.width == 32 else ty}
    pics = []
    for name, make in PAGES:
        im = make(res).im.convert('RGB')
        im.save(os.path.join(out, name + '.png'))
        pics.append(im)
    gap = 6
    sheet = Image.new('RGB', (3 * W + 4 * gap, 3 * H + 4 * gap), (24, 24, 24))
    for i, im in enumerate(pics):
        sheet.paste(im, (gap + i % 3 * (W + gap), gap + i // 3 * (H + gap)))
    sheet.resize((sheet.width * 2, sheet.height * 2), Image.NEAREST).save(os.path.join(out, 'sheet.png'))


if __name__ == '__main__':
    main()
