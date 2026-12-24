# ORRE's parity with Pokémon Colosseum

The user (2026-11-11): "Be certain that scenes occur with parity to Colosseum's original scenes: every Shadow
Pokémon, every cutscene, every line of dialogue. And be certain that the MOéMON / POKéMON text swaps are respected."
And, the same day, of the walking tests: "It makes me suspicious that a walking playthrough ever truly succeeded."

This file is the ledger: what has been checked against the disc, how, and what is still open. Checks that only a
walk can make are not ticked here until a walk with plain key presses (no planner) has made them.

## How each thing is checked

| What | How | State |
|---|---|---|
| Every battle's teams | `mp orreaudit` (src/orre/orre_battle.c Orre_BattleAudit): every Colosseum battle's opponents and each POKéMON as the game builds it | 566 battles, 1738 POKéMON, none left out |
| Every Shadow Pokémon | the same audit: each Shadow slot built as its Shadow row (species, an opponent's Shadow record) | 111 slots made, all 48 Shadow rows met |
| Shadow Pokémon in a real battle | scenario `orre_first_shadow` (the Mayor's house scene, FOLLY, TRUDLY's MAKUHITA: the aura, RUI's call, the snag) | passes (1.189.6) |
| Every line the scripts say | every message id a room's script names (std054_characterTalk, winMsgOpenField...) looked up in orre/orre_text.pak | 1843 ids named outright; 7 were missing (sung lines, below), 0 now |
| Lines dropped by the converter | tools/orre/build_text.py: every line of the disc not in the pack, by its letters | 521 dropped, all Japanese; 12 English ones restored |
| The word for the creatures | ORRE's text carries Kai's word (MOéMON); OPTIONS > CREATURES swaps it as it's printed (src/mp/mp_textopts.c, every text printer) | pack: 0 lines with POKéMON spelled out; ORRE's C strings: 2 fixed (below) |
| Script commands | every native a room's script calls against src/orre/orre_vm.c's switch and its quiet list | below |
| Every room reached, every door | scenarios orre_all_maps, orre_all_doors, orre_all_places | pass; **but they use the tests' planner: see "What the walking tests did not prove"** |
| The story in order | orre_story_walk / orre_story_chain (hours; by flags) | to PYRITE so far; not a parity proof yet |

## Found and fixed by this audit (2026-11-11)

- **Scenes that begin as a room is entered never played** (1.189.6): a room was entered a frame before its map
  loaded and restarted by the load; the scene had set its first flag by then. The Mayor's house scene (FOLLY, TRUDLY,
  the first Shadow Pokémon) was the one found; any room opening with a scene was at risk.
- **No story trainer's Shadow Pokémon was Shadow in battle** (1.189.6): its record was dropped as the battle began.
- **RUI never called out a Shadow Pokémon** (1.189.6): not built. Now Colosseum's lines (0x7729 / 0x772A in battle
  17, else 0x7717 until flag 0x9A0, then 0x770A). Since 2026-12-23 once per Shadow Pokémon ever, as Colosseum, with
  "Why don't you have any POKé BALLS" (0x772B).
