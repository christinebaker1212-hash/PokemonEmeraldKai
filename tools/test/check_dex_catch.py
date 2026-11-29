#!/usr/bin/env python3
"""dex_catch_levelup: the caught POKéMON's MOéDEX page after a level-up from the catch's EXP, and the battle after it.
  dexpage: no words at the screen's left edge (past the frame, x 4-13: the description starts 18 pixels in; shifted,
           its lines' ends wrapped round to x 0-14)
  after:   right of the caught POKéMON (x 160-200, y 70-100) only the background's own colours, as at its right edge (no HP
           box drawn over it)"""
import os
import sys

from PIL import Image

d = sys.argv[1]


def load(name):
    for ext in ('png', 'bmp'):
        p = os.path.join(d, '%s.%s' % (name, ext))
        if os.path.exists(p):
            im = Image.open(p).convert('RGB')
            return im.resize((240, 160), Image.NEAREST) if im.size != (240, 160) else im
    sys.exit('no %s shot' % name)


page = load('dexpage')
ink = [(x, y) for y in range(100, 158) for x in range(4, 14) if sum(page.getpixel((x, y))) < 300]
after = load('after')
cols = {after.getpixel((x, y)) for y in range(70, 100) for x in range(160, 200)}
edge = {after.getpixel((x, y)) for y in range(70, 100) for x in range(210, 236)}
print('dexpage: %d dark pixels at the left edge; after: %d colours right of the POKéMON not the background\'s'
      % (len(ink), len(cols - edge)))
sys.exit(0 if not ink and not cols - edge else 1)
