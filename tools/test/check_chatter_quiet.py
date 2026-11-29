#!/usr/bin/env python3
"""chatter_quiet: the saying from a quiet PC microphone reaches at least 12 of its 16 steps, and starts with the voice
(heard from 1.3 to 1.6 seconds in: the test voice's word starts at 1.44)"""
import re
import sys

log = open(sys.argv[1] + '/a.log', errors='replace').read()
steps = re.search(r'chatter: the saying reaches (\d+) of 16 steps', log)
onset = re.search(r'microphone: the voice from (\d+) ms', log)
print('steps %s, voice from %s ms' % (steps and steps.group(1), onset and onset.group(1)))
sys.exit(0 if steps and int(steps.group(1)) >= 12 and onset and 1300 <= int(onset.group(1)) <= 1600 else 1)