- **Twelve English lines were dropped as Japanese** (1.189.7): they hold the wave dash of a sung line ("Oh, thirty
  long years of cranking gears ～♪"): PYRITE's windmill man (20496, 20535, 23271, 23272), 20991, TERL's 21148, the
  KIDS GRID song 23383 and five no script names outright. Kai's font has no note: the tail is "…".
- **RUI's "That's not a SHADOW POKéMON!" lines were written out in C** with POKéMON spelled, whatever the option
  (1.189.7): they're Colosseum's own lines from the pack now (0x7702 / 0x7716). The boat's "There's a SHADOW ...
  with you" (Kai's own line: the boat is Kai's) uses Kai's word.
- **Doors** (1.189.4 / 1.189.5): Colosseum's 154 doors were walls for good, and their models looped their opening.
- **Two floors in one tile** (1.189.7): see below.
- **RUI's naming was skipped** (1.189.8): PHENAC's scene calls menuNameEntryOpen(1, 0) once she's out of the sack;
  it was taken for the hero's name and passed over. It opens Kai's naming screen under Colosseum's "Her name is..."
  (15688) now; the name is kept with the story (56 of Kai's flags from 0xF40: orre_text.c Orre_PartnerName) and
  `{rui}` in the text pack is a slot, not the letters RUI (tools/orre/build_text.py).
- **RUI was invisible from the sack until she joined** (1.189.8): the scene places and shows character 101, who was
  no one until std035_setPartnerFollowing. She is a scene person before that (orre_npcs.c Of), the follower after.
- **A scene's second part let the player walk** (1.189.8): when the thread holding the player let go or ended while
  another still held them (a room's loop back to stepping the player while the scene it started plays on), the
  field was given back. The hold passes on now (orre_vm.c PassHold).
- **Sprites under a scene's camera** (1.189.8): feet were drawn 8 lines under the spot stood on, whatever the camera
  (the GBA's rule): into the ground under a low camera. A card stands 6 units toward the field's camera from its
  tile's middle with its feet there (Platinum's rule, o3d.c FEET_Z), from any camera.

- **A room's opening scene could be walked out of** (1.190.10 / 1.190.11): a scene only had the player once Kai's
  hold script ran, a frame or more after it asked, and a script of Kai's ending under it gave the controls back
  (1.190.10: orre_vm.c HoldLock locks them the moment a scene takes the player). And a room's scripts don't run
  while it fades in, so a scene its main loop opens with (the OUTSKIRT STAND's diner: the camera's shot and the TV's
  news come before its first heroMoveMain) left the player free through the whole fade: the opening could be broken
  there (1.190.11: the player waits from a room's first frame until its loop first steps them, as Colosseum's
  player does: LoopNotStarted, Orre_Vm_Warped).

- **A follower's legs were cut off at the ground** (1.190.10 / 1.190.12): a PMD picture was drawn from the sprite's
  flat-map spot (1.190.10: it goes with the 3D placing, sprite.c gMpPlaceDx), and any sprite line under its feet
  line was put under the ground by the card's slope (1.190.12: o3d.c OamHidden, lines under the feet lie at the
  feet's depth). Checked by a look at PHENAC with each follower style: the one kind of ORRE run made here, a
  picture of a reported fault.

- **Going up stairs, everyone sank into them** (1.190.13): where the ground runs on under a flight of stairs a tile
  has both heights, and the nearest to where a sprite stood was the ground at the first step (no distance at all
  against a step's rise), so it stayed on that level all the way up; going down the steps were the nearer all the
  way. A floor with another less than a person's height over it isn't stood on (o3d.c TileHeight, HEADROOM).
  Seen and checked on the stairwell to PHENAC's stadium, old choice against new (MOEMON_ORRE_NO_HEADROOM=1).

- **A snag in a Double Battle caught the wrong POKéMON** (1.190.13; first tried in 1.189.9, which only moved the
  ball's odds): the hand-over, the POKéDEX, the nickname and the throw's animation all took the battler straight
  across from the thrower, and the catch's EXP script between the throw and the hand-over pointed gBattlerTarget at
  the player's own, so the snag's removal ran on the wrong one too. The throw keeps its own target now
  (battle_script_commands.c sMpCatchBattler / MP_CatchBattler) and every step of the catch uses it: a snag is a wild
  catch of that one POKéMON (the user's rule). Played: a Double Battle, the partner knocked out, the ball at the
  Shadow MAKUHITA: caught, in the party.
- **Every trainer had the stand-in's picture** (1.190.13): only test scripts ever named a battle's person. A trainer
  record's model number (+ 0x13) now picks the field character of the same kind (orre_battle.c sTrainerLook: by
  class and named owners, a best match, not Colosseum's battle models themselves).
- **A room's quiet stayed on through scenes and battles** (1.190.13): the scripts' std109 was the whole mix's master
  volume. It is the room's song's own level while walking about (orre_musyx.c Heard / OrreSound_Loud).

## Area by area (the user, 2026-11-11: "one area at a time")

Read from the disc's scripts (tools/orre/gsvm.py), not from a run: the user tests ORRE.

| Area | Rooms | Script commands | Found |
|---|---|---|---|
| OUTSKIRT STAND | S1_out, S1_shop_1F | all run or deliberately quiet (21 quiet: sounds' details, look-at; map objects' animations and mail run since 2026-12-23) | the diner's TV scene walked out of during the fade (fixed, above) |
| PHENAC CITY | M1_* (13 rooms) | all run or quiet but the e-Reader room's and the PC basement's link commands (closed: the hardware's, Kai's co-op) | town POKeMON's cries (scriptSetPokemonNakigoe) were silent and fadeEffectGetRandom gave 0 every time, in every area (1.190.12); open: what peopleSetFlagsByIndex's bits 2 / 16 / 32 / 1792 do (quiet now) |

## What the walking tests did not prove

The user could not reach PHENAC's stadium: the walk round the fountain was cut on both sides of the stairs. The
tests "passed" there because the tests' walker plans a route on the tile grid and takes any that exists: it took a
one-tile sidestep at the north-west and, when that was gone, a way round through a glass door. A player sees a wide
paved ring and an invisible wall. **A route existing is not the same as the place being walkable as it looks.**

The cause was in the floor builder (tools/orre/grid.py _reach): a tile's floor height was its lowest one for the
whole tile, so where a raised walk and the basin 13 units below share tiles the walk was a drop. Fixed by taking the
floor's own heights under each fine cell wherever levels meet.

What follows from it, for every later check:
- a place is only "walkable" when it is crossed by plain key presses in the direction a player would hold
  (scenario `orre_phenac_ring`; more to be added per town as each is walked);
- tools/orre/grid_check.py compares the tiles with the fine flood, so it shares the flood's mistakes: it could not
  have caught this. A check of the flood itself against Colosseum's floor is still wanted.

## What lives outside the scripts (2026-12-23)

The command audit read the rooms' scripts only, and missed what Colosseum keeps in its engine's tables:

- **Treasures** (common_rel .data 1163180: 62 rows): the chests, sparkles and EIN's FILES. Story items lie in them
  (the JAIL KEY, the ELEVATOR KEY, the MACHINE PART, the DATA ROM...), so the story could not be finished without
  them. src/orre/orre_treasure.c, the give sequence in src/orre/orre_seq.inc.c. Each one was checked against its map's
  grid: a walkable tile beside every one, and no chest closes off part of a room.
- **Key slots** (floor events of kind 4 and native 208): the locked doors and machines an item opens. They queue the
  items that work (native 17); the player picks one of theirs, at the slot or from the BAG in front of it
  (orre_vm.c UsesHere, item_use.c ItemUseOutOfBattle_OrreKey), and its script runs (AutoEvent).
- **Colosseum's own items** are Kai items 891-920 (tools/orre/gen_items.py; src/orre/orre_items.c).
- **The engine's sequences** (84-87): the NAME RATER, the DAY-CARE, the MOVE DELETER, TAILLOW's BERRIES
  (orre_seq.inc.c, from the decomp's etctool.c), and MT. BATTLE's COUPON EXCHANGE (src/shop.c MP_Shop_Coupons).

These were built from the disc and the decomp and compiled; no ORRE run was made of them (the user tests ORRE).

## Script commands the game doesn't run yet

Used by room scripts and not converted (the rest are run or deliberately quiet: sounds' details, people's skeletal
animations, lights):

| Native | Where | What it is | Plan |
|---|---|---|---|
| 203-207 DNA samples | the labs, PYRITE, REALGAM | the e-Reader's DNA samples (Japan's game) | closed: not in the English game |
| 200, 201, 202, 207, 212, 213, 215, 220 | M1_carde_1, D1_labo_B1 | the e-Reader room, the GBA link | closed: the hardware's |
| 128, 198, 235 | M1_pc_B1 | trading / battling over the GBA link, its save menu | closed: Kai's own co-op |
| 16, 20, 21, 23, 24, 26, 27, 240 | menu scripts | Colosseum's own menus | Kai's menus |

## Built 2026-12-23 and 24
Looked at in pictures: the opening and the arrival, the train both ways, lifts (a scripted one, the SHADOW LAB's both
ways), PYRITE's and AGATE's opening scenes, every room standing still with its new materials, someone wandering in PHENAC's POKéMON CENTER, the RELIC STONE's shimmer.
The ending too, from the staff roll to the diner and the save (`mp orrestory 1144`, `mp orreroll`).


- The opening with its cast, the arrival at the OUTSKIRT STAND by bike, the bike ride between places.
- What scripts move: lifts, the UFO, HO-OH, EVICE's helicopter, machines, the train between THE UNDER and the LAB (its
  ride went to a room that isn't a map, so the story stopped there: found and fixed).
- The finale: NASCOUR's and EVICE's battles, the helicopter, HO-OH, the staff roll, the story's "over" flag.
- The P★DA's e-mail (scenes waited for mails that never came), the world map's leaving script (the same).
- People wandering, turning and walking their rounds; the RELIC STONE's shimmer (241).
- RUI's call once per Shadow Pokémon ever; 0x772B.
- A closed message no longer stays over the next shot.
- Colosseum's materials: texture layers, reflections, tints, moving colours, added and glass-like light, its own colour
  strength (rooms were washed out; AGATE's water was grey, the casino's floor plain).
- Every lift's doors stand shut and open for the player (they opened and shut without end).

## Still to do for parity

1. The user walks the story (ORRE's tests are the user's); every place found cut, blocked or wrong goes here.
2. The TVs' pictures move in Colosseum (the programme's model animates); here each is a still (1.189.9:
   tools/orre/tv.py draws them as the pack is built; o3d.c O3D_TvSet, orre_vm.c natives 171 / 211).
3. The P★DA's own screen (SNAG LIST, STRATEGY MEMO, mail sorting): a mock-up for the user first.
