# Shadow Pokémon in ORRE: the design

Settled before any of ORRE's story (the user, 2026-11-07: "we should figure out Shadow Pokemon and how they should work
before working on any part of the story"). Nothing here is built yet. The user's decisions come first; then how
Colosseum does it (from the decomp and the disc), how that maps onto Kai, and what is still open.

## The user's decisions (2026-11-07)
1. **Colosseum 1:1.** Colosseum's 48 Shadow Pokémon with their own data, Shadow Rush the only Shadow move, Hyper Mode
   (not XD's Reverse Mode), the game's own heart gauge rates, purification at AGATE VILLAGE's Relic Stone. No XD extras.
2. **They can't leave ORRE until purified.** No voyage out with one in the party, no withdrawing one from a PC outside
   ORRE. ("Shadow Pokémon in Orre only", ORRE_DECISIONS.md, made exact.)
3. **No battles or trades but ORRE's own until purified.** No PvP / link battles, no POKéMON STADIUM, BATTLE SIMULATOR,
   BATTLE FRONTIER or other facility; no trades of any kind (co-op trades, the shared PC, the phone app's trades by
   mail). Co-op story battles in ORRE are fine.
4. **Co-op snagging: the first to snag gets it.** One Shadow Pokémon in the battle; whoever's ball catches it first keeps it.
5. **More Shadow Pokémon by GENERATION.** At GENERATION 3 it is exactly Colosseum's 48. From GENERATION 4 up, Cipher's
   trainers (Peons, Admins, the Shadow-using bosses: never ordinary ORRE trainers, never other regions) also carry
   Shadow Pokémon of the newer generations, **added on top** of Colosseum's team (as TEAM PADDING adds a member): no
   team loses one of Colosseum's own Shadow Pokémon.
6. **A missed Shadow Pokémon gets a second chance later** in ORRE: none is lost for good.
7. **Purification: Colosseum's ways, and the MOéMON GARDEN too.** Battling, walking, CALL, the scents, the day care
   and AGATE's Relic Stone as Colosseum has them, plus time in Kai's Garden (in ORRE) opening the gauge.
8. **Shadow Pokémon act darkly in the A-Life** (the user, 2026-11-07: "this will supercede the expectation that Shadow
   Pokemon do not act in a negative way"): negative personality traits are amplified and new ones introduced; they can
   be clingy, selfish, hateful, annoyed, mean and so on, and it lessens as purification nears its end (below,
   "In the A-Life").

## Built so far (in the order docs/ORRE_HANDOFF.md gives)
- **S1, the data** (2026-11-07): tools/orre/shadow_data.py reads Colosseum's Shadow table, its trainers' Pokémon, the
  DP sources, the natures' rates and the rate ratios from common_rel into src/data/orre_shadow.h (48 Shadow Pokémon,
  MAKUHITA to TYRANITAR; species, moves and items are Kai's numbers already: Colosseum keeps Gen 3's). Nature, gender
  and IVs of 255 are chosen when met. Only the three Johto starters have a second trainer (Colosseum's own second
  chance). Rerun after a new rip.
- **S2, the heart gauge** (2026-11-07): src/orre/orre_shadow.c (include/orre_shadow.h): each Shadow Pokémon's record
  (personality + OT ID: Colosseum id, DP in hundredths as the game keeps it, its step count, stored EXP, room for the
  A-Life's traits) in "<save>.orre" with Colosseum's story flags (src/orre/orre_story.c: saved at last), written when
  the game saves and kept with its backups; Orre_Shadow_Drop (the six sources), the gauge's level 0-7,
  Hyper Mode's and CALL's chances by nature and level, the walking / day care step counts (field_control_avatar.c).
  `mp shadow make|drop|steps|stepcount|purify|reload|table`; test shadow_gauge (tools/orre/check_shadow.py recomputes
  every value from the table).
- **S3a, battles** (2026-11-07): MOVE_SHADOW_RUSH (912, after the Maker's slots; Colosseum's row: 90 power, 100
  accuracy, 5 PP, NORMAL, contact, recoil a quarter; Colosseum's name and description from common_rel's description
  messages at .data + 0x647B4; a violet TAKE DOWN in Kai's 2D animations; never copied by METRONOME / MIMIC / SKETCH;
  a Gen 3 move to the GENERATION). In battle a Shadow Pokémon's moves are Colosseum's (pokemon_data.c
  pokemonBiosGetPokemonWazaPtr): slot 0 SHADOW RUSH, slot 1 "????" until the gauge's level 2, slot 2 until 4, slot 3
  until 5; its own moves and PP are never written over (battle_controller_player.c Copy / SetPlayerMonData). The
  battling drop once a battle, the first time it's sent out; no EXP of its own: none at levels 0-2, stored from level
  3 (battle_script_commands.c Cmd_getexp). Test shadow_battle (tools/orre/check_shadow_battle.py). Solo battles only for
  now: in co-op the master's game doesn't know a partner's Shadow Pokémon yet (their records are in their own sidecar).
- **S3b, HYPER MODE and CALL** (2026-11-07): SHADOW RUSH has its own effect (EFFECT_ORRE_SHADOW_RUSH: EFFECT_RECOIL's
  hit, then `gen4 ORRE_HYPER_ROLL`: modes 200 on go to Orre_Shadow_BattleCommand): a Shadow Pokémon not asleep and not
  already in it enters HYPER MODE by its nature's chance at the gauge's level (Colosseum's words, fight.msg 0x771B).
  In HYPER MODE (kept in its record past the battle; a faint ends it) SHADOW RUSH crits 9 times in 10 (critcalc) and any
  other order may be ignored (battle_util.c IsMonDisobedient -> Orre_Shadow_HyperDisobedience) by the nature's six
  chances (common_rel's natures + 0x0B .. + 0x10, now in the table): a move of its own choosing, attacking the opposing
  trainer, attacking you, hitting itself (power 40), too confused to act, trying its item; each with Colosseum's
  words (two text ids STRINGID_ORRE_TEXT / _TEXT2 whose words the Shadow code picks). CALL is the fourth command in
  ORRE's trainer battles (RUN's place: no running from trainers there either): a turn action (HandleAction_Run ->
  Orre_Shadow_Call): in HYPER MODE it brings the Pokémon round by the CALL chance (and the gauge's CALL drop) or "It's
  no good! It's ignoring orders!"; it wakes a sleeper; else "...failed to hear!" (a Shadow Pokémon) or "It's not
  listening!". Snag fixes (2026-11-11, checked by single, double and full-party snags): the snag's battle script
  ends with `end` (the fainted check after an action, as after a KO: the next Pokémon comes out at once, the last one
  snagged ends the battle on the spot; with `finishaction` the turn played on around an empty place); a ball chosen
  in the BAG with no Shadow Pokémon out to snag isn't thrown (item_use.c: RUI's line, Orre_Shadow_BallRefusal; the
  ball and the turn kept, as Colosseum's fight_menu.c). With two Shadow Pokémon out, a ball from the BAG opens the target picker (co-op wild's: battle_controller_player.c MpSnagPicker; "Throw it at which one?", B puts the ball back) and the throw goes to the one picked (gMpCoopBallTarget, read by Cmd_handleballthrow). Since 2026-11-11 (the user's choices): Friendship adds up to 25 (friendship * 25 / 255) to the CALL
  chance out of HYPER MODE; a Shadow Pokémon neither in HYPER MODE nor asleep has its ACCURACY raised a stage (Pokémon
  XD's rule; "failed to hear!" only at +6); a Pokémon that isn't Shadow answers by its Friendship: under 70 "It's not
  listening!", from 70 it wakes and snaps out of confusion, from 150 its ACCURACY rises too, from 220 it's also cured
  of a poisoning, burn, paralysis or freeze (each a line of the battle's own words after "eagerly responded to the
  call!": orre_shadow.c CallAdd). Tests shadow_hyper, shadow_call. Not yet: a held item actually used in HYPER MODE (Colosseum uses some
  BERRIES), "won't accept an item" (0x770B).
- **S3c, the aura** (2026-11-07): src/orre/orre_aura.c draws it over the finished frame (sdl2.c VDraw, like the
  ASTRAL BALL's effects): a dark halo hugging the Pokémon's outline and tongues of dark smoke licking up from its tops
  (a smooth noise scrolled upward), violet at their edges with bright flickers, wisps torn from them; never over the
  Pokémon itself (it comes from behind), found by its sprite palette's colours so the send-out's growing and a move's
  shake are followed. Faint while a Shadow Pokémon is out; a burst where Colosseum plays its aura
  (fightOutPokemonDarkPokemonEffect): sent out (the first frame its picture is on screen), entering HYPER MODE,
  ignoring orders, and the turn's end in HYPER MODE; crimson and stronger in HYPER MODE. The turn's end follows
  _fightCheckDarkPokemonAppear: "...is in HYPER MODE!" (0x771C) with the aura flaring, or 1 time in 256 it comes to
  its senses on its own (0x771E) (battle_gen4.c G4E_ORRE -> Orre_Shadow_EndTurn). Either side's Shadow Pokémon shows
  it (an opponent's once Cipher's are built: Rui's "black aura" lines 0x770A / 0x7717 go with them). Test
  shadow_aura (tools/orre/check_shadow_aura.py).
  The user (2026-11-07): "never cover up UI elements like the opponent's health with it! Hyper mode should also make
  it more violent": the healthboxes (both halves, the HP bar) are never drawn over (orre_aura.c MarkUi); HYPER MODE
  throbs, flares up at random, shakes, its flames thinner, jagged, taller and racing up, wisps and sparks thrown up hard.
- **S4, the opponents' Shadow Pokémon and snagging** (2026-11-07, the machinery; ORRE's trainers come with the story):
  Orre_Shadow_MakeEnemy builds a trainer's POKéMON as Colosseum's Shadow Pokémon from its own data (the trainer
  Pokémon table's row: species, level, nature, IVs, EVs, moves, friendship, Ability slot; the trainer's OT, made with it:
  it's part of the data's key) and gives it a record for the battle (REC_ENEMY: never saved, the next battle drops it).
  Its gauge is full, so only SHADOW RUSH shows (the opponent's controller overlays it as the player's does, and keeps
  its own moves' PP); its aura shows. Snagging needs the SNAG MACHINE (Colosseum's hero has it from the start; here
  Kai's ORRE flag 0xFFF, ORRE_FLAG_SNAG_MACHINE, for the story to set): a ball at a trainer's Shadow Pokémon isn't
  blocked (the L quick throw offers it too), its catch rate is the Shadow table's; caught, "Gotcha!", its catch EXP,
  it goes to the party or the PC as the player's Shadow Pokémon (its record moves over: its OT is the player's now; the
  POKéDEX knows it; no nickname while Shadow) and it leaves the battle as if it had fainted (no faint EXP): the trainer
  sends out the next one, or has lost (battle_scripts_2.s BattleScript_OrreSnagged, ORRE_SNAGGED). A ball at one that
  isn't Shadow, with the SNAG MACHINE in ORRE: RUI's "No, wait! That POKéMON doesn't have a black aura!" (0x7716,
  before flag 0x99F) or "No! Stop! That's not a SHADOW POKéMON!" (0x7702). Tests: `mp shadow foe SLOT ID` makes the
  next trainer battle's POKéMON Shadow; scenario shadow_snag. **In the story (2026-11-11, 1.189.6)**: a story
  trainer's team is built before its battle starts (orre_battle.c SetTrainer), and the battle's start dropped every
  opponent's record (PurgeEnemies), so no story trainer's Shadow Pokémon was Shadow in battle (no aura, no snag); the
  records made for the coming battle are kept now (REC_FRESH). RUI's words when an opponent's Shadow Pokémon comes
  out (Orre_Shadow_AuraCall, from the switch-in effects in battle_main.c / battle_script_commands.c; once a battle
  each, with RUI along: ORRE_FLAG_RUI_FOLLOWS): Colosseum's battle 17 (TRUDLY in the Mayor's house, the first)
  0x7729 then 0x772A; else 0x7717 until flag 0x9A0, then 0x770A (the decomp's fight_range_exact_8022DCB8.c; it
  says them the first time ever each is seen (its record's 0xD1): here each battle). Scenario orre_first_shadow
  (the Mayor's house scene, FOLLY, TRUDLY, RUI's call, the snag). Not yet: RUI's "Why don't you have any POKé
  BALLS" (0x772B) in that first battle, Colosseum's own ball-shake lines (0x7710-0x7712, 0x7718) in ORRE, co-op
  (first snag wins: decision 4).
- **S5, purification at the RELIC STONE** (2026-11-07): the special Orre_RelicStone (waitstate; party_menu.c) opens the
  party menu; a Shadow Pokémon whose heart is open (level 6) is purified as reliveCeremonyAll does: its record goes (its
  own moves show again, its own colours), friendship up 70, the NATIONAL RIBBON, Colosseum's words (M3_shrine_1F_rl.msg
  15120 "...opened the door to its heart! ...regained the move X!" with its first move, 15115 the EXP, 15116 the
  RIBBON), then the EXP it stored given back level by level through the RARE CANDY climb (sMpCandy.relic: its moves
  at each level, one stats window, evolution last, as _expRecover). One not ready: "It won't have any effect." The
  RELIC STONE's own script (M3_shrine_1F: 15118 "This is a mystical relic...", 15119 "There's a POKéMON that may open
  the door to its heart!") calls it once ORRE's scripts are converted. Not yet: the nickname offer (15117; Kai's
  summary RENAME works meanwhile), Colosseum's pool of friendship gained while Shadow, the purification scene's
  particles. Tests: `mp shadow exp SLOT N`, `mp shadow relic`; scenario shadow_purify.
- **S6, ORRE's confinement, begun** (2026-11-07): decision 3's battles: Orre_Shadow_Barred makes a Shadow Pokémon
  SEALED for the battle (MP_Gen_SealedMon: never the lead, can't be switched in, "...is a SHADOW POKéMON and can't
  battle here!") outside ORRE and in PvP / link battles and the BATTLE FRONTIER anywhere, so every facility (STADIUM,
  SIMULATOR, tents...) is covered at once; ORRE's own battles and co-op story battles there are untouched. Test
  shadow_confined.
- **S6, the rest of the confinement** (2026-11-07): the voyage out of ORRE (src/orre/orre_ferry.c: the OUTSKIRT
  STAND's sailor won't sail with a Shadow Pokémon in the party; test orre_voyage); the PC (pokemon_storage_system.c
  MpShadowStays: outside ORRE a Shadow Pokémon in the player's own boxes can't be picked up, withdrawn, shifted or
  tagged, "It can't leave ORRE yet."; none goes near the SHARED PC, "It can't be shared yet."; test shadow_pc); trades
  (CO-OP > TRADE skips it on the offer row, test trade_shadow; the phone's trades by mail refuse it, why "shadow").
- Next: the A-Life, then co-op.
- (old note) S3b was: Hyper Mode (each SHADOW RUSH rolls the nature's chance by the gauge's level; not asleep or already in it;
  Colosseum's messages 0x771B / 0x771C), CALL (snaps it out by the CALL chance and takes the CALL drop; wakes a
  sleeper: messages 0x7704-0x7709, 0x771D), the aura, and the dark palettes (below); then the opponents' Shadow
  Pokémon (Cipher's) and co-op.

## Dark palettes (the user, 2026-11-07)
"Along with the aura, I think Pokemon should have special, dark palettes, similar to Shadow Lugia. Since there are a
finite amount of Shadow Pokemon, we can curate what they look like." Every Shadow Pokémon gets its own dark palette,
chosen one by one (in the spirit of XD's Shadow Lugia: darkened, violet-leaning, its eyes and accents kept bright), for
both of Kai's art sets (OPTIONS > CREATURES: MOéMON and POKéMON), its front, back and shiny pictures, and its sprite in
the field and the Garden; it returns to its own colours when purified.
- **Shadow Lugia's scheme** (the user, 2026-11-07: "decide complimentary colors for Shadow Pokemon based on Shadow
  Lugia's original appearance. Let's make them look really cool"): every dark palette now gives each colour a role
  of Shadow Lugia's: the largest part deep indigo-plum, the largest light part a pale cool lavender-grey (its belly),
  the next part apart blue-black to a steel-blue edge (its fins), eyes and small bright accents a crimson-magenta glow,
  highlights icy lilac, outlines near-black violet, MOéMON skin ashen lilac (tools/orre/shadow_palettes.py roles()).
- **Each one looked at, smooth, with its own accents** (the user, 2026-11-07: "Quilava's fire should be brighter ...
  If there are complimentary colors that would look really good that aren't in Shadow Lugia's palette, use them";
  "tons of stray pixels ... make it smooth. Makuhita's head highlight turned darker"): a role goes to a whole material
  (materials(): shades of one hue touching in the picture, joined only where the whole group stays one hue), never to
  part of a gradient, and a highlight stays its material's lightest. PICKS per Pokémon: shadow fire (magenta to a
  white-hot core) for QUILAVA's and HOUNDOOM's flames and SLUGMA's lava; gold (violet's complement) for FLAAFFY's
  orbs, SKIPLOOM's and SUNFLORA's petals, STANTLER's antlers, URSARING's ring, beaks, fruit and gems; crimson for
  SKARMORY's blades and the red crests and capes; a hot pink glow for SUDOWOODO's orbs, MISDREAVUS's pearls,
  SMEARGLE's paint; cyan for VIBRAVA's wings and TYRANITAR's gem; ABSOL, SWABLU, NOCTOWL's and DELIBIRD's light parts
  as pale as Lugia's belly. Small reds (eyes) always glow.
- **Built (2026-11-07):** tools/orre/shadow_palettes.py makes each of the 48's dark
  palettes for both art sets into src/data/orre_shadow_palettes.h: one treatment for all (the body sunk into a violet-to-
  indigo ramp keeping its lightness order and its parts apart by hue, large white areas sinking too as Shadow Lugia's
  did, outlines near-black indigo, small highlights cold lavender, eyes and small bright accents a glowing red-violet,
  MOéMON skin ashen lavender), then the tool's CURATED table, empty until the user has chosen: `--preview OUT.png`
  draws all 48 (MOéMON own / dark, POKéMON own / dark). The game shows it through the Stadium hues' pipeline
  (mp_hue.c: MP_HUE_SHADOW from MP_Hue_Find / MP_Hue_OfBoxMon, MakeLz applying Orre_Shadow_Recolor), so every
  picture that takes a Pokémon's palette gets it (battle front and back, summary, the phone app); shiny or not (the
  dark palette covers it while Shadow). Icons keep their colours (shared palettes); field / Garden sprites next.
  Test shadow_look (tools/orre/check_shadow_look.py).

## How Colosseum does it (the decomp: christinebaker1212-hash/pkmn-colosseum; Colosseum calls them "dark Pokémon")
- **The Shadow Pokémon table**: common_rel's .data + 0x1439D8, 97 records of 0x38 bytes (count at + 0x14A6F8; the
  decomp's BattleRangeDef in src/game/battle/battle_range_801ED640.c, ids 1-0x60). Per record: the species (Gen 3
  internal numbers: 0x14F MAKUHITA, 0x99 BAYLEEF, 0x9C QUILAVA, 0x9F CROCONAW, 0xA4 NOCTOWL...: Colosseum's own order),
  the level (+ 8), a save slot (+ 0xA) and the story flags of its states (+ 0xC .. + 0x1C: met, snagged, purified...;
  darkPokemonCheckFlag0C / 12 / 14 / 16, darkPokemonGetFlag1C). Ids past the 48 are the same Pokémon met again.
  Their per-save state: darkPokemonSaveGetPtr (0x18 bytes a slot from + 0x49C).
- **Another table** at + 0x14A45C (darkPokemonGetTableEntry: u8, u8, u32 per entry, count + 0x14A708) and an id list
  at + 0x14A5F4 (darkPokemonGetIdByIndex): to be read when they're converted.
- **The heart gauge** is "dark points" (DP), kept on the Pokémon (status 0xC5, a float times a scale), its starting value
  from the species' data (pokemonBiosGetInitDp). pokemonAddDpFormPokemonDpFilterId (src/game/pokemon_range_8011F5FC.c)
  takes it down from a source's "DP filter" value (a table, by source), scaled by the Pokémon's nature (the nature
  table's rate per source, kake / waru):
  0 battling (sent out), 1 walking (field_exact_801ED3B8.c calls it on steps), 2 CALL, 3 the day care (sodateya),
  4 a scent (nadenade: items of kind 6, times the scent's strength), 5 a share of the DP left.
  The gauge's five bars are pokemonGetDarkPokemonLevel (0-7 with the hidden states).
- **Hyper Mode**: pokemonGetHyperModeRate: a rate from the nature table by the gauge's level (pokemonSeikakuDataBios-
  GetHyperRate); CALL takes it out (pokemonSeikakuDataBiosGetCallRate). fightKindDataBiosGetDarkpokemonHypermodeFlag
  says which battles allow it.
- **Purification** ("relive", src/game/pokemon_relive.c): at the Relic Stone (hokora) when the gauge is at zero
  (scriptGetDarkPointZeroPokemonNum): its scene and particles, the EXP it stored given back (_expRecover, with moves
  learned on the way and evolution: pokemonEvolutionAll), its friendship, the NATIONAL RIBBON
  (exribbonSetNarionalRibbon), its own moves revealed.
- In battle: _fightCheckDarkPokemonAppear, fightOutPokemonDarkPokemonEffect (the aura on sending out),
  fightPokemonBiosGet/SetDarkOutFlag.
- The rest of the rules (no EXP or levels until purified, moves shown as ????, no nickname, no trade, no link battles)
  are read from the code as each part is built, not from memory.

## How it maps onto Kai
- **Data**: the 48 (97 records) converted from the disc by a tool (tools/orre/, like colo_rooms.py), never typed in:
  species through Gen 3 internal -> Kai's species, moves, levels, the gauge's DP, the DP filter and nature rate tables.
- **State in a sidecar** ("<save>.shadow": saves never change layout), per Pokémon keyed by its personality and OT ID
  (as the Garden's "<save>.life"): Shadow or not, DP, stored EXP, Hyper Mode, the record it came from. Colosseum's story
  flags for each Shadow Pokémon's states go there too (with src/orre/orre_story.c's flags, saved at last).
- **Battles**: Kai's own engine (the user, 2026-11-04). Shadow Rush as a new move; Hyper Mode as a battle state of the
  Shadow Pokémon (disobeying, the HYPER message, CALL as a battle action in ORRE); the Shadow aura drawn by an effects
  layer over the battle (as mp_ballfx.c / mp_astralfx.c draw theirs). Co-op link battles: the master's engine runs it, so
  the aura, the gauge and Hyper Mode go to the others' screens like battle weather does.
- **Snagging**: the SNAG MACHINE (a key item, Colosseum's story gives it) lets a ball be thrown in a trainer battle at a
  Shadow Pokémon only; co-op: first catch wins (decision 4).
- **The gauge on screen**: the summary's page and the party screen show the five bars (Colosseum's art from the disc
  where it has it).
- **Confined to ORRE** (decisions 2, 3): checks where a Pokémon leaves (the voyage, the PCs outside ORRE, trades, the
  shared PC, PvP and facility entry, the phone app's exports), each with the game's own refusal words where Colosseum
  has them.
- **The Garden** (decision 7): a Shadow Pokémon placed in the Garden in ORRE has its gauge taken down by time there,
  through the same DP formula (its own source, the rate open below).

## In the A-Life (the MOéMON GARDEN and the follower; decision 8)
The Garden's rule that Pokémon never act in a negative way (docs/POKEMON_GARDEN.md's principles: negative emotions only
from experiences, boundaries as personality never failure, repeats never negative) **does not hold for Shadow
Pokémon**. While a Pokémon is Shadow:
- **Negative traits amplified**: its own temperament's darker side pushed to the extreme (a proud one arrogant and
  dismissive, a shy one withdrawn and snapping when approached, a bold one domineering, a playful one cruel in its
  play), and its emotions skewed: anger, frustration and fear rise easily and last; joy, affection and calm are muted
  and brief.
- **Negative traits introduced**, Shadow-only, whatever its temperament: clingy (shadows its Trainer, crowds them,
  frets or sulks when they attend to others), selfish (hogs berries and toys, guards a favourite spot, takes what
  another Pokémon is holding), hateful (glares, hisses or growls at certain Pokémon or people, keeps away from the
  group), annoyed (irritated by interactions, sighs, turns away, swats a hand off), mean (knocks over another's berry
  pile, shoves past, startles the shy ones on purpose). Each Shadow Pokémon gets a few of these, chosen from its
  nature and temperament, so no two act alike.
- **Interactions land differently**: petting, praise or play may be refused, snapped at or grudgingly put up with;
  boundaries are many and crossing one brings a real outburst. A good moment can still reach it, rarely, and counts
  for a lot.
- **Hyper Mode shows**: now and then an outburst in the Garden (lashing out at the air, a burst of its type's
  particles, other Pokémon scattering), the field's echo of battle's Hyper Mode.
- **It lessens with the gauge**: how strong all of this is follows the heart gauge (its bars, as Colosseum shows
  them): at full the darkest, each bar opening softens it, near the end only flickers of it, purified none: the
  introduced traits go, the amplified ones return to the Pokémon's own temperament. Purification is a story beat in the
  Garden and the JOURNAL.
- **What still holds**: player inactivity never makes it worse (the Garden's first principle stays); Friendship is
  never lowered by the Garden; its darkness is not the player's fault and the journal never says so. The journal
  writes its behavior plainly, in character, as the Shadow's doing.
- **The others**: other Pokémon react to it (avoid it, stand up to it, the gentle ones try to calm it). They understand
  that a Shadow Pokémon's heart was closed off, and **forgive it at different rates** (the user, 2026-11-07): each by
  its own temperament and bond (a gentle or close one soon, a proud or often-wronged one slowly), the hurt fading as
  the gauge opens and after purification, never held against it for good.
- **On screen**: its emote bubbles in a Shadow look of their own (dark, purple-edged: still round, never like a
  Trainer's), and the Shadow aura over its sprite in the Garden and as a follower in ORRE.
- Where it applies: the Garden in ORRE and the follower in ORRE (a Shadow Pokémon never leaves ORRE: decision 2).

## Decided (the user, 2026-11-15: "use your own judgement"; these close "Still open" below)
- **Newer generations' Shadow Pokémon (decision 5): built.** From GENERATION 4 a Cipher trainer whose Colosseum team
  holds a Shadow Pokémon carries one more, added at the end of the team when it has room (as TEAM PADDING adds one), at
  that trainer's Shadow Pokémon's level and gauge (the highest, scaled with the team): src/data/orre_shadow_modern.h,
  a curated list of 16 a generation (4-9) chosen for Cipher (dark, poison, ghost, steel, dragon, fighting kinds and
  the like; never a legendary, a mythical or a starter; middle evolutions for the pseudo-legendaries), ids 100 + 16 *
  (generation - 4) + place; which one a trainer carries is fixed by the trainer (its generation from 4 to the
  GENERATION, then its place), so a team is the same each time. Its catch rate is the species' own, its moves its
  level's, its Ability, nature and the rest as Colosseum's rows leave them (chosen when met). One the GENERATION
  doesn't allow isn't added. orre_shadow.c Orre_Shadow_MakeModernEnemy, orre_battle.c BuildTeam. Their dark palettes
  follow when the curated set is extended (until then they keep their own colours).
- **A missed Shadow Pokémon's second chance (decision 6): Colosseum's own, for every one of them** (read from the
  disc's scripts, 2026-12-23): each trainer who holds one asks its "snagged" flag (0x84E + row) and is there to be
  fought again, with a battle that has the Shadow Pokémon while the flag is off and one without once it's on: DUEL
  SQUARE's trainers where they stand, PYRITE BLDG.'s, the CAVE's and the LAB's in their rooms, the subway's and
  REALGAM TOWER's in SNAGEM's HIDEOUT, the Admins in the DEEP COLOSSEUM (M4_enter_B1), NASCOUR's and EVICE's on the
  tower's top as often as the player likes (D4_casino_colo function 15), TOGETIC's at the OUTSKIRT STAND once the other
  47 are snagged. They run as the scripts do (native 96 with the flags orre_shadow.c keeps); nothing of Kai's own.
- **The Garden's rate (decision 7): built.** The day care's (Colosseum's source 3): in the MOéMON GARDEN a party
  Shadow Pokémon's steps count at the day care's rate instead of walking's (orre_shadow.c Orre_Shadow_Step).
- **The A-Life details (decision 8):** each Shadow Pokémon gets two or three of the five introduced traits (clingy,
  selfish, hateful, annoyed, mean), picked from its nature's stat (Attack-raising natures lean mean / hateful, Defense
  selfish, Speed annoyed, Sp. Atk hateful / annoyed, Sp. Def clingy; neutral natures one of each family) and kept in its
  record's traits; how often each shows: a behavior roll in the Garden's activity choice at 40% with the gauge full,
  minus 7% for each bar opened (none once purified); interactions refused at the same odds, snapped at (an annoyed
  bubble, the Pokémon turning away) half of those times; a good moment in the Garden takes the gauge down as a day care
  step does (decision 7's rate) and is written in the JOURNAL; others' memories of its meanness last a day for a gentle
  or close Pokémon, three for a proud one, and all fade at purification. To build with the A-Life's Shadow look (its
  emote bubbles, the aura over its Garden sprite).
- **Level scaling: built as it stands:** a Cipher trainer's Shadow Pokémon is raised with its team when scaling is on,
  never below Colosseum's own level (orre_battle.c BuildMon).
- **Shadow Pokémon at higher GENERATIONs keep Colosseum's data** (its Gen 3 moves, Ability and nature as the disc
  gives them); only the newer generations' rows (decision 5) take their species' own.

## Still open (to decide when each part is built)
- Which newer-generation species become Shadow Pokémon at each GENERATION (4-9), at what levels, and on which Cipher
  trainers (decision 5): a table to propose and check with the user.
- The Garden's rate (decision 7): the day care's (source 3) is the natural choice.
- The A-Life details (decision 8): the trait list with each one's behaviors and how often, how strongly each gauge
  bar softens them, whether a good moment in the Garden takes the gauge down too, and how lasting the other Pokémon's
  memories of a Shadow's meanness are.
- Kai's level scaling (FF8-style, OPTIONS > BATTLE): whether it raises Shadow Pokémon (their levels are Colosseum's).
- Shadow Pokémon met at higher GENERATIONs with abilities, natures and moves past Gen 3: their Gen 3 data kept, or
  filled from Kai's species data.
