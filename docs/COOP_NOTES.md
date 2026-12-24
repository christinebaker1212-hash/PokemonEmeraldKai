# Co-op feature notes

Moved out of CLAUDE.md: per-feature details (files, functions, debug commands, test recipes).
Read the part about a feature before changing it.

Emote / phrase pick (mp_menu.c MP_OpenQuickPick, the only emote screen; mp_battlechat.c in battle): LT/RT or Q/E held = held mode (release sends),
SOCIAL > EMOTES = sticky (A sends, B closes); on a pad emotes only come from the LT/RT hold menu (no right stick). Pages EMOTES/MOODS/REACT/HYPE (MP_EMOTE_PAGES, sQuickEmotes: the extra emotes MP_EMOTE_ANGRY..SKULL, art from
tools/moemon_emotes/gen.py -> src/mp/mp_emote_gfx.h, field icon trainer_see.c MP_StartExtraEmoteIcon on the overlay
palette, 2-frame ones flip every 8 frames, sent as MPR_SAY SAY_ICON {kind}, battle bubbles MP_BUBBLE_ICON_EXTRA + n;
MP_Emote_Send(kind) sends any; `mp emotekind K`, `mp battleicon K`, `mp quick PAGE`; test emote_pages), MINE 1-8 (32 phrases, MP_NUM_PHRASES,
ini phrase1-32; MINE n shows once page n-1 has one) + 4 stock groups (L/R); SELECT (pad west) swaps/pins
gMpConfig.quickStock (first MINE page only, ini quick_stock), START (pad north) edits MINE (INPUT_CONTEXT_QUICKPICK).
Test with `vpad xbox`, `vaxis rt 100`, `vbtn right 1`. Button icons (mp_buttons.c, hooked into text.c DrawKeypadIcon): CHAR_KEYPAD_ICON chars draw the last used
controller's buttons (gamepad.c Gamepad_IconFamily; art graphics/moemon/buttons/buttons.png -> tools/moemon_buttons/build.py
-> src/mp/mp_buttons_data.h). Co-op ASCII text writes them as {A} {B} {L} {R} {START} {SELECT} {LEFTRIGHT} {LT} {WEST}...
(MP_AsciiToGame); extra ids CHAR_MP_LT..CHAR_MP_LS; {COOP} = "the C key" or the pad's north button. Test with `vpad xbox|ps|nintendo`
(Nintendo pads: confirm is `vbtn east`; harness `press` doesn't switch icons back to the keyboard, real keys do).
Vanilla scenes patched to draw them (keyboard keeps the GBA art): summary A/B, bag SELECT tag, easy chat START/SELECT tags
+ side window (easy_chat.c MpLoadButtonWindow), naming screen side-button labels (naming_screen.c MpLoadButtonLabels,
which also shows the LOOK sprite, OBJ_EVENT_GFX_MP_LOCAL). Co-op help lines (mp_ui.c WrapText) keep an icon with its
label and redraw on a device switch (MpUi_RefreshIcons).
New game LOOK step (mp_intro.c CB2_MpIntroLook, main_menu.c Task_NewGameBirchSpeech_LetMeSeeYou): after the gender
pick the LOOK page opens in intro mode (mp_menu.c MP_OpenLookForIntro) on Birch's backdrop; harness condition `introlook`.
SKIP THE INTRO (main_menu.c Task_NewGameBirchSpeech_AskSkip -> CB2_ChooseStarter -> nickname -> Birch send-off;
mp_quickstart.c MP_QuickStart_Apply at the end of NewGameInitData): the end state of truck..Route 103 rival..running shoes
for both genders, starter at the level the two intro battles give (met Lv. 5 on ROUTE 101). It still starts in the truck:
FLAG_MP_SKIP_TRUCK makes InsideOfTruck's door lead out by your house and LittlerootTown hop you off it. Harness condition `naming`.
Welcome note (mp_setup.c HOST_NOTE, ini `welcome = a|b`, mp_main.c SendWelcome/ShowWelcome, MPR_WELCOME): the room
creator sends it on a new player's info; shown via MP_ShowNotice once on the map. Harness condition `notice`.
Emote icons (trainer_see.c MpIconLook): !, ?, heart and the music note (graphics/field_effects/pics/emotion_note.png,
MP_StartNoteIcon; MPR_SAY SAY_NOTE) pop as field-effect icons drawn on the co-op overlay palette (white 1, black 14,
pink 15 of mp_emote.c sBubblePal), not the player/NPC slots co-op looks recolor; a friend's name tag hides under one.
Pings (mp_ping.c, MPR_PING, INPUT_ACTION_PING: V / left stick click): bubble slot PING_SLOT in mp_emote.c, blinking inset
edge arrow via mp_compass.c MP_Compass_PointAt. Test: `vbtn lstick 1`, run2.sh WARP_B for a second start position.
Lend field moves (mp_lend.c, MPR_LEND): each client broadcasts the first party Moemon knowing CUT/SURF/STRENGTH/
ROCK SMASH/WATERFALL/DIVE; scrcmd.c checkpartymove falls back to the nearest friend within 4 tiles and returns MP_LEND_SLOT
(7), which bufferpartymonnick, FldEff_FieldMoveShowMonInit, FldEff_UseStrength and PartyHasMonWithSurf understand.
Test: Route 116 cut tree, WARP=0,31,23,7 (lender) WARP_B=0,31,21,7, `mp teach 0 15` on the lender, `mp givebadges`, `mp lend`.
Rescue (mp_rescue.c, MPR_RESCUE): battle_setup.c asks MP_Rescue_TryStart() before CB2_WhiteOut (not link/co-op/frontier);
the downed player returns to the field (script context cleared) with a DOWN! window, the nearest free friend within 10
tiles gets HELP? (Revive = lead at half HP / Max Revive = full HP / pay to heal the team: PatchUpPrice ($150 per mon + $4 per
missing HP) x (1 + badges/2), sent in the RS_ASK payload, RESCUE_NO_PATCH in MP_InDungeon / no). The downed player can use
their own Revive (A, RS_SELF). MP_InDungeon (mp_main.c: MAP_TYPE_UNDERGROUND + dungeon map sections) also blocks the shared PC.
Record mixing buffers (mp_linkx.c) are calloc'd, not gHeap: holding ~27 KB of gHeap crashed battles (move anim gfx). `mp party` prints HP. Harness conditions `down`, `helpask`; debug `mp hp SLOT V`, `mp item 24 2`.
TEAM PHOTO (mp_photo.c, SOCIAL > TEAM PHOTO, MPR_PHOTO): 2+ players on the same map, front pics via
mp_avatar.c MP_Avatar_PlayerFront, frame captured from Platform_GetFrame and saved 3x with mp_pack.c MP_WritePng to
photos/. Debug `mp photo`, harness condition `photo`. Co-op sprite palettes (friends 0x5390+, followers 0x1150+, overlay
MP_TAG_UI_PAL) go through sprite.c MP_AllocCoopPalette: NPC reflection slots 6-9/11 first, then free slots 12-15, which the
game needs for weather and field effects (tall grass, PC heal balls): LoadSpritePalette/AllocSpritePalette move or evict a
co-op palette (MP_MakeRoomForPalette) and PatchObjectPalette moves one out of a reflection slot (MP_VacatePaletteSlot).
Debug `mp pals` (slot owners), `mp palfill N`, `mp palvacate SLOT`, `mp palcoop TAG`. The overlay palette skips weather tinting.
Joined frames (mp_ui.c MP_FrameJoin_*): co-op windows that touch get joint tiles at BG0 tiles 0x2F0-0x2FE.
Piggyback (mp_piggy.c, A facing a friend, B hops off): the rider copies each step of the carrier's figure on its own screen
(same movement action, so the same speed, and over map connections), warps to the carrier's own map coords only when they
left the map or got 3+ tiles ahead, and sends the carrier's speed as its own; the carrier draws a rider on its back at its own
sprite position. MPF_RIDING is recomputed every state (it used to stick and leave riders drawn 12 px up). Test: run2.sh
WARP=0,16,10,3 WARP_B=0,16,11,3, B faces A (LEFT), A + mash A, A runs B+UP into Oldale, `mp objs` (also dumps followers).
Riders join the carrier's battles (1.141.0): a trainer spotting the carrier pulls the rider in as the co-op partner with no
questions (mp_coop.c Task_JoinCheck JOIN_START: MP_Piggy_Rider(0/1), RiderCanJoin; a second rider makes a Triple Battle where
TripleEligible; the rider's side takes the carrier's MPR_COOP_ACCEPT unasked, MP_Piggy_Carrier() == from), and a wild
encounter asks riders first (MP_Coop_TryWildTeamUp), surfing too: water battles roll their extra Pokémon from the water table
(wild_encounter.c MP_RollExtraWaterMon, sCoop.wildWater); while surfing only riders can join (nobody else is on the water).
The carrier keeps sRidingMe until the rider's state says the ride ended (their PIG_ON arrives before their state shows
MPF_RIDING: clearing on "not riding" forgot them a frame after hopping on). Tests piggy_trainer, piggy_surf_wild,
piggy_surf_trainer (ROUTE 105: surfing into LUIS's sight).
Crash report (src/platform/crash_log.c, installed first thing in main): Windows SEH filter / Linux signals append to
crash_log.txt: exception, exe+offset of the faulting address, callbacks, map, and exe+offsets found on the stack (resolve with
x86_64-w64-mingw32-nm on the same exe; keep a copy of each shipped exe). Debug `mp crash` forces one.
Summary info page: "{SELECT} RENAME" prompt in the dark strip under the portrait (pokemon_summary_screen.c
MpDrawInfoPrompts, window baseBlock 700) when MpCanRename(). The font has no {PKMN} glyph pair: strings.c uses "MON".
POKé BALL page (5th summary page, PSS_PAGE_BALL, MpBall_* in pokemon_summary_screen.c; LOCK/SELECT_MOVE modes stop at page 4):
A edits TYPE (own ball + balls in the bag) / COLOR (BALL_POKE only, 11 colors) / DECOR (BALL_POKE only, 68 emblems:
shapes, the 17 types, letters, numbers; L/R jump between groups); another type costs one ball after a YES/NO.
Decorations (tools/moemon_balls/decorations.py -> src/mp/mp_balldeco_data.h; `--preview OUT` renders them on the real art)
are drawn into the game's own pixels: 5x5 on the item icon at (7,7) (palette slots 12-15, MP_BallStyle_DecorateIcon) and
3x4 on the ball's first frame at (6,3) (ball palette slots 9-15) via a per-decoration copy of the POKé BALL sheet
(TAG_MP_BALL_DECO + n, sprite->sheetTileStart moved to it; unused ones freed). Letters bend in at the top (the dome).
Debug `mp style SLOT HEX` (e.g. 120 = WATER). Style lives in BoxPokemon.unknown
(MON_DATA_ENCRYPT_SEPARATOR, mp_ballstyle.c: bits 0-3 color, 4-11 decoration), applied to the send-out ball (pokeball.c),
the summary ball and the item icon preview. Blocked in battle, links and on MAPSEC_BATTLE_FRONTIER (rentals).
Special balls (MoeGatcha BALL banner only; ITEM_LOVE/FRIEND/FAST/LEVEL/LURE/HEAVY/MOON/DREAM/HEAL/DUSK_BALL = old ITEM_035-03E,
ITEM_QUICK_BALL = ITEM_048; icons graphics/items/icons/moemon_*_ball.png from the user's art via tools/moemon_balls/convert.py IN_DIR . (the art isn't in the repo),
24x24 crop + 15 colors): a catch stores MON_DATA_POKEBALL = POKé BALL (other games / 3D games see a POKé BALL) and the
special index in style bits 12-15 (mp_ballstyle.c MP_Ball_SetCaught; FRIEND sets friendship 200, HEAL heals). Shown via
MP_BallStyle_DisplayItem (summary) and the POKé BALL sprite recolored with sSpecialRamps (thrown: battle_anim_throw.c,
send-out: pokeball.c). Catch bonuses: MP_SpecialBall_Multiplier from Cmd_handleballthrow's default case (x10 units;
HEAVY changes the catch rate by weight; LURE uses gMpFishingEncounter set in FishingWildEncounter, cleared in
CB2_EndWildBattle; DUSK = cave/underground or 20:00-5:59; QUICK = battleTurnCounter 0). MP_IsBallItem replaces the
FIRST_BALL..LAST_BALL checks; HandleAction_UseItem throws them with the POKé BALL script; catchAttempts only counts Hoenn
balls. Not customizable (MP_BallStyle_ItemCanColor/Decorate). `mp party` prints ball/style/friendship.
Battle starts: the intro slide (battle_intro.c) and the sprites sliding with it move INTRO_SLIDE_STEP px a frame (4 = double speed, battle.h; vanilla 2).
Co-op battles (link multi under the hood) look like single ones: normal transition (MP_GetWild/TrainerBattleTransition),
no VS screen, normal background and slide, no party bars for wild, wild mons drawn and slid in (no ball), one combined intro
line held 24 frames. Network link (gNetLinkActive): instead of the 100-frame start delay each game sends a READY (MPR_LINK_SYNC
kind 3, NetLink_SendReady) once BATTLE_TYPE_LINK_IN_BATTLE is set and the send task waits for the peer's (a block reaching a
game still in CB2_HandleStart* is wiped by its ResetBlockReceivedFlags). Queued blocks are sent/received per frame; the receive
task handles several messages a frame but stops after a B_COMM_TO_CONTROLLER one (a same-frame IS_DONE would clear the flag
before the local controller ran it). Queued blocks move into gBlockRecvBuffer in NetLink_GetBlockReceivedStatus, never in
ResetBlockReceivedFlag (the game reads the buffer right after clearing the flag). Own echo blocks queued (selfQueue).
GetMonData asked of all battlers at once, MP_FrameEnd flushes sends after each frame. These only broke over the internet:
test with tools/mp_server/lagproxy.py (TCP proxy adding delay + jitter: `lagproxy.py LISTEN TARGET 150 50`, clients use
MOEMON_LOBBY=127.0.0.1:LISTEN, FPS=60) and MOEMON_LINKDEBUG=1 (logs every block + link state each second). Verified at 150 ms.
The battle screen's opening window and grass overlay also move at INTRO_SLIDE_STEP.
Fast link sync (battle_controllers.c LinkSyncKind, MOEMON_LINK_STRICT=1 = vanilla): the master's engine waits on a controller
command only for its own screen (LINK_SYNC_FAST: messages, move anims, HP bars, status, SE, SETMONDATA...) or for its own +
the battler owner's (LINK_SYNC_OWNER: choices, EXP...); GETMONDATA, intro, ball throws, end = everyone (vanilla). Non-masters
play ahead-able commands one at a time (sLocalFastBusy) and free a battler when they send IS_DONE (their echo would queue
behind the next command); IS_DONE carries the finished command in data[1] so the master drops answers it didn't wait for.
PvP turn at 250 ms ping: 31 s -> 11 s. Tests: tools/test (README), `WORST=1 tools/test/regress.sh`.
Send-outs and the end fade run exactly 1.3x (battle_main.c MpBattleTurbo): on 3 of 10 frames BattleMainCB2 runs one more
AnimateSprites + UpdatePaletteFade + RunTasksExcept(IsBattleLinkTaskFunc) while pokeball.c MP_SendOutRunning (balls marked
in Task_DoPokeballSendOutAnim's SENDOUT cases, not catch throws) or gBattleOutcome && gPaletteFade.active. The link send /
receive tasks never run twice a frame (that would break the controller-command ordering); the battle engine and controllers
run once a frame as always. Wild intro -> action menu 916 -> 903 frames; co-op checked at 120-150 ms.
Passive effects between turns (B_ANIM_HELD_ITEM_EFFECT: Leftovers, berries, Shell Bell...; FOCUS_BAND, INGRAIN_HEAL,
WISH_HEAL, LEECH_SEED_DRAIN) run at 2x through the same extra step (battle_gfx_sfx_util.c MP_FastGeneralAnimRunning, rate
10 in MpBattleTurboRate), and General_HeldItemEffect wiggles once instead of three times: a Leftovers turn 852 -> 732 frames.
Debug `mp hold SLOT ITEM`.
ANIM SPEED (host setting, HOST A GAME > ANIM SPEED: NORMAL / +25% / +30%, gMpConfig.animSpeed, ini battle_anim_speed,
default 30, MOEMON_ANIM_SPEED overrides ours for tests): MPR_RULES is {u8 padding, u8 animSpeed} (protocol 27) and
MP_BattleAnimSpeed() is the room's value. While gAnimScriptActive, MpBattleTurboRate is animSpeed/5 extra steps per 20
frames; a move animation's script steps in its battler's controller, so the extra step also calls gAnimScriptCallback
(not for general / special / status animations, whose script steps in a task: MP_BattleAnimInTask). Cmd_end waits for
the sound effects to finish, so the SE players (SE1-3) play at the same tempo while an animation runs (MpSetSoundTempo;
m4aMPlayTempoControl is a stub on PC). Scratch / Tackle: 41 -> 33 frames at +25%, 32-33 at +30%. Special animations
(ball throws, switch-outs, substitute: MP_SpecialAnimRunning) keep their speed: a sped-up co-op catch hung (coop_catch).
Battle messages: holds after a message B_WAIT_TIME_LONG/MED/SHORT 40/30/20 (vanilla 64/48/32; data/*.s need a touch to
reassemble after changing them), A/B skips the rest of a hold after 8 frames outside link battles (Cmd_waitmessage),
single-battle text prints at twice the option speed (BattlePutTextOnWindow; link battles already use 1). A turn (attack +
enemy attack, MID text, no presses) 684 -> 476 frames.
Low HP beep (battle_gfx_sfx_util.c PlayLowHpBeep): SE_LOW_HEALTH loops every 36 ticks; Task_StopLowHpBeep stops it once
its player's clock reaches 100 ticks (three "doo duh"s), not by task steps, so the solo battle turbo can't cut it short,
and MpBattleTurbo leaves SE3's tempo alone while it plays (MP_LowHpBeepPlaying): the same in singles, doubles, triples
and link battles. It plays again when a Moemon newly drops into the red. MOEMON_SE_TRACE=90 logs it (m4a.c TraceSong);
tests lowhp_beep, lowhp_pvp.
Co-op partner status (mp_coop.c MP_Coop_SetBattleStatus, MPR_COOP_BSTATUS): the player controller reports MP_BST_ACTION/
MOVE/BAG/PARTY/DONE; PrintLinkStandbyMsg shows "<partner> is selecting a move to use…" etc. (MP_Coop_ShowStandby) and
redraws on change until another B_WIN_MSG text replaces it (BattlePutTextOnWindow -> MP_Coop_OnBattleMessage). PvP keeps
"Link standby…" so the opponent can't see a switch coming.
Battle emotes (mp_battlechat.c): LT/RT or Q/E held in battle (gamepad.c/sdl2.c also fire in INPUT_CONTEXT_BATTLE;
input_context.c Platform_ContextAction -> MP_BattleChat_Open) opens a 128x64 sprite pick (2x 64x64, overlay palette) with
the quick pick's pages (mp_menu.c MP_Quick_*); main.c ReadKeys -> MP_BattleChat_FilterKeys hands it the buttons and the
battle gets none. Sending: mp_emote.c MP_Emote_BattleSay -> bubble over MP_BattleChat_LocalBattler's sprite + MPR_SAY kind
SAY_BATTLE {icon, text}; receivers show it over MP_BattleChat_BattlerOf(sender) (co-op partner / PvP opponent).
! and ? are text, heart / note are bubble pictures (MP_BUBBLE_ICON_*). No editing in battle.
Test: `vpad xbox`, `vaxis lt 100`, `vbtn up 1`, `vbtn up 0`, `vaxis lt 0` (bchat1/bchat2 style). Measured from encounter to action menu: solo wild 557 ->
497 frames, co-op wild double 947 -> 562. Harness prints "[test] action menu at frame N"; the `action` condition misses co-op.
Autosave (mp_autosave.c, MP_Autosave_Update from MP_FrameUpdate): every gMpConfig.autosaveMinutes (ini autosave, default 5)
of map time, 1 minute after a battle, once MP_IsLocalFree + standing still for 30 frames; skipped where the START menu has
no SAVE, during FLAG_MP_SKIP_TRUCK, and for a new game over an existing save (gDifferentSaveFile). Manual and MoeGatcha
saves call MP_Autosave_Saved. Log line "autosave: saved". Backups (sdl2.c BackUpSaveFile) rotate at most every 10 minutes.
Registered key items (item_menu.c): REGISTER opens a SELECT / L / R / extra chooser (ItemMenu_Register, ACTION_MP_REG_*);
L/R/extra live in the .coop file (reg:L, reg:R, reg:X, MP_REG_SLOTS), one button per item. The extra button is the pad's west
button / F key (INPUT_ACTION_ITEM_X -> gMpItemXPressed -> field_control_avatar.c). No auto-run any more; STICK RUN defaults off
and NewGameInitData turns it off. Exe icon: tools/app_icon/build.py writes DIB images up to 64 px + PNG 128/256, res.rc ID 1.
Follower Pokémon (SELECT in the party menu): local trailing, 64x64 sprites, talking to it,
and remote followers seen by the other client. Ground effects (mp_followfx.c, 1.18.3): a follower is a plain sprite, so
UpdateSlot hands its step (prev / cur tile, pixels into it, facing, size, owner elevation, hidden) to MP_FollowFx_Update,
which plays the game's own field effects from its tiles with GetAllGroundEffectFlags_*'s rules: tall / long grass
(FLDEFFOBJ templates with our callback, stopping like UpdateTallGrassFieldEffect), sand / deep sand footprints and
ripples (FieldEffectStart with arguments), puddle splash, flowing water, hot springs, sand heap, short grass (sprites
following the follower), and a reflection (CreateCopySpriteAt like SetUpReflection, priority 3; MP_IsReflectionSprite
knows it) in a reflection palette of its own (below). UpdateGrassFieldEffectSubpriority counts followers (MP_FollowFx_GrassSubpriority).
Friends' followers get it too. MOEMON_FOLLOWFXTRACE=1 logs each effect; tests follow_ground, follow_ground_remote.
Phase 1 co-op: emotes/phrases (bubbles seen remotely), FRIENDS > GO TO, Town/Fly map heads, door
labels, shared Pokédex (+ CAUGHT BY), buddy bonus, co-op Roxanne win giving both players the badge
(test: MOEMON_DEBUG_WARP=11,3,5,3 / 11,3,5,4, MOEMON_DEBUG_PARTY=283:46, `mp badges`).
Phase 2: shared PC (put/take Pokémon and items, `MOEMON_STORE_DIR`), trade with money/items and a
trade evolution (Kadabra), daily gift + thank-you bonus. Battle Flag hides name tag and follower.
Dailies (mp_events.c): 3 goals a day from 3 pools (everyone G_TRAINERS..G_STRONG / co-op G_COOP..G_LEND / together
G_GIFTS..G_CARD; PickGoalsFull, solo fallbacks), hooks call MP_Events_Did(MP_DID_*) (goal + achievement counter). Pair goals
only count friends with 5+ minutes today ("h:NAME" minute counter). Pull caps: 5 daily pulls/week ("dailypulls:wN"),
free pulls (mp_gatcha.c MP_Gatcha_GrantFree from MP_Events_Update and on opening: +1 free 10-pull
"gatcha:free10" per week (STANDARD only), +1 free pull per banner "gatcha:free1bN" per day played, stocked; only for
a later day / week than the last given ("gatcha:free1day", "gatcha:freewk": a clock set back and forth gave them on
every launch); each pull stirs gRngValue with the PC's timer (StirRandom: the RNG starts at 0 on every launch and steps
once a frame, so the same inputs on the same frames pulled the same prizes); test tools/test/gatcha_fair.sh; menu
FREE x10 / FREE x1 / TICKET), MOEGATCHA TICKETS ("gatcha:tickets": data/scripts/obtain_item.inc Std_ObtainItem ->
special MP_GatchaTicketForItem for key items / HMs / gym leader TMs / EXP. SHARE, once per item "ticketitem:ID", item
from scrcmd.c gMpLastScriptItem since VAR_0x8000 changes during the message; Mauville Game Corner doll clerk sells them,
GATCHA_TICKET_COINS 2500, special MP_GatchaBuyTicket; test gatcha_free; saves from before tickets: MP_Gatcha_BackfillTickets
once per save ("gatcha:ticketbackfill", from MP_Gatcha_GrantFree; a toast, never a message box) gives "ticketitem:ID" for story items proven by their
event flag (handed over / used up: DEVON GOODS, gym TMs, HMs...) or held in the bag or PC (other key items, not the
item-ball keys), one bike; test gatcha_backfill, `mp ticketbackfill [reset]`, `mp setflag N`; `mp giveitemscript/additem/coins/gatchastock`), rematch pull once a day, tournament pulls once a day (3+ players, no forfeit), race needs
2+ racers, HoF pull once per friend. Achievements (mp_achieve.c, 184, personal, offline too: "av:ID", counters "acnt:NAME"
shared by an id's tiers: "coop1"/"coop25"/"coop100" all count "coop"), DAILY > ACHIEVEMENTS in six tabs (C_*, L/R;
MP_Achieve_CountIn/IndexIn, `mp achmenu TAB`, `mp ach`). Kinds read the save where they can (flags and flag lists FL_*,
game stats, POKéDEX counts and species lists DL_*, types caught, party levels, party + PC count, friendship, money),
so they're retroactive: GrantEarnedSoFar grants everything already earned once per version that adds some ("ach:retro3";
bump it when adding more) with one toast. Counted from now on: "pull" (StartSpin), "triple" (CB2 end, sCoop.count 3),
"emote" (quick pick); feats sr/ssr/ur (best prize of a pull), eventmon, ballstyle (MpBall_Apply, or a styled party
ball), follower, newlook (LOOK differs from the default). Tests ach_retro, ach_hooks, tri_wild (TRIPLE THREAT).
Achievement rewards: tier 0/1/2 = 3/10/20 pulls (mp_achieve.c AchPulls; saves from before get the
difference once, "ach:rewards2"). Offline, DAILY shows the day's 3 "everyone" goals (sSoloRows; PeakPlayers = 1), counted
on the save ("solo:DATE:S" via ContributeGoals/GoalNumbers), rewarded by CheckGoals ("sgoal:"/"sgoalall:" keys,
the same weekly pull cap); MP_Events_Update runs offline from MP_FrameUpdate. The outbreak runs offline too. RARE CANDY cap MP_RareCandyCap (party_menu.c). Save data (mp_savedata.c)
drops dated keys after 14 days and never evicts undated ones. Debug `mp goals` lists a week of goals.
MoeGatcha reel and banners (mp_gatcha.c): teaser cells never repeat an icon within TEASER_GAP (8) cells
(IconKey: item id, set's first item, 0x8000|species; PickVaried keeps the best of 24 tries for small pools; StartSpin
fixes the prize and its forced neighbours first, then fills from center+7 so cells with live icons stay). STANDARD's
R/SR/UR/EX pools are rebuilt on opening by SetupStandard from the day number (sDailyMons 4 a day in turn,
sDailyLegends a 7-day table with no species twice a day); the tagline takes turns with "TODAY'S UR / R".
Banners by GENERATION (1.61.4; GatchaGen = the region's cap, never below 3, the room host's online): GEN 3 is the
MoeGatcha as it always was. Every pull, the reel and the dump go through DefAllowed / DefWeight (an item past the
generation, GatchaItemGen: MEGA STONES 6, Z-CRYSTALS 7; a Moemon past it), so the pools may list later things. Each later
generation adds one daily Moemon (R, shiny at SR) and one daily legend (UR, EX) from sGenDailyMons / sGenDailyLegends
(EV_SPECIES* kinds carry the species in qty: Lv 20, 5 for starters, 50 fateful for legends), two PICKUPs (its legends,
its starters: appended after the random one, so GEN 3's weeks and vote indices stay the same; the rotation and the vote
use the allowed ones, AllowedPickup), held / evolution items (sRareItems), MEGA STONES / Z-CRYSTALS (sSSuper), POWER
items (TRAINING, GEN 4), and random Moemon up to MP_Gen_DexCount with the later legends (sLaterLegendDex). The later
items in the old pools (EVIOLITE, QUICK POWDER, the region treats) now wait for their GENERATION. `mp gatchadump`;
tests gatcha_gen3, gatcha_gen9 (tools/test/check_gatcha_gen.py). PICKUP
reroll vote: relays MPR_GATCHA_FIRST (230) GV_ASK/ANSWER/RESULT/STATE; the asker counts YES, ends once the majority is
certain (or 45 s), draws a random different PICKUP and sends it in GV_RESULT; "gatcha:votewk" (week+1) /
"gatcha:votepick" override the rotation (ThisWeeksPickupIndex: `mp pickup` override, then the vote); two askers at
once: the lower player number keeps theirs; friends who arrive later get GV_STATE. Questions show in the field
(MpUi, when MP_IsLocalFree) or on the gatcha screen (GS_VOTE_ASKED). Tests: gatcha_vote (3 clients at NA-JP lag),
`mp gatchareel` (icons in view + closest repeat), `mp gatchaday N`, `mp gatchagive EV [SHINY]` (logs "event mon").

Game clock (mp_main.c, sdl2.c UpdateInternalClock): the room creator sends MPR_CLOCK (s64 local time as if UTC,
MP_LocalClockAsUtc, field by field since Windows has no tm_gmtoff) with the room rules to each friend who joins and
every 5 minutes; others keep `hostLocal - time(NULL)` and the RTC uses gmtime(time + offset) while in the room
(IN_ROOM / RECONNECT_WAIT), their own localtime otherwise. MoeGatcha/daily keys stay on UTC days (MP_Today).
Berry trees count on the player's own clock: clock.c UpdatePerMinute subtracts MP_ClockShift() (host clock minus
ours) and lastBerryTreeUpdate is always in that frame, so a join/leave never grows or freezes them; VAR_DAYS follows
the shared clock (a day only ever runs once). The RTC itself was broken on PC: sdl2.c set the 24-hour status after
AgbMain > RtcInit, whose probe then "reset" the clock (siirtc.c PORTABLE reset left sLocked TRUE), so every read failed
and gLocalTime stayed day 0 00:00 (status 0001). Fixed both; the game clock is the PC's (localTimeOffset kept 0,
wallclock.c starts at the PC's time). clock.c FixStuckClockSave moves old saves (offset set or lastBerryTreeUpdate
before day 2000) to the PC clock without a catch-up flood (Berry timer = now, VAR_DAYS = yesterday), and
DoTimeBasedEvents turns time events on for SKIP THE INTRO saves (FLAG_SET_WALL_CLOCK without FLAG_SYS_CLOCK_SET).
Tests: clock_sync (TZ=Asia/Tokyo host, TZ=America/Los_Angeles friend), clock_berries, clock_oldsave; `mp clock`,
`mp berryinfo/berrytree/berrywait`, `mp stuckclock`, `mp goffline` / `mp gjoin`.

Bag sorting and new-item marks (mp_bag.c, item_menu.c): START opens a 2x3 grid (ITEMWIN_2x3) of MP_BAGSORT_* orders;
the order per pocket is "bag:sort%d" in the .coop data (0 = TM/Berries by ID, others MANUAL). UpdatePocketItemList
compacts and calls MP_Bag_Sort (stable insertion sort; TYPE = ItemCategory from battle usage / field use / hold
effect / mail). A SELECT move sets MANUAL; TM/Berry pockets allow moving only in MANUAL. AddBagItem calls
MP_Bag_NoteAdded when an item wasn't in the BAG (running number + "new" bit); ClearBag resets them. They're written to
"<save>.bag" after the pockets (MARKS_MAGIC); an older sidecar or none counts the current order as oldest-first. The
list shows "!" (GetItemNameFromPocketMarked); BagMenu_MoveCursorCallback clears it and the input task redraws the list.
Hint window WIN_SORT_HINT at baseBlock 0x280 (the context windows use up to 0x270). Test bag_sort, `mp bagorder P`.

e-Reader Berries: ITEM_PUMKIN_BERRY..ITEM_TOPO_BERRY are items 377-388 (ITEMS_COUNT was 389, now 399: see "Items from later games"), berry numbers 47-58
(FIRST_EREADER_BERRY_TYPE, after the three unused berry numbers 44-46). ITEM_TO_BERRY / BERRY_TO_ITEM / BERRY_SLOT /
IS_BERRY_ITEM / IsValidBerryType know both ranges; ITEM_TO_BERRY keeps the plain formula outside C (`#ifdef MODERN`)
because the scripts' assembler has no `?:` (scripts only name CHERI..ENIGMA). Tables indexed by berry number
(gBerries, gBerryCrush_BerryData, sBerryPicTable, the tree tables) have entries at BERRY_SLOT(item) and zeros for 44-46.
gItemEffectTable grew to the new items (PUMKIN/DRASH/YAGO/TOUGA reuse ASPEAR/PECHA/RAWST/PERSIM's effects);
ITEM_HAS_EFFECT includes them. Held effects are the vanilla ones (CURE_FRZ, CURE_PSN, CURE_ATTRACT, RESTORE_STATS,
CURE_BRN, CURE_CONFUSION). Data from Bulbapedia (flavors, firmness, effects; sizes where known); growth 72 h (CHILAN
4 h) and the tag text are ours. Art: tools/moemon_berries/draw_ereader_berries.py draws the icons and tag pictures;
trees reuse vanilla trees with matching colors (as ENIGMA uses DURIN's). Berry Crush sends berry numbers
("crush: berries N N" in the log); the Blender treats an e-Reader Berry like ENIGMA for NPC partners. Tests:
crush_ereader (NA-JP lag), `mp berrytree TREE BERRY STAGE`, `mp item ID QTY`.

Phase 3 (mp_events.c, mp_gatcha.c): goals/toasts/MoeGatcha/streak with `mp event ...`, `mp savedata`, `mp gatcharig N` (0 N .. 6 EX; 5 = legendary event),
`mp goals`, `mp pickup N` (0-18), harness `letters WORD`, MOEMON_DEBUG_DATE; `AllowSmallTweaks = 1` in the ini enables
the MoeGatcha typed codes (mp_gatcha.c CheckTypedCodes, off by default, only from the file) and typing "speed" anywhere
(5x until "slow"; text_input.c CheckTypedWords -> sdl2.c Platform_SetSpeedUp, harness `letters speed`); partner-by-partner co-op goal checked with three clients (run4-style).
Phase 4: co-op wild battles (mp_coop.c, `MP_Coop_TryWildTeamUp`): a land encounter pulls in the closest
free friend standing in grass within 8x6 tiles (no prompt), 2 players vs 1 wild Pokémon (the right
opponent slot starts absent). POKé BALLS work (only balls); the catch goes to the thrower via the
result message. Test: Route 101 grass, MOEMON_DEBUG_WARP=0,16,12,11 / 0,16,14,11, `mp wild 288:3`,
`mp item 1 2`, `waitfor action`, `mp party`. Verified: catch by the joining player, knock-out win
(EXP for both), friend out of range -> normal single battle. 2-on-2 (60%, gMpWildDoublePercent, debug `mp wilddouble N`): second mon from
wild_encounter.c MP_RollExtraLandMon on the right (enemy slot 3); a catch with the other still out runs
BattleScript_MpCoopBallCaughtGoOn (VARIOUS_MP_COOP_CAUGHT_ONE/REMOVE_CAUGHT). Only the link master runs battle scripts:
visuals for both screens must go through controller emits (sprite invisibility value 2 = caught, link partner ball throw). Also gym rematches and tournaments.
Tournaments (mp_tourney.c, CO-OP > TOURNAMENT): the organizer first picks the kind (TS_CHOOSE: BATTLES or CARD DUELS,
TK_*; MPR_T_INVITE carries it, protocol 58), then the round robin as before. Card matches: Tcg_TourneyDuel (tcg_online.c)
opens both games' deck pick with the round's session (0x40000000 | tid | round | ids), the lower id invites; the result
comes back once through MP_Tourney_OnCardResult (a finished duel; leaving it: a loss for whoever left). The ready check
is the CARD CASE and the deck in use (Tcg_TourneyNotReady). Debug `mp tourney`; tests tcg_tourney, tourney_battles.
Level scaling (1.19.0, mp_levelscale.c; OPTIONS > BATTLE > LEVEL SCALING, gMpConfig.levelScaling / ini level_scaling,
on by default; online the host's, MPR_RULES byte 3, re-sent by MP_SendRoomRules when the host changes it): the team's
level = MP_LevelScale_Top3 (average of the 3 highest-level party Pokémon, eggs left out); in a co-op battle the average
of every seat's (MpState.top3, wire byte 39, protocol 46). Trainers (battle_main.c CreateNPCTrainerParty): the party's
strongest normal level (partyMax) is raised to the team (+BossMargin: Gym Leaders, team admins / leaders, rematches via
MP_Coop_IsBossTrainer and the rival +2..+5 with badges, Elite Four / Champion +5), everyone in the party by the same
amount, never down, the ace never above the badge cap (sCaps 18..65, 100 after FLAG_SYS_GAME_CLEAR) + the margin; then
gMpEnemyLevelBonus (co-op) on top. A raised Pokémon goes through MP_LevelScale_EvolveMon (level evolutions incl.
Wurmple / Tyrogue / Nincada rules, its name and level-up moves; custom-moveset trainers keep their moves, set after).
Wild (wild_encounter.c ChooseWildMonLevel -> MP_LevelScale_Wild: team - 3..6, capped, never below the table's level;
CreateWildMon -> MP_LevelScale_WildMade evolves and remembers personality -> normal level; CreateScriptedWildMon too).
Co-op wild (MP_Coop_SetWildEnemyParty -> MP_LevelScale_CoopWild): the master re-scales each foe for the team (spread
from its personality, no Random), then BoostWild +2. Not scaled: Battle Frontier / Pike / Pyramid, mass outbreaks
(MP_LevelScale_ForgetPending), roamers, Battle Tower etc. Logs "level scale: trainer N ace A -> B (team T, cap C)",
"level scale: wild S LvA -> LvB", "level scale: evolved"; debug `mp landwild` (an encounter from the map's grass table);
env MOEMON_LEVEL_SCALING=0/1. Tests levelscale_wild, levelscale_trainer, levelscale_off, coop_levelscale.
Settings (1.23.0, protocol 49): MP_SCALE_ON / WILD / TRAINERS / BOSS / CAPS / PAST8 (include/mp.h; gMpConfig.levelScaling
and gMpConfig.scale[], ini `level_scaling_rules = W T B C P`, defaults 2 2 0 1 0). WILD: OFF, LOW (a quarter of the way
from the area's level to the team's, minus 0-1), MEDIUM (halfway, minus 0-2: the default; the user found 3-6 below the
team far too strong), HIGH (the old 3-6 below the team). TRAINERS: OFF, BELOW (the ace 4 under the team), EVEN, ABOVE
(3 over). BOSS MARGIN: AUTO (the old +2..+5 by badges, the Elite Four +5) or +0..+8 for every boss. BADGE CAPS on / off.
PAST 8 BADGES: capped until the League then free (the old rule), free, always capped (sCaps[8], 80 after the League).
A wild Pokémon raised past its evolution level stays the area's own (the normal encounter); 1 in 10 (personality >> 8
% 10 == 0, so every game in a co-op battle agrees) is the evolved form, a rare encounter (RareEvolvedForm; log
"level scale: a rare evolved form"; env MOEMON_SCALE_RARE=1 always / 0 never, tests).
Who sets them: playing alone, OPTIONS > BATTLE > LEVEL SCALING (A opens its page: GAME > LEVEL SCALING header, the six
rows, BACK; L / R off on the page; log "level scaling rule N: V"); in a room, its host: HOST A GAME > GAME RULES
(mp_setup.c SCR_RULES, replacing the TEAM PADDING / BATTLE SPEED rows: those two plus the six; logs "setup: game
rules", "setup: rule N now V"). A friend's rows show the host's values, locked. MPR_RULES = [id, padding, anim,
scaling, the five]; MP_LevelScaleRule reads the host's while in someone else's room (sRoomScale), ours otherwise.
Env MOEMON_LEVEL_RULES="W T B C P" (tests). Tests levelscale_options, host_rules.

Difficulty: trainer/wild levels were vanilla Emerald; route/gym trainers got +2..+6 per story segment, gym aces 15/20/27/33/36/41/47/51,
E4 53-59, Wallace 62, land wild levels +3/+4 on under-leveled routes and dungeons, route trainers from badge 3 AI TRY_TO_FAINT
(scripted from the audit; see git history). Co-op team-ups (master only): MP_Coop_PrepareTrainerParty sets gMpEnemyLevelBonus
(+2, +3 for MP_Coop_IsBossTrainer) used by battle_main.c CreateNPCTrainerParty; MP_Coop_FinishTrainerParty adds exactly one
Moemon when TEAM PADDING is on (doubles and triples, bosses too; MP_TrainerPadding) before the ace with PickFillerSpecies (shares a type with a party mon, base stats within
15% (25% fallback), no legendaries/babies/Shedinja/Ditto, not already in the party, seeded by trainer+slot); MP_Coop_TrainerBattleBoost re-enables trainer items and smarter AI flags
(battle_ai_script_commands.c); co-op wild mons +2 levels (BoostWild), gMpWildDoublePercent 60.

Wait for a partner (mp_coop.c Task_JoinCheck JOIN_WAIT_*): after a trainer's speech with nobody asking yet, a friend on
the same map and a 2+ Moemon trainer -> "Wait for another trainer to join you?"; YES = waiting (B = single battle), a
"Join me!" bubble (mp_emote.c MP_Emote_KeepBubbleFor) and MPR_COOP_WAIT {on, localId, mapNum, mapGroup} every 60 frames;
other games hold that NPC (MP_Coop_IsNpcHeld in trainer_see.c and field_control_avatar.c). A friend who walks up and faces
you (TryAsk) is accepted at once. Test: WARP=11,3,5,3 WARP_B=11,3,5,6, party 283:46, host UP A + mash A, joiner UP UP.

Co-op healing items: the bag allows ItemUseInBattle_Medicine items; party_menu.c MpCoopItemUseCB_Medicine only checks the
item on a copy, takes it from the bag and stores the target (gMpCoopItemSlot = GetPartyIdFromBattleSlot, any of the six:
the multi layout's gold slots are the partner's). CompleteWhenChoseItem packs it in bits 12-14 of the item; the master's
HandleAction_UseItem runs BattleScript_MpCoopUseItem (VARIOUS_MP_COOP_USE_ITEM works it out on a copy: active -> health bar
+ datahpupdate, benched -> SetMonData with monToCheck; VARIOUS_MP_COOP_ITEM_STATUS; result text from gMpCoopItemStringIds,
STRINGID_MPCOOP_ITEM_* 390-393). Test: heal2 style, `mp hp 1 3` on one, `mp item 13 3` on the other, `mp party`.
Every battle item since 2026-11-15 (item_menu.c ItemMenu_UseInBattle: only POKé BALLS stay wild-only): PP items
(party_menu.c TryUsePPItem on a copy; the move in bits 10-11, gMpCoopItemMove; the master's MpCoopUsePpItem writes the
PP into the battle and the owner's copy with REQUEST_PP_DATA_BATTLE, "...'s PP was restored.", STRINGID_MPCOOP_ITEM_PP
409), X items / DIRE HIT / GUARD SPEC. (item_use.c ItemUseInBattle_StatIncrease tries it and puts the battle back; the
battler's party slot rides along; the master's HandleAction_UseItem raises it through PokemonUseItemEffects, worded in
the bag as Emerald does), POKé DOLL / FLUFFY TAIL in co-op wild battles (everyone flees). Test coop_items.

Co-op doubles retrofit (docs/TRIPLES_DECISIONS.md "Doubles first", protocol 21):
- CO-OP TEAM (mp_team.c; party_menu.c MENU_MP_TEAM, MpDrawTeamBadge): up to 3 marked 1-2-3 in the field party menu,
  stored as personalities ("team1".."team3" in the .coop file); mp_coop.c ArrangeLocalParty takes MP_Team_BattleSlots.
  Debug `mp team SLOT`.
- EXP per owner (battle_script_commands.c MpCoopSplitExp: slots 0-2 / 3-5 split separately) with each owner's own
  bonus (MP_Coop_ExpBonusFor; the partner's MP_ExpBonusPercent arrives in MPR_COOP_BONUS at battle start).
- RUN (co-op wild): battle_main.c SetActionsAndBattlersTurnOrder sets gMpCoopRunAgreed when every player battler chose
  RUN (extra runners -> NOTHING_FAINTED, RUN sorts with items/switches); battle_util.c HandleAction_Run: agreed ->
  MpCoopTryRun (fastest player vs fastest wild, Smoke Ball/Run Away) -> BattleScript_MpCoopGotAway (endlinkbattle,
  outcome RAN = 4), else BattleScript_MpCoopWantsToRun. Traps apply (IsRunningFromBattleImpossible no longer skips co-op
  wild). Co-op trainer RUN -> BattleScript_MpCoopCantRunFromTrainer selection script.
- Disconnect: MP_Coop_OnBattleAborted gives CAUGHT_MINE catches after LoadPlayerParty; the partner notes its own catches
  from the 3-shake throw anim (MP_Coop_NoteOwnCatch), replaced by the master's result list when it arrives.
- Ball target (battle_controller_player.c HandleInputChooseBallTarget, from the bag and L): item | MP_BALL_TARGET_FLAG
  (0x8000) | battler << 12; HandleAction_UseItem -> gMpCoopBallTarget; Cmd_handleballthrow calls a throw off if the
  target is gone (MP_Coop_RefundBall: local AddBagItem or MPR_COOP_REFUND, BattleScript_MpCoopBallNoTarget).
  IsPlayerPartyAndPokemonStorageFull checks the saved real party in a co-op battle.
- Ally intent: MP_Coop_SetIntent at each commit (move+target, ball, item+slot, switch, RUN) -> MPR_COOP_BSTATUS
  {DONE, kind, u16, target}; the action prompt (MpPrintActionPrompt) shows "BOB: EMBER" / "-> ZIGZAGOON" instead of the
  question, refreshed on arrival (MP_BattleRefreshActionPrompt). Logs "co-op: intent K value V target T".
Tests: coop_run, coop_ball_target, coop_abort_catch(2), coop_trainer (RUN refused).

Batch 3 (mp_linkx.c): record mixing over relay (record_mixing.c MP_RecordMix_*, mp_battle.c
NetLink_BeginRecordMix fakes a 2-4 player link), friend Secret Base visits (secret_base.c MP_SecretBase_*,
EventScript_MpVisitSecretBase), link Trainer Cards, Day Care co-op eggs (removed in 1.171.5: see "Each player's own DAY CARE";
`<save>.coopegg` still hands over one made before), shared roamer/weather, Hall of Fame friend teams. Debug: `mp mkbase 181`, `mp daycare N`,
`mp takeegg`, `mp hof`, `mp roamer`, `mp world`. All verified with two clients.
Mixing rounds (mp_linkx.c UpdateMix): once every record has arrived (applyPending) the round is never dropped: neither
the 30 s timeout nor a friend leaving cancels it; it waits until we're free on the field (test mix_leave: menu open
while the friend quits).
No UNION ROOM page any more: CO-OP > FRIENDS > a friend (mp_linkx.c MP_Linkx_OpenFriend) has GO TO, TRAINER CARD,
VISIT SECRET BASE; CO-OP > BERRY GAMES (MP_Linkx_OpenUnion) has the blender and crush. Mixing is automatic only.
Dewford trend online (dewford_trend.c, mp_linkx.c LX_TREND): TrySetTrendyPhrase always takes the phrase while
connected (MP_Dewford_PutTrendOnTop: trendiness above every saved one, max 127, others stepped down to 126) and
sends words + rand to the room; receivers put it on top the same way. Record mixing had set FLAG_SYS_MIX_RECORD (no
first-phrase rule) and a mixed-in trend could keep the top spot. MP_Dewford_Sanitize replaces saved trends with
invalid words ("??? ???", MP_IsEasyChatWordInvalid) every ~10 s on the field, before sending a mix record and after
receiving one; ReceiveDewfordTrendData skips invalid ones. One broken save with a high trendiness used to spread
"??? ???" to every game at the first mix and block new phrases. Debug: `mp trend`, `mp trends`, `mp settrend SLOT W1
W2 T`. Tests: dewford_trend (online, the real screens), dewford_broken.
Harness states `yesno` (a script YES/NO box) and `easychat` (the word screen); `mp warp G,N,X,Y` warps on the field
(map constants are NUM | GROUP << 8: Mauville Game Corner is 10,3).
Minigames (mp_minigame.c): BERRY BLENDER (berry_blender.c NPC mode with friends in the seats, leader syncs
arrow/speed/progress and final numbers) and BERRY CRUSH (a relay stand-in for the RFU calls via macros at the top
of berry_crush.c). Debug: `mp blender`, `mp crush`, `mp pokeblocks`, condition `crushask`. Link CONTESTS
(mp_grouplink.c): a 2-4 player link behind the NetLink_* calls (link.c) + matchmaking in TryContestEModeLinkup. Contests
at the room host's ANIM SPEED (1.101.0): contest.c MP_ContestTurbo gives sprites, tasks and fades an extra step on 5 (25%)
or 6 (30%) frames in 20, the results screen too (contest_util.c); the move list's input and contest_link.c's exchange
tasks run once a frame (IsContestLinkTaskFunc). CONCEDE: START on the move list asks; solo, the contest ends there in
last place; in a link contest the choice goes out as move 0xFFFF (MP_CONTEST_CONCEDE) in the move exchange, every game
gives that contestant noMoreTurns and puts it last in DetermineFinalStandings. Super Contests: START on the ACTING move
list (C.conceded: straight to the results, last place); their words, acting and results take the extra steps, the
dance and the dressing keep the music's time. Tests contest_fast, contest_concede, contest_concede_link,
sinnoh_contest_concede.
Test: MOEMON_DEBUG_WARP=13,4,15,4 on both, UP UP, mash A. All verified with two clients.

LOOK (mp_avatar.c, mp_menu.c): FRLG overworld sprites are catalog-only ids (MP_GFX_EXT_FIRST + n, mp_ext_gfx.h);
ID PIC / BK PIC choices (MpAppearance.frontSel/backSel, 0 = MATCH) load into the TRAINER_PIC_MP_* runtime slots.
Assets: tools/moemon_frlg/import.py (pokefirered checkout + Showdown download, not in the repo) writes graphics/moemon/ext.
Colors are hand-mapped per sprite in tools/moemon_frlg/colormaps.txt -> colormaps.py -> src/mp/mp_color_maps.h.
To map new sprites: `mp dumpcolors DIR`, colorsheets.py (highlight sheets), colorcheck.py (test looks).
LOOK > CREATE (mp_creator.c, mp_menu.c HandleCreateInput): CUSTOM 1-3 trainers from a parts kit. A look is a
14-byte recipe (struct MpCreated, MpAppearance.recipe, ini custom1-3 as hex, sprite = custom_N); every client
composes the 32x32 field frames (walk/run/Mach Bike), 64x64 front and 4-frame back and caches them per player
(MP_Created_Gfx). The back frames (87x98 in the kit) keep their size: one fixed 96x64 window of them, moved down so the
head is where Brendan's is (BuildBack: BACK_KIT_X / BACK_KIT_Y); every part fits across, so the throwing hand stays in
the picture (a 64x64 window used to cut it, 1.5.0). The players' back picture slots (TRAINER_BACK_PIC_MP_*) are all
96x64 (mp.h MP_BACK_PIC_*): a 64x64 and a 32x64 sub-sprite, set up in CreateSpriteAt by MP_Avatar_OnSpriteCreated
(affine off: AddSubspritesToOamBuffer reads flip bits from the matrix number). 64x64 pictures (Emerald's, sprite packs)
are placed MP_BACK_PIC_LEFT in, so they show exactly as before. Debug: `mp created HEX` wears a CREATE recipe. `mp createddump HEX DIR` writes its field frames (field.png: walk, run, Mach Bike rows), front.png and back.png (MP_Created_Dump). Pictures: graphics/moemon/creator/parts.bin (tools/moemon_creator/build.py KIT_DIR; the kit isn't in
the repo). The few Gen 4 walking parts build_ow.py borrows live in tools/moemon_creator/gen4_ow.bin/.json (not in the exe).
Field sprites (mp_creator.c ComposeField): Gen 3 style, baked by tools/moemon_creator/build_ow.py KIT3_DIR FRLG_DIR
(the Gen 3 Top Down Sprite Maker kit + a pokefirered checkout; neither in the repo) into graphics/moemon/creator/ow3.bin +
src/mp/mp_creator_ow.h: 27 frames per piece with color roles (skin shade / recolor group / fixed). Kit: body, head,
hair (30, recipe.fieldHair 0 = AUTO), hats (HAT_KIT), shirt/pants/shoes. Official FRLG donors (by body band, DONORS table):
skirts, shorts, coat, overalls, swimwear, bags. Small head accessories borrowed from the CREATE parts (HAT_BORROW).
Exact Gen 3 skin ramps (SKINS). `build_ow.py ... --preview out.png` renders looks with the same steps as the C code.
Test: ini `sprite = custom_1` + `custom1 = 0101020304000307010a0102060000`, `mp bike` / `mp bike 0`. Verified with two clients.
Extra field hairstyles (fieldHair 31-144): tools/moemon_creator/donor_hair.py cuts them from aveontrainer's FRLG-style
overworld sheets (2x art, `donor_hair.py --fetch DIR`; not in the repo) listed in hair_donors.txt; build_ow.py takes the
folder as a 3rd argument (Kit3.add_hair). `donor_hair.py IMG_DIR KIT3_DIR out.png [names]` renders review sheets.
Only clean cuts are listed; options per donor: long= (stop following long hair), noacc, eyes=, dx/dy, copy=N:S.
Placement (Donor.offset): every view moves by the front view's eye offset horizontally; side and back views' tops are
pinned to the front view's top on screen (kit3.head_offset places the head cell lower in side/back views); the sheets
have MARGIN spare rows above and below (kit3.head_frames handles taller sheets). Audit: all 114 tops level, none clipped.

Co-op Triple Battles (docs/TRIPLES_*.md, progress log in docs/TRIPLES_PROGRESS.md, protocol 23): MAX_BATTLERS_COUNT 6
(battlers 4/5 = B_POSITION_PLAYER/OPPONENT_CENTER, BATTLE_PARTNER(4/5) = 0/1, gIsTripleBattle / IS_TRIPLE_BATTLE() with
BATTLE_TYPE_DOUBLE set, BATTLER_SLOTS for "every battler" loops; recorded battles stay 4). Linked: link player i = seat i =
battler 2i (0 left, 2 right, 4 center) with party slots 2i-2i+1 (mp_coop.c SeatSize/SeatBase; doubles keep 3+3), the
master runs 1/3/5 (enemy slots 0-2 out, 3-5 a shared pool). mp_battle.c MP_Battle_OpenLinkGroup = 3 games (per-link
queues/sync/ready). Matchmaking: wild asks the two closest friends in grass (2 yes = triple, MP_RollExtraLandMon twice);
trainers with 3+ Moemon (CoopTrainerTeamSize: partySize + 1 with TEAM PADDING; single modes) wait for a third after the
first joins (TripleEligible, B = double now).
Rules: target picker over six (battle_controller_player.c HandleInputChooseTargetTriple), Helping Hand on either ally,
spread 3/4 (pokemon.c SpreadDamage), MpNextSpreadTarget, battle_util.c MpTripleChooseTarget, replacements
(MP_TripleSwitchRange / MP_IsPartyIdOnSide). Cards: src/mp/mp_tricards.c over the frame (no owner strips since the new card art),
healthboxes parked below the screen. Party screen: PARTY_LAYOUT_TRIPLE (party_menu.c; gPartyMenu.layout is 3 bits now), drawn
from the user's mock-up (docs/user_images/25.png, tools/moemon_tricards/party_mock.png): the three actives in 10x5 panels on the
left (ours, then the allies'), their reserves in the wide boxes on the right in the same order. MpBlitTripleArt builds both
from the stock box art pixel by pixel (panel = stock rows 2-5, 15-36, 38-51; wide = one pixel higher), and a caller's "tile
row" to redraw stands for a text band (sTriplePanelBands / sTripleWideBands). Actives not selected get the orange inner edge
(color 6). Order MP_TripleFixPartyOrder (actives 0-2, reserves 3-5; allies' slots 1,2,4,5 gold). Cursor:
UpdatePartySelectionTripleLayout. Test tri_party checks the screen against the mock-up pixel for pixel (check_party.py).
Second custom back pic slot TRAINER_BACK_PIC_MP_PARTNER2. Debug: `mp triple S:L S:L S:L [...]` (local, one player
commands all three), MOEMON_TRIPLEDEBUG=1 (logs; card visibility). Tests: tri_wild, tri_trainer, tri_catch, tri_heal,
tri_abort, tri_levelup, tri_faint, tri_party (MODE=3, tools/test/runN.sh). Gotcha: anything that does `battler ^ BIT_FLANK` or
assumes positions 0-3 (reshow_battle_screen.c, shadows, Cmd_monbg) breaks for 4/5 (sprite 0 = battler 0's healthbox).
Card art: the user's pixel mock-up (tools/moemon_tricards/cards_mockup.png; gen.py -> src/mp/mp_tricard_gfx.h), a
74x22 body with a tail toward the type icons (foe: right, team: left; the team card's top-left corner is one pixel
rounder, as drawn). Frames are stored as color roles (TC_*) and colored per frame through MP_FadeFit against the
TAG_TRICARD_PAL palette, so there's no 16-color limit. Name at (4,3) from the body, gender 1 pixel after it (the
original healthbox's colors), level at (4,11), or the original game's 20x8 status tag over it (status.png colors);
the HP bar (hpbar.png with a smaller HP label, the original green/yellow/red/empty rows and thresholds on a 48-pixel
scale) runs from 1 pixel after the level or tag to the ring, so it is 2 pixels shorter with a tag. Fill blends at the
card's opacity, the frame at +40, the rest is solid. Placement: foe bodies at x 1, y 1/22/43; team bodies at x 165,
y 48/69/90. Debug: `mp bstatus B STATUS1 [HP]`, `mp double S:L S:L` (local wild double).
Cards: the HP bar follows MoveBattleBar's return value (battleBars[].currValue is fixed-point when max HP < 48);
same-named Pokémon on a side get A/B/C left to right (MP_TriCards_Letter, also in the target box). The cards are drawn
over the finished frame, so MP_TriCards_Composite paints the battle emote pick and bubbles again on top of them
(MP_Emote_BattleOverlaySprites / MP_BattleChat_OverlaySprites). Battle bubbles keep the tail on the speaker and slide
the box back on screen (Bubble.boxShift) instead of moving the whole bubble.
Shared pools (the trainer's side, a local debug triple's player side): Cmd_openpartyscreen (BS_FAINTED_LINK_MULTIPLE_1)
asks battlers that fainted together one after another, so it counts the replacements already promised per pool and a
battler only gets one while MP_TripleCountReplacements still has one left over (else it's marked absent). The AI picks
later, in each opponent controller; asking one too many made it pick slot 6, past gEnemyParty: a BAD EGG out of
WATTSON's party (OpponentHandleChoosePokemon now never returns past the party). Cmd_forcerandomswitch (ROAR /
WHIRLWIND) has its own triple branch: the target's MP_TripleSwitchRange, minus anything out on its side. The AI's own
switches (battle_ai_switch_items.c: ShouldSwitch, Wonder Guard / absorb / type helpers, AI_TrySwitchOrUseItem's fallback)
use MP_TripleSwitchRange and skip MP_IsPartyIdOnSide too (they took the halves of three, which hold another battler's
Pokemon), and the fallback never ends past the range. Tests:
tri_wattson (one SURF knocks out all three, two left), tri_explode (the reported case: VOLTORB's SELF-DESTRUCT with
MOEMON_DEBUG_FOE_HP=1 and MOEMON_DEBUG_FOE_MOVE=2), tri_roar (WHIRLWIND only); MOEMON_PARTYTRACE=1 logs both parties,
gBattlerPartyIndexes, monToSwitchIntoId and absent battlers on every change, tools/test/check_partytrace.py checks them.
Intro: CONTROLLER_LOADMONSPRITE is LINK_SYNC_ALL (battle_controllers.c LinkSyncKind); as an owner command a joiner
replayed the wild Pokémon's slide-ins one after another.
Revived after having nothing out (1.61.4): a player whose last Pokemon fainted is marked absent; a friend's REVIVE on
one of theirs brings them back at the end of the turn (HandleFaintedMonActions case 0). MP_IsPartyIdOnSide skips an
absent battler and one whose Pokemon fainted (gBattleMons hp 0), so the last one out counts as a replacement once
revived (it used to stay "on the field": no prompt, while the host's screen already drew it); the send-out menu
(party_menu.c TrySwitchInPokemon) doesn't call the fainted battler's own Pokemon "already in battle". Tests
tri_revive_self (one player's two Pokemon faint one after the other, the last one out revived, then the other),
tri_revive_two (two friends with nothing out, revived one a turn by the host), tri_revive_bench (the first one to
faint revived), coop_revive (the doubles case). Harness: MOEMON_DEBUG_FOE_MOVEID=MOVE puts a move in every foe's first
slot (the master's engine), MOEMON_DEBUG_FOE_TARGET=B[,B...] = each foe's battler to attack (the foe's own entry, else
the first still standing), `mp teach SLOT MOVE [MOVESLOT]`, `mp unitem ID`, `mp battlerhp B HP`.

Grouped stat moves (doubles and triples, any battle): a status move hitting several Pokémon (MOVE_TARGET_BOTH /
FOES_AND_ALLY: Growl, Tail Whip, Leer, String Shot, Sweet Scent) records each target in BattleScript_EffectStatDown
(`mpstatgroup 0` changed, `mpstatgroup 2` can't go lower; script command B_SCR_OP_MPSTATGROUP) instead of playing its
stat animation and message, and MOVEEND_NEXT_TARGET runs BattleScript_MpStatGroupShow after the last target: one
B_ANIM_STATS_CHANGE with animArg2 = 0x80 | battler mask (AnimTask_StatsChange -> gMpStatAnimMask: one OBJ-window
sprite copy per battler) and one line, "The party's" / "The foes'" picked per screen in BufferStringBattle
(STRINGID_MP_GROUP_STAT_*). One target alone gets the usual message. Misses, PROTECT, CLEAR BODY etc. still show per
target. Self-targeted buffs (Swords Dance) hit only the user, so they're unchanged. Test: coop_statgroup.

## Status over the name tag, renaming

"IN BATTLE" / "IN MENU" over a remote player's name (mp_overworld.c RemoteTagStatus). MPF_IN_MENU (state flag bit 7,
mp_main.c CollectLocalState): on the field while the START menu (start_menu.c MP_IsStartMenuOpen: StartMenuTask or
Task_ShowStartMenu), the CO-OP menu (MP_Menu_IsCoopMenuOpen) or any MpUi window, a script's multichoice or the shop's BUY/SELL menu is open; off the field on any screen that
isn't a battle or one of the field's own load/return callbacks (overworld.c MP_IsFieldLoadCallback), so warps don't
flash it. Renaming has no OT check: SELECT on the summary info page (MpCanRename) and the Slateport Name Rater.

## BAD EGGS from co-op catches

Up to protocol 23 a co-op wild catch by anyone but the host became a BAD EGG: the wild Pokémon is created in the
host's game with the host's OT ID, and GiveMonToPlayer overwrote boxMon->otId, which is half of the substructs' XOR
key. GiveMonToPlayer now uses MP_SetBoxMonOtIdKeepData (pokemon.c: XOR the substructs with old ^ new ID). The tests
missed it because every test client had the same Trainer ID (`mp giveforeign SPECIES` tests it now). After loading a
save (CB2_ContinueSavedGame), mp_badegg.c MP_CompensateBadEggs removes every BAD EGG (MP_IsBoxMonBadEgg: flag or
checksum) from the party and PC and pays 10 MoeGatcha pulls each, once per personality ("badegg:XXXXXXXX" in the
co-op data, in case the game isn't saved after). A party left empty takes the first healthy PC Pokémon. Debug:
`mp badegg SLOT`, `mp compensate`. Also: a caught wild Pokémon's HP is zeroed in every game's copy (the "caught"
SpriteInvisibility handlers), so the battle screen rebuilt after the BAG doesn't show it again.

## Heap size

The PC build's heap (include/malloc.h HEAP_SIZE) is 0x80000, not the GBA's 0x1C000: 64-bit MemBlock headers and
pointers plus six battlers' sprite buffers filled it in battle, and the summary screen opened to forget a move then
wrote through a NULL Alloc (crash on learning a fifth move, even in a single battle). Running out is now logged
("[heap] out of memory: ..."); `mp heap` prints the use. Test: solo_learn.

## Triple Battle joining rules

TripleEligible: CoopTrainerTeamSize >= 3 (the trainer's partySize, +1 with TEAM PADDING) and a one-trainer mode
(SINGLE, CONTINUE_SCRIPT(_NO_MUSIC), SINGLE_NO_INTRO_TEXT, REMATCH). Doubles need CoopTrainerTeamSize >= 2 (else
DECLINE_ONE_MON). Requests are sent automatically by TryAsk when a free player faces a challenged
one, so two friends next to the host ask at once: a second request while the host is still answering the first
(or before JOIN_WAIT_THIRD) is kept as requester2 (MPR_COOP_REQUEST handler) instead of DECLINE_BUSY, and only
DECLINE_NO / DECLINE_ONE_MON set the asker's declinedBy (busy / too late can retry). TryWaitForThird waits when a
third is queued or any other player is online (FriendAvailableExcept: any map, whatever they're doing - they may be
finishing a battle). It first asks "<friend> has joined! Wait for another?" (JOIN_MORE_*, YES first; TryWaitForThird
returns THIRD_ASK, already sends MPR_COOP_WAIT and keeps a third who asks meanwhile, which starts the triple at once;
NO = AcceptRequester, the double; THIRD_QUEUED = a third already asked, no question). YES = StartWaitingThird.
While waiting for a third, B only asks "Start a Double Battle ... without waiting?" (JOIN_START_DOUBLE_*,
NO first): a single B pressed through text used to start the Double at once and the third was told "can't team up"
(tri_wait_mash). A third asking once the battle is accepted gets DECLINE_TOO_LATE. Not eligible but
someone else around: JOIN_NO_TRIPLE shows sText_NoTripleFew / sText_NoTripleKind to the host, a third who asks gets
DECLINE_NO_TRIPLE. Tests: tri_trainer_rush (failed on the old code), tri_no_triple (Tommy, 2 Moemon), tri_more_no
(NO to "Wait for another?"), coop_ask_cancel. B while asking (UpdateAsking) is not a "no": it sets cancelledAsk, and
TryAsk skips that friend only while still facing them (turning away clears it; facing them again asks again). While the
host's "wants to join" question is up for that friend (promptedFor), their new request just takes the seat back.
Field messages in Task_JoinCheck go through MP_ReplaceFieldMessage: ShowFieldMessage ignores a new message while
the last one is still printing, which left "Waiting for a partner" over the "Wait for another?" YES / NO.

## Co-op EXP at a single battle's pace

Cmd_getexp in a co-op battle (gMpCoopBattle) leaves the per-slot loop after the calculation for states 10-15
(battle_script_commands.c MpCoopExpBegin / MpCoopExpStep): every slot's gain at once (same rules: own share,
EXP Share, Lucky Egg, trainer x1.5, traded, buddy bonus); one STRINGID_MP_EXP_ALL line (gains in gBattleTextBuff1,
boosted mask in buff 2, each screen names its own slots via MP_Coop_OwnBase, others' if none); then rounds: one
CONTROLLER_EXPUPDATE per player at once, to that player's battler (seat * 2; the owner's controller applies it,
the others mirror it, MP_Coop_MirrorExp); level-ups of the round get one STRINGID_MP_GREW_ALL line
(BattleScript_MpCoopGrew). State 14 gives the moves that fit (MonTryLearningNewMove) and queues the rest
(MP_Coop_ResolveAddLearn) plus every stat box (MP_Coop_ResolveAddBox, stats from before the EXP); state 15 runs
BattleScript_MpCoopResolve.

Resolve (mpcoopresolve + mp_coop.c MP_Coop_Resolve*): the master sends each player MPR_COOP_RESOLVE with their own
boxes and learns (with the Pokémon's moves as the master has them: the owner's copy can miss a move learned earlier
in the battle) and starts its own part locally. Every game runs Task_MpCoopResolve at once: Cmd_drawlvlupbox driven
from the task (gBattlescriptCurrInstr swapped in and back the same frame; the master's script is parked in
mpcoopresolve), then per learn the single battle prompts (trying to learn, can't learn more, delete?, summary
screen, HM, stop teaching?) printed locally, never with printstring (that would reach every screen). Our side's
healthboxes are hidden meanwhile (in triples they cover the stat box and YES/NO). Joiners apply the choice to their
own copy and answer MPR_COOP_RESOLVE_DONE (move slots, 0xFF = didn't learn); a player who leaves counts as done.
When everyone is done the master applies the answers to its party and battle mons (MOVE_IS_PERMANENT) and prints one
STRINGID_MP_LEARN_ALL line (fanfare) for every move learned this round. MP_Coop_RecordLearnLater (after the battle)
is only a fallback now. Logs: "co-op levels: ...". Tests: tri_levelup, coop_levelup (Torchic Lv16 forgets for Peck).
Battle emotes: MP_BattleOverlay_Composite repaints the pick and bubbles over the finished frame in every battle.

## Catch EXP (H3)

A caught Pokemon gives EXP like a faint: since 1.119.0 all of it (the user, 2026-11-06), however much HP it had
(before: scaled by the damage dealt, (maxHP - HP) * 100 / maxHP, 10% to 100%) (data/battle_scripts_2.s BattleScript_MpCatchExp, called right after "Gotcha!" in
BattleScript_PrintCaughtMonInfo, BattleScript_MpCoopBallCaught and ...GoOn; GENESIS / EPOCH BALLS use the same
scripts). VARIOUS_MP_CATCH_EXP sets sMpCatchExpPercent (log "catch exp: hp H/M, P% of a faint"); Cmd_getexp scales
calculatedExp by it before the co-op split, so in co-op everyone gets a share as after a faint, and leaves the music
alone (MUS_CAUGHT is playing, no wild victory song); state 6 clears it. getexp's own rules still apply (no EXP in the
Safari Zone or link battles; EVs too). Level-ups from it evolve after the battle: FreeResetData_ReturnToOvOrDoEvolutions
and mp_coop.c OutcomeEvolves accept B_OUTCOME_CAUGHT as well as WON. Tests: catch_exp (solo, full HP = 100%, Torchic
evolves), coop_catch_exp (lag, both evolve).

## BATTLE FLAG phrases and prize (H4, protocol 40: mp_trainer.c, mp_battle.c, item_use.c)

Using the flag (ItemUseOnFieldCB_BattleFlag -> MP_Trainer_UseFlag) turns the item task into Task_FlagMenu: "Set phrases,
or plant?" PHRASES / PLANT / CANCEL. PLANT calls item_use.c MP_BattleFlag_Plant (the old flag message, then trainer
mode). PHRASES lists CHALLENGE / WIN / LOSE / DONE; a pick fades out and opens DoEasyChatScreen
(EASY_CHAT_TYPE_BATTLE_START / WON / LOST) on gSaveBlock1Ptr->easyChatBattleStart / Won / Lost (the save's own phrases,
also the Battle Tower's: defaults from InitEasyChatPhrases); its exit callback returns to the field with
MP_Trainer_FieldCB_Phrases, which reopens the list (sPhraseCursor kept). DoEasyChatScreen calls ResetTasks, so the
menu task dies and is created again on the way back.

Handshake: MPR_ARRIVED / MPR_BATTLE_GO carry money + 3 x 6 u16 words (start, won, lost; ReadPhrases fills missing
words with EC_EMPTY_WORD, bad ones print as ??? through CopyEasyChatWord). On ARRIVED the target answers GO and both
games show the trainer's CHALLENGE ("NAME: words", MP_ShowFieldMessageFitted wraps it; states SP_PHRASE /
TM_PHRASE). A box closes on A / B or 3 s after its text is out; then MPR_PHRASE_READY goes to the other side, and a
side starts the battle (MP_Battle_Start + MP_Battle_SetOppPhrases) once its box is closed and the other's READY came.
An empty CHALLENGE shows no box and sends READY at once. Cancels / leaving close the box (CloseChallengeBox); a side
that never gets READY gives up after 20 s. The result message (CB2_MpReturnFromBattle) adds a page with the other's
LOSE (we won) or WIN (we lost) phrase (AppendOppPhrase; no page for an empty one or a tournament match). The winner
still gets oppMoney / 10 (the loser's money when the battle started) and a ball; the loser no longer pays it.
Harness: mp useflag (field only), mp phraseclear N, mp phrasedefault, mp phrases, mp money (no number: print), mp
easychat TYPE (the scripts' way in). Tests: flag_phrases (check.py: the prize and the loser's money), pvp_battle
(no CHALLENGE: no box).

## OPTIONS in tabs (H8, option_menu.c; START > OPTIONS and the title screen's OPTIONS)

The game's own options screen (its frame, palette, fonts, red / green choices, the WIN0 highlight bar) rebuilt as a
row table: BuildRows fills sRows (opt, arg) for the tab (TAB_GAME / DISPLAY / CONTROLS / COOP) or a friend's page
(sFriendPage = 1 + player id); Choices / Current / Change / RowLabel per OPT_*. Rows with 2-3 short choices show
them all (the one on in red, like the originals); longer lists show the one on, centered (FONT_SMALL_NARROW if long);
a long label is drawn narrow and its choices start after it (sLabelEnd). Seven rows show (sTop scrolls, the scroll
arrows are made again per tab) and a hint line under them says what the row does. L / R switch tabs (checked before A,
so BUTTON MODE L=A doesn't also press A), B / START / CLOSE leave (BACK on a friend's page). Values apply live: the
save's options straight into gSaveBlock2Ptr (FRAME reloads its tiles), display / pad through the platform API, co-op
into gMpConfig; leaving saves moemon_display.ini, moemon_controls.ini and the co-op ini, calls MP_MonArt_Changed if
CREATURES changed, and on the map plays the right song if BIKE / SURF MUSIC changed. ShownKey (every row's value, the
pad state, a friend's shown size) redraws when anything changes outside (F11, a controller, a friend coming or
going). START no longer has SETTINGS (display_menu.c is gone) and CO-OP no longer has SPECTATE (both moved here).
Rows: GAME = the originals + TYPE ICONS / NAME CASE / CREATURES + BIKE MUSIC / SURF MUSIC; DISPLAY = FULLSCREEN, WINDOW
SCALE, SCALING, FILTER, VSYNC; CONTROLS = CONTROLLER (A: press a button on it), PAD BUTTONS, STICK RUN, RUMBLE, BUTTON
ICONS; CO-OP = FRIENDS' SCREENS, a row per friend, NEW FRIENDS, AUTOSAVE (0 / 5 / 10 / 15 / 20 / 30 / 45 / 60 min),
FLAG RANGE (1-8), MOENAV CALLS.
BIKE MUSIC / SURF MUSIC (gMpConfig.bikeMusic / surfMusic, ini bike_music / surf_music): bike.c GetOnOffBike and
field_effect.c FldEff_UseSurf skip the song change; overworld.c MpRideMusic turns MUS_CYCLING / MUS_SURF into the map's
own song in Overworld_PlaySpecialMapMusic and keeps the song playing for MUS_UNDERWATER; TryFadeOutOldMapMusic doesn't
fade out when diving (sMpSeaSong remembers the sea's song); TransitionMapMusic keeps the current song for MUS_UNDERWATER.
BUTTON ICONS (gamepad.c sIconSet, moemon_controls.ini button_icons): Gamepad_IconFamily returns the set picked, else
the last device. MOENAV CALLS (gMpConfig.moenavCalls, ini moenav_calls = all / battles): match_call.c
SelectMatchCallTrainer refuses a random call unless the trainer would ask for a battle (same route and eligible, or
ShouldTrainerRequestBattle, the day's fixed draw); scripted calls (StartMatchCallFromScript) never go through it.
Harness: `mp optionstab N`, `mp iconfamily`, `mp matchcalltest N`, `mp mountbike N` (the game's own GetOnOffBike),
`mp ridemusic BIKE SURF`, `mp music [play]`. Test clients each get their own controls ini (run1/run2/runN.sh
MOEMON_CONTROLS_CONFIG). Tests: options_tabs, music_options, spec_menu (the CO-OP tab with real keys).


## DISPLAY > FRAME RATE (1.171.4; display.c Display_PresentSlot, option_menu.c OPT_FRAMERATE)
The user: "cap framerates at 60, 120, or uncap them entirely. An uncapped player is experiencing screen tearing. ...
the default be Moemon Emerald Kai's default FPS." The game itself always runs 60 frames a second (sdl2.c
fixedTimestep); FRAME RATE caps only how often the picture is presented: 60 (DISPLAY_FPS_60, 0, the default: the
DisplayConfig field is last, so the initializer leaves it 0), 120, UNCAPPED. In the field a picture is shown only when
there is a new frame (60 a second either way); the card games, fights, DANCE, BADGE CASE, STADIUM screens, contests,
mining and ORRE's world map present every loop, and with VSYNC off that was over 1,000 a second (the tearing).
Display_PresentSlot allows one present per 1/cap s, each slot due a little early (step/8, at most 2 ms: refreshes jitter)
and a long-overdue one restarting the count; sdl2.c's present branch asks it, and falls to the SDL_Delay(1) branch when
not due (NeedsPresent stays set, so nothing is lost). Lockstep (one game frame per N refreshes with vsync) only when the
cap reaches the refresh: below it, not every refresh is presented and vsync can't pace the loop. Saved in the display
settings file as `framerate = 60 | 120 | uncapped`; harness `display framerate N`; log "[display] frame rate X".
MOEMON_FPS_LOG=1 prints "[fps] 60 game frames/s, N shown" (checked by hand, outside the harness, which never presents:
60 / 120 / ~1500 with every loop asking to present and VSYNC off). The hint: TURN VSYNC ON IF THE PICTURE TEARS while
VSYNC is off (only vsync removes tearing; a cap makes it rarer). Test frame_rate (the row, its hints, the saved value).
## Ball entrance and recall effects

Per Moemon, next to the ball style: MON_DATA_MP_BALLFX (PokemonSubstruct0's spare `filler` u16: form 0-3, particles
4-7, energy color 8-11, recall 12-14), MON_DATA_MP_BALLFX_EXT (8 bits: the markings byte's top 4 bits and the spare
ribbon bits; bit 0 form bit 4, bit 1 particles bit 4, bits 2-3 color bits 4-5, bits 4-6 recall bits 3-5; 0 in Moemon
from before, so they keep their effect; MON_DATA_MARKINGS only touches the low 4 bits) and MON_DATA_MP_BALLFX_SOUND
(BoxPokemon's spare flag bits). MP_BallFx_Pack / Unpack: 24 bits (base | ext << 16); MP_BallFx_SetBoxMon writes all
three. All in the Pokémon's data, so trades, the shared PC and link battles carry them. src/mp/mp_ballfx.c (engine,
names, presets), src/mp/mp_ballfx_editor.c (editor), mp_ballunlock.c (which pieces a save may pick), art from
tools/moemon_ballfx/gen.py -> src/mp/mp_ballfx_gfx.h. Debug: `mp ballfx SLOT F P C R S` / `mp ballfx SLOT preset N`,
`mp fxedit SLOT`, `mp fxget SLOT`, `mp party` prints fx. Logs: "ballfx: entrance form F part P color C",
"ballfx: recall R color C", "ball fx: preset NAME" (editor).

Pieces: 27 forms (DEFAULT + 11 + 15 newer), 31 particle sets (DEFAULT, NONE, 14 + 15 newer), 37 recalls (DEFAULT + 6
+ 30 newer), 41 energy colors (the ball colors, mp_ballstyle.c). The ones from MPFX_FORM_FIRST_EARNED (12),
MPFX_PART_FIRST_EARNED (16), MPFX_RECALL_FIRST_EARNED (7) and MP_BALL_FIRST_EARNED (11) on are earned
(MP_BallUnlock_Has): half by an achievement (mp_ballunlock_ach.h: {kind, index, achievement id}; it counts as soon as
the achievement is done, so old saves have theirs, and the achievement's reward text names the piece), the other half
are MOEGATCHA prizes (MP_BallUnlock_Give, save key "fxu:<c|f|p|r>:<index>"). mp_gatcha.c prize kind K_FX (POKE BALLS
banner R / SR / SSR, STANDARD SR): the piece is picked at the pull among MP_BallUnlock_PrizeCount (45), one already
had is a MOEGATCHA TICKET ("gatcha: ball piece N already had: a ticket"). Pickers step only through pieces the save
has (MP_BallUnlock_Step); the editor's PRESET list skips a ready-made preset with a piece the save hasn't earned
(MP_BallFx_PresetUnlocked). Only choosing is limited: other players' and traded Moemon play whatever they carry.
`MOEMON_FX_UNLOCK_ALL=1` unlocks everything; `mp fxunlock KIND INDEX` / `mp fxunlock all` (all prizes) print what's
left; `mp gatchafx N` makes the next pull prize N. Tests: fx_storage, fx_preset_lock, fx_preset_all, gatcha_fx.

MY PRESET 1-6 live in the save's .coop file ("fxpreset1" = bit 30 used | bit 29 layout 2 | sound << 24 | the 24-bit
pack; saved before layout 2: bit 30 | sound << 16 | the 16-bit pack; MP_BallFx_GetUserPreset / SaveUserPreset /
WhichUserPreset, MP_BallFx_EffectName names a mix for the editor and the summary). Editor rows SAVE AS (ASK_REPLACE
when the slot holds another mix) and APPLY TO PARTY (ASK_PARTY; party Moemon that aren't eggs); the questions and
"saved" notes use the info box. Tests: fx_presets, fx_mypreset6.

Art: indexed pixels with one palette, sFxPalette[FX_PAL_COUNT]: 1-15 the base colors, 16/17/18 the energy color and
its light / dark shade (filled in per particle), 19 on the colors of the game's own battle animation art, which gen.py
imports from graphics/battle_anims/sprites (imp / frames_of: Attract's hearts, Sing's notes, Razor Leaf, Ember, Surf's
splash and water column, Pay Day's coins, Petal Dance, Focus Energy recolored to the energy color, Snore's Z, Ice
Beam's ice chunk, ...). The palette is faded once a frame (sPalNow). Particle animation: nFrames / frameTime from art,
framePhase, PF_ONCE (keep the last frame), PF_PINGPONG; PF_FLIPX mirrors; MOVE_BOUNCE (bounces on the ground line ty,
then rests), MOVE_SETTLE (eases to tx, ty by frame dRadius, then stays). Bodies can turn (BodyTurn: scale + rotation
in the OAM matrix). FieldScale shrinks the big art for followers. With the AUTO sound some newer recalls play their
own sound (RecallSong) after the game's ball sound.

Two halves:
- Bodies (the Moemon's own sprite, Task_FxBody): palette blends (silhouettes, glows), the OAM matrix (DOUBLE mode;
  BodyScale keeps the feet on the ground), mosaic, blending (BLDALPHA for the haunted fade / dissolve), flicker.
  Entrances last FORM_LEN = 16 frames (the game's send-out: emerge + palette fade), recalls RECALL_LEN = 22. BodyEnd
  puts the sprite back exactly. MPFX_FORM_VANILLA / MPFX_RECALL_VANILLA are the game's own as bodies (followers).
- Particles: not sprites. sParts (1024) are moved by Task_FxManager and drawn by MP_BallFx_Composite over the finished
  frame (platform VDraw, before the battle emotes): nearest-neighbor scale / rotation / stretch, 16-level alpha,
  BLEND_ADD (light) and BLEND_GLOW (adds on dark pixels, paints on bright ones), trails, fades, the game's palette
  fade applied too. PF_UNDER skips pixels the Moemon sprite covers (MonPixel reads its tiles from VRAM, through its
  matrix), so ground effects and the far side of orbits are behind it; MonSquares turns the sprite into 4x4 squares
  in its own colors (digital form / shutdown, dissolve). Spotlight (dim everything but a dithered lit cone) and flash
  are screen passes in the compositor. In battle nothing draws over the text box (y >= 112) unless PF_NOCLIP; the
  editor clips to its field (MP_BallFx_SetClip). Particles only draw on the screen that spawned them (sPartScreen).
  Several entrances at once (doubles / triples) scale the counts down (Budget).

Battle hooks: pokeball.c SpriteCB_ReleaseMonFromBall (DEFAULT parts stay the game's own; a custom form skips the
emerge affine anim and the ball fade task, HandleBallAnimEnd_MpFx waits for the body, then the NORMAL affine anim ends
so the cry and idle anim start as usual); battle_anim_throw.c AnimTask_SwitchOutBallEffect runs the custom recall
(Task_MpWaitRecallFx keeps the anim script waiting) and AnimTask_SwitchOutShrinkMon does nothing then. The send-out
turbo (MP_SendOutRunning) speeds the effect up with the rest. NPC trainers' and wild Moemon are always DEFAULT.

Editor: SELECT on the summary's POKé BALL page (Task_MpStartFxEditor, like the rename round trip; back on the ball page:
sMpStartOnBallPage + InitBGs sets the layers as if scrolled there). Battle background (TallGrass), the Moemon on the
player's platform (CreateMonPicSprite_Affine; SELECT front/back), the panel and a description box (wrapped by width).
The preview loops: ball drops in, opens, entrance, 56-frame pause, recall.

Followers: MpState.followerFx (24 bits: the wire state's byte 23 carries bits 16-23) + followerFlags bits 1-3 sound,
4-5 sent-out count, 6 recall playing (MP_WIRESTATE_SIZE 24, protocol 31).
A count change while the follower is around: a mini ball (particle) is tossed from its owner to its
tile and it comes out with its effect (DEFAULT = MPFX_FORM_VANILLA). Called back: sLeavingState keeps it out until its
recall has played. Tests: fx_coop, fx_triple, fx_switch, fx_follow, and with the newer pieces (their extra bits)
fx_coop_new, fx_trade, fx_follow_new.
Follower friendship (mp_follower.c): +5 when chosen (JoyOfBeingChosen, once a day per personality, save key
followjoy:DATE:PID) and +1 every 128 steps (MP_Follower_OnWalkSteps from field_control_avatar.c, on top of the party's
50% walking roll). Test: follow_joy.


## TEAM PADDING (host setting)

HOST A GAME > TEAM PADDING (mp_setup.c HOST_PADDING, gMpConfig.trainerPadding, ini trainer_padding, default on). The
room creator sends MPR_RULES {u8 padding, u8 animSpeed} to each friend who joins, right before the welcome note (mp_main.c
SendWelcome); MP_TrainerPadding() is the host's value when heard, else ours (MOEMON_TRAINER_PADDING=0/1 overrides
ours, for tests). The battle master decides everything with it: CoopTrainerTeamSize (Double needs 2, Triple 3) and
MP_Coop_FinishTrainerParty (exactly +1 when on, never more; logs "coop: trainer N party a -> b" or "party a, no
padding"). Protocol 26. Tests: tri_padded (Tommy 2 -> 3, Triple), coop_one_mon (Josh 1 -> 2, Double), tri_no_triple
(padding off: Tommy's own two, Double, "room rules ... off" heard by BOB).

## PMD Collab followers (mp_pmd.c, mp_bigsprite.c; data from tools/moemon_pmd)
Followers (yours and friends') and Garden Pokémon are PMD Collab overworld sprites (github PMDCollab/SpriteCollab,
CC BY-NC 4.0; artists in dist_extras/PMD_CREDITS.txt, packaged). tools/moemon_pmd/import.py SPRITECOLLAB_DIR writes
graphics/moemon/pmd/pmd.bin (one raw-deflated chunk per Pokémon: national dex 1-1025 where the collab has a sheet;
387-493 added later with `--append 387-493` from a newer collab checkout, 494-1025 (Gens 5-9, 481 of 532: the collab
has no walk sheet for the rest yet; 1.199.5) with `--append 494-1025` under the same rules, nothing resized; the rest kept byte for byte, variant 0 normal, 1 female, 2/3
shiny / female shiny when the shiny colors need pixels of their own), src/data/mp_pmd.h (the index) and the credits.
A chunk ('PMD2'): bpp 4 (8 for the few shiny sheets with 16+ colors: all colors kept), palette and shiny palette (one
set of pixels when the (normal, shiny) color pairs fit in 15), 29 animations (PMD_ANIM_*), each frames x 8 directions
(rows: down, down-right, right, up-right, up, up-left, left, down-left; 1 row when the sheet has one) with durations in
60ths; a frame = the picture cropped to its pixels with its top-left from the ground point (the sheet frame's center,
where PMD draws the shadow). pmd.bin goes in with __asm__ .incbin (mp_pmd_data.c; .rdata on Windows; json_data_rules.mk
makes the object depend on it): INCBIN would spell 13 MB out as C text. mp_pmd.c inflates a sheet (stbi_zlib) when it's
first shown, shares it, frees it 5 s after the last view lets go (CACHE_MAX 48).
Big sprites (PC only): struct Sprite has mpBig. AddSpriteToOamBuffer writes such a sprite's entry in its sorted place with
shape 3 (prohibited on the GBA) and tileNum = an index into a side list (mp_bigsprite.c: picture, exact position,
flips, an affine pivot); the list is double-buffered and swapped in LoadOam, so it always matches the OAM shown.
gba_easy_draw.c DrawBigSprite draws the whole picture on each line through the same PutObjPixel as other sprites
(priority, blending, windows, battle weather), so depth with the player, NPCs and grass is the game's own. Colors 1-15
are the sprite's palette slot (fades, weather, Stadium hue); 8-bit pictures' colors 16+ follow the slot's fade
(MP_FadeFit_FromColors, MP_Pmd_Tick). Affine: a reflection copy turns around its own point (mirrors at the feet:
followfx puts it at ground + 6, the bottom of the tile, as the player's); anything else around the picture's middle
(ball effects: mp_ballfx.c BigFrame / BodyHeight / MonX / MonY / MonPixel read the big frame).
Placement: the ground point is PMD_GROUND_DY (8) below the old 32x32 frames' center (the tile's middle). Depth: Attach
zeroes centerToCornerVec, so MP_Pmd_SetSubpriority reads the depth as the old frames had it (centerToCornerVecY -8 for
the call); before 1.22 a Pokémon right below its Trainer shared their depth band half the time and was drawn behind.
A big follower (MP_Pmd_Reach, half its picture's bigger side, over 18) is drawn up to 16 pixels farther from its Trainer
(pushX / pushY, away from their tile, 1 pixel a frame; the depth from where it stands). Facing: the 4 ways only (1.22:
no diagonal rows or turning steps; SPIN looks down, right, up, left). Hops (HOP, LEAPFORTH, ROTATE, POSE, TUMBLE): the
sheets' rise (made for a top-down dungeon) is cut to a third (MpBigSprite.lift, UpdateLift: the lowest frame's bottom
is the ground). Fast (running, biking): a walk whose whole cycle is over 30 frames gets an extra tick every other frame;
quicker ones keep their pace (1.21 doubled every walk: some ran far too fast).
OPTIONS > DISPLAY > FOLLOWERS (gMpConfig.followerSprites, ini follower_sprites, MP_PmdWanted): DEFAULT the original Moemon
sprite for followers on the map and PMD for the Garden's Pokémon, PMD both, ORIGINAL both; switching rebuilds the
sprites at once (MP_Follower_Update / Draw compare pmdOn). Tests: MOEMON_FOLLOWER_SPRITES (the starting value),
`mp followsprites N`; follow_sprites, pmd_depth. Standing with nothing to do: a DEEPBREATH every 12 s,
SIT after 40 s. A sheet missing an animation plays the nearest it has (sFallbacks: SLEEP -> LAYING -> EVENTSLEEP -> SIT ->
IDLE, EAT -> NOD -> IDLE, ...; WALK last, every sheet has it). No PMD sheet: the Moemon frames as before.
Poses -> animations (LIFE_POSE_*, MP_Pmd_Animate; Moemon sprites show MP_LifePose_Base's nearest old pose):
NONE IDLE (DEEPBREATH, SIT) | SIT SIT | NAP SLEEP (facing down) | HOP HOP | SHAKE EAT (rummaging, digging, sniffing) |
SPIN IDLE turning round | LOOKUP LOOKUP | EAT EAT | SPAR ATTACK / SHOOT / STRIKE (dex % 3) | NOD NOD | JOY POSE |
TWIRL ROTATE | TRIP TRIP / TUMBLE | HURT HURT / CRINGE | CHARGE CHARGE / SHOCK (dex odd: the second) | FLOAT FLOAT |
LEAP LEAPFORTH | PULL PULL | BREATH DEEPBREATH | LAY LAYING.
Where they come from: foraging and munching foliage EAT; basking LAY; storms CHARGE; sparring SPAR; the new-body stumble
TRIP; a squabble HURT; greeting a friend it's fond of / the double take / greeting its Trainer in the Garden TWIRL;
leveling up (back on the map: mp_life_field.c lastLevel) TWIRL; talking NOD; petting (warm) and praise, keepsakes,
being loved, a proud evolution JOY; fed EAT (a flavor it dislikes HURT); after a nap BREATH; partway through a hint,
with its Trainer within 3 tiles, PULL (facing them); Ghost / Psychic types investigating (field) or looking about
(Garden) sometimes FLOAT by the water; Garden pursuits end in LEAP / JOY, teaching NODs, a milestone LEAPs.
Network (protocol 47): poses 7-19 travel as before (wire state lifePose; Garden actors: byte 11 = dir (2 bits) | pose
<< 2), shiny in followerFlags bit 7 and the Garden actor's byte 6 bit 1. Debug: `mp pmd [SLOT]`; MOEMON_DEBUG_PARTY
"280:15*" = shiny. Tests pmd_follower, pmd_remote (and every follow_*, fx_follow*, garden_*, life_* test runs with them).
A very tall follower trailing south of its Trainer covers them (the depth order is the game's: it's in front).

## Graphics past the GBA limits (PC only)

include/gba/defines.h: OBJ_PAL_SLOTS 64 sprite palettes (the GBA's 16, then 16-63 right after them in PLTT and the
palette buffers, so OBJ_PLTT_ID(n) works for any slot), OBJ_TILE_COUNT_EXT 4096 sprite tiles (128 KB of OBJ VRAM),
OAM_ENTRY_COUNT 256, MAX_SPRITES 128. struct OamData is 12 bytes on PC (tileNum 12 bits, paletteNum 6 bits; field
order and names unchanged), OAM_SIZE follows (static assert in sprite.c). gOamLimit is u16 and defaults to
OAM_MANUAL_BASE (192): the last 64 entries stay for code that fills OAM by hand (digit_obj_util, confetti_util,
link_rfu_3 - their old fixed 64 / 125 now count from OAM_MANUAL_BASE / OAM_ENTRY_COUNT). Both renderers walk all
OAM_ENTRY_COUNT entries and read palettes as PLTT + 0x200 + paletteNum * 32. Matrices stay at 32.

Palettes: sprite.c MpFreePaletteSlot gives the GBA's 16 first, then 16+; MpPrefersExtraSlot tags (co-op palettes,
POKé BALLS 55000-55039 incl. their particles and the battle shadow, mp_ballstyle 0x56A0-0x56DF / 0x5710-0x575F) go
to 16+ first, so co-op never borrows or evicts the game's slots any more (MpFreeSlot tries 16+ first;
MP_MakeRoomForPalette only looks at 0-15). Palette masks have no bit for slots 16+: palette.c
MP_MaskTakesExtraPalettes includes them in fades / blends / tints whose mask has 8+ sprite bits (screen fades, "all
but the attacker"), not in ones aimed at a sprite or two. Use MP_BlendSpritePalette / MP_BeginSpritePaletteFade (by
slot) for one sprite's palette when it may be 16+ (the capture "ball darkens", battle_anim_throw.c). Weather tints
16+ like the game's dynamic sprite palettes (field_weather.c WEATHER_PAL_COUNT; the co-op overlay palette stays
untinted). Reflections of sprites in co-op palettes (16+, or a borrowed slot holding a co-op tag: friends, followers)
use mp_followfx.c MP_ReflectionPalette (field_effect_helpers.c ReflectionPaletteFor, SpriteCB_Reflection): a co-op slot
tagged 0x5B00 + the source slot, holding the source's colors washed 42% toward white (MP_ReflectionTint, the tint of
LoadPlayerObjectReflectionPalette for the player's own looks), rewritten each frame from the source (its fade fitted
with MP_FadeFit_FromColors). The game's palettes keep their hand-made reflection palettes. MP_ReflectionPalettes_Sweep
(MP_FrameUpdate) frees the ones no sprite shows; MP_MakeRoomForPalette gives them up first (the reflection then falls
back to the source's colors). Log "reflection palette: slot"; test follow_reflect_remote.
Running out of sprites, palettes or tiles prints "[gfx] out of ..." (tests: UNEXPECT "[gfx] out of"); `mp pals`
lists every used slot. Test: gfx_pals_triple.
OAM indexes are u16 (sprite.c AddSpritesToOamBuffer / AddSpriteToOamBuffer / AddSubspritesToOamBuffer): the slot
machine sets gOamLimit = OAM_ENTRY_COUNT (256) and a u8 index never reached it (endless loop, black screen; test
slots_online). Emerald's object palette table ends with an empty entry while FindObjectEventPaletteIndexByTag looks
for OBJ_EVENT_PAL_TAG_NONE: on PC the end marker is there (BUGFIX branch kept under PORTABLE), so a tag that isn't in
it (a co-op avatar's, 0x1381+) no longer loops forever (the shop's map view with a friend in it; test shop_online);
the shop colors friends' avatars with MP_Overworld_MenuSpritePalette.

## Type icons (OPTIONS > TYPE ICONS)

gSaveBlock2Ptr->optionsTypeIcons (one of the 4 spare bits after regionMapZoom; old saves read OFF). option_menu.c has
eight rows 14 pixels apart (OPTION_ROW_H, 16 in the original). mp_typeicons.c draws 11x11 icons
(tools/moemon_typeicons/gen.py -> mp_typeicon_gfx.h, BGR555 with bit 15 = drawn) over the frame from sdl2.c VDraw after
the triple cards, layered as in the user's triple mock-up: the secondary type behind (2 pixels out from the box's
outer ring, 2 below its top), the primary in front (6 out, 6 down); one type = the front icon only. Outer ring of a
healthbox: right of a foe's at box sprite x + 60, left of yours at x - 23, top y - 14 (measured, same in singles and
doubles); in triples the card body (MP_TriCards_Place). They follow the box's
x2/y2 and invisible, fade with gPaletteFade and use gBattleMons types when its species matches the party Mon (link
battles: the games that don't run the engine have no gBattleMons types, so species types there). No Fairy in Kai.
Debug: `mp typeicons 1`, `mp options`; MOEMON_TYPEICON_DEBUG=1 logs box positions.
Battle animations' "battle background" palettes (GetBattlePalettesMask, AnimTask_BlendColorCycleExclude) are 2-3 on
PC, not 1-3: BG palette 1 in battle is the OPTIONS window frame (LoadBattleMenuWindowGfx), and co-op windows that
stay up during other battlers' moves (doubles/triples) flashed white with every backdrop flash (Double-Edge,
Take Down...). The backdrop itself is 2-4.

## Ball effects: the editor's lists, 90 more pieces, Platinum's and Black's art (1.202.0)

The editor (src/mp/mp_ballfx_editor.c, the user's mock-ups from tools/moemon_ballfx/mockups.py): each row opens a list
of every piece of its kind (MODE_LIST: earned and locked, ★ favourites ("fxfav:<c|f|p|r>:<index>"), NEW until seen
("fxseen"), filters ALL / OWNED / ★), the color row a grid of all 41 (BG palettes 5-14), PRESETS a list with chips for
MY PRESET 1-6 (TEXT_PAL 10-14); the preview's recall leaves to the left as battles' do.

90 more pieces (include/mp.h after MPFX_FORM_RIBBON's line: 35 forms MPFX_FORM_BOULDER..RIBBON, 20 particle sets
MPFX_PART_BALLS..SEALS, 35 recalls MPFX_RECALL_ROCKTOMB..BLACKOUT), each earned by a KANTO / JOHTO / SINNOH
achievement (mp_ballunlock_ach.h). Their code is src/mp/mp_ballfx_more.inc.c (MoreEntranceFrame / MoreRecallFrame /
MoreParticles, included by mp_ballfx.c); a piece's length is BodyLen -> MoreLen (forms 26, recalls 28 frames; the
battle waits on MP_BallFx_BodyRunning). Helpers there: Size (a part sized by its longest side, ArtSize), SkyY (art
from above stops over the HP boxes: Head - 16, never off the top), Fling, Puff, SettleAt. SOMERSAULT, CARD FLIP and
the jumps were redone (Ease); every recall heads left (DASH / DIVE dir -1, battle_anim_throw.c's target x - 56 for
both sides) but those that go up or down.

Art from the DS games' move animations: Platinum's waza_particle / ball_particle / particledata / pl_etc_particle
NARCs and Black's a/0/0/6, a/2/1/6, a/1/1/5, decoded from their SPA / SPT particle files (tools/moemon_ballfx/
ds_particles.py: A3I5, A5I3, 4 / 16 / 256 colours, 4x4 and direct), the pieces picked in ds_pieces.py (~290, keys like
"pl:waza:52:1"), packed by build_ds_pack.py ("MFXD", v1: w, h, offset each; RGB555 then 0-16 alpha) into
sinnoh/ballfx_platinum.pak and unova/ballfx_black.pak: ROM-made, never committed, built by the release
(tools/sinnoh/rom_pack.sh, tools/unova/make_pack.sh) and shipped. FXD_* ids start at FXA_COUNT; DsArt() loads the
packs (Updater_ExeFile), without them each piece falls back to an FXA stand-in (sDsFallback). MOEMON_FX_NO_DS=1
forces the stand-ins. FxPart.tint multiplies (TINT_ENERGY: the energy color), so one flame comes in many colours.
Checked in Single, Double and Triple battles (scratchpad scripts burst.sh / battle.sh: `mp triple`, `mp double`).

## HGSS POKé BALLS (1.26: battle and summary balls)
The thrown / sent-out / summary ball sprites are the HEARTGOLD / SOULSILVER sheet (docs/user_images/35.png, ripped by
Sunday-Doneko, credited in dist_extras/README.txt; tools/moemon_balls/hgss_balls.py writes graphics/balls/<ball>.png).
Each ball: eleven 16x32 frames (include/pokeball.h BALL_FRAME_*): 0 closed (the sheet's first row, the round ball, as in
menus: docs/user_images/36.png; the sheet's squashed row 8 isn't used), 1 open (23 px tall, its base on the closed
ball's), 2 empty, 3-10 spinning (the sheet's rows 0-7). The ball's middle is the sprite's (8, 16), so every caller's
coordinates are as with the old 16x16 balls. OAM 16x32 affine double; anim tile offsets are BALL_FRAME(n) = n * 8;
BALL_ANIM_SPIN (7) loops the spin frames (2 frames each). StartBallSpin (pokeball.c) starts it for a throw
(battle_anim_throw.c SpriteCB_Ball_Throw), the player's send-out flight (instead of affine anim 4) and the BALL EFFECTS
editor's drop; landing goes back to frame 0. GENESIS / EPOCH sheets have their 16x16 art in every frame
(MP_BallStyle_SpriteHasSpin FALSE): those still turn with affine anim 4. Palettes: POKé BALL's reds are slots 1-3 (dark
to light) and it uses no slot past 8: COLOR ramps go into 1-3 (ramp shades 1-3), decorations take 9-15. Decorations:
the closed frame at (6, 11), and on each spinning frame where 40+ red pixels face the screen, at their middle, over red
pixels only (DecorateSpinFrames). Special balls with art in the sheet (LOVE, FRIEND, FAST, LEVEL, LURE, HEAVY, MOON,
HEAL, DUSK, QUICK) load their own sheet (tag TAG_MP_BALL_HGSS 0x57B0 + special) and palette (TAG_MP_BALL_SPECIAL +
special); DREAM is the POKé BALL in its ramp. Test hgss_balls (shots by hand: send-out spin, MASTER BALL throw, blue
POKé BALL with a STAR, GENESIS, the summary's ball).

## GENESIS / EPOCH BALLS (Pokémon Red's and Crystal's POKé BALLS)

Items ITEM_GENESIS_BALL (ITEM_052) / ITEM_EPOCH_BALL (ITEM_057), special balls 12 / 13 (style `c000` / `d000`, kept
as POKé BALL + style like the other special balls); MoeGatcha BALL banner only.
- Catch (mp_legacy_catch.inc.c, plain C, shared with tools/test/legacy_catch_test.c which checks it against
  register-level transliterations of pokered af51989 ItemUseBall and pokecrystal 97187cd PokeBallEffect: run
  `tools/test/legacy_catch_test.sh`). Red: Rand1 - status (25 sleep/freeze, 12 others; underflow catches), `<=`
  catch rate, W = MaxHP*255/12 / max(HP/4,1) (> 255 catches), Rand2 <= X; failures show 0 (a miss: BALL_MP_MISS,
  caseId 6) to 3 shakes from Z. Crystal: A = rate*(3M-2H)/(3M), min 1, +10 / +5 (the +5 fixed), saturates at 255,
  caught when rand <= A; failures roll wobbles from the table. The 341+ max HP overflow is fixed by quartering
  then halving until 3*MaxHP fits. Catch rate comes from the encounter's species (gEnemyParty), so Transform
  doesn't change it.
- Resolved once in Cmd_handleballthrow by the game running the battle (mp_legacy_balls.c MP_LegacyBall_ResolveThrow),
  the result goes out in the usual BALLTHROWANIM caseId; messages per game via MP_LegacyBall_String (gLastUsedItem).
  Tests: `mp legacyrand B,B,...` rigs the next random bytes (Red draws 1-2, Crystal 1 + wobbles).
- Animation (mp_legacy_anim.c): tools/moemon_legacy/anim_bake.py runs both games' battle-animation engines offline
  from the pret checkouts (`python3 tools/moemon_legacy/anim_bake.py REFS` with pokered/ and pokecrystal/ in REFS)
  and writes mp_legacy_anim_data.h: per-frame OAM, events (sounds with Crystal's pan, Red's hide/show, Crystal's
  shrink steps) and tiles. Special_BallThrow jumps to Special_MpLegacyBallThrow for these balls. Drawn over the
  frame (VDraw, like mp_ballfx.c) below y 112 (the text box stays in front); touching tiles move as one object
  (each object's centre is mapped from the GB positions (38,96) / (124,56) onto the thrower / target, its tiles
  keep their 8 px spacing: mapping each tile on its own opened gaps through the ball).
- Send-out / recall: a Moemon in one of these balls with no ball effect of its own (MpBallFx defaults) comes out
  the original way (pokeball.c hides the Emerald ball; Red: poof, then 1 tile / 3x3 / 5x5 / whole; Crystal: poof +
  3x3 / 5x5 / whole every 4 frames) and goes back shrinking (battle_anim_throw.c AnimTask_SwitchOutBallEffect).
  Kai pics are 8x8 tiles: the 5x5 / 3x3 steps use tiles {0,1,4,6,7} / {0,4,7}.
- Art: tools/moemon_balls/legacy.py makes the 24x24 item icons and mp_legacy_ball_art.h (the supplied 12x12 ball),
  which mp_ballstyle.c draws into every frame of the ball sprite (summary, battle).
- Sounds (mp_legacy_sound.c): tools/moemon_legacy/sfx_render.py renders the GB sound effects from the disassemblies
  into mp_legacy_sfx.h; mixed into m4aSoundVSync's output (music_player.c), panned when the sound option is STEREO.
- Debug: `mp ballstyle SLOT HEX` sets a party Moemon's ball style. Tests: legacy_solo, legacy_coop.

## The ASTRAL BALL (a sure catch, and shiny)

The user's design (2026-11-04; art docs/user_images/69.png battle sheet, 70.png BAG icon): ITEM_ASTRAL_BALL (ITEM_058,
88), special ball 14 (MP_SPECIAL_ASTRAL, style `e000`; 14 was the last free special index: 15 is a color bit), MoeGatcha
BALL banner ULTRA x1 and EX x2 (beside the MASTER BALL). Art: `python3 tools/moemon_balls/astral.py` (the sheet in
the HGSS layout -> graphics/balls/astral.png like hgss_balls.py; the icon's 24x24 middle -> moemon_astral_ball.png/.pal).
- Catch: Cmd_handleballthrow sets odds 255 (caught on the throw, three shakes like the MASTER BALL). The ghost battle's
  dodge (gMpUncatchableWild) and trainers' blocks still apply.
- Shiny: pokemon.c MP_Astral_MakeShiny, from MP_Ball_SetCaught and again in GiveMonToPlayer after the OT re-key (a
  co-op catch is made with the host's ID). A new personality: low half searched from the old one, high half picked
  for shininess, keeping nature, gender, UNOWN's letter and WURMPLE's class (only SPINDA's spots move); the four
  substructures are re-sorted for the new personality and the checksum redone. Logs `astral: species ... ->`.
- Not a re-housing ball (MP_BallStyle_CanRehouse): the summary's POKé BALL page and the phone (export "catchonly")
  never offer it, since only a catch makes an ASTRAL Moemon shiny.
- Looks (src/mp/mp_astralfx.c, no sprite or palette used, the art untouched; the user's design, 2026-11-04):
  MP_AstralFx_Prism (sdl2.c, right after DrawFrame and the BAG / CANDY JAR pictures, before weather and tints)
  finds the ball's pixels by its palette's colors inside its box and tints them with a diagonal rainbow that slides
  and breathes, under it a slower shimmer of lighter and darker patches (two triangle waves meeting); outline and
  shine kept. MP_AstralFx_Composite draws silver four-pointed sparkles around it, a trail while it moves, darker
  steel-silver over bright backgrounds, fading with its palette.
  Only an ASTRAL BALL that hasn't caught anything shows them: item icons (item_icon.c MP_AstralFx_Icon; a tile
  checksum drops reused slots) and thrown balls (battle_anim_throw.c MP_AstralFx_Thrown, on every player's screen).
  At the click (SpriteCB_Ball_Capture_Step, MP_AstralFx_Caught) the sheen fades to the ball's own grey over
  FADE_FRAMES and the sparkles, plus a ring of twelve, fly into it; the summary's ball and send-outs are plain.
- Test astral_ball (four full-HP catches incl. RAYQUAZA, check.py: shiny, nature, gender, UNOWN letter, WURMPLE;
  `mp monid SLOT`; shots: flight, shakes, the click, the summary's plain ball, the BAG).

## Fishing as Gen 1 had it (1.97.0)

The user (2026-11-04) found Emerald's fishing minigame no fun: field_player_avatar.c's state machine now goes cast ->
the one-second wait -> Fishing_CheckForBite (the game's own odds: half the casts, SUCTION CUPS / STICKY HOLD more; the
map's fishing table) -> "Oh! A bite!" (first line) held FISHING_BITE_PAUSE frames (A skips) -> the battle, or "Not even
a nibble!". Fishing_ShowDots / CheckMoreDots / MonOnHook / GotAway stay in the table but are never reached (InitDots
jumps to FISHING_CHECK_BITE, WaitForA to FISHING_START_ENCOUNTER), so no reaction timing, no extra rounds for the
GOOD / SUPER RODS, nothing gets away. Log `fishing: a bite (rod N)` / `not even a nibble`; tests rig the roll with
`mp fishbite 1|2|0` (gMpFishBiteRig). SINNOH's TV fishing show and the LURE BALL's flag are fed as before. Test
fishing_gen1.

## NAME CASE and CREATURES (OPTIONS, this game only)

SaveBlock2 spare option bits: optionsNameCase (2 bits: MP_NAMECASE_AS_TYPED / CAPS / MIXED) and optionsPokemonArt
(1 bit). OPTIONS shows eight rows and scrolls (option_menu.c sTop, ROW_Y). Debug: `mp namecase N`, `mp creatures N`.
The OPTION header (the game's own name, "Moémon Emerald Kai") is printed with the filter off.
- NAME CASE (mp_textopts.c): text.c AddTextPrinter hands every string to MP_TextOpts_Filter, which copies it into a
  per-window buffer (the source is never changed) and recases the names it recognizes: species and NPC trainer names
  (built once, bucketed by first letter, longest first), the player, co-op friends, the party, the foe's party and
  link players in battle, the PC's current box (looked at per string). Words must stand alone and match exactly as
  stored (MatchAt): the same letters in another case are ordinary words ("If I may", "I hope", "red" vs the trainers
  MAY, HOPE, RED). Move, ability and item names of two or more words are kept whole first (KeepAt: WAILMER PAIL,
  SERENE GRACE, LEAF STONE). Debug `mp namefilter TEXT` logs TEXT as shown (~ stands for é). Mixed Case
  starts a word after a space or hyphen ("Ho-Oh", "Mr. Mime", "Farfetch'd"). The naming screen is skipped. Name tags
  (mp_overworld.c BuildNametag) use MP_NameCase_Recase. gMpTextFilterOff shows a string as written.
- CREATURES: include/data.h turns gMonFrontPicTable, gMonBackPicTable, gMonPaletteTable, gMonShinyPaletteTable,
  gMonFrontPicCoords, gMonBackPicCoords, gEnemyMonElevation, gMonFrontAnimsPtrTable (and pokemon.c
  sMonFrontAnimIdsTable) into MP_MONART(...) picks between Kai's (_Moe) and the original game's (_Pokemon,
  src/mp/mp_monart_data.c, generated by `tools/moemon_monart/build.py POKEEMERALD_CHECKOUT` from pret/pokeemerald;
  the vanilla pictures are still in graphics/pokemon). The Pokédex menu and PokéNav header graphics switch the same
  way (graphics.h). The text filter swaps MOé -> POKé and MOEMON -> POKéMON. Followers keep Kai's overworld art (asked for).

## Bigger BAG (mp_bag.c)

gBagPockets point at mp_bag.c's arrays (MP_BAG_*_COUNT in constants/global.h: 224 items, 64 of the others; stacks
MP_BAG_ITEM_CAPACITY 999, BAG_ITEM_CAPACITY_DIGITS 3; the Battle Pyramid's u8 bag keeps MAX_BAG_ITEM_CAPACITY 99).
SaveBlock1's pockets are untouched in size: save.c copies the first slots there before every write
(MP_Bag_SyncToSaveBlock in WriteSaveSectorOrSlot / HandleReplaceSector), sdl2.c StoreSaveFile writes the rest to
"<save>.bag" with gSaveCounter and a checksum of SaveBlock1's pockets, and LoadGameSave takes them back only when both
match. sdl2.c BackUpSaveFile rotates "<save>.bakN.bag" with the backups, and loading tries "<save>.bag" then each
"<save>.bakN.bag", so a .bak renamed back to the save gets its own extra slots. load_save.c (frontier bag swap) and the Wally tutorial bag use gBagPockets. Debug `mp bag`.

## Save files: the saves folder and three save files (1.61.5)
- src/platform/save_slots.c, include/save_slots.h. The save and everything named after it ("<save>.*": sidecars,
  .bakN backups, .summary) live in saves/slot1-3; saves/slot.txt is the one in use (gPlatformSavePath set before the
  save is read). A pokeemerald.sav beside the game (an older version's) and its "pokeemerald.sav.*" files move into
  saves/slot1 by rename, unchanged, when saves/slot1 has no save yet. --save PATH / MOEMON_SAVE (the tests) use that
  path and turn the slots off (the title menu is as before); dev builds read the slot's save, never move or write.
- Title screen (main_menu.c MpDrawSlotItem...): SAVE FILE is the last item (window 3 in the no-save layout, window 5
  in the saved one): LEFT / RIGHT the file shown, from its "<save>.summary" (name, region, badges, time; written by
  StoreSaveFile) or else the save's own SaveBlock2 (name, time); A on another file writes slot.txt and starts the game
  again (SaveSlots_Switch: CreateProcessW / execv; under MOEMON_TEST it logs and exits); SELECT asks twice in window 7
  and erases the file's "pokeemerald.sav*" files (SaveSlots_Erase; the file in use restarts empty). Harness
  condition "mainmenu". Test tools/test/save_slots.sh (a scratch game folder: the move, the switch, the erase).

## KANTO's rival battles, regional music, the ARCEUS trials (1.61.6)
- Quetzal's trainerbattle 13 (qz_trainerbattle_13: BLUE in OAK's lab and on ROUTE 22) is FireRed's
  TRAINER_BATTLE_EARLY_RIVAL: trainer, flags (1 heal after), the text when the player wins, the text when the rival
  wins. battle_setup.c sQzEarlyRivalBattleParams / EventScript_QzEarlyRivalBattle: no intro, the script goes on
  after the battle; a loss shows the rival's text (battle_main.c -> BattleScript_LocalBattleLostPrintTrainersWinText,
  battle_message.c B_TXT_TRAINER1_WIN_TEXT) and doesn't white out (CB2_EndTrainerBattle). Tests kanto_rival_win /
  kanto_rival_lose.
- Music: pokemon.c GetBattleBGM in JOHTO / KANTO -> MpRegionBattleBGM (MUS_RG_VS_WILD / TRAINER / GYM_LEADER for
  leaders and the ELITE FOUR / CHAMPION); Quetzal trainers' FireRed encounter music ids (0-13) play FireRed's
  encounter themes (PlayTrainerEncounterMusic), 14-23 JOHTO's. BattleSetup_StartLegendaryBattle's default was
  GROUDON's battle: now MUS_RG_VS_LEGEND (MEWTWO MUS_RG_VS_MEWTWO, LUGIA / HO-OH JOHTO's own in JOHTO). Tests
  battle_music_hoenn / _johto.
- qz_specials.c ArceusTrialWaits: KANTO's 17 ARCEUS trial objects stay hidden until FLAG_QZ_0x2E13 (ARCEUS's visit
  to the PALLET bedroom), ALTERING CAVE's Normal-type one (0x2E15) until the 17 are done. Test arceus_trials.
- Legendaries wait for the LEAGUE: RefreshStatics shows a region's statics only once MP_Region_Cleared(region), save
  PreLeagueLegend's (what the region's own games give before the LEAGUE: JOHTO's RAIKOU / ENTEI / SUICUNE, KANTO's
  ARTICUNO / ZAPDOS / MOLTRES, not their GALARIAN forms). The dreams (DreamAllowed) and the CHANSEY Dance wait too.
  Test legend_gate; the event tests run `mp regionclear` first. Wild battles ignore MOEMON_TEST_FOE_HP1 (trainers'
  parties only): the dream tests set DARKRAI's HP with `mp battlerhp 1 1`.
- Achievements: jalph (FL_ALPH 0x1076-0x1079), jbugwin (qz_bugcontest.c, first place), jmeloetta / jdarkrai /
  kmeloetta / kdarkrai (the statics' done flags), karceus (FL_ARCEUS_TRIALS: the 17 done flags), karceusn (0x2E16).

## Battle intro diagnostics (1.61.5)
- src/mp/mp_battlediag.c, on with AllowSmallTweaks = 1 (or MOEMON_BATTLEDIAG=1). battle_main.c BattleMainCB1 names
  the intro step (MpIntroStage: GET MONS DATA ... EVENTS BEFORE FIRST TURN, NULL at the action menu); sound.c
  PlayCryInternal and pokemon_animation.c's front / back animation launchers report in. The log ("[diag]") gets the
  battlers (species, level, HP, cry number and whether it holds a sound, sprite), each step with its frame, each cry
  and animation, and at the action menu each battler's expected (shown, cry, animation) against what happened
  ("<- out of order"). A step that doesn't move on for 600 frames (1200 linked; not while the text box prints or
  waits for a button) writes "INTRO STUCK: <step>" with the foe, shown or not, cried or not in the text box.
  MOEMON_BATTLEDIAG_STUCK=frames for tests; scenario battle_diag.

## REJOIN and remembered invite codes (mp_setup.c)

OnRoomJoined saves the room (last_room, last_room_key: the room's key, not its password) and where it is:
last_room_address = "" (the online lobby), "home" (hosted on this PC: no REJOIN, its server ends with the session) or a
friend's own server's "host:port" (MP_Lobby_ServerAddress: the server we're on when it isn't the online lobby: an
invite code, a typed address, a home-network game). MAIN_REJOIN connects there and joins with the key, so a game joined
with an invite code (and a password) comes back without either. ENTER CODE OR IP starts with last_join_code (the code
that got us in, saved only once a join succeeds); a locked room that is the last one we were in is joined with its
key (no password), and a wrong key (the host changed the password) asks for the password. A friend's server that
doesn't answer on REJOIN says so and points at ENTER CODE OR IP (its address may have changed). Test:
tools/test/rejoin_smoke.sh (b1 address + password, b2 REJOIN, b3 the remembered code).

## Item descriptions from the Gen 4 games (mp_itemdesc.c)

src/data/text/item_descriptions.h holds the Gen 4 games' texts (HEARTGOLD / SOULSILVER, else PLATINUM, else DIAMOND /
PEARL; a TM's or HM's is its move's Gen 4 text): tools/moemon_items/gen_desc.py from PokeAPI's csv tables, in the
game's style (MOéMON, POKé, names in capitals). Items those games don't have keep their texts. The texts have no line
breaks: MP_ItemDesc_Print wraps one to its window's width (the normal font if it fits the window's lines, else the
narrow one) and, where it still doesn't fit (the narrow boxes of shops, the PC's item storage and the BATTLE PYRAMID
bag), shows a page of lines at a time (MP_ItemDesc_Update from MP_FrameUpdate, every 2.5 s, the first page 3.5 s).
The pager stops as soon as the window holds anything it didn't draw (a checksum of the window's pixels), the screen
changes or another description is printed. Callers: item_menu.c, shop.c, player_pc.c, battle_pyramid_bag.c,
pokemon_storage_system.c. Debug `mp itemdesc`. Test item_desc.

## The BAG's eight pockets (HGSS-style screen)

The BAG shows eight pockets in this order: ITEMS, MEDICINE, POKé BALLS, TMs & HMs, BERRIES, BATTLE ITEMS, KEY ITEMS,
FAVORITES (MP_BAGVIEW_*, include/mp.h). They're views of the save's five pockets, which stay as they are:
MP_Bag_ViewOfItem puts an ITEMS-pocket item in MEDICINE (battle usage MEDICINE, or the field functions Medicine / PPUp /
PPRecovery / RareCandy / SacredAsh), BATTLE ITEMS (battle usage OTHER: X items, GUARD SPEC., POKé DOLL...) or ITEMS
(the rest); the other pockets are one view each. FAVORITES holds every item the player marked (MP_Bag_IsFavorite:
MP_SaveData "bag:fav%d", 31 items a key), from any pocket, in pocket order. MP_BAG_ITEMS_COUNT is 224: room for every
ITEMS-pocket item (201) at once.

item_menu.c: gBagPosition.pocket, cursorPosition[] and scrollPosition[] are the VIEW's (BAG_VIEWS 8). sViewSlots[v]
holds each view's stacks as pointers into the save pockets; UpdatePocketItemList (whatever pocket it's given) compacts and
sorts all five pockets, then rebuilds every view. ViewItem / ViewQuantity read the view under the cursor; anything that
depends on the kind of item uses GetItemPocket(item) (the context menu, TM data, berries, holding rules), never the
pocket shown. GetItemListPosition (item.c RemoveBagItem's hint) maps the cursor back to its save slot (SlotPlace).
SELECT moves an item within its view: it goes before the item it's dropped on in the save pocket (after the view's last
one at the end), the others keep their places, and that save pocket's sort order becomes MANUAL; START sorts the save
pocket (ITEMS, MEDICINE and BATTLE ITEMS share one order). FAVORITES has its own order (1.63.14): sort "pocket"
POCKETS_COUNT (bag:sort5, MANUAL unless chosen) and each favorite's place (bag:fr<item>, given when marked, bag:frnext);
mp_bag.c SortFavorites orders the view, MP_Bag_FavoriteMove (SELECT) renumbers them as they show (`mp bagfav ITEM [0]`;
test bag_fav_sort). Every pocket's item menu has FAVORITE /
UNFAVORITE (ACTION_FAVORITE, its label set by OpenContextMenu; 2x2 menus fill their blank, ITEMS gets a 2x3 one); the
item menus sit over the list (15 tiles wide for UNFAVORITE). Wally's tutorial opens on MEDICINE (the POTION) and goes
right to POKé BALLS. berry_tag_screen.c follows the BERRIES view with BAG_LIST_ROWS rows.

The screen: tools/moemon_bag/gen_bag.py fits docs/user_images/31.png (256x192) to 240x160 and writes
src/mp/mp_bag_gfx.h (a full-color background, its colors, the eight pocket icons). mp_bagui.c MP_BagUI_Composite (sdl2.c,
after MP_Candy_Composite) draws it under the game's layers wherever nothing else drew (CB2_BagMenuRun only), plus the
pocket shown picked out (red icon, red frame) and a red frame on the list's cursor row (gray on an item being moved);
the fade comes from the backdrop color (white). BG2, the old background, is hidden; palette 1's colors 1-3 are the
design's text colors (dark / white / shadow; 7 is black). Windows: the list x14 y1 15x12 (5 rows, BAG_LIST_FIRST_Y 9,
no cursor arrow), the description x5 y14 24x6 (white text, COLORID_DESC), the pocket name on the plate x1 y11, the sort
hint left of the bag. Emerald's BRENDAN / MAY bag (per gender, its pocket frame = the view's save pocket, FAVORITES =
ITEMS) at 74,41; the item icon in the description box. No rotating ball and no switch arrows: L / R / LEFT / RIGHT go
straight to the next pocket, round and round. Test bag_pockets (`mp bagview V`).

## Player stand-ins wear the player's look
Scenes that show the player as another object take Brendan / May by gender: the Battle Tent and Frontier battle
rooms' walk-ins, the multi battle rooms, the Contest Hall, Route 111's fall, Southern Island, and the interview word
screen (easy_chat.c TryAddInterviewObjectEvents). With a look of their own (MP_LocalUsesCustomAvatar) they take
OBJ_EVENT_GFX_MP_LOCAL: MP_PlayerStandInGfxId() in C, `special MP_SetPlayerStandInGfx` at the end of each script's
player-gfx label (it swaps every VAR_OBJ_GFX_ID_n holding the player's own Brendan / May graphics). Actions with no
frames in the look are drawn on Brendan's / May's body (see "Action sprites for every look" below). Debug:
`mp easychat TYPE PERSON` (10 0 = Gabby and Ty's screen), `mp avatarstate N` (0-7).

## Action sprites for every look (mp_hybrid.c)
NPC looks, RS BRENDAN / RS MAY and CREATE trainers have no bike, surf, field move, fishing, watering or decorating
frames. mp_avatar.c ActionKind picks how a look shows each state: ACT_HYBRID builds them at run time from Brendan's
(May's for a girl: ActionGender, the catalog's gender / the recipe's) frames for that state with the look's head
(the rows above its neck: 23 in Kai's 16x32 sprites, 9 in 16x16 ones, the kit's band for CREATE; Kai sprites hold
their arms beside the head, so skin there is left out) and the body's clothes recolored into the look's palette
(BodyLut: skin 1-4 to the look's skin, Brendan's color groups to the look's body colors by size, the rest to the
nearest color). The result uses the look's own walking palette (tag MP_LOCAL), so no palette merging. Where
Brendan's head sits in each action frame and which pixels are his head is tools/moemon_hybrid/build.py ->
src/mp/mp_hybrid_data.h (template match of the walking head, plus a taller top row and the hat outline; fishing
frames keep the rod). CREATE keeps its own Mach Bike (ACT_KIT), Pokemon NPC looks ride / surf in their own frames
(ACT_OWN) and stand for the rest (ACT_STANDIN), drawn sprite packs are unchanged, underwater is the shared dark
shape. A BRENDAN / MAY look on the other gender's save gets that body's sprites with their own palette tag
(MP_BODY 0x1133). Remote players build the same for bikes / surf (BuildStateInfo). Debug: `mp sprite NAME` (ini
name), `mp actiondump FILE` (every state's frames + palette), `mp bike 2` (Acro Bike). Test: look_actions.
Fixed with it: the player's sprite keeps the tile block it was made with when it changes state, so every local
graphics info is sized for 32x32 frames (LOCAL_TILE_BYTES; a 16-wide look's bike frames overwrote other sprites);
MP_SpriteRefreshImages takes old and new block sizes (the object's info size, which event_object_movement.c
allocates and frees). The surf blob draws with colors 5, 6, 15 of the surfer's palette: a look whose palette isn't
Brendan's / May's gets a blob palette of its own (MP_Avatar_SurfBlobPalette, tags 0x53C1/2). The player's water
reflection takes the look's colors, washed out (LoadPlayerObjectReflectionPalette for the MP tags).
1.17.2: a friend's blob hides with their sprite (UpdateSurfBlobFieldEffect, MP objects only), and so does an emote
icon over them (trainer_see.c SpriteCB_TrainerIcons) and a bubble over a door tile (mp_emote.c, from its screen
place). Off the screen the game hides object sprites, but a plain sprite's place wraps (OAM x every 512, y every
256): a friend surfing about 28 tiles away had their blob show, riderless, on the other side of the view. The
remote's blob is checked to still be theirs (BlobIsOurs: the blob callback, following their object, never the
player's) before it is reused, recolored or destroyed, and destroyed before a respawn. Test surf_remote.

## Characters from Moemon's other branch (F1, protocol 39: mp_chars_gfx.h, tools/moemon_chars)
The user's sprite zip (113 characters, 284 trainer pictures, 115 back pictures) is imported by
tools/moemon_chars/import.py into graphics/moemon/chars/*.bin + src/mp/mp_chars_gfx.h. 000 Brendan and 001 May are
pixel for pixel the game's own, so they're skipped (the player's default is unchanged); front_000-092 are Emerald's
pictures and 64 more are the FireRed/LeafGreen ones already in graphics/moemon/ext (skipped); 127 new fronts (20 of
them nobody's: HeartGold/SoulSilver characters named in FRONT_NAMES) and 107 new backs (5-frame ones keep 0, 1, 3, 4
like Red's). Per character (sMpChars): walking + running 16x32, Mach / Acro Bike frames (32x32; 64x64 for PROF.
BIRCH, bikeSize), 9 diving 32x32 (one per picture-table entry, as the game's sheets), a field palette (walk, run,
bikes: <= 15 colors each) and a diving palette; flags MACH_RIDE / ACRO_RIDE (the sheet is a ridden Pokemon or a
vehicle: shape overlap with Brendan's bicycle < 0.78, minus the drawn bicycles in BICYCLE_MACH / _ACRO) and GENERIC.
The pack left the Acro front-wheel frames (11-12, 15-16, 19-20) empty for 64 characters and put Brendan's there for
6: the importer copies the back-wheel ones (9-10...) over them.
Looks: graphics ids MP_GFX_CHAR_FIRST (0x9000) + n, ini names kai_<name>; NpcInfo is the walking sheet. mp_avatar.c
ActionKind: ACT_CHAR (own frames, BuildCharInfo) for diving and the bikes, unless the bike sheet is a ride and the
look's `bike` (LOOK > BIKE, appearance byte 27: bytes 13-26 are the CREATE recipe, FIELD HAIR last; ini `bike = ride|bike`) asks for a bicycle -> ACT_HYBRID; the rest
ACT_HYBRID (Brendan's / May's body by the character's gender, skin shades from the color map's S colors: CharSkin).
They run in their own running frames. Diving uses its own palette (local tag MP_PACK_DIVE, StatePalette ST_UNDERWATER;
a map named kai_<name>_dive would recolor it). PROF. BIRCH's 64x64 bikes: every local state info is
LocalTileBytes = 2048 for him (the player's tile block never changes size), OAM / subsprites from RayquazaStill;
remote players resize per mode as before. The replaced looks (old STEVEN, RED, LEAF, WALLY, WALLACE, ARCHIE, MAXIE,
LUCY, PROF. BIRCH, MAGMA GRUNT F, FRLG PROF. OAK, GIOVANNI, BLUE, ROCKET GRUNTS) stay in the catalog but aren't
offered; sMpCharAliases turns their ini names into the characters' (MP_Avatar_ParseSpriteName).
LOOK > GROUP: the SPRITE choices are a built list (BuildChoices) in three groups: NAMED NPC (DEFAULT, BRENDAN, MAY,
the named characters in pack order, sNamedCatalog, RS BRENDAN / MAY), GENERICS (GENERIC characters, the rest of the
catalog), CUSTOM (CUSTOM 1-3, sprite packs; rebuilt with the pack list). SPRITE steps inside the group; GROUP goes
to the sprite last worn in the next group. BIKE only shows for riders: the LOOK cursor counts the rows shown
(LookRowAt / LookCursorOf). ID PIC / BK PIC lists end with the new pictures (CHAR_FRONT_FIRST / CHAR_BACK_FIRST).
Recolors: 345 maps in colormaps.txt (kai_*), first guesses by tools/moemon_chars/suggest_maps.py (skin from the face
middle, hair from the top of the head, outfit / accent from torso / legs), every one checked in the three test looks
(review_maps.py check), the wrong ones mapped by hand from per-color strips (review_maps.py strips); backs take their
front's roles by color (most share the palette). The sprite editor export writes walk, run, 32x32 bikes and diving.
Debug: `mp sprite kai_serena`, `mp bikemode 0|1`, `mp underwater`, `mp actiondump FILE`, `mp export` (writes into
the working folder's sprites/). Test: look_chars (NA-JP lag: BIRCH's 64x64 bikes, SERENA's ride vs bicycle, diving,
an old ini name).

## HMs (Moemon Kai): no restrictions, held HMs (mp_heldhm.c)
HM moves can be forgotten anywhere (summary CanReplaceMove, evolution / battle / co-op level-up learning), the MOVE
DELETER's last-SURF check and the PC's restricted release moves are gone. A Pokemon can hold an HM
(MP_ItemCanBeHeld in the bag's GIVE paths) and use its field move as if it knew it: ScrCmd_checkpartymove,
PartyHasMonWithSurf, the party menu's field moves (MENU_MP_TEAM drops out when 4 field moves + a held one fill the
9-entry list) and LEND. Badges are still needed. A held HM never leaves the player: MP_ReturnHeldHm on release
(ReleaseMon), link / in-game trades (TradeMons, both sides), co-op trades (ApplyTrade; the copy sent is stripped)
and the shared PC (PutInMon); MP_GiveMonKeepOT strips one that arrives. Thief / Covet / Trick never take a held HM.
Protocol 32. Debug: `mp monmoves SLOT`, `mp bagqty ITEM`, `mp pc`. Tests: hm_forget, hm_tm, hm_held, hm_surf,
hm_release, hm_trade.

## Small adjustments (traded OT, tents, genders, target level)
- Traded Moemon act as if the player were their OT (MP_OtActsAsOwn, mp_gatcha.c): battle_util.c IsMonDisobedient
  treats them as obedient. They keep the traded 1.5x EXP (the owner's call). MoeGatcha prizes (GACHA_OT_ID) keep
  obeying by badges. Debug: `mp giveforeign SPECIES:LEVEL:lead`.
- Battle Tents: battle_tent.c Give*TentPrize calls MP_BattleTentWon (3 MOEGATCHA TICKETS) when the prize is handed
  over; the three lobby scripts `call EventScript_MpTentGatchaTickets` (obtain_item.inc) for the message. A full BAG
  keeps both for later. Debug: `mp challenge 3` then walk into a tent lobby.
- Gender ratios: src/data/pokemon/species_info.h has pret/pokeemerald's genderRatio again (313 species Kai had moved
  to 75% / 87.5% female). Protocol 30 so old and new games never battle together (genders are simulated on every
  game). Debug: `mp gendersample SPECIES` (1000 Pokemon, gender counts).
- Triple target window: the foe's Lv comes from the same Pokemon data as its card (it read gBattleMons), and a
  difference is logged ("target level mismatch", checked by tests/tri_target_level). The vanilla level-up refresh
  only updated battlers 0 and 2; in a Triple battler 4 kept its old level in battle (now MpCoopUpdateBattleMon).
  `mp bhp` lists every battler's battle and party level.

## Weather all at once, lines once
battle_scripts_1.s BattleScript_DamagingWeatherContinues: `mpweathergroup 0` works out every battler's damage
(MpWeatherDamageFor, the old weatherdamage); with two or more hit it prints gMpWeatherAllStringIds ("Everyone was
buffeted by the sandstorm!" / "pelted by HAIL!"), then mode 1 sends every hit battler's hit flash and mode 2 every HP
bar in one go (one waitstate each), then mode 3 walks the turn order for datahpupdate / tryfaintmon / checkteamslost
like the vanilla loop. One hit (or none): the vanilla named loop. `mpweathermsg 0` skips a weather's "continues" line
after its first time (the box is cleared instead), mode 2 the same for the "Everyone" line, mode 1 (weather ended)
forgets; MP_Battle_ResetWeatherLines at battle start. Logs: "battle: weather hits N at once / (named)", "... line
already shown". Only the master runs battle scripts, so co-op and PvP see the same thing. Test: coop_weather.

Weather on screen (1.18.4, mp_battleweather.c): the "continues" scripts (RainContinuesOrEnds, DamagingWeatherContinues,
SunlightContinues) no longer print or animate (mpweathermsg 0 is unused now), OverworldWeatherStarts keeps its line
but not its animation. MP_BattleWeather_Composite (sdl2.c, after the Candy Jar) draws the particles over the scene
(y < 112, the message box below) from the game's art, decompressed once with malloc: Rain Dance's drops (AnimRainDrop
motion, one a frame, two in a downpour), Hail's stones and large ice crystal (AnimHailBegin), Sandstorm's 64x16 sand
crescents. The renderer hook gMpScenePixel (gba_easy_draw.c) runs every pixel of BG1-3 and of the battlers' sprite
palettes (gMpSceneObjPal) through ScenePixel: Sandstorm's background (gBattleAnimBgImage_Sandstorm, 256x256, scrolled
6 left / 1 up a frame) blended 5/16 like its BG1, and the tint: rain 4/16 black (BG and Pokémon, as General_Rain),
hail 4/16 black (BG, as Move_HAIL), sun 4/16 warm white on the Pokémon and 2/16 on the BG (Move_SUNNY_DAY's blend).
Healthboxes and the message box are never touched. Colors fade with the scene (MP_FadeFit on BG palette 0); tints are
off during palette fades. Own RNG (never the battle's). Debug `mp bweather rain|downpour|sun|sand|hail|none`; log
"battle weather on screen: ..."; tests battle_weather (shots of each, a turn in the rain), battle_weather_map.
From the first frame (1.22): until the battle's own weather is known (gBattleWeather set, or MP_BattleWeather_TurnStart
from battle_main.c where a turn's action selection begins), Composite draws the weather the field will give it
(FieldWeather: ABILITYEFFECT_SWITCH_IN_WEATHER's mapping; not in recorded battles), so the rain falls during the intro;
"It's raining." still comes after the send-out. `mp bwshown`; test battle_weather_intro.
The others' screens (1.25, protocol 50): in a link battle only the master's engine runs (the others' gBattleMainFunc
is BeginBattleIntroDummy), so their gBattleWeather never changed and their screens showed their own FIELD weather the
whole battle: a friend still in the rain of a route, or in a dry room while the master's field rained, saw a sky that
wasn't the battle's, and a RAIN DANCE never showed. Now the master's PrepareBufferDataTransferLink puts a
B_COMM_MP_WEATHER block (MP_BattleWeather_LinkState: gBattleWeather, the master's field weather, settled) in the
stream ahead of the next command whenever that changes (and first thing after the link tasks start, so a joiner gets
it). The others take it in its place (CopyReceivedLinkBuffersData: after their screen finished what it shows, at most
90 frames) and set gBattleWeather, their FieldWeather and settled from it. Before the first block, a co-op battle
already knows the master's field weather: MPR_COOP_ACCEPT (2 bytes after the second lose text) and MPR_COOP_WILD_GO
(bytes 6-7) carry MP_BattleWeather_FieldFlags, kept by MP_BattleWeather_SetMasterField until NewBattle
(SetUpBattleVarsAndBirchZigzagoon, which also clears gBattleWeather on every game). A joiner's battle is settled from
the snapshot. Debug `mp fieldweather N` (this game's field weather now); tests coop_fieldweather (a dry master and a
rainy friend, then RAIN DANCE), coop_fieldweather2 (the other way round), tri_rain (a triple at NA-JP lag).
Routes 119 / 123 (mp_linkx.c UpdateWorld): when a friend's weather cycle stage is taken over, MP_Weather_CycleStageChanged
brings the new stage's weather in at once on a route following the cycle (SetNextWeather), not on the next visit.

## Shared world and lights (mp_world.c)
Relay MPR_WORLD_FIRST (220): WS_CHANGE (live, to everyone) and WS_LIST (everything so far, to a friend who just
walked onto the map: MP_World_Update watches friends' state maps). Each game keeps the change list of the map it is
on (a new map starts a new list, so when everyone has left the map is as new, like the game's temp flags). Changes:
WC_OBJ_GONE (specials MP_World_CutTreeGone / RockGone after removeobject in field_move_scripts.inc; receivers set the
template's flag and play cut_tree / rock_smash_break when live), WC_TILE (fldeff_cut.c FldEff_CutGrass snapshots
11x11 metatiles before/after and sends the differences; field_tasks.c AshGrassPerStepCallback sends the ash tile,
receivers show the puff, the soot stays the walker's), WC_BOULDER (field_player_avatar.c TryPushBoulder: final x, y
and direction; receivers walk it if it's one step away, else move it). Applied while the player is free.
Lights: MpState.light = GetFlashLevel() (wire state byte 22). MP_World_PrepareLights (sdl2.c VDraw, before
DrawFrame) turns each friend's light on the same dark map (radius from their flash level, grown/shrunk 2 px a frame)
into per-scanline spans; gba_easy_draw.c / gba_fast_draw.c count a pixel in a span as inside window 0. In a dark
cave, gMpDarkUiPal (the MP_TAG_UI_PAL slot) lets toasts / bubbles / "!" through the darkness (easy draw: their
pixels set WINMASK_OBJ). Debug: `mp lights`, `mp cuttree ID`, `mp smashrock ID`, `mp cutgrass`, `mp worldobj ID`,
`mp tileat X,Y`, `mp ashcount`. Tests: coop_flash, coop_world, coop_world2.

## SPECTATE panel (mp_spectate.c, display.c)

OPTIONS > CO-OP (option_menu.c, since 1.13; CO-OP > SPECTATE before): FRIENDS' SCREENS, a row per friend online (A:
their page SHOW / PLACE = BELOW / ABOVE / LEFT / RIGHT / OWN WINDOW / SIZE, through mp_spectate.c MP_Spectate_Friend /
MP_Spectate_ListFriends / MP_Spectate_ShownSize), NEW FRIENDS (gMpConfig.spectateScale, the size for friends without
settings). Per friend: gMpConfig.specFriends[16] (struct MpSpecFriend: ASCII name, side, size, popout,
show; SpecFriend(id, create) finds them by name, the oldest dropped when full; ini `spectate_friend = SIDE SIZE POPOUT
SHOW NAME`). Panel_Update only asks friends with show on; MP_Spectate_PanelSync skips any just hidden (a closed window).
display.c (1.12): each card has side / scale / popout / id. PanelLayout(f) puts the window's cards in groups: rows
above and below the game (the whole width), columns left and right (between the rows), each card at min(scale, f);
PanelFitScale = the biggest f whose layout leaves the game 1x; FitWindowToPanel tries f then the game's whole scale k
(PanelWindowSize). A pop-out (struct Popout) is its own SDL window + renderer (no vsync) + textures, opened beside the
game's window, drawn at the biggest whole size that fits it (PresentPopouts in Display_Present); its CLOSE event is
queued for Display_TakeClosedPopout (mp_spectate.c turns that friend's SHOW off) and the window is destroyed at once.
Closing the game's window while pop-outs are open pushes SDL_QUIT (SDL only quits when every window is closed).
Display_GetCardScale(i) = the size card i (the order given) really has. `display info` adds `| card ID SIDE Nx at X,Y
WxH` per card and `| popout ID window WxH`; harness `popshot NAME` saves each pop-out (NAME_ID.bmp), `display
closepopout ID` clicks its close button, `mp panelfriend PLAYER SIDE SIZE POPOUT SHOW`. Test spec_sides.
The rest as before: Panel_Update subscribes to up to 3 present friends with
MPR_SPEC_PANEL_JOIN (LEAVE when off or they leave; asks again after 9 s of silence); the sender streams whenever anyone
watches (sStream.viewers | panel), 15 updates a second (20 while a battle watcher is on), a full frame every 4 s.
Frame message (protocol 33): u8 type, u16 seq, u8 flags (KEY 1, SHIFT 2, LAST 4), u16 song, u8 tile count, s8 shiftX,
s8 shiftY, then tiles (mode 0 raw, 1 RLE, 2 indexed 1/2/4 bpp). FindShift detects the map scrolling (camera hint +
pixel samples), ShiftFrame moves the picture on both ends and only the uncovered and changed tiles go. One message per
update goes to 0xFF when every friend watches (the server copies it); a send backlog over 24 KB skips pictures
(MPNet_ClientQueued; a picture is a diff, so nothing is lost). ApplyUpdate decodes for the battle watcher and the
panel alike; Panel_DrawLabel draws the card label (dot, name, location / red IN BATTLE pill) with the small font.
MP_Spectate_PanelSync (sdl2.c VDraw, and ScreenStep for the card screens, a VS fight or a battle we watch: VDraw
doesn't run then; the panel froze through card duels, test spec_tcg) hands the cards to Display_SetPanel.
display.c: PanelSize = 2 pads + n cards (240s + 2s outline) + gaps, 160s + label 12s; RenderToBackbuffer reserves the
bottom, PanelFitScale shrinks the cards until they fit with the game at 1x or more; FitWindowToPanel (window only) keeps
the game's whole scale and shrinks it, then the cards, until the window fits the monitor's usable area, and restores the
window when the panel goes (also after leaving fullscreen with it up). Display_GetPanelScale = the size that fits now
(the menu's "(2X FITS)"). Around the game the window is the panel's slate. Bandwidth: ~1.2 KB per update.
Tests: spec_panel (4 players, DANA on a 1920x1080 monitor: sizes, fullscreen, off/on), spec_sides (left / right / above,
mixed sizes, a pop-out and closing it), spec_menu (real keys: BOB's page, ABOVE 2X saved by name, a friend leaving), spec_watch (panel while watching a battle), wine_smoke part 4 (Linux host + Windows friend).
MOEMON_SPECTRACE=1 logs every picture's FNV sum on both ends; tools/test/check_spectrace.py compares them.
Debug: `mp panel ON SIZE`, `display info` (window, game rect, cards), MOEMON_TEST_MONITOR=WxH.

## Tasks that destroy the next one (task.c NextLiveTask)

DestroyTask unlinks a task but leaves its own `next`; RunTasks followed it after the task's function returned. A task
that destroys itself and then (directly or through cleanup) the task after it made RunTasks run the dead one: MoeGatcha's
opener (Task_EnterGatcha) calls CleanupOverworldWindowsAndTilemaps -> ClearMirageTowerPulseBlendEffect, which destroys the
MIRAGE TOWER shimmer (priority 0xFF, often right after it) and frees its data: a crash on ROUTE 111 (UpdatePulseBlend
reading NULL+4). RunTasks / RunTasksExcept now skip dead tasks (NextLiveTask), the shimmer task destroys itself without
its data, and Task_EnterGatcha cleans up before destroying itself. Test gatcha_mirage (flags 334 + 157 = tower shown).

## Auto-updater and releases (src/platform/updater.c, tools/release)
Runs in main() (sdl2.c) right after the window opens, before the save is used. update.txt comes from
`https://github.com/<MOEMON_UPDATE_REPO>/releases/latest/download/update.txt` (no API, no rate limit): `version`,
`tag`, and per platform `<windows|linux> <zip> <bytes> <sha256> <exe>`. The zip is fetched from the tagged release
(`releases/download/<tag>/<zip>`) so a release published meanwhile can't mix in. Download in an SDL thread into
`update_download.zip` next to the exe (size capped at the manifest's), SHA-256 checked while streaming and again
after reading it back; entries checked against the zip's CRC-32 as they're unpacked (stb_image's deflate,
`stbi_zlib_decode_noheader_malloc`). The top folder of the zip is dropped; names with `..`, `:`, `\` or a leading
`/` are refused. Existing `*.ini` and `*.sav*` are kept. Install: every file to `<name>.upd_new`, then each existing
file renamed to `<name>.upd_old` (works on a running exe and loaded SDL2.dll on Windows) and the new one renamed in;
a failure renames everything back. `update_cleanup.txt` lists the `.upd_old` files; the next start (the restarted
game) deletes them, or keeps the ones still locked for the start after. The new exe starts with
MOEMON_JUST_UPDATED=1 (CreateProcessW on Windows, execv on Linux), which skips the check once. HTTPS: WinHTTP
(automatic proxy, then the system's) on Windows, libcurl via dlopen on Linux (honors https_proxy; CURL_CA_BUNDLE /
SSL_CERT_FILE set CAINFO). Screen: a 240x160 frame with a 5x7 font of its own (the game's text engine isn't up yet).
Off: AutoUpdate = 0 in the ini, --no-update, MOEMON_NO_UPDATE=1, no moemon_release.txt, or a headless test without
MOEMON_UPDATE_URL. Test: tools/test/update_test.sh (WIN=1 under Wine): offline, up to date, damaged, ESC, rollback
(MOEMON_UPDATE_TEST_FAIL_SWAP), update, cleanup, not a release folder. MOEMON_UPDATE_FETCH=url fetches one URL and
prints its SHA-256 (checked against curl on a 7.6 MB GitHub release asset, with redirects).
Releases: .github/workflows/release.yml runs on a push to the default branch that changes include/mp_version.h (or
by hand), skips a version that already has a release, builds both platforms, packages, runs the updater test and
publishes with `gh release create --target <commit>` (which makes the tag); notes from tools/release/notes/v<ver>.md.

## PATCH NOTES (mp_setup.c, mp_patchnotes.c; data from tools/release/notes)
The CO-OP setup screen (after the title screen; not when it opens from the field: BuildMainItems checks fromField)
has PATCH NOTES as its last row. tools/release/gen_patchnotes.py turns every `tools/release/notes/v*.md` into
src/data/mp_patchnotes.h (generated, gitignored; json_data_rules.mk, AUTO_GEN_TARGETS, so `make generated` builds it
before scaninc): `{version, title, summary, body}` newest first, title and summary from the first line ('Moemon Emerald
Kai Co-op <ver> "<Catchy Title!>": <summary>', required; release.yml names the GitHub release with the title too), the body one item per line with a kind letter (H heading, B item, S sub-item, P
paragraph), `**` / backticks dropped, `## Installing` and the "installs this update by itself" line left out, only é
outside ASCII and no braces (button tokens). SCR_PATCHES lists version lines (major.minor, BuildPatchLines) with the
line's x.y.0 title cut to fit (FitAscii); the reader opens each update with "<ver>  <title>" and its summary; A builds the reader rows (BuildPatchText: oldest update first, word-wrapped in
FONT_SMALL, 12 px rows, malloc'd PatchRow array) into WIN_FULL (28x16 at baseBlock 512, the last tiles before the
tilemap), shown by clearing rows 2-19 and framing it (ShowPatchReader; CopyBgTilemapBufferToVram: this screen runs no
scheduled copies). UP/DOWN scroll, LEFT/RIGHT/L/R/A page, B back. v0.1.0-v0.4.0 are the days before 1.0 (Oct 18-21),
written from the commit log. Every version line back to 0.1 is listed (1.170.1: PATCH_LINES_MAX was 128 with 8-bit
counters, so past 1.47 the oldest lines fell off; now 1024 and u16). 1.32.1 has no notes on purpose: it was merged into
1.33.1 before release (commit 1abfcc9b), whose notes carry its changes. Test patch_notes (MOEMON_SKIP_COOP_SETUP=0 shows the screen in a test; waitfor
patchlist / patchtext; log "patch notes: line X, N notes"; pressuntillog to the 0.1 line).

## Full 7-letter names (1.4.1)
StringCopyN / StringAppendN copy exactly N bytes and never end the string. A name that fills all 7 letters has no end
mark inside those 7 bytes, so a label built with `StringAppendN(buf, name, PLAYER_NAME_LENGTH)` ran on into whatever
followed: junk on screen, or a crash in GetStringWidth on a 0xF7 (the "insert a stored string" code). The three such
labels (the CO-OP menu's players line, MP_Menu_BuildPlayersLine; the shared PC's "from NAME", MP_SharedPc_FromLabel;
the POKéDEX's "CAUGHT BY NAME", MP_Dex_CaughtByText) now write the end mark after the copy. `mp namelines` builds
each into a buffer of 0xF7s and prints it ("|" = where the text ends). Test names7 (4 players named SATOSHI,
TAKESHI, MITSURU, KENJIRO; regress.sh NAME_A..NAME_D set the names); the old code crashes in its CO-OP menu.

## Joining a battle in progress (mp_join.c, protocol 34)
Walking up to a battling friend: SPECTATE / BET / JOIN / CANCEL (mp_spectate.c Task_WatchPrompt, a window beside the
message, the yes/no box's tiles). JOIN (MP_Join_Ask) sends JOINM_ASK; a co-op partner who isn't the master answers
REDIRECT and the friend asks the master. The master queues the friend (WAIT) and asks its player at the next turn's
start: BattleTurnPassed / TryDoEventsBeforeFirstTurn call MP_Join_OnTurnStart, HandleTurnActionSelectionState starts
with MP_Join_TurnHook (TRUE holds the turn; states MJS_*). NO: ANS_NO (and the friend is told no at once for the rest
of the battle: sJoin.declined). YES: ANS_YES (Pokémon each, players, wild flag, trainer id) -> the friend sends
JOINM_PARTY (their picks: CO-OP TEAM first, MP_Team_BattleSlots) and starts the battle transition; a friend asking
while others are being let in waits for the next turn (JoiningCount).
Conversion on the master (mp_coop.c MP_Coop_JoinConvertMaster): SavePlayerParty for a solo battle (its party is the
real one), each old seat keeps its usable Pokémon in battle party-menu order (the one out first; 3 in a double, 2 in a
triple), the left-out ones go back to the real party at once (a partner's through CONVERT, as the master had them),
with their level-ups (sCoop.preEvo, evolve after a win) and moves to learn (learnOut); every party-slot state is
remapped (gBattlerPartyIndexes, gSentPokesToOpponent, knockedOffMons, wishMonId, gLeveledUpInBattle, givenExpMons,
learn-later slots); an absent battler points at its own seat. The trainer's party is laid out for co-op (double:
halves interleaved, triple: 0-2 then a pool) with TEAM PADDING once (solo battles only, into an empty slot: never
over a fainted foe, whose "gave EXP" bit would pass on). New battlers start absent and "entering" (the screen rebuild,
reshow_battle_screen.c, skips their sprites, boxes and shadows). A solo Double Battle: battler 2 first goes back to
its ball (BattleScript_MpJoinRecall) and becomes the friend's; battlers taking over a spot get clean sprite state.
Link: MP_Battle_JoinLink (a solo battle opens its link here; the others add link ids; everyone counts as ready; sync
barriers continue from the master's seq) and MP_StartBattleLinkTasks (past the cable's start-up wait).
The master sends JOINM_STATE (struct MpJoinSnapshot: plan, battle mons, sprite info, forms, side statuses, weather,
lose text, both parties) to joiners and JOINM_CONVERT (+ their old seat) to a partner; everyone fades and rebuilds
(ReshowBattleScreenAfterMenu; MP_TriCards_Reload starts a triple's cards), a partner only once its screen caught up
(exec flags 0, link drained). A joiner: CB2_JoinWaitState -> CB2_MpJoinBattle (battle_main.c: resources, registers as
the intro's slide leaves them, controllers, link, then the rebuild) -> READY. With every seat READY the master runs
BattleScript_MpJoinEntrance (Cmd_mpjoin: next friend -> trainer slides in, "X has come to help!", switch-in data,
IntroTrainerBallThrow, switchineffects; then each new foe spot's next Pokémon), then the turn starts (communication
state cleared). The end is the usual co-op one (CB2_MpCoopEndBattle; afterBattle = the solo battle's own callback).
Fades (1.8.1): MJS_FADE / PJS_FADE start the fade to black only when BeginNormalPaletteFade accepts it (a solo double's
recall leaves a fade-in running; the refused fade let ReshowBattleScreenAfterMenu, which resets the fade and clears VRAM,
run in plain view: white flash, bare background, empty boxes). Log "join: rebuilding the screen behind black (fade 16)",
expected by the join_* tests. Found with the harness's `shotburst PREFIX FRAMES [STEP]` (every frame saved; the first
fade-in frames only look bare when brightened: light colors all round to one value at that BLDY).
The joiner (1.11.1): CB2_MpJoinBattle builds a screen that was never there, and some palettes reach palette RAM
directly while ReshowBattleScreenAfterMenu runs (bufferTransferDisabled doesn't hold them), so ~30 frames of half-built
battle (green stripes, bits of sprites, an empty box) showed between the transition and the fade-in. gMpReshowDark
(reshow_battle_screen.c, set by CB2_MpJoinBattle) re-applies BLDCNT darken / BLDY 16 after every rebuild step (step 0
resets the blend registers); the closing BeginHardwarePaletteFade(0xFF, 0, 16, 0) fades in from that same darkness.
Joinable (1.43.0): solo wild (savedCallback = CB2_EndWildBattle: not scripted ones like KECLEON), one trainer or two
who spotted the player at once (CB2_EndTrainerBattle, every trainerbattle mode 0-8), or a co-op battle of that kind:
any trainer but the Elite Four and the Champion (MP_Coop_JoinTrainerOk: gym leaders, rivals, admins, bosses, story
grunts too). The master's own script goes on after the battle as it would have alone; a joiner who beat a gym leader
gets the badge (GymLeaderEndScript: the leader's "you won" script, from the gym's map when the joiner was elsewhere,
checked before the rematch branch: a leader's first battle is in the rematch table too); route trainers in a
continue-script mode (MATCH CALL sign-ups) count as beaten for the joiner (OrdinaryTrainer); other story trainers keep
their own events. A story trainer has no trainer-type object, so MPR_COOP_BATTLING goes out with localId 0 (JOIN works,
nothing spots). Not: triples (full), PvP, frontier, safari, legendaries.
Two trainers (589afed3, reapplied in 1.43.0): a third player makes a Triple Battle against both (MpJoinPlan
trainerIdB, the snapshot's second lose text). TEAM PADDING on: a friend who asks to team up but can't have a seat when
the battle starts (two trainers, or a moment too late) gets DECLINE_JOIN_AFTER instead of a no, and their game asks to
JOIN by itself once the battle reports itself joinable (sCoop.joinAfter, UpdateJoinAfter; 30 s at most). A friend a
held trainer brought in waits up to a minute while the leader answers "wait for another?" (Task_JoinHeld).
Tests: join_gym (ROXANNE, the badge on both games), coop_two_join3, coop_two_solo_join, coop_two_wait3, coop_held_join3.
Tests (MODE 2/3, WORST): join_no, join_wild, join_trainer, join_double, join_triple (double -> triple + redirect),
join_two (two at once), join_cancel, join_leave; `mp partyids` + join_wild/check.py check every party's identities.
Harness conditions: watchmenu, joinprompt, joinpendingN, friendbattleN.

## Items from later games (D1, protocol 35)
Items 389-397 (ITEMS_COUNT 398; the CANDY JAR made it 399): ITEM_QUICK_POWDER (HOLD_EFFECT_QUICK_POWDER: GetWhoStrikesFirst doubles DITTO's
Speed unless STATUS2_TRANSFORMED), ITEM_EVIOLITE (HOLD_EFFECT_EVIOLITE: CalculateBaseDamage, DEFENSE and SP. DEF x1.5
when SpeciesCanEvolve), and seven treats FIRST_TREAT_ITEM..LAST_TREAT_ITEM with gItemEffect_LavaCookie (all status +
confusion; ITEM_HAS_EFFECT includes them). Names fit ITEM_NAME_LENGTH (13 letters): LUMIOSEGALETE, PEWTERCRUNCHY,
RAGECANDYBAR (the user's pick). gItemEffectTable now ends at [ITEMS_COUNT - ITEM_POTION] so every item id is inside
it (it was read past its end for NINIKU / TOPO); GetItemEffectType returns NONE for an entry without effect. Icons:
tools/moemon_items/import_items.py SRC_DIR (the user's items.zip; not in the repo): GBA colors, wide art loses the
columns most like their neighbors, >15 colors median cut. MoeGatcha STANDARD: treats N (2 each), EVIOLITE / QUICK
POWDER R. Test items_d1 (mp holdtest runs the battle math on made-up battlers, in a battle; mp pstatus, mp bstatus2).

## PC TAG mode (pokemon_storage_system.c, end of the file)
MOVE POKeMON only. The west button / F key arrive as INPUT_ACTION_PC_TAG in INPUT_CONTEXT_PC_STORAGE
(input_context.c: MP_PcStorage_IsOpen) and set gMpPcTagPressed; HandleInput takes it for that frame (sTagPressNow;
CB2_PokeStorage clears it). sMpTag: one area (a box or the party), a position mask, gold badge sprites (36,
SpriteCB_TagMark follows the icons, hidden while the box scrolls: SetUpScrollToBox / SetCurrentBox). With tags, A =
Task_TagMenu (MOVE / RELEASE / CANCEL), B = drop them. MOVE reuses the SELECT group move: sMultiMove holds the tagged
Moemon over their bounding rectangle (holes for the rest; a party group is one row), Task_TagMove draws them on bg 0,
inBoxMovingMode MOVE_MODE_MULTIPLE_MOVING moves them with the cursor. A: MultiMove_CanPlaceSelection -> the stock
placement, else Tag_TryPlace's assorted targets (empty slots from the cursor on) -> MULTIMOVE_TAG_PLACE_ASSORTED, else
a buzz (no message: bg 0 is the 256-color group layer). R, or DOWN past the group to the buttons (Tag_InputOnButtons,
bg 0 hidden) and A on PARTY POKeMON: Tag_GroupToParty, then Task_TagShowParty slides the party in (its icons are made
from the party; don't touch party sprites or slot tilemaps while it's hidden: TilemapUtil crashed) and shows bg 0
again at its end (1.179.1: it stayed hidden, and every message and menu after was invisible). UP past the group's top
goes to the buttons too, and UP or DOWN on them goes back to the group (1.179.1, the user: "more seamless"; test
pc_tag_wrap, check.py reads DISPCNT's BG0 bit). RELEASE: no EGG,
no MAIL, a battler left in the party, two Moemon left in all; held HMs back (MP_ReturnHeldHm). Renderer fix
(gba_easy_draw.c, the renderer the game uses): a 256-color text BG's color 0 is transparent (the stock SELECT group
move blacked out the screen). Tests pc_tags, pc_tags_last (mp pctag, pctags, boxput, boxmons; gpuregs, bgshow,
bgpeek for display debugging).

## Shared PC boxes (D4, protocol 36: mp_store.c, mp_sharedbox.c, mp_sharedpc.c, pokemon_storage_system.c end)
Server (mp_store.c, file MOEST2: 14x30 slots of MP_STORE_MON_BYTES (struct Pokemon + who put it in), box names and
wallpapers, a hand per seat; MOEST1 files (the old list of 60) load into SHARED1-2 in order; whatever was in a hand
goes back into the first free slots on load and when its player leaves the room: MPStore_PlayerLeft from LeaveRoom).
MP_ST_BOX_GET -> BOX_DATA per box; MP_ST_TXN (seq + MP_TXN_* commands, applied one by one, each on its own): HOLD
(slot -> hand, only if the same personality/OT ID is there), PLACE (hand -> slot, or the next free), IN (from the
player's game -> slot, next free, refused if full), OUT / RELEASE (out of the hand), SET (new data, same Pokemon),
BOXINFO; the changed boxes go to the room as BOX_DATA, then TXN_RESULT to the sender (refused INs, lost HOLDs, the
hand). MP_ST_CURSOR is relayed to the others with the sender's seat. Client (mp_sharedbox.c): sMirror is a
struct PokemonStorage; while the box screen shows the shared boxes gPokemonStoragePtr points at it and
MP_PersonalStorage() is the player's own (save.c's sector table and load_save.c's save block mover use that, so a
save or a save block move never takes the mirror). The box screen changes the mirror like any boxes; MP_SharedBox_Update
(every frame, only when MP_PcStorage_Steady: the main task waiting for input) diffs it against sBase (the server's
last word + what we sent) and sends one transaction at a time: a slot whose Pokemon left -> HOLD; a slot with a
Pokemon the server doesn't have there -> PLACE (from our hand) or IN; hand Pokemon no longer held (MP_PcStorage_Held:
the moving Pokemon, sMultiMove's group while it's carried) and not in the mirror -> OUT (found in the party / our boxes; POKeDEX set) or
RELEASE. BOX_DATA and the result are kept until steady; ApplyBox rebases slots both sides changed (theirs wins; a
Pokemon we put there moves to a free slot; one we took that's now someone else's is "lost": TakeBackLost removes our
copies wherever they are, MP_PcStorage_DropHeld lets go of a held one). Lost link: what we hold of the server's goes
back (it returns it), the box screen closes (MpForceCloseNow puts our own held Pokemon in our boxes). Box screen
(MP_PcStorage_OpenShared, MOVE POKeMON mode): the stock PARTY POKeMON / CLOSE BOX tiles are blanked and three sprites
(graphics/moemon/sharedpc/btn_*.png from tools/moemon_sharedpc/make_buttons.py, cut from the stock buttons) take
their place: cursor positions 0 PARTY, 2 MY PC, 1 CLOSE (box columns 0-1 / 2-3 / 4-5 go down to them). The buttons
have subpriority 20, under the hand (6); on them the hand points down from y 6 (2 holding a Pokemon) and is never
flipped: the stock cursorFlipTimer flip is skipped and MpUpdateButtons clears vFlip each frame (a flip under way when
MY PC rebuilt the screen used to leave it upside down; test shared_pc_cursor, mp pccursor logs it). MY PC swaps
the pointer and rebuilds the screen (Task_MpRebuild: like coming back from naming a box; a held Pokemon stays, a held
group can't switch). MENU_MP_SEND_PC / SHARED (MpSendOne / MpSendTagged: party Pokemon always to the shared boxes).
Release: "Release LUNA's PIKACHU?" (MpReleaseQuestion), no field move check for a shared one. A friend's change to
the shown box's name or wallpaper (MP_SharedBox_TakeInfoChanges) is drawn in place by Task_MpBoxLook: the title
redrawn over its sprite tiles, the wallpaper faded over as the WALLPAPER menu does. Friends' cursors:
MP_ST_CURSOR (view, box, x, y, held species / count, item row); the box screen draws a hand in the seat's color, a
name plate and the held icon. Items (mp_sharedpc.c): MpUi list, SHARED / MY PC (gSaveBlock1Ptr->pcItems), one server
job at a time (sPc.queue), TAG via INPUT_CONTEXT_PC_STORAGE (MP_SharedPc_ItemsOpen). Tests: shared_pc_cursor, shared_pc (with
check.py: every Pokemon in one place, from the server's file and each player's monids), shared_pc_race,
shared_pc_drop, shared_pc_tags, shared_pc_old (a MOEST1 fixture), shared_items; tests run the server with
MOEMON_STORE_DIR = the test's folder (regress.sh copies a scenario's *.dat there). Harness: mp sharedpc / sharedin /
sharedbox / sharedname / monids / ownbox / itemcounts; conditions sharedsteady, sharedclosed, pcstorage,
slot:BOX:POS:SPECIES, boxname:BOX:NAME.

## Stadium hues (D5, mp_hue.c, src/data/mp_hues.h from tools/moemon_hues; protocol 37)
A nicknamed Pokemon (nickname != gSpeciesNames, never an Egg) gets Pokemon Stadium 2's hue, as the bluemoonfalls
"Stadium hues" page works it out (tools/moemon_hues/reference.js holds the page's math): NV = (OT name + nickname
codes + the Trainer ID's two bytes) & 0xFF (StadiumCode: ASCII / Latin-1 like the page's table), hue =
(NV - 255/range*min) * range/255 rounded like the page's step-1 slider (halves up, clamped to -min..max), then each
color goes RGB -> HSL (whole degrees, cut percents) -> +hue -> RGB (GBA 5-bit <-> 8-bit c<<3|c>>2, back to the
nearest). The hue_math test compares 10k values with the page's JavaScript (node). Limits: Stadium's for 1-251
(stadium_hues.json), Gen 3 = median of the Stadium species with the same first type + body color (make_hues.py).
Kai's pictures keep their skin: sMpHueSkin[species] = palette slots of skin (skin.py rules + skin_overrides.json,
114 species checked by eye; the same slots for shiny and back pictures). OPTIONS > CREATURES = POKeMON, icons and
followers turn whole (creature art). Hooks: pokemon.c's four palette getters (MP_Hue_Lz builds a literal-only LZ77
copy in a ring of 16; the struct getters keep the species tag - the game uses it as the species - and refresh a
palette already loaded under it), MP_Hue_Find (otId + personality: parties, boxes incl. the shared PC mirror, DAY
CARE), icons (pokemon_icon.c CreateMonIcon, the PC's CreateMonIconSprite: a copy of the icon palette under
0x6F00-0x6F7F, MP_Hue_FreeUnusedIconPalettes lets unused ones go), followers (FollowerSlot.hue; MpState.followerHue,
wire bytes 24-25). Not turned: the PC's group-move BG layer, a friend's held icon in the shared PC, minigame mons of
other players (no Pokemon data). Debug: mp nick SLOT NAME (- = species name), huemon SLOT, huecheck. Tests: hue_math
(check_hues.py), hue_look (screenshots), hue_follow (BOB sees ALICE's follower's hue).
CASTFORM's palette holds its four forms (128 bytes, every other one 32): MakeLz / MP_Hue_LzStruct read the size from
the LZ header (LzPaletteSize, up to LZ_MAX_COLORS 64), turn each 16 colors and pack them all (1.25.1: a one-palette
buffer overflowed, and the PC box crashed on Windows as the cursor reached a nicknamed CASTFORM). Test hue_castform.

## Two trainers at once, grouping on one trainer (D6, protocol 38: mp_coop.c, trainer_see.c, trainer_battle.inc)
Two trainers spotting a player (gNoOfApproachingTrainers 2): MP_Coop_OnTrainerConfigured keeps the challenge across
both configures (sCoop.twoTrainers, trainerIdB; ordinary modes only). Task_JoinCheck skips after the first speech
(gApproachingTrainerId 0: no state touched) and runs the usual steps after the second; no triples (TripleEligible),
CoopTrainerTeamSize = both teams (3 each at most) + padding. MPR_COOP_ACCEPT: ... u16 trainer B, lose text A, EOS,
lose text B, EOS (MP_Coop_LoseTextB for GetTrainerBLoseText). The co-op battle adds BATTLE_TYPE_TWO_OPPONENTS:
the master builds A at 0-2, B at 3-5 (CreateNPCTrainerParty(.., FALSE)), MP_Coop_FinishTwoTrainerParty pads the
smaller team once, no interleave (MP_Coop_ArrangeEnemyParty). Names/pictures/send-outs per side
(MP_Coop_TwoTrainers, MP_Coop_TrainerPicFor; battle_message.c), BattleScript_MpCoopTwoTrainersWon (both lose texts,
both prizes). The intro asked the right trainer's picture twice (MULTI and TWO_OPPONENTS blocks): over the link
the second request never completes, so it's skipped in co-op. Joining in progress (1.26, protocol 51): a third player
makes it a Triple Battle against both (a solo battle against two trainers becomes a co-op double against both). The
conversion keeps BATTLE_TYPE_TWO_OPPONENTS and the enemy party where it is (slots 0-2 trainer A, 3-5 trainer B: a
slot says whose a Pokémon is); the new foe spot (battler 5) takes the next Pokémon of the trainer with more left
(JoinTwoTrainersNextFoe), and the triple's foe pool is shared from then on (MP_TripleSwitchRange). MpJoinPlan
trainerIdB and the snapshot's loseTextB carry the second trainer to the joiner (sCoop.twoTrainers / trainerIdB via
JoinSetSeats, gTrainerBattleOpponent_B in MP_Join_ApplySnapshot). "B sent out X" picks the trainer by the Pokémon's
slot in a triple (MP_Coop_SecondTrainersMon, from B_BUFF1's party index so every game agrees), by side in a double.
A joiner who came from a trainer script flags both trainers. MPR_COOP_BATTLING bytes 8-10: the second trainer's
object and id (MP_TrainerBattleLocalIds: both objects from gApproachingTrainers); TryOfferBattleInProgress matches
the trainer walking up against either, and two walking up against both. Test coop_two_join3 (mp joinask N: JOIN's
request from a script).
MPR_COOP_WAIT: + u8 localId2 (second held NPC, 0 = none), u16 waitAge.
Held trainer spots a free friend (trainer_see.c first pass, MP_Coop_CanJoinHeldTrainer / MP_Coop_NoteHeldSpotter):
only that trainer approaches; EventScript_TrainerApproach calls MP_Coop_TryJoinHeldTrainer (REQUEST arg 1,
"You team up with X!", Task_JoinHeld; no UpdateAsking / asker messages: joiningFromScript). Not let in within 12 s
or declined: the trainer's own speech and battle. Both waiting on the same NPC (WaitingOnSameTrainer): the lower
player number asks the other's waitAge (MPR_COOP_AGE_ASK / MPR_COOP_AGE, + half the round trip) and decides:
MPR_COOP_MERGE (they join us) or mergeTarget (Task_JoinCheck JOIN_WAITING -> JOIN_JOINING, StartJoiningFriend;
not let in: waiting again). A joiner from its own trainer script: the battle starts with the script stopped;
CB2_MpCoopFinish returns with CB2_ReturnToFieldContinueScriptPlayMapMusic and, on a win, MP_EndJoinedTrainerBattle
(battle_setup.c: flags, match call, ret-script state as after its own battle); MP_Coop_TakeJoinedOther 1 ->
EventScript_MpCoopAfterTrainerBattle (the post-dotrainerbattle steps), 2 -> releaseall. Without this the trainer
(unflagged, CONTINUE_SCRIPT partners never get the flag) spotted the joiner again at once.
Tests: coop_two_trainers (ROUTE 116 JANICE + JERRY, tile 28,6), coop_two_alone, coop_held_spot, coop_wait_merge
(check.py: one led, one joined, the leader waited longer). Debug: `mp trainerflag ID...`.

A trainer already battling a friend spots us (1.25): whoever leads a battle against a trainer from the field (solo,
or a co-op battle's master) sends MPR_COOP_BATTLING (39, routed to mp_coop.c) every second: map, the trainer's
object (MP_TrainerBattleLocalId: battle_setup.c's object id, or gSpecialVar_LastTalked as the stock trainer scripts
leave that 0, if it's a trainer object on the map), trainer id and whether the battle can take a friend now
(MP_Join_CanBeJoined = mp_join.c's JoinableReason); "off" when it ends. When that trainer walks up to another player
on that map (one trainer: gNoOfApproachingTrainers 1), MP_Coop_TryJoinHeldTrainer (TryOfferBattleInProgress) asks
"X is battling this trainer! Join their battle, or battle alone?" with JOIN BATTLE / BATTLE ALONE beside the message
(yes / no box tiles). JOIN BATTLE: MP_Join_AskFromScript (the join-in-progress request, sJoin.fromScript: no field lock,
the script waits); let in, MP_Coop_JoinedFromTrainerScript sets joinedOther when the snapshot comes, so the battle ends
as the held-trainer join does (MP_EndJoinedTrainerBattle, the script goes on: MP_Coop_TakeJoinedOther 1). Not let in
(NO, can't, no answer, B, called off before it started): the script goes on to our own battle with the trainer.
BATTLE ALONE: the usual speech and battle. Tests coop_spot_join, coop_spot_alone (ROUTE 116 JERRY).

Pokémon battle emotes in link battles (1.25): Emote() sends MPR_BATTLE_MONEMOTE (battler, icon, happy) to the battle
link's other games (MP_Battle_SendToPeers); MP_LifeBattle_OnPeerEmote shows it over that battler (battler ids are the
same on every game) with its sound. After a won trainer battle only the Pokémon that knocked out the last foe bubbles
for it in co-op (it was "the first of ours still out", so every game had its own Pokémon celebrate a friend's
knockout). Test coop_life_emote (check.sh: each game's emotes are what the other saw, on the same battler).

Quicker screen fades (1.25, palette.c): a BeginNormalPaletteFade of (nearly) every palette, 28 of 32 or more, between 0 and 16 (a
screen opening or closing: the party menu, the BAG, the POKéDEX pages, warps...) runs UpdateNormalPaletteFade an extra time on 3 of every 7 frames
(sQuickFade, sQuickFadeCredit): 30% shorter, its delays included. Fades of some palettes or to other levels (battle
animations, flashes) keep their speed.

## CANDY JAR (D3, mp_candy.c; ITEM_CANDY_JAR 398, ITEMS_COUNT 399)
Battle facilities (T15e, the user: "for each Pokemon that is fainted by the player, they shall recieve one Candy of
that Pokemon's type if they have obtained the Candy Jar"): Cmd_tryfaintmon calls MP_Candy_OnFoeFaint(species) for a
foe that faints; it counts when the battle has BATTLE_TYPE_FRONTIER (HOENN's FRONTIER and TENTS, SINNOH's), _TRAINER_HILL
(TRAINER HILL, KANTO's TRAINER TOWER, JOHTO's BATTLE TOWER) or _EREADER_TRAINER (BATTLE SIMULATOR, POKéMON STADIUM),
on the game running the battle, with the jar in the bag; a toast after the battle says how many. Tests stadium_win,
sinnoh_tower, kanto_trainer_tower.
gMpCandies[type]: ReleaseMon (stock release) and Tag_ReleaseAll call MP_Candy_OnRelease(species): +1 of the first
type (MYSTERY counts as NORMAL; max 9999). Saved in "<save>.bag" after the item marks ("CNDY", count, u16 each;
MP_Bag_LoadFromSave resets them first, ClearBag too). MP_Candy_Update (MP_FrameUpdate): candies and no jar, local
player free on the map -> Task_BirchCandyJar: Birch (OBJ_EVENT_GFX_PROF_BIRCH, local id 0xDA) spawns up to 4 tiles
away on the freest side (S, W, E, N), walks up, talks (MP_ShowFieldMessageFitted, "@" = the player's name), gives
the jar, walks back and is removed; nowhere to stand: the jar comes with a note. The jar's use function is
ItemUseOutOfBattle_CandyJar (item_use.c, like the POKeBLOCK CASE: from the BAG back to the BAG, registered back to
the map) -> MP_Candy_OpenJar(back). The menu (CB2_OpenJar): BG1 the jar picture (graphics/moemon/candies/jar.png,
from tools/moemon_items/draw_candies.py with the 17 candy sprites; the lid rows 0-17 are cut off into three 32x32
sprites), BG0 the list (small candies on LIST_MATRIX) and help. Physics (position based): balls of one radius
(BallRadius: shrinks with the count, 7.5..3), gravity, 4 substeps x 4 passes of ball pushes (the upper ball moves
more) and glass pushes; the glass is read from the picture (color 1 next to colors 6-8 = wall points, sInside = where
a center may be; above the neck the opening's sides are walls). Speed = how far a ball got; a push can't throw a ball
up or sideways faster than it was going (no popping out of a pile); resting balls keep their pixel (no flicker).
Rotation: ROT_STEPS shared affine matrices at the current scale (sprites made non-affine, then affineMode NORMAL with
gDummySpriteAffineAnimTable + affineAnimPaused so no affine animation rewrites the shared matrices). Up to 96 balls;
past that BallTypes gives each type its share (every type present at least one). Phases: POUR (lid flies off, one or
two balls a frame from above the neck), SETTLE (lid back on once resting), CONVERT (lid off, JarSyncBalls marks the
extra balls LEAVING: they steer up through the neck to GATHER, the RARE CANDY icon grows with each, pops and
vanishes; then any new balls pour). SELECT: shake (BG1 jiggles, walls move with it, balls get kicked). Tests
candy_jar, candy_jar_full (check.py reads mp jarstate: nothing outside the glass, no deep overlaps, all still),
candy_flow (release -> Birch -> BAG / registered jar -> save reload). mp candy TYPE N (-1 = all), candyjar,
jarstate, candyreload; harness conditions jar, jaridle.
1.18 rework, drawn from the user's mock-up (tools/moemon_candyjar: jar_mockup.png -> gen.py -> src/mp/mp_candyjar_gfx.h).
The framed jar panel, the list window (shortened: its rows from 115 are the mock-up's 14 lower, so it ends above the
game's message box) and the jar's glass are full-color pictures (one table of the mock-up's colors) drawn UNDER the
game's layers: MP_Candy_Composite (sdl2.c VDraw right after DrawFrame) fills every pixel nothing was drawn on (the
renderer leaves bit 15 clear on the backdrop) with them, the glass shifted by sJar.shownShakeX (the shake latched in
VBlankCB_Jar when OAM loads: the frame is drawn before the new OAM, so the current shake put the glass a frame ahead of
the lid and candies); elsewhere (sCJ_Bg 0) a 128x128 tile of 64-pixel diamonds (gen.py draws it: a checker turned 45
degrees, its edges dithered) drifting down-right a pixel every other VBlank (sJar.scroll). The backdrop is white, so its faded value gives the fade step (inverted
with palette.c BlendPalette's math) and the pictures fade with the palettes. gen.py paints the mock-up's three sample
candies out of the glass (rows above the floor from clear glass higher up, the floor's rows from its middle), takes the
lid off (rows 25-40: a 64x32 sprite, sCJ_LidTiles; it flies to LID_UP_Y above the screen), draws a glass lip on the
mouth (rows 36-40, all under the lid: only seen with the lid off), and fills the jar's place in the background with the
panel's own speckle. The physics read sCJ_JarRole (1 outline, 2 glass; the edge = the first and
last pixel that isn't panel green, so a light outline pixel still closes the wall); box CJ_JAR_X/Y 16,24, 80x96, neck
CJ_NECK_L/R, CJ_LID_ROWS 17; candies at most 6 px in radius (the mock-up's 12-pixel ones), sized from CJ_GLASS_AREA.
BG0 only (text): WIN_LIST (see-through, 16x15 from 112,8) and WIN_HELP in the game's own message box (rows 16-19:
LoadMessageBoxGfx / DrawDialogFrameWithCustomTileAndPalette; the user preferred it to the mock-up's, which ran off the
screen), palette 15 = the standard menu palette (message, YES / NO box, button glyphs) with the mock-up's inks in 10-15
(sJarInks). The list as the mock-up: names (dark) and counts (blue-gray; blue = can make a RARE CANDY) in FONT_SMALL at
sListRowY (11 pixels apart), 10-pixel candies at LIST_ICON_X, the mock-up's 4x6 gray arrow drawn into the window
(JarDrawCursor), ALL in the right column's empty last row. The message in FONT_NORMAL, the buttons small at its right.
JarIdleHelp says what the kind under the cursor needs ("N more FIRE for a RARE CANDY.", "2 RARE CANDY from WATER." with
{A}MAKE). A on a kind with 10+ (or ALL with anything) asks YES / NO (CreateYesNoMenu over the list's lower right; the
list's candies under it hide: JarHideUnderYesNo); YES converts that kind (MP_Candy_ConvertType) or all
(MP_Candy_Convert), and JarSyncBalls sends just those candies flying. Moving the cursor makes that kind's candies hop
(JarHopKind, idle only). New candies pour in kind by kind (no shuffle): they settle in layers of color. Tests candy_jar
(WATER alone, then ALL), candy_jar_full (96 candies at radius 3.0, none outside the glass or overlapping).

## Reusable TMs (1.18.1: party_menu.c, shop.c, mp_tmrefund.c; data from tools/moemon_tms)
As in later games a TM never wears out: party_menu.c Task_LearnedMove no longer removes it. shop.c: a TM already in
the BAG or the PC isn't sold again ("You already have that TM."), one sells at a time (maxQuantity 1; maxQuantity is a
u16 now, a u8 wrapped the 999 cap round to 231). Saves from before: MP_TmRefund_Update (every frame, once per save:
MP_SaveData "tm:refund") gives back every TM the save got and has in neither the BAG nor the PC. "Got": an event flag
from mp_tm_sources.h (tools/moemon_tms/gen_tm_sources.py reads the maps: item balls = map.json object events whose
script is in item_ball_scripts.inc, hidden items = bg_events, gifts = a script with `giveitem ITEM_TM*` and a `setflag`;
daily / weekly flags and variables prove nothing: Pacifidlog's RETURN / FRUSTRATION are left out), and the TRICK HOUSE's
puzzle 5 TAUNT by its variables (VAR_TRICK_HOUSE_LEVEL > 5, or 5 with VAR_TRICK_HOUSE_PRIZE_PICKUP 0). Shop, Game Corner
and Battle Frontier TMs leave no trace. With anything to give, the LILYCOVE LOTTERY CORNER clerk (OBJ_EVENT_GFX_BEAUTY,
LOCALID_CLERK 0xDB) walks up as PROF. BIRCH does with the CANDY JAR (Task_LotteryClerk: the side with the longest free
line, up to 4 tiles; nowhere to stand: a delivery note), calls them "lottery winnings", hands them over (MUS_OBTAIN_TMHM,
"@ received TM03, TM08 and TM27!") and leaves; with nothing to give (a new game too) the key is set quietly. Debug
`mp tmrefund [reset]`, `mp mart ITEM...` (a POKé MART). Test tm_reuse.

## POKéDEX entries from four games (H9, pokedex.c; data from tools/moemon_dex)
tools/moemon_dex/import_dex.py reads pret pokeruby `src/data/pokedex_entries_en.h` (`#ifdef SAPPHIRE` = Sapphire,
`#else` = Ruby, the _1/_2 page halves joined) and pokefirered `src/data/pokemon/pokedex_text_fr.h` (REVISION 1 text),
flows each into one line (a line ending in a word's hyphen joins without a space), turns POKéMON into MOéMON like
Kai's own entries (POKé BALL stays) and writes src/data/pokemon/mp_dex_more.h: per species Ruby / Sapphire / FireRed
strings and whether Emerald (gPokedexEntries[].description, Kai's text) is shown; a text that repeats an earlier one
word for word is NULL (183 Sapphire = Ruby, 3 Emerald = Ruby), MP_DEX_MORE_MAX_LEN = the longest combined text.
Species are matched by order and checked by name against Kai's pokedex_entries.h. Order: Ruby, Sapphire, Emerald,
FireRed, joined with spaces, no headings (the user's call: "as if it were one, long, PokeDex entry").
pokedex.c (after the pokedex_entries.h include): MpDexBuild (newlines -> spaces) and MpDexWrap (greedy, FONT_NORMAL,
MP_DEX_TEXT_WIDTH 212 px, the block centered by its widest line), MpDexDraw: 4 lines from sMpDexTop at y 95 (the
stock entry's box), DOWN_ARROW at the box's right while more follows, UP_ARROW while reading and not at the top.
PrintMonInfo draws it for owned Pokémon on the info page; the page after a catch (newEntry) keeps the stock entry.
The top bar gets a TEXT tab: TEXT_SCREEN is the first screen (the cursor starts there), sMpDexBarSlots gives the five
buttons' columns and widths (6 6 5 6 7 tiles), LoadScreenSelectBarMain loads tools/moemon_dex/gen_bar.py's 60 tiles
(mp_dex_bar.h, built from the stock bar's pixels; T and X drawn in its letter style) at tile 256 of BG1's char block
(after the 0x2000 bytes of menu tiles) and HighlightScreenSelectBarItem colors by slot. A on TEXT: owned and longer
than the box -> sMpDexReading (else SE_FAILURE); MpDexReadInput takes UP/DOWN (repeat) and B (back to the top);
TryDoInfoScreenScroll does nothing while reading. Logs "dex text: reading #N, L lines", "top T of M", "closed".
Debug: `mp dexcheck [N]` builds all 386 (most lines 19, #303). Test dex_text.

## MOéMON GARDEN (A-Life; the spec is docs/POKEMON_GARDEN.md)
Principles from the design: needs create behavior, experiences create emotions, relationships create attachment;
ordinary absence is never neglect (background needs only become preferences, nothing ever suffers or decays while the
player is away). Emerald's Friendship stays authoritative: only Emerald's own causes lower it; the Garden raises it
only through a moment (below). No settings.

G1 core (mp_life.c, include/mp_life.h). One MpLifeRec per Pokémon, keyed MP_Life_MonKey(personality, otId) (top bit
clear; Trainers are hash(otId, name) | 0x80000000). Records hold temperament (6 axes: BOLD WARM LIVELY CURIOUS
SOCIAL PROUD, base + current, current drifts +-1-2 within base +-40), needs (hunger rest play explore company quiet +
two type needs, dual types weighted by temperament: typeLean), 8 emotions (joy fear frustration sadness surprise
affection pride calm) over a slow mood, tastes (from the Nature's flavors), boundaries (proud -> PET, timid ->
PICKUP, aloof -> GROOM), 12 traits, 32 memories (16 bytes: kind, feeling, strength, tier, place, param, who), 24
places, known[] (journal facts revealed), parents, keepsake. RollTemperament seeds from personality ^ otId, nudged by
Nature, the species' instincts (tools/moemon_life/gen_instincts.py -> flags such as NIGHT SING DIG SHY FIERCE PACK
SEA SKY), egg groups and speed. Bonds (MpLifeBond: familiarity trust affection respect friction, flags
TRAINER/RIVAL/FAMILY/MET) go from a record to a Trainer or another Pokémon; the owner bond starts from Friendship
(familiarity 20 + f/3, trust/affection + f/5). Nothing erodes with absence.
MP_Life_Remember(rec, kind, strength, tier, who, param): tiers PART / WITNESS (x2/3) / HEARD (x1/2); under 80 only
stirs feelings; the same kind within 30 minutes strengthens the old memory; full -> replaces the weakest
unprotected one. The moment rule: a positive moment kind, strength >= 96, not heard, with the owner (who = owner, or
nobody while it's in the party) -> Friendship + 5 / 3 / 2 (Emerald's step sizes by Friendship band), once per memory
("life: moment (memory K) friendship +N"). Time is play time (MP_Life_PlayMinutes); MinuteTick (party only): needs
(capped at 120 minutes a step), places (level per minute there; level 200 + good mood -> TRAIT_LOVES_PLACE), mood,
drift, evolution (MEM_EVOLVED), reunion (a badge or 3+ hours of story progress apart). EmotionStep every 120 frames.
Sidecar "<save>.life" (header "LIFE" v1, saveCounter, counts, story/badge masks, news[16]; then records, bonds,
names), written after StoreSaveFile with the save's backups (.bakN.life), loaded after the save (exact counter first,
else the plain file); records of another size are copied field by field. Limits 640 records, 4096 bonds, 256 names.
JOURNAL summary page (pokemon_summary_screen.c PSS_PAGE_JOURNAL after the POKé BALL page; mp_life_journal.c):
sentences written as the Trainer's observations ({STR_VAR_1} Trainer, {STR_VAR_2} place, {STR_VAR_3} other), facts
revealed with familiarity or by WATCH (unknown ones are one "??? (not known yet)" line), on a lined sheet (INFO rows
4-7), FONT_NARROW, 7 rows a page, A turns pages. The "Ⓐ MORE" prompt (its own promptWindow at 22,0, baseBlock 762) shows
only when there is more than one page; A on a one-page journal does nothing (MpJournal_HandleInput still takes it, so it
never reaches the INFO page's move selection). LEFT on the first summary page goes to the last and RIGHT on the last to
the first; test summary_wrap. INFO is the bottom layer (BG3: its page in the tilemap's left half, the EGG layout in the
right half), the other pages sit in the right half of BG1 / BG2 (bgDisplayOrder 1: BG1 on top), so the wraps at INFO
can't use the stock scrolls (1.23.0): RIGHT round to INFO (PssWrapToInfo) slides the page on top away to the left with
the layer under it at its blank half, then order 0 as when the screen opens; LEFT round from INFO (PssWrapToLast)
slides the last page in over INFO from the left on BG1 (x 0 down to -256), then order 1 with BG2 holding the page before
it at 0x10000, ready for the next LEFT (before, the last page's layer sat at its blank half and the POKé BALL page's
background showed under the JOURNAL). A wrap from a page on a layer (picking a move) stages the last page under it, in
view. JOURNAL stripes: MpJournal_PaintStripes repaints its sheet (rows 4-19 of [JOURNAL][1]) a sentence at a time
(rowEntry; INFO rows 4-5 green, 6-7 white), so a wrapped sentence keeps one color. Test summary_wrap_shots.
`mp summary` hides the map name popup first, as the START menu does: its task kept running and erased its corner of
the summary's BG0 (the dex number's top row, the SKILLS title) when it timed out.

G2 field life. Emotes (mp_life_emote.c): 16 round pink bubbles drawn in code (NOTE HEART ZZZ EXCLAIM QUESTION SWEAT
ANGRY TEAR SPARKLE FOOD DOTS CALM SUN WATER BALL LEAF), never the Trainers' square emotes; one co-op palette
(TAG 0x5720); slots: local follower 0, friends' followers 1 + id, Garden 1 + MP_MAX_PLAYERS + i; 90 frames with a
pop and bob. The follower on its own (mp_follower.c auto*): while its Trainer stands still (same tile, no held
movement, MP_IsLocalFree) for 90 + (255 - lively) / 4 frames, mp_life_field.c picks a weighted activity: LOOK,
WANDER, INVESTIGATE (by an object, grass, water), FORAGE (hungry), NAP (tired), PLAY (inviting: the BALL bubble),
COMPANY (sits by its Trainer: social, timid or warm), QUIET (apart: unsocial), TYPE (its type need: soak, bask,
dig...), HINT (rare: curious or PICKUP, 1 in 8, sniffs at a hidden item's tile: BG_EVENT_HIDDEN_ITEM not yet found).
It walks greedily (AutoCanStand: no collision, objects, water, ledges, doors, warps, ice or deep sand, same
elevation, within 6x4 tiles of its Trainer), goes, does (a pose: SIT NAP HOP SHAKE SPIN LOOKUP), and the need it
served drops every 30 frames. When its Trainer walks: within 2 tiles it hurries into the old tile at double speed,
farther it's placed back (PlaceAtOwner clears the autonomy; the brain drops a stale activity). Cues: needs show as
bubbles shaped by temperament (a proud one hides tiredness, a dramatic one flops). Surroundings every 120 frames:
weather and darkness (first snow / ash / sandstorm memories, thunder fear or love, a fright memory and TRAIT_AFRAID
that new good experiences soften). Places: map sections; a new town or route is MEM_NEW_PLACE.
Interaction (mp_life_interact.c): A in front of the follower = the smart verb (asleep: let it sleep; upset: comfort;
inviting: play; proud: praise; else talk); A held 20 frames = the verb wheel (mp_menu.c, the quick-pick's window:
pages TOGETHER PET PLAY FEED TALK / HEART PRAISE COMFORT GROOM SIT WITH / QUIET WATCH KEEPSAKE; let go of A to pick).
Each verb's answer depends on fit and boundaries: a crossed boundary gets a sidestep, insisting a brief huff, and the
bond is never marked; repeats within 60 s mean little. FEED picks a BERRY by taste (a full one declines: no berry
used); a hungry or foraging one remembers it (MEM_FED, a moment). PLAY while inviting, PRAISE when proud, COMFORT when
upset (softens fears) leave memories; WATCH reveals a journal fact; KEEPSAKE makes the held item its keepsake.
Story (StoryTick, every 120 frames): sStory flags (rival battles, Wally, Magma / Aqua beats, the legends, the
Elite Four, the CHAMPION) and badges -> PartyLives: the follower and the lead were part of it, the rest witnessed;
news for word spreading (MP_Life_News); a save from before the Garden doesn't relive the past. Asking to come out
(MP_Life_WantsOut: curious + an explore need or a loved place, social + company, lively + play; asks in about one
10-minute spell of three): its party icon wiggles (party_menu.c SpriteCB_MpWantsOutIcon) and the hold-SELECT picker
says WANTS TO COME. Debug: `mp life show|remember|minutes|trait|need|feel|temper|verb|emote|act|field|story|wants|
count|save|load|reveal|journal`. Tests life_core, life_field, life_story.
G3 battles (mp_life_battle.c, called every frame from MP_FrameUpdate). Presentation only. It reads what every client
keeps current in a link battle: party HP (the controllers' SETMONDATA), gBattlerPartyIndexes, gAbsentBattlerFlags
and gBattlerAttacker (sent with each command), so host and guests see the same moments. Slots are party indexes
(ally = gPlayerParty, foe = gEnemyParty); ours = player side and, in co-op, MP_Coop_BattlerPlayer(b) == gMpLocalId
(STEVEN's half excluded). Kinds: wild, trainer (+25 strength), boss (+70: LEADER, ELITE_FOUR, CHAMPION, RIVAL,
Magma / Aqua leaders and admins), legend (+70: legendary / roamer flags), PvP (+50); recorded, Wally's tutorial and
Safari are skipped. "Won" = every gEnemyParty Pokémon at 0 HP (a guest's gBattleOutcome comes late). At the end:
MEM_FAINTED (85 + importance; 85 wild), MEM_NEAR_FAINT (survived at <= 1/8 HP and won: 90 + importance, +25 at 1 HP),
MEM_CLUTCH (the last knockout: boss / PvP always, trainers at <= 25% HP, wild at <= 12%), MEM_COMEBACK (won after our
side was down to one able Pokémon against two or more: 150 + importance), MEM_PARTNER for a save (a knockout while a
partner on the field is at <= 1/5 HP: the saved one 130 + importance/2, the saver 110 + TRAIT_PROTECTIVE). Side by
side: trust and respect +1-2 a battle. Foes: only notable ones (PvP, boss classes, legends) or one that knocked it
out get a bond (trainer Pokémon are keyed by trainer name + evolution family, so May's TORCHIC and COMBUSKEN are one
rival; names "MAY's MARSHTOMP" in the name table, 23 letters): respect +2..8, friction only for competitive
temperaments (proud >= 170, or bold >= 180 and warm < 110); first meeting across a battle +10 respect; notable foe
met 3+ times with respect >= 40 -> LIFE_BOND_RIVAL + MEM_RIVAL. Routine wins: TRAIT_CONFIDENT +1 (wild) / +2, pride.
Pokémon battle emotes: LIFE_EMOTE_SLOT_BATTLER(b) (= the Garden slots, unused in battle), at the sprite's top
corner, OAM priority 0 in battle, with mp_life_sound.c's bloop (up: happy, down: worried); at most 6 a battle and one
per Pokémon per 150 frames: low HP (sweat; proud: sparkle; fierce: angry), a clutch knockout (sparkle), saved
(heart) / saver (sparkle), a warm partner fainting (tear), a rival met again (exclaim / angry), a feared legend
(sweat), boss / PvP winners (note / sparkle). Rare lines: LN_SAVED / SAVED_BY (best friend per MP_Life_Closest
saved at <= 1/8 HP), FIRST_GYM (a LEADER with no badges at the start), CHAMPION, COMEBACK (boss / PvP, <= 25% HP),
RIVAL (a rival bond shared >= 5); each in four temperament flavors; at most one per 300 play minutes for the save
(header lastLineMin; `mp life battle lineforce 1` for tests). Shown by MP_LifeBattle_TextHold, which every battle
controller's print-done function calls (player, partner, opponent, link opponent, link partner, recorded opponent):
when the moment's message (TARGETFAINTED / ATTACKERFAINTED, or PLAYERDEFEATEDTRAINER1 / TWOENEMIESDEFEATED /
BATTLEEND) finished, it lets it be read 24 frames (A/B after 8 outside link battles), prints the line through
BattlePutTextOnWindow with gMpBattleTextPink (fg = BG color 8, unused in the box art and every battle text, set to
pink; shadow = the box's rose 14) at the battle's text speed, plays the chime (synthesized: three rising bells), and
completes once printed; the script's own hold follows. Local only, so link battles stay in step (a guest falls a
line behind and catches up). A line whose message never came is dropped and not spent. Word spreads (mp_life.c
SpreadWord in the minute tick, 1 in 3): news (badges, story, legends, and boss / PvP clutch and comeback wins with
their teller) is told by a party member who lived it to one who wasn't there: MEM_HEARD (who = teller, param =
kind << 8 | param, tier HEARD halves it), a proud teller makes it bigger (+pride), a timid one makes legends scarier
(+fear); a rival's boasting irritates (+friction), anyone else's makes it proud by association. One telling at a
time, one hearing per 30 minutes per listener. Debug `mp life battle state`, `mp life bond A B AFF TRUST`, `mp life
forget SLOT KIND`, `mp life spread`. Tests life_battle_gym, life_battle_save, life_word.
G4 among friends (mp_life_social.c; protocol 41). Wire state 36 bytes: followerKey (u32), lifeAct, lifePose, lifeDx /
lifeDy (its own tile from its Trainer's while on its own, MP_LIFE_NO_AUTO = following), lifeEmote + lifeEmoteSeq (a
change shows the bubble in slot LIFE_EMOTE_SLOT_REMOTE(id)). mp_follower.c DriveRemoteAuto walks a friend's follower
to that tile itself (smooth at any lag), shows the pose on arrival, and walks it back (FinishReturn, shared with the
local return) when their game says it follows again; only slot 0 tells mp_life_field.c about hurrying back. Being
near a friend (8 tiles, every 600 frames): MP_Life_BondNudge (no shared-experience count) familiarity with their
Trainer (follower up to 120, the party up to 60) and their follower (80); names noted ("ALICE", "ALICE's SKITTY").
Meeting (mp_life_field.c LIFE_ACT_MINGLE, chosen like any activity: 40 + social/4 + company/4, +60 to greet a
Trainer it's fond of (affection >= 120: it runs to them)): needs the friend standing still 90+ frames within 6
tiles; it goes beside their follower; the bubble from the bond (first meeting: shy sweat / warm heart / curious ?;
friction: a squabble; lively: tag) and MP_LifeSocial_Met: BondShare (+3 familiar, trust / affection by temperament,
respect / friction for competitive ones), MEM_FRIEND once a friend (affection 150, trust 120); then 2 minutes
before meeting that friend again. Friends' verbs (A / held A in front of a friend's follower:
MP_LifeSocial_TryFriendFollower, before our own follower's): MPR_LIFE_VERB {verb, item} -> its Trainer's game
answers (Answer: asleep, boundary = sidestep with no mark, shy with strangers, FEED only when hungry (the berry
leaves the friend's BAG only when eaten), PLAY for lively ones, PRAISE / COMFORT when it fits; a favorite Trainer
(MP_Life_Closest favoriteKey) is greeted "overjoyed"; the same friend again within a minute only adds familiarity;
MEM_FRIEND when affection reaches 120) with a reaction (MP_LifeField_Reaction, synced) and MPR_LIFE_REPLY {verb,
answer}; the friend sees "ALICE's TORCHIC steps aside. Not that, thanks." etc. Never Friendship. A new LOOK
(appearanceVersion changed) of a friend our follower knows (familiarity 20+): EXCLAIM, a sniff (QUESTION + shake;
shy ones wait longer), HEART; after 3 changes in a while just a QUESTION (the count fades one per 5 minutes).
Records travel: MPR_LIFE_RECORD kind 2 (a trade: mp_trade.c ApplyTrade sends the outgoing record, its bonds and
their names: the newest word, replaces ours; the bond with its first Trainer is marked TRAINER; MEM_MET traded),
kind 0 (ask: a new record asks the room, each key once a session) / 1 (answer: fills in only a fresh record of the
same species: <= 1 memory and under 30 minutes old). MP_Life_PackRecord / UnpackRecord (sizes in the message,
known[] reset for the new Trainer, a bond with the new Trainer made). Tests: MOEMON_DEBUG_PID_SALT=N gives a
client's debug party its own personalities (test clients otherwise get identical ones). Debug `mp life social
bonds|mingle|verb PLAYER V|trainerbond PLAYER N`. Tests life_social, trade.
G5 the Garden (mp_garden.c, mp_garden_life.c, mp_garden_decor.c, mp_garden_watch.c, mp_garden_net.c). The map:
MAP_MOEMON_GARDEN (group 0 num 57, appended so no map id moved; LAYOUT_MOEMON_GARDEN appended), 34x20, General +
Petalburg tilesets, made by tools/moemon_garden/gen_map.py from Littleroot's and Petalburg's own metatiles (their
collision / elevation bits kept; Petalburg's pond twice, its stair pieces 250/251 made shore) and its facts in
src/mp/mp_garden_map.h. It's connected west of LITTLEROOT (both map.jsons: left / right, offset 0; Littleroot's
west edge rows 4-16 were already open grass), region map section LITTLEROOT, no name popup of its own; the
GARDEN BOARD is a sign (bg event) running special MP_Garden_OpenBoard (waitstate). fieldmap.c InitMap /
InitMapFromSavedGame call MP_Garden_OnMapLoad: growth marks stamped with MapGridSetMetatileIdAt from the group's
badges (the most among Trainers on the map: 1 tall grass 00d, 2 the 3x3 puddle set c8-da, 4 sand 11c, 5 the storm
stone (a PUSHABLE_BOULDER sprite), 6 two grove trees (tops 1ce/1cf, trunks 1d6/1d7 with collision)), and the hedge
(cols 12-13, forest pattern) opened to grass when a friend is on the map (closed again once they've gone and nobody
stands on it). First visit: MEM_GARDEN for the party, a welcome note, MP_GARDEN_VISITED -> the PC's MOéMON GARDEN
row (player_pc.c: option orders with MENU_GARDEN, the window as tall as its rows, which PC told by sMpBedroomPC;
a Pokémon Center PC ends with EventScript_TurnOffPC so it doesn't go back to its own menu) -> the warp once
MP_IsLocalFree, MP_GARDEN_SHORTCUT (cleared on walking out of the Garden) -> the board's GO BACK to the saved spot.
Save data: struct MpGardenSave in the .life header (flags, the return spot, 16 decorations).
Garden Pokémon (actors, up to 24): in the Garden followers are hidden (LocalHidden / RemoteHidden ask
MP_Garden_HidesFollowers; mp_life_field.c pauses) and the whole party lives there. Each actor has its own sprite
(mp_follower.c MP_Follower_CreateMonSprite, palette TAG_GARDEN_PAL + index), positioned from the player's sprite
like followers are (UpdateAnchor: the player's position in 1/256 tiles from its sprite's movement), a tile people
can't walk through (field_player_avatar.c CheckForObjectEventCollision asks MP_Garden_ActorAt, which also covers
decorations), greedy steps around obstacles (CanStand: the Garden's open area, no collision, water, objects,
decorations or other actors). Their minds (ours only; friends' games run theirs): weighted choices from needs and
temperament: WANDER, LOOK, NAP (a cushion first, else a cozy spot), FORAGE (tall grass, flowers), TYPE (the type
need where the Garden has it: pond edge, flowers in the sun, sand, tall grass, the grove, the storm stone, puddles),
PLAY / CHASE with the warmest friend nearby (it's invited and joins; tag: it runs and the other follows), SQUABBLE
with a rival (friction 60+ or LIFE_BOND_RIVAL), COMPANY beside the Trainer, QUIET in the emptiest corner, DECOR
(dolls and big dolls: play). Shared play: BondShare at the end (MEM_FRIEND when it becomes a friendship, MEM_PLAYED
now and then; not about the Trainer, so no Friendship); squabbles: respect, friction for competitive ones. Emotes
in LIFE_EMOTE_SLOT_GARDEN(i). A in front of one: mp_life_interact.c's tap / hold-A with a target (sTarget: React /
TargetActivity route to the actor), a friend's: MP_LifeSocial_TryFriendPokemon (MPR_LIFE_VERB carries its key; their
game answers through its bond with us and reacts on that actor). Decorations: DECORPERM_SPRITE ones (dolls, big
dolls, cushions) drawn with CreateObjectGraphicsSprite(gDecorations[d].tiles[0]); DECORATE on the board is the
SECRET BASE's decorating (1.18.0, below); decoration.c marks Garden ones in use (sMpGardenItemsIndicesBuffer: blue
ball, can't be placed twice, placed or tossed elsewhere). A favorite grows
from repeated use (favDecor = type | count << 8; 5 = a favorite: +40 to choosing it, a journal line). WATCH (board):
starts once the board's script ended; SpawnCameraObject, the camera walks (slow) toward the most interesting actor
(play / tag / squabble 50+, decorations 40, nap piles, type needs...; changes after 8 s), A describes it in plain
words, B walks the view back and RemoveCameraObject; each new focus reveals a temperament fact (and a favorite
decoration). With friends (mp_garden_net.c, MPR_GARDEN_FIRST 250/251): every 10 frames when changed (heartbeat 2 s)
each game sends its actors (key, dex, female, hue, target tile, dir | pose << 4, act, emote + seq: 15 bytes each)
and every 3 s (at once when someone arrives) its decorations; receivers walk friends' actors to their tiles
(MP_GardenLife_SetRemote, a jump of 5+ tiles snaps), show their bubbles and decorations, and drop them when that
friend leaves. Debug `mp life garden state|shortcut|actors|force N ACT|talk N|decor give D|decor place D|decor list|
watch|board|pc`. Tests garden_map, garden_life, garden_shortcut, garden_together.

G6 long-term life (protocol 42: the Garden activities below go out in the actor relay; GA_* now lives in
include/mp_garden.h for mp_garden_life.c and mp_garden_watch.c).
Pursuits (MpLifeRec.pursuit / pursuitLevel; GA_PURSUIT): MP_Life_PursuitFor picks the one that fits the current
species' instincts and type needs and its temperament (CLIMB: INST_TREE / SKY or TNEED_HEIGHT / SKY; SWIM (splashing at
the pond's edge: actors never enter water): INST_SEA or TNEED_SOAK; SING: INST_SING; COLLECT: INST_COLLECT, TNEED_SHINE / STONE; DIG: INST_DIG, TNEED_DIG; TEACH: gentle or
warm 170+ and social 110+), several fitting: one from its personality. It takes it up the first time it goes for it
(a low weight until then). Where: the grove (or, before it grows, a tree at the Garden's edge: T_ByEdgeTree, never the
board or the hedge), the pond edge, flowers / open ground, the storm stone or sand, sand, beside a younger (5+ levels
lower) party Pokémon who sits and watches (learner: trust and respect for its teacher). Each session +2-5 (+1 lively);
milestones at 60 / 150 / 250 are MEM_PURSUIT (param pursuit << 8 | 0-2, a moment for the party), LIFE_FACT_PURSUIT and
a sparkle hop. The look changes with the level band (pose / bubble from sPursuitLook: a beginner's sweat or dots, then
notes, then sparkles), sessions get longer (7 / 9 / 11 s). Journal: "Loves climbing the GARDEN's trees." and the
milestone lines ("Reached the top branch!").
Rare moments (GA_RARE, LIFE_RARE_*): tried first in Choose, 1 in 12 when it all lines up, each kind once a visit
(sL.rareDone), only between our own Pokémon within 10 tiles. STARGAZE: both ways affection 180+ and trust 140+, a
clear night, one curious 120+ or warm 160+ (open ground, side by side, looking up). PADDLE: a warm (130+) Water type
and a Fire type that's timid (bold < 120) or afraid of water, trusting it 110+ (pond edge; the learner's sweat turns to
splashing halfway; its water fear softens by 40). RIVAL_NAP: a rival bond, 8+ shared, respect 120+, both tired, 12-17 h.
FAMILY: a family bond, 17-21 h, a warm one in a good mood grooms the other. The leader keeps the books at the end:
MEM_RARE for both (param kind | role << 8: role 1 = the other one led), bonds, hearts. The journal keeps it only if the
Trainer saw it (Seen: within 7x5 tiles of the player, or of the WATCH view, at any 30-frame check), otherwise its
memory's known bit is cleared; rareSeen collects the kinds seen. WATCH: interest 95, its own sentence.
Eggs and family: daycare.c _GiveEggFromDaycare calls MP_Life_NoteEgg with the save DAY CARE's guests: a record made now
(LIFE_REC_EGG, parents[] = their keys, RollTemperament then a quarter of the way toward the known parents' born
temperaments; a third of eggs, from the personality: a family food (a parent's comfort food or loved flavor, now a
TRAIT_COMFORT_FOOD), TRAIT_FAMILY_SONG or TRAIT_FAMILY_GREETING). Party EGGs count as owned (FindOwnedBox) so the
record isn't dropped. Hatching keeps personality and OT, so the next MP_Life_Get finds it: FinishEgg (owner bond, the
MET memory "Hatched in ...", name, family bonds with parents we have records of). FamilyCheck (minute tick): parents,
children and siblings (a shared parent) in the party meet once (LIFE_BOND_MET on the family bond): bonds, MEM_FAMILY
(param 0 its little one, 1 its parent, 2 its sibling). The family song: GA_SONG with family nearby, and the follower
hums now and then; the greeting: a twirl and a heart when it comes to keep the Trainer company.
Evolution: MP_Life_Get notices it at once for a party Pokémon (EvolutionCheck, only when the new species is in the old
one's gEvolutionTable: SHEDINJA shares NINCADA's personality). Instincts and type needs read rec->species, so they
switch; temperament, memories and bonds stay. MP_Life_NewBody: MEM_EVOLVED in the last 15 minutes. In the Garden it
looks at its reflection by the pond or stumbles (up to 3 times a visit); on the map the follower stumbles while walking
(SWEAT + SHAKE) or looks itself over when standing (EXCLAIM + SPIN), up to 4 times. Friends react the first time they
see it (MP_Life_EvolutionReaction, once per pair, needs familiarity 20+): JEALOUS (rival or friction 90+: frustration,
respect and friction), PROUD (warmth 250+ or family: pride, joy, affection), else AWED; Garden actors walk over
(GA_REACT), the follower shows it on the map. A Pokémon that evolves in the Garden gets its new sprite there.
Debug `mp life egg A B|hatchsoon|evolve SLOT SPECIES|evoreact W E|familiar A B V`, `mp life garden rare N KIND|
pursuit N LEVEL`. Tests garden_longterm, life_family.

1.15.1 (protocol 43):
- The follower's way back (mp_follower.c StartReturn / PathStep / FinishReturn). When its Trainer walks on while it's
  off on its own, it doesn't pop over: it heads for the tile they just left (trail, updated each step), on a shortest
  path within AutoCanStand's area (breadth-first, 13x9 tiles around the Trainer), at twice their pace (2 / 4 / 6
  pixels a frame for walking / running / cycling), and falls in behind them once it's on that tile, taking up their
  step where it is (no jump). Beside a Trainer who stands still it follows from there; boxed in for 20 frames: within
  3 tiles it follows from where it is, farther it's put back behind them (the last resort, logged). Only a warp
  (a jump of 4+ tiles) puts it straight back. Tests life_return (MOEMON_FOLLOWTRACE: tools/test/check_followtrace.py,
  no step over 12 px in a frame).
- Arrival bubbles (mp_life_field.c Arrival) only when the map section changes (a town, a route: not every door), and
  a new place only in its first minute; nothing on loading. Test life_arrival (check_arrival.py).
- Watching (mp_life_journal.c MP_Life_Observe): WATCH QUIETLY and the Garden's WATCH teach only what can be seen
  (temperament, the type need, the pursuit; never memories), one thing per Pokémon per 30 play minutes
  (MpLifeRec.watchMark, the old pad byte). Test life_watch (`mp life playtime M`, check_watch.py).
- Movement parity. Players were already replayed step by step (mp_overworld.c's queue of positions). A follower on
  its own now sends the tile it's stepping onto and the one it stepped from (lifeDx / lifeDy and lifePx / lifePy, from
  its Trainer's x / y in the same state) with its facing and pace (lifeFace); friends' games queue those tiles
  (only when the tile is new: a resent state queues nothing) and replay them in order (FollowerSlot.remoteDriven),
  then follow from where it stopped. Garden Pokémon the same (18-byte actors: cur, from, speed; every 4 frames when
  changed; SetRemote's queue). Tests move_parity and garden_parity at NA-JP lag (MOEMON_MOVETRACE logs every
  player's, follower's and Garden Pokémon's tile and facing; tools/test/check_movetrace.py compares the two games'
  lists: the same, in order, the viewer allowed to trail by up to 3 steps when the games quit).
- DEOXYS's icon (pokemon_icon.c GetMonIconTiles): Kai's icon has one form, so the PC box and party menu no longer
  read Emerald's Speed Forme 0x400 bytes on (past the end: garbage).
- Crash fix, co-op battles (1.15.0 crash reports: switching after a paralysis, using a REVIVE). Opening the party
  menu in battle puts gPlayerParty in battle order (party_menu.c UpdatePartyToBattleOrder) while
  gBattlerPartyIndexes keep the field order, so mp_life_battle.c's Poll saw "new" Pokémon in the slots. On the local
  player's battler holding a friend's Pokémon it noted the name as owned by MP_Coop_BattlerPlayer = gMpLocalId, whose
  gMpPlayers entry is never filled in: all zeros, and 0x00 is a space in the game's text, so StringCopy ran through
  the roster past a 40-byte stack buffer. Now: Poll and the battle emotes only run while gMain.callback2 is
  BattleMainCB2 (menus over the battle wait), names are copied with a limit (CopyName, MP_CopyPlayerName), our own
  name comes from the save, and a cleared roster entry gets an end marker (ClearPlayer, WELCOME, a state before the
  hello). Test coop_switch_twice (MOEMON_DEBUG_PID_SALT so the two players' Pokémon differ; it crashed before).
- A+B+START+SELECT (main.c) went through the wireless adapter (rfu_REQ_stopMode with gSTWIStatus never set up:
  1.8.0 crash report). On PC it now goes straight to DoSoftReset, which closes the game like CTRL+R. Test soft_reset.
- Menu text written with é in the source (UTF-8) keeps it (MP_AsciiToGame): the GARDEN BOARD read MOMON GARDEN.

1.16.0 (protocol 44): the MOéMON GARDEN is every POKéMON CENTER's second floor.
- The stairs: field_control_avatar.c SetupWarp calls MP_Garden_RedirectWarp after setting a warp's destination.
  A warp to one of the 17 CENTERs' 2F maps (mp_garden.c sCenters: 16 CENTERs + the POKéMON LEAGUE) goes to the
  Garden's warp 0 instead; the Garden's warp 0 goes to the last CENTER visited, at its escalator (the 1F warp that
  went up, found in the map's own data: EscalatorOf). The 2F maps, the CABLE CLUB, UNION ROOM and the rest stay in
  the game, unreached. Its own data names OLDALE's CENTER (never used: the redirect always decides).
- The escalator: the Garden's tileset (gTileset_MoemonGarden, tools/moemon_garden/gen_tileset.py) is Petalburg's
  plus the CENTER's 2F escalator at its own metatile ids (0x298/0x299, 0x2A0-0x2AD: fldeff_escalator.c animates by
  id) and the CENTER's floor and west wall at 0x2B0-0x2B2, recolored into palette slot 7 (14 colors). gen_map.py
  copies the escalator's neighbourhood from the 2F with its bits (the floor tile east of the escalator has
  elevation 0, the step between the escalator's 4 and the floor's 3; without it nobody can step on) and writes the
  warp and the GARDEN BOARD into map.json. Riding up plays the CENTER's own escalator animation (FieldCallback_
  EscalatorWarpIn: MB_DOWN_ESCALATOR at the destination) and ends on the floor east of it (GARDEN_ENTRY).
- The last CENTER: MpGardenSave.lastPc* (the old reserved bytes; MP_GARDEN_LASTPC), noted on every map load in a
  CENTER (NoteCenter). A save from before 1.16 has none: ReturnCenter matches the last heal location against the
  CENTERs' heal locations, and with nothing at all the way down goes to the last heal location itself (always real).
- Quick travel: START > GARDEN (start_menu.c, after OPTION, once the Garden was found, not inside it) and the PC's
  MOéMON GARDEN row call MP_Garden_QuickTravel; GO TO FRIEND to a friend in the Garden too (mp_linkx.c). Refused
  with a message (shown once the field is free): not before FLAG_SYS_POKEMON_GET, not in the SAFARI ZONE, BATTLE
  PYRAMID / PIKE, TRAINER HILL, a co-op battle or riding piggyback; from START, only where Fly would work (towns,
  cities, routes, the sea) and not the dungeon-like outdoor maps (sNoTravelMaps: PETALBURG WOODS, JAGGED PASS,
  MT. CHIMNEY, MT. PYRE, SKY PILLAR, SOUTHERN ISLAND, SAFARI ZONE), or in a CENTER; and only once a CENTER is known.
  You arrive beside the escalator (a fade), and it leads down to the last CENTER.
- One open meadow (no hedge: it read as a fence, and closed on a player left in the extra meadow when friends left).
  Garden Pokémon and decorations stay off the escalator's landing (GARDEN_PAD_*). Safety nets for older saves:
  standing where nobody could (StuckHere: a tree, outside the meadow) warps back to the landing; decorations whose
  place isn't open ground any more go back to the collection (MP_GardenDecor_CheckPlaces, also after growth).
- LITTLEROOT has no map connection to the Garden any more. The map name popup and friends' places say MOéMON GARDEN.
  Tests garden_map, garden_centers, garden_travel, garden_stuck (and the other garden_* at new spots).
- 1.16.1: the Garden's lone trees (and the grove growth mark, sGardenTree) are Rustboro's standalone tree (crown
  1CE/1CF, middle 1D6/1D7, trunk on grass 1E6/1E7), not a forest column's 1DC/1DD bottom half that joins the next tree.
- 1.16.2: the Garden's forest edge. Outside a map the game draws border.bin by map-coordinate parity (top halves
  1D4/1D5 on even rows), so the map is 26 rows (even): the bottom row of crowns (odd) sits over the border's top
  halves, and the corner columns (1DC/1DD on the top and bottom rows, no edge piece) run into it. The west column
  ends above the escalator's landing with 1E4/1E7 (a last tree over open ground, odd row) and starts again below it
  with a crown 1CE/1CF (odd row) and 1D4/1D7, as LITTLEROOT's edges do. The landing is 7 rows (one more wall).

1.17.0 (protocol 45): Garden habitats. A place for every type, and every badge adds one.
- The map is generated by tools/moemon_garden/gen_garden.py (garden_lib.py: layout / tileset loaders, metatile
  pictures, made-up metatiles, the tileset packer), which replaced gen_map.py and gen_tileset.py. 56x40 (even rows,
  as 1.16.2), only the original game's pieces put together the way its maps do:
  - Trees on a 2x2 grid (tops on even rows), joined by the rules LITTLEROOT / ROUTE 101-102 follow: top half 1D4/1D5
    when joined on that side or a tree above, else 1D6/1D7; bottom 1DC/1DD with a tree below, else 1E4/1E5 joined,
    1E6/1E7 at an end; a crown above a tree with none above it: 1CE/1CF on grass, 1C6/1C7 on tall grass, MAUVILLE
    278/279 on a path's bottom edge. Outside the map counts as trees.
  - Sand paths with the 3x3 set 118-12A as ROUTE 117 joins it (an inside corner is plain 121); General's pale grass
    1D0-1E2 and FORTREE's marsh 288-29A the same way; ponds as ROUTE 117's (rim 0B0/0B1/0B2/0B8/0BA, steps 0C2 / 0CC,
    the shore lip 002 below the last row); ROUTE 120's long grass 015 with its south edge (FORTREE 208).
  - Copied whole with their bits: ROUTE 117's flower bed (gray fence, MAUVILLE flowers) and rock outcrop (every cell
    made solid: ROUTE 117's bushes kept people off its top), LAVARIDGE's hot spring (walkable water, its steps kept),
    FALLARBOR's mossy boulders, FORTREE's marsh ponds (puddles) and bushes, ROUTE 117's dark hollow 14B-14D / 113-115,
    ROUTE 101's ledge 0D5 / 087 / 0D6, General's 3x3 puddle set.
  - Changed to fit (garden_lib CUSTOM metatiles, both layers under the sprites: METATILE_LAYER_TYPE_COVERED): cave
    crystals lifted off the cave floor onto grass (their floor's colours dropped), General's boulder in a pond
    0C5 without its water and foam (a gray stone), the outcrop's tip without ROUTE 117's bushes, the hot spring's
    rim with grass where LAVARIDGE's cliff was.
  - Bits of General pieces: what the original maps give each most often; of secondary pieces: what that tileset's
    maps give them (sec_bits).
  - The tileset: every secondary piece of every stage, the escalator's frames at their own ids (0x298/0x299,
    0x2A0-0x2AD); tiles copied (deduplicated) and their colours packed greedily into slots 6-12 (6 used). The tile
    count is written into graphics.h.
- Stages: the base map and one per badge; the GROWTH table (mp_garden_map.h sGardenGrowth, GARDEN_WANT_GROWTH) is
  every cell that changes from one stage to the next, in badge order. mp_garden.c ApplyGrowth stamps the entries
  above sG.growth up to the group's badges (the most among Trainers here) and logs `garden: growth N` per badge;
  live (drawn) when a friend with more badges comes in. Badges: 1 long grass field, 2 marsh, 3 boulder field, 4 dig
  field, 5 more shiny stones, 6 perch grove (two lone trees), 7 second flower bed, 8 stone circle. The storm stone
  (ELECTRIC) stands from the start (GARDEN_STONE_X/Y; MP_Garden_StoneShown).
- Zones (sGardenZones, GARDEN_WANT_ZONES): per TNEED_* the rectangles of its places with the badges that open them
  and what to face there. mp_garden_life.c TypePlace (GA_TYPE) tries FindZone first: a random standable tile in one
  of that need's open zones that the actor can reach and that passes the need's test (T_ByWater for SOAK / COOL,
  T_ByRock for STONE / SHINE (beside a rock, a crystal, a boulder, never a trunk or the ledge), T_Lookout for
  HEIGHT, T_Open for SKY / SPAR, T_Tall (tall or long grass) for FOLIAGE, T_ByStone for STORM); the old searches
  around the actor are the fallback. Pursuits SWIM / SING / COLLECT / DIG look in the SOAK / SUN / SHINE / DIG zones
  first. T_ByTree is "below a trunk" (1E4-1E7), any tree.
- The way there: Step follows a breadth-first count of steps back from the target over open ground (Flood /
  PathStep: in the Garden, no collision, no water, no decoration; cached per target per frame); Pokémon and people
  in the way only make it wait (40 frames, then it does it where it is); with no way at all it walks straight as
  before. A walk lasts up to 420 + 32 frames a tile of distance (walkLimit; it was 420 frames: far places now are).
  Friends' Pokémon still replay their own game's steps.
- Old saves: decorations placed in the old Garden go back to the collection once (MP_GARDEN_HABITATS), their
  places meaning nothing in the new layout. Debug `mp life garden place ACTOR NEED`; actors print their target.
- Friends' Garden Pokémon: turns replay in order with the steps (qDir: a turn entry on the queue after the steps
  before it, QueueTurn / PopStep, one turn a frame). Before, a facing that arrived while the copy was still
  finishing its last step was lost (a turn on arrival raced the step's end: garden_parity failed now and then);
  catching up counts steps only (QueuedSteps).
- 1.17.1: Garden Pokémon and decorations off the screen are hidden (Draw / DrawOne: sp->invisible from the screen
  position with gSpriteCoordOffset): OAM x wraps at 512 and y at 256, so in the 56x40 Garden far ones showed up
  again in the middle and at the top of the view (the old 40x26 one rarely put them that far). StuckHere ignores the
  ledge's tile (MB_JUMP_SOUTH) and only acts after 30 frames standing still (T_NOT_MOVING, no unfinished held
  movement): a jump down the ledge passed over its tile and sent the player back to the landing. DECORATE > PLACE
  ONE carries the decoration (sCarry: Task_CarryNote shows how, with field controls locked; then the decoration
  blinks on the tile ahead, slowly where it can go, quickly where it can't; field_control_avatar.c hands A / B to
  MP_GardenDecor_CarryInput: A puts it down there, B back): before, it was placed on the tile in front, which from
  the GARDEN BOARD is the board. Test garden_decorate.
- 1.18.0: the carrying locked the player for good after putting one down (ProcessPlayerFieldInput returning TRUE
  makes CB1_Overworld lock the field controls for a script that never came). Replaced by the SECRET BASE's
  decorating, as the user asked: decoration.c's MOéMON GARDEN mode (sDecorationContext.isMpGarden). The board's
  script: OpenBoard waits, VAR_RESULT 1 (DECORATE) goes on to `special MP_Garden_ShowDecorationMenu` and ends still
  locked, like the Secret Base PC's; CANCEL runs MoemonGarden_EventScript_DecorateDone (releaseall). The bedroom's
  rules (dolls and cushions only; the Garden's own message), the context's items = sMpGardenItems (the Garden save's
  list: pos[] can't hold a 56x40 map), CanPlaceDecoration -> MP_GardenDecor_CanPlaceAt (open ground, a big doll's
  other tiles clear, nobody, no decoration: ours, friends', the storm stone), PlaceDecoration -> MP_GardenDecor_PlaceAt
  (marks the copy in use), PUT AWAY's cursor -> MP_GardenDecor_OursAt / MP_GardenDecor_PutAway; no Secret Base
  sprites or scripts on the way back. Both end, as the Secret Base's do, with a reload of the map where the player
  stood: MP_GardenLife_KeepOnReload keeps the Garden Pokémon (their sprites come back by themselves), and while the
  player's sprite is the decorating cursor's they're hidden and still (a put-away one loses its sprite at once:
  MP_GardenDecor_Prune). The harness's yesno condition also sees menus' YES / NO (menu_helpers.c MP_MenuYesNoOpen).
  Test garden_decorate (placing, walking after it, the copy in use, PUT AWAY, walking again).
  Tests garden_places (each of the 17 types reaches a place of its own with 0 and 8 badges:
  check_garden_places.py), garden_together (a friend's badges grow your Garden live), the other garden_* at the new
  spots.

## BERRY farm (mp_farm.c, include/mp_farm.h; the map from tools/moemon_garden/gen_garden.py)
The MOéMON GARDEN's farm: two rows of 10 plots south of the main path by the landing (gen_garden.py FARM_ROWS:
soil x 7-16 on rows 23 and 25, the lanes 22 / 24 / 26 kept clear; mp_garden_map.h sGardenFarmRows). Plots open in
order, a row at a time: 4 + 2 per badge (MP_Badges, at most 20). MP_Farm_OnMapLoad (from MP_Garden_OnMapLoad, in
InitMap, before the objects spawn) stamps them framed as ROUTE 104 / 110 / 116 / 119 frame theirs: General's 14B / 14C
(soil, collision 1) / 14D on the row and the lip 113 / 114 / 115 below, round the open plots only (grass 0x001 past
them). Each plot is a BERRY tree object event of the game's own (map.json, generated: local ids 1-20, berry tree ids
100-119 = GARDEN_FARM_TREE_FIRST.., MOVEMENT_TYPE_BERRY_TREE_GROWTH, BerryTreeScript, hidden by FLAG_TEMP_1 + plot while
closed: set in OnMapLoad, so they never spawn); planting, watering, the stages and sprites, yields, regrowth, Emerald's
rules are berry.c's. Ours are the save's berryTrees[100..119] and grow with every other tree on our own clock (clock.c,
MP_ClockShift). When the open count changes while we're there (a host's farm heard, a room left), MP_Farm_FrameUpdate
restamps (drawn), sets the flags, removes or spawns the objects (spawn only in view, as TrySpawnObjectEvents would) and
runs MP_GardenDecor_CheckPlaces; every 30 frames CheckObjects puts a game loaded from a save (objects as saved) right.
Decorations stay off the farm's rows, lips and lanes, open or not (MP_Farm_IsFarmGround in GroundFree / CanPlaceAt).
Online (protocol 48), in a room someone else made (MP_RoomHostId: the MPR_RULES sender, while present), the plots show
the host's farm: berry.c GetBerryTreeInfo asks MP_Farm_Tree, which hands back the mirror for ids 100-119, and
GetBerryTypeByBerryTreeId / GetStageByBerryTreeId / GetBerryCountByBerryTreeId / RemoveBerryTree go through it (they
read the save directly before). BerryTreeTimeUpdate still works on the save: our own farm keeps growing, unseen, and
the save never gets the host's farm. The host (MP_Lobby_IsCreator) sends MPR_FARM_STATE (252: open plots, 7 bytes a
tree packed field by field: berry, stage | stopGrowth << 7, minutes (2), yield, regrowth | watered1-4 << 4, mpCare)
every 10 frames when changed, every 5 s, and at once to someone new. A friend asks before taking anything:
MPR_FARM_ASK (253: kind PLANT / PICK / WATER / TEND / NIBBLE, plot, berry, stage, seq). The BERRY tree script's
specialvar MP_Farm_AskPlant / MP_Farm_AskPick (constants/berry.h MP_FARM_*) answer GO at once on our own farm;
on the host's they return WAIT and the script waits (BerryTree_EventScript_FarmWait: waitstate) for MPR_FARM_ANSWER
(254: seq, ok, plot, berry, count) or 8 s (NO_ANSWER: "The farm's host didn't answer."). The host plants / removes on
its own tree only if the plot is still empty / still has those BERRIES ("Someone else planted a BERRY here just now." /
"Someone else picked these BERRIES just now."); a pick's answer carries the count really handed over, which
ObjectEventInteractionPickBerryTree adds (MP_Farm_PickedCount) and the message shows. A friend checks the BAG's room
first (no room: nothing asked, the game's "BERRIES POCKET is full"). Planted from the BAG (item_use.c removes the BERRY
first): a refusal gives it back (additem). Watering is sent with the stage seen (a late message never waters the next
stage); the change shows here at once and the host's next state settles it.
Garden Pokémon (mp_garden_life.c GA_FARM, ours only; friends' games run theirs on the same farm through the host): by
nature (FarmWork in Choose) a Grass type helps a plant grow (FARM_WORK_TEND: a tenth of the stage off, once a stage:
mpCare & FARM_CARE_TENDED = the stage), a Water type or a warm one (150+) waters dry soil (the stage's watered bit, as
the WAILMER PAIL), a hungry (110+) or mischievous (lively 160+, warm under 110) one nibbles one BERRY (yield - 1, at
least 1 left, once a crop: FARM_CARE_NIBBLED) of a plot ripe past half its time (minutesUntilNextStage <= 2 stages).
mpCare is a byte in struct BerryTree's padding (still 8 bytes: STATIC_ASSERT); BerryTreeGrow clears it when the BERRIES
regrow. One of our Pokémon to a plot; it walks beside it (FindNear), faces it (NOD + water bubble, CHARGE + leaf,
EAT + food) and does it at the end if the plot still needs it (MP_Farm_DoWork; a note or heart bubble). WATCH: interest
42, "is watering the BERRY plants." / "is helping a BERRY plant grow." / "is sneaking a bite of a BERRY!" (a friend's:
"is looking after the BERRY plants.").
Debug `mp farm state|plant PLOT BERRY [STAGE]|grow MINUTES|ripe PLOT`, `mp life garden force ACTOR 20` (GA_FARM: the
work its nature picks). Tests farm_solo, farm_together (NA-JP lag).

## Gen 4 battles (src/battle_gen4.c, include/battle_gen4.h, data/battle_scripts_gen4.inc)
The engine stays Gen 3's; battle_gen4.c adds what Gen 4 changed. State: gGen4Battlers (EMBARGO, HEAL BLOCK, MAGNET RISE,
SLOW START, AQUA RING, ROOST, choice lock, METRONOME count, LAST RESORT slots, arrival / end-turn steps), gGen4Sides
(TAILWIND, LUCKY CHANT, TOXIC SPIKES, STEALTH ROCK, HEALING WISH / LUNAR DANCE) and gGen4Field (GRAVITY, TRICK ROOM,
COPYCAT's last move, the move-end bits). All reset at battle start (MP_Gen4_BattleStart); a switch-in resets the battler
(BATON PASS keeps what Gen 4 passes).
- Physical / special: OPTIONS > BATTLE > MOVE KIND (GEN 3 by type, GEN 4 by move: gMoveCategories); online the host's
  (MPR_RULES byte 4, protocol 49). MP_IsPhysicalMove decides; Counter / Mirror Coat / Hustle follow it.
- Moves 355-467 have effects 214-266. struct BattleMove.effect is a u16 since then (a u8 wrapped 256+ around:
  SHADOW FORCE ran "ATTACK UP"). The scripts use one command, `gen4 MODE, ptr` (0xFE, constants/battle_gen4.h G4_*):
  each mode goes on, jumps to ptr (usually "but it failed"), or moves the script itself (ME FIRST, COPYCAT, POWER HERB).
  MOVE_EFFECT 55 / 56 = CLOSE COMBAT's DEF + SP. DEF drop and HEAD SMASH's 1/2 recoil. SHADOW FORCE vanishes with
  STATUS3_PHANTOM (part of STATUS3_SEMI_INVULNERABLE: nothing hits it) and lifts PROTECT on its second turn.
- Damage: MP_Gen4_MovePower (GYRO BALL, BRINE, PAYBACK, PUNISHMENT...), MP_Gen4_AttackStats, MP_Gen4_FinalDamage
  (LIFE ORB, EXPERT BELT, FILTER, TINTED LENS...), MP_Gen4_Stab (ADAPTABILITY), MP_Gen4_MoveType (JUDGMENT, NORMALIZE,
  NATURAL GIFT), MP_Gen4_TargetAbility (MOLD BREAKER), crit stages and SNIPER, accuracy (NO GUARD, GRAVITY, ZOOM LENS...),
  MP_Gen4_OrderKey (TRICK ROOM, TAILWIND, CHOICE SCARF, UNBURDEN, QUICK FEET, STALL, LAGGING TAIL, SLOW START).
- Arrival (Cmd_switchineffects, before SPIKES, one effect per pass): HEALING WISH / LUNAR DANCE (the status and PP go to
  the games by G4_ARRIVE_SYNC, one controller message at a time), STEALTH ROCK (1/8 x ROCK effectiveness), TOXIC SPIKES
  (grounded; a POISON type takes them away). Arrival abilities (ABILITYEFFECT_ON_SWITCHIN -> MP_Gen4_SwitchInAbility):
  DOWNLOAD, ANTICIPATION, FOREWARN, FRISK, SNOW WARNING (B_WEATHER_HAIL_PERMANENT), MOLD BREAKER, SLOW START.
- Before a move: GRAVITY and HEAL BLOCK stop the moves they ban (MP_Gen4_MoveBanned in HandleAction_UseMove).
  POWER HERB: BattleScriptFirstChargingTurn ends with G4_CHARGE_HERB; the move's script runs again and takes its
  second-turn path (STATUS2_MULTIPLETURNS is already set).
- Move end (MOVEEND_KINGSROCK_SHELLBELL -> MP_Gen4_MoveEnd, once a move each): FOCUS SASH used up, ANGER POINT,
  AFTERMATH, LIFE ORB recoil. FOCUS SASH holds in the four FOCUS BAND spots (MP_Gen4_FocusSash).
- End of turn: ENDTURN_GEN4 per battler (AQUA RING, POISON HEAL, DRY SKIN / SOLAR POWER / ICE BODY, HYDRATION, BLACK
  SLUDGE, BAD DREAMS, TOXIC / FLAME ORB, STICKY BARB, the EMBARGO / HEAL BLOCK / MAGNET RISE / SLOW START counters) and
  ENDTURN_GEN4_FIELD (GRAVITY, TRICK ROOM, TAILWIND, LUCKY CHANT). Messages come from gGen4TurnStringIds via
  cMULTISTRING_CHOOSER. MAGIC GUARD skips poison, burn, LEECH SEED, NIGHTMARE, CURSE, recoil and the Gen 4 hurts.
- Also: SIMPLE (ChangeStatBuffs), SKILL LINK, BIG ROOT, LIGHT CLAY, the weather rocks, CHOICE SCARF / SPECS lock
  (MP_IS_CHOICE_ITEM where CHOICE BAND was), UNBURDEN (Cmd_removeitem), MOTOR DRIVE and DRY SKIN's water absorb.
- Strings: STRINGID_G4_* from 420 (tools/moemon_gen4/gen_battle_strings.py).
- Gen 4 BERRIES (items 474-493, berry numbers 59-78 after the e-Reader ones: IS_GEN4_BERRY, FIRST_GEN4_BERRY_TYPE in
  ITEM_TO_BERRY / BERRY_TO_ITEM; tools/moemon_gen4/gen_berries.py writes src/data/berries_gen4.h, whose macros the
  berry-number tables include). Kai's own CHILAN BERRY (e-Reader, 381) only gained the NORMAL resist. Battle: the
  type-resist BERRIES halve the hit (MP_Gen4_FinalDamage) and are eaten when the move ends with "The X weakened the
  damage", JABOCA / ROWAP hurt a physical / special attacker by 1/8, MICLE gives the next move x1.2 accuracy,
  CUSTAP moves first at 1/4 HP (MP_Gen4_OrderKey, eaten in MP_Gen4_BeforeMove). Trees: a vanilla tree of the berry's
  color. They have no place to be found yet (debug `mp additem`); the other regions will sell or grow them.
- Followers: the default (HGSS-style) sprites of 387-493 come from Moemon Quetzal's overworld sprites
  (tools/moemon_gen4/gen_followers.py QUETZAL_ROM: appended to followers.bin, "sheet": "quetzal" in index.json);
  the PMD ones from the PMD Collab (tools/moemon_pmd/import.py --append 387-493).
- Animations: 47 Gen 4 moves have expansion's (tools/moemon_gen4/gen_anims.py EXPANSION_DIR: only scripts whose
  templates, tasks, tags, sounds and commands Kai has; their shared routines copied with a G4_ prefix; a
  loadspritegfx added for each template's tag, since expansion loads them by itself; invert_screen_color's mask
  turned into Kai's three flags). SHADOW FORCE's is hand-written. The other 65 still borrow a Gen 3 animation.
- STEADFAST (CANCELER_FLINCH -> BattleScript_G4Steadfast), LEAF GUARD (SetMoveEffect: no status in sunshine).
- Not yet: STORM DRAIN's redirect (doubles), STICKY BARB passing on contact, and animations of their own for the 65
  moves that borrow.
Debug `mp g4side SIDE ROCK TSPIKES WISH` lays hazards (0 = the player's side), `mp setmove SLOT IDX MOVE`, `mp hold SLOT ITEM`,
`mp foehold ITEM` (in a battle: the first foe holds ITEM).
Watering shows the water on the soil (FLDEFF_RIPPLE on the plot every 32 frames, mp_garden_life.c DrawDoing); a
watering or tending that took ends with FLDEFF_SPARKLE on the plant.

## What Garden Pokémon do shows (mp_garden_life.c DrawDoing)
Every activity has to be seen, not imagined (the user's rule). Poses LIFE_POSE_SWIM / CLIMB / DIG (mp_life_field.h;
MP_LifePose_Base: NONE / NONE / SHAKE for the old sprites, mp_pmd.c: WALK paddling / WALK facing up / EAT):
- SWIM (TypePlace SOAK, the SWIM pursuit, the rare PADDLE's leader, and its follower halfway): on arrival EnterWater
  steps it onto the water beside it (the tile it faces first; nobody there), keeping the shore tile; at the end
  LeaveWater steps back (the shore, or any ground beside; no room: 30 frames more in the water). An activity cut
  short (act NONE while inWater) gets out first. In the water Actor.sink = a quarter of its height + 2, a dive right
  under every 300 frames (visT 200-249: height + 4, going down 3 a frame), FLDEFF_RIPPLE every 48 frames and at the
  dive's start and end. Friends' Pokémon: inWater = their tile is water (their game moved them there).
- CLIMB (the CLIMB pursuit, bands 1-2): Actor.lift up to 20 (a pixel every 2 frames), half of it toward the tree it
  faces, all of it up, drawn at OAM priority 1 (in front of the tree's top layer, which hid it).
- DIG (TypePlace DIG, the DIG pursuit): sink 3/5 of its height, FLDEFF_DUST every 24 frames.
The sink is drawn with sprite.h mpClipOn / mpClipY: nothing of the sprite's OAM entries from that screen line down
(the feet line: a PMD picture's ground point, an old sprite's bottom). AddSpriteToOamBuffer notes the clip for the
entries it wrote (mp_bigsprite.c MP_BigSprite_NoteClip; the side list is swapped in by MP_BigSprite_CommitOam with
the big sprites'), gba_easy_draw.c DrawSprites skips the lines. Any sprite can use it.
Garden Pokémon also get followers' ground effects (mp_followfx.c slots MP_FOLLOWFX_GARDEN + actor, 24 of them: grass,
sand, puddles, reflections; none while sunk, lifted or in the water). WATCH says "is swimming in the pond." / "is up
in a tree!" / "is digging in the dirt." (MP_GardenLife_Doing) except for pursuits and rare moments, which keep
their own lines (the SWIM pursuit: "is swimming laps in the pond."). Logs "garden: N swims in the pond at", "out of
the pond", "climbs a tree at", "digs at"; `mp life garden actors` prints sink / up / water; `mp life garden pursuit
ACTOR LEVEL [P]` picks the pursuit. Test garden_doing.

## 1.30.0: friends' arrows, items, battles, fixes
- WHERE IS EVERYONE (mp_compass.c, rewritten): drawn over the frame by MP_Compass_Composite (VDraw), no sprites or
  palettes. A world grid of Hoenn's outdoor maps (BuildWorld: breadth first over the map connections from Littleroot,
  each map's (0, 0) in world tiles, the first one found kept); an indoor map resolves to its door out (WorldPos: the
  fewest warps to a placed map, that warp's destination tile; cached). The same / a connected map still uses
  MP_GetRemoteMapPos; nowhere on the grid (underwater, islands) falls back to the Town Map areas. Arrows at the exact
  angle (a triangle by signed edge distances, soft outline), the label (small font, name + Manhattan steps) beside
  it on the inner side; a door in view = no arrow (its friend tag shows). Pings (MP_Compass_PointAt) are the same
  arrows, smaller, blinking, inset. Log "compass: player N at dx,dy (S steps)". Test compass.
- Town Map heads (region_map.c, mp_avatar.c MP_Avatar_HeadIcon): the look's standing front frame, the top 16x16 of
  what's drawn, centered, outlined (an unused palette index) in the player's color (MP_Compass_PlayerColor), white
  for yours; Brendan's / May's head only if it can't be built.
- RARE CANDY by the handful (party_menu.c sMpCandy, ItemUseCB_RareCandy): a count window (sMpCandyCountWindowTemplate)
  up to the candies held; Task_MpCandyNext applies one candy per level, a level that teaches a move shows its line and
  goes through the usual move tasks (PartyMenuTryEvolution comes back to Task_MpCandyNext while active), then one
  stats window from the first level to the last and evolution. Unused candies never leave the BAG ("N RARE CANDIES
  went back in the BAG."). Test candy_many.
- Smart targeting (mp_smartcursor.c MP_SmartItemSlot): status cures (item effect byte 3) and revives (byte 4
  ITEM4_REVIVE); in battle the battler choosing (gBattlerInMenuId), then other actives, then the rest; faints noted by
  MP_NoteFaint (Cmd_tryfaintmon, field poison, `mp hp SLOT 0`). Log "smart cursor: item I -> slot S". Test smart_cursor.
- PP beside moves (ShowMoveSelectWindow, the window 14 tiles wide). Test pp_shown. Held HMs back to the BAG on
  SetPlacedMonData into a box (test hm_deposit).
- Co-op levels: MPR_COOP_RESOLVE boxes carry the Pokemon's moves and PP (25 bytes): the moves learned without
  forgetting one (state 14) reach the owner's own copy in the battle (they were only in the master's). Tests
  coop_learn_fit, coop_learn_use, tri_learn_use, double_learn (`mp bmons`).
- Followers ride in their ball on a bike (mp_follower.c BikeBall: the recall as their owner gets on, the toss and
  entrance as they get off; friends' too, from their avatarMode). Test bike_follower.
- Fixes: the card screens tick the fanfare and finish it on close (sound.c MP_Sound_TickFanfare / EndFanfare: a
  CARD COUNTER prize left the BGM paused and a door's fade waiting for ever; test_ui.sh fanfare); contests get a
  stand-in DisableStruct for FURY CUTTER / ROLLOUT (battle_anim.c; test contest_furycutter); the Safari Zone's back
  picture is the look's (battle_controller_safari.c; test safari_look); a friend's DEOXYS shows this game's form in
  co-op and PvP (ShouldIgnoreDeoxysForm, BattleLoadOpponentMonSpriteGfx; test coop_deoxys); map people whose look is
  a variable (0-B) never take the player's own sprite (event_data.c VarGetObjectEventGraphicsId: a variable at 0
  made a copy of the player that took their palette), and the Lilycove Lady's POKeMON always has a POKeMON's look.

## The FRIEND FINDER (1.31.1)
- mp_compass.c over WHERE IS EVERYONE: hidden until INPUT_ACTION_FRIEND_FINDER (right stick click in gamepad.c's
  overworld context, G in sdl2.c) calls MP_Compass_Toggle (SE_PC_ON / SE_PC_OFF, log "friend finder: shown /
  hidden", saved at once: ini friend_finder_shown). OPTIONS > CO-OP > FRIEND FINDER = gMpConfig.finderStyle
  MP_FINDER_BOTH / ARROWS / RADAR (ini friend_finder = both / arrows / radar; `mp finder N`).
- sFade (0-16, 2 a frame) fades the whole finder in and out, also around scripts; sWalk (up to WALK_DIM) takes it
  down while tileTransitionState moves and for 20 frames after. Arrows: scale 11, alpha QUIET_ALPHA, still; a
  friend who goes away (off screen and NEAR_STEPS = 15 or more steps; m->away turning on) or the toggle gives
  FLASH_TIME frames at full size, alpha and bob. Pings (sPings) ignore the toggle, the fade and the dimming.
- The radar: RADAR_R 20 at the top right, a dot per friend with an offset (m->dot, also near or on screen), at
  (R-4) * d / (d + 24) from you (d in tiles), at the rim when only the area is known (m->exact off). EdgePoint only
  runs for away friends (0, 0 divided by zero). Test compass: a_hidden, a_pc_door_flash, a_radar, a_arrows,
  a_walking, a_hidden_again.

## The GAME CENTER and full-color map pictures (1.32.0)
- mp_mappic.c: pictures pinned to maps, drawn by the renderer past the GBA's tiles and palettes. gba_easy_draw.c calls
  gMpMapPicLine(line, layers) after the BG lines render (mode 0); MapPicLine puts the picture in BG3 and clears BG1/BG2
  where it's drawn (sprites on top), and its "over" picture in BG1 (over the sprites). A screen pixel's map pixel:
  (pos - 7) * 16 + ((x + BG3HOFS - tileOffset * 8) & 255) (GetFieldCameraTileOffset, field_camera.c). A room picture
  fills the rest of the screen (fill: black, the rooftop's sky); a picture on a connected map shows across the edge
  (FindShown: the connections). Fades: per frame, per channel c -> a + b * c from PLTT against gPlttBufferUnfaded
  (BG palettes 0-12). MP_MapPic_Update runs each overworld frame (OverworldBasic).
- tools/moemon_gamecenter/gen_gamecenter.py: graphics/moemon/gamecenter/*.png (the user's pictures, docs/user_images
  38-42) to RGB555 .bin (bit 15 drawn) and *_over.bin (furniture rising into the walkable cell north of it, scanned
  up from that cell's bottom until its floor colors; OVER rects for the clerks' rows; NO_OVER), the floors' layouts
  from the FLOORS grids on Building + Shop ('.' floor 0x001, '#' blocked, 'W' exit mat 0x006, 'S' stairs 0x250 (a
  non-animated door: arriving, Task_ExitNonAnimDoor steps the player off the way MP_MapPic_ArrivalDir says, sideways
  for the stairs and left out of the rooftop door, not down through the rail), 'C' counter 0x232).
- Maps RustboroCity_GameCenter_1F/2F/3F/Rooftop (gMapGroup_IndoorRustboro 17-20, appended). The tower in RUSTBORO at
  pixel (407, -47), doors (28, 7) / (32, 7) = Rustboro warps 12 / 13 on metatile 0x35E (a copy of the plaza's 0x2BB
  with MB_NON_ANIMATED_DOOR, appended to the Rustboro tileset); the trees and fence around it reworked (grass, plaza
  edges). Admission VAR_GAME_CENTER_PAID (0x404E): set by the receptionist (500), cleared arriving on the doormats
  (1F on-transition), coord events on 1F row 4 push back while 0; the elevator (MULTI_GAME_CENTER_FLOORS) too.
- 2F CARD SHOP: Tcg_GameCenterShop -> tcg_ui.c UI_GCSHOP (SINGLES: the binder in GC_BINDER, Tcg_ShopPrice 300 / 800 /
  4000 by rarity, holos never; DECKS: tcg_structure_decks.h from gen_structure_decks.py, the 1999 Base Set theme decks
  by their Base Set numbers, GC_DECK_PRICE 15000, into the first empty deck slot). The CARD CLUB's CP pick is commons
  and uncommons now (Tcg_PointCost). The table's players: Tcg_TalkChallenge (waitstate; FinishTalk resumes the
  script); on 2F townsfolk never decline (InGameCenterCardShop). The second seller only says he's unpacking.
- 3F: flavor on every console, TV and cabinet; the COIN counter sells 50 COINS for 1000. Rooftop: flavor people, the
  Lilycove rooftop's vending machine script.
- MOENAV map: "GAME CENTER" is a landmark of RUSTBORO's two cells (landmark.c Landmarks_RustboroCity), printed under
  the city's name when the cursor is on it as the routes' landmarks are; the city map moves down by its lines
  (pokenav_region_map.c sCityMapRowsDown). No icon on any region map.
- Pictures and the scroll: MapPicLine's scroll offset against the BG tile offset is signed (a step moves the tile
  offset a whole tile at once; wrapping at 256 drew the picture's far side down the screen's left edge for a step).
- Tests gc_look (pictures, clerks behind counters, the Town Map), gc_visit (gate, admission, stairs, shop deck and
  single, a duel asked by talking, elevator, rooftop, exit). Debug: mp face DIR, mp textspeed N.
- Achievements for JOHTO and KANTO (1.61.3, mp_achieve.c): their own tabs (C_JOHTO, C_KANTO) with the first
  POKéMON, each badge, all eight, the CHAMPION (AK_CLEARED: MP_Region_Cleared), the legendary beasts / birds, LUGIA,
  HO-OH, CELEBI, MEWTWO and MEW (the static encounters' "done" flags: caught or beaten), and in JOURNEY "WORLD
  TRAVELER" (AK_STARTED: all three regions visited) and "TRIPLE CROWN" (CHAMPION of all three). Quetzal's flags are
  numbers here (0x11B2...): they live in the region side file and FlagGet reads them in any region. Test ach_regions.
- Every card in every region (1.61.3), by HOENN's rules (the user: don't change how a card is had): POKeMON promo
  cards come from beating special trainers, so JOHTO and KANTO have theirs (tcg_field.c sQzSpecials): each stands in
  for one of HOENN's slots - its deck, its promo, its "beaten" / "promo given" bits (a promo is given once, in
  whichever region it's won first) - with its own name, lines, record key (0xFE000000 | row) and requirement (its
  region's badge flag 0x11B2+ / 0x2100+, an ELITE FOUR win, MP_Region_Cleared for LANCE). Paired by role first, so
  HOENN's rules read the same (a region's eight leaders fill the eight leader slots: "beat all eight GYM LEADERS" means
  its own; ELITE FOUR for ELITE FOUR, CHAMPION, rival), then by type within the role (FALKNER - WINONA's birds,
  JASMINE - WATTSON's MAGNEMITE, PRYCE - JUAN's water, KOGA - SIDNEY's GENGAR...). KANTO's BLUE is rival and CHAMPION
  in one sprite: the rival's slot (WALLACE's has no promo). RED / PROF. OAK stand in for STEVEN, PROF. ELM / BILL for
  WALLY. Tcg_LookGfx leaves these sprites as they are, so Yu-Gi-Oh! and Triple Triad don't take them for look-alike
  townsfolk. The GAME CENTER sells no promo and no 4- or 5-star Triple Triad card. Test cards_region_specials (the
  log's "challenge: NAME, special N, promo P"); gc_cards_everywhere; the card guide lists them (gen_guide.py reads
  sQzSpecials). Yu-Gi-Oh! needed nothing (every card is in a booster, a shop or a deck).
- JOHTO's and KANTO's GAME CENTER (1.61.3): HOENN's 2F and 3F, no 1F and no ROOFTOP (the user's rule: HOENN's tower
  keeps its four floors; a region without a tower of its own gets an attendant and 2F / 3F only). The attendants
  stand in GOLDENROD's and CELADON's GAME CORNERS at (12, 2) (map.json objects added after the import: put them back
  if import.py runs again; CELADON's stands clear of the row along the wall to the basement stairs at (15, 2)) with 2F's elevator doors pinned on the wall behind them (passage.png, cut from 2f.png by
  gen_gamecenter.py PASSAGE; sPics). EventScript_GameCenterGuide sets VAR_GAME_CENTER_PAID and warps to 2F's stairs.
  The floors are shared maps (mp_region.c MP_Region_IsSharedMap: with the MOéMON GARDEN): MP_Region_Current there is
  the region the player came from (no trip, no PC swap), MP_Region_NoteWarp (overworld.c ApplyCurrentWarp) keeps
  where they stepped in (RegionState.origin*, in the region sidecar), and MP_Region_SharedExit (SetupWarp) sends a
  warp out of a shared map, or 2F's stairs down to 1F, back there. Outside HOENN the elevator asks only for the other
  floor (MP_Region_GameCenterOtherFloor) and 3F's stairs up say the ROOFTOP is closed (MP_Region_WarpClosed in
  TryStartWarpEventScript). Tests gc_johto, gc_kanto, garden_johto.

## The GAME CENTER's arcade cabinets (1.62.0)

The five back-to-back pairs in the middle of the GAME CENTER 3F (rows 9-13 since 1.63.13, 8-12 before, bg events at x 3 facing east = the west
seat, 1P, and x 4 facing west = the east seat, 2P) are VS cabinets, one game each (data/scripts/vs_cabinet.inc,
mp_fight.c CABINET_*): 9 SUPER STREET FIGHTER II X, 10 VAMPIRE SAVIOR, 11 CYBERBOTS, 12 the MUGEN cabinet ("A weird
bootleg", moved here from MAUVILLE's GAME CORNER, whose (7,9)/(8,9) are slot machines again), 13 STREET FIGHTER ALPHA
3. Each cabinet names its game in a message first. The two Gamer NPCs stand beside the row, out of the chairs.

- The CAPCOM games are CPS-2 boards: arcade/cps2recomp (tmcleroy's cps2recomp 1.2.0, GPL-3.0: machine, video, QSound
  and Z80 sound, runtime; the 68000 always interpreted, nothing of the games translated or kept) through the C bridge
  arcade/arcade_cps2.cpp / include/arcade.h (Arcade_*). Built by the Makefile's ARCADE_* rule (C++20, -iquote so the
  game's include/strings.h doesn't shadow the system one). Credits: dist_extras/ARCADE_CREDITS.txt.
- **ROM sets are the player's**: never in the repository or the downloads (the user declined shipping them through the
  updater; nothing can). The bridge reads `<set>.zip` with its parent's zip beside it from the "arcade" folder next to
  the exe (Updater_ExeFile("arcade"); tests: MOEMON_ARCADE_DIR), files found by CRC (kGames: MAME's names and CRCs:
  vsavj + vsav, cybots, ssf2xj + ssf2t (graphics: three banks of four, 2 MB then 1 MB files), sfa3). Arcade_Check says
  why a set doesn't load; Arcade_HasSet is the same remembered until the zips' sizes / times change. The release ships
  an empty arcade folder with a note. The machine keeps a reference to its RomSet: the bridge owns it as long as the
  machine (a stack RomSet crashed on the first frame). Picture() is 0x00BBGGRR.
- include/fight_engine.h: mp_fight.c and fight_platform.c call FightEngine_*, which answer from the MUGEN engine or,
  for gFightKind >= FIGHT_KIND_ARCADE, from src/platform/arcade_fight.c (ArcFight_*: the board with the MUGEN engine's
  calls). So the CRT on / off, the 480x320 picture through display.c, the sound in place of the game's, spectating,
  1P play, online VS with rollback (a save state kept per frame once the 300-frame boot is over: until then frames run
  on known buttons only, so the input delay settles) and desync recovery (the save state as the "globals" region in 4
  KB pages, the cabinet's START handling in MfStateInfo.host) are all the MUGEN cabinet's code.
- The picture is shown 4:3 (384x224 to 427x320, bilinear, black sides). The board's 24 kHz sound is stretched over
  each game frame's samples (frame-locked: no drift). Buttons: X Y Z = LP MP HP, A B C = LK MK HK. (1.64.0, the user: on every
  arcade board) SELECT (fight button COIN, MF_BTN_COIN: Backslash / Back) puts in a coin from the COIN CASE (mp_fight.c
  LocalButtons takes it once a press, the bit on that frame only; NO COINS on screen when there are none; the board
  sees ARCADE_COIN 5 frames, arcade_fight.c); START is the board's START while held; held 120 frames leaves
  (MF_RESULT_CANCELLED, no result message); the arcade pack core is 0xA2C1DE00 + game since (older builds' differ); online the leave counts 12 frames later, past any guessed buttons (it rolls back with the state).
- Seats and online: the protocol's cabinet byte is the CABINET_* id (0 was MAUVILLE's), so two cabinets never mix. The
  pack check: a board's MfPack core is 0xA2C0DE00 + game when the set loads, 0 otherwise, so a friend without it gets
  "NAME doesn't have this game's ROM set" (FIGHT_RESULT_PACKS).
- SPECTATE (mp_spectate.c): frames carry the arcade game on the sender's screen + 1 in FRAMEF bits 3-5
  (MP_Fight_ArcadeShown). A viewer without that set (Arcade_HasSet) doesn't apply them: the card shows CONNECTING...
  until the game is off that screen, then asks for a whole picture (the user's rule).
- Input lag (1.62.3, the user: "moves come out late", controller, alone and online): the board answers on the next
  frame (`mp arcadelag GAME AT BUTTONS`), costs 2-3 ms a frame and replays a loaded state exactly (`mp arcadedet GAME
  AT`), so the lag was the PC's: with vsync a Direct3D driver queues up to ~3 frames. display.c Display_Present reads
  one pixel after presenting while Fight_LowLatency() (a fight is the picture; accelerated renderer, vsync on): the
  "hard GPU sync" emulators use. Online, mp_fight.c's input delay ignored the first 120 frames' round trips (the
  board's ROM load looked like a 9-frame ping and locked the delay at 3). Game over / a VS win don't end the
  session: holding START does (the user prefers it).
- Tests: `mp arcade GAME FRAMES` (harness: opens a board, runs it, prints sound, lit pixels and a RAM hash, then its
  frame / save / load times); the fight_*
  scenarios now sit at row 12 (the MUGEN cabinet). The CAPCOM games can only be tested with the sets (scratch only).

## The Astro City cabinets: PUZZLE BOBBLE and TETRIS THE GRAND MASTER 2 PLUS (1.64.0)
- The 3F's top right wall (bg events (10,5), (11,5), (12,5) facing north): (10,5) CABINET_PBOBBLE (6), (12,5)
  CABINET_TGM2 (7); the middle one keeps its sign (the ARCADE FAN stands in front of it). One seat each:
  data/scripts/vs_cabinet.inc EventScript_AstroCabinet (the game's name, then "Play?": the CPU path, MP_Fight_StartCpu;
  a friend sitting there is Taken / InUse as at the VS cabinets).
- The bridge (arcade/arcade_cps2.cpp) has a Board interface: Cps2Board, TaitoBBoard, Ps5Board; Arcade_PictureSize gives
  each picture (384x224, 320x224, 320x240) and arcade_fight.c scales it to the 427x320 4:3 (tables rebuilt per size).
  Non-CPS-2 sets are lists of RomFiles by CRC read with cps2recomp's ReadZipFiles (romset.cpp, also a list-only check).
- arcade/taitob: PUZZLE BOBBLE (MAME "pbobble", the Japanese set): cps2recomp's 68000 (12 MHz) and Z80 (4 MHz, an NMI
  input added for the TC0140SYT, saved only on boards that set hasNmi), the TC0180VCU (bg / fg 16x16 tilemaps with
  scroll blocks, 8x8 text, sprites drawn into a frame buffer at vblank, big / zoomed sprites), TC0640FIO inputs, a
  93C46 (cps2recomp's Eeprom), the YM2610B (ymfm, OPN_FIDELITY_MIN: 55.5 kHz; timers counted in YM clocks). 256 lines
  a frame; IRQ 3 at vblank, 5 eight lines on (held until acknowledged). ~2 ms a frame.
- arcade/psikyosh: TGM2 PLUS (tgm2p's program and EEPROM, the rest from tgm2): sh2.cpp an SH-2 interpreter (the
  SH7604's divide unit; on-chip RAM; autovectored IRL), ps5.cpp the PS5V2 (the PS6406B's 4 background layers with
  per-line effects, zoomed sprites with alpha and priorities, the line fill / blend layers; the YMF278B from ymfm at
  37.3 kHz, x4; a 93C56 x8 from the set's .nv). 262 lines at 61.68 Hz; IRL 4 at vblank (cleared by irqctrl), 12 the
  YMF278B. ~4 ms a frame.
- arcade/ymfm: ymfm vendored (BSD-3), credited in dist_extras/ARCADE_CREDITS.txt with the boards.
- Controls on every arcade board (the user): SELECT (fight button COIN) puts in a coin from the COIN CASE, START is
  START, holding START leaves (see "The GAME CENTER's arcade cabinets").
- Tests: gc_astro_noset (no set: the cabinet names pbobble.zip); with the sets (scratch only, never committed):
  `mp arcade 4|5 FRAMES FILE.bmp` and the cabinets played with `fpress COIN` / `fpress START`.

## The VS cabinet: MUGEN fights (1.31.0, 1.33.0)
Decisions and the as-built record: docs/FIGHT_DECISIONS.md. Where things are:
- `fight/`: the engine (mugen-unleashed, a C rebuild of MUGEN 1.1b1) with `compat/` (SDL 1.2 / SDL_mixer on
  the game's side, math, heap redirects), `host/` (mf_host.c: the engine thread and coroutine, sessions,
  frames, the 4:3 screens' sides, the state pages for desync recovery; mf_rollback.c; mf_mem.c: the heap
  region at a fixed address; mf_fit.c: the HUD fitting; mf_pack.c: the fight files' hashes) and the
  third-party code. API: include/mf_engine.h. Hooks in engine files are marked `Moemon Fight`.
- `src/platform/fight_platform.c`: the picture (shown by display.c as the game picture at 480x320: the game's
  scaling modes and filters; 1.50.0), buttons and their bindings (saved by gamepad.c in
  moemon_controls.ini), the sound mix, the overlay (countdown, signal icon) and the CRT.
- `src/mp/mp_fight.c`: the cabinet (seats, bubbles, the specials in data/scripts/vs_cabinet.inc), the
  challenge (relay 25-31, protocol 57: the pack summary and the answering player's cabinet rules), the
  netcode (button packets over UDP or the relay, rollback, a hash every 30 frames, desync recovery), the
  results (wins / losses: `fightwin` / `fightloss` / `fightcpu` / `fightcpuloss` counters, achievements,
  the TRAINER CARD's VS FIGHTS line).
- Engine globals that are fight state go into one section (the Makefile renames the engine objects' data
  sections); anything allocated by the engine thread lands in the heap region. The BGM thread's files
  (`bgm*.c`) are `MF_SYSTEM_HEAP`: they use the C library's heap and aren't state.
- Desync recovery merges word by word: a word that is a pointer into this PC's own memory (outside the
  region) stays, so code and C-heap pointers survive; the globals only cross between the same build.
- Tests: tools/test/README.md (`fight_*`), and tools/fight/build_linux.sh's self test (`step` waits for a
  loading engine; `WIN=1` builds it for Wine, `SAN=1` with AddressSanitizer).
- Sound (1.50.0): the shipped sounds are GBA sound (8-bit mono 13379 Hz clips, 13379 Hz Ogg songs) by
  tools/fight/gba_audio.py; a stage's song is kept 3 dB under the fighters' voices by the mixer
  (MfMix_MusicGain, levels from mf_bgm.c MfBgm_Measure and matchload.c Ml_VoiceLevel): FIGHT_DECISIONS
  "GBA sound, and music under the voices".
- Pixels (1.50.0): scaled, rotated and parallax sprites are area-resampled (fight/compat/mf_softscale.c, hooked
  in softrender.c / softblend.c / bg.c; MOEMON_FIGHT_NEAREST=1 for MUGEN's nearest), and the picture goes
  through display.c's own path (srcW x srcH 480x320): FIGHT_DECISIONS "Pixels". Tests fight_display,
  tools/fight/test_softscale.c.
- Character audit and balance audit (1.51.0): tools/fight/check_chars.py (static), tools/fight/audit_chars.sh (every
  pairing CPU against CPU plus a rollback check, via mf_selftest's `audit`; hooks MOEMON_FIGHT_PICK, MOEMON_FIGHT_WATCH,
  MOEMON_FIGHT_WARN), tools/fight/balance_audit.py (docs/FIGHT_BALANCE.md; baseline tools/fight/balance_baseline.json),
  all reading the pack through tools/fight/mugen_files.py. Patterns found: docs/FIGHT_AUDIT.md.
- Asset ingestion (1.52.0): tools/fight/ingest.py (Makefile fight-ingest runs it when mugen/ changed; record
  mugen/processed_assets.json, log mugen/ingestion_log.txt, index processed_assets.idx for the game's start check
  Fight_CheckIngestion); FIGHT_DECISIONS "Asset ingestion"; test tools/fight/test_ingest.sh.
- `MOEMON_FIGHT_SEED=N` (tests) fixes an online fight's seed, so its picks are the same every run
  (fight_online_lag pins one: with seed 1998331917, a Ryu mirror, the round can run past the test's wait, 1.49.3 too).

## Yu-Gi-Oh! card duels (src/ygo/, include/ygo/)

The CARD CASE's second side. Decisions (the user's 30 answers and the choices made) are in docs/YGO_DECISIONS.md,
the work left in docs/YGO_HANDOFF.md.

- Data: tools/ygo/import_sdd.py reads Stairway to the Destined Duel's card list, Forbidden/Limited list and pictures
  from the player's ROM (never committed) into tools/ygo/sdd.json and graphics/ygo/sdd_art.bin; build_catalog.py +
  gen_catalog.py add the English sets to the end of 2003 and write src/ygo/ygo_catalog.c, include/ygo/card_ids.h and
  src/ygo/ygo_fusions.c. fetch_art.py + build_printed.py: graphics/ygo/printed.bin (160x233 JPEGs, then the real
  back; `--keep-cards` rebuilds only the back).
- Engine: EDOPro's since 1.48.0 (see "Yu-Gi-Oh! on EDOPro" below; the game's own engine, ygo_duel.c and the
  ygo_fx_*.c effects, is in the history before that). One YgoQuery at a time, answered with a YgoAnswer; the whole duel
  follows from the seed and the answers (YgoDuel_Hash), so online only has to exchange answers.
- The table (ygo_board.c): plays the engine's events one by one, then asks. A chance to chain while a phase changes
  (YgoDuel_QuietChance: no chain, summon, attack or Damage Step) is passed for the player unless L is held; effects
  made for such a moment carry YF_PHASE and are still asked. This is the screen's choice, never the engine's.
- Screens (ygo_ui.c) share the Pokemon case's look (src/tcg/tcg_ui_kit.h); tcg_ui.c hands Step / Draw / IsActive to
  them while the YU-GI-OH! side is open. CARD ART and CARD BACKS (gMpConfig) apply to both games.
- World (ygo_field.c): who plays which game by trainer class / townsfolk sprite; three in five bring a deck from the
  GBA games' opponents by badge tier (GameDeck), the rest themed decks; special duelists with signature cards; tcg_field.c's Task_CardChallenge asks "MOéMON CARDS or YU-GI-OH!" for the CARD CLUB,
  the rival, WALLY and STEVEN. Both CARD CLUB NPCs stand in OLDALE's and MAUVILLE's POKéMON MARTS and LILYCOVE's
  DEPARTMENT STORE (data/scripts/ygo_club.inc, card_club.inc).
- Friends (1.36.0): src/ygo/ygo_net.c (include/ygo/net.h, struct YgoNet: the chain link's struct is YgoLink) on the
  card games' relay extension 255 (TCG_LINK_VERSION 6, message types 8-13; tcg_integration.c routes them). The
  invite / accept carry the decks (main + Fusion), then only answers go over, each with the duel's hash before and
  after (YgoNet_Hash: YgoDuel_Hash plus the answers inside the current step) and an ACK before the next; a
  concession crossing an answer rolls the answer back (as tcg_link.c). Who goes first comes from the session. The
  asking is tcg_online.c's with request kinds TCG_ASK_YGO_DUEL / TRADE (2-3); CO-OP > FRIENDS' CARD DUEL / TRADE pick
  the game with LEFT / RIGHT (mp_linkx.c), the CARD CASE button uses the case's last side. ygo_ui.c: Y_WAIT,
  Y_TRADE, the board at seat 1 for the friend who accepted, FriendRewards. Tests tools/ygo/test_net.c (two engines
  through a queue), scenarios ygo_online, ygo_online_nodeck, ygo_trade.
- No Yu-Gi-Oh! deck (ygo_ui.c ResolveNoDeck): a challenge, a friend's duel or trade opened for a player without a
  deck goes to the Starter Deck screen first: no Yu-Gi-Oh! cards = a Starter Deck to keep (RESOLVE_GIFT), cards but
  no deck ready = one to borrow for this duel (RESOLVE_LOAN, Y.loanMain; online onlineDeck -1). A CARD CASE is all
  a friend needs to be asked (tcg_online.c HasCaseFor).
- GAME CENTER 2F clerk (1.36.0): the counter with Y.gc set: SINGLES (GC_BINDER, Ygo_MoneyPrice, one copy each in
  gcSingles) and DECKS (the four Starter Decks, gcDecks) before TRADE IN and CARD SHOP; .ygo format 2.
- The CARD CLUB member stands behind the POKéMON MART counter (1,2) beside the shopkeeper (the Mart layout has room
  for one); in LILYCOVE's DEPARTMENT STORE both card NPCs are behind the counter (7,2) and (9,2).
- Save: "<save>.ygo" beside the save (Ygo collection, written with the Pokemon cards' sidecar, backed up with the
  save). CARD POINTS are shared with the Pokemon cards.
- Tests: tools/ygo/test.sh (EDOPro bridge, card scenarios, random duels, collection, deck codes, the link;
  sanitizers) and
  tools/ygo/test_ui.sh (the club, a challenge, the case's screens, a practice duel mashed with random keys).
  Debug: `mp ygo ...` (ygo_ui.c Ygo_Debug).

## Deck menus, recipes, ACE CARD, zones (1.38.0)
- Both card games' DECKS: A on a slot opens TcgUi_PopMenu (EDIT / RENAME / ACE CARD / DUEL WITH IT / COPY / DELETE;
  an empty slot BUILD A DECK / FROM A RECIPE); START / SELECT / R keep their shortcuts. Rows: the 8 slots, DECK
  RECIPES, BACK (DECK_ROWS).
- RENAME: TcgUi_Name* in tcg_ui.c (shared, tcg_ui_kit.h): a 13x4 keyboard + CASE / SPACE / DEL / OK, typing through
  Platform_SetTextInput; 16 letters and the width of a deck row. Tests type with the harness's `type` command.
- ACE CARD: TcgCollection.ace[] (cards format 7), YgoCollection.ace[] (.ygo format 3); Tcg_DeckAce / Ygo_DeckAce fall
  back to the old pick (Tcg_DeckMascot / Ygo_DeckMascot) when unset or no longer in the deck. COPY copies it, DELETE
  and a recipe clear it.
- DECK RECIPES: Tcg_DeckFromRecipe / Ygo_DeckFromRecipe build a recipe from owned cards (copies other decks use
  still count, as in the builder); the Pokemon recipes are the three starters and tcg_structure_decks.h, the
  Yu-Gi-Oh! ones the four Starter Decks (StarterDeckOf).
- Yu-Gi-Oh! zones: YgoAnswer.zone (seq + 1) on a Main Phase answer that puts a card down from the hand; Idle()
  keeps it in YgoState.zoneWish, TakeZone() uses it when the card lands (else the first empty zone), and the next
  Main / Battle question drops it. The board's M_ZONE mode (ZoneChoice: no Tribute Summons, no Field Spells) shows
  the free zones and the card faint in the chosen one. Sent online (ygo_net.c ANSWER_LEN 22, TCG_LINK_VERSION 7).
- Yu-Gi-Oh! turn menu (OpenPhaseMenu): ChoicesAfter plays the move on a copy of the duel, passing chain windows, to
  see whether an attack or a play from the hand follows. PreferredPick starts attack targets / Tributes on the
  best / weakest. Animations: FX_ATTACK (AttackReach: wind-up, dash, home; Attackers() draws it over the band),
  FX_IMPACT (+ Shake via the render viewport), FX_RETICLE (Brackets, MarchingLine), FX_SHARDS, FX_RISE.
- Pokemon table: Refocus() after our own action's state is shown (B.refocus, set in Submit).
- Text fitting: TcgUi_WrapLines / TcgUi_FitText; tcg_board.c Prompt() splits a long prompt in two lines.

## Triple Triad (src/tt/, include/tt/; 1.40.0)
The CARD CASE's third side. Decisions: docs/TT_DECISIONS.md.
- Data: tools/tt/fetch_cards.py reads every Final Fantasy XIV card from xivapi (TripleTriadCard + Resident: names,
  the four numbers, stars, type, sale value, XIV's order) into tools/tt/cards.json, and both pictures (088xxx 40x40
  icons, 087xxx 104x128 faces) plus the card frame (ui/uld/CardTripleTriad_hr1: the grey plate, the star, the type
  icons) into the gitignored tools/tt/metadata/. gen_catalog.py writes src/tt/tt_catalog.c and include/tt/card_ids.h
  (ids are XIV's and never move); build_art.py packs graphics/tt/cards.bin (each face at full size, at the board's
  40x49 by Lanczos, the icon; the back (graphics/tt/back.png), the plate at both sizes, star and type icons, the large
  numbers (graphics/tt/numbers.png + the A of graphics/tt/ff8_menu.png) at 10x14 and 7x10; .incbin'd by
  tt_art_data.c). gen_pools.py writes src/tt/tt_pools.c: each region's cards, each seller's shelf (checked under
  15%), each special player's five-star cards (every one belongs to someone).
- Rules (tt_duel.c): FF8's capture code as the decomp reads it (Same, Plus, Plain, the COMBO loop), XIV's rules
  beside them; deterministic from seed + moves (TtDuel_Hash). Events (TTE_PLACE / RULE / FLIP / SHIFT / ROUND /
  END) drive the table. AI tt_ai.c (negamax, alpha-beta, endgame search from six empty squares). Hands
  (tt_hands.c): a region's players rotate through its cards a hand a day, stars by badges; specials one of their
  five-star cards a day. Deck limits in tt_common.c (Tt_DeckFits).
- Collection and the regions (tt_collection.c): "<save>.tt" (tagged records "MTTR", unknown tags skipped), owned
  copies, seen, the shelves' sold singles, six decks, packs, each region's rules / trade rule / games, the rules
  carried and from where, the CARD QUEEN's region and day, records. Tt_MixRules (spread 30 / abolish 20, 50 / 40
  where the queen is), Tt_PlayedIn, Tt_QueenMoves. Written with the save (Tcg_WriteSidecar), backed up with it
  (sdl2.c sSidecars).
- Screens (tt_ui.c, the kit of tcg_ui_kit.h): HOME, DECKS (EDIT / RENAME / PLAY WITH IT / COPY / DELETE), the
  builder and the CARD LIST tabbed by stars (L / R), INSPECT, PACKS and the reveal, RULES OF HOENN, CHALLENGE
  (where the rules mix, announced), the table, SPOILS (the trade rule's picks), a seller's counter (SINGLES /
  PACKS / SELL), the CARD QUEEN's menu. tcg_ui.c routes Step / Draw / IsActive here like the Yu-Gi-Oh! side;
  Tcg_OpenCaseGame opens any side; L / R go round POKeMON, YU-GI-OH!, (MAGIC,) TRIPLE TRIAD, always last (TcgUi_CaseTabs: the chosen
  side's tab full width). The last side: TT_FLAG_CASE_SIDE.
- The table (tt_board.c): XIV's layout, hands stacked bottom-up so every card's numbers show; phases DEAL, RULES,
  SPIN (who starts), PLAY, EVENTS, END. Pictures and numbers: tt_gfx.c (the plate tinted per seat once; a 5x7 pixel
  font of our own for numbers and banners, Tt_Char / Tt_Text).
- Who plays (tt_field.c Tt_FieldPick, asked first by tcg_field.c Ask): TT_PLAYS_ONLY / TT_PLAYS_ALSO by trainer
  class or sprite; specials by sprite (and map for MR. STONE / MR. BRINEY); sellers and the queen by their script
  (EventScript_TtSeller / EventScript_TtQueen). tcg_field.c's which-game menu holds up to three games (sGames);
  Tt_WhichLine gives each kind of player its own "which?" line.
- Map side: data/scripts/tt_seller.inc (EventScript_TtSeller, EventScript_TtQueen, EventScript_TtPlayer,
  EventScript_TtMapSetup called from each seller's POKeMON CENTER's ON_TRANSITION); specials Tt_SellerState
  (gStringVar1-3: region, rules, trade rule), Tt_SellerStarter, Tt_SellerShop, Tt_MapSetup, Tt_QueenTalk /
  Here / FirstMeeting. FLAG_TT_QUEEN_AWAY (FLAG_UNUSED_0x022) hides the queen outside her region; the region is
  the map section's (Tt_CurrentRegion; buildings of no town keep the last region).
- Who starts (1.53.0): tt_board.c SpinPhase: the light runs side to side, an even count of runs ends on the left
  (you), odd on the right, so it stops where it lands (it used to jump at the end); the tick plays as it reaches each
  name and the pin when it stops. The deal and the spin can't be skipped.
- Music: every game plays a battle song (1.52.2): ordinary players and friends MUS_RG_VS_TRAINER, specials their own
  (MUS_VS_GYM_LEADER, MUS_VS_CHAMPION...), a win MUS_VICTORY_TRAINER; as the `tt` scene, `@tt` files replace them.
- Achievements: the TRIPLE TRIAD tab (counters ttwin, ttsame, ttplus, ttcombo, ttspread, ttabolish, ttspecial,
  ttcards, ttpack). LEGENDS OF THE TABLE counts Triple Triad specials too.
- Tests: tools/tt/test.sh (rules scenarios from real cards, 2000 random games replayed, the collection file, the
  spread odds, every card winnable), tools/tt/test_ui.sh (seller, case, practice, gamecenter, which, queen).
  Debug: `mp tt ...` (tt_ui.c Tt_Debug): starter, giveall, give ID N, packs P N, first N, auto, rules R HEX,
  trade R T, carry R, queen R, favor, practice, case, shop R, queenmenu, focus N, win, state, net, concede.
- With friends (1.41.0, protocol 62, relay extension 255 version 8): asked like the other card games
  (tcg_online.c request kinds TCG_ASK_TT_DUEL 4 / TCG_ASK_TT_TRADE 5; CO-OP > FRIENDS > CARD DUEL / TRADE with
  TRIAD picked, or the CARD CASE button in front of them while the case is on its TRIPLE TRIAD side). A game:
  tt_net.c (struct TtNet, type 14, the kind in byte 7) carries the asker's rules (their region's) and hand in the
  INVITE, the other's hand in the ACCEPT (RANDOM: each deals their own from their collection), then each move with
  the game's hash before and after; the next move waits for the ACK. Who starts comes from the session
  (TtNet_First). A concession crossing a move on the wire takes the move back (the table gets 254, then 255); two
  crossing: the asker's stands. tt_ui.c VS_FRIEND: the CHALLENGE screen picks the hand (the one asked sees "THEIR
  RULES" once the invite is in), T_WAIT, the table with me = our seat, their moves replayed into U.duel while the
  table is still (FriendStep). No cards change hands, no rules spread, no region played in; a win counts
  onlineWins, ttwin and TABLE TALK. Trades: T_TRADE, cards beyond the deck in use, by stars (L / R), through
  Tcg_SocialOffer / Confirm. Tests: tools/tt/test_net.c (in test.sh: 2000 linked games, the crossings, a tampered
  move, the timeout), scenarios tt_online (+ tools/test/check_tt_online.sh: the same game on both) and tt_trade.
- Not done: tournaments.

## The three card games together (1.45.0)
What the POKéMON, Yu-Gi-Oh! and Triple Triad screens share, so they feel like one game.
- INSPECT: PLATFORM_KEY_INSPECT (0x800, past the GBA's ten keys; main.c masks gMain keys to KEYS_MASK so the game
  never sees it). The right trigger sets it while a card screen is up (gamepad.c, Tcg_IsActive; the trigger's turbo
  is off then), D on the keyboard (sdl2.c), INSPECT in test scripts. The card files read it as KEY_INSPECT (2048);
  R and START stay what they were (pages, menus). Hints write {INSPECT}: the RT/R2/ZR icon on a controller, a drawn
  "D" keycap on the keyboard (tcg_gfx.c G_BUTTON_INSPECT).
- CONCEDE lives on your own deck in the POKéMON and Yu-Gi-Oh! duels (tcg_board.c OpenDeckMenu, ygo_board.c deckMenu;
  logs "deck menu: CONCEDE"); the B / START turn menu no longer has it. The deck's tooltip shows the counts and
  "{A} CONCEDE". Triple Triad keeps it in its turn menu.
- One cursor: G_Focus (tcg_gfx.c), the POKéMON table's corner brackets stepping out every 8 frames, white, yellow
  (G_FOCUS_TARGET) while choosing. The Yu-Gi-Oh! table and its card lists use it; picks carry the POKéMON table's
  numbered badge. Menus share TcgUi_Row and the red G_Frame card cursor; Triple Triad's game table keeps its own.
- Challenge pictures: tcg_field.c CaptureChallengePic: a trainer's TRAINER_PIC (from its trainerbattle script),
  else sPicOfGfx (the overworld graphics' own or look-alike picture), else the map sprite as before; a friend gets
  MP_Avatar_RemoteFrontPic. Stored 64x64 in the opponents' portrait (portraitW 64 = a battle picture) and drawn by
  G_PicCut: 1x, cut to the window, framed on the top of the figure. Logs "challenge picture: graphics G, trainer
  picture P". The CARD QUEEN's own screen keeps her map sprite.
- The deck card on the CARD CASE's first screen floats the same in all three (whole pixels over a still shadow).
- Effects shared by the tables: G_Circle; the POKéMON table got the Yu-Gi-Oh! table's FX_IMPACT (an attack's damage),
  FX_SHARDS (a Knock Out) and FX_RISE (a Basic put into play), run beside the existing waits, none longer.
  `mp cards fx 0/1/2` plays one on their Active.
- Victory song (1.52.3): a win plays MUS_VICTORY_TRAINER in all three (Yu-Gi-Oh! too now, on its YOU WIN! banner) and
  it plays on through the cards to take: the UI calls XBoard_EndHoldMusic instead of XBoard_End when a win goes on
  to the spoils screen; each UI's Screen() calls XBoard_ReleaseMusic (the map's song again) for any screen but the
  spoils and INSPECT, so it ends when the cards are taken (or the case is closed). Logs show the order with
  MOEMON_MUSIC_LOG=1.
- No buttons while the table shows what happened (1.52.3): the boards drop the frame's presses while their events
  play, so nothing can be picked or moved mid-animation and no press lands after it. POKéMON: TcgBoard_Busy (the
  deal, a state being presented, the queue, a drawn card's spotlight; not the sprites still gliding after a cursor
  move, which would make the cursor slow). Yu-Gi-Oh!: !YgoBoard_Idle (events left or the timer running). Triple
  Triad: a card flying or a banner up, and the deal and the spin can no longer be skipped (the rules page still can).

- HOW TO PLAY (1.53.0): SELECT on any game's first CARD CASE screen opens src/tcg/tcg_guide.c over it (Tcg_Step
  gives it the buttons first; the canvas draws it instead of the screen). Pages per game (sPokemon, sYugioh, sTriad):
  a title, a few words in the strip (two lines of the small font or three of the narrow one: opening it logs
  "page N's words don't fit" otherwise, and the tests refuse that), and a stage drawn from the page's own frame count
  with the games' own card faces. Triple Triad's examples use real cards whose numbers fit (FindCards: a plain capture,
  SAME, PLUS, a COMBO corner). LEFT / RIGHT / L / R / A turn pages, B or SELECT close it once let go (so the screen under
  it never sees the press). The narrow font has no "=": labels say "BEATS", "AND", "BOTH". Tests: each game's test_ui
  "guide".
- The case's menu and its Decks / Booster pages draw the row cursor 1 px lower (TcgUi_RowDown around those three
  screens' draws; the deck builder keeps its own), the binders' and Pokemon / Yu-Gi-Oh! booster pages' card frames too.

## SEARCH & SORT (1.54.0)
One menu for the BINDER and the deck builder of all three card games: src/tcg/tcg_search.c / .h.
- The key: PLATFORM_KEY_SEARCH (0x1000, past INSPECT's 0x800): the left trigger while a card screen is up (gamepad.c,
  Tcg_IsActive), F on the keyboard (sdl2.c), SEARCH in test scripts; KEY_SEARCH in each card file's key enum, {SEARCH}
  in hints (the LT/L2/ZL icon, a drawn "F" keycap: tcg_gfx.c G_BUTTON_SEARCH). R2 stays INSPECT, L / R the pages/tabs.
- Each game hands over a SearchGame: its filters (SF_CHOICE with names / values, SF_MIN / SF_MAX from lo by step;
  names on a MIN show Triple Triad's A), its sorts (key -1 by name, -2 by copies owned, else value()'s key:
  SEARCH_KEY_NUMBER, SEARCH_KEY_RARITY, then the game's own), name(), value() and owned(). SEARCH_NA: the card has no
  such value (a Trainer's HP): any filter on it fails and sorting puts it last either way; a choice whose value is
  SEARCH_ALL lets everything through. Ties keep the screen's own order.
- TcgSearch_Apply filters and sorts the ids the screen would show, after the screen's own rules (what's visible /
  collectible, the type or star tab), so it never shows anything new. tcg_ui.c / ygo_ui.c / tt_ui.c keep the result in
  a Shown() cache keyed on the screen, tab, owned counts (and Triple Triad's seen cards) and TcgSearch_Generation;
  ListCard / ListSize (Triple Triad: BinderList / BuilderList) read it, so A / SELECT / INSPECT / buying act on the card
  under the cursor as shown. The trade screens keep their own lists. Sorting never touches decks or counts.
- The cursor stays on its card when the list changes (SearchStep: ListIndexOf the card it was on; gone: the first).
- Menu: SEARCH (A: TcgUi_NameOpen, the keyboard or the screen keys; every letter updates the list, B puts it back),
  SORT BY, ORDER, OWNED ONLY, the filters, CLEAR ALL, DONE; LEFT / RIGHT change a row, START empties it, B or the key
  closes. The header counts the cards. Badge (TcgSearch_Badge) at the strip's bottom right: orange with what narrows
  the list and the count, blue "BY <sort>" when only sorted. An empty list says "No cards match." and how to clear.
- POKéMON: CARD, TYPE (not for Trainers), STAGE, MIN / MAX HP, WEAKNESS / RESISTANCE (NONE too), RETREAT COST; sorts
  NUMBER, NAME, RARITY, OWNED, HP, RETREAT COST. Yu-Gi-Oh!: CARD, MONSTER TYPE, ATTRIBUTE, LEVEL (the catalog ends in
  2003: no Ranks or Links), MIN / MAX ATK and DEF ("?" is none), LIST STATUS from Ygo_CopyLimit (the Forbidden &
  Limited list in use); sorts NUMBER, NAME, RARITY, OWNED, LEVEL, ATK, DEF. Triple Triad: STARS (BY TAB = the tabs;
  ALL or a star: the tabs show it, and L / R hand back to the tabs: ListTabStep), MIN TOP / RIGHT / BOTTOM / LEFT
  (A = 10), TYPE (PRIMAL, SCION, SOCIETY, GARLEAN, NO TYPE); sorts NUMBER, NAME, STARS, OWNED, each side, TOTAL. A card
  not met yet has no name to find and no sides or type to filter or sort by (it stays "???").
- Settings: "<save>.search", a tab-separated line per game ("pokemon", "yugioh", "triad"); a game's line is read when
  it's first registered, saving keeps the lines of games not opened since start. Saved when the menu closes.
- Tests: tools/test/card_search.sh (typing with the harness's `typetext`, take out / add, INSPECT and back, paging,
  nothing found then CLEAR ALL, sorts); `mp cards|ygo|tt search text X | sort N | desc | owned | filter I V | clear`
  and `mp cards|ygo|tt shown` (the list, the cursor's card and the deck's count).

## Every POKéMON card attack (1.46.0)
- The last 20 command lists from the original's effect_functions.asm (pret/poketcg), as FX_* kinds in
  tcg_effects.c (generate_effects.py "lists"): Mix-Up, Wildfire, Amnesia, Magnetic Storm, Wail, Scavenge, Destiny
  Bond, Prophecy, Mystery Attack, Devolution Beam, Mirror Move, Gale, Hurricane, Metronome, Morph, Conversion 1 / 2.
  Every attack of the 228 cards has an effect now (no "Effect not yet implemented").
- Choices: TcgAction.option (TcgDuel_AttackOptions: the menu's labels and which can be picked) and .copy (Metronome:
  the Defending Pokemon's attack + 1; tcg_duel.c uses that attack in Metronome's place, its own type kept), then
  TcgDuel_AttackAsk (Scavenge's Trainer, Prophecy's order, Devolution Beam's Pokemon). The table builds them as
  steps (tcg_board.c AttackSteps / AttackStepsAfterOption, ST_ATTACK_OPTION, SRC_TOP3_*), logs "attack menu: N
  choices", "metronome copies NAME", "attack option N". The AI: TcgDuel_AiAttackChoices.
- New per-Pokemon state (TcgFieldCard): disabled (Amnesia, until its owner's turn ends), destinyBond (until its
  owner's next turn), weakAs / resistAs (Conversion, until it leaves the Active spot; TcgDuel_Weakness /
  TcgDuel_Resistance), mirror* (what the opponent's last attack did to it, recorded after every attack, cleared at
  the end of its owner's turn). New events TCG_EV_DEVOLVE / TO_HAND / MORPH / DECK_CHANGED.
- TCG_LINK_VERSION 9: an action carries option and copy (bytes 25-26, selections from 27).
- When the hand has nothing left to play (tcg_board.c HandHasMove: HandPlayable plus TrainerHasUse for the plain
  cases), the cursor goes to the Active ("refocus: nothing left to play, your Active"; `mp cards checkdone`,
  `mp cards discardhand` stage it). Tests: tools/tcg/test_attacks.c, test_ui.sh "done" and "metronome".

## Yu-Gi-Oh! table: backgrounds, END TURN, menu widths (1.47.0)
- Backgrounds: YgoBoard_SetTheme (ygo_ui.c ThemeOf: the opponent's main deck's most common Attribute; online
  YGO_BG_ONLINE), built once per theme as a 240x160 texture (ygo_board.c BuildTheme). A face-up Field Spell on either
  side (FieldSpellCard) covers it with Ygo_ArtTexture of that card, cropped to the table and darkened, so any Field
  Spell, new ones too, gets its own; logs "field background: NAME". `mp ygo fieldbg ID` shows one for tests. (The
  board isn't redrawn every frame when nothing moves: nothing here is timed by draws.)
- The Battle Phase query also offers YGO_ACT_END_TURN: the turn frame's b = MAIN_END, TS_BATTLE_DONE skips Main
  Phase 2. The phase menu's cursor starts on MAIN PHASE 2; the AI still prefers Main Phase 2. TCG_LINK_VERSION 10.
- Menus: WindowBox grows to its longest row (RowsWidth) and stays on screen.

## The DANCE machine (src/rhythm/, mp_rhythm.c; protocol 61)
Decisions: docs/RHYTHM_DECISIONS.md. The GAME CENTER's 3F picture is the user's (docs/user_images 43); 44 marks what's
drawn over the player (blue: read by gen_gamecenter.py from graphics/moemon/gamecenter/3f_marks.png) and where to
walk (red: checked against the FLOORS grid; row 6 in front of the arcade cabinets is floor now).
- The game: rh_chart.c (StepMania .sm / .ssc: header, BPMs, stops, the dance-single charts; tools/rhythm/test_charts),
  rh_play.c (Beware's EXTREME build's rules: windows, rows, combo, freezes judged by row pairs, MAX2 score, dance
  points, LifeMeterBar; tools/rhythm/test_play runs every chart perfect / 50 ms late / unplayed), rh_field.c (a
  field), rh_screen.c (the credit, the screens, online sync RN_*), rh_gfx.c (a 24-bit 240x160 picture, the game's
  fonts through text.c MP_RenderFontGlyph), rh_audio.c (songs streamed and resampled into the game's 42048 Hz mix;
  the clock: samples mixed + what's queued + the device buffer, smoothed against the PC clock), rh_songs.c (the
  song list), rh_assets.c (graphics/rhythm/rhythm.bin from tools/rhythm/gen_assets.py: the theme's and note skins'
  art cut down, the announcer's 207 lines and the theme's sounds as Ogg files).
- In the game: sdl2.c ScreenStep draws Rhythm_Step into sFrameImage (the GBA picture: scaling, filters, SPECTATE and
  shots carry on), Platform_QueueAudio mixes Rhythm_MixAudio instead of the GBA's, ProcessEvents hands every event to
  Rhythm_OnEvent (steps timed by SDL's event time). Headless tests step on the harness's D-pad at the frame, or
  MOEMON_DANCE_AUTOPLAY=1 steps on every arrow.
- The map side (mp_rhythm.c): pads by where the player stands (row 7, x 0-2); MPR_RH_PAD (32) repeated each second
  (side, state, arrows held) for the bubbles and the sprites drawn up on the pads (x2 / y2, mp_overworld.c
  MP_Rhythm_AvatarPose); MPR_RH_ASK / ANSWER (33-34) to join a waiting friend; MPR_RH_SESSION (35) carries rh_screen's
  RN_* messages. Specials MP_Rhythm_StepUp / PlayAlone / Wait / Join / Result (data/scripts/dance_machine.inc).
- Hops (mp_rhythm.c struct PadHop, mine and each friend's): the player hops up onto the pad (an arc 10 px high,
  SE_LEDGE) when starting alone, waiting (WAIT FOR 2P) or accepting a friend; the credit starts once they're up
  (Task_StartWhenUp). On the pad: two or more arrows at once make a small double hop facing by the arrows (LEFT+RIGHT
  alternates west / east, LEFT combos west, RIGHT combos east, three or more north); single LEFT / RIGHT / UP turn
  that way, DOWN keeps the facing: never south. After the credit (or giving up waiting) the player hops down and the
  script waits until they're down (Task_EnableWhenDown). The rails in front of the pads are drawn over a player up
  on them (3f_marks.png blue, docs/user_images 50). MOEMON_DANCE_TRACE=1 logs each hop's facing.
- The screen turns on and off like an old TV (src/platform/crt_effect.c Crt_Apply, shared with the VS cabinet:
  24 frames each way; rh_screen.c ST_CLOSING holds the last picture while it collapses, then MP_Rhythm_Ended).
- The closing line (MP_Rhythm_Result into gStringVar4): from the stages' average grade (a failed stage counts as E),
  whether one failed and the hardest meter played (CreditMessage: "That was easy!" ... "My legs feel like jelly...").
- Records: the server's (mp_scores.c, store ops MP_ST_RH_* 40-42, rhythm_scores.dat in MOEMON_STORE_DIR or where it
  runs; top 10 a chart, one per name), cached in mp_rhythm.c; the player's bests, cleared songs and options in
  "<save>.dance" (bests made offline are sent when next at the machine online). Achievements (category DANCE)
  from MP_Rhythm_StageDone, counted when the RESULTS are left (the friend's final score is in by then).
- The songs: stepmania/Songs in the repository (Beware's 240, simfiles, .ogg, banners, title cards). Not in the
  game's zip: the release workflow makes MoemonDanceSongs.zip (tools/release/package_songs.sh) and an update.txt
  line "songs <tag> <zip> <bytes> <sha256> <id>", keeping the last release's line when the id (a hash of every file)
  is the same; updater.c Updater_Songs* downloads and unpacks it a file at a time into stepmania/ next to the exe
  (stepmania/songs_version.txt = the id). RhSongs_Root: MOEMON_STEPMANIA_DIR, else that folder, else ./stepmania.
- Tests: dance_solo, dance_versus, dance_hop (tools/test/README.md), tools/test/dance_songs_test.sh (the download against a
  local server), tools/rhythm/test.sh (every chart).

## BATTLE ANIMS > MODERN (mp_modernanim.c; 1.43.0)
**Rebuilt in 1.120.0: docs/MODERN_ANIMS.md** (the audit of every move, the families each move draws, the UI mask that
keeps MODERN off the text box and HP boxes, the stat-change animation left as the game's own). What follows is the
1.43.0 layer the families sit on (glow, trails, hit bursts).
OPTIONS > BATTLE > BATTLE ANIMS: CLASSIC / MODERN (gMpConfig.battleAnims, ini battle_anims; MOEMON_BATTLE_ANIMS for
tests). This game only: the Classic animation script always runs (same sprites, tasks, sounds, frame count), MODERN
draws over the finished picture (sdl2.c VDraw after the battle weather), so friends on either setting stay in step.
Every animation through LaunchBattleAnimation: moves, general (stat changes, weather, Leech Seed...), status; battles
and contests. Special ones (ball throws, switches) are left to mp_ballfx.c.
- Effect sprites (template tileTag in the ANIM_TAG range): sprite.c AddSpritesToOamBuffer flags their OAM entries
  (gMpOamFx), gba_easy_draw.c PutObjPixel writes their pixels into gMpFxLayer while MODERN draws; GlowAndTrails turns
  them into a blurred halo of their own color pulled toward the move type's, plus fading afterimages (mixed in, not
  added: halos show on the pale battle fields as well as in caves).
- Hits: battle_anim.c Cmd_createsprite (hit splat tags), Cmd_createvisualtask (ShakeMon / ShakeMon2 / ShakeMonInPlace /
  ShakeAndSinkMon / ShakeTargetBasedOnMovePowerOrDmg / ShakeTargetInPattern on the target; HorizontalShake = a quake at
  the target's feet), Cmd_playsewithpan (a sound panned to the target: a softer burst). A burst: core light, shockwave
  ring (white inner line), sparks, the type's particles (sTypeParticles: embers rise, drops and rocks fall, leaves
  sway, bolts, shards, ringlets, wisps, stars, feathers, bubbles), a 1-2 pixel shake for strong hits. Charging: motes
  and a ring closing on the user; stat changes: chevrons up (warm) or down (cool).
- Gentle on the eyes: no whole-screen flash, local light fading over 6-7 frames, shake at most 2 px.
- Nothing outlives the Classic animation (gAnimScriptActive false: cleared).
Tests: anim_classic then anim_modern (every move both ways with MOEMON_ANIM_FRAMES: tools/test/check_anim_frames.sh
checks all 716 lengths match; shots of TACKLE, EMBER, WATER GUN, THUNDERBOLT, EARTHQUAKE, ICE BEAM, SHADOW BALL, SWORDS
DANCE).

## The BATTLE SIMULATOR (mp_sim.c; 1.43.0, protocol 63)
A counter NPC (OBJ_EVENT_GFX_SCIENTIST_2 at 12,5) in each BATTLE TENT lobby, data/scripts/battle_sim.inc. Opponents
are digital copies of other players from the last server: their look (MP_Avatar_DigitalFrontPic: the opponent pic
slot, palette turned to hologram cyan by brightness) and their top 6 by battles taken part in (MpLifeRec.battles, added
at the end of the record so older .life files load; counted in mp_life_battle.c Finish for every ally sent out).
- The record (struct SimRecord: name, Trainer ID, packed look, 6 BattleTowerPokemon) goes to the server on connecting
  (MP_Sim_OnConnected after WELCOME), back on the field after a battle (MP_Sim_BattleOver -> MP_Sim_Update) and on
  closing (sdl2.c -> MP_Sim_OnClose, flushed). During a simulator battle the record is of the real party (sSim.saved).
- Server: mp_scores.c MP_ST_SIM_PUT (latest per name + Trainer ID, 256 players, "sim_players.dat") / GET -> ROSTER
  parts; a PUT is also passed to the room at once (part 0xFF: merge). Client cache "<save>.sim" (server name: the
  friend's server address or "online lobby", best streak, records), so it works offline; a save that never played
  online has none ("no battle data, play with others").
- The battle: BATTLE_TYPE_TRAINER | BATTLE_TYPE_EREADER_TRAINER (Frontier-level AI flags, no EXP, no whiteout, trainers
  switch as usual), gMpSimBattle for the picture (battle_controller_opponent.c), class "DIGITAL", name and lines
  (battle_message.c). Everyone at level 50 (SetLevel50: EXP of level 50, stats, healed); the party is saved before and
  put back after (CB2_EndSimBattle). Each opponent once before repeats; a loss ends the streak; prize money 500 + 250 a
  win (5000 at most); a new best at 3/5/7/10/15/20: RARE CANDY, PP UP, NUGGET, PP MAX, LUCKY EGG, MASTER BALL.
Tests: sim_tent (two players, a win at level 50, levels back), sim_nodata.

## Custom music: .kaisong songs (mp_kaisong.c; 1.44.0)

Moemon Music Studio's `.kaisong` exports (format and loading: docs/KAISONG_FORMAT.md) play in place of the game's songs.
- **Files.** `music/` next to the exe (`Updater_ExeFile("music")`, `MOEMON_MUSIC_DIR` for tests). `<song>.kaisong` =
  everywhere, `<song>@<place>.kaisong` = only on that map (place = `MAP_` id without `MAP_`, lower case). A place's file
  beats the everywhere one. Song names: `sound/song_table.inc` (`src/data/mp_kaisong_names.h`); only BGM-player songs.
  The repository's `music/` ships in every zip (package.sh), so a committed song reaches every player in the update.
- **Generated tables** (`python3 tools/kaisong/gen.py`, `--check` to verify; the release workflow runs it):
  `src/data/mp_kaisong_samples.h` (every DirectSoundWaveData_* / ProgrammableWaveData_*: referencing them also keeps
  them all in the binary), `src/data/mp_kaisong_names.h` (song names, map keys), `docs/SONG_TABLE.md` (every song and
  where it plays: map music from map.json, script playbgm / playfanfare / savebgm per map and shared scripts, trainer
  battles by class from GetBattleBGM and encounter music by trainer, on the maps those trainers stand on, legendary
  battles from battle_setup.c, C screens; plus the custom songs). The studio imports gen.py at build time
  (gen_soundfont.py: sf_places, sf_maps, sf_song_md) for its SONG > Replaces picker and writes the same page next to its
  exports (export.c export_song_table; its make test checks the two are byte for byte the same).
- **Scenes** (`<song>@<scene>.kaisong`). include/mp_kaisong_scene.h wraps every call that starts a song (sound.h,
  m4a.h, pokemon.h; files that define them say `MP_KAISONG_NO_SCENE`) to record the asking file (`MP_Kaisong_Request`,
  nested calls keep the outer one). gen.py: a scene is a source file that names songs (`src/mp/mp_x.c` = `x`, `src/x.c` =
  `x`, a folder `src/tcg` / `ygo` / `tt` / `rhythm` = one scene), unless it is the world's (WORLD: field, scripts,
  battles, co-op battle code: their songs are the map's places); its songs are the MUS_ constants it names (not ones it
  only compares with); the label is SCREENS / SUBDIR_SCENES or a `// MUSIC SCENE: Name` comment in the file. The game
  gets the scenes, their songs and files in mp_kaisong_names.h (sKaisongScenes / sKaisongSceneFiles, looked up by
  `__FILE__`). Rule: a song the asking scene names plays `@scene`, else everywhere, never a map's file; any other song
  (a scene handing back the map's song) is the map's. A scene using the game's battle code holds the music
  (`MP_MUSIC_SCENE_HOLD(MUS_...)` / `RELEASE`, mp_sim.c: the songs named are what the picker lists for it). Card boards
  hand the map's song back with `MP_MUSIC_TO_MAP(...)`. `MOEMON_MUSIC_LOG=1` logs each song's scene.
  tools/kaisong/test_scenes.py adds scene files and checks they are picked up.
- **Loudness** (1.52.1; automatic from 1.52.2). `python3 tools/kaisong/loudness.py [--write] [--passes N]` plays every
  file in `music/` and the song it replaces in headless games (`mp playkai FILE` / `mp playsong N`: a clean sound state;
  then `mp musiclock 1`: the test-only `gMpTestMusicLock` in m4a.c stops the overworld from changing the BGM while it is
  measured) and prints how loud each plays; `--write` puts the difference in the file's INFO `gain=` (dB). Files with
  the same music (a hash of every chunk but INFO, as the game's `KaiFile.music`) are one group: measured once, one gain
  (the mean of their songs' levels), so the music doesn't jump where the game plays it on from one to the other. Until
  1.62.0 the release and dev release workflows ran it (`--reference 0 --write --passes 2`) on the shipped copies; it
  never took effect there and then hung the 1.62.0 release, so (the user's call, 1.62.1) no workflow runs it: the
  gains in music/ ship as they are, and the tool is run by hand when wanted. The game applies
  the gain per voice in music_player.c ChnVolSetAsm (`sChnGain`, from MP_Kaisong_Gain of the player's song header;
  256 = unchanged, so the game's own songs and the bit-exact studio comparisons stay the same). kaisong_test.sh check 6.
- **Same music, no restart** (1.52.2). `MP_Kaisong_SameMusic(song, warp)`: the file that would play there holds the
  music already playing (the same file, or the same `music` hash: the GAME CENTER's 1F / 3F `mus_game_corner@` and 2F
  `mus_poke_mart@`). Overworld_PlaySpecialMapMusic and TransitionMapMusic then call sound.c `MP_KeepMapMusic` (the map's
  song number changes, the music plays on), TryFadeOutOldMapMusic doesn't fade, and MP_Kaisong_Differs is FALSE. Only
  custom songs: two of the game's own never count as the same. kaisong_test.sh check 7 (the clock in `mp bgm` goes on).
- **Hooks.** m4a.c `SONG_HEADER(n, song)` in every m4aSongNum* function; MPlayStart on the BGM player calls
  `MP_Kaisong_Started` (sample channels = the file's INFO voices, 5 for the game's songs; dropping channels clears the
  ones past the count). overworld.c: `MP_Kaisong_Differs` in Overworld_PlaySpecialMapMusic, TransitionMapMusic and
  TryFadeOutOldMapMusic (the same song number, another file on the next map: fade over like a new song).
  mp_spectate.c: the song number + the place variant in bits 10-15 (protocol 64).
- **Engine widening.** `gMPlayTrack_BGM[64]` / `NUM_TRACKS_BGM` 64 (PORTABLE; MPlayOpen's cap is 64 there too: until
  1.52.2 it was still MAX_MUSICPLAYER_TRACKS 16, so a song's tracks past 16 never played), MP2KPlayerMain's track bits are u64 and
  `status` keeps a nonzero 16-bit summary (title_screen.c's `status & 0xFFFF` still works), `TRACKS_ALL` reaches every
  track in m4aMPlay*Control, `MAX_DIRECTSOUND_CHANNELS` = `MAX_SAMPLE_CHANNELS` = 64 (the mixer only runs maxChans of
  them). ply_memacc's not-taken branch skips a whole pointer.
- **Tests.** tools/test/kaisong_test.sh (studio + game, audio sample for sample). Debug: `mp kaisong` (files),
  `mp bgm` (song, tracks, voices, the player's tracks and clock), `mp playsong N` (a clean sound state first: Game Boy channel phase, frame clock and
  frequency registers carry over from earlier sounds in the game, so only a clean start matches the studio's render).


## Yu-Gi-Oh! on EDOPro (1.48.0)

The rules engine is EDOPro's: every card with every effect, today's rules. The catalog (ygo_catalog.c) stays the cards
players can collect and see; anything else a duel brings in (tokens, a card an effect creates) gets an id past
YGO_CARD_COUNT made from EDOPro's database (Ygo_EdoCard).

- Code: edopro/ocgcore (edo9300's ygopro-core, commit in dist_extras/EDOPRO_CREDITS.txt) with its Lua 5.4 compiled as
  C++ (Makefile EDO_SRCS / EDO_CXXFLAGS; Lua's four global tables renamed edo_* so the fight engine's Lua 5.1 can
  link beside it; libstdc++ static on Windows; CI needs g++-mingw-w64). Duel flags: Master Rule 5 without the Extra
  Monster Zones (five zones a side, as the table draws).
- Data: graphics/ygo/edo.pak, built in (ygo_edo_pak.c .incbin), from tools/ygo/edo/build_pack.py: cards.bin (every
  card of BabelCdb's cards.cdb with name, text and effect strings), the root and official/ CardScripts, the LFLists,
  strings.conf. Files are grouped in ~256 KB raw-deflate chunks (stb's zlib decoder); a few chunks are cached.
  build_pack.py also writes src/ygo/ygo_edo_codes.c (each catalog card's code: its password, else by name).
- The bridge (src/ygo/ygo_edo.c): runs OCG_DuelProcess to a question; each message becomes events and moves objects in
  lists mirroring the engine's (Deck, hand, GY, banished, Extra Deck in order; zones by sequence; MSG_MOVE removes
  then inserts like the engine). When the engine stops, every location is read back (OCG_DuelQueryLocation): codes,
  positions, ATK/DEF, counters, equips; if the objects disagree with the engine it rebuilds them (gYgoEdoRebuilds,
  tests require 0). The engine's player 0 always goes first: GP() swaps when the game's player 1 starts.
- Questions: IDLECMD / BATTLECMD / CHAIN / EFFECTYN / YESNO / OPTION / CARD / TRIBUTE / UNSELECT_CARD / SUM /
  POSITION / PLACE / COUNTER / SORT / ANNOUNCE_* / ROCK_PAPER_SCISSORS map to YgoQuery types (YGO_Q_SUM, SORT,
  COUNTER, NAME are new; OPTION can take several picks). Answered here without asking, always from the duel and its
  answers: a chain window with nothing to chain, SORT_CHAIN (default order), the zone of a Main Phase answer
  (YgoAnswer.zone, also "first empty"), and "Attack directly?" turned into one attack-target pick (the opponent's
  monsters or their LP; the following SELECT_CARD answered with the pick). Labels: YgoDuel_QueryText / ItemText from
  the card's effect strings and the system strings.
- Copies: a YgoDuel owns its engine (d->edo); never assign one. YgoDuel_Copy and YgoDuel_Rewind rebuild from the seed and
  the answers (about 25 ms to start a duel); ygo_net.c rewinds when a concession crosses an answer; ygo_ui.c's online
  Y.duel is a view of the link's duel (ShowOnline, duelShown: never freed from there).
- AI (ygo_ai.c): rule-based on the questions (no lookahead: the engine can't be copied cheaply), never reading hidden
  cards (Seen()).
- Deck codes: Ygo_ReadYdke / WriteYdke / ReadYdk / WriteYdk (ygo_collection.c); a code's card the catalog hasn't got
  (YgoEdo_CatalogOf also matches other printings) refuses the deck with "This deck contains cards that are not
  currently implemented. Please try another code."; cards not owned stay in the deck, gray in the builder (the deck
  is ready once they're owned). FROM CODE takes a code from the clipboard as it's copied (and typing / Ctrl+V);
  DECK CODE copies one. .ydk files through src/platform/file_dialog.c (Windows' Open / Save As; not offered elsewhere).
- Lists: Ygo_BanlistCount / Name / UseBanlist: 0 the game's own (Stairway's), then each EDOPro list (whitelists like
  GOAT allow only what they name). The player's choice is YgoCollection.banlist (.ygo format 4); opponents' decks
  follow the game's own (Ygo_GameLimit).
- Opponents' decks: tools/ygo/scrape_npc_decks.py reads Yugipedia's pages for the opponents of Stairway to the
  Destined Duel, The Eternal Duelist Soul, World Championship 2004, Reshef of Destruction, The Sacred Cards, World
  Championship 2006 and GX Duel Academy (1.56.0; three page layouts; on pages with decks from several games only the
  game's own section, scrape_npc_decks.py section(); names matched through EDOPro's database too), keeps decks the catalog nearly covers (two a character),
  fills short ones to 40 with Normal Monsters of the deck's own Attribute/Type; tools/ygo/rate_npc_decks.sh rates
  them by AI-against-AI duels (Elo) into src/ygo/ygo_npc_decks.c, weakest first; ygo_field.c GameDeck picks from the
  quarter matching the badge tier.
- The table turns the other side's cards to face them (Home: +180 degrees; piles too).
- Counters (1.61.5): YgoObj.counterType keeps the kind (EDOPro's number: 0x1 Spell Counter...; MSG_ADD_COUNTER, the
  first kind in QUERY_COUNTERS), YGO_EV_COUNTER carries it in flags; the names are strings.conf's "!counter" lines
  (YgoEdo_Counter; kept with the system strings, top bit set). The table shows a badge with the count at a card's top
  right (YgoBoard_CounterBadge; color by kind: Spell violet, Venom green, A-Counter blue, the rest amber), glows and
  logs each change ("Breaker the Magical Warrior got a Spell Counter (1 now).": arrivals start at 0 shown, their
  events bring the counters), and the close-up says "1 Spell Counter on it" with the badge on the picture
  (YgoBoard_InspectCounters: the object the last INSPECT was at). The online hash leaves counterType out (older
  versions agree). `mp ygo decktop ID...` puts cards at the bottom of the active Deck list (drawn first after
  `mp ygo stack`). Tests: test_edo_cards "spell counters", test_ui.sh "counters".
- Tests: tools/ygo/test_edo.c (determinism, AI / random duels, Copy / Rewind, no rebuilds, no answer the engine
  refuses), test_edo_cards.c (Decks unshuffled with gYgoEdoNoShuffle: Summons, Tribute, Dark Hole, Monster Reborn,
  Polymerization, a Ritual's sum, Mirror Force, Change of Heart, Scapegoat's tokens, Time Wizard's coin, Prohibition's
  declared name), test_collection.c (deck codes, lists); test_ui.sh "codes" and "table" (`mp ygo mineuntil Q`,
  `mp ygo code TEXT`).

## Pokemon Card GB2's cards (1.55.0)

The second Game Boy game's 445 cards (pret/poketcg2, the Japanese game; its English text and scans from
Bulbapedia, tools/tcg/fetch_gb2_text.py): 230 are the first game's cards and keep their ids; the 214 new ones are
ids 229-442, kept stable by tools/tcg/gb2_ids.json (tools/tcg/import_poketcg2.py writes them into catalog.json with
the GB2 decks and boosters). TCG_CARD_COUNT 442, 11 booster packs (packs 4-10 = GB2's seven sets 6-12; a first-game
card in a GB2 booster has it in `set2`), collection format 8 (442 cards, 11 packs, milestonesHi, gcDecks bits 8-31),
TCG_LINK_VERSION 15.

- Attacks: tools/tcg/gb2_effects.py maps every GB2 effect command list to an FX_* kind (amount, extra; after 2 =
  the handler reads both phases); generate_effects.py appends them to tcg_effect_table.inc. The new kinds are in
  tcg_effects.c Gb2Effect. Where the Game Boy game plays a card unlike its print (Horrid Pollen at random, Fury
  Strikes' markers at random, Cat Punch at a random Pokemon...) the game is followed and gb2_effects.TEXT is the card's
  text in this game (generate_catalog.py). Choices the print leaves to the player that the engine fixes (as it did
  for Gigashock): damage "divided as you like" goes to one chosen Pokemon; Earth Wave takes the 2 with the least HP
  left; Energy Control moves Energy off the Defending Pokemon; Texture Magic changes only the Resistance.
- Targets: TcgDuel_AttackChoice 3 = any of theirs (0-5), 4 = any of yours; TcgDuel_AttackTargetPrompt the words;
  phase 3 of TcgDuel_AttackEffect switches before the attack (Fox Fire, Drag Off). Swift (g->swift) skips Weakness,
  Resistance, Defender, guards and powers on the Defending Pokemon. Turn-numbered effects (lockTurn, skipDrawTurn,
  strangeBeamUntil, poisonMistUntil, powerOffUntil, goopGasUntil) end by themselves.
- Powers (tcg_powers.c, TCG_POWER_*): always-on ones hook the rules (TcgPower_NoWeakness / NoResistance /
  RetreatBlock / AfterRetreat / AttackBonus / KnockedOut / NoTrainers, TcgDuel_RetreatCost); "when you play it from
  your hand" ones check g->fromHand; Puppet Master goes through TcgDuel_Attacker (the card whose attacks the Active
  uses: everything about attacks asks it, never Field(0, 0)).
- Trainers and special Energy: tcg_trainers.c; Rainbow Energy pays any one type (EnergyPaid's shortfall), Recycle
  Energy returns to the hand when it leaves play (TcgDuel_Apply), Computer Error ends the turn (g->turnOver), Here
  Comes Team Rocket! turns the Prizes face up on the board. Bill's PC can't be played in a duel (it's for trades).
- Decks: GB2's 113 decks ("GB2 " names) join card players' choices: Gb2Kind by Energy then Pokemon type, Gb2Tier by
  rating against the first game's tiers (tcg_field.c); about half of card players give a GB2 booster of their kind.
- The GAME CENTER sells 14 structure decks (tools/moemon_gamecenter/gen_structure_decks.py): the 1999 Base Set's four
  at 15000, and the later English theme decks every card of which the two games have (theme_decks.json, from
  pokemon-tcg-data decks/en) at 18000. The Gym and Neo theme decks need cards neither game has.
- Tests: tools/tcg/test_gb2.c (every attack 40 times then the AI carries on, every used power, every GB2 deck to the
  end against others).

## Yu-Gi-Oh! to World Championship 2006 (1.56.0)

- Pool: tools/ygo/build_catalog.py adds the English sets from Invasion of Chaos to Shadow of Infinity, the Starter
  Decks Kaiba / Yugi Evolution and 2006, Structure Decks 1-8, and every card of World Championship 2006 itself
  (tools/ygo/wc2006.json from tools/ygo/fetch_wc2006.py: the game's card pages by password, its March 2006 Forbidden
  & Limited list, the decks' copies from Yugipedia's Set Card Lists, its own card names). 2311 cards, 33 sets; old
  ids never move (tools/ygo/ids.json). North American printings: "LOB-001" codes up to 2004, then "SOD-EN001"; an
  Ultimate Rare is the second printing of a card the set also has.
- Limits: Stairway's for its cards; the 2003 pool keeps what it had (3 when Stairway lacks the card) so no saved deck
  changes; the new cards follow World Championship 2006's list, never below what a deck sold here holds
  (Blaze of Destruction's two Level Limit - Area B).
- Sets past 16: YgoCard.sets is 64 bits (YGO_SET_BIT); the YGO_SET_* enum is generated into card_ids.h; YgoSet.starter
  is YGO_DECK_STARTER / YGO_DECK_STRUCTURE (0 a booster). Ygo_SetShortName drops "Starter Deck: " / "Structure Deck: ".
- Save: .ygo format 6 stores the card and set counts it was saved with (Ygo_CollectionLoad reads 1-5 as 1509 cards and
  13 sets) and 32 bits of sold decks (gcDecks).
- Art: tools/ygo/build_printed.py keeps the pictures printed.bin already has when the catalog grows; fetch_art.py
  fetches the new ones. The engine's codes: tools/ygo/edo/build_pack.py --codes BABELCDB (no new pak needed: edo.pak
  has every card).
- GAME CENTER 2F: every Starter Deck at 10000, every Structure Deck at 12000 (GcDeckCount / GcDeckSet / GcDeckPrice;
  row k = bit k of gcDecks, the four 2002-2003 decks keep bits 0-3), a scrolling list.
- DECK RECIPES (both card games): a deck sold at the GAME CENTER only once bought (gcDecks; Yu-Gi-Oh!'s chosen
  Starter Deck too, the Pokemon side's three starters always), then each special duelist's deck once beaten
  (specialBeaten): ygo_field.c Ygo_SpecialRecipe builds it at their best (tier 3, a fixed seed, their signature card
  in), cached. Tests: `mp ygo recipes` (gcshop), `mp cards recipes` (counter).
- Opponents: 112 World Championship 2006 decks and 9 GX Duel Academy decks join the others (7 Trials to Glory's aren't
  on Yugipedia); BuildDeck's themed decks and the boosters handed out draw on the whole pool by themselves.
- 1.56.1: every turn and phase passing is the POKeMON table's sweep (ygo_board.c Sweep / FX_SWEEP: same band, length
  and sounds), so a chain window in the Draw and then the Standby Phase reads as two moments, not one question asked
  twice. A direct attack's target is the far middle edge of the defender's side (FX_ATTACK value 1: it goes all the
  way); the blow's sound plays as FX_IMPACT lands (Advance) and the attack event waits only until then, so the damage
  follows the slam; YgoBoard_Idle holds input while an attacker is still flying. The end of a duel is G_ResultScreen
  (tcg_gfx.c), shared with the POKeMON table: its window as tall as its text (G_TextHeight).
- 1.56.2 / 1.56.3: every phase still gets its sweep (1.56.2 skipped empty ones; 1.56.3 shows them all again). The
  middle line's words about the card fade out while a sweep plays and back in as soon as it ends (B.infoFade,
  G_TextAlpha in tcg_gfx.c: text drawn from then on at that alpha). G_ResultScreen's timing for both tables: the
  banner alone for a second, then the box with its words (G_RESULT_BOX), A leaves from G_RESULT_READY; test scripts
  wait 320 frames after `mp ygo win` / `mp cards win`.
- 1.57.1: the middle line's words fade out (as fast as a sweep's band opens) the moment any turn or phase sweep
  comes up and back in as soon as none is on screen, in every phase; what to pick when the player is asked always
  shows. Cards turning over
  (FX_FLIP: a Flip Summon, a Set card flipped by an attack or an effect, one turned face-down) go edge-on and show
  their other side (Turn, Animated). A Tribute (YGO_EV_TO_GRAVE with YGO_REASON_TRIBUTE) goes white and up as light
  toward the middle of its side's Monster Zones (FX_TRIBUTE: the event waits for all of it, Advance moves it to the
  Graveyard after, so the table never catches up mid-way); a Tribute Summon gathers the light on its zone and bursts
  (FX_GATHER), then its picture big as TRIBUTE SUMMON. No beams of light: a Summon is a ring.
- 1.59.0, the Frontier Brains out with their cards: each stands by their facility's door on BATTLE FRONTIER's outside
  maps (map.json objects, hidden by FLAG_FRONTIER_CARDS_* = FLAG_UNUSED_0x023-0x028) once the player holds that
  facility's silver symbol. tcg_field.c Tcg_FrontierSetup (both maps' ON_TRANSITION) puts (n + 1) / 2 of the n beaten
  Brains out each day, a window over them that moves one along per Tcg_Today() (online: the room host's day). Their
  talk lines are data/scripts/frontier_cards.inc; the CARD CASE finds their decks by graphics id as before (sSpecials,
  sDuelists). Test scenario frontier_cards.
- 1.58.0, every POKeMON card can be had: the 17 Game Boy 2 promos no trainer handed over are milestone prizes under
  PRIZES (tcg_ui.c sMilestonePromos: duels won, packs opened, special trainers beaten, the four ELITE FOUR decks,
  the CLEAN SWEEP / PURE ENERGY achievements, booster sets complete), counted from what the collection and the
  achievements already hold so older saves claim theirs at once; claimed bits in TcgCollection.rewards (collection
  format 9). `mp cards stats WINS PACKS SPECIAL_BITS` sets the counters for tests. The card guide (docs/CARD_GUIDE.html,
  tools/card_guide/build.sh: every card of the three games and where it comes from) lists them.
- 1.57.0, the AI's "wait, what?" moves (ygo_ai.c): it reads a card's purpose from its words (Says): an Equip Spell
  goes on its own monster unless it cripples (HarmfulEquip: Paralyzing Potion, Germ Infection, Flint, Snatch Steal...),
  a boost (Boost: Rush Recklessly, Reinforcements) on its own; Pointless keeps back Life Point gains above 6000 LP,
  a field wipe that takes more of its own, an Equip with nothing of the right side, battle tricks (ForBattle:
  Waboku, Negate Attack...) away from a battle, and a boost on its own turn unless in Main Phase 1 it turns a battle
  around. It never chains to its own link (one answer to an attack: Magic Cylinder and Mirror Force aren't both
  spent). A FLIP monster is Flip Summoned when its effect has something to work on. The "second best" slip only
  swaps two close choices on the same side. Scenarios in tools/ygo/test_edo_cards.c ("ai ...").
- 1.57.0, the POKeMON AI (tcg_ai.c): Energy goes only where it brings an attack closer, its own or an Evolution's in
  the hand (EnergyHelps / Unmet; Hydro Pump-style attacks take up to two more), else it stays in the hand; Potion /
  Super Potion only on a hurt Pokemon (Super Potion for 40 or more), Defender on the Active when the opponent has
  Energy, Full Heal on a condition, POKeMON CENTER only when 50+ is healed and two Energy or fewer are lost
  (tools/tcg/test_ai.c). Ratings rerun (tcg_ratings.c, tcg_levels.c, the Yu-Gi-Oh! decks and cards).

## The card audit: every choice is the player's (1.204.6)
The user (2026-11-18): "Audit all current cards to be certain that all card effects work properly" (Electrode's Energy
Spike never let the player pick). Every place the rules chose cards or Pokemon for the player now asks, on the board
(tcg_board.c) and the phone (tcg_flow.c, cpp/tcg_jni.c) alike; the AI makes its own choice (tcg_effects.c
TcgDuel_AiAttackChoices, tcg_ai.c), and an action without the choice falls back to what the rules did before.
- Attacks (TcgDuel_AttackPick, TCG_APICK_*; steps from tcg_flow.c AttackPickSteps after the target / menu): Energy Spike
  (the basic Energy from the deck, then the Pokemon), Gigashock (3 Benched, TCG_SRC_OPP_BENCH) and Earth Wave (2; its GB2 text said "the least HP left", now
  the player's choice: gb2_effects.py TEXT), Call for Family /
  Sprout / Scatter Spores, Energy Conversion / Absorption, Hyper Beam / Whirlpool / Dissolve / Psycho Blast, Microwave,
  Fire Spin's "any Energy", Fireworks / Third Eye, Burning Fire (the Fire Energy from any of your Pokemon after the
  number: TCG_SRC_MY_FIELD_ATTACHED, the picker says which Pokemon each is on), Magnetic Lines (the Defending's basic
  Energy whatever the Bench target: TCG_SRC_DEFENDER_ATTACHED), Rapid Evolution (TCG_F_ATTACK_CARD*).
- Trainers: Rocket's Sneak Attack (their hand looked at, the Trainer chosen: TCG_SRC_OPP_HAND, its minimum drops to 0
  when they hold none), Challenge! (the player's Basic Pokemon; theirs are still the strongest: the opponent can't answer
  inside the player's action).
- Powers as they come into play (TcgFlow_PlaySteps after the space; the action's option has TCG_PLAY_CHOSEN;
  tcg_powers.c TcgPower_OnPlayFrom): Dark Golbat's SNEAK ATTACK and Gengar's POWER OF DARKNESS (target), Dark Slowbro's
  REEL IN and Dark Dragonite's SUMMON MINIONS (selections).
- Kept as they are: the opponent's own choices (Whirlwind and the like, Vine Pull, Challenge!'s other side), random
  ones, identical cards (Salt Water's Water Energy...), Computer Error (draws 5, leaving a card), Helping Hand (the
  Special Condition first, then Poison), Trickery's face-down Prize.
TCG_LINK_VERSION 16. Test tools/tcg/test_picks.c (each through the flow machine, then the rules; the AI's on a full board).

## Rare card foil (1.56.0)

- src/tcg/tcg_foil.c (tcg_foil.h), shared by the three card games: G_Foil(kind, card rect, art rect, seed, frame) and
  G_FoilHalo. Everything is added light (G_FillAdd, SDL_BLENDMODE_ADD), never a color laid over the picture: a soft
  diagonal sheen (three layered widths, eased, brightest midway, then a rest), a few four-point twinkles at hashed
  places, a glint along the name strip (Rares), a light round the edge (Ultra / Secret). Kinds: GLINT, SILVER, GOLD,
  PRISM (pastel hues), COSMOS (POKeMON holos: pale prism and more twinkles), STAR (TRIPLE TRIAD five stars).
- The art rectangle comes from the code that draws each face, in every CARD ART mode: G_CardArtRect (tcg_gfx.c: the
  frame's box, or the printed scan's measured rectangle) and Ygo_CardArtRect (ygo_gfx.c, the same, at the face's
  built size scaled to the drawn one). TRIPLE TRIAD: the card inside a small inset.
- Where: the BINDER grids (POKeMON, Yu-Gi-Oh!), the big card of all three, and the pack reveals (with G_FoilHalo instead of the old
  colored box). Checked by bursts of rendershots (the light's union covers the picture exactly).

## Card AI levels, power ratings and how a match looks (1.49.0)

All three card games now share one idea of difficulty. What the player sees is a word and six pips on the challenge
screen (VERY EASY .. FEARSOME), worked out for the deck under the cursor, with a line under it that takes turns
saying how their cards compare and how they play (`TcgUi_Match`, tcg_ui.c). Ratings are Elo-style numbers and are
never shown.

- **AI levels** (0 BEGINNER, 1 CASUAL, 2 SKILLED, 3 EXPERT). Not "the best move N% of the time": each choice is
  weighed by how much worse it looks than the best one, e^(-loss / T), with T smaller the better the level, so near
  misses are common and blunders rare. On top of that, per-game slips people make: a Trap's moment missed, the
  second-best target, an Evolution or Trainer held for later, the Energy on the second-best Pokémon, the weaker
  attack. The dice come only from what both players can see (never the hidden cards), so a duel replays alike.
  Triple Triad: tt_ai.c (`sTemper`, `TtAi_View` turns cards it can't see into stand-ins as strong as what it has
  seen). Yu-Gi-Oh!: ygo_ai.c `YgoDuel_AiAnswerLevel`. Pokémon: tcg_ai.c `TcgDuel_AiActionLevel` (level 3 is the old
  AI exactly, so tcg_ratings.c stays valid).
- **Who plays at which level**: special players 3; ordinary ones by badges (1 early, 2 from 4 badges), some a level
  looser; the CARD CLUB lessons 0. When CARD SCALING can't find a deck/hand strong enough (badge caps), an ordinary
  player plays a level better instead (SKILLED at most).
- **Fitting (CARD SCALING)**: the player counts as the SKILLED level plus their own record (skill, per save: TT tag
  TAG_SKILL, .ygo format 5, TCG's existing one). Target = player - favor - their level's give-away, favor +35 for
  ordinary players (about 55% for the player), -35 for special ones (45%), -70 for the CARD QUEEN (40%). TT:
  `Tt_FitOpponentHand` (tt_hands.c; other regions' cards when the home region's can't come close; TT favors since
  1.49.1 below), YGO:
  `Ygo_FitOpponent` (ygo_field.c; Game Boy decks up to the badge quarter, or the themed deck's closest tier), TCG:
  `Tcg_FitOpponent` (tcg_field.c). The challenge screen refits for the deck picked (TT keeps the hand under OPEN).
- **Triple Triad SAME / PLUS (1.49.1)**: the COMBO starts only from the cards SAME or PLUS took, and each wave only from
  the cards the last wave took (tt_duel.c; before, the placed card's own plain captures comboed too: one PLUS could
  flip most of the board). The AI has SAME and PLUS in mind for a move 75 / 55 / 35 / 15% of the time by level
  (tt_ai.c sSeesRules: otherwise it plans without them; the rules still apply to what it plays). Level give-aways are
  measured for four kinds of table (hidden / OPEN, with or without SAME / PLUS); under SAME / PLUS the player counts as
  CASUAL (people miss those sums far more than the AI levels do). Favors: special players -20, the CARD QUEEN -35. A
  special player whose gentlest hand with their five-star card is still well above the player leads with a four-star.
- **Triple Triad RANDOM**: both hands dealt fair: yours from your cards as close to their usual hand as 48 deals come,
  theirs from their region's cards as close to yours (`Tt_DealFair`, `Tt_DealRegion`).
- **Power ratings**, regenerated by tools (rerun after rules / AI / card changes):
  - TT `tools/tt/rate_cards.sh`: every card from 30000 AI games with random hands (a hand = its cards' average),
    pulled toward its stars; level give-aways hidden and OPEN apart (`gTtLevelRating`, `gTtLevelRatingOpen`);
    `rate_cards audit N` plays every region's rules at every badge tier, the CARD QUEEN and RANDOM, before and now:
    docs/audit_tt.txt.
  - YGO `tools/ygo/rate_cards.sh` (after rate_npc_decks.sh): every card's worth as three copies in the median and a
    strong Game Boy deck against the deck without them, blended with its Forbidden & Limited history (Stairway's 2003
    list and GOAT's 2005 explicit entries first, today's TCG/OCG/Traditional less); a deck's rating is read from its
    cards (`Ygo_DeckRating`, fitted to the Game Boy decks' measured ratings): docs/audit_ygo.txt.
  - TCG `tools/tcg/rate_cards.sh`: levels (src/tcg/tcg_levels.c) and every card's worth in the median Game Boy deck
    of its type (an Evolution with its stages; cards already there four times measured by taking them out), blended
    with the 1999-2000 tournament staples: docs/audit_tcg.txt. Decks themselves stay rated by AI duels
    (`TcgScale_RateDeck`, live for the hovered deck: about 30 ms, cached).
- **Shuffling**: every card game's duel seed is stirred with the clock (`Tcg_DuelSeed`; scripted tests keep theirs).
  EDOPro never shuffles a Deck itself: ygo_edo.c `Start` shuffles each from the seed (1.48.2).

## The Yu-Gi-Oh! AI reads what its cards do (1.220.0)

The user, 2026-11-24, after Demise, King of Armageddon paid 2000 LP again and again with its effect negated by
Witchcrafter Madame Verre: "Being able to blow yourself up isn't a glitch, but the AI shouldn't choose to do it ...
scour Yugioh wikis to check out card effects ... use its cards intelligently to ensure hand and card advantage on the
field ... Skill level and ELO should be a factor."

- **The engine is right to offer it**: by the rulings a negated monster can still activate its effect (the cost is
  paid, the effect does nothing), so EDOPro offers it and the player may still do it. The AI never does.
- **Yugipedia's tags**: every card page carries search tags that say whose cards an effect touches ("Destroys your
  opponent's Monster Cards" against "Destroys Monster Cards"), what it costs ("You discard for cost", "Pays Life Points
  for cost", "Tributes for cost") and what it gains ("You draw cards", "Adds from Deck to hand", "Special Summons from
  your Graveyard"). tools/ygo/fetch_ai_tags.py reads them tag by tag (each tag's cards by password, cached in
  tools/ygo/.cache/yugipedia/ai_tags) into tools/ygo/ai_tags.json; tools/ygo/gen_ai_tags.py maps them to AT_* bits in
  src/ygo/ygo_ai_tags.h (included by ygo_ai.c only, so no build list changes). Rerun both for new cards.
- **Outcome** (ygo_ai.c): what an effect brings in card worth (a card about 1000): the cards it takes from each side
  ("destroy all" counts the whole field, "other" spares the card itself, one target counts the best of theirs), cards
  drawn ("draw 2"), searched ("add up to 2"), brought back (Monster Reborn counts the best monster in reach), negations
  when the opponent is acting, burn (a lethal one wins), less its costs: Life Points by how much is left (LpWorth:
  little from 8000, a card when it halves them, ruinous near the end), discards, Tributes, itself, and a spent Spell or
  Trap. What both players draw or discard alike counts for its own side only (the Deck plays it for that).
- **A loss only when sure**: a negated card's effect on the field; a whole-field wipe that takes more of its own than
  theirs (Dark Hole, Demise, Torrential Tribute, Heavy Storm); removal with only its own cards to pick (Mystical Space
  Typhoon on its own Set card); a ruinous Life Point cost. Those are never played, at any level, in the Main Phase, in
  a chain or at "use this effect?". Anything else the tags can't pin to one effect (cards of several effects, coins and
  dice, effects nothing recognises) is played as before: the tags are the whole card's.
- **By level**: Idle's score for an effect is 900 + Outcome / 4 (draws and big swings first); Reckon adds noise by level
  (EXPERT exact, SKILLED +-150, CASUAL +-350, BEGINNER +-600), so lower levels order their plays more roughly. The
  level is the one CARD SCALING gives a duelist from the player's rating and theirs (ordinary duelists by badges, a
  level up when no deck reaches the target: "Card AI levels" above).
- **Checked**: test_edo_cards "demise and verre" (Verre is offered against Demise; once negated, no level activates
  Demise again); a new-vs-old harness over the NPC pool (old AI built from git with renamed entry points).
- **Misplays by who they are** (the user, 2026-11-24, after 1.220.0: "I still think they should misplay ... children
  should misplay more often than adults, maybe even comically so, depending on ELO"): `Ygo_Misplays(level, age, elo)`
  gives a duelist's chance, at each such moment, of the play a careful one wouldn't make (the sure losses above, a weak
  monster Summoned face up into a stronger one, an attack it can't win, a Trap sprung at nothing, the wrong
  position): by level 45 / 20 / 6 / 0%, a child x1.6, a grown-up x0.6 (teens as is), +12 / +6 for a rating under
  1350 / 1450, a quarter / half off over 1650 / 1750, at most 80%; the best (level 3) never. A child at level 0-1 under
  1600 is comical: its misplays come gleefully (scored over its sensible plays) and now and then it turns a choice on
  its head (its removal on its own monster). Age: YgoOpponent.age from the look's voice (QUOTE_VOICE_KID: a child;
  the TEEN townsfolk: teens; the rest grown-ups); ygo_ui.c plays the opponent through `YgoDuel_AiAnswerAs`;
  `YgoDuel_AiAnswerLevel` keeps a level's own grown-up rate (30 / 12 / 4 / 0%); the rating tools' level 3 is
  unchanged. Measured over 800 duels at level 1 and rating 1300 against 1.219's AI: a grown-up 385-361, a child 369-376.

## Triple Triad: HOENN's rules from the room host (1.49.2)

Online in a room someone else made, HOENN's Triple Triad rules are the host's: every region's rules and TRADE RULE,
where the CARD QUEEN is and since when (tt_integration.c, type 15 on the card games' relay, TCG_LINK_VERSION 14). The
host sends them to everyone whenever they change, every five seconds and at once to someone new (the collection is
loaded for it even if the case was never opened). A friend's collection holds the host's HOENN while in the room; its
own is kept aside and written to the save instead (`WorldForSave`), and comes back when the room or the host is gone.
What changes in a friend's game (a rule spread or abolished on a challenge, a CARD QUEEN favor, a paid journey) is
found by comparing with the host's last word and sent to the host, who takes it and passes it on. The CARD QUEEN only
moves by herself in the host's game (tt_field.c QueenDrift). Carried rules and GAMES PLAYED HERE stay each player's.
`mp tt world` prints HOENN as the game sees it; test tt_world.

## JOHTO and KANTO (1.60.0)
The plan is docs/REGIONS_PLAN.md; the content is Moemon Quetzal's (quetzal_rip/, capped to Gen 4: quetzal_rip/gen4),
brought in by tools/quetzal_port/ (import.py: maps, layouts, tilesets, scripts, constants; gen_*.py: items, sprites,
music, trainers, wild, statics, heal locations, town maps, menus, Gen 3 stand-ins, card look-alikes). Re-run
`python3 tools/quetzal_port/import.py --force` after changing the importer: its output is deterministic.
- Region of a map: its group (MP_Region_OfGroup: Johto 34-35, Kanto 36-39). src/mp/mp_region.c keeps flags
  0x1000-0x3FFF, vars 0x5000-0x52FF and struct RegionState in "<save>.region" (format 3: chunks for the other regions'
  PC boxes, the GLOBAL PC and the levels per region). The save itself is unchanged.
- Engine: FRLG-style 640-tile primaries (Tileset.isFrlg), 16-bit object graphics ids (OBJ_GFX_ID; Quetzal's sprites
  from 0x100 with palettes by tag, PALSLOT_QZ), 16-bit map sections (Johto's are MAPSEC_JOHTO_* 0x100+; a Pokémon met
  there has MET_GAME 14), Quetzal's script commands 0xE3-0xF5 (src/qz_port.c) and specials (src/qz_specials.c; the
  rest log and do nothing: src/qz_specials_stub.c), its own multichoice menus as MULTI_QZ_* (ids 117+).
- Travel: QzGetReachableRegionsMask / QzTravelToRegion (League beaten + S.S. TICKET; the MAGNET TRAIN with
  VAR_0x8007 = 0x7A), customs EventScript_RegionCustoms (data/scripts/mp_region.inc), MP_Region_Travel swaps the
  personal PC and fits levels (MP_Region_FitBoxMon: Lv 5 the first time); entering another region on foot does the
  same (MP_Region_OnMapLoaded). First trips go to MP_Region_GoToStartHouse.
- New game: PROF. BIRCH's region question (main_menu.c), MP_Region_StartNewGame; harness MOEMON_DEBUG_REGION=N.
- After a League (1.61.4): GameClear (post_battle_event_funcs.c) calls MP_Region_LeagueLevels: every Pokemon with a
  level record in that region takes its best EXP in every region it has been in (party, own boxes, GLOBAL PC, away
  PCs); a region it hasn't been to still starts it at Lv 5 (the user's rule). The credits end in credits.c
  Task_CreditsSoftReset: the save is loaded again (LoadGameSave, region sidecar too) and CB2_ContinueSavedGame, no
  title screen and no exit (co-op stays connected; only an unreadable save still resets). Tests region_chain_* from
  tools/test/gen_region_chain.py (checked by check_region_chain.py: badges, League, credits, customs keeping the Lv 70
  one, Lv 5 on arrival, the best level after the League, the GLOBAL PC linked only where cleared), region_hof*,
  hoenn_national_dex (HOENN's POKeDEX comes with the NATIONAL DEX; older saves get it on loading).
- Co-op with JOHTO's / KANTO's trainers (1.61.4): their ids are FIRST_QZ_TRAINER (864) on, past TRAINERS_COUNT, and
  every co-op check used to stop at TRAINERS_COUNT (no MPR_COOP_BATTLING: friends couldn't JOIN; no badge for a
  friend; trainer names / classes as TRAINER_NONE). IS_REAL_TRAINER (constants/trainers.h) / MP_IsRealTrainer take
  both ranges. Their classes are HOENN's numbers (LEADER 32, ELITE_FOUR 31, CHAMPION 38, RIVAL 50), so the joining
  rules (no E4 / Champion) and boss boosts hold; QZ_RIVAL / QZ_TEAM_ROCKET / QZ_ROCKET_ADMIN are story trainers too.
  Gym leaders: mp_coop.c sQzGymLeaders (both teams of each JOHTO leader, KANTO's eight: badge flag and the script that
  follows the first battle, for a friend who joined). gDisplayedStringBattle is 1024 (was 300: BROCK's 340-letter
  defeat speech overran it, harmless alone, a crash in co-op as it hit gBattleMsgDataPtr); the speech sent to friends
  (240 bytes, in the protocol) is cut at a whole paragraph by MP_TextFitLength. Tests join_gym_johto (FALKNER),
  join_gym_kanto (BROCK).
- Generations per region: HOENN Gen 1-3, JOHTO / KANTO Gen 1-2 (gMpGenSetting raises them; MP_Gen_Cap / Allowed /
  StandIn; Johto / Kanto tables swap to the Gen 2 cap: MP_Region_WildInfo / TrainerData, tools/quetzal_port/gen_gen2.py;
  evolutions into a later generation wait: GetEvolutionTargetSpecies).
- Town map / Fly: region_map.c sShownMap (QZMAP_*), data src/data/region_map/qz_region_maps.h.
- Card games: Tcg_LookGfx (Quetzal sprites -> Kai look-alikes), TT_REGION_JOHTO / KANTO, KAI_PEOPLE in import.py.
- Co-op: MPR_RULES' last byte is the host's region; a player elsewhere leaves (protocol 66).
- Items stay in their region (1.101.0, the user: "players cannot take items to other regions EXCEPT for items
  designated as being able to be brought, such as the Devices"): customs (qz_specials.c TravelNow, MP_RegionGateCross)
  calls mp_region.c MP_Region_SendLuggage: every BAG item outside the KEY ITEMS pocket goes to the GLOBAL PC's items
  (chunk "GITM", 512 slots of up to 999; what can't fit stays in the BAG), with EventScript_RegionLuggage's "luggage is
  far too heavy" line when there is any. Each region keeps its own item PC (pcItems swapped in MP_Region_Travel like
  the PC boxes, chunks "PI0 ".. "PI3 "). Opening the item PC (player_pc.c PlayerPC_ItemStorage) in a region whose
  LEAGUE is beaten hands the GLOBAL PC's items over, as many as fit (MP_Region_DeliverGlobalItems). Test
  region_luggage (harness `mp pcadd`, `mp pcqty`, `mp globalitems [deliver]`).
- Only the host leads the way (1.101.0, the user: "only the host can change regions; everyone is warped to the host,
  picks one Pokémon, and boards the ship"): qz_specials.c MP_RegionTripAllowed (FALSE for a friend in someone's room)
  stops the boats, the MAGNET TRAIN (EventScript_RegionCustoms) and the VICTORY ROAD gates (a step back, as when
  closed), and QzTravelToRegion / MP_RegionGateCross refuse too. When the host travels, each friend runs
  EventScript_RegionFollowHost (mp_main.c): where the host sails, the customs pick of the one POKéMON who comes (B: the
  first), then MP_RegionFollowNow: the same voyage to the same port. No room in the GLOBAL PC: they stay and leave the
  room (MP_Region_FollowFailed). The customs pick waits for the party menu now (`waitstate`; before, the region's
  number was taken as the party slot). Tests region_coop_follow (harness `mp tripok`, `waitfor partymenu`).
- Harness: mp gensetting N / regioninfo / regionclear R / regionreload / wildroll N / pcmenu / setvar ID V; waitfor multichoice.
- Tests: region_walk, region_fly, region_travel, region_globalpc, region_gens, region_starter, region_newgame,
  region_train, region_coop.
- Bug-Catching Contest (1.61.1, Crystal's rules since 1.111.0: "The audit's batch L"): src/qz_bugcontest.c (SAVE and
  autosave off while it runs; QzBugContest_FieldCheck in DoCB1_Overworld ends it). Tests qz_bugcontest,
  johto_bugcontest_crystal.
- RUINS OF ALPH puzzles (1.61.1): src/qz_alphpuzzle.c (6x6 board, 16 pieces cut from the species' front picture;
  MOEMON_ALPH_EASY). Test qz_alph_puzzle.
- LEAGUE credits (1.61.1): QzDoCredits / QzAfterCreditsReset; post_battle_event_funcs.c GameClear is region-aware
  (JOHTO / KANTO never set HOENN's FLAG_SYS_GAME_CLEAR; CONTINUE in NEW BARK / PALLET). Test region_hof.
- What may battle at GEN 3 in JOHTO / KANTO: never below Gen 3 (mp_region.c UseCap); the regions' Gen 2 cap is for
  their wild / trainer pools only.
- Later generations on the maps (1.61.2): the Gen 4 cap hid every Gen 5-9 overworld POKéMON with FLAG_QZ_GEN_CAPPED;
  tools/quetzal_port/gen_later_objects.py puts Quetzal's flags back and writes src/data/qz_later_objects.h, which
  MP_Gen_ObjectHidden (event_object_movement.c spawn checks) uses to hide each until its GENERATION. gen_static.py
  reads Kai's species list as it is now (216 statics). Rerun both after import.py. Test region_later_mons.
  Quetzal's KANTO statics each have their own availability condition (its KantoStaticEncountersRefresh switch);
  RefreshStatics only shows what isn't done, plus MELOETTA's (after the CHANSEY Dance, FLAG_QZ_0x2924).
- Graphics variables (1.61.2): Quetzal's scripts store its own graphics ids in VAR 0x4010 (VAR_QZ_0x4010), or 0x513E on
  VIRIDIAN / BIRTH ISLAND / FUCHSIA; event_data.c QzVarGraphicsId maps them through src/data/object_events/qz_gfx_ids.h
  (gen_objects.py). Sprites only scripts name come from tools/quetzal_rip/var_sprites.py ROM; they're imported last so
  older graphics ids never move.
- FireRed's `textcolor COLOR` (1.61.2) has its own handler that skips the color: as nop1 the color ran as a command
  (2 = end, 3 = return) and cut 41 KANTO scripts short (the S.S. ANNE captain, OAK's LAB...). check_scripts.py fails on
  any used command with arguments mapped to nop / nop1. Test qz_textcolor.
- MELOETTA's CHANSEY Dance (1.61.2): QzSevaultHouseEventEligibility (Quetzal's rule). Test qz_meloetta_dance.
- The DARKRAI dreams: CRESSELIA caught, DARKRAI not. JOHTO: the bed at home (QzDreamEventEligibility: 1 first time,
  2 when a beaten DARKRAI waits again; sleeping during the dream wakes you), FLAG_QZ_0x1425 = dreaming, DARKRAI in DARK
  CAVE's BLACKTHORN side, QzEndDreamEvent after its battle. KANTO (after its LEAGUE): the S.S. ANNE cabin's bed,
  FLAG_QZ_0x292B, DARKRAI in the room; QzSSAnneRoom6OnResume ends a dream whose DARKRAI is done. RefreshStatics shows
  DARKRAI only in its dream. Tests qz_dream, qz_dream_kanto.
- PALLET's bed: ARCEUS appears once to a full team at Lv 100 after KANTO's LEAGUE (QzPalletPostgameEventEligibility).
- The S.S. ANNE's truck: a Lv 100 NIDOKING leading with STRENGTH after KANTO's LEAGUE, MEW not caught
  (QzSSAnneExteriorEventCheck); ShiftTruck moves its metatiles (Quetzal's own: layout columns 55-57, rows 1-3);
  FLAG_QZ_0x2931 keeps it moved; MEW's static shows only then. Test qz_mew_truck.
- HEADBUTT and ROCK SMASH: Quetzal's 5-slot ROCK SMASH table (src/data/wild_headbutt_qz.h; its maps' own
  rockSmashMonsInfo are empty) feeds ROCK SMASH where a map has no rock table and HEADBUTT on trees: A facing a tree
  while a party POKeMON knows HEADBUTT (field_control_avatar.c -> EventScript_QzHeadbuttTree; wild_encounter.c
  MP_Headbutt_IsTree / MP_HeadbuttWildEncounter; slots 50/15/15/10/10, the table's rate as a percent, species the
  GENERATION shows). Trees: tools/quetzal_port/gen_headbutt_trees.py (per outdoor map, its unwalkable tree-colored
  metatiles; --show draws them). Test qz_headbutt.
- Badge marts: Quetzal's `pokemart 0` sells one of nine lists by the region's badge count (src/data/qz_badge_marts.h
  from quetzal_rip/data/badge_marts.json: tools/quetzal_rip/badge_marts.py ROM, tools/quetzal_port/gen_badge_marts.py;
  shop.c MP_ShopItems takes NULL as that). It crashed every JOHTO mart clerk before 1.62.
- The cuttable trees and breakable rocks get Emerald's obstacle animations (gen_objects.py OBSTACLE_ANIMS: JOHTO's
  82 / 86, KANTO's FireRed 16127 / 16190): with plain still animations CUT and ROCK SMASH crashed. FireRed's nurse
  (16170) keeps her 10th frame and Emerald's nurse animation: KANTO's nurses bow (nurse_joy_bow), and without the
  frame the heal script waited forever (test qz_nurse_kanto).
- In-game trades in JOHTO / KANTO are Quetzal's 17 (src/data/qz_ingame_trades.h from tools/quetzal_port/gen_trades.py,
  trade.c InGameTrade); Emerald's table of four was read past its end and crashed. Test qz_trade. The trade screen's
  VBlank no longer touches its freed data (every in-game trade could crash on a PC).
- A shop item without a price (KURT's Apricorn balls had none) no longer divides by zero; they cost 300 (DREAM BALL
  and METEORITE 1000).
- Borders: KANTO's seven FireRed layouts with 3x2 borders (VIRIDIAN FOREST, the SAFARI ZONE, BERRY FOREST, PATTERN
  BUSH) repeat them 3 wide (fieldmap.c GetBorderBlockAt); every other map's border is 2x2.
- Doors: KANTO's are FireRed's (src/data/frlg_doors.h). JOHTO's are Quetzal's own (1.83.0): its door table at ROM
  0x952148 (FireRed's format, 19 one-metatile doors, read next to Emerald's at 0x951EC0) plus FireRed's tall doors at
  0x952358, ripped by tools/quetzal_rip/rip_doors.py QUETZAL_ROM into quetzal_rip/doors/ and src/data/qz_doors.h;
  mp_frlgdoor.c Find looks a JOHTO door up there by metatile, and a door tile it doesn't list opens without an
  animation, as in Quetzal (the frames once made from the closed door, all rising, are gone). Test johto_doors.
- Triple Triad sellers in JOHTO / KANTO stock what MAUVILLE's / LILYCOVE's do (Tt_PoolOf, as their players' hands):
  gTtSellerStock has HOENN's eight shelves only, and the seller crashed on the missing ones.
- Quetzal's system flags (FireRed's, from 0xA50) that the engine reads are Emerald's own (constants/qz_port.h, from
  import.py QZ_SYS_FLAGS): 0xA78 POKéMON received, 0xA79 POKéDEX, 0xAA1 STRENGTH in use, 0xAD8 RUNNING SHOES. They
  sat in the region flags (0x2A05/06/08/0A), so a JOHTO / KANTO new game had no POKéMON / POKéDEX in the START menu
  and couldn't run; mp_region.c MoveQuetzalSystemFlags moves a save's old copies (test story_johto checks them).
- STRENGTH: JOHTO's / KANTO's boulders are Quetzal's sprites (OBJ_EVENT_GFX_QZ_87, QZ_16186); fldeff_rocksmash.c
  MP_ObstacleGfxIs counts them (and Quetzal's rocks and trees) as Emerald's for the push and the party menu's field
  moves. FireRed's boulder switches (step triggers waiting for 99: VICTORY ROAD, the TANOBY KEY) run when a pushed
  boulder stops on them (field_control_avatar.c TryRunBoulderSwitchScript, from FireRed's
  HandleBoulderActivateVictoryRoadSwitch). Test qz_strength (harness mp objat X Y, mp boulderswitch X Y).
- GOLDENROD's department store elevator was Quetzal's own code (its panel had no script, and each floor's door warp
  sat a row above the door): EventScript_GoldenrodElevator + qz_specials.c QzGoldenrodElevatorMenu / Go list B1F-6F
  and set the elevator's way out; the floors' warps are on the doors (9, 4), B1F got one at (10, 6). Quetzal's
  arrival scene (VAR 0x5015 = 1) isn't used. Test qz_goldenrod_elevator.
- Ripped scripts that call Quetzal's own code by ROM address (callnative / gotonative 0x08xxxxxx: ICE PATH's palette
  save, FIVE ISLAND's quest-log save, BILL's teleporter wait, GOLDENROD's elevator arrival) are skipped (scrcmd.c
  IsGbaRomAddress): they crashed the game. Quetzal's movement type 0x64 (the DANCE THEATER leader's spin) is
  ROTATE_COUNTERCLOCKWISE; any other type past Emerald's table stands (scrcmd.c, and object spawns guard it): the
  theater crashed on every visit after its scene. Test qz_dance_theater.
- Story triggers: tools/quetzal_port/story_vars.py (run by regress.sh) checks every JOHTO / KANTO step trigger and frame
  script waits for a value some script or the code sets (KNOWN lists the ones that rightly don't, checked against
  the ROM); tools/test/story_sweep.sh fires each trigger in the game (its variable set, the player stepping on it)
  and reports any that hold the player, don't start or don't move their variable on (harness mp sweepmark).
- JOHTO's TEAM ROCKET HIDEOUT B2F: LANCE fights beside the player against ARIANA and a grunt. Quetzal's special battle
  12 (battle_tower.c DoSpecialTrainerBattle: a multi battle with an in-game partner, TRAINER_QZ_PARTNER standing in
  for any Quetzal partner: its name, class and picture come from gTrainers[sQzPartnerTrainer]; the partner's team is
  built in party slots 3-5 by MP_CreateTrainerPartyAt). QzBackupPartyForOptionBattle is Emerald's
  ChooseHalfPartyForBattle (pick 1-3). Quetzal's script never calls LoadPlayerParty after the battle, so the battle's
  end (HandleSpecialTrainerBattleEnd case 12) puts the picked Pokemon back in their own slots and the rest of the party
  with them, as Emerald's STEVEN script does with frontier_saveparty + LoadPlayerParty. Test story_rocket_lance.
  (The test-only MOEMON_TEST_FOE_HP1 used to write six Pokemon from the second trainer's slot 3, past the enemy party
  into the player's: it now stops at the trainer's own team.)
  LANCE is shown from behind like STEVEN (MP_PartnerShowsBack / MP_PartnerBackPic in battle_tower.c: a partner
  listed in sQzPartnerLooks gets its LOOK's back picture, mp_avatar.c MP_Avatar_NamedBackPic, in the Triple Battle
  second ally's slot, free when no friend is in the battle); any other partner keeps the Frontier layout.
- (1.68.1: it never begins any more, the user's "Quetzal's fan additions aren't wanted": QzGiovanniStoryCanStart is
  always FALSE and GIOVANNI isn't at TOHJO FALLS; a save already in it, VAR 0x506C set and 0x1319 not, can still see
  it through by TOHJO's radio: GiovanniStoryBegun; test story_giovanni. What follows is how it works.)
- GIOVANNI's alternate past (JOHTO postgame; qz_specials.c, Quetzal's specials 693-703 and 792 read from its ROM -
  note Emerald's order FlagSet 0x80E4788, FlagToggle, FlagClear 0x80E47D8, FlagGet 0x80E4800; earlier notes had Set /
  Clear swapped): GIOVANNI at TOHJO FALLS asks a player in Team Rocket's colors (mp_avatar.c
  MP_Avatar_LocalIsTeamRocket: the GIOVANNI, ROCKET GRUNT, JESSIE and JAMES LOOKs, as Quetzal asks for its Rocket
  characters; the LOOK isn't changed) with CELEBI leading (its ILEX FOREST encounter done, 0x11FA), JOHTO's League beaten,
  no dream and no friends in the room. FLAG 0x1318 = in the past, 0x1319 = done, VAR 0x506C = the step (5, 1 after the
  RADIO TOWER battle, 2 after home, 3 after SILVER, 4 done), 0x5076 = the scene to play. Special battles 13 (beside
  GIOVANNI against ETHAN) and 14 (beside SILVER against GIOVANNI) are multi battles against ONE trainer: Emerald's
  two-opponent multi with the same trainer in both slots (battle_main.c MP_QzSoloMulti: the whole team, the back half in
  the second slot; one picture, one intro line, one defeat and prize); partners from the LOOKs' back pictures; the
  party comes back after (HandleSpecialTrainerBattleEnd). 693 refreshes who stands where on every JOHTO map load.
  The ARCEUS chamber's item (700) wants six level 100 legendaries and every other JOHTO / KANTO legendary caught or beaten
  at the GENERATION. Tests story_giovanni (the whole story), story_giovanni_no. Test-only MOEMON_TEST_FOE_WEAK: foes'
  Attack / Sp. Atk at 1 too.
- BILL's time travel (Quetzal's JOHTO postgame trip to a "possible future" playing as CELEBI, after giving BILL a
  MAGEARNA) is removed, the user's call: BILL's house keeps its people and BILL his ROTOM gift and chat (his
  time-travel menu, the passage object and its scenes are gone), GOLDENROD lost its phone call about it, and Quetzal's
  ten QzTimeTravel* specials and johto_shared.inc's time-travel scripts are gone (data/qz_specials.inc too). If
  tools/quetzal_port/import.py runs again they come back: remove them again. Test qz_bill_house.
- TEAM PADDING (FILL) and the GENERATION: the extra Moemon (mp_coop.c PickFillerSpecies, at a co-op battle's start or
  when a friend joins one) is never past the GENERATION or the region's cap (MP_Gen_SealedSpecies / MP_Gen_Allowed);
  a player saw REUNICLUS at GEN 3. Level scaling's trainer evolutions stop before a sealed species too
  (mp_levelscale.c MP_LevelScale_Evolve). Test coop_fill_gen3 (tools/test/check_fill_gen.py reads the padded team).
- A special that is done when it returns (a JOHTO / KANTO special with nothing to wait for, every stub) calls
  ScriptContext_Enable at once; Emerald's waitstate right after it then stopped the script for good (S.S. ANNE's
  departure froze the player on the dock). ScrCmd_special / specialvar note when the special enabled the script
  (script.c gMpScriptEnables) and a waitstate that is the very next command goes on (scrcmd.c). Stubs answer
  VAR_RESULT 0, the "not available" path of every caller. Test story_ssanne.
- KANTO's TRAINER TOWER records sign: FireRed's ShowLinkBattleRecords with VAR_0x8004 = 1 is its tower's records
  screen; Emerald's TRAINER HILL records stand in (battle_records.c; test qz_tower_records). FireRed's list kept open
  after a choice (CERULEAN's badge describer) took no input once drawn again: QzReturnToListMenu now also calls
  ScrollableMultichoice_TryReturnToList (test qz_list_return). The NPC sweep's menus that ignore B (CELADON's
  department store clerks, the condominium roof's notice) close with their EXIT row, as in Quetzal.
- SAFFRON's MAGNET TRAIN counter: an attendant by the POKeMON CENTER (data/maps/Kanto_SaffronCity/map.json, added
  after the import: put it back if import.py runs again) runs EventScript_MagnetTrainSaffron to GOLDENROD once KANTO's
  League is beaten (QzTravelToRegion's train lands at the other city's POKeMON CENTER). Test region_train_saffron.
- The host's trip takes the room along: MPR_RULES carry the host's region as the trip sets off (gRegionState.current;
  the warp lands later); a friend already in the room who hears a new region from the same host follows when free
  (mp_main.c sFollowRegion -> qz_specials.c MP_Region_FollowHost: customs keeps their first POKeMON, the port or the
  first town the first time); with no room in the GLOBAL PC they leave as before. Harness `mp travel R`. Test
  region_coop_follow.
- A region's first arrival (its new game or the first trip there) runs Quetzal's setup: the people and objects that
  start hidden and a few story variables, then its guard flag (JOHTO 0x1422, KANTO 0x2269), plus a flag on every
  arrival (mp_region.c MP_Region_Arrive; data src/data/qz_region_init.h from tools/quetzal_rip/region_init.py ROM ->
  quetzal_rip/data/region_init.json -> tools/quetzal_port/gen_region_init.py). Saves already under way aren't touched.
- QzGiovanniStoryUpdateFlags (Quetzal's special 693) runs on every JOHTO warp (MP_Region_OnMapLoaded), as Quetzal's
  map loading does: it keeps GIOVANNI's-story people and ELM's lab's ARCEUS hidden (they stood there from 1.60).
- Not ported yet: Quetzal's per-legendary unlock conditions (special 704's kind switch at 0x082AA38C, 45 kinds;
  KANTO's at 0x082AE79C): RefreshStatics shows every one not yet caught or beaten after the LEAGUE (save MELOETTA,
  DARKRAI, MEW's; 1.61.6: PreLeagueLegend's before it).
- Cross-region trips: tools/test/gen_region_trips.py writes region_trip_<from>_<to> (all six, there and back by the
  real clerks). story_johto plays JOHTO's opening (house, MOM, ELM, the starter); harness mp getvar.
- tools/test/npc_sweep.sh talks to every person and reads every sign on every map (harness `mp sweepnote`); it
  reports crashes, hangs, scripts still holding the player and stubs reached.
- Not done yet: FRLG door animations, 3x2 map
  borders, the sightseeing walk on a first arrival, everyone following the host on a trip,
  per-region co-op shared PCs. The plan for what's left: docs/HANDOFF_REGIONS_GENS.md.

## Gens 5-9 and GENERATION (1.61.0)
- Cries (1.61.5): PlayCryInternal reads any of the cry tables' 128-entry blocks (it stopped at block 3, so cry ids
  512 and up, most of Gens 5-9, played nothing; MP_CRY_COUNT from the table labels; `mp crycheck`, test cry_all).
  The Gen 4-9 cries are their newest (tools/moemon_cries/fetch_cries.py from github.com/PokeAPI/cries
  latest/<id>.ogg, mapped by the cry file names; gba_cries.py: silence trimmed, 80 Hz - 4.4 kHz, 10512 Hz like
  Gen 3, the loud part's RMS matched to the Gen 3 cries' median with soft peaks, 8-bit; the build packs them with
  wav2agb -c). Rerun both after adding a species' cry.
Pokémon 494-1025 (species 519-1050: VICTINI..PECHARUNT; the EGG is 1051 and Unown's letters follow), moves 468-847,
abilities 125-311, items 508-552 and the FAIRY type (18), from pokeemerald-expansion's data and Moemon Quetzal's art.
Old saves need nothing: eggs and Unown keep their real species in the save.
- Data generators: tools/moemon_gen58/ (moves: expansion_moves.py -> moves.json, gen_moves.py; per-move effect data
  gen_effect_data.py -> src/data/battle_moves_gen59_data.h; effect scripts gen_effect_scripts.py ->
  data/battle_scripts_gen58.inc) and tools/moemon_gen59/ (gen_species.py --expansion DIR [--rom QUETZAL]:
  species, learnsets, evolutions, dex, cries, graphics; gen_abilities.py, gen_items.py, gen_dex_orders.py).
  Gen 8-9 sprites have one frame in the expansion: gen_species.py stacks it twice for anim_front.png.
- Sizes past the old limits: abilities are u16 everywhere (BattlePokemon, SpeciesInfo, battle message buffers:
  PREPARE_ABILITY_BUFFER writes two bytes), level-up learnsets are u32 (LEVEL_UP_MOVE(lvl, move) = lvl << 16 | move).
  The HALL OF FAME's 9-bit species keep their high bits in the save's free space after the 50 teams (hall_of_fame.c
  HofSpecies; zero in old saves), and a co-op Hall of Fame team is 126 bytes.
- Battles (src/battle_gen59.c, include/battle_gen59.h): Gen 4's hooks call in (MP_Gen59_MovePower, AttackStats,
  FinalDamage, MoveType, IsPhysical, the field end of turn, arrival, move end). Most moves are data: gGen59Moves holds
  their stat changes on the user and target (with chances) and secondary status, worked through by the generic
  scripts (BattleScript_G59StatusMove / G59Hit / G59TwoTurns / G59Heal* / G59PayHpStats...) with `gen4 G59_*` modes.
  Per-effect code: power formulas (HEAVY SLAM, ELECTRO BALL, STORED POWER, HEX, ACROBATICS, RAGE FIST, LAST
  RESPECTS...), PSYSHOCK / FOUL PLAY / BODY PRESS stats, always-crit moves, terrains (5 turns; boosts, GRASSY healing,
  MISTY / ELECTRIC blocking status), WONDER / MAGIC ROOM, AURORA VEIL, STICKY WEB, type and ability moves, healing
  moves, SMACK DOWN, SALT CURE... Messages are gGen59StringIds (STRINGID_G59_* after Gen 4's, printfromtable, so
  co-op screens print the same).
- Abilities: the SURGES, INTREPID SWORD / DAUNTLESS SHIELD on arrival (MP_Gen59_SwitchInAbility), MOXIE / BEAST BOOST,
  PRANKSTER / GALE WINGS / TRIAGE priority (MP_Gen59_Priority in GetWhoStrikesFirst), SAND RUSH / SLUSH RUSH / SURGE
  SURFER, PROTEAN / LIBERO, the -ATE abilities, STRONG JAW / MEGA LAUNCHER / SHARPNESS, TOUGH CLAWS, SHEER FORCE,
  MULTISCALE, FLUFFY, REGENERATOR, IRON BARBS... Items: ASSAULT VEST, ROCKY HELMET, AIR BALLOON, WEAKNESS POLICY,
  HEAVY-DUTY BOOTS, ABSORB BULB / CELL BATTERY / SNOWBALL, PIXIE PLATE, FAIRY FEATHER, FLOAT STONE.
- Followers: Quetzal's overworld sprites for 387-1025 (tools/moemon_gen4/gen_followers.py; OGERPON has none).
- GENERATION: OPTIONS > BATTLE > GENERATION and HOST A GAME > GAME RULES (gMpConfig.generation 3-9, "generation" in
  the config; online the host's: MPR_RULES' last byte, protocol 67). MP_Gen_Cap: HOENN shows up to it, JOHTO / KANTO
  Gen 1-2 at 3, up to it from 4. From 5, JOHTO / KANTO wild slots and trainers' Pokémon are Quetzal's own where their
  generation is allowed, the Gen 4 cap's elsewhere (tools/quetzal_port/gen_modern.py -> src/data/wild_qz_modern.h,
  trainer_parties_qz_modern.h). FAIRY exists from Gen 6 (MP_Gen_SpeciesType / MoveType; Kai's older FAIRY Pokémon
  take it from 6). Moves and abilities past the cap don't work (greyed in CheckMoveLimitations; MP_Gen_FitBattler),
  down to Gen 3, the default (the user's rule: the restrictions reach Gen 3 whatever a save has). A party Pokémon whose species, a move or its ability is past
  the cap is SEALED: it can't battle (MP_Gen_SealedMon / MP_SEALED beside the battle code's EGG checks; the party menu
  says SEALED in its description slot, PARTYBOX_DESC_SEALED). Marks: a sealed species' icon uses a gray copy of its
  palette in the party menu and the PC (pokemon_icon.c MP_GrayIconPaletteTag, tags 0x5C40+; the PC's own icon
  palettes in CreateMonIconSprite), and its summary shows SEALED in red where the number goes (test seal_marks).
  Items have generations too (MP_Gen_OfItem; 0 = Kai's own and the story items): held ones past the cap go
  back to the bag when it drops (MP_Gen_ReturnHeldItems on map loads and OPTIONS), and in the bag they can't be used,
  given or used from a registered button (item_menu.c ItemLaterGen). Not done yet: sealed Pokémon in trades and
  online.
- Moves past the cap are skipped when learning (MonTryLearningNewMove, GiveBoxMonInitialMoveset, the relearner,
  CanMonLearnTMTutor, day care egg moves); evolutions into a later generation's species wait.
- OPTIONS > DISPLAY > SPRITE SCALING (a page, option_menu.c sSpritePage): FOLLOWERS and GARDEN MOéMON, each on or off
  (gMpConfig.scaleFollowers / scaleGarden, ini scale_followers / scale_garden; on by default). Only the PMD pictures
  (the game's own follower sprites are drawn to a trainer's scale already; the user's call): a POKéMON shorter than a
  trainer (MP_TRAINER_HEIGHT_DM 15, drawn MP_TRAINER_HEIGHT_PX 21 tall: Brendan standing) comes down toward its POKéDEX
  height beside one, never below just shorter than the player (MP_SCALE_MIN_PX 18: smaller was too small), measured
  against its PMD picture's drawn height, worked out once a POKéMON (mp_spritescale.c MP_SpriteScale_Mon); one as tall
  or taller keeps its picture (ALAKAZAM, ONIX).
  Any sprite can be drawn smaller: struct Sprite mpScale (Q8), noted per OAM entry with the point it shrinks around (the
  bottom middle of all its entries: mp_bigsprite.c MP_BigSprite_NoteScale), drawn by gba_easy_draw.c DrawScaledEntry:
  each pixel the average of the ones it covers, kept where half of it is covered (no dropped pixels), for ordinary
  and big (PMD) sprites; not with affine ones. `mp spritescale F G`; test follow_scale.
- The POKéDEX's AREA (pokedex_area_screen.c): every region's wild tables as the game uses them (mp_region.c
  MP_Region_WildInfoIn: a table seen as its region shows it, the GENERATION's newer slots, JOHTO's / KANTO's own tables,
  no starters), JOHTO's / KANTO's HEADBUTT trees (wild_encounter.c MP_HeadbuttTable), on HOENN's, JOHTO's, KANTO's or a
  Sevii Islands map (region_map.c MP_RegionMap_AreaShow / AreaGfx: the town maps' art, their 64x64 affine map's top-left
  32x32 as a text map; areas not in a map's layout get a marker at their box). It opens on the player's region if the
  species is there, else the first map with it; SELECT / UP / DOWN go to the next. Before, it read Emerald's own tables
  only (nothing past 386, nor JOHTO / KANTO), and its glow was built against whatever map the Town Map showed last.
  `mp dexorder MODE ORDER`; test dex_area.
- No starters in the wild (the user's call: five in an hour was too many): a starter line's slot in any wild table
  (Quetzal's JOHTO / KANTO tables, the newer generations' slots) gives the nearest earlier slot's POKéMON at its own
  levels (mp_region.c sStarterLines, MP_WildSlotSpecies; wild_encounter.c's land, water, ROCK SMASH, fishing and
  extra rolls). They come from the daily Outbreak instead: one day in four is a starter's (mp_events.c
  sOutbreakStarters, the generations HOENN's cap allows), and from the MoeGatcha. obtain_audit.py knows both rules.
  Test wild_no_starters.
- HOENN's pools by GENERATION (tools/moemon_gen59/gen_hoenn_modern.py -> src/data/hoenn_modern.h, applied in
  mp_region.c): each wild table gives one of its rarer slots to each generation 4-9 (1.62.1: the slots of generations
  past the cap go, in turn, to the species of those within it, so newer POKéMON are about 19% of ROUTE 104 at GEN 4
  as at GEN 9; `mp wildroll N` counts them) (a newer Pokémon sharing a type,
  the same evolution stage, never a legendary; pseudo-legendary lines only where the slot is Lv. 30+); about half of
  trainers' team members get a newer stand-in from a generation of their own (crc32-picked), bosses keep their ace.
  JOHTO / KANTO use Quetzal's own modern tables.
- Abilities (battle_gen59.c): arrival (MP_Gen59_SwitchInAbility, ArrivalForm), hits taken / given (the MoveEnd
  chain: TargetAbilityOnHit / AttackerAbilityOnHit, then MoveEndMore: CHEEK POUCH, GULP MISSILE's catch, DANCER,
  OPPORTUNIST, EMERGENCY EXIT / WIMP OUT), the end of turn (MP_Gen59_EndTurnAbility: MOODY, HEALER, HARVEST, CUD CHEW,
  SCHOOLING / SHIELDS DOWN, HUNGER SWITCH), moves taken in (MP_Gen59_AbsorbAbility), moves kept off
  (MP_Gen59_BlockMove: BULLETPROOF, OVERCOAT, GOOD AS GOLD, MAGIC BOUNCE as a block...), accuracy, status blocks
  (MP_Gen59_StatusBlocked, now called from SetMoveEffect), stat drops (MP_Gen59_OnStatLowered: DEFIANT...) and rises
  (MP_Gen59_OnStatRaised: OPPORTUNIST). MP_Gen4_MoveEnd calls MP_Gen59_MoveEnd until it returns NULL (each step sets
  its own G59M_* bit). Form changes are stat recomputes from a form's base stats (sForms: AEGISLASH, WISHIWASHI,
  PALAFIN, MINIOR, TERAPAGOS), not species changes; ZERO TO HERO remembers the party slots that left
  (gGen59Field.heroSlots). Approximations: PARENTAL BOND = one hit at x1.25, MAGIC BOUNCE blocks instead of
  reflecting, the primal weathers are lasting rain / sun, DANCER copies the stat dances only, ILLUSION does nothing.
  Tests gen59_forms, gen59_exit, gen59_dancer.
- Items: marts sell the newer battle / evolution items by GENERATION (shop.c MP_ShopItems), PICKUP's 95-97 rolls
  give an allowed newer item. Shops (1.61.5): JOHTO sells Pokemon Crystal's lists (GOLDENROD's clerks and the town
  marts) and KANTO FireRed / LeafGreen's (CELADON, the towns, the SEVII ISLANDS) as Kai's items (sMpBaseLists; nothing
  those games had that Kai doesn't, no older item they didn't sell), plus only the GEN 4+ items of the clerk's own
  Quetzal list (MP_Gen_OfItem); a clerk Quetzal added sells only those (empty at GEN 3: just CANCEL). Clerks are known
  by the map and the first item of their Quetzal list (MP_REGION_LIST for `pokemart 0`). The newer items are spread
  over the department stores' clerks by theme and over the town marts by place (sMpShopExtras: MP_EXTRA per clerk,
  MP_TOWN per mart), each from a badge count of that region. `mp shopdump`, `mp givebadges REGION`; tests
  shop_lists_gen3 / gen9 (tools/test/check_shop_lists.py).
- Everything obtainable at each GENERATION (1.61.3): tools/moemon_gen59/obtain_audit.py models every source
  (each region's wild tables as mp_region.c picks them, HEADBUTT, statics, the scripts' gifts / wild battles / eggs,
  starters, in-game trades, the Bug-Catching Contest, MoeGatcha's fixed prizes, evolutions, breeding) and
  item_audit.py every item's (marts and shop.c's lists, field and hidden items, gifts, PICKUP, MoeGatcha, held items);
  regress.sh fails if a POKéMON of the GENERATION's NATIONAL DEX or an item of its generation has no source (the
  reports land in the result folder; docs/audit_obtain.txt / audit_items.txt are copies). What filled the gaps:
  HOENN at GEN 3 has Ruby / Sapphire's SURSKIT (ROUTE 102), ROSELIA (117), ZANGOOSE (114), LUNATONE (METEOR FALLS)
  and MEDITITE (MT. PYRE) in rare slots (wild_encounters.json); the paradox POKéMON have a GEN 9 slot each
  (gen_hoenn_modern.py PARADOX); MANAPHY's eggs are PHIONE (daycare.c); SYLVEON is EEVEE with BABY-DOLL EYES (Lv 15 from
  GEN 6) and high friendship (pokemon.c EVO_MOVE; checked last, so it wins over ESPEON / UMBREON as in Gen 8);
  MILCERY takes any sweet, MELTAN evolves at 40, FARFETCH'D holding a STICK and MR. MIME holding NEVER-MELT ICE level
  into SIRFETCH'D / MR. RIME (gen_species.py EXTRA_EVOS: Kai has no GALARIAN forms); the LINKING CORD does every
  trade evolution (holding the trade item where one is needed) and is a Gen 3 item, so a lone player gets ALAKAZAM,
  GENGAR, STEELIX...; the forms Quetzal's statics use (GALARIAN birds, ZARUDE, MAGEARNA, ZYGARDE, HOOPA) are the species
  from the form's generation (gen_static.py, QzStatic.gen). Items: UP-GRADE and the two scrolls at the evolution
  counters, DREAM / FAB / RETRO MAIL at LILYCOVE's 2F, RARE BONE / ODD KEYSTONE / GIMMIGHOUL COIN by PICKUP, SHUCKLE's
  rare held item is BERRY JUICE. Test evo_ways (harness mp evotarget SLOT [ITEM], mp friendship SLOT N).
- The NATIONAL DEX holds the GENERATION's POKéMON (MP_Gen_DexCount: 386 at GEN 3, 493, 649, 721, 809, 905, 1025):
  pokedex.c's lists in every order, GetNationalPokedexCount (seen / caught counts everywhere) and HasAllMons (the
  diploma: every POKéMON past Gen 3 to the GENERATION too). Test dex_gen_limit (harness mp dexcount).
- Harness: MOEMON_BATTLETEXT=1 logs every battle message ("btext: ..."); MOEMON_GENERATION=N; mp gensetting N.
- Tests: gen59_moves, gen_seal, region_gens (the harness runs scenarios at GEN 9 unless their conf sets GEN).
- Harness: mp gencheck ITEM / genrefresh.
- Evolution items used from the BAG (1.117.1): the stones and items past Emerald's six (SHINY / DUSK / DAWN / ICE
  STONE, PROTECTOR, ELECTIRIZER, MAGMARIZER, DUBIOUS DISC, REAPER CLOTH, the apples, sweets, pots, teacups, scrolls,
  armors, METAL ALLOY, WHIPPED DREAM, SACHET, LINKING CORD) have no gItemEffectTable entry, so PokemonUseItemEffects
  answered "It won't have any effect" for all of them. pokemon.c: an item whose field use is
  ItemUseOutOfBattle_EvolutionStone and has no table entry evolves by GetEvolutionTargetSpecies(EVO_MODE_ITEM_USE)
  the way ITEM4_EVO_STONE does. `mp useitemon SLOT ITEM` uses an item as the party menu does. Test evo_items_use.

## EXP, vitamins and the TRAINING MOEGATCHA (1.119.0)

The user's numbers (2026-11-06), battle_script_commands.c Cmd_getexp / MpCoopSplitExp / MpCoopExpBegin:
- LUCKY EGG: +100% (Gen 3: +50%).
- EXP Share: nothing is halved any more. Each holder that didn't fight gets what one that fought got (MpExpShareFor),
  doubled when one that fought holds a LUCKY EGG; several holders each get all of it. One that fought and holds an
  EXP Share gets only its own. In co-op the same per player (their own seats).
- After an Elite Four (MP_Region_AnyCleared) with LEVEL SCALING on (MP_LevelScaling: the host's online),
  MpExpUnsplit: each POKéMON that fought gets the whole EXP instead of a share. No other EXP cut exists under level
  scaling ("EXP is normal for the level they are": mp_levelscale.c); the split among the ones that fought was the
  only proration.
- Catch EXP: 100% of a faint (above).
- Vitamins: 126 EVs each (ITEM6_ADD_EV; it fits the s8 the item code reads), up to 252 a stat
  (EV_ITEM_RAISE_LIMIT); 510 in all as before.
- TRAINING MOEGATCHA (mp_gatcha.c): every vitamin / RARE CANDY prize and the VITAMIN SET come with 3-5 more
  (TrainingBonusDef, decided in RollPrizes as a copy in sRandDefs, log "gatcha: training bonus, xN"), and their
  weights went up in every pool. The pull's "gatcha: results" line names such prizes -1 (it overran its buffer and
  crashed with them before).
- Logs "exp: W from the foe, E each of N that fought (unsplit U), EXP Share S" and "exp: slot N +X" (solo).
  `mp gatchapull BANNER` 10-pulls as the phone does. Tests exp_share_egg, exp_unsplit, vitamins_252, gatcha_training.

## The MoeGatcha audit (1.131.0)

The user (2026-11-06): TRAINING drew the fewest pulls, POKé BALLS the next fewest; "improve the pickup as well as the
main banner, with more rotating options, and a wider variety. Players have noted receiving the same rewards multiple
times... Reserve shininess in Pokemon to SSR or better. SR odds are too good." mp_gatcha.c:
- Shiny Moemon only at SSR, UR and EX. STANDARD's R has today's Moemon (batch 0), SR another batch of them (batch 1,
  never shiny), SSR batch 0 shiny plus the RED GYARADOS (sSSuper is built each day from sSSuperItems in
  SetupStandard). PICKUP's R and SR / SSR share them. check_gatcha_gen.py fails on a shiny below SSR.
- SR 5% -> 3% on every banner (the 2% went to N). TRAINING and POKé BALLS: SSR 2%, UR 0.4%, EX 0.1%.
- The daily round: 4 event Moemon (sDailyMons) + 1 Generation 1-3 Moemon from sClassicDaily + 1 per later GENERATION
  from sGenDailyMons (13-14 each). Legends: 4 from the week's real-event table + 2 from every Gen 1-3 legend
  (sLegendDex) + 1 per later GENERATION from all of its legendary / mythical Moemon and its real events
  (sLaterEvents: ALAMOS DARKRAI, NEWMOON DARKRAI, OAK'S LETTER SHAYMIN, AZURE FLUTE ARCEUS, RANGER MANAPHY, LIBERTY
  VICTINI, DADA ZARUDE, MOCHI PECHARUNT). DayPick walks a list with a step that shares no factor with its length, so
  each one comes up once before any comes back.
- PICKUP: 26 at GEN 3 (7 more: the REGIS, the weather trio, HOENN's starters, the Eeveelutions, SNORLAX / LAPRAS,
  ABSOL / GARDEVOIR / MILOTIC), 57 at GEN 9 (each generation's trios, pseudo-legends and favorites;
  EV_SPECIES_STRONG = Lv 50).
- Repeats: a pick matching one of the save's last 12 prizes (R and up; below, the last 4) is picked again up to four
  times ("gatcha:recentN" / "gatcha:recentat", log "picked again N time(s)"); a Moemon the POKéDEX has caught comes
  up half as often (DefWeight); a random one (EV_RANDOM and the new ones) is one not caught when it can be.
- TRAINING: PERFECT Moemon (EV_TRAINED: every IV 31, Lv 30, SR up; EV_TRAINED_LEGEND at UR; shiny at EX), SOOTHE
  BELL, EVERSTONE, DESTINY KNOT at R. POKé BALLS: Moemon that come in a special ball (EV_BALLED, through
  MP_Ball_SetCaught; the note names the ball), legendary ones at UR, shiny at EX.
- Test gatcha_monprizes (rigged UR / SSR pulls on both banners); gatcha_gen3 / gatcha_gen9 count the PICKUPs.

## The MoeGatcha rework (1.201.0)

The user (2026-11-16): tickets with pulls for a 10-pull, no special Pokémon on the POKé BALL banner and better prizes
there, more PICKUPs changing every day, fewer BERRIES, GEN / gimmick settings respected (Z-CRYSTALS with Z-MOVES off),
a more appealing STANDARD; balanced so rewards aren't "too incredible": the user picked progress-scaled prizes,
bundles not singles, POINTS with an EXCHANGE, and points for pulls made before. mp_gatcha.c:
- PULL x1 / x10 spend pulls, then TICKETS for the rest (SpendPulls; the phone's too). The TICKET row is gone.
- Prize sizes by TIER (PrizeTier: the region the player is in, badges 0-2 / 3-5 / 6-8 / LEAGUE beaten; `mp gatchatier
  N`): rows of sCommonTiered / sUncommonTiered / sRareTiered / sSuperTiered / sSSuperTiered / sPickupRareTiered give
  four sizes of one bundle (POKé BALL x10 -> ULTRA BALL x15, SUPER POTION x5 -> FULL RESTORE x3, $1000 -> $8000...),
  BuildItems lays the tier's column into the pools at SetupBanners (sCommonNow, sUncommonNow, sRare...).
- More kinds: HEART SCALES, BATTLE SETs (X items), TREAT SETs, type boosters, held items (EXP. SHARE, AMULET COIN,
  FOCUS BAND...), BIG NUGGET / COMET SHARD (GEN 5 on), a random uncaught Moemon at U (MON(EV_RANDOM)), three
  Generation 1-3 Moemon a day in STANDARD (DAILY_CLASSIC 3, sClassicDaily 78 long).
- BERRIES: none at N / U; SITRUS / LUM at R plus a BLOCK BERRIES set (where CORNN, MAGOST, RABUTA, NOMEL come from:
  item_audit.py), a PINCH BERRIES set at SR, the e-Reader's as two RARE BERRIES sets and STARF at SSR. K_SET sets can
  be shorter than six (ITEM_NONE ends them).
- GatchaItemAllowed: the GENERATION and MP_Gimmick_ItemAllowed (MEGA STONES / Z-CRYSTALS only while that gimmick is
  on). Test gatcha_nogimmick (MOEMON_GIMMICKS=2222).
- POKé BALLS: no Moemon (EV_BALLED stays for old code paths only); SPECIAL BALLS / LEGEND BALLS sets, MASTER BALLS
  from SSR, more ball effect pieces, a piece is one not yet had while there are any (RollPrizes tries 24 times).
- PICKUP every day (PickupDay = StandardDay; DayPick spreads the generations), 38 at GEN 3 and 88 at GEN 9 (STRONG2 /
  STRONG3 favourites of every generation). The reroll vote counts days ("gatcha:voteday").
- POINTS (POINTS_KEY "gatcha:points"): one a pull (RollPrizes), the achievements' "pull" count given once for pulls
  made before (BackfillPoints). The EXCHANGE row: SELECT shows the banner's next prize, A then A again exchanges it
  through the reel (sExchangeRarity / sExchangeDef: no points, pity counts or achievements). STANDARD: today's legends
  200; PICKUP: its Moemon 150; TRAINING: RARE CANDY x10, VITAMIN SET x2, PP MAX x5 at 40; POKé BALLS: a new ball
  effect 30, MASTER BALL 100, ASTRAL BALL 120. Header "PULLS n  TICKETS n  PTS n".
- Tests gatcha_gen3 / gatcha_gen9 / gatcha_nogimmick (check_gatcha_gen.py: no BERRIES at N / U, no Moemon on POKé
  BALLS), gatcha_monprizes, gatcha_vote, gatcha_free.

## Wild odds with STATIC / MAGNET PULL (1.131.0)

The user (2026-11-06): in VIRIDIAN FOREST "certain Pokémon that are supposed to be rare" came up very often.
`mp wildodds N` (wild_encounter.c MP_WildOddsDump) simulates N grass encounters where the player stands, as
TryGenerateWildMon chooses them. Without an ability the shares were the table's to the tenth of a percent; with a
PIKACHU (STATIC) leading, the forest's two 4% Electric slots (EMOLGA, DEDENNE at GEN 9) were 27% each: the GBA's
STATIC / MAGNET PULL took half of all encounters and picked evenly among the matching slots. Now
TryGetAbilityInfluencedWildMonIndex counts the matching slots double, each by its own odds (4% -> about 7.5%), and
reads a water table as its 5 slots (the GBA read 12). Test wild_odds (with a PIKACHU leading, only the two 20% slots
pass 12%).

## Triple Battles: the centers in animations (1.120.0)

Battle animations copy a Pokémon (and its partner) onto BG1 or BG2 and hide its sprite while it's there (Cmd_monbg,
Task_InitUpdateMonBg). The layer came from the position (BG1 for OPPONENT_LEFT / PLAYER_RIGHT, BG2 otherwise), so a
center (4 / 5) shared BG2 with its partner (BATTLE_PARTNER: 0 / 1) and the second copy wiped the first: the player's
center vanished during moves aimed at it, and tasks reading GetBattlerSpriteBGPriorityRank (BG1 for the centers) moved
the wrong layer. MP_BG2_POSITION (battle_anim.h) is now the one rule everywhere (battle_anim.c's monbg sites,
battle_anim_mons.c's priority functions, battle_anim_dark.c): BG2 for PLAYER_LEFT, OPPONENT_RIGHT, OPPONENT_CENTER.
The centers' sprite subpriority sits between their side's left and right (25 / 45), and one effect's BG offset has
center values. Test tri_anim_center (PSYCHIC at both centers; the old rule showed two of the player's three).

## IV stars and EVs on the STATS page (1.118.0)

- The summary's SKILLS page (pokemon_summary_screen.c, "Moemon Kai: the STATS page's view"): A goes round three views,
  STATS (the game's own), IVs as stars out of three (MpIvStars: none for 0, one 1-15, two 16-25, three 26-30; a perfect
  31 is three RED stars, palette color 5; the stars it lacks are grey) and EVs (numbers). sMpStatsView is reset when
  the summary opens and kept while changing POKéMON. Stars are 8x8 4bpp tiles built from sMpStarShape at run time.
- The prompt sits in the INFO page's RENAME strip (sMpPromptWindow, MpDrawStatsPrompts; a status condition takes it);
  on the EV view START asks "CLEAR? A YES B NO" (MpCanClearEvs: NORMAL / BOX summaries outside battles and links, no
  eggs), and YES zeroes the six EVs on the real POKéMON and the summary's copy, recalculates the stats (party only: box
  POKéMON keep none) and redraws. Log lines "summary: stats view N", "summary: EVs cleared (slot N)".
- `mp ivev SLOT [6 IVs 6 EVs]` sets (with all twelve) and logs a party slot's IVs / EVs. Test summary_ivev.

## The battle GIMMICKS (1.61.0)
MEGA EVOLUTION, Z-MOVES, DYNAMAX and TERASTALLIZATION (include/battle_gimmick.h; the battle side at the end of
src/battle_gen59.c, settings / pictures / menu text / AI in src/battle_gimmick.c).
- Settings: gMpConfig.gimmicks, 2 bits each (GIMMICK_SET_AUTO / ON / OFF; AUTO = on from its generation: 6, 7, 8, 9),
  "gimmicks" in the config; OPTIONS > GAME rows MEGA EVOLUTION / Z-MOVES / DYNAMAX / TERASTALLIZE; HOST A GAME > GAME
  RULES > MEGA EVOLUTION / Z-MOVES / DYNAMAX / TERASTALLIZE rows (the rules list scrolls: RULE_VISIBLE); online the host's (MPR_RULES' last byte, protocol 68).
  MP_Gimmick_Setting / MP_Gimmick_On. Tests: MOEMON_GIMMICKS=dddd (MEGA Z DYNAMAX TERA, 0 AUTO 1 ON 2 OFF).
- One gimmick a battle per trainer (Owner(): the side, or the battler in multi / co-op / triple / two-opponent
  battles). The engine sends what a battler may use in the move menu's byte 3 (BtlController_EmitChooseMove:
  GIMMICK_AVAIL_*, the Z-CRYSTAL's type in bits 3-7); START in the move list cycles MEGA, Z-MOVE (a damaging move of
  the crystal's type), DYNAMAX, TERA, none (battle_controller_player.c MpGimmickNext; the type line shows the choice,
  or "START: ..." every other 90 frames); the choice rides in the move byte's bits 4-6 (GIMMICK_MOVE_SHIFT), stripped
  in HandleTurnActionSelectionState into MP_Gimmick_Choose. The opponent controller asks MP_Gimmick_AiPick (MEGA at
  once, the others on the trainer's last Pokémon).
- MP_Gimmick_TurnStart (from CheckFocusPunch_ClearVarsBeforeTurnStarts, in the turn order, before any move) checks
  again and applies: MEGA (the form's types, ability, stats from its base stats; then its arrival ability through
  AbilityBattleEffects ON_SWITCHIN), TERA (the species' first type), DYNAMAX (3 turns, counted down in the field's
  end of turn: GimmickEndTurn), Z (Z-POWER on this turn's move). MEGA and TERA stay with the Pokémon by side and party
  slot (sG.megaOf / teraOf, reapplied in MP_Gimmick_SwitchIn); DYNAMAX ends on a switch.
- Effects: MP_Gimmick_Stab (TERA: 2x on its type when it was one of the Pokémon's own, the old STAB kept), 
  MP_Gimmick_MovePower (Z power and MAX power tables from the base power; TERA moves under 60 become 60),
  MP_Gen59_FinalDamage halves damage to a DYNAMAX Pokémon (instead of doubling its HP: nothing in the party
  changes), flinch blocked, status moves become PROTECT (MP_Gimmick_MoveUsed in HandleAction_UseMove), MAX MOVES'
  effects by type at the move's end (GimmickMoveEnd: weather, terrain, the side's / foes' stat).
- MEGA forms aren't species: src/data/mp_megas.h (tools/moemon_gimmicks/gen_megas.py) has each form's base species,
  stone (ITEM_NONE: RAYQUAZA with DRAGON ASCENT; KYOGRE / GROUDON: Emerald's BLUE / RED ORB key items in the bag),
  types, ability, stats, y offsets and pictures (graphics/moemon/mega: Moemon Quetzal's 50 MEGA / primal forms
  899-948; stats from pokeemerald-expansion; cache tools/moemon_gimmicks/megas.json).
- Pictures on every screen: the battle scripts play B_ANIM_MP_GIMMICK (always, behind a SUBSTITUTE too) with
  kind << 8 | value; AnimTask_MpGimmick flashes the Pokémon and loads the MEGA picture (all 4 frames of the buffer),
  or tints TERA (a color per type) / DYNAMAX (red), and remembers it by side and party slot (sPicMega / sPicTera /
  sPicDyna). MP_Gimmick_AfterMonGfx (end of BattleLoadOpponent/PlayerMonSpriteGfx) puts them back whenever the
  Pokémon is drawn again; MP_Gimmick_YDelta gives a MEGA picture its own height (GetBattlerYDelta).
- Items 553-617: 47 MEGA STONES (CHARIZARDITE X / Y are CHARZARDITE X / Y: 13 letters) and 18 Z-CRYSTALS (type
  order, MYSTERY skipped), tools/moemon_gen59/gen_items.py MEGA / ZCRYSTALS; generation 0 (only their gimmick's
  setting counts: MP_Gimmick_ItemAllowed); sold at LILYCOVE 3F, GOLDENROD 5F, CELADON 5F from 6 badges (shop.c sMpMegaStones / sMpZCrystals).
- Tests: gimmick_mega, gimmick_dynamax, gimmick_z, gimmick_ai.
## Side files written in the background (1.131.1)

The user (2026-11-06): "Moemon is not a demanding game, and it should never be hitching." Every "<save>.x" sidecar
used to fopen / fwrite / fclose (and often rename a .tmp) on the game thread, many times in a walk or a battle; on
Windows each one could hold a frame. Now:
- src/platform/aw_file.c (include/aw_file.h): AwFile_Open(path) gives an in-memory buffer (AwFile_Write / Printf /
  Putc / Puts, the stdio shapes), AwFile_Close queues it; one SDL worker thread ("moemon_files") writes `<path>.tmp`
  and swaps it in (MoveFileExA REPLACE / rename), so a file is always whole. Jobs for the same path coalesce (the
  latest wins). AwFile_Remove deletes at once (a queued write of it is dropped, one being written waited out).
  AwFile_Flush waits for the queue: at exit, in a soft reset, before BackUpSaveFile copies, and in
  MP_SaveSlotChanged (a switched save never reads a half-written sidecar). No thread: written at once.
- Every sidecar writer goes through it (bag, boxes, life, dex, candy, region, legends, tcard, pack, phone*, stadium*,
  sim, rhythm, the three card collections, NEW, SEARCH, the POKeTCH, the .coop). Never fopen a sidecar for writing on
  the game thread; reading stays plain stdio (AwFile_Flush first when the same file may be queued). Left as they are:
  mp_store.c (the server's), mp_linkx.c, mtg_collection.c, mp_phone.c's busy mark (a crash marker, must land now).
- MP_SaveData (".coop") rewrote the whole file on every MP_SaveData_Set (about 50 times in a 10-pull);
  MP_SaveData_Hold(TRUE) ... (FALSE) batches a burst into one write (MoeGatcha's RollPrizes). The MoeGatcha's teaser
  reel picks (PickFromPool) no longer touch the save: only real prizes (PickPrize) remember what was won.
- No MoeGatcha POKeMON with perfect IVs (the user, 2026-11-06): TRAINING's pools are items only (EV_TRAINED gone).
- Eggs: one cycle every 64 steps (daycare.c; the PHONE LINK walk and the app's Notifier the same).
- RETURN TO MAIN MENU (main_menu.c MP_ReturnToTitleNow): the save is read again in the next frame's CB2_MpReturnToTitle,
  never inside the field's frame (1.131.0 crashed on Windows: the rest of that frame moved MAUVILLE's people with the
  save swapped, MovementType_WalkBackAndForth_Step3; found from the release exe's symbols). Test title_from_options.

## SINNOH's BICYCLE, fading people, ROUTE 211's bridge (1.132.0)

- The BICYCLE in SINNOH is Platinum's (src/sinnoh/s3d_bike.c, the user 2026-11-06: "Return the unique Sinnoh
  Bicycle's functionality to normal"): bike.c MovePlayerOnBike asks Sinnoh_MovePlayerOnBike first; on a SINNOH map
  with the MACH flag (the BICYCLE rides as the MACH BIKE elsewhere) B switches 3rd / 4th gear (SE_CLICK; 4th to start),
  3rd = PlayerWalkFast, 4th = PlayerWalkFaster, no glide. S3D_BikeSlopeBlocked lets a bike up a muddy slope in 4th
  only. Platinum's bike bridges (0x76-0x79 / 0x7A-0x7D) are the pack's 0x54 north-south / 0x55 east-west and its
  ramps (0xD7 / 0xD8) 0x56 / 0x57 (tools/sinnoh/build_pack.py): Sinnoh_BikeTileBlocked (from S3D_Gyms_StepBlocked)
  keeps feet off a bridge and steps along it only, a ramp ahead in its direction is a PlayerJumpLedge, and
  item_use.c refuses to get off on a bridge. `mp layers beh B` lists a map's tiles of a behavior. Test sinnoh_bicycle
  (ROUTE 210 NORTH's bridge at x 21).
- People leaving a SINNOH 3D scene fade out (event_object_movement.c RemoveObjectEventFading: a script's
  removeobject and RemoveObjectEventIfOutsideView): the sprite stays a ghost for 20 frames, placed as before
  (sprite.c places by x / y, not by the object), drawn see-through by sprite->mpFade (1-15 sixteenths; sprite.c
  gMpOamFade -> gba_easy_draw.c blends over UnderPixel, the backgrounds there), then goes. `mp removeobj ID`; test
  sinnoh_fade_out.
- ROUTE 211 WEST's high bridge (row 20-21) over the river bank: at (15, 21) Platinum's BDHC has only the deck, 64
  above the bank, so a step south from under it climbed on. S3D_Gyms_StepBlocked now blocks the player's step onto a
  deck tile (0x1D) more than 12 above (the other half of the deck's drop rule). `mp layers [X0 Y0 X1 Y1]` prints
  tiles with two grounds / a height grid. Test sinnoh_bridge_under.

## Arcade sound as a stream, the game in the background (1.132.1)

- The arcade boards' sound (src/platform/arcade_fight.c ArcFight_MixAudio; the user, 2026-11-06: "extreme audio
  lagging ... crackling" on CPS2 and the other emulated cabinets, never the DANCE machine): it used to stretch whatever
  the board made since the last call over one call, so a call after zero or two board frames gave silence or a squeezed
  burst. Now the samples queue in sAudio and are read at Arcade_SampleRate() with linear interpolation, the speed
  nudged up to 3% to keep three calls' worth waiting (a simulation of uneven board frames and sound calls: 2 calls
  underran 6x as often as 3); it starts once that much is in; dry, the last sample fades instead of a click.
- In the background (the user: "when the game is in the background, performance seems to suffer greatly"): on Windows
  display.c opts the process out of power throttling (SetProcessInformation ProcessPowerThrottling, EXECUTION_SPEED |
  IGNORE_TIMER_RESOLUTION: Windows 11 otherwise puts a background window's process on slow cores and ignores
  timeBeginPeriod, so SDL_Delay(1) slept ~16 ms). Minimized or hidden (Display_Minimized), Display_Present skips the
  game picture (pop-outs still drawn) and sdl2.c's loop sleeps between game frames instead of presenting.

## Breeding: EVERSTONE and DESTINY KNOT (1.132.2)

The user (2026-11-06): "Be certain that Everstones and Destiny Knots function properly in regards to breeding. A player
reported Natures not applying correctly, and IVs not being passed down." daycare.c:
- GetParentToInheritNature: an EVERSTONE on either parent passes its Nature every time (BLACK / WHITE on); both: one at
  random. Emerald's only looked at the mother / DITTO and passed it half the time. The personality search runs until
  it finds the Nature (it gave up after 2400 tries).
- InheritIVs: three different stats from the parents, five when either holds a DESTINY KNOT (X / Y on). Emerald's
  pick removed list slot i instead of the picked slot, so a stat could be picked twice (BUGFIX isn't defined here:
  MODERN only turns on UBFIX). Parent slots without a POKeMON (a friend's egg made from one) give the other's IV.
- Every egg goes through these (the DAY CARE, a friend's DAY CARE egg left from before 1.171.5, the routes' day cares).
  `mp breedtest N ITEM_A ITEM_B`: N eggs from party 1 (IVs 31) and 2 (IVs 0); test breed_items.

## Gender kept through evolution (1.174.2)

A POKeMON's gender is read from its personality against its species' genderRatio every time (GetMonGender), so an
evolution keeps it only where both species have the same ratio. The user (2026-11-07) saw a female ESPURR become a male
MEOWSTIC: tools/moemon_gen59/gen_species.py took each species from pokeemerald-expansion's first form, and for the four
split into male and female forms (MEOWSTIC_M / _F, INDEEDEE, BASCULEGION, OINKOLOGNE) that's the male one, "always
male". gender_ratio() gives a species whose expansion key ends in _M / _MALE half and half (127). Evolutions: where a
gendered method (EVO_LEVEL_FEMALE...) leads to a species, no ungendered row into it stays (SALANDIT had a plain level 40
into the always-female SALAZZLE, a form change the generator had no method for). Every species' ratio was checked
against PokeAPI's pokemon_species.csv gender_rate (eighths): all match but OINKOLOGNE, where PokeAPI has it wrong (0;
the games make it half and half). Saves need nothing: the gender is computed, so evolved ones read right at once.
The female forms' own pictures aren't in the game (one picture set each). Debug: MOEMON_DEBUG_PARTY's F / M suffix
("702:24F"), `mp evolve SLOT` (the game's evolution check and scene). Test evo_gender. The intro's region question
was rewrapped (its first line ran past the box and left "N," behind).

## Breeding by Gen 9's rules (1.166.0)

The user (2026-11-07): "update the breeding mechanics to Gen 9 by allowing interactions like breeding Nidoran Male with
Ditto to allow yields of Nidoran Male and Female." daycare.c, as SCARLET / VIOLET breed:
- DetermineEggSpeciesAndParentSlots: a NIDORAN EGG is NIDORAN F or M, a VOLBEAT / ILLUMISE one either, half and half
  (offspringPersonality's EGG_GENDER_MALE bit), whichever parent laid it: NIDORAN M (or NIDORINO / NIDOKING) and DITTO
  give both, as from BLACK / WHITE on.
- AlterEggSpeciesWithIncenseItem: babies hatch without their incense (MARILL gives AZURILL; SV dropped the incense);
  the next stage only while the GENERATION setting hasn't reached the baby (MP_Gen_SealedSpecies).
- BuildEggMoveset: the level-up moves both parents know, then the egg moves either parent knows (X / Y on; Emerald:
  the father's), last so they stay when more than four; moves from TMs no longer pass down.
- InheritBall: the mother's POKé BALL, or the one that isn't DITTO's (EggMainParent), half and half between parents of
  the same species (SUN / MOON on), the MASTER BALL too (SV). Kai's special balls (the ball style's bits 12-15:
  BoxMonBallItem) pass as they are; the ASTRAL BALL doesn't (a POKé BALL instead, as a CHERISH BALL), it stays its
  catch's own. egg_hatch.c CreateHatchedMon keeps the EGG's ball, style (special bits only) and Ability slot; it used
  to put every hatchling in a POKé BALL.
- InheritAbility: the mother's (or non-DITTO parent's) Ability slot 4 times in 5, the other otherwise (X / Y on). Kai
  has two slots and no hidden Abilities.
- InheritIVs: a POWER item passes its holder's stat (HEARTGOLD / SOULSILVER), one of the three (or five with a DESTINY
  KNOT); both parents holding one: either.
- Not changed: EGGs still hatch at Lv. 5 (Gen 4 on hatch at Lv. 1; it would also change JOHTO's Crystal gift EGGs), and
  no MASUDA method (every save's language is the same).
- Tests: breed_gen9 (`mp breedtest N ITEM_A ITEM_B BALL_A BALL_B SLOT_A SLOT_B` prints a second "breed2" line: species
  counts, eggs in A's / B's ball, the main parent's Ability slot, a POWER item's stat, A's / B's first move known) and
  breed_gen9_hatch (a real DAY CARE EGG taken and hatched: `mp hatch SLOT`).

## Each player's own DAY CARE, and an EGG check every 32 steps (1.171.5, 1.171.6)
The user (2026-11-07): "reduce the Day Care Man's Egg generation RNG from 256 steps every check to 64 steps every
check", then "Remove the Co-op day care. Instance each player's day care so they cannot interact."
- daycare.c TryProduceOrHatchEgg: the EGG check when `(mons[1].steps & 0x1F) == 0x1F` (was 0xFF; 0x3F in 1.171.5, then
  "Make the Day Care Man's check for an egg 32 steps as well"): the same chance (GetDaycareCompatibilityScore), eight
  times as often, for every DAY CARE on the game's pair (ROUTE 117, FOUR ISLAND,
  JOHTO's). Log "daycare: EGG check at step N, P% chance: an EGG | none".
- 1.171.6 ("Half the amount of steps an egg takes to hatch once more"): an egg cycle every 32 steps (stepCounter & 0x1F;
  was 64, first 256), and the phone's walk (mp_phone_walk.c, the app's Notifier.java) counts 32 a cycle too. Test
  qol_egg_hatch (a cycle by step 31, another 32 later).
- The co-op DAY CARE is gone: MP_Daycare_TryCoopEgg, mp_linkx.c's lone-POKéMON broadcast (SendDaycare /
  UpdateDaycare / sFriendDc) and MP_Linkx_SetPendingEgg are removed, and an older game's LX_DAYCARE is ignored (the
  enum value stays so the relay types keep their numbers). Each DAY CARE reads only its own save. An EGG made with a
  friend's POKéMON before 1.171.5 ("<save>.coopegg") is still the DAY CARE MAN's to hand over (MP_Linkx_TakePendingEgg,
  CheckPendingEggOnLoad); no new ones are made. Debug `mp coopegg` removed.
- Test daycare_egg_check (two MAGNEMITE, never an EGG: checks at steps 31, 63, 95 in 100 steps, none between).

## MAGIC's Threshold and picky attackers (1.133.0)

src/mtg/mtg_static.c: Condition$ on a static (StaticAbility.checkConditions): Threshold (seven or more cards in its
controller's graveyard), PlayerTurn / NotPlayerTurn (d->active), checked with IsPresent$ in Present(), so it holds for
every mode. Secondary$ True is only Forge's text flag. CantAttack's UnlessDefender$: controls<Valid spec> (the
defending player, the attacker's controller's opponent, controls one), a leading "!" negates, or
hasFewerCreaturesInPlayThanYou / hasFewerLandsInPlayThanYou (DefenderIs). Tests in tools/mtg/test_rules.c
TestStatics (ANURID BARKRIPPER, HAMMERHEAD SHARK, BRANDED BRAWLERS, MANIACAL RAGE). 41 cards: 1850 of 5408.

## STADIUM: clearing a registered team (1.133.1)

The user (2026-11-06): "once a team has registered 6 Pokemon, if you back out, there is no way to clear the selections".
Taking a POKeMON off only worked by A on the very same copy in the list (memcmp of the BoxPokemon): once it gained EXP,
moved, or sat in another tab, nothing matched. mp_stadium_ui.c REGISTER: START (or DOWN from the list's last row) puts
the cursor on the TEAM bar (U.onTeam / U.teamSlot): A takes that slot off, LEFT / RIGHT move, UP goes back; START there
asks (U.confirm) and clears all six. Test stadium_clear.

## MAGIC's alternative costs (1.134.0)

- Parsing (mtg_static.c ParseAlt): "S:Mode$ AlternativeCost | ValidSA$ Spell.Self | EffectZone$ All | Cost$ ... [|
  IsPresent$ ...] | Description$ ..." into gMtgAltCosts (card's altCost = index + 1): no mana, no {T} / self parts; the
  menu's words come from the Description between "may " and " rather than" (CAST: SACRIFICE A MOUNTAIN).
- Cost parts (mtg_script.c Mtg_ParseCost, for abilities too): ExileFromHand<n/Type>, Return<n/Type> (own permanents
  to the hand), tapXType<n/Type> (untapped own permanents). Mtg_CostCandidates takes a kind (MTG_COSTK_*: 0 discard,
  1 sacrifice, 2 exile from the hand, 3 return, 4 tap); MtgDuel costExile / costReturn / costTap and costAlt (the cost
  being paid is the card's alt one: CostNow); query.forCost 3 exile, 4 return, 5 tap (board: the hand's discard UI
  with "Exile a card to pay the cost.", PickVerb "Return" / "Tap").
- Casting (mtg_game.c AddAltCasts from BuildPriority): its own MTG_ACT_CAST actions with alt = 1, while IsPresent$
  holds and Mtg_CostPayable; never beside an additional cost of the spell's own; X spells excluded. DoAction moves it to
  the stack without mana, then PayCost(alt). Board: GatherMenu keeps alt apart and lists it after CAST. AI: the alt
  cast is priced by CostPriceOf (+1), so the mana cast wins when both exist.
- Tests: test_rules.c TestAltCosts (CRASH, GUSH, CAVE-IN), scenario mtg_altcost (the menu, the pick).

## MAGIC's granted abilities and the newer statics (1.135.0)

- AddAbility$ / AddTrigger$ (mtg_static.c ParseOne): each named SVar of the static's own card is parsed as an activated
  ability ("AB$ ...", Mtg_ParseAbilityText) or a trigger ("Mode$ ...", Mtg_ParseGrantedTrigger: ParseTrig without
  joining the card's own list) into MtgStatic grant[3] / grantTrig[2]. CARDNAME and Self there are the permanent that
  has it (the ability's source); their SVars are read from the granting card, so AddSVar$ is only checked (the names
  must exist there). Mtg_ObjAbilities / Mtg_ObjTriggers give a permanent's own plus the granted ones while the static
  applies: used by the priority actions (mtg_game.c), mana sources (mtg_mana.c Mtg_ManaAbilityColors: Citanul
  Hierophants) and Mtg_CheckTriggers. Granted triggers only work on the battlefield (no last-known look for "dies").
- AffectedDefined$ "AttachedBy Self" is read as Enchanted (an Aura's).
- Counted amounts (mtg_effects.c Mtg_Amount): Count$ValidHand, "/HalfUp", "/HalfDown"; statics also take
  Count$ValidGraveyard and Count$Domain (CountedAmount).
- MustAttack (ValidCreature$): the attack answer is forced to include them (mtg_game.c MTG_Q_ATTACKERS) and the board
  preselects them (mtg_board.c MustAttackers; A on one says "It attacks each combat if able."). CantBeCast (Caster$
  You / Opponent / Player): Mtg_StaticForbids(CANT_BE_CAST, obj, caster) leaves the cast out. CantTarget (ValidTarget$,
  ValidSA$ Spell, ValidSource$): Mtg_CanTarget asks it with the source. CantPlayLand (ValidCard$, default every land).
- Board: an ability's menu line names the permanent (AbilityWords for CARDNAME).
- Tests: test_rules.c TestGranted (ARCANE TEACHINGS, CITANUL HIEROPHANTS, AURA FLUX, ASPECT OF WOLF, EMPYRIAL ARMOR),
  TestStatics' BLOODROCK CYCLOPS / DENSE FOLIAGE; scenario mtg_granted.

## MAGIC's 2000 cards: control, locks, counted conditions (1.136.0)

- ExileFromGrave<n/Type> cost (mtg_script.c; Psychatog's "card" read as Card): MTG_COSTK_EXILE_GRAVE, MtgDuel
  costExileGrave, query.forCost 6 (board PickVerb "Exile", the cursor on the graveyard pile).
- EffectZone$ Graveyard statics (MtgStatic fromGrave: Anger, Wonder, Valor, Brawn, Filth): every static loop takes
  sources in a graveyard too and keeps each static to its own zone.
- CantBeActivated (ValidCard$, ValidSA$ Activated / Activated.hasTapCost / Activated.Cycling): Mtg_StaticForbids(...,
  obj, ability) in the priority actions (hand and battlefield) and mana sources. Mode$ lists of three or more modes
  (Arrest) split one at a time; ValidSA$ beside CantAttack / CantBlock belongs to the CantBeActivated part.
- GainControl$ You (Control Magic and 12 more): Mtg_StaticController (the newest Aura wins); StateBasedActions moves
  control and back (MtgObj ctrlBase = the controller before + 1), the creature sick and out of combat. AI: AttachAILogic
  GainControl aims at the opponent's best permanent.
- CheckSVar$ / SVarCompare$ on statics (Mtg_CheckSvar: a number or another SVar), Raise / ReduceCost with ValidCard$
  Card.Self | EffectZone$ All (selfCost: the Avatars, from the hand, in Mtg_SpellCost), AlternativeCost with ValidSA$
  Spell + ValidCard$ Card.Self, ValidPlayer$ You and CheckSVar$ / CheckSecondSVar$ (the Legates, Massacre: label FOR
  FREE). Amounts: Count$YourLifeTotal, PlayerCountOpponents$HighestValid / LowestValid <spec>, ...$LowestCardsInHand.
- Tests: test_rules.c TestGranted's PSYCHATOG, ARREST, ANGER, CONTROL MAGIC, AVATAR OF WOE, CHO-ARRIM LEGATE.

## MAGIC's spells with several targets (1.137.0)

- TargetMin$ / TargetMax$ (0-4 or X; objects only: never players, "Any" or spells; Pump, Destroy, ChangeZone, Tap,
  Untap, DealDamage without dividing): MtgAbility tgtMin / tgtMax (MTG_TGT_X = as many as the X paid, the spell's or
  the ability's; X is cut to the targets there are, five at most).
- The first target comes with the action as before; "two target ..." spells are offered only with that many targets
  (AddWithTargets). DoAction sets MtgDuel tgtLeft (needed) / tgtOpt (may); AskCost asks them after the costs as
  query.forCost 7 picks (TargetCandidates: legal, not taken); answering candidateCount stops when only optional ones
  are left (board: B = DONE, "Another target?"). They go into MtgStackEntry extra[4].
- Resolving: ResolveTop keeps the targets still legal (it fizzles only with none); ContinueResolve runs the targeting
  ability once per target, and a sub-ability whose Defined$ is Targeted / ParentTarget likewise (HOPE AND GLORY), then
  goes back to the first target (resFirst) for the rest of the chain.
- AI (mtg_ai.c Choose, forCost 7): the opponent's best for what harms, its own best for what helps (Helps); it stops
  when only the wrong side is left.
- Tests: test_rules.c TestTargets (SWELTER, CHOKING TETHERS, HOPE AND GLORY, DREGS OF SORROW), scenario mtg_targets.

## MAGIC's library searches (1.138.0)

- ChangeZone with ChangeType$ and Origin$ Library / Hand (Forge's Hidden ChangeZone, no target): ChangeNum$ cards of
  that spec, Destination$ Hand / Battlefield / Graveyard / Exile, Tapped$ True (Mtg_ApiParamsKnown; the other hidden
  keys Mandatory$, ShuffleNonMandatory$, Optional$ are taken as they come: the player always takes a find there is).
- Resolving (mtg_effects.c): EachChooses with the controller as the one player, FoundOne moves each find (onto the
  battlefield under the searcher's control), then Mtg_ShuffleLibrary (mtg_game.c) after a library search. A library's
  copies of one card are one choice (EachChooses dedupes by card), so a 60-card deck fits the 32 candidates.
- Board: a pick from the library fans the finds around the cursor (MODE_PICK: the big one in the middle, two each side,
  "n / N"), PickVerb "Find"; a pick from the hand for a ChangeZone says "Choose a card from your hand.".
- AI: casts searches in its main phase (lands to the battlefield first); picks the costliest card, or the land of the
  colors its hand asks for; its own cards back from the graveyard too (ScoreAction).
- Tests: test_rules.c TestSearch (RAMPANT GROWTH, ELVISH PIPER), scenario mtg_search_lib (DIABOLIC TUTOR).

## MAGIC's mass moves, painlands and pump extras (1.139.0)

- ChangeZoneAll (MTG_API_CHANGE_ZONE_ALL, mtg_effects.c): every ChangeType$ card of Origin$ ("Graveyard,Hand" lists:
  ZoneList) to Destination$, chosen first and moved together; with ValidTgts$ (a player) only that player's cards;
  onto the battlefield under each owner's control; Shuffle$ True shuffles each library that got cards. AI: off the
  battlefield it is weighed like DestroyAll, a graveyard's barely.
- Painlands: a mana ability's SubAbility$ may be DealDamage | NumDmg$ n | Defined$ You (MtgAbility manaPain, checked
  in mtg_script.c after the sub-ability is read). Mtg_ManaPain(obj, color) = the least damage that color costs from that
  source (basic types and painless abilities: 0); Mtg_Pay deals it as the source is tapped and pays generic mana with a
  painless color first ({C}).
- Pump extras until end of turn (KeywordList, tempKeywords past the keywords: MTG_KWX_*): Landwalk:<basic>
  (Mtg_Landwalk), "HIDDEN CARDNAME can't block." / "can't attack." / "can't attack or block." (Mtg_CanBlock, CanAttack).
- Tests: test_rules.c (EVACUATION, FELDON'S CANE, ADARKAR WASTES, ANCIENT TOMB, UNSEEN WALKER, JAMURAAN LION).

## MAGIC's Animate (1.140.0)

- MtgObj animUntil (1 until end of turn: EndOfTurnCleanup ends it; 2 for good; a zone change ends it), animTypes,
  animPower / animToughness (MTG_ANIM_NO_PT: its own), animColors + animOverwrite, animKeywords.
- Mtg_ObjTypes(d, obj): the card's types plus an Animate's on the battlefield. Used by the rules' creature tests
  (IsCreature, combat, mana sickness, Valid type properties, "any target"), the AI and the board (IsLand: an animated
  land stands in the creature row; P/T plate, tooltips). Mtg_Power / Toughness take the animated base, Mtg_Keywords the
  keywords, Mtg_ObjColors the colors.
- MTG_API_ANIMATE: Power$ / Toughness$ (amounts), Types$ (card types; creature types are words only), Colors$ (names,
  OverwriteColors$), Keywords$ (KeywordList), RemoveCreatureTypes$ True, Duration$ Permanent; Defined$ or a target.
  AI: animates its own land (Defined$ Self) in its first main phase.
- Tests: test_rules.c TREETOP VILLAGE (3/3 green trampler, a land again next turn); scenario mtg_animate.

## MAGIC's "unless" costs that aren't mana (1.142.0)

- UnlessCost$ as a whole Cost (AbilityUtils.handleUnlessCost): Return<n/Type>, Discard<n/Type|Random>, Sac<n/Type>,
  PayLife<n>, ExileFromGrave<n/Type>, DamageYou<n> (new in Mtg_ParseCost: CostDamage, its source deals n to its player;
  activated abilities' Cost$ take it too), with or without mana. Parsed once per ability into gMtgUnlessCosts
  (MtgAbility.unless = index + 1); a mana-only one or an SVar amount stays on the old path (Mtg_Param).
- Mtg_ResolveStep: each payer who can pay it (Mtg_CanPay + Mtg_CostPayable) is asked MTG_CHOICE_PAY; yes ->
  Mtg_PayUnlessCost (mtg_game.c): mana and the at-once parts, then the picks through the casting costs' AskCost with
  costAlt 2 (CostNow reads gMtgUnlessCosts); the forCost answer goes on with ContinueResolve once the picks are done.
  resStage 0xC0 is set first, so the ability does nothing and its subs resolve. A Sac pick there leaves sacPower alone.
- Board: the question names the cost in words (UnlessWords: "return 1 Island?"); AI pays unless it leaves it at 5 life
  or less, or costs two sacrifices / three returns.
- Unlocked 37: the Karoos and the Invasion lairs, Balduvian Horde / Bog Elemental / Masticore, Lava Blister, Browbeat...
  Still out (12): X / Y amounts, PutCardToLibFromGrave, ExileFromGrave<1/All>, Sac<4/...>, DefinedCost_Self.
- Tests: test_rules.c TestUnless (CORAL ATOLL paid / not / can't, BALDUVIAN HORDE, LAVA BLISTER); scenario mtg_unless.

## MAGIC's delayed triggers (1.143.0)

- MTG_API_DELAYED_TRIGGER (DelayedTriggerEffect), Mode$ Phase only: Phase$ (Upkeep, EndCombat, End of Turn... the
  trigger table's steps), ValidPlayer$ Player / You, NextTurn$ True, RememberObjects$ (Self, Targeted, ParentTarget, or a
  Triggered... name of the trigger it runs under), Execute$ an SVar. Mtg_MakeDelayedTrigger (mtg_trigger.c) builds an
  MtgTrigger from the ability's own params at load (zones 0: no card carries it) and parses Execute$ (MtgAbility.delayed).
- MtgDuel.delayed[MTG_MAX_DELAYED]: {trigger, source, obj remembered, controller, turn, nextTurn}, added as the effect
  resolves. StartStep's "at the beginning of" point calls Mtg_FireDelayed after TrigEvent(PHASE): each whose step it is
  (and, with NextTurn$, from a later turn; ValidPlayer$ You: on its controller's turn) joins d->pending with trigObj =
  the remembered object, and is gone. Defined$ DelayTriggerRemembered / ...LKI = e->trigObj.
- Unlocked 36: the slowtrips (BLESSED WINE, CARRIER PIGEONS, FORESIGHT...), the basilisks and COCKATRICE, CINDER WALL,
  BROOD OF COCKROACHES, LIFELINE, WALL OF TEARS... Still out: SpellCast / ChangesZone modes (ThisTurn$), Spawner>,
  delayed triggers whose Execute$ uses an untranslated effect.
- Tests: test_rules.c TestDelayed (BLESSED WINE next upkeep only, THICKET BASILISK at end of combat); scenario mtg_delayed.

## MAGIC's damage prevention (1.144.0)

- MTG_API_PREVENT_DAMAGE (PreventDamageEffect): Amount$ (any amount Mtg_Amount knows) onto each target or Defined$:
  MtgObj.prevent / MtgPlayer.prevent, a shield of "the next n damage" that Mtg_DealDamage uses up first (before
  protection and the creature check; MTG_EV_PREVENTED a/b/c = source / object or -1 - player / amount, the board's
  "n damage to X was prevented."), cleared by EndOfTurnCleanup.
- AI: on its own creature about to die (AboutToDie) without a shield, or on itself at 6 life or less while the other
  side attacks; Helps() counts it as helping (trigger targets).
- Unlocked 42: CLERGY EN-VEC, FEMEREF HEALER, ALABASTER WALL, CONSERVATOR, BANDAGE, BATTLEFIELD MEDIC, AVEN REDEEMER...
  Still out: DividedAsYouChoose, PreventionSubAbility / ShieldEffectTarget, Activation$ / Activator$ limits.
- Tests: test_rules.c TestPrevent (SHOCK into a 1-damage shield, CONSERVATOR on its player, gone at end of turn);
  scenario mtg_prevent.

## MAGIC's control changes (1.145.0)

- MTG_API_GAIN_CONTROL (GainControlEffect): sets MtgObj.effCtrl (new controller + 1), effUntil (LoseControl$ as
  MTG_CTRL_EOT / LEAVES / LOSE / UNTAP) and effSource; Untap$ True untaps, AddKWs$ (Haste) goes on tempKeywords.
  NewController$ You (default), ParentTarget or a Triggered... player; a target player with Defined$ ("target opponent
  gains control of CARDNAME": Jinxed Idol, Custody Battle) is the new controller of the Defined$ card.
- mtg_game.c ControlLayer (from StateBasedActions and the end of EndOfTurnCleanup, so a Threaten ends before the next
  untap step): a static's controller (Control Magic) first, else effCtrl, else back to ctrlBase; an effect ends when its
  source leaves play / changes controller / untaps (its bits), EOT ones at cleanup. A new controller: sick, out of
  combat, MTG_EV_CONTROL (the board's "You gain control of X."). Zone changes reset it (ResetPermanentState).
- AI: their best creature for good / while its source lasts in a main phase; Threaten only in its own first main phase
  on something that can attack; a curse given to the opponent (6).
- Unlocked 17: THREATEN, ALADDIN, HELM OF POSSESSION, SLEEPER AGENT, RUBINIA SOULSINGER, JINXED IDOL / RING, CUSTODY
  BATTLE, WELLSPRING... Still out: AllValid$, TargetsForEachPlayer$, Dominate's cmcLEX targets, a second target.
- Tests: test_rules.c TestControl (THREATEN untapped + haste then back; ALADDIN's artifact back when Aladdin dies);
  scenario mtg_control.

## MAGIC's counters of every kind (1.146.0)

- Kinds are Forge's CounterType names interned by Mtg_CounterKind (mtg_script.c; MTG_CTR_P1P1 / M1M1 stay the old
  counters11 count). MtgObj ctrKind[4] / ctrNum[4] hold the rest; Mtg_CounterPT reads P/T kinds from the name (P2P2,
  P1P0, M0M1...) for Mtg_Power / Toughness. Mtg_Counters / Mtg_AddCountersKind (never below 0; MTG_EV_KCOUNTERS, the
  board's "X gets 2 charge counters." and an amber count in the card's bottom left corner). Zone changes clear them.
- PutCounter of any kind (no target: on itself), PutCounterAll (ValidCards$), RemoveCounter (CounterNum$ n or All);
  K:etbCounter:TYPE:N / :X (MtgCardDef.etbKind/etbNum/etbX: on entering, X from the spell's stack entry);
  cost SubCounter<n/TYPE> (MtgCost.subCtrN/Kind, off the source); amount Count$CardCounters.TYPE; Valid property
  counters_<GE|LE|EQ|NE|GT|LT><n>_<TYPE>.
- AI: P/T-raising counters on its own creatures in a main phase, curse / shrinking ones on theirs, charges at the end
  of the other's turn.
- Unlocked 44: the Spikes (Spike Feeder, Spike Weaver's kin...), TRISKELION, SERRATED ARROWS, LOTUS BLOSSOM, ICEBERG,
  TIME BOMB, BOUNTY HUNTER, TORCH SONG, LIVING ARMOR... Still out: SubCounter<X/...>, AddCounter costs, the Mana Batteries
  (their mana with X), UpTo$, counters moved between permanents.
- Tests: test_rules.c TestCounters (SPIKE FEEDER, SERRATED ARROWS, counters_ specs); scenario mtg_counters.

## MAGIC's library positions and tutors (1.147.0)

- LibraryPosition$ (0 the top, -1 the bottom, n under n cards) on ChangeZone / ChangeZoneAll to the Library:
  Mtg_PutInLibrary (mtg_game.c: Mtg_MoveTo to the top, then moved in the owner's library array). A ChangeZone to the
  Library with no target or Defined$ moves the card itself (Cromat).
- Tutors: a search from the Library to the Library (ChangeNum$ 1, no Reorder$) puts the find on top and
  Mtg_ShuffleLibraryBelow shuffles the rest under it (resStage 0x20 says something was found); from the Hand to the
  Library any number (each pick on top).
- sApiParams holds 12 names per effect now (Mtg_ApiParamsKnown reads all 12).
- Unlocked 30: ENLIGHTENED / MYSTICAL / VAMPIRIC / WORLDLY TUTOR, AURA EXTRACTION, REPEL, TIME EBB, SUBMERGE, CROMAT,
  PLOW UNDER, REINFORCEMENTS, the Informers... Still out: Reorder$, a target player's hand to their library,
  ConditionCheckSVar$ choices (Ether Well), Chooser$.
- Tests: test_rules.c TestLibraryPosition (AURA EXTRACTION, ENLIGHTENED TUTOR, bottom / 2 down); scenario mtg_libtop.

## MAGIC's state triggers and "whenever it is dealt damage" (1.162.0)

- Mode$ Always (MTG_TRIG_ALWAYS): Mtg_CheckStateTriggers, run after state-based actions each time a player would get
  priority, puts one waiting for each permanent whose IsPresent$ (and CheckSVar$) holds, unless one of its own already
  waits, is on the stack or resolves (603.8). "When you control no Swamps, sacrifice CARDNAME."
- Mode$ DamageDoneOnce (MTG_TRIG_DAMAGE_DONE_ONCE): fired with each DamageDone event (Mtg_DealDamage), the same keys
  and TriggeredSource / TriggeredTarget, TriggerCount$DamageAmount its amount. (Simultaneous combat damage from two
  creatures to one target is two triggers here, not one: a small difference from 120.3.)
- Unlocked 29: COVETOUS DRAGON, EMPEROR CROCODILE, BARBARIAN OUTCAST, ENDANGERED ARMODON, FLOODGATE, the sea creatures
  that need an Island (SEA SERPENT, DANDAN, MANTA RAY, PIRATE SHIP...), JACKAL PUP, FUNGUSAUR, PHYREXIAN NEGATOR, FILTHY
  CUR, WALL OF ESSENCE / HOPE / SOULS, BINDING AGONY, DRUID'S CALL, REPERCUSSION...
- Tests: test_rules.c TestStateTrig.

## MAGIC's "becomes the target" (1.161.0)

- Mode$ BecomesTarget (MTG_TRIG_BECOMES_TARGET): mtg_game.c TargetEvent fires for each target as a spell or ability
  goes on the stack (DoAction's first target, PayCostPick's further ones, a triggered ability's own as it's put on the
  stack). The event: obj the targeted card (or player in ev.player), obj2 the spell or the ability's source, objCtrl
  the one who targets. TriggeredTarget / TriggeredSource.
- ValidTarget$ is a card or player spec (both alternatives work: "You,Permanent.YouCtrl"); ValidSource$ "SpellAbility.X"
  reads as "Card.X" (the spell or the ability's source), "Spell.X" only a spell on the stack (SourceSpec); OppCtrl also
  needs the one who targets to be an opponent.
- Unlocked 19: ANGELIC PROTECTOR, CEPHALID ILLUSIONIST / ARISTOCRAT, COWARDICE, CLOUD COVER, SKULKING GHOST / FUGITIVE,
  DARU SPIRITUALIST, CURSED MONSTROSITY, SPINAL GRAFT, TETHERED SKIRGE, SLEEPING POTION...
- Tests: test_rules.c TestBecomesTarget.

## MAGIC's trigger modes Taps and LandPlayed, other players' "may" (1.160.0)

- Mode$ Taps (MTG_TRIG_TAPS: Mtg_Tap fires it when a permanent on the battlefield becomes tapped, mana payments
  included) and Mode$ LandPlayed (MTG_TRIG_LAND_PLAYED: a land played from the hand, DoAction), each with ValidCard$
  and TriggeredCard.
- OptionalDecider$ TriggeredCardController / TriggeredSourceController (MtgStackEntry.optional 3: trigCtrl decides) and
  TriggeredPlayer (4: trigPlayer); ContinueResolve asks that player.
- Trigger CheckSVar$ / SVarCompare$: checked with IsPresent$ as it triggers and as it resolves (Present).
- Valid Player.EnchantedController (Mtg_ValidPlayerFrom: the controller of what its source, an Aura, is attached to;
  triggers pass their host) and Card.StrictlySelf (as Self).
- Unlocked 37: CITY OF BRASS, PSYCHIC VENOM, CITY OF TRAITORS, BURGEONING, LAND TAX, YAVIMAYA ELDER, FECUNDITY, CURSED
  LAND, LINGERING DEATH, WARP ARTIFACT, FEEDBACK, SEIZURES, BLIGHT, LIFETAP, AVEN FISHER...
- Tests: test_rules.c TestTrigModes.

## MAGIC's "can't be countered" (1.159.0)

- R: Event$ Counter | Layer$ CantHappen: ValidCard$ Card.Self with ValidSA$ Spell is MtgCardDef.cantBeCountered (the
  spell on the stack); from the battlefield (ActiveZones$) ValidSA$ Spell.<kind> is a static MTG_STATIC_CANT_BE_COUNTERED
  over that kind. CounterSpell leaves such a spell on the stack; the AI never aims a counter at one.
- Untap replacements read IsPresent$ / CheckSVar$ too (WALKING DREAM); Valid inZoneBattlefield ("by creatures": a
  permanent, not a spell). ParseRepl's IsPresent / CheckSVar are read for every event (only Untap and DamageDone use them).
- Unlocked 11: BLURRED MONGOOSE, GAEA'S HERALD, ROOT SLIVER, OBLITERATE, SCRAGNOTH, VEXING BEETLE, NO MERCY, TEPHRADERM,
  UNCLE ISTVAN, ARGOTHIAN PIXIES, WALKING DREAM.
- Tests: test_rules.c TestCantCounter.

## MAGIC's "a source of your choice" (1.158.0)

- ChooseSource (MTG_API_CHOOSE_SOURCE): a permanent or a spell on the stack of the Choices$ kind (Emblem alternatives
  dropped), picked by its controller (AskPick when more than one; MTG_EV_CHOSEN: "You choose Lightning Bolt.") into
  MtgDuel.chosen1 / chosenSeq; Cleanup ClearChosenCard$; Defined$ ChosenCard; Valid ChosenCard / ChosenCardStrict
  (Mtg_ChosenCard: the Effect's own pick while gMtgEffCtx is set, else the duel's) and <Color>Source.
- An Effect keeps the pick it began with (MtgEffect.chosen1). Its "the next time ..." replacement: ReplaceWith$ an SVar
  exiling the Effect with PreventionEffect$ True (MtgStatic.oneShot: prevented once, MtgEffect.used, gone at the next
  check), or gaining that much life first ("DB$ GainLife | ... LifeAmount$ X" with X ReplaceCount$DamageAmount:
  gainLife). ConditionPresent$ Card,Emblem reads as Card.
- AI (AILogic NeedsPrevention): ThreatFrom / BestThreat, the source of the kind about to deal it the most damage (their
  damage spell or ability at it on the stack, an unblocked attacker once blockers are declared; not one an Effect of its
  own names already); used at 2 or more, and that source picked.
- Unlocked 26: the CIRCLES and RUNES OF PROTECTION, PENTAGRAM OF THE AGES, REVERSE DAMAGE, CHO-ARRIM ALCHEMIST, RIGHTEOUS
  AURA, SANCTUM GUARDIAN, PILGRIM OF JUSTICE / VIRTUE... Still out: redirecting damage (REFLECT DAMAGE, JADE MONOLITH,
  BEACON OF DESTINY: ReplaceWith$ DealDamage), ImprintCards$ (SAMITE BLESSING).
- Tests: test_rules.c TestChooseSource; scenario mtg_choosesrc.

## MAGIC's damage prevention and "doesn't untap" for a while (1.157.0)

- Replacement effects R: Event$ DamageDone | Prevent$ True (Forge's ReplacePreventDamage) as statics of mode
  MTG_STATIC_PREVENT_DAMAGE (mtg_static.c ParseRepl): ValidTarget$ split into its cards' part (affected) and its
  players' (targetPlayer: You, Player, Opponent, Player.IsRemembered), ValidSource$ (Emblem alternatives dropped),
  IsCombat$, DamageAmount$ LEn, IsPresent$, CheckSVar$; Secondary$ only hides a line. Mtg_DamagePrevented reads the
  battlefield's and the Effects' in force; Mtg_DealDamage asks it before any shield and logs MTG_EV_PREVENTED for the
  whole amount ("3 damage to Callous Giant was prevented.").
- Fog (MTG_API_FOG): MtgDuel.fog, all combat damage this turn, cleared at cleanup.
- Effects with ReplacementEffects$ (Mtg_ParseEffectReplacement, kept with its statics in effStatics): the prevention
  above with ActiveZones$ Command, and Event$ Untap | Layer$ CantHappen (ValidStepTurnToController$ You or
  Player.Activator: the untap step that would untap it). New durations: UntilTheEndOfYourNextUntap (MTG_EFF_AFTER_UNTAP,
  pruned after its controller's untap step) and UntilUntaps (MTG_EFF_UNTIL_UNTAPS: over once its source untaps).
- K:You may choose not to untap CARDNAME (MtgCardDef.mayNotUntap): chosen for its player while an UntilUntaps Effect
  of its own holds something (ICE FLOE, AMBER PRISON, MANA LEECH, SAND SQUID, WHIP VINE); otherwise it untaps.
- Valid Player.IsRemembered (a player the chain or the Effect remembers).
- AI: a Fog (or a prevention Effect for a whole side) in the opponent's attack once blockers are declared, when the
  damage coming would kill it or leave it low or one of its creatures is about to die (FogScore); "by target
  creature" at one of their attackers, "to target creature" on its own about to die.
- Unlocked 42: FOG, HOLY DAY, LULL, SPORE FROG, DAWNSTRIDER, CALLOUS GIANT, ENERGY FIELD, MUZZLE, DIVINE LIGHT, WALL OF
  VAPOR, KOR HAVEN, RESTRAIN, ICE FLOE, SAMITE ALCHEMIST, SAFEGUARD... Still out: ReplaceWith$ (damage redirected or
  changed), Event$ Moved / Draw / Counter replacements, ChooseSource$ ("a source of your choice": 45).
- Tests: test_rules.c TestPreventAll (and GoToTurn: GoTo stops where a player has priority in the other's step too);
  scenario mtg_preventall.

## MAGIC's effects for a while (1.156.0)

- Effect (MTG_API_EFFECT, Forge's EffectEffect with only StaticAbilities$): MtgDuel.effects[12] (MtgEffect: the
  ability, its source and that source's seq, controller, until, ExileOnMoved, up to four remembered objects with their
  seq or players). Its statics are SVars parsed at load (Mtg_ParseEffectStatic: ParseOne, kept off the card's own
  list) into MtgAbility.effStatics.
- Mtg_StaticMods (ModsBy) and Mtg_StaticForbids (ForbidBy) read the effects in force too, with gMtgEffCtx set so
  IsRemembered / Player.IsRemembered read the effect's list (a remembered card that has moved since is a new one).
- Duration$: none (cleanup), Permanent, UntilHostLeavesPlayOrEOT, AsLongAsInPlay, UntilYourNextTurn (its controller's
  next untap step), UntilEndOfCombat; ExileOnMoved$ Battlefield ends it when what it remembers leaves; PruneEffects
  in state-based actions, untap, end of combat and cleanup.
- Statics newly read: AddHiddenKeyword$ "CARDNAME can't block." / "can't attack." (as CantBlock / CantAttack over
  Affected$), Caster$ / Activator$ Player.IsRemembered, ValidSA$ Activated.!ManaAbility, Mode$ CantRegenerate
  (Mtg_Destroy skips the shield).
- AI: a curse at the opponent's, an evasion on its own untapped creature before combat, a whole-board effect in its
  first main phase.
- Unlocked 25: FALTER, INFILTRATE, CEASE-FIRE, ABEYANCE, HURR JACKAL, DWARVEN WARRIORS, BOILING BLOOD, INSTIGATOR,
  BULLWHIP, TELEPORT, TRAILBLAZER... Still out: Effects with ReplacementEffects$ (78) or Triggers$ (21).
- Tests: test_rules.c TestEffect; scenario mtg_effect.

## MAGIC's Auras that watch their creature, "damaged by" (1.155.0)

- Valid AttachedBy (as EnchantedBy): the object its source, an Aura, is attached to; a trigger's ValidCard$
  Card.AttachedBy watches the enchanted creature (dies, attacks, deals damage, is blocked...).
- MtgObj damagedBy[3]: the sources that dealt it damage this turn (Mtg_DealDamage), cleared at cleanup and when it
  changes zones; Valid DamagedBy reads it (a ChangesZone trigger looks before the move: SENGIR VAMPIRE). New cards
  and tokens start with MTG_NO_OBJ there.
- Valid MultiColor (two or more colors).
- Unlocked 33: ELEPHANT GUIDE, SENGIR VAMPIRE, BARON SENGIR, VENOMOUS FANGS, SQUEE'S EMBRACE, FUNERAL MARCH, CURIOSITY,
  SHADE'S FORM, REWARDS OF DIVERSITY... Still out: gotBlockedThisTurn, wasCastFromYourHandByYou, kicked.
- Tests: test_rules.c TestAttachedDamaged; scenario mtg_aura_trig.

## MAGIC's AI look-ahead and random-deck duels (1.154.0)

- mtg_ai.c Lookahead: an action whose kind ScoreBase has no score for (RepeatEach, SetLife, a Reveal's chain...) is
  played on a copy of the duel (MtgDuel is plain data, about 25 KB), both passing until it has resolved with this AI
  answering its choices (no look-ahead inside one: sSimulating), and Eval (life x2, permanents' worth, cards in hand)
  compared before and after; cast in a main phase when it gains more than 2.
- tools/mtg/test_rules.c TestRandomDuels: 30 duels between random two-color decks of every playable card (nine
  cards, four each, 24 basics) under the sanitizers; each must end with no refused answer. 300 were run once for
  1.154.0 (longest 108 turns).
- Test TestAiLookahead (ACIDIC SOIL cast against more lands, kept when it hurts its caster more).

## MAGIC's "for each" spells and SetLife (1.153.0)

- RepeatEach (MTG_API_REPEAT_EACH): RepeatSubAbility$ (MtgAbility.repeatSub, parsed at load; no RepeatEach inside)
  once for each RepeatPlayers$ (Player in turn order, Opponent / Player.Opponent) or RepeatCards$ (a spec in Zone$,
  the battlefield by default). Each item is remembered while its run resolves (players as MTG_REM_PLAYER + p in
  MtgDuel.rem) and forgotten after it, so what the runs remember stays (Harsh Mercy's way). State: MtgDuel repAb /
  repReturn / repIdx / repCount / repItems / repStart, stepped in ContinueResolve after a coin's branch.
- Read by Defined$ Remembered (players too) / Player.IsRemembered (also an UnlessPayer$), Valid RememberedPlayerCtrl /
  RememberedPlayerOwn; Remembered$Amount counts the cards only. DamageMap$ / ChangeZoneTable$ are read (damage is
  dealt one item after the other).
- SetLife (MTG_API_SET_LIFE): a player's life becomes LifeAmount$ (MTG_EV_LIFE with the difference).
- The AI doesn't cast RepeatEach / SetLife / Reveal spells yet (score 0).
- Unlocked 11: ACIDIC SOIL, PRICE OF PROGRESS, BIORHYTHM, BLESSED WIND, STRONGHOLD DISCIPLINE, WING STORM, OMEN OF
  FIRE, NATURE'S RESURGENCE, KAMAHL'S SUMMONS, WAITING IN THE WEEDS, STERN JUDGE.
- Tests: test_rules.c TestRepeat; scenario mtg_repeat.

## MAGIC's choices among a player's own cards (1.152.0)

- ChangeZone with ChangeType$ from the Battlefield or a Graveyard (Hidden$ True: "return a creature you control to
  its owner's hand", "return a basic land card from your graveyard"): its controller picks ChangeNum$ of their own
  cards of the kind there (EachChooses), never optional; the spec must say whose (YouCtrl / YouOwn). From a graveyard
  onto the battlefield, under its controller.
- The board asks "Return which?" / "Exile which?" for them (PickVerb); the AI gives up the least valuable
  (mtg_ai.c GivesUpOwn), a find from the library or onto the battlefield stays the most useful.
- Unlocked 15: SHRIEKING DRAKE, SILVER DRAKE, HARVEST WURM, MARSH CROCODILE, STEEL LEAF PALADIN, FALSE MEMORIES,
  ROFELLOS'S GIFT, TERRAIN GENERATOR... Still out: OriginAlternative$, Chooser$, Origin$ Sideboard (the Wishes).
- Tests: test_rules.c TestHidden; scenario mtg_bounce.

## MAGIC's remembered cards, conditions and reveals (1.151.0)

- MtgDuel rem[16] / remCount: the resolving chain's remembered objects (Forge's card.getRemembered), emptied as a
  chain starts (ResolveTop) and by Cleanup's ClearRemembered$. Remember*$ on any effect (RememberChanged$, ...Milled$,
  ...Discarded$, ...Destroyed$, ...Sacrificed$, ...Drawn$, ...Tokens$) sets d->remWatch while it resolves and
  Mtg_MoveTo remembers what it moves (a Dig only into its first zone); RememberTargets$ the target, RememberRevealed$ the
  revealed; ForgetOtherRemembered$ starts over. Read by Defined$ Remembered / RememberedLKI / RememberedCard, Valid
  IsRemembered, Remembered$Amount, Remembered$CardPower / Toughness / ManaCost, DelayedTrigger RememberObjects$.
- Conditions (mtg_effects.c ConditionMet, checked once as an ability starts: d->resCondAb / resCondSkip):
  ConditionDefined$ + ConditionPresent$ + ConditionCompare$ (without Defined$: permanents on the battlefield), and
  ConditionCheckSVar$ + ConditionSVarCompare$; not met, the ability is passed by and its chain goes on.
- Reveal (MTG_API_REVEAL): RevealValid$ cards from a hand, AnyNumber$ reveals every one that may be (always the most
  for the cards in the pool), Random$ one at random; MTG_EV_REVEAL's line "You reveal Giant Growth."
- A chain's one target in a later sub-ability (Scent of Ivy's Pump): taken by the first ability as it's cast
  (MtgAbility tgtFromSub / tgtShared, mtg_script.c sShareTop); the first ability's own effect never acts on it; the
  AI weighs the action as the targeting ability.
- MTG_MAX_DEFINED is 16 (Defined$ Remembered can name many).
- Unlocked 39: SCENT OF IVY / BRINE / CINDER / NIGHTSHADE, the Seers, SOUL REND, RUPTURE, STITCH TOGETHER, FORGET,
  URZA'S BAUBLE, PLANESWALKER'S FURY / MIRTH, SCROLL RACK, VOLCANIC ERUPTION, MOGG BOMBERS... Still out: Condition$
  (Threshold...), ChangeType$ Remembered.sameName, Effect, the Wishes.
- Tests: test_rules.c TestRemember; scenario mtg_reveal.

## MAGIC's mill and coin flips (1.150.0)

- Mill (mtg_effects.c MTG_API_MILL): NumCards$ off the top of You / Defined$ / a target player's library into the
  graveyard (Mtg_MoveTo, so graveyard triggers see them).
- FlipCoin (MTG_API_FLIP_COIN): Mtg_Random(d, 2) in the duel's own stream (the same in every copy of a duel online);
  MtgAbility winSub / loseSub are WinSubAbility$ / LoseSubAbility$ parsed as chains (mtg_script.c; a branch with
  another coin stays unsupported). The flip sets d->resFlip; ContinueResolve runs the branch, then the coin's own
  SubAbility$ (d->resReturn). Flipper$, NoCall$, RememberResult$, FlipUntilYouLose$ are not read yet.
- MTG_EV_COIN: the board's line "You flip a coin... you win!" / "they lose." with its sound.
- AI: mill at the opponent in a main phase (its own only when more follows: MENTAL NOTE); a coin's targets where the
  winning side wants them (Helps on the win branch).
- Unlocked 18: MILLSTONE, MENTAL NOTE, ALTAR OF DEMENTIA, RAY OF ERASURE, TOLARIAN SERPENT, BOTTLE OF SULEIMAN, GOBLIN
  BOMB, CHAOTIC GOO, WINTER SKY, ORCISH CAPTAIN...
- Tests: test_rules.c TestMillFlip (MILLSTONE, MENTAL NOTE, BOTTLE OF SULEIMAN over 12 seeds: both sides come up);
  scenario mtg_coin.

## MAGIC's activation limits (1.149.0)

- MtgAbility actLimit / actSorcery / actMyTurn / actSteps from ActivationLimit$ n, SorcerySpeed$ True, PlayerTurn$ True
  and ActivationPhases$ (Forge's step names, "A->B" ranges and "A,B" lists: mtg_script.c ActivationRestrictions).
  Spells read PlayerTurn$ / ActivationPhases$ too (PANIC: only in combat before blockers).
- mtg_game.c ActivationTimingOk keeps an ability out of the offered actions; MtgObj usedAb[2] / usedN[2] count uses
  this turn (CountUse when activated; a Charm's mode counts as the charm), cleared in every untap step and when the
  object changes zones (ResetPermanentState). Mtg_AbilityUses reads them.
- The board: A on a card that can't be used says why (WhyNothing: "Only once each turn.", "Only twice each turn.",
  "Only during your turn.", "Only during an upkeep.", "Not at this point of the turn.", "Only when you could cast a
  sorcery."), logged as "mtg: nothing to do: ...".
- Unlocked 41: PIT IMP, ROOTWALLA, FIRE DRAKE, RECURRING NIGHTMARE, QUIRION RANGER, WIREWOOD SYMBIOTE, VOLRATH'S
  GARDENS, PANIC, SNAKE BASKET, THOPTER SQUADRON... Still out: ActivationLimit$ X / GE4, GameActivationLimit$.
- Tests: test_rules.c TestActivation (PIT IMP twice, RECURRING NIGHTMARE as a sorcery, PANIC in combat); scenario
  mtg_actlimit.

## MAGIC's look at the top cards (1.148.0)

- Dig (mtg_effects.c Dig): DigNum$ cards off the top of the target / Defined$ player's library (TopCards), ChangeNum$
  of them (a number, X, or All with ChangeValid$) to DestinationZone$ (Hand by default; Battlefield with Tapped$,
  Graveyard, Exile, Library with LibraryPosition$), the rest to DestinationZone2$ (the Library's bottom by default,
  LibraryPosition2$ 0 = the top). The player picks one card at a time with AskPick (resPicks counts the picks); a
  ChangeValid$ the cards can't meet leaves the rest for the second zone.
- The board asks "Take which?" for it (PickVerb; a search of the library still says "Find").
- The AI casts it in its main phases (7) and takes the most useful card (Choose).
- Unlocked 21: IMPULSE, ANCESTRAL MEMORIES, SLEIGHT OF HAND, PROPHETIC BOLT, GOBLIN RINGLEADER, WORLDLY COUNSEL, CALL OF
  THE WILD, BROWSE, DIABOLIC VISION, SEALED FATE, ZOOLOGIST... Still out: Dig with the Library first (Precognition),
  RememberChanged$, Chooser$, Upto$ / a choose-up-to count, ExileFaceDown$, RandomChange$, SkipReorder$.
- Tests: test_rules.c TestDig (IMPULSE picks among four, the rest at the bottom; ANCESTRAL MEMORIES two of seven, five
  to the graveyard); scenario mtg_dig.

## Save layout and migration (1.60.1)
The save (SaveBlock1/2, storage) must keep the same bytes on Linux and Windows and from version to version. 1.60.0 added
a byte to struct ObjectEvent, which MinGW's bitfield layout grew to 40 bytes: Windows saves moved every later field by 64
(0 badges, a divide by zero in DEWFORD's trends). Since 1.60.1:
- Graphics ids past 0xFF live in spare bits: ObjectEvent `graphicsIdHi:4` in the first bitfield word (ids up to 0xFFF),
  ObjectEventTemplate {localId, graphicsIdLo, kind, graphicsIdHi}. Use OBJ_GFX_ID / SET_OBJ_GFX_ID / TEMPLATE_GFX_ID.
- include/mp_savefix.h, src/mp/mp_savefix.c: the save format is the "<save>.region" sidecar's 'SAVF' chunk (0 = no
  sidecar, up to 1.59; 1 = 1.60.0; 2 = now). save.c reads SaveBlock1's sectors raw, accepts 1.60.0's Windows sizes
  (+64 in the last sector, SectorChecksumOk) and squeezes them back (MP_SaveFix_StoreSaveBlock1); LoadGameSave reads
  the sidecar before the objects and MP_SaveFix_Migrate fixes the template bytes and the high id bits once per load.
- Guards: tools/test/save_layout.py compiles the saved structs with gcc and MinGW and compares every size and offset with
  tools/test/save_layout.txt (`--update` only for a deliberate format change, with a migration step and a new
  MP_SAVE_FORMAT); tools/test/check_scripts.py checks bufferstdstring indices against gStdStrings (Quetzal's 0x1E-0x2D
  are there; ScrCmd_bufferstdstring writes "" past the table). Both run first in regress.sh and in the release workflow.
- tools/test/save_compat.sh [SAVE]: a save as it was before 1.60, as 1.60.0 Linux and as 1.60.0 Windows must load to the
  same `mp savesum` and continue.
- tools/test/map_sweep.sh [G0 G1]: every map started on directly, A mashed through its arrival scripts, a few steps;
  a crash, a hang or a full heap fails (the end of regress.sh runs groups 0-39). It found TRAINER TOWER's placeholder
  (Quetzal_EventScript_84736F6, from the rip) opening a message box in an ON_RESUME script, which hangs: the tower is
  closed then (receptionist and gate said so); since 1.111.0 it is FireRed's again (audit case 10, test kanto_trainer_tower).

## Crash hunts and the region openings (1.60.2)
- tools/test/trainer_sweep.sh [IDS]: every trainer battle (HOENN 1-854, JOHTO / KANTO 864-1660), two Lv. 100 MEWTWO
  with BITE against the trainer's team at 1 HP and 1 max HP (MOEMON_TEST_FOE_HP1, test-only, battle_main.c); `mp trainer
  ID` starts one (battle_setup.c MP_Debug_TrainerBattle), `mp battlestyle 1` = SET. A Lv. 100 team that still wins
  leaves the harness in the party screen: a timeout there is the test, not the game.
- Trainer numbers 1022-1024 are Emerald's TRAINER_FRONTIER_BRAIN / PLAYER / SECRET_BASE: gen_trainers.py puts the
  Johto / Kanto trainers that landed there past the end (1658-1660); MP_Region_LoadFromSave moves their beaten flags.
- New games in JOHTO / KANTO: CB2_NewGame fades in (no ExecuteTruckSequence, which drew the truck's door into the
  house), BIRCH's farewell per region (main_menu.c, MP_Region_StartChoice), harness condition `regionmenu`.
- Quetzal's travelling visitors (JESSIE and JAMES, qz_specials.c TravelingEvent) wait for the region's League.
- Exit mats are FireRed's: one south-arrow tile under a one-tile mat (the warps either side are plain floor). The
  import once ran fix_warp_tiles.py, which took them for two-tile mats and gave the floor tiles beside each mat the
  arrow behaviour in their tilesets: every room using those floor tiles then showed an exit arrow walking down, and
  the GAME CORNER's exit moved off its mat (2026-11-21: the 71 tiles back as Quetzal / FireRed have them, the script
  gone). Never give a shared metatile a warp behaviour for one map's sake; scenario kanto_floor_arrows.
- No move tutors in KANTO (the user, 2026-11-21): FireRed's 15 (fix_move_tutors.py) give a TM once instead
  (tools/quetzal_port/tutors_to_tms.py, run once with pret/pokered; flags FLAG_KANTO_GOT_TM_* 0x1564-0x1573, so a save
  a tutor taught still gets the TM). RED's own TM givers in those places say RED's words: CELADON CITY TM131
  SOFTBOILED, CELADON DEPT. STORE 3F TM113 COUNTER, CINNABAR LAB TM125 METRONOME, the COPYCAT TM121 MIMIC (POKé DOLL),
  VIRIDIAN TM85 DREAM EATER, SILPH CO. 2F TM126 SELFDESTRUCT (RED's, not FireRed's THUNDER WAVE). FireRed's own keep
  their words, the offer made a gift: ROUTE 4 TM93 MEGA PUNCH / TM100 MEGA KICK, PEWTER MUSEUM TM114 SEISMIC TOSS,
  ROCK TUNNEL TM80 ROCK SLIDE, FUCHSIA TM90 SUBSTITUTE, VICTORY ROAD 2F TM105 DOUBLE-EDGE, FOUR ISLAND TM103 BODY
  SLAM, SEVEN ISLAND TM75 SWORDS DANCE, MT. EMBER TM64 EXPLOSION (Kai's TM for each move, TM93 on RED's: gen_tm3.py).
  CAPE BRINK's starter moves stay Quetzal's stand-in. Scenarios kanto_tutor_tms, kanto_move_people.
- Script numbers the import can't translate (a number set into a var, then additem VAR): check with a scan of
  `setvar VAR_0x80xx, N` before item / species / move commands; OAK's 5 POKé BALLS and RED's gift were the two.
- QzBufferLastReceivedMonForNickname reads gMpLastGivenMonPlace / Slot (pokemon.c GiveMonToPlayer), not VAR_RESULT.

## MOéMON in JOHTO's and KANTO's text (1.62.4)
- tools/moemon_text/moe_words.py: HOENN's rule as code (moe()): every POKé word -> MOé (POKéMON -> MOéMON, POKéDEX ->
  MOéDEX, POKéMANIAC, POKéRUS...; mixed case in capitals), POKé BALL(S) kept (the item's name; MOé FLUTE and MOé DOLL
  are the items' names). Run on JOHTO's and KANTO's map scripts and data/scripts/qz (.string lines only: 1761
  lines); re-run it after re-importing Quetzal's scripts.

## Running outdoors in JOHTO and KANTO (1.62.2)
- Some of Moemon Quetzal's outdoor maps forbid running (allow_running false on 21 JOHTO towns / routes: CHERRYGROVE
  CITY, ROUTE 23 and 26, the NATIONAL PARK, the SAFARI ZONE, MT. SILVER's outside...). The user called that silly:
  bike.c IsRunningDisallowed ignores the map flag on outdoor maps (IsMapTypeOutdoors: town, city, route, ocean route)
  outside HOENN, so re-imported maps need no edit. Indoor maps keep no running (the user's rule), caves keep their
  flag, HOENN keeps Emerald's; metatiles that forbid running still do.
## SINNOH (released in 1.63.0)
The region from start to HALL OF FAME and its postgame; everything below in this section and the next. Where to start
for a change: maps and people tools/sinnoh/gen_maps.py, words tools/sinnoh/words*.py + gen_words.py, story people
story_people.py, trainers gen_trainers.py, legendaries and story battles legends.py, gyms gen_gyms.py + s3d_gyms.c,
places of the game's own data/scripts/sinnoh_places.inc, the frontier s3d_hall.c / s3d_frontier.c, the engine s3d.c.
Every generator is re-run from the repository with the decomp's folder: `python3 -I tools/sinnoh/<gen>.py
POKEPLATINUM_DIR` (tools/sinnoh/fetch_decomp.sh DIR gets one), then `make`.

## A new game in SINNOH (1.63.1)
- BIRCH's region menu (main_menu.c sMenuActions_Region / sRegionMenuRegions) lists KANTO, JOHTO, HOENN, SINNOH in that
  order (REGION_MENU_FIRST_ROW: the cursor starts on HOENN); rows map to REGION_* through sRegionMenuRegions.
- MP_Region_StartNewGame SINNOH: the player wakes in TWINLEAF's house 2F (8,5) with no POKéMON, B-dash on, the heal
  spot TWINLEAF, VAR_SINNOH_ARRIVAL 2 (as if the boat had brought them) and FLAG_SINNOH_NEW_GAME (0x3D38).
- No team: StandardWildEncounter gives no wild battles while the party is empty; every story battle (legends.py) and
  BARRY first checks getpartysize -> Sinnoh_EventScript_StoryNoTeam.
- ROUTE 201's briefcase (story_people.py ROUTE_201_BRIEFCASE, need NEW_GAME unless STARTER): Sinnoh_EventScript_Briefcase,
  the special Sinnoh_StarterMenu (TURTWIG / CHIMCHAR / PIPLUP, Lv. 5), FLAG_SINNOH_STARTER (0x3D39). PROF. ROWAN's lab
  (Sinnoh_EventScript_RowanLab) then gives the POKéDEX and 5 POKé BALLS to a player without one.
- Debug `mp emptyparty` (party and POKéDEX flag cleared); test sinnoh_newgame.

## The KANTO / JOHTO starter table and BLUE's teams (1.63.2)
- The user's design (docs/user_images/57.png): OAK's / ELM's "choose one" ends with the player walking to the table's
  middle (qz_specials.c QzWalkToStarterTable: a path search over the map's collision and people to the first free
  tile below the middle ball, (9, 5) in both labs; the scripts wait with `waitmovement LOCALID_PLAYER`, since
  `waitmovement 0` waits on the last applymovement's object and let the table open mid-walk) and Emerald's starter
  screen in table mode (starter_choose.c MP_StarterTable_Open: the hand, the ball's wiggle, the label, the preview
  circle and YES / NO are Emerald's own; B does nothing: the table is left only with a POKéMON, 1.63.11). The table is drawn in full color under the
  layers (MP_StarterTable_Composite, src/mp/mp_startable_gfx.h from tools/moemon_starters/gen_table.py: the mock-up with
  its balls and hand painted out along the table's elliptical light bands, the right half the left mirrored).
- `special QzChooseStarterKanto/Johto` + `waitstate` keep their contract: RESULT the species (0 for B), plus VAR_TEMP_1
  the ball (0-2) and LAST_TALKED the ball's object (map objects at (8..10, 4)), so the region's own scripts go on.
  Only the region's three: KANTO BULBASAUR, SQUIRTLE, CHARMANDER (FireRed's order), JOHTO CYNDAQUIL, TOTODILE,
  CHIKORITA (sQzTableStarters; obtain_audit.py reads it). Harness condition `startertable`. Tests region_starter,
  region_starter_walk, kanto_rival_win / _lose.
- BLUE as in FireRed: he takes the ball strong against yours (OAK's script already walks him to it in FireRed's ball
  order; his line names it), and every BLUE battle (lab, ROUTE 22 twice, CERULEAN, S.S. ANNE, POKéMON TOWER, SILPH CO.,
  the CHAMPION) brings the version for his starter: qz_specials.c sQzBlueBattles / QzKantoRivalTrainer, read by
  mp_region.c MP_Region_TrainerData before the GEN 3 / GEN 5+ copies (FireRed's teams at every GENERATION). Quetzal had
  rewritten the SQUIRTLE versions; tools/moemon_starters/frlg_rival.py sets all 24 to FireRed's (pret/pokefirered's
  src/data/trainer_parties.h; --check to compare; re-run after re-importing Quetzal's trainers).

## SINNOH: nobody stands on a door (1.63.2)
- Platinum starts some people on a door mat for a scene; without the scene they shut players in or out. BARRY's mom
  in the player's house (she stood on the only door): her visit plays as in Platinum (sinnoh_places.inc
  Sinnoh_EventScript_RivalMomVisit: stepping next to the mat, she comes in, the player is pushed back a step the way
  they came, she talks, walks out and is gone; triggers from gen_maps.py EXTRA_TRIGGERS while VAR_SINNOH_ARRIVAL is 2,
  the visit sets 3: a trigger whose script only ends still holds the player on its tile, so its var turns it off).
  Moved beside the door (gen_maps.py OVERRIDES): CRASHER WAKE at PASTORIA's gym (with 3 badges: the 4th was shut in)
  and VEILSTONE's, the sailor in CANALAVE (his house's only door), STARK MOUNTAIN's policemen (the room's only way out).
  A scan for people on warp tiles is in the commit that did this; the rest are hidden for good (0x3FFF) or block on
  purpose until a story battle. Test sinnoh_rival_mom.

## SINNOH's briefcase: Platinum's starter screen (1.63.3)
- tools/sinnoh/build_starter.py draws Platinum's own scene ahead of time (pure Python: the release's runner has no
  Pillow / numpy; ~30 s) from res/prebuilt/graphic/ev_pokeselect.narc (fetch_decomp.sh PARTS 7): the upright case
  tipping over and opening with the balls hopping in (joint animation 0 on model 1, 41 frames), the cut to the open
  case (model 8) and the camera's six-frame move (-30 deg / 300 units to -50 deg / 200 at z 36, half fov 22 deg), each
  ball's rocking (73 frames) as patches, Platinum's glove (NARC 10/11); white light ahead, dark gray edge marking.
  Into the graphics pack as section STRT (before PKCH; s3d_gfx.c S3D_Gfx_Starter).
- tools/sinnoh/nitro.py JointAnim / Bca0: NSBCA joint animations (T / R / S tracks, steps 1/2/4 with lastInterp,
  pivot (Rot3) and 5-value (Rot5) rotations). Rot5: five u16, 13-bit _00 _01 _02 _10 _11 (>>3, fx12) and _12's low 15
  bits as a 1.15 number from their low 3 bits (v0 highest); its sign bit isn't stored: the row's unit length tells it.
  Both rotation kinds are stored for row vectors: transposed, as Node's full matrices. Model.draw(node_mats).
- The screen: starter_choose.c briefcase mode (MP_StarterBriefcase_Open, on top of the table mode): Task_BriefcaseIntro
  plays the frames at 30 a second (START skips), BriefcaseComposite draws the picture, the ball under the glove
  rocking and the glove under the GBA layers; Emerald's circle, cry and YES / NO; no labels; B closes the case.
  Sinnoh_StarterMenu (s3d_places.c) opens it when the pack has it, the list of names when not; VAR_RESULT the species.
  SpriteCB_StarterPokemon now lands from any spot (steps of at most the distance left). Test sinnoh_newgame.
- Not taken: Platinum's preview window (NARC 14, a white shape in tiles not yet laid out: Emerald's circle instead)
  and the glove's own animation (it bobs by a sine).

## Drop shadows and followers in grass and puddles (1.63.4)
- OPTIONS > DISPLAY > SHADOWS (gMpConfig.noShadows: 0 ON, the default; ini `shadows`): src/mp/mp_shadow.c gives every
  person on the field (object events: the player, NPCs in every region, friends) and every follower / Garden POKeMON
  (sprite->mpCastShadow, set by mp_follower.c's two sprite makers) a shadow sprite: an oval in a 32x16 frame (four
  sizes by the owner's width) at its feet, subpriority 255 (under every sprite) at the owner's priority (roofs and
  tree tops cover it). Its pixels darken what the backgrounds show there to half (sprite->mpShadow -> sprite.c
  gMpOamShadow -> gba_easy_draw.c ShadowPixel), so on SINNOH's 3D maps (drawn into the BG lines) too. None in water,
  while surfing / diving, for inanimate objects, hidden or clipped (swimming) owners. MP_Shadow_Update runs last in
  overworld.c OverworldBasic. Test shadows (`mp shadows [0|1]`: the option, or the count of shadows up).
- MP_SpriteDrawnRows (mp_shadow.c): a sprite's current frame's first and last drawn rows (cached by frame). The shadow
  sits at the picture's feet; a follower's water / ice reflection mirrors at them (mp_followfx.c SpriteCB_Reflection:
  a 64x64 POKeMON stands 16 higher in its frame and its reflection was drawn far below); a small follower (drawn
  rows < 22) in tall grass stands above the grass's top layer (priority 1: the top layer covered it whole).

1.67.0: shadows fade with the screen (gba_easy_draw.c ShadowKeepForFrame fits BG palette 0's shown colors against
its own, MP_FadeFit, and keeps that share of the darkening: a whole-screen fade to white or black takes them, a fade
of other palettes doesn't). A shadow sprite knows its owner (data[6]): an owner whose shadow id was reused by another
owner's shadow makes a new one (two owners used to move one shadow, the player's ending under an NPC off screen; `mp
shadows` prints each shadow's owner and "shadow shared" if it ever happens). A follower's reflection (a struct copy of
it) has no mpCastShadow. A small follower raised to priority 1 in tall grass behind its Trainer gives way to them:
sprite->mpUnder = the Trainer's sprite id + 1, sprite.c marks its OAM entries (gMpOamUnder, the Trainer's first
entry) and the renderer takes its pixels out of its layer where the Trainer's own pixels land (sUnderPix). Tests
follow_behind, follow_ground.

## Settings per save file, and switching save files in place (1.63.5)
- save_slots.c SaveSlots_File(name, shared): the save file in use's own moemon_coop.ini (mp_main.c ConfigPath),
  moemon_controls.ini (gamepad.c), moemon_display.ini (display.c Display_PreInit) and lobby.txt (mp_main.c
  MP_OnlineLobbyAddress) in saves/slotN/, each a copy of the shared one beside the game the first time a slot has none.
  No slots (--save / MOEMON_SAVE, every test) or the MOEMON_*_CONFIG overrides: the shared / given file as before. The
  updater's AutoUpdate still reads the shared moemon_coop.ini (app-wide). The card games' and every other side file were
  already "<save>.<x>" in the slot's folder.
- The title screen's SAVE FILE no longer starts the program again: SaveSlots_Switch sets the path and slot.txt,
  Platform_ReopenSaveFile (sdl2.c: the open file and the flash copy, as at the start), MP_SaveSlotChanged (mp_main.c: out
  of any room, the settings re-read and applied: LoadConfig, Gamepad_ReloadSettings, Display_ReloadSettings; lobby.txt
  read again; Tcg_ForgetSidecars: the three card collections and SEARCH lines), then main_menu.c MpReloadSave reads the
  save as intro.c does at boot and the main menu opens on it (ERASE of the file in use the same).
- sdl2.c ReadFlash: what isn't in the file reads as the flash copy (0xFF, erased flash): a new slot's empty file read
  nothing and kept the last file's sectors in the buffer ("erased due to corruption" after switching to an empty one).
- tools/test/save_slots.sh covers it (the switch in place, file 2's own settings copy).

## Settings that follow File 1, a new game's own settings, ERASE on A (2026-11-11)
- The user: "File 1 determines the default options for every subsequent save file, with changes only being made if the
  file changes them". save_slots.c SaveSlots_File: saves/slot1/<name> is the whole file; another slot keeps only what
  it changed in saves/slotN/<name>.own and reads saves/slotN/<name>, made again each time from File 1's with .own laid
  over it (MergeSet). The game writes the whole settings there as before and SaveSlots_Written (mp_main.c
  MP_SaveConfig, display.c WriteConfig, gamepad.c Gamepad_SaveSettings) keeps in .own the lines that differ from File
  1's (DiffSet; a repeated key such as spectate_friend is one setting). A file from before (no .own) keeps what it set
  that File 1 doesn't, once. Tests (--save / MOEMON_SAVE, the MOEMON_*_CONFIG files) don't use any of it.
- The options the save holds (TEXT SPEED, FRAME, NAME CASE, CREATURES, BUTTON MODE, SOUND, BATTLE SCENE, BATTLE STYLE,
  TYPE ICONS) and the TRAINER CARD's BADGE FADING / CARD TITLE are moemon_coop.ini keys too (gMpConfig.gameOpt,
  MP_GAMEOPT_*): applied to the save when it loads (save.c) and at a new game (new_game.c SetDefaultOptions), taken
  from the save when the settings have none (a save from before), written when OPTIONS closes (MP_GameOptions_Capture);
  mp_tcard.c reads its two from the settings. Log line "options: text speed ...".
- A brand-new game (File 1 without the file and nothing beside the game): the user's canonical list (save_slots.c
  sCanonicalCoop / Display / Controls): TEXT SPEED FAST, FRAME 1, NAME CASE UNCORRECTED, MOEMON, BUTTON MODE NORMAL,
  STEREO, MUTE IN BACKGROUND on, BIKE / SURF MUSIC on, BADGE FADING PLATINUM, CARD TITLE / SCALING on, PRINTED ART /
  backs, BATTLE SCENE on, SHIFT, MODERN anims, ENGLISH announcer, TYPE ICONS off, LEVEL SCALING on (MEDIUM, EVEN, AUTO,
  caps on, TO LEAGUE), GEN 4, MOVE KIND GEN 4, MEGA AUTO and Z / DYNAMAX / TERA off, FULLSCREEN, x4, SHARP FIT, no
  filter, DEFAULT color, VSYNC, 60, FOLLOWERS PMD, SINNOH PEOPLE MIXED, followers / GARDEN 80%, SHADOWS on, all
  controllers, A = RIGHT, STICK RUN off, RUMBLE on, icons AUTO, friends' screens on at 2x (BELOW: every new friend's
  place), AUTOSAVE 5, FLAG RANGE 5, MOENAV CALLS BATTLES, FRIEND FINDER BOTH, STREAMER off. A new game no longer turns
  STICK RUN off itself (the setting decides). Controller settings are never written unread (tests don't read them).
- ERASE: A on SAVE FILE asks too (SELECT did; A did nothing there). Erasing a file other than File 1 takes its own
  settings with it (it follows File 1's again); File 1's stay, every file's starting point.
- tools/test/save_slots.sh steps 6 and 7.

## Places outside HOENN: friends' places, GO TO FRIEND, where a POKéMON was met; SINNOH's signs solid (2026-11-11)
- mp_friends.c MP_IsValidMap checked a friend's map against a hand-written count of maps per group that knew HOENN's
  first 34 groups only (and was out of date for two of those): every friend in KANTO, JOHTO, SINNOH or ORRE showed "?"
  and GO TO FRIEND refused. It reads the generated src/data/mp_map_group_sizes.h now (tools/phone/gen_map_sizes.py).
- GO TO FRIEND outside HOENN (region_map.c QzNearestVisitedTown): the friend's town when FLY could go there, else the
  nearest one FLY could go to on the same town map (FLY's own sQzFlyDests / sSinnohFlyDests and QzCanFlyTo), landing as
  FLY does (its heal location). Never into or out of ORRE, and only a friend in the region you're in
  (MP_Friends_Destination); the piggyback ride hops off instead of following its carrier into or out of ORRE
  (mp_piggy.c WarpToCarrier). `mp nearesttown MAPSEC` prints where it would land.
- Where a POKéMON was met: MET_LOCATION is one byte, and JOHTO's, SINNOH's and ORRE's map sections are past 255, so
  MET_GAME says whose and MET_LOCATION holds how far past the region's first (mp_region.c MP_Region_TagMet; ORRE's
  MP_METGAME_ORRE 9 is new: ORRE's catches and snags read as other places before). MP_Region_MetMapSec gives the whole
  section: the summary, the GARDEN's first-meeting memory and the phone link (whose place-name table now goes up to
  ORRE's) use it.
- SINNOH's signposts, signboards and mailboxes (Platinum's people, read here as signs where they stand) make their
  tile solid as they're placed (s3d_signs.c: MapGridSetMetatileImpassabilityAt); the player walked through them.

## NEW in the BINDER, centered booster packs (1.63.6)
- src/tcg/tcg_new.c ("<save>.cardnew", per game a byte per card: the copies the BINDER has shown; owner = the POKeMON
  collection's, a new game on the save starts again): a card owned more times than that shows NEW in its game's
  BINDER (tcg_ui.c / ygo_ui.c BinderScreen, tt_ui.c ListScreen; not the shops' singles lists); the cursor on it makes it
  seen. No add site is hooked: packs, prizes, trades, wins all count. The first time (no file) everything owned counts
  as seen. Tcg_ForgetSidecars forgets it with the save file. `mp cards newcount`; test cards_new.
- BOOSTER PACKS (POKeMON, Yu-Gi-Oh!): the chosen pack in the middle, the others on both sides, gliding to the cursor
  (PacksScreen: a float position eased 35% a frame; no glide when the screen opens). Triple Triad's packs screen is a
  list beside the chosen pack already. Test cards_packs_center.

## 40 PC boxes (1.63.7)
- TOTAL_BOXES_COUNT 40 (pokemon_storage_system.h). The save still holds 14: its storage sectors are struct
  PokemonStorageLegacy (save.c's SAVEBLOCK_CHUNKs; tools/test/save_layout.py measures that one, unchanged), packed from
  MP_PersonalStorage() in UpdateSaveAddresses into a static buffer and unpacked in LoadGameSave (MP_Boxes_LoadFromSave,
  before MP_Region_LoadFromSave). Boxes 15-40 (POKeMON, names, wallpapers) and a box in use past 14 are in
  "<save>.boxes" (src/mp/mp_boxes.c; written by sdl2.c StoreSaveFile, backed up as "<save>.bakN.boxes"), with the
  save's counter and a checksum of the 14: the file written with the save wins, then a backup's that matches, then the
  newest anyway (never drop POKeMON because the save fell back to its older slot). None: boxes 15-40 empty, BOX15...
  An older game reading a 1.63.7 save sees its first 14 boxes (a box in use past 14 shows as box 1).
- Each region's PC and the GLOBAL PC ("<save>.region" chunks PCn / GLPC) are written with 40 boxes; 14-box chunks from
  before are read and converted (mp_region.c ReadStorage; GLOBAL15...).
- The shared PC: MP_SHARED_BOXES 40, protocol 70. The server's store file is MOEST3; MOEST2 (14 boxes) loads into
  the first 14 (mp_store.c). mp_sharedbox.c's per-box masks are 64-bit / per-box arrays (MP_SharedBox_TakeInfoChanges
  takes the box). shared_pc/check.py reads MOEST3.
- Tests tools/test/pc_boxes.sh (boxes 1 / 15 / 40 and box 33 in use across a save; no side file; a backup's; another
  save's), scenario shared_pc_v2 (a MOEST2 file; SHARED40 on screen), region_globalpc (1200 free). `mp curbox [N]`.

## 1.63.8: SINNOH polish, softer shadows
- Shadows (mp_shadow.c, gba_easy_draw.c ShadowPixel): a quarter darker than the ground (was half); the feet come
  from the lowest row of every frame of the sprite's animation (SteadyBottom, remembered per sprite while its
  pictures stay), not the frame shown, so running up / down doesn't move them. `mp shadowwatch N`: the player's
  shadow's gap over N frames (test shadows: "moved 0").
- The briefcase's glove (build_starter.py cursor_image): its RAHC data starts 0x18 + offset into the NCGR (was 0x10:
  8 bytes early, every row shifted). The release's pack is built again (make_pack.sh).
- SINNOH's briefcase starter sets FLAG_SYS_POKEMON_GET (sinnoh_places.inc); mp_region.c SinnohStarterMenuFlag gives
  saves with FLAG_SINNOH_STARTER (0x3D39) theirs on loading. Test sinnoh_newgame.
- The 3D view draws on CB2_OverworldBasic too (s3d.c OnField: battle_transition.c runs the field there), so a battle's
  opening keeps the map. Wavy transitions don't bend it (a picture, not the BG's scroll).
- POKé MART BUY screen (shop.c Mp3dRecord / BuyMenuDrawMapGraphics, s3d.c S3D_ShopPicture): on a 3D map the field's
  last 3D picture (s3d.c sColor, faded as the screen fades) moved so the player stands where Emerald's layout puts
  them, and the people at their 3D spots moved the same; no metatiles. CreateObjectGraphicsSprite loads JOHTO / KANTO /
  SINNOH palettes too (QzLoadObjectPalette: the clerk was black). Test sinnoh_marts shot buy.
- POKéMON CENTER healing (src/sinnoh/s3d_heal.c, field_effect.c FldEff_PokecenterHeal): Platinum's
  pokecenter_healing_machine_mini_pokeball model (packed as a named mesh: gymprops.py) in dynamic prop slots 30-35, one a
  ball every 16 frames with SE_BALL, Platinum's offsets (x +-4.5, z -4.5/0/+4.5, y 12) from the machine, which stands at
  (-22.2, -14.5) from the nurse's tile middle ((-24, -12) in the LEAGUE's north CENTER); then they blink every 8
  frames while MUS_HEAL plays (Platinum's flash is a material animation). `mp healballs`; test sinnoh_heal.

## 1.63.9 / 1.63.10: HOENN's tiles, music loops, SINNOH's water, moving props, warps; shadows
- field_camera.c DrawMetatileAt drew every metatile id from 0x300 (S3D_METATILE_BEHAVIOR) as metatile 1 in every region
  since 1.63.0; only on SINNOH's maps now (S3D_IsSinnohGroup): HOENN's secondary tilesets use 0x300-0x3FF for their own
  art (FALLARBOR's BATTLE TENT, ROUTE 104's bridge, RUSTBORO's paths). Anything SINNOH-only asks S3D_IsSinnohGroup
  (the user: KANTO, JOHTO and HOENN are "GEN 3" maps, SINNOH "GEN 4").
- Songs made from rips without a loop point loop from the start (tools/kaisong/add_loop.py; --check in kaisong_test.sh:
  every song in music/ loops but the fanfares).
- SINNOH's water (pack version 5): Platinum's fldtanime (fetch_decomp.sh PARTS 8): each animated map texture's frames
  decoded with the map texture's own palette and size (nitro.py decode frame=, the frame file's own header ignored as
  Platinum copies the bytes), swapped by s3d.c AnimateTextures (Platinum's field frames: 30 a second); a map texture of
  another size than its frames stays still (one set's "sea"). `mp s3dtex`; test sinnoh_water.
- Props that move all the time (version 6): Platinum's bm_anime_list (looping, not deferred) joint animations (NSBCA)
  drawn ahead as a mesh per frame (build_pack.py prop_frames: every 2nd frame, at most 48), s3d.c meshShown picks the
  frame. Not yet: texture scrolls (NSBTA), texture swaps (NSBTP) and the doors' one-shot animations.
- SINNOH's warps (build_pack.py warp_behavior; field_screen_effect.c SinnohArrivalDir; overworld.c keeps the facing):
  Platinum's entrance mats east / west / south are Emerald's arrow warps (same numbers); stairs 0x5E up / 0x5F down
  (Emerald's unused behaviors, non-animated doors in metatile_behavior.c) and escalators MB_UP / MB_DOWN_ESCALATOR by the
  floors' names; every other warp a non-animated door. Arriving, the player walks on the way they were going, back the
  other way if that is blocked, else stands. Stairs and escalators carry the player while the screen fades
  (DoSinnohRideWarp: walking across and up / down; standing on the escalator). Emerald's own escalators are unchanged.
- Shadows: people all the user's size (size 0, every LOOK); big (PMD) followers' shadow at their feet point, as wide as
  their widest frame; small sprites from their first picture's lowest row (standing); in 3D a shadow is flat (s3d.c
  OamDepth.flat: only a wall in front hides it). `mp shadowwatch` reports both shadows' gap and missing frames.

## 1.63.11: followers on the player's line, shadow flicker, LOOKS per save file
- PMD followers / Garden POKeMON: mp_pmd.c UpdateLift lifts every frame by PMD_FEET_DY + 1 - the IDLE frames' lowest row
  (StandingBottom), so a species' standing feet sit on the player's lowest row (PMD_FEET_DY below the ground point);
  mp_shadow.c puts a big sprite's shadow on that line.
- sprite.c LoadOam copies the shadow marks (gMpOamShadowLive) with the OAM: the marks were per OAM entry as the list was
  built, and a frame whose OAM wasn't copied (a fade's: CB2_Overworld drops the VBlank callback) drew a shadow solid
  and its owner darkened.
- mp_avatar.c MP_Avatar_SettingsLoaded (start-up and mp_main.c MP_SaveSlotChanged): the look's CREATE recipe and its
  sprite pack set up again from the save file's own settings (a switch kept the other file's, and a later save wrote
  them into this one's). `mp saveconfig`, `mp lookname`.
- KANTO's key-item gift script (Quetzal_EventScript_845571E) took the item as Quetzal's raw number in VAR_0x8000
  (import.py only translated the ones before callstd STD_OBTAIN_ITEM: now these too; 39 scripts fixed), and both
  regions' "put away ... Pocket:" scripts named Quetzal's own pockets by its numbers: special MP_BufferItemPocket
  (mp_bag.c) puts the BAG view's name (MP_Bag_ViewOfItem) in STR_VAR_3. CELADON's roof drinks / apples were raw numbers
  too. `mp qzputaway ID N`; test qz_putaway.
- gamepad.c: the north button (the CO-OP menu's) is no longer SELECT off the overworld (menus, text, battles, naming,
  PC): pressed as a message closed or a menu opened it used the registered item. SELECT is the Back button only.
- PMD walk: MP_Pmd_Animate keeps WALK for up to 6 frames after `walking` drops (MpPmdView.stopping): the follower's
  walking flag is off for a frame at each step's end, which went to IDLE and restarted the walk (Riolu's frames 0-2 of
  4: one foot). Horizontal anchor: MpBigSprite.shift = -(the average column of the IDLE frames' pixels for the facing,
  cached in MpPmdView.mid), so the body's middle is on the sprite's x for every facing (tails and ears hardly count);
  mp_bigsprite.c adds it. Test pmd_walk_sides.
- Sprite scaling: a PMD big sprite (MpBigSprite.footed) shrinks toward its point and feet line (x + shift, y + footY),
  not each frame's picture's bottom middle; the affine path (ball entrance, water reflection) applies sprite->mpScale
  too (gba_easy_draw.c DrawBigSprite: the turned picture, then shrunk toward the anchor), reflections copy mpScale
  (mp_followfx.c), and the scale is measured on the first IDLE frame facing down (MP_Pmd_ScaleFrame), never cached
  before the sheet is in. It used to come out of the ball full size and shrink when the entrance ended.
- Specials are numbered by their place in data/specials.inc and something reads them by number: add new ones at the
  end (MP_BufferItemPocket in the middle moved the rest by one and broke the boat to JOHTO: region_travel).
- KANTO / JOHTO starter table: B does nothing (starter_choose.c: only SINNOH's briefcase is put down with B).
- JOHTO: flag 0x14A4 hides Quetzal's Giovanni-story ROCKETs (CHERRYGROVE, AZALEA, ROUTE 35, GOLDENROD): set unless in
  the past (qz_specials.c QzGiovanniRockets, on every JOHTO map load and QzSetGiovanniModeFlag14A4, which cleared it).
  Test johto_no_rockets.

## 1.63.12: the nurse's UNION ROOM check
- After healing, the nurse scripts (Hoenn's pkmn_center_nurse.inc, KANTO's / JOHTO's qz shared scripts) ask special
  BufferUnionRoomPlayerName whether a friend is waiting in the wireless UNION ROOM (and say so once per save:
  FLAG_NURSE_UNION_ROOM_REMINDER, FLAG_QZ_0x220D, FLAG_QZ_0xA98). union_room.c's sUnionRoomPlayerName is zeros on PC
  until a map's ON_RESUME runs special InitUnionRoom (CableClub_OnResume: HOENN's and KANTO's centers; JOHTO's don't),
  and zeros aren't EOS: the special said yes and StringCopy read on past the buffer for the name. On PC it now always
  says no (there's no wireless UNION ROOM), and InitUnionRoom only clears the name: its Task_InitUnionRoom is a stub,
  so the struct it allocated was never freed (a leak per POKeMON CENTER entered). Test nurse_no_union (CHERRYGROVE).

## 1.63.14: every follower style placed as PMD, one shadow size, SPRITE SCALING in 5% steps, GAME CENTER pictures
- OPTIONS in five tabs (the user: friendlier, nothing removed): GAME (TEXT SPEED, FRAME, NAME CASE, CREATURES, BUTTON
  MODE, SOUND, BIKE / SURF MUSIC, CARD SCALING / ART / BACKS), BATTLE (BATTLE SCENE / STYLE / ANIMS, TYPE ICONS, LEVEL
  SCALING's page, GENERATION, MOVE KIND, the four gimmicks), DISPLAY (the window's five, FOLLOWERS, SPRITE SCALING's
  page, SHADOWS), CONTROLS, CO-OP. The header spreads the five names over its 26 tiles. `mp optionstab N`: 0 GAME,
  1 BATTLE, 2 DISPLAY, 3 CONTROLS, 4 CO-OP. Tests options_tabs, levelscale_options, sprite_scaling_page (SPRITE
  SCALING's A / LEFT with the real keys), fight_buttons, spec_menu walk the new places.
- OPTIONS > DISPLAY > COLOR (display.c BuildColorLut / UploadColored): DEFAULT, GBA CORRECTED, GBA SP, GBA SP 101, NDS
  from Pokefan531's color-correction shaders (libretro slang-shaders handheld/shaders/color, public domain): linear
  light (2.2), the screen's 3x3 matrix and brightness, out at 1/2.2 + darkness / 4.84 (GBA CORRECTED: darkness 1.0, the
  unlit GBA; GBA SP: the same profile without it). A 32768-entry table turns each frame into sColorTex (ARGB8888);
  card screens and spectating keep using the game's own texture. Config `color` in moemon_display.ini; `display
  color N` in the harness. Test display_color (each mode exact against check.py's own working).
- Screen grids per handheld (the user: matching the COLOR by default, mixed as liked): FILTER GBA / GBA SP / SP 101 / NDS
  GRID (display.c FilterMask's sGrid: cell edge, the next line in from 8, sub-pixel stripes) and MATCH (ShownFilter:
  the COLOR's own grid, DEFAULT none), the default; a moemon_display.ini from before COLOR (no `color` line) loads
  `filter = off` as MATCH. display_color checks MATCH and a mixed pair pixel for pixel.
- FILTER redone (the user: better than cheap lines): display.c FilterMask, a multiply mask (SDL_BLENDMODE_MOD) per
  screen pixel of a picture pixel: SCANLINES a beam's soft rows (0.38-1.0, brightest a little above the middle) and
  from 3 columns a grille (other channels 0.86); LCD GRID sub-pixel stripes (0.80) and soft cell edges (0.70, the
  next line 0.88 from 8). fight_display's check.py works out the same mask.
- GAME CENTER games follow OPTIONS > DISPLAY > SCALING (the user): PIXEL PERFECT / SHARP FIT show a VS cabinet's
  480x320 as the game picture (the game's 4:3 in the middle, black beside it), STRETCH only that 4:3 picture over the
  window (display.c srcRect from platform/fight.h Fight_ContentSpan: FIGHT_ARCADE_PIC_W 427, MUGEN's MF_GAME_W 426).
  MUGEN's 3:2 fitting is gone (FIGHT_DECISIONS "Screen fitting"): its picture is 4:3 (mf_host.c MfHost_ConfigLoaded,
  MfHost_Present centres it), no wider camera, no HUD moved, no screen sides filled. The countdown and signal overlays
  stay inside the 4:3 picture. The DANCE machine and the card games draw the whole 240x160 game picture already, so
  they follow every mode as the game does. Test fight_display (STRETCH: the 426 middle columns over the window).
- mp_shadow.c MP_SpriteStandShift: a follower's or Garden POKeMON's own (GBA-size) sprite stands as a PMD picture
  does: its first frame's lowest row on the player's line (PMD_GROUND_DY + PMD_FEET_DY below its tile's middle, as
  mp_pmd.c UpdateLift), the middle of its pixels for the facing (anim dir * 2, hFlip mirrored) on its point
  (MpBigSprite.shift's rule). Used by mp_follower.c (the 64x64 sprites' flat 16 up is the fallback) and
  mp_garden_life.c (DrawDoing's feet from MP_SpriteFeetRow). Scaled, such a sprite shrinks toward that feet row and
  point (mp_bigsprite.c MP_BigSprite_NoteScale, sprites marked mpCastShadow), as a PMD picture toward its feet.
- Shadows: every POKeMON's is the player's oval (the user: the same size as the player's), any style or size.
- SPRITE SCALING in 5% steps: gMpConfig.scaleFollowers / scaleGarden stay ON / OFF (A turns them on and off in one
  press: the user's rule), scaleFollowersPct / scaleGardenPct how far a small PMD picture goes toward its POKeDEX height
  while on (5-100%, MP_SCALE_STEP; LEFT / RIGHT, which also turn it on; MP_SpriteScale_ForMon: art - (art - target) *
  percent / 100). Config keys scale_followers / scale_garden as before, scale_*_percent new (defaults 100 and 50: the
  old ON's). `mp spritescale F G`: 0 off, 1 on, more: on at that percent.

## 1.63.13: scaled PMD pictures drawn whole, ledge shadows, VS cabinet seats
- gba_easy_draw.c DrawBigSprite skipped every screen line outside the big sprite's full-size picture before it looked
  at sprite->mpScale. A scaled picture shrinks toward its anchor (a PMD picture's feet), so a frame drawn above the
  feet (a hop, a walk's bob, the frames followers play after a menu or a message) comes down past the full-size
  picture's bottom, and those lines were never drawn: its lower part vanished (SPRITE SCALING on, PMD pictures only:
  the GBA-size sprites go straight to DrawScaledEntry, which keeps to the smaller picture's own lines). Test
  pmd_scale_hop (PIKACHU mid-hop: 10 rows whole, 8 cut).
- Ledges: event_object_movement.c DoShadowFieldEffect starts no FLDEFF_SHADOW while OPTIONS > SHADOWS is on (the
  drop shadow stays on the ground under the jump). `mp shadowwatch` also prints the most jump shadows seen at once.
  Test ledge_shadow.
- VS cabinets: their events moved to the chairs' rows 9-13; the cabinet's message no longer waits on Arcade_Check
  unpacking a whole ROM set (it reads the zips' lists of files: cps2recomp romset.cpp CheckRomSet) or on the MUGEN
  pack's hashes (read when a fight is asked for or answered, not at MP_Fight_SeatCheck).

## SINNOH's 3D engine
- Plan and rules: docs/SINNOH_HANDOFF.md. The data comes from pret/pokeplatinum (source.py: its map blocks, matrices,
  areas, props, texture sets and lights as files; fetch_decomp.sh gets them at a pinned commit, make_pack.sh fetches and
  converts). A Platinum ROM gives the same files byte for byte (nds.py: the cartridge's file system and NARCs;
  platinum.py: map matrices and land data; build_pack.py / render_ref.py --rom). nitro.py: Nitro models BMD0 and textures BTX0, every
  texture format, the render commands and display lists flattened to triangles). render_ref.py draws a reference
  picture offline (numpy); build_pack.py writes the 3D pack the game reads (format in its docstring): textures as RGBA,
  meshes (per material group: texture, repeat / flip, alpha, polygon id, culling, light switches, mode, triangles with
  positions, texel coordinates, colors and normals), the area light sets (data/arealight.narc's text: per time block 4
  lights, then diffuse / ambient / specular / emission), and per matrix cell its block mesh, props (build_model.narc
  meshes with their transforms) and the field engine's 32x32 map blocks from Platinum's terrain attributes (bit 15
  collision, low byte the behavior: Platinum's numbers match Emerald's for grass, water, sand, ledges; a General
  tileset metatile with that behavior is used). Each cell's area (so texture set, prop textures, lights) comes from
  pokeplatinum's map header table (include/data/map_headers.h). Textures are shared by content (a temporary model's
  id() is reused once freed, which had two props share a texture), so the pack is the same on every run.
- The pack is never committed (/sinnoh/ is ignored); the release runs make_pack.sh and package.sh ships it in sinnoh/.
  Since 2026-11-18 (the user: rebuilt only once anything about SINNOH changes) the release keeps the whole sinnoh/
  folder in its cache under a key of every file make_pack.sh and rom_pack.sh read (traced with strace: tools/sinnoh,
  aveon, moemon_text, ui_styles, moemon_ballfx, graphics/aveon, two fonts, src/fonts.c, charmap.txt, src/sinnoh,
  data/maps/Sinnoh_*, data/scripts/sinnoh_*, five constants headers; the decomp's commit is in fetch_decomp.sh) and of
  the PLATINUM_ROM_URL link: a hit skips both and touches the files, so make doesn't convert the scripts again without
  the decomp. A rebuild matched the kept files byte for byte. Add a new input to the key in release.yml "Pack keys".
  The companion app likewise: built and attached only when tools/release/app_key.sh's key changed (update.txt "app").
  The game reads sinnoh/platinum3d.pak beside it (Updater_ExeFile, as music/) or MOEMON_S3D_PAK. Without it the SINNOH
  maps keep their placeholder layouts (every cell blocked).
- Maps: tools/sinnoh/gen_maps.py POKEPLATINUM_DIR makes the field engine's maps: every outdoor place of matrix 0 (66:
  towns, cities, routes, lakefronts, islands) as group 40, numbers kept (TWINLEAF TOWN 0, ROUTE 201 1, then by name),
  each the rectangle of its matrix cells (four are L-shaped: the corner is the matrix's filler, blocked), connected
  wherever two rectangles touch; music from the header's day song (MUSIC: SEQ -> slot), type and weather from the
  header (WEATHER), placeholder blocks; it also writes src/sinnoh/s3d_maps.h (sMaps) and data/event_scripts_sinnoh.s's
  includes, and keeps events already in a map.json. MAX_MAP_DATA_SIZE is 16384 (SEABREAK PATH is 32x256); the pack
  covers the whole matrix; fieldmap.c asks
  S3D_LayoutBlocks for a layout's blocks (the map and its connections), which gives the pack's for SINNOH maps. Script
  file data/event_scripts_sinnoh.s.
- Drawing (src/sinnoh/s3d.c): S3D_Update each overworld frame (after the camera) finds the map and Emerald's camera
  (mp_mappic.c's formula: screen (x, y) is map pixel (camX + x, camY + y), 16 a tile = Platinum's units) and sets the
  view: Platinum's default field camera (666.92 away, 59.05 degrees down, half fov 8.09 degrees at the DS's 96-pixel
  half height, so one unit a pixel at the target) looking at the player's tile centre (their sprite's middle, 8 above
  its feet), drawn where Emerald shows the player. gba_easy_draw.c calls gMpS3dLine for each line: on line 0 it renders
  the 3x3 cells around the target (opaque groups then translucent; a translucent pixel isn't drawn twice by the same
  polygon id, the DS's rule that keeps overlapping shadows even; textures modulate the lit vertex colors; lighting per
  vertex for the current light block, cached), then each line puts the picture (through the BG palettes' fade, as
  mp_mappic.c) in BG3 and clears BG1 / BG2. BG0 (text) and sprites go on top.
- Sprites: sprite.c UpdateOamCoords moves each camera-following sprite (coordOffsetEnabled) to where its spot on the
  ground shows in the 3D view (S3D_PlaceSprite: feet - 8 = tile centre -> world -> projected, + 8), and notes its depth
  per OAM entry (S3D_NoteOam, committed with the OAM in LoadOam); PutObjPixel asks gMpS3dOamHidden: a sprite is an
  upright card, a pixel dy above its feet dy * tan(59.05) nearer, hidden where the 3D depth is nearer still (trees and
  roofs in front of whoever stands behind them, as on the DS).
- Light blocks: Platinum's rule (area_light.c): the first block whose end time is past now, in 2-second units of the
  day; MOEMON_S3D_HOUR fixes the hour for tests.
- Heights (BDHC): the pack (version 2) holds each block's ground heights at every tile's centre (build_pack.py
  heights(): every plate, a rectangle around the block's centre in x / z and a plane, that holds the point; up to 3,
  a bridge over the ground; world heights, the matrix altitude only matters on filler cells). s3d.c GroundAt blends
  the 4 tile centres around a point, each tile's height the one nearest the object's last (TileHeight): the camera
  target stands on the ground under the player (sView.playerH) and every field sprite on the ground under its feet
  (S3D_PlaceSprite with its sprite id: sSpriteH keeps each one's layer). render_ref.py targets the same height.
  `mp s3dground X Y [NEAR]` reads it (map pixels). TWINLEAF's ground is 16, its pond 8.
- Buildings (pack version 3): tools/sinnoh/places.py decides which of Platinum's headers become maps (outdoor places on
  matrix 0; buildings, caves and the rest each on a matrix of their own, often shared: every POKéMON CENTER one;
  left out: the Underground, GTS, PAL PARK, Wi-Fi, the Communication Club, Super Contests, the Poffin House and the
  UNUSED / UNKNOWN leftovers). The pack holds every matrix a kept place uses, once, under its Platinum number (248;
  a building's area from the first place using it); sMaps names each map's matrix and s3d.c looks cells up in the
  current map's (CellIn / MatrixNumbered). gen_maps.py puts the 433 buildings in groups 41-44, 120 a group: a warp
  keeps its map number as an s8, so a group holds at most 127 (157 crashed UpdateEscapeWarp); SINNOH_GROUPS in
  s3d_maps.h for S3D_IsSinnohGroup. Every place's warps come from its events file (res/field/events, fetched since
  fetch_decomp.sh's parts 2), the region's coordinates made local, warps into places left out dropped. The pack
  stamps warp tiles: Platinum's south mat (0x65) stays Emerald's south arrow warp (General metatile 0x024), every
  other warp (doors 0x69, cave mouths, stairs, escalators) warps when stepped on (non-animated door, 0x0A7).
- The pack file is "S3DZ" + the pack deflated (zlib, already in the game for the fight engine): 93 MB -> 7 MB, inflated
  in about a quarter of a second when the first SINNOH map loads (s3d.c LoadPack).
- SINNOH is REGION_SINNOH (3, REGION_COUNT 4): MP_Region_OfGroup gives it for groups 40-44 (S3D_IsSinnohGroup). Its
  GENERATION cap is never below 4 (Platinum's own POKéMON are Gen 1-4, so GEN 3 is its vanilla too). Its flags start
  at REGION_SINNOH_FLAGS 0x3320 (Quetzal's end at 0x2EB7, its trainers' "beaten" flags at 0x3000-0x3319): FLAG_SINNOH_BADGE01.. its badges. Its boat comes in at
  CANALAVE's south dock (8, 62), but it isn't on the boat's list (QzGetReachableRegionsMask_) until its story is in.
  The region side file's level records hold 4 regions' EXP now: chunk LVL4; an old LVLS chunk (3 regions,
  struct RegionLevel3) is read and converted. Names: "SINNOH" in mp_main.c's lists.
- People, signs and coord events (gen_maps.py from each place's events file): where they stand (local tiles), the game's
  closest sprite and movement (tools/sinnoh/sprites.py, our own table; things that aren't people stay as hidden
  objects, flag 0x3FFF FLAG_SINNOH_HIDDEN, set when a SINNOH map loads, so the local ids keep Platinum's order), hide
  flags and coord variables as SINNOH numbers (tools/sinnoh/ids.py: flags from 0x3328, variables from 0x5180; only
  numbers reach the repository). The sprite table uses the game's own sprite when it has one of the same name
  (YOUNGSTER, LASS, HIKER, TEALA...), then the closest; POKeMON standing in the world get the nearest the game has.
  Who shows: anyone the story shows or hides (a hide flag in Platinum) stays hidden until their script is written,
  and so do a neighbor's people Platinum loads early (hidden_flag MAP_HEADER_*). Signs, mailboxes and books are
  Platinum objects: each becomes a sign event where it stands once it has words. `mp hideobjs` hides every object
  (test_poc's picture).
- Platinum's own words and scripts (2026-11-02, the user's call: "we have all the original dialogue and scripts";
  never write original words or scripts for SINNOH again). tools/sinnoh/build_text.py turns the decomp's message banks
  into sinnoh/platinum_text.pak (src/sinnoh/s3d_text.c reads it; a script's text is a placeholder, PLACEHOLDER_ID_SINNOH_TEXT
  0x40, naming a bank and a message). tools/sinnoh/gen_scripts.py converts Platinum's event scripts (res/field/scripts)
  into this game's commands: sinnoh/platinum_scripts.inc, included by data/event_scripts_sinnoh.s; make_pack.sh makes
  both (the release runs it before the builds) and writes sinnoh/decomp_dir, so the Makefile's rule (`gen_scripts.py
  --auto`) can make them again, or stubs (every label an `end`) without the decomp. Nothing of either is committed: a
  map's person / sign / bg runs `goto SinnohP_<script file>_<entry number>` (gen_words.py writes those stubs when given
  POKEPLATINUM_DIR: numbers only). A script converts when every command it reaches is one gen_scripts.py knows
  (`gen_scripts.py --report POKEPLATINUM_DIR`: 1208 of 2511 entries at first; the rest keep the written words below
  until their commands are added); flags and variables get SINNOH's numbers (ids.py); what this game's commands lack
  is the `sinnoh OP, ARG` command (0xF6, src/sinnoh/s3d_scrcmd.c: the player's / rival's / counterpart's names into
  STR_VAR_1-3, Platinum's YES = 0). People the story shows or hides (hide flags) keep their written words until the
  story's scripts are converted too. Test sinnoh_platinum_words (TWINLEAF's guitarist, the town sign).
- Platinum's story (2026-11-02, behind FLAG_SINNOH_PLATINUM_STORY 0x3D3B until it plays through): gen_scripts.py also
  emits, per map, Platinum's map scripts (scripts_init_*.s: on transition / load / resume after the map's own, frame
  rows after its own; a row whose script doesn't convert is left out, it would run every frame), its people (hide
  flag, Platinum's place, the converted script unless the person is one of Kai's roles) and its triggers (each tile
  of the area; the map's own where Platinum has none), as gSinnohPlatinumMapScripts. s3d_scrcmd.c
  Sinnoh_PlatinumMapScripts (called from overworld.c LoadCurrentMapData / LoadSaveblockMapHeader) swaps them into a
  RAM copy of gMapHeader's events (warps and bg events copied too: SetWarpEventPos / SetBgEventPos move them).
  Sinnoh_PlatinumStoryBegin (`mp platinumstory`) sets the flag and runs Platinum's scripts_init_new_game: SINNOH is
  always Platinum's story (the user, 2026-11-02: no saves partway through the written one to keep, no migration), so
  any SINNOH map load without the flag begins it. Platinum's "\r" is a new box (both lines scroll away): build_text.py
  makes it this game's page break (its one-line scroll put a page's second line out of the box and stalled the text).
  Platinum's messages have six string slots: 0-2 are STR_VAR_1-3, 3-5 PLACEHOLDER_ID_SINNOH_VAR4-6 (gSinnohStrVar).
- The story path through to the DISTORTION WORLD on Platinum's own scripts (1.117.0): SPEAR PILLAR's MARS / JUPITER
  trigger (BARRY's tag battle), CYRUS's scene and the distorted pillar convert (gen_scripts.py: ScrCmd_20D, the pillar's
  field effects, as a quake / a white flash / "finished"; ScrCmd_2FB, Platinum's SPEAR PILLAR cutscene, not built: a
  white flash; SetSubScene63; SetSpeciesSeen, s3d_misc.c 40; GetGameVersion, always VERSION_PLATINUM, the versions.h
  enum read by enum_constants), as do IRON ISLAND's RILEY scenes (ScrCmd_2B6, a person's status bit: nothing) and
  GALACTIC HQ's button (DeactivateLakeGuardianContainmentUnits: the floor shakes). People Platinum gives nothing to run
  (its object script 0, or its map's own init entry: SPEAR PILLAR's CYRUS and BARRY, GALACTIC HQ's grunts in CYRUS's
  speech) run SinnohP_Nothing in place of the written words or a written shortcut (the old talk-to-CYRUS jump into the
  DISTORTION WORLD); gen_words.py run again moved the signs / people whose scripts now convert onto them (the button,
  JUBILIFE TV's rankings man, the DISTORTION WORLD's and TURNBACK CAVE's floor panels, ROUTE 224's tablet); ETERNA's herb
  shop (PokeMartSpecialties, the shop alone). Tests sinnoh_spear_pillar (from the grunts beaten into the DISTORTION
  WORLD's 1F), sinnoh_galactic_hq.
- CANALAVE's ferry sailor (2026-11-02, the user: parity with JOHTO's and KANTO's ports): shown only while the boat can
  sail (SINNOH's ELITE FOUR beaten and the S.S. TICKET: qz_specials.c MP_Region_CanSail) and on the first boat in
  (VAR_SINNOH_ARRIVAL 1, the sailor's greeting): FLAG_SINNOH_HIDE_REGION_BOAT 0x3D3D, set on each SINNOH map load
  (s3d_scrcmd.c Sinnoh_PlatinumMapScripts) and given to the sailor by gen_scripts.py KAI_ALWAYS. SINNOH's S.S. TICKET
  comes with the CHAMPION's win (data/scripts/mp_region.inc EventScript_SinnohTicket, the game's own "obtained"
  message; Platinum has no ticket of its own and a game begun in SINNOH had no way to one). Customs and the GLOBAL PC
  were already the shared ones (the CENTERs' PCs are MB_PC tiles: EventScript_PC). Test sinnoh_ferry (`mp sinnohticket`).
- Partners shown from behind (2026-11-02): battle_tower.c SetQzPartner also asks s3d_gfx.c S3D_Gfx_PartnerBack for a
  SINNOH partner: Platinum's own back for BARRY, CHERYL, MIRA, RILEY, BUCK and MARLEY (sinnoh/platinum_gfx.pak "BACK":
  build_gfx.py backs(), each class's back.png drawn 0.8 times as big into four 64x64 frames, five-frame backs keeping
  0, 1, 3, 4 and BARRY's eight 0, 1, 3, 5), Kai's LOOKs' for DAWN and LUCAS (kai_dawn / kai_lucas), into the second
  partner slot (mp_avatar.c MP_Avatar_TilesBackPic). The catching tutorial's reshown screen (after the BAG) keeps its
  trainer (reshow_battle_screen.c gWallyTutorialBackPic). Tests sinnoh_platinum_partner, sinnoh_platinum_tag.
- SINNOH's TV (2026-11-02, the user: "Pokemon Platinum's TV system be built and function properly"): src/sinnoh/s3d_tv.c,
  ported from Platinum's tv_segment.c, ov6_022465FC.c, tv_commercials.c and scrcmd_tv_broadcast.c. A SINNOH TV tile
  (MB_TELEVISION: field_control_avatar.c) runs Platinum's own broadcast script (gSinnohTvBroadcast); the program on air
  is Platinum's weekly schedule's for the quarter hour (tv.narc, emitted by tools/sinnoh/tv_data.py into
  platinum_scripts.inc; MOEMON_TEST_TV_PROGRAM for tests): a greeting by the time of day, up to four segments, a
  farewell, then commercials until the next quarter hour (the closed features' commercials never air). Messages by
  Platinum's own names (S3D_TextNamed: tv_data.py's name-hash table; banks without names use "pl_msg_<bank>_<n>").
  TRAINER SIGHTINGS / RECORDS / INTERVIEWS segments are kept four each (a new one replacing one aired three times) in
  "<save>.region" chunk TVBC, recorded in SINNOH from the game's own events: wild battles (battle_setup.c), fishing
  (field_player_avatar.c), shopping (shop.c), eggs (egg_hatch.c), the GREAT MARSH (safari_zone.c), hidden items, the name
  rater, the PC bulletin, BERRY crops, POKé BALL effects (the SEAL CLUB SHOW, in the Seals' place). The reporters ask for
  one word on the game's own easy chat (GABBY and TY's screen: special Sinnoh_TvChooseWord). Online-only and Underground
  segments never air. Since 1.113.0 every other segment has its source: SINNOH NOW's BERRY LOOKOUT (Platinum's patch
  table, a patch in a part reached, its BERRY's stage: mp_berrytrees.c) and POKéMON PHOTO RATING (JUBILIFE TV's dress-up
  photo, its trainer and title: s3d_fashion.c); RECORDS from the BATTLE TOWER (a new best streak: s3d_tower.c EndRecords),
  BP from the TOWER / HALL / CASTLE / ARCADE (counted daily), ribbons (s3d_party.c Sinnoh_MonGiveRibbon, Platinum's ribbon
  names), the GAME CORNER's slots (slot_machine.c, 1,000 COINS up in one sitting); the interviews' subjects from the
  TOWER (a loss, or a room won at 7+), the HALL (its POKéMON), the POFFIN HOUSE (berry_blender.c MpSinnohPoffinTv: the
  POKéBLOCK named as Platinum's POFFIN), contests, the dress-up photo and AMITY SQUARE. `mp tv`, `mp tvwatch`,
  `mp tvcatch SPECIES BALLS`, `mp tvnow` (BERRY LOOKOUT and PHOTO RATING as they'd air). Tests sinnoh_tv, sinnoh_studio.
  Friends' segments (1.113.0, Platinum's mixed TV records): CO-OP's record mixing (mp_linkx.c) sends each game's kept
  segments after its rankings entries (Sinnoh_TvMixPrepare, 592 bytes); the TV keeps up to 8 friends' (sTv.friends,
  after the old TVBC layout: older saves load) and airs a friend's or the player's own, the less played one, with the
  friend's name for the player's (SetPlayer: sOwner). `mp tv` lists them. Test sinnoh_tv_mix.
- SUPER CONTESTS with friends (1.113.0, protocol 77): src/sinnoh/s3d_contest_link.c on relay messages 10-14
  (MPR_SCONTEST_FIRST: gather, entry, start, cancel, play). The CONTEST HALL's link desk runs Platinum's script; its
  StartBattleServer (BECOME LEADER) and StartBattleClient (JOIN GROUP) are a lobby (gen_scripts.py) with the group's
  names in a window (special Sinnoh_ContestLinkWait). Where Platinum's desk speaks of DS wireless (its welcome, its
  explanation, "DS Wireless Communications will be launched", the waits) the words are CO-OP's (the user, 2026-11-06:
  the DS isn't used and players are on the CO-OP server, so the dialogue may match how group contests work there):
  s3d_contest_link.c Contest_LinkText (CC_LINK_TEXT into gStringVar4, LINK_DESK_TEXTS in gen_scripts.py); "Contest! Is
  this group OK?" and "Cancel holding a Contest with this group?" stay Platinum's (bank unk_0353). The leader calls every friend in the room twice a second; a game
  at JOIN GROUP joins the first leader it hears with its entrant (56 bytes: Contest_PackEntrant). START carries a seed,
  the leader's rank and type (Platinum's link desk enters ULTRA: VAR_0x8004 2) and every entrant in seat order (the
  leader seat 0); Contest_New (Contest_LinkPlan) builds the same contest in every game: the computer's entrants, judges
  and theme from the seed as solo, then the people's entrants in their seats (C.link, C.me, C.humans). The screens use
  C.me for the local entrant. Each game sends its dress-up when it's done, each dance step with its grade as it's
  made (a lead's become the steps the others copy), each turn's move and judge; it waits ("Waiting for your friends...") at the end of the dress-up, of each half of a dance round and before a turn is performed, so the contest's
  random numbers are drawn in the same order everywhere (the computer's choices first, in seat order). A friend who
  leaves or concedes stays on the stage doing nothing: no steps, their first usable move, the middle judge, no random
  number. No ribbon, record, photo or TV segment (Platinum's link contests give none). The link desk's party menu
  takes any POKéMON (OpenPartyMenuForContest's last argument: CC_PARTY_ANY_RANK). Test sinnoh_contest_link
  (tools/test/check_contest_link.sh: the same contest and results in both games).
- Seals as POKé BALL effects (2026-11-02, the user: "Poke Ball effects take the place of Seals wherever they would
  appear in the story, or in menus or shops"): src/sinnoh/s3d_seals.c. Each of Platinum's Seals (generated/seals.txt's
  ids) stands for an earned ball effect piece (mp_ballunlock.c's MOEGATCHA prizes in order, round again): a Seal given
  unlocks it, a Seal counted is 99 (Platinum's full case) once unlocked, its name is the piece's; the SUNYSHORE MARKET's
  Seal shop (PokeMartSeal: data/scripts/mp_region.inc EventScript_SinnohSealShop on the SINNOH menu) sells the day's
  Seals' pieces at Platinum's prices (tv_data.py seal_lines: gSinnohSealPrices / gSinnohSealShops); Platinum's SEAL
  CASE (item 679) still comes first from SOLACEON; the PC's BALL CAPSULES are the summary's POKé BALL page (its
  editor), and an effect saved there in SINNOH is the TV's SEAL CLUB SHOW. Test sinnoh_seals.
- The FASHION CASE (2026-11-02, SUPER CONTESTS' first piece): src/sinnoh/s3d_fashion.c keeps Platinum's 100
  accessories (the first 61 up to 9 each, the rest one) and 18 backdrops in "<save>.region" chunk FASH; AddAccessory,
  CanFitAccessory, BufferAccessoryName(WithArticle), AddContestBackdrop, CheckBackdrop, BufferContestBackdropName and the
  massage girl's gift convert (gen_scripts.py: ACCESSORY_* / BACKDROP_* are Platinum's numbers, dec.fashion_ids).
  POFFINS are this game's POKéBLOCKS (the notes' rule: what Kai has SINNOH uses): the POFFIN case checks and GivePoffin
  give a POKéBLOCK of the same flavors (smoothness as its feel). Plan: docs/SINNOH_CHECKLIST.md section 5.
- DAWN and LUCAS (2026-11-02): the counterpart walks with Platinum's own player sheets (res/graphics/field_sprites/player
  player_f / player_m only, fetch_decomp.sh parts 14; build_gfx.py appends them after every other sheet so no sprite's
  number moves: OBJ_EVENT_GFX_SINNOH_PLAYER_F / _M; sprites.py maps DAWN / LUCAS there). Platinum's GetNationalDexCaughtCount /
  CheckNationalDexCompleted count as its pokedex.c does (1-493 caught, its eleven mythicals left out, goal 482);
  CountPartyNonEggs; AdvanceEternaGymClock, PressPastoriaGymButton, PressSunyshoreGymButton on s3d_gyms.c's own.
- SUPER CONTESTS (2026-11-02, the user: "Super Contests should be added, as well as their unique functions"): the rules
  in src/sinnoh/s3d_contest.c as Platinum's code has them (docs/SUPER_CONTEST.md says where each comes from), the
  screens in s3d_contest_ui.c (480x320 like the BADGE CASE: IsActive / Step / Canvas / Frame in sdl2.c and display.c).
  Tables from the decomp when the game is built (tools/sinnoh/contest_data.py into sinnoh/platinum_scripts.inc, never
  committed): each move's contest type and effect (res/moves), the effects' appeal and messages, the computer's ACTING
  table (165 rows), contest_data.narc's 96 opponents, 12 judges, 96 dress-ups and 12 themes. The hall's scripts are
  Platinum's (scripts_contests.s: `sinnoh SINNOH_CONTEST` CC_*); the CONTEST HALL's lobby and stages and the POFFIN
  HOUSE are maps again (places.py no longer drops them; gen_maps.py now keeps every building's number and appends new
  ones). What Kai has, SINNOH uses: a win gives this game's contest ribbon of the type at the rank's level (NORMAL =
  COOL RIBBON ... MASTER = COOL RIBBON MASTER, named by Platinum's own ribbon_names words for them), entering rank N
  asks for that ribbon at level N, the party menu is the game's (special ChoosePartyMon; VAR_0x8004 kept), the save
  prompt the game's (Common_SaveGame = special SaveGame), the music the game's contest songs. The first win's
  accessory, the winner's photo (chunk CPHO, the lobby's frames: ScrCmd_0A8 shows it), the TV's CONTEST HALL
  segment. Link contests are contests with friends since 1.113.0 (below: "SUPER CONTESTS with friends"); Platinum's POKéTCH-campaign coupons aren't gifts here (the POKéTCH is the game's key item). Test
  sinnoh_contest. JUBILIFE TV's dress-up studio (ScrCmd_0A6: CC_STUDIO) is the same dress-up screen without the
  timer; START keeps the photo (CPHO's sixth place) and Platinum's script asks its one-word title on the game's easy
  chat (SetDressUpPhotoTitle, BufferCustomMessageWord); the gallery's first frame shows it (ShowDressUpPhoto; the other
  frames held friends' photos by wireless). Test sinnoh_studio. Platinum's "choose a POKeMON" (SelectMoveTutorPokemon /
  GetSelectedPartySlot, 14 scripts) is the game's party menu (CC_PICK_*: VAR_0x8004 kept). Platinum's scripts go on
  after a Warp, on the new map (gen_scripts.py emits `sinnoh SINNOH_WARP_CONTINUE` + `goto LABEL` before the warp;
  script.c TryRunOnFrameMapScript starts LABEL there).
  The user's rules: Kai's systems stay and SINNOH uses them (tag battles = Kai's partner battle, battle_tower.c
  MP_StartPartnerBattle via DoSpecialTrainerBattle 15, with STEVEN's party pick; two trainers = battle_setup.c
  MP_StartTwoTrainerBattle; AddFreeCamera = SpawnCameraObject, which s3d.c SetupView follows; the briefcase =
  Sinnoh_StarterMenu, the pick kept in VAR_SINNOH_STARTER 0x52F8); everything else 1:1 (the build list:
  docs/SINNOH_HANDOFF.md); online-only and DS-only features closed (CheckDistributionEvent is 0). Platinum's key items
  are 662-684 (item_audit.py counts them as given by Platinum's scripts). Tests sinnoh_platinum_story,
  sinnoh_platinum_opening, sinnoh_platinum_walk, sinnoh_platinum_route201, sinnoh_platinum_tutorial,
  sinnoh_platinum_tag, sinnoh_platinum_gym, sinnoh_newgame.
- The Underground (2026-11-02, the user: "The Underground will ONLY be implemented for its Fossil-hunting features and
  Spiritomb prerequisites only - the Wireless feature is superceded by CO-OP"). src/sinnoh/s3d_underground.c: the map
  MAP_SINNOH_UNDERGROUND (Platinum's matrix 2, 480x480 tiles: places.py keeps it, MAX_MAP_DATA_SIZE 262144; the ETERNA
  CITY UNDERGROUND MAN's house too, both appended); the EXPLORER KIT (item_use.c ItemUseOutOfBattle_ExplorerKit,
  registrable) works on the region's matrix and goes down by Platinum's cell mapping (region cell -> Underground cell,
  two to one, tile 8 or 23 by parity), and from the Underground back up where the player went down (the last POKéMON
  CENTER if they never went down with it). SetWarpDestination and its kin take 16-bit x / y now (8 bits wrapped past
  127: the Underground is the first map that wide). The day's dig spots: 24 clusters of 6-11 on walls beside open
  floor (Platinum's Mining_SpawnMiningSpotsAndTraps, its sphere-dependent count left out), gone once dug that day; the
  DS's radar is a sparkle (FLDEFF_SPARKLE) on the near ones. A facing one: Platinum's "The wall is bulging slightly."
  YES/NO (data/scripts/sinnoh_places.inc Sinnoh_EventScript_UndergroundDig, field_control_avatar.c), then the digging
  screen, src/sinnoh/s3d_mining.c, 480x320 like the BADGE CASE (sdl2.c / display.c): Platinum's own art (graphics
  pack section "MINE", tools/sinnoh/build_mining.py from res/graphics/mining: the screen, the crack, the buttons, seven
  dirt layers, the tools' swing and spark, every buried object, the rotated ones turned the way their shapes say),
  Platinum's rules (mining.c: 13 x 10 cells, dirt 2 with patches of 4 and 6, 2-4 treasures, 3 the first time, by the
  Trainer ID's oddness and the NATIONAL DEX, each Plate once ever and never twice in a wall, up to 100 rock tries;
  PICKAXE -2 / -1 around and 4 off the wall, HAMMER -2 / -2 / -1 corners and 8 off, a bared rock stops the spread;
  196 to start; the shake), its words (underground_common: pinged, the first-time tutorial, everything dug up, the
  wall collapsed, "... was obtained.", "Too bad! Your Bag is full!"). The touch screen is a cursor: + Control Pad, A
  strikes, L / R / SELECT / B change tools. Treasures go straight in the BAG (Platinum's treasure case and its PC are
  the wireless side's); spheres aren't buried (their weights left out: the other treasures keep Platinum's odds among
  themselves). Each one airs the TV's UNDERGROUND TREASURES CORNER (s3d_tv.c segment 13). Kept in "<save>.region"
  chunk UNDG (the way back up, the day's dug spots, the Plates had, dug before). Platinum's scripts convert:
  the UNDERGROUND MAN gives the kit and his missions (going down and digging finish: FLAG_ENTERED_UNDERGROUND /
  FLAG_DIGGING_FOR_FOSSILS set from C through gSinnohUndergroundFlags; traps, spheres and goods he hands over are
  nothing, so his later missions can't be finished); ROARK's first-visit intro (UndergroundNPCMessage names the
  player, SetCommPlayerDir turns them, WarpOut is the game's fly_up; gen_maps.py SCENE_PEOPLE shows him by his flag);
  the vendors are never shown (gen_maps.py CLOSED_PEOPLE). SPIRITOMB: Platinum's counter (GetSpiritombCounter /
  ClearSpiritombCounter on VAR_SINNOH_SPIRITOMB 0x52F2) counts co-op friends talked to there, each once a visit
  (MP_Underground_TryTalk: A facing one); ROUTE 208's BLACK BELT and ROUTE 209's HALLOWED TOWER run Platinum's own
  scripts (StartWildBattle = BattleSetup_StartScriptedWildBattle), the written stand-in is gone (its three specials
  are Sinnoh_SpecialRetired, keeping the numbers). The Underground's song isn't made yet (SEQ_TANKOU: OREBURGH MINE's
  plays). `mp explorerkit`, `mp underground`, `mp ugspot` / `ugface`, `mp mining`, `mp minecell`, `mp checkitem`.
  Tests sinnoh_underground, sinnoh_underground_man, sinnoh_spiritomb, sinnoh_spiritomb_talk.
- Elevators in Platinum's own scripts (2026-11-02, src/sinnoh/s3d_elevator.c Sinnoh_ElevatorCall, `sinnoh
  SINNOH_ELEVATOR`): VEILSTONE's store, JUBILIFE TV, HEARTHOME's two houses, the RIBBON SYNDICATE and the VISTA
  LIGHTHOUSE run Platinum's attendants / panels / on-frame ride on Kai's elevator. Platinum's "special location" is the
  dynamic warp the door set (the floor the player came from); GetFloorsAbove is that floor's place in the elevator's
  table (top first, Platinum's FieldMenu_GetFloorsAbove counts); BufferFloorNumber Platinum's menu_entries words (0
  B1F); ShowCurrentFloor its "Current Floor" window (its own tiles at 300, gone with the floor menu: s3d_scrcmd.c
  Task_SinnohMenu); SetSpecialLocation sets the dynamic warp to that floor's door into the elevator;
  PlayElevatorAnimation is Emerald's MoveElevator (two floors' shake, up or down). gen_maps.py adds the game's own
  panel and floor menu (Sinnoh_EventScript_Elevator) only where Platinum's script doesn't convert. Test sinnoh_elevator.
- Platform lifts (2026-11-02, src/sinnoh/s3d_lift.c, Platinum's platform_lift.c): IRON ISLAND B1F's right room, B2F's
  left room, B3F, the five LEAGUE elevators up to the ELITE FOUR's rooms and the CHAMPION's, and the CHAMPION's room.
  Platinum's scripts drive them (InitPersistedMapFeaturesForPlatformLift / CheckPlatformLiftNotUsedWhenEnteredMap /
  TriggerPlatformLift = `sinnoh SINNOH_LIFT` 0 / 1 / 2, the script stopped while it rides); a 3 x 2 plate of tiles at the
  lift's height (gS3dHeightHook), its floor on arrival from where the player came in (the bottom floor's warp row), the
  same map's state kept through battles and menus. The lift's prop is the map's own, drawn at the lift's height (s3d.c
  S3D_SetLift: the props standing on the plate), or on IRON ISLAND B2F's left room Platinum's run-time one (gymprops.py:
  S3D_MODEL_IRON_ISLAND_PLATFORM_LIFT). IRON ISLAND's go 1 a frame both ways, the LEAGUE's 2 a frame and up only. After a
  ride the arrival step is over (gPlayerAvatar.runningState): the game asks a coord event again each frame while the
  last step's animation stands, Platinum doesn't, and the plate's trigger would freeze the player. `mp lift`,
  `mp collisionmap X Y W H`, `mp canstep`. Tests sinnoh_lift, sinnoh_lift_iron.
- Words (1.62.x, sinnoh-work; being replaced by Platinum's own, above): every person / sign / bg / trigger runs <map>_EventScript_Person<n> / _Sign<n> / _Bg<n>
  / _Trigger<n> when the map's scripts.inc has it (n: its place in Platinum's lists, from 1), else nothing (a trigger
  without a script isn't placed). tools/sinnoh/words.py holds the words (original writing; '|' a new page; ('nurse',)
  a healer, ('mart',) a clerk with pokemart 0, the region's badge list as JOHTO's); tools/sinnoh/gen_words.py writes
  them into the maps' scripts.inc between its markers (wrapped by the font's widths to 200 pixels, straight quotes
  made curly), then gen_maps.py gives each its script. tools/sinnoh/who.py PLATINUM_DIR PLACE lists who and what is
  on a place and their numbers (Platinum's script entry names hint at what a spot is: a TV, a fridge). Written so far:
  TWINLEAF TOWN (and its houses), ROUTE 201, SANDGEM TOWN (houses, MART, MOéMON CENTER, the lab); every town's
  and route's people and signs (tools/sinnoh/words_outdoor.py OUTDOOR, merged into WORDS). tools/sinnoh/todo.py
  POKEPLATINUM_DIR [outdoor|indoor] lists what's left: nothing since 2026-11-01 (1362 people and signs). The
  buildings' are tools/sinnoh/words_indoor.py: KINDS (bookshelves, beds, statues, gym guides...: by Platinum's script
  entry name) and INDOOR (each map's people). gen_words.py refuses a map written twice in any of the three files.
- Story people (2026-11-01, tools/sinnoh/story_people.py): the people and trainers Platinum shows and hides with its
  story (a hide flag: 256 of them: BARRY, ROWAN and the assistant, CYNTHIA, LOOKER, the commanders and grunts in
  JUBILIFE, the WINDWORKS, ETERNA, VEILSTONE, the lakes, the HQ, MT. CORONET, SPEAR PILLAR, STARK MOUNTAIN, the
  hostages, RILEY, BUCK, PALMER...) each show while Platinum's story would have them there, judged by SINNOH's
  badges (9 = cleared), a story battle beaten or not (legends.py STORY, named in story_people.DONE) and day / night
  (POLICEMEN battle by night and only talk by day, JOGGERS the other way round). NEVER: scenes the game has no use
  for (cutscene stand-ins, blockades, Wi-Fi, the VILLA, the RESTAURANT's paired diners). legends.py writes
  src/data/sinnoh_story_people.h; s3d_legends.c Sinnoh_StoryRefresh sets or clears every flag as a SINNOH map loads
  (overworld.c, before the map's on-transition script). Their words are STORY_WORDS (merged into words.py's WORDS);
  gen_maps.py places a story person with its flag once it has a script (trainers have theirs). Platinum's gifts from
  them have LINES (gifts.py; the POKé RADAR and the BICYCLE are given once). Test sinnoh_story_people.
- The BATTLE CASTLE and BATTLE ARCADE (2026-11-01, src/sinnoh/s3d_frontier.c, Sinnoh_EventScript_CastleCounter /
  _ArcadeCounter, VAR_0x8008 the facility through the script): Platinum's ideas on the game's frontier pieces. Three
  POKéMON chosen (copies at Lv 50: the party never changes; no EGG or legend) battle sets of seven frontier trainers
  (FillFrontierTrainerParty at FRONTIER_LVL_50; the trainer's band of the 300 rises every set), HP and PP carried
  through a set, BP 3 + sets won (10 at most) for each set, the next set healed. CASTLE: CP for each win (10, +5 with
  none fainted, +2 each above half HP), spent before a battle on REST (10 CP) or BERRIES (a SITRUS BERRY each, 6 CP).
  ARCADE: the board lands on one of 18 events for the next battle (healing, a status on either side, sun / rain /
  sandstorm through the field weather the battle starts with, +3 levels either side, berries either side, a free
  win, a bonus BP); MOEMON_TEST_ARCADE=N fixes it for tests. Records in "<save>.region" chunk FRNT. Tests
  sinnoh_castle, sinnoh_arcade. Their Frontier Brains: below.
- The BATTLE HALL (2026-11-01, src/sinnoh/s3d_hall.c, Sinnoh_EventScript_HallCounter): Platinum's rules with the
  game's own pieces. One POKéMON (Lv 30+, no legend: gFrontierBannedSpecies or a catch rate of 5 or less) picks the
  type of each opponent from a list with each type's rank (17 types, FAIRY from GEN 6); ten ranks a type. The
  opponent: Platinum's level formula (BattleHall_CalcOpponentsLevel: the player's level less three square roots, plus
  the rank and half the types battled, never above the player's), IVs 8 + 2 a rank, a POKéMON of that type from the
  rank's groups (the type's POKéMON the GENERATION allows, sorted by base stat total in four: ranks 1-2 the weakest
  group ... 9-10 the strongest two), held by a frontier trainer of the rank's strength (gBattleFrontierTrainers,
  BATTLE_TYPE_FRONTIER: no EXP, no prize, a loss ends the streak). The chosen POKéMON alone in the party for the
  battle, healed after. 3 + streak/10 BP (10 at most) every 10 wins. Record (species, personality, ranks, streak,
  best) in "<save>.region" chunk HALL; another POKéMON starts a new one. `mp hall`; test sinnoh_hall.
- The Frontier Brains (1.114.0, s3d_frontier.c Sinnoh_BrainNext / Sinnoh_BrainText, data/scripts/sinnoh_places.inc
  Sinnoh_EventScript_BrainComes / _BrainBeaten): Platinum's battle numbers (constants/battle_frontier.h: the CASTLE's
  and ARCADE's 21st and 49th, the HALL's 50th and 170th) bring the CASTLE VALET DARACH, the ARCADE STAR DAHLIA and the
  HALL MATRON ARGENTA, Silver then Gold. DARACH and DAHLIA: three of their Platinum frontier sets (gen_frontier.py's
  SINNOH_FT_*; s3d_tower.c Sinnoh_Frontier_Brain / Sinnoh_Frontier_FillParty at Lv 50, IVs 31), none of the player's
  kinds; the ARCADE's board still spins (a free win never skips the brain). ARGENTA (BattleHall_PickNextOpponentPokemon
  / _GetOpponentLevel): the type picked, Silver from the group the player's POKéMON is in (by base stat total; the
  strongest group when it isn't of the type), Gold from the strongest group, at the player's level with every IV 31.
  All as TRAINER_SINNOH_FRONTIER_A (their names, Platinum's battle pictures, their lines), the Frontier Brain music.
  Their words before and after are Platinum's scene texts (battle_*_scene banks: the brain comes, the intro, beaten;
  battle_* banks: the print added), reached by name (tv_data.py TEXT_BANKS). Each print once (Platinum's PRINT_STATE):
  FrontierSave.prints, HallSave.prints (kept when another POKéMON starts a new HALL record). The FACTORY is Kai's own
  BATTLE FACTORY (a shared map), so its FACTORY HEAD is Kai's, not THORTON. `mp brainstreak FACILITY N` (0 CASTLE,
  1 ARCADE, 2 HALL); test sinnoh_brains.
- The BATTLE FACTORY (2026-11-01): SINNOH's FACTORY counter (Sinnoh_EventScript_FactoryGuide) leads into the game's
  own BATTLE FACTORY (rental battles, Platinum's rules too); its lobby, pre-battle and battle rooms are maps shared by
  every region (mp_region.c MP_Region_IsSharedMap), so the player stays in SINNOH there (no PC swap) and the lobby's
  door leads back to SINNOH's FACTORY (MP_Region_SharedExit). Test sinnoh_factory.
- Fossils (2026-11-01): OREBURGH's MINING MUSEUM scientist (Sinnoh_EventScript_FossilScientist) gives one SKULL or
  ARMOR FOSSIL (flag 0x3D37; Platinum's come from the Underground, which this game hasn't) and wakes any fossil the
  game knows at Lv 20 with JOHTO's / KANTO's specials (src/qz_specials.c sFossils). Test sinnoh_fossil.
- The DISTORTION WORLD (2026-11-06): Platinum's own, from SPEAR PILLAR's distorted map to SENDOFF SPRING, on
  Platinum's scripts (the written stand-in arena of 2026-11-01 and its test sinnoh_distortion are gone; SPEAR
  PILLAR's written CYRUS, Sinnoh_EventScript_DistortionEnter, is only story_people.py's, off in Platinum's story).
  The engine: src/sinnoh/s3d_distortion.c: src/sinnoh/s3d_distortion.c with Platinum's
  floor data converted at build time (tools/sinnoh/gen_distortion.py from tw_arc.narc / tw_arc_attr.narc ->
  sinnoh/platinum_dw.h, never committed; stubs without the decomp). Each floor's floating platforms (floors at
  other heights, west / east walls, ceilings) with their 32 x 32 tile attributes are walked on Platinum's 3D tile
  grid (its step tables sDistortionStepDirection*, collision bit 0x8000); jump points carry the player between
  surfaces (displacement, the sprite turned by the jump's angle through an affine matrix, the hop
  sFloatingPlatformJumpOffsets); the camera's angle zones turn the view (Platinum's base pitch -10750 plus the
  zone's angles x 256, over transitionSteps: s3d.c SetupView). Coordinates are Platinum's stacked world (the
  floor's tile + its offset, heights in tiles). On a platform the player's map position follows along x / z
  (field_player_avatar.c PlayerStep hands the input to S3D_Dw_PlayerStep); up a wall it stays; the picture and
  the player's sprite come from the 3D position (S3D_PlaceSprite -> S3D_Dw_PlayerSprite). `mp dw` prints where
  the player is. Test sinnoh_dw_walls (B1F's wall).
  The elevators (phase 2): overlay009's tables are read from its C source (gen_distortion.py CTables: defines,
  enums, designated initializers): sMovingPlatformsMapTemplates (34 platforms), sElevatorPlatformPaths (22, some
  chained), sDistWorldMapConnectionList, the props' models / offsets / scales. The platform models are field effect
  models in the 3D pack (gymprops.py 'fx:distortion_world_*', drawn as scaled dynamic props from slot 8). A step
  onto an elevator tile rides it as Platinum's DistWorldElevatorPlatform: the shake, 4 units a frame to the change
  of floors, a quiet warp (field_screen_effect.c DoQuietWarp) to the connected floor where the platform it becomes
  carries the player the rest of the way. Which platform is on which floor is Platinum's persisted flags, kept in
  SINNOH's vars 0x52C0-0x52C1 (bit 15 of the high word: set up; first visit DW_PLATFORM_FLAGS_START); the tiles of
  absent platforms are void, present ones walkable. Test sinnoh_dw_elevator (1F down to B1F and back).
  The events (phase 3, under way): overlay009's sMapEvents with their commands (each params struct flattened in
  field order: gen_distortion.py param_fields) fire when the player comes to a tile (HandleEventAt, by its condition:
  progress / puzzle / shadow flags). Played so far: MOVE_PLATFORM (the shake, the platform and the player carried at
  Platinum's step, then the surface under them found: Settle), the player's JUMP_DISTORTION_WORLD (3 tiles over 24
  frames), SET_DISTORTION_WORLD_PROGRESS (Platinum's VAR_DISTORTION_WORLD_PROGRESS by ids.py), the puzzle and
  shadow flags (SINNOH vars 0x52C2-0x52C4). Test sinnoh_dw_platforms (B2F's first crossing).
  The story (phase 3): the DISTORTION WORLD's scripts are Platinum's, converted by gen_scripts.py with its seven own
  commands as `sinnoh SINNOH_MISC` ops 29-38 (s3d_misc.c): 29 InitPersistedMapFeaturesForDistortionWorld (entered
  from outside the world starts over, the B7F start with every elevator down; a floor reached by an elevator here is
  a warp, which keeps it), 30 / 31 Add / DeleteDistortionWorldMapObject, 32 / 33 GIRATINA's shadow (sGiratinaShadow
  External; the event command SHOW_GIRATINA_SHADOW the same: the model drawn as a see-through dark shape,
  s3d.c S3D_DynPropShade, at Platinum's 30-a-second pace, its cry first), 34 SetPartyGiratinaForm (GIRATINA has one
  form here), 35 / 36 GetPlayer3DPos, 37 StartGiratinaOriginBattle (the wild GIRATINA, then the legendary battle),
  38 GetBattleResult (Platinum's BATTLE_RESULT_* from gBattleOutcome). Movement actions 105-114 (steps along a wall:
  a step up or down one keeps its tile) are DW_STEPS; the DW maps' coordinates in Warp / SetObjectEventPos are made
  local by their floor offsets (Decomp.origins). The people are overlay009's sMapObjectEvents (gen_distortion.py
  people -> sDwPeople: local ids 128+, the look by sprites.py, Platinum's script, the boulders the game's STRENGTH
  script, TURNBACK CAVE's GRISEOUS ORB an item ball with flag 0x3C00): as a floor loads they're added to the map's
  events (s3d_scrcmd.c Sinnoh_PlatinumMapScripts -> S3D_Dw_AddPeople), each with its own flag (0x3C10 + its place)
  set as its condition says (progress, puzzle, shadow, CYRUS; MANUAL ones only by op 30), so the game's own object
  code spawns them, finds their scripts and keeps them across battles; INVISIBLE ones stay unseen. The boulder
  puzzle's flags (17) are in SINNOH vars 0x52C4-0x52C5 (bit 15 of 0x52C5: set up). Test sinnoh_dw_story (1F's first
  entry: CYNTHIA through the portal, her lines, the shadow, progress 1); the other DW tests set the progress past
  their floor's first-entry scene.
  Floor by floor (tests sinnoh_dw_b1f*, _b2f_b3f, _waterfall, _boulders, _b7f, _giratina): B4F's SURF on the
  platforms (the water's attribute; Sinnoh_EventScript_DwSurf) and the waterfalls carrying the player between B4F's
  ceiling and B5F (CASCADE_UP / DOWN); STRENGTH's boulders falling through B5F's holes to B6F and into the lake
  trio's pits (sBoulderFallLocations; field_player_avatar.c PushBoulder_End -> S3D_Dw_BoulderPushed), the trio's
  tutorials, B6F's stepping stones (FLAG_DISTORTION_WORLD_STEPPING_STONES shows its elevator). CYNTHIA rides the
  1F and B6F elevators along (DistWorldElevatorPlatform_Init's passenger: her height follows the ride) and stands on
  B7F's platform (people on an elevator platform stand on its top: PlatformUnder). Platinum's scripts there compare
  their stacked world's tiles: GetPlayerMapPos / SetObjectEventPos add the floor's offset (S3D_Dw_TileOffset).
  B7F's north end into GIRATINA's room (facing north, progress >= WON_CYRUS) and the room's south end back are
  overlay009's own tile checks (gen_distortion.py teleports -> sDwTeleports, their scripts converted for them).
  The room: its first and second shadows, the stepping stones shown group by group (SHOW_ROOM_PLATFORMS: ghost
  groups 1-3) and hopped by Platinum's ledges jumped twice (built as two facing ledges: the game's ledge hop lands
  on the second, which hops one tile on, TwiceLedge), GIRATINA coming down dark from 10 tiles up and brightening
  (PLAY_GIRATINA_ARRIVAL: its height by the people hook, its palette blended to black), the battle (op 37), the
  scene after it, and the portal (progress 14) to SENDOFF SPRING. Platinum loads a map again after a battle and its
  OnLoad takes the legendary away (FLAG_MAP_LOCAL_REMOVE_OBJECT): gen_scripts.py also gives such an OnLoad as the
  map's ON_RESUME (removes_after_battle: GIRATINA's room, UXIE / AZELF / MESPRIT's caves, FANTINA's bollards...), and
  after a battle the floor's people its story now shows come out (op 38 -> S3D_Dw_RefreshPeople).
  Props: the ghost props (each floor file's last section: props in groups, their default groups, the step triggers
  that show or hide a group as the player walks a way: B3F's 49, TURNBACK CAVE's room) fade in and out over 31
  steps (s3d.c S3D_DynPropFade); the simple props (sSimplePropsMapTemplates: the portals, B5F's waterfall) by their
  condition. The field has 128 dynamic prop slots (S3D_DYN_PROPS).
- Field obstacles (2026-11-01): Platinum's CUT trees, ROCK SMASH rocks and STRENGTH boulders (690) are the game's
  own (gen_maps.py OBSTACLES: EventScript_CutTree / _RockSmash / _StrengthBoulder, no flag, back each time the map
  loads as in both games). HM badges are the region's: MP_Region_FieldMoveBadge (mp_region.c) gives HOENN's badge for
  a field move (the game's order, FIELD_MOVE_CUT .. WATERFALL), and on a SINNOH map Platinum's (CUT FOREST, FLASH and
  ROCK SMASH COAL, STRENGTH MINE, SURF and DIVE FEN, FLY COBBLE, WATERFALL BEACON); the party menu, the SURF /
  WATERFALL / DIVE prompts (field_control_avatar.c) and field_move_scripts.inc (special MP_FieldMoveHasBadge) ask it.
  Test sinnoh_obstacles.
- Items on the ground (tools/sinnoh/items.py): an item ball (Platinum script 7000 + k, the k-th entry of its visible
  items' list) gets the shared script for its item (data/scripts/sinnoh_items.inc, `finditem`, written by gen_maps.py)
  and keeps its Platinum "obtained" flag as a SINNOH number; a hidden item (script 8000 + k, the k-th of its hidden
  items' table) is a hidden_item bg event with flag 0x3E00 + k (ids.py's flags stay below: gen_maps.py asserts it).
  Platinum's names that differ (PARLYZ_HEAL...) are renamed; story keys stay hidden. Anything placed outside the place's
  map (Platinum lists some past a place's edge) is left out. 326 item balls, 232 hidden items. Test sinnoh_items.
- Trainers (tools/sinnoh/gen_trainers.py POKEPLATINUM_DIR, then gen_maps.py): the 403 trainers standing on maps, with
  Platinum's parties (species, levels, held items, moves, battle items; res/trainers/data) as the game's trainers from
  id 1664 (FIRST_SINNOH_TRAINER, after JOHTO's / KANTO's that end at 1660; TRAINER_SINNOH_<name>,
  include/constants/trainers_sinnoh.h). "Beaten" flags from 0x3780 (TRAINER_FLAG's SINNOH branch,
  include/constants/flags.h). Classes the game has are used; 17 new from 78 (TRAINER_CLASS_SINNOH_*: WORKER,
  VETERAN, GALACTIC...; names and prize money in src/data/text/trainer_class_names_sinnoh.h), with pictures the game
  already has (Emerald's or JOHTO's). SINNOH's encounter themes are music ids 24-36 (battle_setup.c). What they say
  is written for this game: tools/sinnoh/trainer_words.py, a few lines a kind of trainer, picked by name. Each gets
  Sinnoh_EventScript_Tr<Name> in data/scripts/sinnoh_trainers.inc (trainerbattle_single / _double), its object the
  trainer type and Platinum's sight range. Trainers the story shows (a hide flag) stay hidden until their scenes are
  written (31). IS_REAL_TRAINER and Tcg_IsTrainerId know the range. Test sinnoh_trainer.
- MOéMON CENTERs and MARTs everywhere: gen_words.py POKEPLATINUM_DIR gives every nurse ('nurse',) and every MART's
  clerk ('mart',) on maps words.py doesn't cover (roles()). tools/sinnoh/gen_heal.py (after gen_maps.py): a heal
  location a CENTER (18), in front of its door in the town, appended to src/data/heal_locations.json after JOHTO's /
  KANTO's, and each CENTER 1F's OnTransition sets it (setrespawn). Test sinnoh_whiteout.
- What the MARTs sell (tools/sinnoh/gen_marts.py POKEPLATINUM_DIR, before gen_words.py): Platinum's common clerk list
  with the badges each item waits for (src/data/sinnoh_marts.h; shop.c MP_ShopItems builds it for `pokemart 0` on a
  SINNOH map by the region's badges) and 20 specialty lists (data/scripts/sinnoh_marts.inc, Sinnoh_Mart_<Id>: a town's
  own goods, the VEILSTONE store's counters, the ETERNA herb shop). gen_words.py roles() reads each vendor's Platinum
  script (gen_marts.vendor_kind) for ('mart',) or ('martlist', label). Items the game lacks (Platinum's mail) are left
  out. `mp shopdump` prints "shop here:" with the list. Test sinnoh_marts. Newer items by GENERATION as in the
  other regions (shop.c sMpShopExtras' SINNOH rows): VEILSTONE's store by clerk as LILYCOVE's, and each town mart's
  common clerk a few that suit the town from SINNOH's badges (MP_COMMON: only the `pokemart 0` clerk). PICKUP, held
  items and Platinum's own field, hidden and trainers' items need nothing more (all Gen 4 or region-free).
- SINNOH by GENERATION: tools/moemon_gen59/gen_hoenn_modern.py (after gen_wild.py / gen_trainers.py) also writes
  src/data/sinnoh_modern.h, HOENN's rules with generations 5-9 (Platinum's tables are Gen 4 already; GEN 3 and 4 show
  them as they are), and a slot whose POKéMON is wild nowhere else in SINNOH stays. mp_region.c ModernWild /
  HoennModernTeam take the table and region. Test sinnoh_gens.
- Gym leaders (tools/sinnoh/words.py GYMS in Platinum's order: MAYLENE 3rd, WAKE 4th, FANTINA 5th, CANALAVE's BYRON 6th;
  the ('gym', n) kind; gen_words.py gym()): the eight leaders, the ELITE FOUR
  and the CHAMPION are trainers too (gen_trainers.py SPECIAL, ids after the route trainers; pictures the closest the
  game has). A leader battles (NO_MUSIC: SINNOH's gym leader theme plays by class), then gives the badge (flag
  0x3320 + n) and its TM (flag 0x3770 + n: ROARK TM76, GARDENIA TM86, FANTINA TM65, MAYLENE TM60, WAKE TM55,
  BYRON TM91, CANDICE TM72, VOLKNER TM57). Their words are written for this game; badges promise nothing about
  HMs (this game has no HM restrictions). Test sinnoh_gym (MOEMON_DEBUG_REGION=3: levels are per region).
  Co-op: SINNOH's trainers can be joined (IS_REAL_TRAINER knows their range), and the leaders are in mp_coop.c
  sQzGymLeaders (badge FLAG_SINNOH_BADGE01 + n, the gym script's _Defeated), so a friend who joins gets the badge
  and the TM too. Test sinnoh_coop_gym (a test that starts in SINNOH begins in TWINLEAF's house: warp after start).
- The LEAGUE (words.py ELITE / CHAMPION, the ('e4', n) and ('champion',) kinds): its rooms connect through their own
  elevator rooms (those have doors). Each of the ELITE FOUR battles when talked to; the CHAMPION waits until all four
  are beaten (their trainer flags), then battles; the win runs Quetzal_EventScript_835F6E4 (the region cleared, a
  save), sets the respawn to the LEAGUE's CENTER and plays the HALL OF FAME and credits (special GameClear), as
  JOHTO's and KANTO's do. `mp foehp HP` sets every foe's HP in a battle (tests; a foe's healing items undo it).
  Test sinnoh_champion.
- The boat (2026-11-01): SINNOH is on the boat's list (QzGetReachableRegionsMask_: a cleared region and the S.S.
  TICKET). With SINNOH on the list or the boat leaving it, Quetzal_EventScript_840F954 goes to
  EventScript_RegionPickAll (data/scripts/mp_region.inc): the other three regions' ports, MULTI_REGIONS_FROM_*
  (the first two in the order the menus without SINNOH had; MP_RegionBoatPick maps the choice back), then customs
  and QzTravelToRegion as before. SINNOH's port is CANALAVE's dock (11, 22, beside the harbor sailor, whose
  ('script', 'EventScript_SinnohRegionBoat') sails out). The first visit (the user's call: CANALAVE's GYM is the
  sixth, so the journey has to start in TWINLEAF): MP_Region_GoToStartHouse lands the player at the dock with
  VAR_SINNOH_ARRIVAL (0x52F0) 1; CANALAVE's ON_FRAME table runs Sinnoh_CanalaveCity_EventScript_Arrival (hand
  written above the generated words in its scripts.inc): the harbor sailor greets them and sails them to TWINLEAF's
  house (2F, 8, 5), VAR 2; HEAL_LOCATION_SINNOH_TWINLEAF_TOWN (gen_heal.py) is where they come back to until a
  CENTER. The house's mother is their host (words.py). Test region_trip_hoenn_sinnoh.
- Boats inside SINNOH: ('boat', [maps]) sailors in CANALAVE (IRON ISLAND, FULLMOON, NEWMOON), SNOWPOINT and the
  BATTLE ZONE, and back. Test sinnoh_boat.
- Flags (moved 2026-11-01: JOHTO's / KANTO's trainers' "beaten" flags are 0x3000-0x331C): SINNOH's badges
  0x3320-0x3327, ids.py's flags 0x3328-0x376F, gym TMs given 0x3770-0x3777, trainers 0x3780-0x3DFF, hidden items 0x3E00-0x3FFE, FLAG_SINNOH_HIDDEN
  0x3FFF.
- Behaviors (2026-11-01): a SINNOH block's metatile id is S3D_METATILE_BEHAVIOR (0x300) + the game's behavior
  (build_pack.py BEHAVIOR: Platinum's common behaviors share the game's numbers: grass, cave floors with
  encounters, water, waterfalls, ice, sand, one-way tiles, ledges, forced walking, arrow warps, counters, PCs, TVs,
  bookshelves...), read back by fieldmap.c GetMetatileAttributesById on SINNOH maps; field_camera.c draws those ids
  as metatile 1 (the 3D engine draws SINNOH). ROCK CLIMB walls are walkable; waterfalls are surfable.
- Warps keep their numbers: a warp to a place's N-th Platinum warp goes to that warp's number after the dropped
  ones (gen_maps.py kept_warps); warps into elevator rooms (no doors of their own, Platinum runs them by script)
  are left out until elevators are written.
- Reachability: tools/sinnoh/reach.py POKEPLATINUM_DIR [MAP...] lists the people and items no free tile reaches on
  their map; `--from MAP X Y` lists the maps a player gets to from there (doors and map edges; water walkable).
  From CANALAVE's dock: 327 of 499 (2026-11-01).
- (Superseded) Tiles: SINNOH's layouts use the General tileset and gTileset_Johto_GoldenrodUndergroundEntrances (only for behaviors:
  the 3D engine draws the picture): Platinum's table / PC / TV behaviors (0x80 / 0x83 / 0x86, the game's MB_COUNTER /
  MB_PC / MB_TELEVISION numbers) get that secondary's metatiles (build_pack.py BEHAVIOR_METATILE), so a nurse or clerk
  behind a counter is talked to across it. Test sinnoh_words.
- People as Platinum draws them: tools/sinnoh/build_gfx.py (make_pack.sh runs it; fetch_decomp.sh PARTS 3 fetches
  res/graphics/field_sprites and the trainers' front.png) writes sinnoh/platinum_gfx.pak beside the 3D pack, never
  committed, shipped by package.sh: 151 overworld sheets (Platinum's 16 walking frames as the game's 9; the nurse's bow
  as frame 9 for sAnimTable_Nurse; still 32x32 / 16x16 objects) and 105 class battle pictures (80x80, frame 0). The
  committed side is names only: include/constants/sinnoh_gfx.h (`--names`: OBJ_EVENT_GFX_SINNOH_* = 0x400 + n: object events keep 12 bits of an id,
  SINNOH_PIC_*), src/data/sinnoh_gfx_standins.h (each one's stand-in, sprites.py standin()) and
  src/data/sinnoh_trainer_pics.h (gen_trainers.py: each trainer's class picture). event_object_movement.c
  SinnohGraphicsInfo builds a graphics info from the pack (palette tag 0xB800 + n, loaded like JOHTO's / KANTO's by
  QzLoadObjectPalette); without the pack the stand-in. Battles: src/sinnoh/s3d_gfx.c S3D_Gfx_BattleTrainerPic, called by
  the opponent and link opponent controllers after the stand-in's sprite is made, loads Platinum's colors into its
  palette slot and draws the 80x80 picture whole with mpBig (feet at the game's height). Breakable rocks, CUT trees,
  boulders and item balls keep the game's own (their animations); the big legendaries and the grunts in a row aren't
  taken yet. tools/sinnoh/png8.py reads the PNGs without Pillow. Test sinnoh_pics. Anything that goes by a person's
  look (the card games' who-plays-what, tcg_field.c Tcg_LookGfx and sPicOfGfx) reads a Platinum sprite as its stand-in;
  a trainer's card challenge screen shows Platinum's picture cut to 64x64 (S3D_Gfx_TrainerPicPixels; test
  sinnoh_card_pic).
- Kai's own features in SINNOH: achievements (mp_achieve.c C_SINNOH: arriving, each badge, all eight, CHAMPION, the
  lake trio, GIRATINA, DIALGA and PALKIA, HEATRAN, REGIGIGAS, CRESSELIA, ARCEUS; WORLD TOUR / GRAND CHAMPION for all
  four regions: AK_STARTED / AK_CLEARED arg 0xFF; test ach_sinnoh); the MOéMON GARDEN by quick travel as from JOHTO
  (its escalator back to where the player left: test garden_sinnoh); co-op gyms (sinnoh_coop_gym), followers and
  their SPRITE SCALING, MoeGatcha (region-free) as everywhere.
- Legendaries on the map (tools/sinnoh/legends.py before gen_maps.py; src/sinnoh/s3d_legends.c): Platinum's standing
  ones where it stands them, with Emerald's static encounter script each (data/scripts/sinnoh_legends.inc) and a
  "done" flag 0x3D00 + n (caught or beaten). Their maps' OnTransition (special Sinnoh_LegendsRefresh) shows one unless
  done, past the GENERATION or not yet: UXIE (ACUITY CAVERN), AZELF (VALOR), MESPRIT (VERITY) and GIRATINA (TURNBACK
  CAVE) from the 7th BADGE (Platinum gives them in its story then); HEATRAN, REGIGIGAS (Lv. 1, as Platinum), CRESSELIA,
  DARKRAI, SHAYMIN and ARCEUS after the LEAGUE. Their sprites are Platinum's (build_gfx.py: 32-wide sheets' and the
  64-wide big ones' first frame, kind 4: 64x64), JOHTO's / KANTO's GBA ones (Quetzal's QZ_736-749) as the Gen 3 look
  and stand-in. DIALGA and PALKIA (Platinum brings them by script) stand at the top of SPEAR PILLAR after the LEAGUE:
  objects this game adds (legends.py ('at', x, z), gen_maps.py; hide flags 0x3D80 + n). Not yet: the REGIS' ruins,
  ROTOM. Tests sinnoh_legends, sinnoh_legends_pillar.
- The GREAT MARSH (2026-11-01): Platinum's six marsh headers share matrix 240, one block each, so the game keeps the
  player on GREAT_MARSH6's map for the whole marsh: gen_maps.py marsh_merge gives it the other five's people, item balls,
  signs and hidden items; the wild POKéMON are the block's underfoot (wild_encounter.c GetCurrentMapWildMonHeaderId ->
  s3d_legends.c Sinnoh_GreatMarshWildMap; the border counts as the nearest area). The SAFARI GAME is Emerald's
  (safari_zone.c: 30 SAFARI BALLS, 500 steps): PASTORIA's gate counter (the gate's Trigger1, ¥500) starts it, and
  data/scripts/safari_zone.inc ends it at the gate in SINNOH (special Sinnoh_InGreatMarsh: RETIRE, time's up, out of
  balls); walking out through the marsh's door asks (VAR_SAFARI_ZONE_STATE 3, the gate's ON_TRANSITION). Platinum's
  daily POKéMON: each area one of 32 picks a day (day + Trainer ID) in the 5% slots 6-7 while the SAFARI GAME is on,
  the second list after SINNOH's LEAGUE (Sinnoh_GreatMarshDaily; `mp marshdaily`). The marsh is 128x160 tiles:
  MAX_MAP_DATA_SIZE is 32768 (fieldmap.h; a map past it gets no grid at all: no walls, grass or warps). Test sinnoh_marsh.
- Small Platinum commands on Kai's systems (2026-11-02, src/sinnoh/s3d_misc.c, `sinnoh SINNOH_MISC, op` 61, chunk SMSC
  in "<save>.region"): JUBILIFE TV's lottery (GetJubilifeLotteryTrainerID is the game's own lottery number, the one
  HOENN's LOTTERY CORNER draws; CheckForJubilifeLotteryWinner Platinum's digit match over the party and the save's
  boxes; BufferVarPaddingDigits, BufferMonNicknameFromPC), the VEILSTONE DEPARTMENT STORE's regular (5 buys there:
  shop.c Sinnoh_StoreBought). AddToGameRecord is dropped (Platinum shows its records only in the closed rankings
  rooms). Test sinnoh_lottery.
- BERRY patches (2026-11-02, src/mp/mp_berrytrees.c): Platinum's 118 soil patches (OBJ_EVENT_GFX_BERRY_SOIL, its
  patch number in data[0]) are the game's own BERRY trees (BerryTreeScript, MOVEMENT_TYPE_BERRY_TREE_GROWTH: what Kai
  has, SINNOH uses, so the WAILMER PAIL waters them), numbered 128 + Platinum's patch number (gen_maps.py
  SINNOH_BERRY_TREES). The save's berryTrees[128] is full, so trees 128-255 live in "<save>.region" chunk BTRE
  (berry.c GetBerryTreeInfo; BerryTreeTimeUpdate grows both sets on the player's own clock). A new game plants
  Platinum's first BERRY in each, ripe, with Platinum's yield (include/data/berry_init.h, fetched since PARTS 17:
  gSinnohBerryInit from contest_data.py berry_lines). An empty SINNOH patch shows the soil mound (3D maps have no soil
  tile: event_object_movement.c). Test sinnoh_berry. Note: JOHTO's Quetzal trees (90-109) overlap the GARDEN farm's
  100-119 (docs/REGIONS_TODO.md, JOHTO).
- The roamers (2026-11-02, src/sinnoh/s3d_roamer.c from Platinum's roaming_pokemon.c, TryEncounterRoamer and
  roamer_after_battle.c): six slots in Platinum's ROAMING_SLOT_* order (MESPRIT 50, CRESSELIA 50, DARKRAI 40, unused as
  Platinum's, MOLTRES / ZAPDOS / ARTICUNO 60), set going by Platinum's own scripts (`sinnoh SINNOH_ROAMER, slot`, op 60):
  VERITY CAVERN's MESPRIT and FULLMOON ISLAND's CRESSELIA (their objects keep legends.py's rows and flags but run
  Platinum's script: legends.ROAMERS / platinum_people(); DrawPokemonPreview is showmonpic, FlickerObject an unrolled
  remove / add) and PROF. OAK in ETERNA (story_people.PLATINUM: his Platinum script, the UPGRADE and the birds; his
  gifts.py row keeps its flag number, unused). Each map change in SINNOH moves them (one in 16 anywhere on Platinum's
  29 routes, else to Platinum's nearby routes, never onto the map just left), FLY puts them anywhere; a wild encounter
  on a roamer's route is it half the time (roamer.c TryStartRoamerEncounter, the repel by RoamerEncounterLevel()); the
  game's roamer battle (it flees); after it battle_main.c Sinnoh_RoamerAfterBattle keeps its HP and status, or sets
  Platinum's VAR_ROAMING_*_STATE CAPTURED / DEFEATED (gSinnohRoamerStateVars from contest_data.py) and every roamer on
  that route moves; another wild battle there moves them 30% of the time. GameClear in SINNOH is Platinum's HALL OF
  FAME reset (DEFEATED -> RESET, MESPRIT / CRESSELIA back: Sinnoh_LegendDone). SINNOH NOW's segment 15, the ROAMER NEWS
  FLASH. Kept in "<save>.region" chunk ROAM. HOENN's LATIOS / LATIAS stay roamer.c's. `mp roamers [SLOT | meet]`.
  Test sinnoh_roamer.
- The GREAT MARSH's quick tram (2026-11-02, src/sinnoh/s3d_tram.c from Platinum's great_marsh_tram.c): the six
  stations (Platinum's safari_game.s entries 4-9 on the merged marsh's bg events: gen_words.py now converts that shared
  file's entries too) run Platinum's scripts; the car (great_marsh_train, a run-time model: gymprops.py,
  S3D_MODEL_GREAT_MARSH_TRAIN, DynProp slot 1) waits at x 66 by z 40 / 82 / 108; called it glides in with Platinum's
  speeds and slow-down points; ridden, the player (invisible in it, as Platinum's SetInvisible) walks the track faster
  then slower and the car follows (z + 8), the player kept at the platform's height (SetPlayerHeightCalculationEnabled
  FALSE: s3d_tram.c Height over the track's tiles). InitGreatMarshTram puts it back by AREAS 1 / 2; EndSafariGame is the
  game's ExitSafariMode. `mp tram`. Test sinnoh_tram.
- Elevators (2026-11-01): Platinum's run by script; here gen_maps.py elevators() finds them (a place with a warp to
  MAP_HEADER_DYNAMIC) and their floors (the places with a door into one; sorted by their names' B1F / nF, a place outside
  as 1F, anything else TOP: VISTA LIGHTHOUSE), keeps their doors as Emerald's MAP_DYNAMIC warp (SetupWarp sets it to
  the floor the player came from) and points the attendant and the panel (1,5; added where Platinum has none) at
  Sinnoh_EventScript_Elevator (data/scripts/sinnoh_elevators.inc): the floor menu (s3d_elevator.c Sinnoh_ElevatorMenu,
  SCROLL_MULTI_QZ_DYNAMIC), MoveElevator, the dynamic warp set to the floor's door (Sinnoh_ElevatorGo). Six: VEILSTONE's
  store (B1F-5F), JUBILIFE TV, the RIBBON SYNDICATE, the VISTA LIGHTHOUSE and two HEARTHOME houses (the LEAGUE's are
  corridors with doors). Test sinnoh_elevator. Gyms: tools/sinnoh/reach.py finds every leader and trainer reachable on
  foot; Platinum's moving parts move in the gyms done so far ("Gyms that move" below).
- Gyms that move (2026-11-01, src/sinnoh/s3d_gyms.c; data src/data/sinnoh_gyms.h from tools/sinnoh/gen_gyms.py):
  Platinum's overlay008/gym_features.c rewritten for the game's grid. The 3D pack is version 4: a table of named
  meshes, the models Platinum's gyms load at run time (tools/sinnoh/gymprops.py: each with its gym's textures; rerun
  tools/sinnoh/make_pack.sh); s3d.c S3D_DynProp / S3D_DynPropTurned draw them in the map's matrix world, gS3dHeightHook
  gives a gym's own ground heights, S3D_TileFloor / S3D_PlayerHeight the block's. overworld.c calls S3D_Gyms_MapLoaded
  after every InitMap (a warp, a continue); event_object_movement.c GetCollisionAtCoords asks S3D_Gyms_StepBlocked
  for each step; S3D_Update calls S3D_Gyms_Update (a step onto a button starts its script: data/scripts/sinnoh_places.inc).
  PASTORIA: the water floor at 0 / 32 / 64 (VAR_SINNOH_PASTORIA 0x52F3, Platinum's start the middle); in the pool
  (tiles 1-25 x 2-39) the ground is the floor, or the water where it stands higher and is nearer (Platinum's plate);
  deep water (0x59) where the water is the ground blocks, a step between heights 20+ apart blocks, the gates (0x56-0x58)
  open at their level (grid impassability); ten buttons (orange low, green middle, blue high) move it a unit a frame.
  SUNYSHORE: three rooms of gears (Platinum's gear tables and collision regions, read from gym_features.c), a room's
  quarter turn VAR_SINNOH_SUNYSHORE 0x52F4 (its own start 2 / 1 / 0, or 0 from its entrance: the save's pos at load);
  buttons turn every gear a quarter, back one or a half (5.625 degrees a frame), upright gears about the east-west axis.
  CANALAVE: four floors 160 units apart (the three above Platinum's run-time floor props, shown once the player is
  up to them), 24 platforms (Platinum's paths: a lift to its other floor, a sideways one carries the player along to its
  other end tile by tile, MOVEMENT_ACTION_WALK_FAST); their state VAR_SINNOH_CANALAVE_LO / _HI 0x52F5-0x52F6 (moved
  from Platinum's start), the player's floor VAR_SINNOH_CANALAVE_FLOOR 0x52F7 (both reset from the door). The map's
  own walls are lifted: each floor's walls are Platinum's tables (sCanalaveWalls bits); people stand on their floors
  (gS3dObjectHeightHook by local id, hidden above the player's floor) and trainers see only their own floor
  (trainer_see.c S3D_Gyms_SeesPlayer). gen_gyms.py walks the gym as the game does and stops if anyone is out of reach.
  `mp gym [solve]`: the state, and a walk from the door by every step and button with the real collision (who and
  which doors are reached, after how many buttons). Tests sinnoh_gym_pastoria, sinnoh_gym_sunyshore, sinnoh_gym_canalave,
  sinnoh_gym_eterna.
  ETERNA: the flower clock's hands (Platinum's angle math: the minute hand a full turn per trainer beaten, the hour
  hand a quarter, 4 minutes a frame the shortest way) lift and lower walls in the clock's area (x5-17 y7-19 and the
  fountain row y19); the state is the count of the gym's three trainers beaten (HasTrainerBeenFought) or 4 with the
  badge, so it needs no var; the hour hand's tip is a ledge jump (field_player_avatar.c S3D_Gyms_JumpAt). A change of
  state runs Sinnoh_EventScript_EternaClock (the special Sinnoh_EternaClock turns the hands while the player waits).
  gen_gyms.py eterna_check walks each state from the door and stops if the next trainer is out of reach.
  VEILSTONE: nine punching bags on tracks and eleven tire stacks (Platinum's tables, each object two tiles north of
  its table spot as Platinum places it; models from Platinum's field effects: gymprops.py "fx:" names, numbered
  0x8000 +, fetch_decomp.sh PARTS 6). Walking into a bag hits it (field_player_avatar.c S3D_Gyms_PushAt ->
  Sinnoh_EventScript_VeilstoneBag): it slides the way it was hit by Platinum's track table (sVeilstoneTrack: 1 off the
  track, 2 / 3 / 5 not that way, 4 a stop) at Platinum's speeds, swinging from its top, and knocks over a stack in its
  way. Bags and stacks block steps and trainers' sight; their state is kept in RAM for the map (a battle keeps it,
  coming in from elsewhere resets it, as Platinum's). gen_gyms.py veilstone_check pushes bags every way and stops if
  anyone is out of reach. `mp gym` prints the bags and stacks; test sinnoh_gym_veilstone.
  SNOWPOINT: Platinum's ice bowl. A slide's speed (0-3, field_player_avatar.c SnowpointSlip in place of the plain
  ice slip on this map) goes up a step down a slope and down a step up one; with none left, or blocked going up, the
  player slides back down facing on up the slope (Platinum's PlayerAvatar_TileMove_Ice). Slopes are Platinum's look
  half a step ahead on its floor plates (gen_gyms.py snow_slopes -> sSnowpointSlope; build_pack.py heights() takes an
  offset), not tile centres: the ice between two stair tiles is level. Its 19 snowballs (Platinum's objects, hidden by
  gen_maps: drawn here with Platinum's model) block; a slide at speed 1+ or a bike at speed breaks one it runs into
  (CheckForObjectEventCollision -> S3D_Gyms_BreakAt), several in a row. Its fences (0x49 / 0x4A) block steps
  north-south / west-east into, out of or across them (the stairs). Broken snowballs stay broken until the player comes
  in from elsewhere. gen_gyms.py snowpoint_check walks and slides the gym as the game does, stops if anyone is out of
  reach and prints the way to CANDICE; test sinnoh_gym_snowpoint.
  HEARTHOME: Platinum's dark rooms. The 3D picture is dimmed (s3d.c S3D_SetDarkness: Platinum's fog 109 of 127 ->
  0.2, 119 in the second trainer room -> 0.12, 91 with FANTINA's badge -> 0.35) but for screen circles of light set
  every frame around the player and each trainer and ahead of them where they face (their lamps; sprites aren't
  dimmed). In each trainer room one door is right, drawn with the clue's tile (Platinum's tables of where it may lie,
  never under a person) each time the player comes in from another room (a battle keeps them); the clue is Platinum's
  hint model of the right door's symbol on the floor, found by walking the dark. A wrong door's warp is redirected to
  the entrance room's warp 1 (field_control_avatar.c SetupWarp -> S3D_Gyms_RedirectWarp); test sinnoh_gym_hearthome.
- SINNOH trainers who battle when talked to (tools/sinnoh/gen_trainers.py TALK: the ETERNA gym's three, the TRAINERS'
  SCHOOL's kids, the POKéMON MANSION's maids, the RESTAURANT's diners; new classes MAID and CAMERAMAN): gen_maps.py
  talk_trainer() gives the object whose Platinum script battles one the trainer's own script (no sight line).
- TOWN MAP and FLY (2026-11-01): tools/sinnoh/gen_townmap.py (run by gen_maps.py) gives every SINNOH map its section
  from Platinum's location label (the header's mapLabelTextID: 120 places, MAPSEC_SINNOH_FIRST 0x140, names written from
  the labels' words) and writes include/constants/region_map_sections_sinnoh.h + src/data/region_map/sinnoh_region_map.h.
  Platinum's town map grid is matrix 0's cells (res/town_map/town_map_data.json blocks), 28 x 23 rows: the game's grid
  is 28 x 15, so SINNOH is two pages, NORTH (rows 6-20) and SOUTH (rows 14-28), region_map.c QZMAP_SINNOH_NORTH /
  _SOUTH (6 / 7), L / R between them; a place off Platinum's grid sits on the cell of its door from outside. The
  picture: Platinum's top screen map (tiles + its sea-and-land and roads screens; the decomp's gray sheets keep each
  pixel's color as 15 - its gray level) scaled 8/7 onto the game's 8-pixel grid, at twice the full view's resolution,
  built into sinnoh/platinum_gfx.pak ("TOWN" after the battle pictures; build_gfx.py, fetch_decomp.sh PARTS 4) and
  drawn by the renderer's picture hook (gba_easy_draw.c gMpBgPictureLine: BG gMpBgPictureBg's texture points, so the
  region map's affine BG2 scroll / zoom and the AREA page's text BG both work). The BG's palette (gS3dTownMapPal) is a
  white, a black and a signature: the picture follows the fades through the two and stops when another palette is
  loaded. FLY spots: the places with a heal location, each unlocked by flag 0x3D40 + n set on arriving
  (s3d_townmap.c Sinnoh_TownMapArrive from MP_Region_OnMapLoaded). Met location: MP_METGAME_SINNOH (13) with the
  section's number past MAPSEC_SINNOH_FIRST (mp_region.c MP_Region_TagMet, the summary screen).
  The towns' blocks (2026-11-06): Platinum's FLY spot blocks (src/applications/town_map/fly_locations.c sFlyLocations:
  shape, palette, spriteX / spriteY; art res/graphics/town_map/fly_destination_blocks.png) mapped through the same 8/7
  scaling onto each page (gen_townmap.py blocks, "TBLK" after "TOWN" in the pack: locked pixels in Platinum's gray
  palette, unlocked in its blue (towns) or red (cities)); s3d_townmap.c WithBlocks lays them on the page by each FLY
  spot's flag when a map opens. VICTORY ROAD's shows once the LEAGUE's spot is open; PAL PARK's never (closed). Test
  sinnoh_townmap (JUBILIFE red, SANDGEM / TWINLEAF blue, the rest gray).
- The POKéTCH (2026-11-01; ITEM_POKETCH 660, a key item usable in every region, registrable): src/sinnoh/poketch.c.
  PÓKETCH Co.'s president (JUBILIFE, 1F) gives it. It draws over the field's picture (MP_Poketch_Composite from VDraw)
  as Platinum's 192x160 LCD between a red case with the side button, and takes the buttons while open
  (MP_Poketch_FilterKeys from ReadKeys): L / R or the side button change apps, B closes, the D-pad moves a stylus and
  A touches; a mouse click touches where it points (sdl2.c Platform_PoketchMouse, display.c Display_WindowToGame).
  A script starting (an NPC, a trainer) closes it. The art is Platinum's own (tools/sinnoh/build_poketch.py: every
  app screen from its tilemap and tiles, every sprite sheet's cells from their OAM pieces, as 4 LCD shades; the
  DIGITAL WATCH's 8x8-block digits from its 320-wide screen, kept in 32-tile blocks) in sinnoh/platinum_gfx.pak
  ("PKCH" after "TOWN"; fetch_decomp.sh PARTS 5), colored by the COLOR CHANGER's 8 LCD colors. Apps (badges to unlock):
  DIGITAL WATCH, CALCULATOR, MEMO PAD, PEDOMETER (GAME_STAT_STEPS), PARTY (icons in shades, HP; touch: the cry),
  LINK SEARCHER (co-op friends, bars by how near) 0; COUNTER, ANALOG WATCH, COIN TOSS 1; COLOR CHANGER, DOWSING
  MACHINE (hidden items within 2 tiles of the touch, 12 pixels a tile around the player) 2; STOPWATCH (touch the
  Voltorb) 3; CALENDAR (the PC's date) 4; then FRIENDSHIP CHECKER (touch: hearts by friendship) 1, DAY-CARE CHECKER
  (levels with the steps walked, the EGG) 2, POKéMON HISTORY (the last 12 caught or hatched: MP_Poketch_OnCatch from
  mp_events.c / egg_hatch.c, only with the POKéTCH in the bag) 3, MARKING MAP (6 markers to drag; in SINNOH Platinum's
  map with the player's cell, matrix cell (x, z) at (10 + 6x, 8 + 6(z - 5)): s3d.c S3D_PlayerMatrixCell; elsewhere the
  region's own town map as cells: region_map.c MP_RegionMap_PoketchGrid) 3, MOVE TESTER (gTypeEffectiveness, FAIRY
  from GEN 6) 4, MATCHUP CHECKER (daycare.c MP_Daycare_Compatibility) and ROULETTE 5, KITCHEN TIMER and ALARM CLOCK
  (they ring, flash the LCD and open the POKéTCH on their app wherever the player is: CheckRinging) 6, DOT ARTIST 7,
  BACKLIGHT 0, BERRY SEARCHER (the map's BERRY trees around the player, 6 pixels a tile; ripe ones blink) 2, TRAINER
  COUNTER (the POKé RADAR's chains) with the POKé RADAR. Badges count from any region (the most in one): the POKéTCH works the same in HOENN, JOHTO and KANTO.
  "<save>.poketch" (version 2): the app, color, pedometer start, counter, memo, dots, markers, history, alarm,
  backlight. Tests: `mp poketch APP`, `mp poketchtap X,Y`; scenarios sinnoh_poketch, poketch_regions.
  Views and controls (2026-11-01, the user's design): hidden / SMALL (3/8, bottom right, 3/4 opaque; the FRIEND
  FINDER's radar is top right) / LARGE (7/8, opaque, the field around it): the right stick (gamepad.c flicks,
  INPUT_ACTION_POKETCH_*; keyboard I / K / J / L) up / down / the apps; its click (O) the cursor mode while it shows
  (hidden: the FRIEND FINDER). Cursor mode takes the D-pad / left stick, A, B (ends it), L / R, SELECT; apps with
  buttons lock it to them (Targets, a blinking frame), the others get a free pointer. It only shows on the field with
  the player free (Available). Art: the decomp's sprite PNGs (built with their cell files) hold each object's picture
  once, stacked top to bottom in tile order a pixel apart (build_poketch.py cells(): groups); the STOPWATCH's sheet is
  a compressed NCGR (Ncgr: LZ10, its sprites counting from the shared digits' 80 tiles); double-size turning OAMs keep
  their picture in the middle; every sheet's animations ride along (S3D_Gfx_PoketchAnimCell: Platinum's playback
  modes) and each app draws Platinum's sprites where its graphics.c puts them (Spr: DS screen points, the LCD at
  16, 16): KITCHEN TIMER arms / arrows / START STOP RESET, ALARM CLOCK switch / ears / eyes / arrows, STOPWATCH
  Voltorb (tap: start / stop; held: blinks, faster, blows up: 0), ANALOG WATCH hands (CellRot), ROULETTE arrow and
  PLAY / STOP / CLEAR, DAY-CARE digits and gender marks, MATCHUP CHECKER meter / LUVDISC / button, MOVE TESTER arrows
  and marks, LINK SEARCHER waves, PARTY item / MAIL marks, FRIENDSHIP hearts, MARKING MAP markers.
- The REGIS and ROTOM (2026-11-01; Platinum's own scripts since 2026-11-02): ROCK PEAK, ICEBERG and IRON RUINS run
  scripts_*_ruins.s: after SINNOH's LEAGUE (Platinum's FLAG_GAME_COMPLETED, set on every SINNOH map load while the region
  is cleared: s3d_scrcmd.c gSinnohGameCompletedFlag), the seven dots (ActivateRegiRuinsDot = s3d_legends.c
  Sinnoh_RegiDot, Platinum's tables of each room: a bit each, all seven = 260) wake the statue (ScrCmd_29F = SINNOH_QUAKE,
  the game's ShakeCamera, VAR_0x8004-7 kept), and with REGIGIGAS in the party (CheckPartyHasFatefulEncounterRegigigas:
  any REGIGIGAS, special Sinnoh_PartyHasRegigigas; Platinum's was a DS distribution's, SNOWPOINT TEMPLE's after the
  LEAGUE stands in) the statue gives REGIROCK / REGICE / REGISTEEL Lv. 30. The OLD CHATEAU's TV is Platinum's script
  (StartWildBattle = BattleSetup_StartScriptedWildBattle): ROTOM Lv. 20 at night. Tests sinnoh_regi, sinnoh_rotom.
- UNOWN (2026-11-02): Platinum's MessageUnown prints in its UNOWN font (res/fonts/font_unown, fetch_decomp.sh parts 16,
  tools/sinnoh/build_unown.py into platinum_gfx.pak "UNWN" in the game's own latin font layout; src/text.c FONT_UNOWN,
  `sinnoh SINNOH_MESSAGE_UNOWN` puts the font's code before the text; the normal font without the pack). The UNOWN
  letters seen (pokemon.c HandleSetPokedexFlag -> s3d_legends.c Sinnoh_UnownSeen, "<save>.region" chunk UNOF) answer
  GetUnownFormsSeenCount (the RUIN MANIAC's cave off ROUTE 214 grows with them). Test sinnoh_unown.
- The story's battles (2026-11-01; tools/sinnoh/legends.py STORY, gen_trainers.py STORY_TRAINERS): BARRY (8 of
  Platinum's battles, each in its three versions: Sinnoh_RivalVersion by the Trainer ID), MARS, JUPITER, SATURN and
  CYRUS stand where Platinum's story puts them (their objects' own hide flags, shown by Sinnoh_LegendsRefresh's
  table: from their SINNOH badge count in Platinum's order, or after the LEAGUE), battle once (two in a row at SPEAR
  PILLAR and STARK MOUNTAIN) with Platinum's parties and words written for this game, then leave (done flags
  0x3D10 +). legends.py hook() adds the map's on-load line to scripts it already has. Test sinnoh_story.
- The three card games in SINNOH: its people play by their sprite's look-alike (tcg_field.c Tcg_LookGfx: the specials
  first, then sSinnohStandIns), so the townsfolk and beaten trainers duel as JOHTO's and KANTO's do. Special card
  trainers (sQzSpecials' SINNOH rows): the eight leaders by role and type (ROARK - ROXANNE, MAYLENE - BRAWLY, WAKE -
  JUAN, FANTINA - TATE & LIZA, VOLKNER - WATTSON, GARDENIA - WINONA, CANDICE - FLANNERY, BYRON - NORMAN; badge flags
  0x3320+), the ELITE FOUR (once beaten), CYNTHIA (MP_Region_Cleared), BARRY the rival (shown once his scenes are
  written), PROF. ROWAN for STEVEN, JOHTO's JASMINE (SUNYSHORE) for WALLY; SINNOH's battle songs; their challenge
  screens show Platinum's pictures (SinnohSpecialTrainer). The GAME CENTER: an attendant in VEILSTONE's PRIZE EXCHANGE
  (tools/sinnoh/gen_maps.py EXTRA_PEOPLE, EventScript_GameCenterGuide), back down to it by the stairs. TRIPLE TRIAD:
  all of SINNOH is TT_REGION_SINNOH (OPEN, ELEMENTAL, SAME WALL; LAVARIDGE's pool), protocol 69 (the world rules sent
  online have 11 regions; the .tt file keeps its count). The card guide lists SINNOH's specials. Tests
  sinnoh_card_specials, sinnoh_card_pic, sinnoh_gamecenter, sinnoh_tt.
- OPTIONS > DISPLAY > SPRITE SCALING > SINNOH PEOPLE (gMpConfig.sinnohSprites, ini sinnoh_sprites; the player's own, not the host's):
  GEN 4 Platinum's sprites; MIXED a true Gen 3 equivalent where there is one, else Platinum's sprite made smaller;
  GEN 3 Gen 3 sprites for everyone (the equivalent, else the closest stand-in). The equivalents (tools/sinnoh/sprites.py
  GEN3 -> src/data/sinnoh_gfx_gen3.h): the sprite Emerald's maps give the same trainer class (cooltrainers MAN_3 /
  WOMAN_5, BATTLE GIRL GIRL_3, GUITARIST MAN_5...), the same job (NURSE, MART_EMPLOYEE, GYM GUIDE MAN_2...), the same
  Pokemon, or the character's look from Moemon's other branch (CYNTHIA, CYRUS, MARS, PROF. OAK: MP_GFX_CHAR_FIRST + n,
  their own palette by tag 0xBA00 + n). The smaller copies are in the pack (version 2: build_gfx.py shrink(): 0.84,
  Emerald's people being 0.80-0.88 of Platinum's same ones, around the feet; a Catmull-Rom filter widened for shrinking,
  then 15 colours by k-means from the sprite's own; palette tags 0xB900 + n). event_object_movement.c SinnohGraphicsInfo
  picks; the map's people change at the next map. `mp sinnohsprites N`; test sinnoh_people.
- Wild POKéMON: tools/sinnoh/gen_wild.py POKEPLATINUM_DIR puts each kept place's base encounter table (species and
  levels from res/field/encounters) into src/data/wild_encounters.json as gSinnoh_* entries (154 places): grass 12
  slots and surfing 5 as in Emerald; fishing OLD 2 / GOOD 3 / SUPER 5 of Platinum's 5 a rod. ROUTE 201: STARLY,
  BIDOOF, KRICKETOT. Not used: the POKé RADAR's and GBA-slot tables.
- Time of day, swarms and HONEY trees (2026-11-01, src/sinnoh/s3d_wild.c; tables in src/data/sinnoh_wild_extra.h from
  gen_wild.py): grass slots 2-3 are the table's in the morning (4:00-9:59), Platinum's day ones 10:00-19:59 and night
  ones after (the game clock, the room host's online). Swarms: once the LEAGUE is beaten, the twin in SANDGEM's house
  by the LAB (data/scripts/sinnoh_wild.inc; flag 0x3D30) tells of the day's: one of Platinum's 22 swarm routes a day
  (day + Trainer ID, only routes whose swarm the GENERATION allows), slots 0-1 its swarm all day. All in
  wild_encounter.c's land slot hook Sinnoh_LandSlot (after the GREAT MARSH's dailies); a slot already changed from
  Platinum's table (the GENERATION's own POKéMON) is left alone. HONEY trees: gen_maps.py honey_tree finds Platinum's
  honey_tree prop on 21 maps (2x2 tiles; its point is the bottom-right tile) and makes its two lower tiles north-facing
  signs (Sinnoh_EventScript_HoneyTree): HONEY on it, then 6-24 hours on the player's own clock (MP_ClockShift, as BERRY
  trees) a POKéMON (Lv. 5-15) from groups A / B / C (MUNCHLAX on four trees from the Trainer ID) at Platinum's odds,
  10% nothing; the trees are a chunk HONY in "<save>.region". FLOAROMA MEADOW's POKéFAN sells HONEY, and HONEY used in
  the field anywhere draws a wild POKéMON as SWEET SCENT (item_use.c ItemUseOutOfBattle_Honey). `mp landslots`,
  `mp swarm N`, `mp honeyage N[,G]`; tests sinnoh_wild_time, sinnoh_honey, honey_use. The TROPHY GARDEN: after the
  LEAGUE, MR. BACKLOT (the POKéMON MANSION's office) tells once a day of a new POKéMON from Platinum's 16 (not one of
  the two there, allowed by the GENERATION), which lives in the garden's grass slot 6, the one before in slot 7
  (Sinnoh_TrophyGardenToday / Add; kept with the HONEY trees). Test sinnoh_trophy.
- DRIFLOON and SPIRITOMB (2026-11-01): DRIFLOON floats by the VALLEY WINDWORKS' door on Fridays from the 1st BADGE
  (legends.py row FRIDAYS 0xFE, done flag 0x3D32; its battle sets VAR_SINNOH_FRIDAY_DAY 0x52F1 through special
  Sinnoh_FridayMet and a later day clears the flag; the weekday from the day count, day 1 = 1 Jan 2000, a Saturday;
  MOEMON_TEST_FRIDAY). ROUTE 208's BLACK BELT and ROUTE 209's HALLOWED TOWER are
  Platinum's own scripts now, the count Platinum's Underground talks (see "The Underground" below; the written
  stand-in of 32 battles is gone). Tests sinnoh_drifloon, sinnoh_spiritomb.
- Gifts (2026-11-01, tools/sinnoh/gifts.py): the people who hand over an item in Platinum (its scripts'
  Common_GiveItemQuantity, followed through their GoTos) and have words of their own here give it once: their words,
  then a line of this game's (gifts.py LINES; gen_words.py stops if one is missing), the item, flag 0x3DA0 + the
  gift's place in the sorted list (65 found, 42 people with words: TMs, the OLD / GOOD / SUPER RODs, held items,
  balls...). Story people, gym leaders and items the game hasn't (the JOURNAL, COUPONS, POFFIN CASE...) are left out,
  and Platinum's conditions (a time, a POKéMON shown) aren't asked; gifts.py KEY items (the COIN CASE, the rods) skip a
  player who has one. Test sinnoh_gift.
- VEILSTONE's GAME CORNER (data/scripts/sinnoh_places.inc): its 12 machines (Platinum's bg events 1-12) play Emerald's
  slots (GetSlotMachineId, playslotmachine) and its counter sells COINS through MAUVILLE's script; the COIN CASE from
  VEILSTONE's southeast house (a gift). The PRIZE EXCHANGE trades COINS for Platinum's 19 prizes at half its prices
  (the COIN CASE holds 9999: TM68 at that) in a scrolling list (src/sinnoh/s3d_places.c Sinnoh_PrizeMenu, the
  dynamic scroll multichoice). Tests sinnoh_slots, sinnoh_prizes.
- The SINNOH BATTLE TOWER (2026-11-02, the full port: docs/SINNOH_TOWER_PORT.md): Platinum's own lobby, elevator and
  BATTLE SALON scripts (gen_scripts.py, as every SINNOH map's) and its frontier scenes, the corridors and battle rooms
  (overlay104's own script language: gen_scripts.py FrontierConverter onto the rooms' maps; the scene's actors the
  map's people, FRONTIER_ACTORS; LaunchBattleFrontierScene / ChangeScript warp and go on there, ExitFrontier back after
  the launch). Platinum's rules in src/sinnoh/s3d_tower.c (`sinnoh SINNOH_TOWER, FUNC, ARG, DESTVAR`: its BT_FUNC_*):
  its 315 frontier trainers and 951 sets (src/data/sinnoh_frontier.h, tools/sinnoh/gen_frontier.py), seven a room by
  its ranges, PALMER at battles 21 and 49 (silver / gold prints, 20 BP), level 50 copies of the chosen POKéMON (any
  level may enter; Platinum's banned list in the party menu), single, double and multi beside a SALON partner (CHERYL,
  MIRA, RILEY, MARLEY, BUCK once met on the way: their teams made for each challenge, named in their lines; the battle
  is Kai's partner battle, MP_SetupTowerPartner, shown from behind), REST (the title screen, CONTINUE in the lobby,
  the challenge resumed), the STATS JUDGE. Records in "<save>.region" chunk TOWR; the BATTLE POINTS the game's own.
  Closed: the Wi-Fi rooms and machines, the wireless multi, Battle Videos, TEALA's trophies (secret base goods).
  `mp stower [MODE ROOM]`; tests sinnoh_tower, sinnoh_tower_palmer, sinnoh_tower_rest, sinnoh_tower_double,
  sinnoh_tower_multi, sinnoh_stats_judge. The BATTLE FRONTIER's two booths trade
  BP (the frontier's, HOENN's too) for Platinum's lists: items left, TMs right (s3d_places.c Sinnoh_BpMenu /
  Sinnoh_BpBuy; the BP in the question, the scroll list covers Emerald's BP window). Test sinnoh_bp.
- JUBILIFE TV's rankings machines (2026-11-02, src/sinnoh/s3d_rankings.c; Platinum's rankings.c / rankings_machine.c):
  the GLOBAL and GROUP ranking rooms' six machines (StartRankingsMachine 0-5: the BATTLE TOWER's, POKéMON's and
  CONTESTS' records, `sinnoh SINNOH_TOWER, 220, MACHINE`), Platinum's screen on the game's windows: the records and
  EXIT, a record's ranking (the player among the six best others heard of, rank numbers shared by equal values), its
  explanation, SELECT then A to delete someone else's entry (YES / NO; one's own can't be). Platinum's records arrive by
  record mixing: here CO-OP's (mp_linkx.c sends the player's 13 entries after the mix record, protocol 74; the friends'
  are sorted in by Platinum's SortRankings), the group being the CO-OP room (its name hashed: the group seed). The
  player's own values: the BATTLE TOWER's best streaks and average (s3d_tower.c), the game's stats (catches, eggs,
  fishing, contest wins and entries, ribbons: SINNOH's contests and tower ribbons now count them too) and the POKéMON
  defeated, counted in battle_script_commands.c's faint handling. "<save>.region" chunk RANK. `mp rankings [add STAT
  VALUE NAME [GROUP]]`; tests sinnoh_rankings, sinnoh_rankings_mix.
- Platinum's party, BAG and trade commands (1.69.2, src/sinnoh/s3d_party.c Sinnoh_PartyCall, `sinnoh SINNOH_PARTY
  (63), OP, A, B`; PARTY_ARG gives the next op an extra value, and its variable for an op that answers in it): ribbons
  (Platinum's ribbon ids; the Gen 3 ones on the POKéMON, the Gen 4 ones in "<save>.region" chunk RIBN), nature, types,
  HIDDEN POWER, contest stats, moves (CANALAVE's move deleter: Emerald's move screen and MoveDeleterForgetMove), EVs,
  footprints (DR. FOOTSTEP: src/data/sinnoh_footprints.h, tools/sinnoh/gen_footprints.py), money and COINS, the
  weather. In-game trades: Platinum's four (KAZZA's ABRA, CHARAP's CHATOT, GASPAR's HAUNTER, FOPPA's MAGIKARP) as
  src/data/sinnoh_ingame_trades.h (tools/sinnoh/gen_trades.py from res/npc_trades; trade.c InGameTrade picks them in
  SINNOH; struct InGameTrade has a language now, FOPPA's German); InitNPCTrade / StartNPCTrade run the game's own trade
  scene (VAR_0x8004 / 8005 set for it and put back). The MINING MUSEUM's fossils (FindFossilAtThreshold,
  GetSpeciesFromFossil: Platinum's fossil table; the menu adds its lines by a text number in a variable:
  AddMenuEntry VAR, SINNOH_MENU_ADD reads both by VarGet). The POKéDEX's language and form detection have no pages in
  the game's POKéDEX: the commands do nothing, the MEISTER's flag still set.
- Converted menus (s3d_scrcmd.c): a line's buffers are filled when it's added (Platinum's AddMenuEntry formats then);
  more than 7 lines make a list that scrolls (Emerald's ListMenu, 6 rows, arrows; its tiles from 0x64 kept below the
  COINS box's 0x141), ShowListMenuRememberCursor keeps the scroll and row in its two variables. Platinum's CURSOR_X in
  a text is the game's CLEAR_TO (build_text.py: the PRIZE EXCHANGE's prices line up).
- The COIN CASE holds 50,000 (Platinum's; MAX_COINS / MAX_COIN_DIGITS 5 in include/constants/coins.h, every region):
  VEILSTONE's PRIZE EXCHANGE (Platinum's script and prices, GetGameCornerPrizeData) sells up to 20,000. The slot
  machine keeps its coins in an s32, its 10,000s digit shown left of the CREDIT panel only past 9,999; roulette's in
  a u16 (TASK_COINS) with a fifth credit digit (SPR_CREDIT_DIG_10000). Tests sinnoh_prize_exchange, sinnoh_slots.
- Platinum's own scripts now for CANALAVE's move deleter, the trade people, the MINING MUSEUM's researcher, the GAME
  CORNER's clerk and FLOAROMA MEADOW's HONEY seller (the stand-ins in data/scripts/sinnoh_places.inc / sinnoh_wild.inc
  are gone; the GAME CORNER's TM64: below). Tests sinnoh_move_deleter, sinnoh_npc_trade, sinnoh_fossil, sinnoh_coins_honey.
- Platinum's SHARD move tutors (ROUTE 212, the SURVIVAL AREA, SNOWPOINT): src/data/sinnoh_tutors.h from
  tools/sinnoh/gen_tutors.py (res/pokemon/move_tutors.json: 38 moves, their RED / BLUE / YELLOW / GREEN SHARD costs and
  tutor; each species' learnset "by_tutor" as a bit mask, Platinum's 493 only). CheckHasLearnableTutorMoves,
  ShowMoveTutorMoveSelectionMenu (the moves it can learn and doesn't know, then EXIT, on the converted menu: s3d_scrcmd.c
  Sinnoh_MenuBegin), CheckCanAffordMove / PayShardCost (the game's SHARDS, items 48-51), ResetMoveSlot (the scripts
  give party slot, move slot, move: SetMonMoveSlot + RemoveMonPPBonus), ShowShardCost / CloseShardCostWindow (the
  costs, Platinum's "RED SHARDS  X 2" lines, menu_entries 273-277). Test sinnoh_move_tutor. GRANDMA WILMA's DRACO
  METEOR and ROUTE 228's three (1.69.3): OpenMoveTutorMenu is Platinum's move-learning screen for one move, here the
  game's move relearner offering only it (move_relearner.c gMoveRelearnerOnlyMove; VAR_0x8004 kept and put back),
  CheckLearnedTutorMove the slot it went in or 0xFF. Tests sinnoh_draco_meteor, relearner (FALLARBOR's, unchanged).
  SNOWPOINT's man (1.69.4): Platinum's "tough words" a day are the game's EASY CHAT TRENDY SAYINGS
  (TryBufferAndUnlockRandomToughWord: easy_chat.c UnlockRandomTrendySaying, as MAUVILLE's old man; -1 when all are
  known; CheckAllToughWordsUnlocked: all 33 known). Test sinnoh_tough_word.
- The GAME CORNER's TM64 (1.69.4): Platinum's clerk gives it for ten straight bonus rounds
  (VAR_CONSECUTIVE_BONUS_ROUND_WINS, SINNOH's 0x51AA: the best of a sitting). The game's slots have no bonus game to
  chain, so the record is the BONUS hits (any 7s: BIG / REG) of one sitting at a machine (slot_machine.c
  bonusesThisSitting, kept in SlotTask_EndGame while in SINNOH); CheckBonusRoundStreak: 10 or more. Test sinnoh_tm64.
- The POKéDEX's FORMS (1.69.4, Platinum's form viewer after ROUTE 218's gate scientist: TurnOnPokedexFormDetection ->
  s3d_legends.c Sinnoh_FormViewerEnable, bit 31 of the UNOWN letters' "<save>.region" chunk UNOF): on UNOWN's page
  SELECT shows the letters seen one at a time (pokedex.c MpDexFormsInput: LEFT / RIGHT, SELECT or B back). The game's
  art has no other forms Platinum's viewer shows. The POKéDEX's foreign-language pages: left out (the user,
  2026-11-03). `mp unownsee L...`, `mp formviewer`; test dex_forms.
- The START menu's POKéMON (1.69.3): Platinum shows it once the starter is saved, so SaveChosenStarter sets
  FLAG_SYS_POKEMON_GET too (before, only a reload's SinnohStarterMenuFlag did); and in every region but HOENN it's
  shown whenever the party has someone (start_menu.c BuildNormalStartMenu). Test sinnoh_platinum_route201 (mp startmenu).
- StartTrainerBattle by a variable: each trainer the file puts in that variable (SetVar VAR, TRAINER_*; a #define
  of it too) compared in turn, each with its own defeat line (the mansion's maids; BufferTrainerName is the game's
  buffertrainername). The BATTLEGROUND's and the POKéMON CENTERs' daily trainers aren't imported yet
  (tools/sinnoh/gen_trainers.py would need them appended after every other id: beaten flags are by id).
- The POKé RADAR (2026-11-01, src/mp/mp_pokeradar.c; ITEM_POKE_RADAR 661, ITEMS_COUNT 662, the DEVON SCOPE's icon):
  SANDGEM LAB's aide gives it after the LEAGUE (flag 0x3D33). It works in any region's tall grass, not on a bike or in
  the water, with a 50-step battery: up to four patches, one at each distance 1-4, rustle (Emerald's tall grass field
  effect, every 40 frames; a shiny patch every 24 with FLDEFF_SPARKLE). field_control_avatar.c CheckStandardWildEncounter
  asks MP_PokeRadar_Step first (before the 4 steps' immunity after a battle): a step into a patch makes the battle
  (wild_encounter.c MP_RadarWildMon: a grass slot's species, SINNOH's radar ones in slots 4/5/10/11 through
  s3d_wild.c Sinnoh_RadarSlot, or the chain's; shiny made with a personality that keeps the nature); while patches
  shake no other grass has an encounter, and 12 steps without one ends it. Beaten or caught (battle_setup.c
  CB2_EndWildBattle -> MP_PokeRadar_BattleEnd) the chain grows and new patches come at once (MP_PokeRadar_Update in
  OverworldBasic); a patch brings the chain's POKéMON 68-98% (the farther, the likelier); sparkling odds
  round(65535 / (8200 - 200 c)) in 65536, chain c up to 40 (1 in 200). Another POKéMON, running, losing, leaving the
  map or a bike ends it. The POKéTCH's TRAINER COUNTER (APP_RADAR, shown with the radar in the bag) draws the chain
  and the best three (Platinum's podium screen; "<save>.poketch" version 3). `mp radar [shiny|charge|find|near D]`;
  test sinnoh_radar.
- Words: SINNOH's people, signs and story are written for this game (in its scripts, MOéMON's words like HOENN's, so
  OPTIONS > CREATURES swaps them back like any text); nothing of Platinum's text is used or shipped (decided
  2026-10-31: the earlier text pack built from the decomp's message banks is gone).
- Not yet: animated textures (prop animations are linked to models in Platinum's code, not its data), billboard props, Platinum's door
  animations, the buildings' people and signs (step 4), speed (about 6 ms a frame), Windows not built with it yet.
- Map edges (1.101.0, the user: raised trees, a black void and white under the trees at every boundary): a matrix
  cell's altitude raises its block by altitude x 8 units (Platinum's land_data.c: MAP_OBJECT_TILE_SIZE / 2), not 16;
  the filler blocks between the maps (header EVERYWHERE: trees, sea, cliffs) take the area (textures, props, lights) of
  their nearest real map (build_pack.py filler_header), since Platinum dresses every block on screen in the area of the
  map the player stands in (EVERYWHERE's own set 0 gave other trees and a white ground). Textures with part see-through
  texels (A3I5 / A5I3: shadows, glass) are drawn after the solid groups like the DS sorts them, and a see-through texel
  of a solid polygon never writes depth (S3dTex.soft): the black ground under FLOAROMA's arch was a shadow drawn first.
- Test: tools/sinnoh/test_poc.sh POKEPLATINUM_DIR [ROM] (the 3D picture against render_ref.py: mean under 8 of 765 a
  pixel, now 2.9; a house's wall; TWINLEAF to ROUTE 201; the ground's heights; with a ROM, its pack the same as the
  decomp's).

## JOHTO's music from HeartGold / SoulSilver
- music/mus_johto_*.kaisong: HGSS's songs (the user's 2SF rip, not in the repository) through Moemon Music Studio's
  command line (tools/kaisong/hgss_johto.py RIP: the track -> song table). They replace JOHTO's own MUS_JOHTO_* songs
  (towns, routes, places, encounters, HO-OH / LUGIA), which only JOHTO plays; JOHTO's songs with no HGSS counterpart
  (MT. SILVER, the UNDERGROUND, CLIFF CAVE, jingles) stay Quetzal's. KANTO keeps FireRed / LeafGreen's.
- JOHTO's own battle and victory songs, MUS_JOHTO_VS_WILD .. MUS_JOHTO_VICTORY_GYM_LEADER (666-677): sound/song_table.inc
  makes each a name of its own for the FireRed / Emerald song it stands in for (`.set`), so a .kaisong of that name
  replaces it in JOHTO only and without one it plays as before. pokemon.c MpRegionBattleBGM picks them in JOHTO (wild,
  trainer, gym leader and ELITE FOUR, CHAMPION, rival = TRAINER_CLASS_QZ_RIVAL, Team Rocket = QZ_TEAM_ROCKET /
  QZ_ROCKET_ADMIN); MP_RegionVictorySong wraps the victory songs (battle_main.c, battle_script_commands.c); battle_setup.c
  MpJohtoBeastSong gives RAIKOU, ENTEI and SUICUNE their own. After adding a song name run tools/kaisong/gen.py (the
  game's name table, src/data/mp_kaisong_names.h; the release runs it) or the game logs "no music called".
- tools/moemon_music/gen_soundfont.py skips comments in voicegroup lines (JOHTO's drum sets name their keys).
- Tests: battle_music_johto (666 from its .kaisong), battle_music_kanto (510, unchanged).

## SINNOH's music
- 127 song slots (include/constants/songs.h MUS_SINNOH_*, 678-804, between the "SINNOH's songs" markers that
  tools/kaisong/sinnoh_songs.py slots writes; sound/song_table.inc names each for an Emerald song with `.set`, as
  JOHTO's battle slots) and music/mus_sinnoh_*.kaisong from the user's Diamond / Platinum rips (sinnoh_songs.py
  convert). Night versions: src/data/sinnoh_night_songs.h (generated) pairs a day slot with <slot>_night;
  overworld.c GetLocationMusic asks S3D_MapMusic on a SINNOH map (S3D_IsSinnohGroup), night = 20:00-4:00
  (MOEMON_S3D_HOUR in tests). Battles on a SINNOH map: pokemon.c MpSinnohBattleBGM, victories MP_RegionVictorySong.
- Tests sinnoh_music, sinnoh_music_night.
- 2026-11-02, from the same Platinum rip (the user's Platinum.zip; never committed, converted with
  `sinnoh_songs.py convert`'s steps): slots 805-815: the BATTLE FACTORY / HALL / CASTLE / ARCADE's own songs (were the
  TOWER's: gen_maps.py MUSIC), the VILLA's audio system (SEQ_PL_AUDIO; its piano, SEQ_PL_PIANO, is the music box slot
  `villa`), the SUPER CONTEST dances of the Master / Ultra ranks by category (s3d_contest_ui.c BeginDance) and a
  Frontier Brain beaten (for the Brains' battles, not made yet).
- 2026-11-06 (1.116.0), the songs no rip had, from Platinum's own sound data: tools/kaisong/platinum_sdat.sh fetches
  pret/pokeplatinum's sound sources at SINNOH's pinned commit (the songs' MIDIs, the banks as text, the wave archives as
  WAVs, and its converter nitrosfx) and builds a small SDAT (~/.cache/moemon/sdat/pl_sound_data.sdat; Platinum's
  sequence numbers kept; nitrosfx points its file table 12 bytes short of each file, which the player allows for);
  Moemon Music Studio's SDAT player (tools/moemon_music/src/rip_sdat.c: `file.sdat#SEQ_NAME`) records them like a 2SF
  rip; `sinnoh_songs.py sdat` writes music/: SONGS_SDAT, slots 827-830 after JOHTO's radio so no song number moves:
  MUS_SINNOH_UNDERGROUND (SEQ_TANKOU: the Underground's map, gen_maps.py MUSIC), MUS_SINNOH_CATCHING_DEMO
  (SEQ_KUSAGASA: ROUTE 202's catching lesson), MUS_SINNOH_OPENING (SEQ_OPENING: ROUTE 201's and the lab's scenes) and
  MUS_SINNOH_MUSIC_BOX (SEQ_PL_TOWN02: the VILLA's music box, SetScenePlayBGMMusicBox). Test sinnoh_music_box.
- The VILLA's furniture scripts (1.116.0): gen_scripts.py referenced() also reads src/sinnoh/*.c, so the scripts SINNOH's
  code runs by label (s3d_gyms.c S3D_Gyms_VillaScript: entries 21-40) are converted; before, the furniture did nothing
  on A. And each piece's own flag (src/data/sinnoh_gyms.h sVillaFlags, gen_gyms.py): SINNOH's flags are numbered in
  name order (tools/sinnoh/ids.py), so FLAG_VILLA_FURNITURE_* aren't in a row; s3d_gyms.c assumed they were, so most
  bought furniture didn't stand there.


## TM51-TM92 (sinnoh-work)
- Diamond, Pearl and Platinum's TMs past Emerald's 50, as items 618-659 (ITEM_TM51..ITEM_TM92) beside TM01-TM50 and
  the HMs: tools/moemon_tms/gen_tm2.py writes include/constants/tms_hms_tm2.h (FOREACH_TM2; TM70 is FLASH_TM =
  MOVE_FLASH, since FLASH is also HM05), src/data/items_tm2.h, src/data/text/item_descriptions_tm2.h (written for this
  game), src/data/item_icons_tm2.h (the TM disc in the move's type colors; BUG's palette is new:
  graphics/items/icon_palettes/bug_tm_hm.pal) and src/data/pokemon/tm2_learnsets.h.
- The TM / HM index: TM01-TM50 0-49, HM01-HM08 50-57, TM51-TM92 58-99 (TMHM_INDEX / TMHM_ITEM / IS_ITEM_TMHM,
  NUM_TMHMS in include/constants/items.h; sTMHMMoves has all 100). Who learns 58-99: gTm2Learnsets (u64 a species,
  bit k = TM(51 + k)), checked by CanMonLearnTMHM / CanSpeciesLearnTMHM, so the generated TM/HM learnsets stay as they
  are. Species 1-493 from Platinum's TM lists (tools/moemon_gen4/gen4_data.json), the newer ones from their teachable
  moves (tools/moemon_gen59/species.json).
- Anything that took TMs as one block now uses those: the BAG's number ("No51"), HM checks (MP_IS_ITEM_HM), the
  daycare's egg moves, BufferTMHMMoveName, ItemIdToBattleMoveId. The TM pocket sorts by number with the HMs last
  (item.c MP_ItemNumberOrder, also mp_bag.c's tie-break) and holds 128 kinds (MP_BAG_TMHM_COUNT; the slots past the
  save block's 64 are in "<save>.bag"). MP_Gen_OfItem: 4. Test tm_new.

## The audit's batch H (1.107.0)
- Case 46: KANTO's 19 POKéMON CENTER 2Fs have the game's own attendants (Common_EventScript_UnionRoomAttendant etc.),
  Quetzal's MPLAYER talk is gone. 66: ROUTE 4's door into Quetzal's empty cave is FireRed's cliff again (the cave map stays,
  unreachable). 89: ROUTE 21's WADE fights FireRed's four Lv 27 MAGIKARP at every GENERATION (mp_region.c sFireRedTeams,
  ahead of the generation tables: case 57 can add every KANTO trainer there) and says FireRed's lines; test kanto_wade
  (`mp foeparty`). 115: INDIGO PLATEAU without its never-shown people, the ABRA teleport man gone after the HALL OF FAME
  (FLAG_QZ_0x11B1), statues readable only in the RUINS as in Crystal, no ICE PATH warning sign. 117: the 7th badge's
  RADIO TOWER news is PROF. ELM's Crystal call (ring, ElmPhoneRadioTowerRocketTakeoverText) instead of a public radio
  alert. 122: VERMILION's construction man and MACHOP on FireRed's dirt lot (171 tiles of Quetzal's market back to
  FireRed's, the MART's door at 29,17 again).
- Cases 124 and 126, on Kai's TRAINER CARD (mp_tcard.c, mp_cardscreen.c): CELADON GAME CORNER's POKéMON printer (¥50,
  NORMAL / BLACK / PINK / SEPIA: MP_TCard_PrintPhoto puts the party on the card's TEAM page, MpCardStyle.tint tints the
  icons as trainer_card.c's LoadMonIconGfx) and FOUR ISLAND's STICKER MAN (MP_TCard_StickerBragFlags /
  StickerManMet / StickerBrag: FireRed's levels for HALL OF FAME, EGGS hatched and link VICTORIES, the same story
  again gets "Hmm..."). The stickers are FireRed's art (graphics/trainer_card/frlg/stickers.png, mp_cardstickers.c) at
  the end of the TEAM page's row; MpCardView.stickers sits in what was padding (the album's records keep their size),
  "<save>.card" format 4 keeps them, friends get them as 2 bytes after the signature (older games ignore them). Test
  kanto_card_photo (`mp tcard info` prints the tint and stickers).

## The audit's batch L (1.111.0)
- **Case 116, Quetzal's HGSS events gone from JOHTO** (strictly Crystal): MAHOGANY's hideout plays Crystal's scenes
  and says Crystal's words (61 lines through restore_words): on B2F the EXECUTIVE and a grunt stop the player, LANCE's
  DRAGONITE breaks in, LANCE takes the grunt and the player battles the EXECUTIVE alone with the whole party
  (`trainerbattle_no_intro` TRAINER_QZ_4223; Quetzal's two-on-two multi battle, QzBackupPartyForOptionBattle and
  special battle 12, is no longer used there); on B3F the EXECUTIVE guards the office in his own uniform (no GIOVANNI
  disguise: object 16 is the EXECUTIVE). ICE PATH has no KIMONO GIRL stuck on the ice (object and trigger removed from
  map.json). HGSS's ROUTE 47 / 48, CLIFF CAVE and the JOHTO SAFARI ZONE were only reachable through CLIFF EDGE CAVE in
  CIANWOOD, whose mouth is walled up (map.bin) and whose FLY spot is gone (qz_region_maps.h); the cave's sign and
  "path under construction" man went with it (the man hidden by FLAG_TEMP_7, set on transition, so no local id
  moves). Hiding a person never removes them from map.json when later local ids are named by scripts.
- **Case 146, CIANWOOD's PHOTO STUDIO** (Crystal's CianwoodPhotoStudio.asm): the doorless house by the GYM has its door
  again (13,51), its sign beside it, and inside (Johto_CianwoodPhotoStudio, group 34 map 126, the OLD WOMAN's house
  layout) the FISHING GURU takes a free photo: the party on the TRAINER CARD's TEAM page (MP_TCard_PrintPhoto, NORMAL
  print), Crystal's words. Tests johto_hideout_studio, story_rocket_lance (rewritten for Crystal's battle).
- crystal_words keeps "mean-looking" whole across a line break (fix_johto_tms.py KEEP_HYPHEN).

- **Case 61, fossils the original way**: CINNABAR's scientist is FireRed's (ExperimentRoom object 2): HELIX FOSSIL,
  DOME FOSSIL and OLD AMBER only, chosen from FireRed's menus (MULTI_FR_HELIX... 238-242, script_menu.h), handed over,
  then "You go for walk a little while!": the lab's entrance moves VAR_QZ_0x510C 1 -> 2 on the way out, VAR_QZ_0x510D
  keeps which fossil (1 HELIX, 2 DOME, 3 AMBER), and the POKéMON comes back at Lv 5 (givemon, the common nickname / PC
  scripts). Which fossils show is what the BAG holds (no FireRed GOT / REVIVED flags: KANTO's fossils come from MT. MOON
  and PEWTER as there). JOHTO's RUINS RESEARCH CENTER has no fossil regenerator: its third scientist and the bookshelf
  say Crystal's words, the fossils on show and the INNER CHAMBER's three fossil balls wear FLAG_KAI_GONE (local ids kept).
  HOENN's and SINNOH's revivers are their own. Test kanto_fossil.
- **Case 58, the in-game trades** (src/data/qz_ingame_trades.h, written by tools/quetzal_port/gen_trades.py ORIGINALS
  over Quetzal's 17 slots; slots 0-3 no map uses): KANTO's nine are FireRed's own (ROUTE 2 MIMIEN, CERULEAN ZYNX with
  FireRed's FAB MAIL as trade.c sIngameTradeMail[3], UNDERGROUND PATH MS. NIDO, VERMILION CH'DING, ROUTE 11 NINA,
  ROUTE 18 MARC, CINNABAR ESPHERE / TANGENY / SEELOR: species, wants, IVs, personality, OTs, items, contest stats);
  JOHTO's four are Crystal's (KYLE's ONIX ROCKY, MIKE's MACHOP MUSCLE, TIM's VOLTORB VOLTY, EMY's DODRIO DORIS for a
  DRAGONAIR; Crystal's DVs as IVs DV * 2 + 1, GOLD / BITTER / PRZCURE BERRY as SITRUS / PERSIM / CHERI) and say
  Crystal's words by dialogue set (data/text/common_1.asm _NPCTrade*: crystal_words maps wStringBuffer1 /
  wMonOrItemNameBuffer to STR_VAR_1, the POKéMON asked for, and wStringBuffer2 to STR_VAR_2, the one offered, which the
  scripts buffer through GetInGameTradeSpeciesInfo before every line). Crystal's EMY only takes a female DRAGONAIR; the
  game doesn't check that. MIKE stays on the DEPT. STORE's 6F. Tests johto_trade_kyle, kanto_trade_zynx.
- **Case 59, the marts**: KANTO's and JOHTO's marts sell their own town's stock (shop.c sMpBaseLists: FireRed's /
  Crystal's) and Kai's own extras by badges (sMpShopExtras, as in every region); Quetzal's badge-count list
  (qz_badge_marts.h) no longer adds its Gen 4+ items on top (it still feeds a clerk Quetzal added, who has no original
  list). MAHOGANY MART is Crystal's: the ROCKETS' pharmacist (local 6, a new object at the counter) sells
  MART_MAHOGANY_1 (TINY MUSHROOM, POKé BALL, POTION) and says "Arrgh… You found the secret stairway…" once LANCE has
  asked for help (VAR_QZ_0x500C 4), the BLACK BELT (2, the grunt Quetzal's scene knocks back: he stays) guards with
  Crystal's words, both gone once the hideout is cleared (14: FLAG_TEMP_2 on transition); the GRANNY (1) sells
  MART_MAHOGANY_2 once the RADIO TOWER is freed (17: FLAG_TEMP_1 until then); LANCE's lines in the scene are Crystal's.
  CHERRYGROVE MART's and AZALEA MART's people say Crystal's lines (POKé BALLS in stock with the POKéDEX, as the
  clerk's list); VIOLET's ELM aide checks the party, not the PC box, says Crystal's full-party line, and asks again
  after a NO (FLAG_JOHTO_REFUSED_TOGEPI_EGG 0x155C); Quetzal's reader there wears FLAG_KAI_GONE. CHERRYGROVE CENTER's
  teacher keeps a line that doesn't promise a COMMUNICATION CENTER (Kai's upstairs is the GARDEN). Test
  johto_mahogany_mart (shop_lists_gen3 / gen9 check the lists).
- **Case 64, OAK's POKéDEX rating and the AIDES**: OAK rates as FireRed (PalletTown_ProfessorOaksLab
  _EventScript_84578D0, from pokefirered data/scripts/pokedex_rating.inc and prof_pc.c): KANTO's seen / owned
  (QzGetPokedexCount with VAR_0x8004 0), FireRed's graded line for every 10 caught (16 texts through restore_words from
  data/text/pokedex_rating.inc), the complete line with MUS_EVOLVED at 150 without MEW (QzIsRegionalDexComplete), then
  the NATIONAL count and HasAllMons (now a special) for FireRed's completion words. The lab's scene, PALLET's NATIONAL
  DEX check and OAK's AIDES (ROUTE 2, 10, 11, 15, 16) count KANTO's dex (VAR_0x8004 0), as FireRed. The POKéDEX
  hand-over says FireRed's "Take these with you." / "received the POKéDEX from PROF. OAK."; Kai still makes it the
  NATIONAL DEX from the start (hoenn_national_dex). Test kanto_oak_rating.
- **Case 97, the Bug-Catching Contest on Crystal's rules** (src/qz_bugcontest.c; Crystal's engine/events/bug_contest
  and the two gates' scripts): TUESDAY, THURSDAY and SATURDAY (MP_JohtoWeekday), once a day (VAR_JOHTO_BUG_CONTEST_DAY
  0x5156 = RTC days + 1); the gate officers ask in Crystal's order (the day, YES, a full party and PC, an EGG first,
  "You'll have to use ..., the first POKéMON", fainted), keep the rest of the party with the CONTEST HELPER, give 20
  SAFARI BALLS for Crystal's PARK BALLS (crystal_words.py says SAFARI BALL in the gates' words; the player's own are
  kept aside) and 20 minutes (MOEMON_BUGCONTEST_FRAMES in tests). One catch is kept: a second asks Crystal's "You
  already caught a .... Switch POKéMON?" (EventScript_QzBugContestSwitch, QzBugContestSwitch). The time up and the
  last SAFARI BALL each have Crystal's ANNOUNCER line. The officers at the park's two ways out stand in for the gates'
  "You still have N minute(s) left. Do you want to finish now?" (QzBugContestMinutesLeft). Five of Crystal's ten
  contestants come each day (PickContestants), shown in the park (map.json objects 29-38, FLAG_TEMP_11 + n set by
  QzBugContestSetupPark for the absent) with Crystal's lines, and stand in a line at the judging; each brings one of
  their three catches with its base score + 0-7, the player's catch scored by Crystal's ContestScore (4 x max HP, the
  other stats, DV bits from the IVs, HP / 8, a held item). Crystal's results words; SUN STONE / EVERSTONE / SITRUS
  BERRY (GOLD BERRY) / ORAN BERRY (BERRY); a prize that doesn't fit is kept by ROUTE 36's officer for today
  (VAR_JOHTO_BUG_CONTEST_PRIZE 0x5157, Crystal's EVENT_CONTEST_OFFICER_HAS_*). The catch joins the party or goes to
  the PC (Crystal's party-full line); the lead keeps its EXP. Crystal's explanation sign on the ROUTE 35 room's poster.
  Not carried over: the START menu's PARK BALL / timer box, and the contestants' after-contest lines in ROUTE 36's
  gate (the judging is in the park here). Tests qz_bugcontest, johto_bugcontest_crystal.
- **Case 141, BUENA's PASSWORD** (src/mp/mp_buena.c; Crystal's maps/RadioTower2F.asm, engine/events/buena.asm,
  buena_menu.asm, data/radio/buenas_passwords.asm, data/items/buena_prizes.asm): the radio's BUENA (10.5, 6 PM to
  midnight) picks the day's password from Crystal's eleven groups of three when she says it (VAR_JOHTO_BUENA_PASSWORD
  0x5159, FLAG_DAILY_JOHTO_BUENA_PASSWORD 0x93A: Crystal's DAILYFLAGS2_BUENAS_PASSWORD_F, which is also "you heard the
  show today"). BUENA on RADIO TOWER 2F: the BLUE CARD (key item 744, ITEM_BLUE_CARD; FLAG_JOHTO_MET_BUENA 0x155D) the
  first time; after 6 PM, once the show was heard, she asks (her song plays), the player steps to the microphone and
  picks from the group's three (MULTI_BUENA_PASSWORD 243, STR_VAR_1..3); right is one point (VAR_JOHTO_BUENA_POINTS
  0x5158, up to 30), once a day either way (FLAG_DAILY_JOHTO_BUENA_PLAYED 0x93B); "HELP" during the takeover. The
  receptionist beside her (object 9, FLAG_QZ_0x1098 like the tower's other civilians) is Crystal's prize desk: a points
  box, the nine prizes in a scrolling list (SCROLL_MULTI_QZ_DYNAMIC), "Is that right?", not enough points / no room.
  Not carried over: BUENA's phone number and calls (BUENA isn't on this game's POKéGEAR phone). On the way: FireRed's
  fossil menus (case 61) had taken menu numbers 240-242 from Crystal's EARL / tutor / bargain menus; Crystal's start at
  248 now and a repeated number in sMultichoiceLists is a compile error. Test johto_buena (waitfor scrollmenu).
- **Case 62, KANTO's SAFARI ZONE as FireRed's** (pokefirered data/maps/FuchsiaCity_SafariZone_Entrance, data/scripts and
  data/text safari_zone.inc): the entrance is FireRed's script on the game's own SAFARI engine: the three triggers in
  front of the counter, "For just ¥500..." with the money box, 30 SAFARI BALLS, the walk in, and FireRed's 600 steps
  (safari_zone.c EnterSafariMode: 600 in KANTO, 500 elsewhere). VAR_KANTO_SAFARI_SCENE 0x515A is FireRed's
  VAR_MAP_SCENE_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE: 1 walked out after time / balls ran out, 2 in the park ("leave
  early?" on coming back), 3 out of balls mid-battle. data/scripts/safari_zone.inc branches on SafariZone_InKanto: the
  game ends at FUCHSIA's gate with FireRed's PA lines. Every sign and rest-house line in the four areas and the SECRET
  HOUSE is FireRed's again (restore_words, by position: the maps are FireRed's). Test kanto_safari (mp safari info).
- **Case 60, the original games' legendaries only** (the user's rule, 2026-11-04): in JOHTO and KANTO, Gens 5-9's
  legendaries and mythicals (and later forms of older ones) never stand on the maps: qz_specials.c NotOriginalLegend
  hides their sQzStatics entries for good, mp_region.c MP_Gen_ObjectHidden every sQzLaterObjects one; MOEGATCHA
  pulls are their only source. JIRACHI (HOENN's), MANAPHY and PHIONE (SINNOH's) joined sLegendHome, so they are
  foreign here; Quetzal's SUICUNE by the LAKE OF RAGE is hidden (Crystal's waits at TIN TOWER: case 139). Kept: the
  originals (FireRed's birds, MEWTWO, NAVEL ROCK, BIRTH ISLAND; Crystal's LUGIA, HO-OH, CELEBI, the roaming beasts)
  and MEW, KANTO's own mythical. Tests legend_gate, region_later_mons (rewritten for the rule), johto_legends_original.
- **Cases 65 and 139, JOHTO's legendary story as Crystal's** (pokecrystal maps DanceTheater, WiseTriosRoom,
  EcruteakTinTowerEntrance, TinTower1F, TinTowerRoof, WhirlIslandLugiaChamber, RadioTower5F, PewterCity, Route36):
  Quetzal's HGSS-style KIMONO GIRL chain is gone (the ROCKET at the theater and the GYM's wait for it, the rival's scene
  in ECRUTEAK, ZUKI in VIOLET and NAOKO in ILEX, ELM's errands, the Lv 48 rematches, the girls' dances, the TIDAL BELL).
  The DANCE THEATER: five ordinary KIMONO GIRLS (Crystal's Lv 17 Eeveelutions: mp_region.c sCrystalPlainTeams, default
  moves) and the old man's HM03 once all five are beaten (EventScript_GiveHmOnce, FLAG_QZ_0x1006). The RADIO TOWER's
  director gives the CLEAR BELL. ECRUTEAK's GYM opens once the beasts are released (FLAG_QZ_0x10A9 only). Quetzal's
  geography is HGSS's (entrance, WISE TRIO's room, the way north to TIN TOWER), so Crystal's gates sit on it: the
  entrance sage lets FOG BADGE holders by until the RADIO TOWER falls, then wants the CLEAR BELL
  (FLAG_JOHTO_RANG_CLEAR_BELL); in the WISE TRIO's room (three trainers TRAINER_JOHTO_SAGE_GAKU / MASA / KOJI 1661-1663,
  src/data/trainers_kai_johto.h, KAI_SAGE in trainers.h) the sage turns players without the bell back, KOJI battles
  and steps aside (FLAG_JOHTO_KOJI_ALLOWS_PASSAGE). TIN TOWER 1F (VAR_TEMP_1 on frame): the player walks in, RAIKOU and
  ENTEI (if not caught) jump away, SUICUNE Lv 40 battles (FLAG_JOHTO_FOUGHT_SUICUNE; beaten, it stands there again a
  day later: src/mp/mp_johto_legend.c MP_JohtoLegendAfterBattle, FLAG_JOHTO_TIN_SUICUNE_GONE), EUSINE and the trio come
  in. After the LEAGUE, with all three beasts owned (MP_JohtoBeastsCheck, party or PC), the sage by the stairs gives the
  RAINBOW WING and the stairs appear (setmetatile 9,4 0x238 / 0x320). HO-OH (roof) and LUGIA (WHIRL ISLANDS) are the
  static encounters' objects (FLAG_JOHTO_HO_OH_OBJ / LUGIA_OBJ), out only with their wing, Lv 60. PEWTER's old man
  (Crystal's, added to FireRed's PEWTER) gives the SILVER WING once JOHTO's LEAGUE is beaten (a key item: it travels).
  SUICUNE's chase is Crystal's loop: CIANWOOD (after the BURNED TOWER; EUSINE's battle the first time only), ROUTE 42,
  ROUTE 36 (new sighting, FLAG_TEMP_11), CIANWOOD again... until TIN TOWER (VAR_QZ_0x502D 1/2/3, 9 = over). Not
  carried over: the DANCE THEATER's RHYDON (no sprite). Tests johto_dance_theater, johto_wise_trio, johto_wings,
  johto_suicune_chase.
- **Case 57, the original games' trainer teams**: KANTO's trainers fight FireRed's teams, JOHTO's Crystal's, unless the
  GENERATION's modern teams are on (5+): src/data/qz_original_teams.h from tools/quetzal_port/gen_original_teams.py
  (pokefirered trainers.h / trainer_parties.h, pokecrystal parties.asm + dvs.asm: each class's DVs as the trainer IV),
  read by mp_region.c TrainerDataFor (OriginalTeam, a binary search by trainer number) after RED / BLUE / the ELITE FOUR
  rematch and before the GENERATION's teams. Pairing: KANTO's maps are FireRed's, so a trainer object is FireRed's on the
  same cell (443); one fought from a script only (ELITE FOUR, GIOVANNI, grunts) is FireRed's of the same name in the
  same map's scripts. JOHTO by name on the same map (MAP_ALIAS joins Quetzal's merged maps: the LIGHTHOUSE's floors,
  BLACKTHORN's GYM...), Quetzal's QzUseAltGymLeaderTeam copies take the same team, SILVER is Crystal's RIVAL with
  TOTODILE (MP_Region_TrainerData swaps the line), the ROCKET executives by EXECUTIVES, then a name only one Crystal
  trainer has (251). Unpaired (Quetzal's or HGSS's own: ROUTE 47, ETO, MAXIE / ARCHIE...) keep Quetzal's. VIOLET's and
  ECRUTEAK's GYM guides say Crystal's words again. Tests johto_crystal_teams, kanto_firered_teams (GEN 3).
- **Cases 17 and 24, FireRed's VS SEEKER** (pokefirered src/vs_seeker.c; src/mp/mp_vsseeker.c): the VERMILION POKéMON
  CENTER woman gives it with FireRed's words (FLAG_QZ_0x2176; Quetzal's ABILITY PATCH lines over a PP MAX are gone).
  Its battery charges over 100 steps in the BAG (VAR_KANTO_VS_SEEKER 0x515B, battle_setup.c IncrementRematchStepCounter);
  used (BAG or registered: item_use.c ItemUseOutOfBattle_VsSeeker) it beeps three times and every trainer in view
  (FireRed's 7 x 5 cells around the player) answers: FireRed's "!" not battled yet, "X" not now, "!!" with a walk in
  place for a rematch (70%, the same answer for a trainer's second object). The "X" and "!!" bubbles are FireRed's
  emoticons drawn in the game's bubble style (graphics/field_effects/pics/emotion_x.png, emotion_double_exclamation.png;
  trainer_see.c MP_StartVsSeekerIcon). Answers last 100 steps or until the map changes (RAM only, as FireRed clears them
  on every map load). The trainers' scripts were FireRed's already: battle_setup.c asks mp_vsseeker.c for KANTO's
  trainers in ShouldTryRematchBattle, TRAINER_BATTLE_REMATCH (the tier: FireRed's GetNextAvailableRematchTrainer +
  TryGetRematchTrainerIdGivenGameState, gated by the VS SEEKER, CELADON's and FUCHSIA's fly points 0x2234 / 0x223E, the
  LEAGUE and SEVII's network machine), IsTrainerReadyForRematch and the win (the tier's own "beaten" flag, 0x3400-0x3481,
  as FireRed's tier trainers have; a tier that repeats the first team reads the trainer's flag). The 221 trainers' tiers
  are sKantoRematches in src/data/qz_original_teams.h (gen_original_teams.py). Ready trainers wait to be talked to (in
  FireRed they raise a hand; no such frames here, so they stand as they were). Not carried over: the player's
  holding-up-the-device animation (the beeps play instead). Test kanto_vs_seeker (mp vsseeker [yes]).
- **Case 10, KANTO's TRAINER TOWER as FireRed's** (pokefirered src/trainer_tower.c, data/scripts/trainer_tower.inc and
  the TRAINER TOWER maps' scripts; src/mp/mp_trainer_tower.c, data/scripts/kanto_trainer_tower.inc). SEVEN ISLAND's
  door opens again (FireRed's warp at 58,7; Quetzal's "Under construction" blocker removed). The LOBBY receptionist
  asks YES / NO / INFO and SINGLE / DOUBLE / KNOCKOUT / MIXED (Quetzal's menus MULTI_QZ_0x84 / 0x81, FireRed's own),
  heals the party and starts the TIME ATTACK clock. FireRed's four e-Reader-free challenges of eight floors are
  src/data/kanto_trainer_tower.h (tools/quetzal_port/gen_trainer_tower.py from trainer_tower_sets.c): its trainers'
  names, easy chat words and teams (built at the party's top level, two or one of each pool by floor, as FireRed's
  BuildEnemyParty). FireRed's facility classes become KANTO trainers of the same class (picture first: PSYCHIC_F,
  SWIMMER_M...) for the class, picture, encounter music and the overworld sprite they stand as (a pair's second
  sprite from the pair's second object). Each floor swaps in its challenge's layout on transition (FireRed's 16
  DOUBLES / KNOCKOUT layouts imported: LAYOUT_KANTO_TRAINER_TOWER_nF_DOUBLES / _KNOCKOUT, the same tilesets; the floor
  index comes from the map, never the layout). The battles are Emerald's TRAINER HILL type, whose trainer_hill.c
  hooks ask MP_TrainerTower_InBattle first (class, name, picture, words, music; no EXP, money or stolen items, as
  FireRed's TRAINER TOWER type); a forfeit counts as a loss. What FireRed keeps in SaveBlock1 lives in vars:
  VAR_KANTO_TT_STATE 0x515C (challenge, spoke to the OWNER, time checked, lost, a prize bit per challenge),
  VAR_KANTO_TT_FLOORS 0x515D, the clock 0x515E-F (the VBlank counter points straight at it; re-armed after a battle
  moves the save, as FireRed's InitTrainerTowerBattleStruct does, and stopped on SEVEN ISLAND's grounds:
  MP_TrainerTower_Leave) and the four best times 0x5160-0x5167 (0 reads as 59:59.99). The OWNER on the roof gives the
  challenge's prize once (FireRed's put-away line names the BAG's own pocket) and records a new best time; the LOBBY's
  Time Board shows the four (FireRed's results window). Words: restore_words.txt (21 lines). Test kanto_trainer_tower
  (`mp ttower`): the door, both menus, a won floor, the OWNER's prize and record, the board, a DOUBLE and a KNOCKOUT
  floor.
- **Case 37, JOHTO's BATTLE TOWER as Crystal's** (pokecrystal engine/events/battle_tower/, maps/BattleTower*.asm;
  src/mp/mp_johto_tower.c, data/scripts/johto_battle_tower.inc). ROUTE 40's north gate (Johto_Route40TrainerHillGate,
  Crystal's ROCKER and TWIN in it) leads to the tower's grounds (Johto_BattleTowerOutside 35.123: a 20x23 crop of the
  BATTLE FRONTIER's east side, LAYOUT_JOHTO_BATTLE_TOWER_OUTSIDE; Crystal's people and sign), then the 1F (35.124),
  the ELEVATOR, the HALLWAY and the BATTLE ROOM (35.125-127: Emerald's own BATTLE TOWER layouts, no warp events: the
  scripts warp). The map section is BATTLE TOWER (johto_map_sections.h; import.py). The receptionist asks Challenge /
  Explanation / Cancel (MULTI_KAI_BATTLE_TOWER), checks Crystal's rules (three POKéMON, all different, no EGGS, no two
  holding the same item: VAR_TEMP_2-5 say which failed), saves, offers the level groups (L:10-L:40, L:10-L:100 once
  the JOHTO LEAGUE is beaten: gQzScroll's dynamic menu) and checks the levels and Crystal's ubers under L:70 (MEWTWO,
  MEW, LUGIA, HO-OH, CELEBI). Seven opponents in a row: Crystal's 70 BATTLE TOWER trainers and its ten groups of 21
  POKéMON (src/data/johto_battle_tower.h, tools/quetzal_port/gen_battle_tower_gsc.py: DVs as IVs, stat experience as
  EVs; Crystal's classes as JOHTO trainers of the class, BIKER and GUITARIST from KANTO's, TEACHER as a BEAUTY), three
  each, none repeated in a run; their greeting / loss / win lines are Crystal's 25 men's and 15 women's sets. The
  battles are the TRAINER HILL type through trainer_hill.c's MP_JohtoTower_InBattle (SET style, JOHTO's trainer
  music); the party is healed after each. Between battles: Next / SAVE and end the session (a save and a reset, as
  Crystal) / Cancel. Seven wins give Crystal's prize: five of HP UP, PROTEIN, IRON, CARBOS or CALCIUM. State in
  VAR_JOHTO_BT_STATE 0x5168 (Crystal's BATTLETOWER_* states, group, beaten, explained) and 0x5169-0x516C (trainers
  met this run). Words: restore_words.txt (39 lines; crystal_words.py now maps wcd49 / wStringBuffer2 to STR_VAR_1 /
  STR_VAR_2). Test johto_battle_tower (`mp jtower`; the harness's `mp pinhp FOE MINE` holds HP every frame): the gate,
  the grounds, the receptionist's flows, L:10, the elevator to the BATTLE ROOM, a won battle, the challenge cancelled.
## The audit's batch K (1.110.0)
- **Case 106, MT. SILVER and RED**: the VICTORY ROAD gate's BLACK BELT (FLAG_QZ_0x105E, worked out on every visit by
  mp_region.c MP_MtSilverOpen) lets trainers by only with JOHTO's and KANTO's 16 BADGES (Crystal's EVENT_OPENED_MT_SILVER).
  RED (Johto_SilverCaveSummit_EventScript_Red, both SUMMIT maps) says Crystal's words, fights Crystal's team
  (sCrystalTeams, custom moves, every GENERATION), gives nothing, leaves, and the credits roll (QzAfterCreditsReset);
  he's back on the next climb, as in Crystal. MT. SILVER's POKéMON CENTER has Crystal's granny again. Test johto_red.
- **Case 113, LAKE OF RAGE and ROUTE 42**: LANCE says Crystal's words (he asks for help himself, no "this man here",
  no DRAGONITE) and flies off when you agree; no rain at the lake; its four trainers come once the ROCKETS' hideout is
  cleared (FLAG_JOHTO_HIDE_LAKE_CIVILIANS 0x155B, worked out on entering from VAR_QZ_0x500C >= 14). ROUTE 42's SUICUNE
  waits only after the CIANWOOD sighting (VAR_QZ_0x502D 2; FLAG_QZ_0x10B9 set / cleared on entering) and just flees:
  EUSINE's three lines there were Quetzal's. Test johto_lake_lance.
- **Case 110, BLACKTHORN's gates**: the SUPER NERD stands in the GYM's door until the RADIO TOWER is freed (VAR_QZ_0x500C
  17, RadioTower5F) instead of until 7 badges, with Crystal's three lines; the DRAGON'S DEN elder refuses until CLAIR is
  beaten (VAR_QZ_0x5010 0: the refusal and its trigger waited for a 1 nothing set, so the DEN was open from the start);
  the black belt's "weird radio" line before the RADIO TOWER; the GYM guide's Crystal words (no FAIRY talk).
  Test johto_blackthorn_gates.
- **Case 130, KANTO's ELITE FOUR rematches**: the rooms' rematch words and FireRed's stronger teams come once SEVII's
  network machine is fixed (FLAG_QZ_0x220A, FireRed's FLAG_SYS_CAN_LINK_WITH_RS), not right after the first HALL OF
  FAME. The teams are FireRed's sParty_EliteFour*2 / sParty_ChampionRematch* (src/data/mp_frlg_rematch.h from
  tools/moemon_starters/frlg_rematch.py), read by mp_region.c TrainerDataFor for 8602-8605 and BLUE's three CHAMPION
  versions 8630-8632. Test kanto_e4_rematch.
- **Case 125, TWO ISLAND's JOYFUL GAME CORNER** runs FireRed's games again: the attendant (FireRed's
  JoyfulGameCorner_EventScript_MinigameAttendant, multichoice MULTI_WIRELESS_MINIGAME) asks POKéMON JUMP or DODRIO BERRY
  PICKING and opens the co-op minigame lobby for it (mp_minigame.c MP_Minigame_HostJoyful: GAME_JUMP / GAME_DODRIO);
  the man beside him explains the rules (InfoMan2), FireRed's words. The games are Emerald's own pokemon_jump.c and
  dodrio_berry_picking.c talking to friends through BERRY CRUSH's MP_Crush_* stand-in (macro block after the includes,
  as in berry_crush.c; no Wireless Adapter sprite); each player plays with the first POKéMON in the party that the game
  allows (MinigameMon; none: the lobby answers ANS_NOMON). The stand-in's queues are emptied when the lobby launches the
  game (Launch), never when the game's screen opens: a friend's game can start a frame sooner and its first block came
  in before the old clear wiped it (DODRIO waited forever on a black screen). DODRIO also needed a NULL guard in
  SetGfxFuncById. `mp joyful N` hosts one from the debug console. Tests joyful_jump, joyful_dodrio.

## The audit's batch J (1.109.0)
- **Case 45, JOHTO's leaders after the League**: see "JOHTO's gym leaders after the League" (they stay in their gyms).
- **Case 88, SAFFRON's POKéMON TRAINER FAN CLUB** is FireRed's (its scripts and 39 lines through restore_words,
  FireRed's sign): src/mp/mp_fanclub.c is FireRed's trainer_fan_club.c with its record in KANTO's vars
  (VAR_KANTO_FANCLUB_FANS = FireRed's struct: bit 7 "got first fans", fans in the high byte; _TIMER, _SCENE) and the
  four later members' flags FLAG_KANTO_HIDE_FANCLUB_* (0x1551-0x1554). The club's ON_TRANSITION calls MP_FanClub_Enter:
  before KANTO's League the four stay away; after it, FireRed's game clear (three fans, the first meeting), so saves
  past the League get it on their first visit. Fans come from battles against friends (mp_battle.c
  MP_FanClub_AfterPvp: FireRed's link battles) and leave with play time at five or more. The trainers the members talk
  about are the friends battled most (mp_tcard.c MP_TCard_PvpRival, FireRed's link records), else the rival, LT. SURGE
  and KOGA. FireRed's POKéMON JOURNAL (BRUNO) on the rack after the League. Quetzal's hint people are gone (some
  described things Kai hasn't got: DexNav, PRIMEAPE's evolution). Test kanto_fanclub.
- **Case 47, the DAY-CAREs** (Quetzal's "DAY CARE through the PC" and its incense shop are gone):
  - ROUTE 5's is FireRed's one-POKéMON DAY-CARE (its scripts and words): its own slot, daycare.c sRoute5DayCareMon,
    a step for each of the player's (ShouldEggHatch), kept in "<save>.region" as chunk R5DC; specials
    PutMonInRoute5Daycare etc. as FireRed names them. Test kanto_route5_daycare.
  - FOUR ISLAND's lady and the old man outside are FireRed's, on the game's DAY CARE pair (ROUTE 117's: one pair seen
    from every DAY CARE). Test kanto_fourisland_daycare.
  - JOHTO's is Crystal's (engine/events/daycare.asm turned into scripts, its words from common_1 / common_2): the MAN
    (who gives the ODD EGG first) and the LADY each raise one POKéMON of the pair; which slot is whose is a bit in
    VAR_JOHTO_DAYCARE_OWNERS (0x5041), kept right when slots are filled or shifted (StorePokemonInEmptyDaycareSlot,
    ShiftDaycareSlots). With an EGG the MAN waits on ROUTE 34 by the side door (MP_JohtoDaycare_Flags on both maps'
    ON_TRANSITION) and walks back in after. The two POKéMON walk in ROUTE 34's yard as Crystal's do: invisible map
    people 21 / 22 (FLAG_JOHTO_HIDE_DAYCARE_MON_1 / _2) with the POKéMON's follower picture on them
    (src/mp/mp_daycareyard.c, after the camera in overworld.c), and Crystal's lines when talked to (how they get on,
    from the game's compatibility). The couple stand facing each other in the house, Crystal's bookshelves too.
    Test johto_daycare.
  - money.c IsEnoughForCostInVar0x8005 returns u16: specialvar reads 16 bits and a bool8 left the upper byte unset on
    PC, so a DAY CARE could say "not enough money" with plenty (ROUTE 117's too).
- **Case 112**: the ELITE FOUR, LANCE (with MARY and OAK), the HALL OF FAME and CLAIR say Crystal's words on every run:
  Quetzal's "welcome back" branches on FLAG_QZ_0x11CA are gone, and their scripts with them
  (tools/quetzal_port/drop_dead_labels.py MAP: drops blocks nothing names and nothing falls into).

## The audit's batch I (1.108.0)
- Cases 25 / 71: CELADON DEPT. STORE is FireRed's: the directory, floor signs and people's lines (restore_words), one
  list per clerk with "May I help you?" (2F items + TMs, 4F POKé DOLL / mail / stones, 5F X items + vitamins) and
  no section menus; Kai's newer items ride on those lists in src/shop.c (HGSS balls at the 2F items clerk, battle and
  gimmick items at 5F's, training items and curios at the vitamins clerk); Quetzal's 3F shop and berry / herb lists are
  gone (every item still somewhere: item_audit.py).
- Case 74: FireRed's CYCLING ROAD slope (bike.c CyclingRoadSlope): on CELADON's metatiles 800-850 (FireRed's
  MB_CYCLING_ROAD_PULL_DOWN, lost in the port's behaviors) the bike rolls south unless B is held; any other way is
  ridden slowly. Test kanto_cycling_slope.
- Case 96: GOLDENROD DEPT. STORE's directory and floor signs are Crystal's, its shoppers too (2F youngster and
  gentleman, 3F super nerd and rocker, 4F bug catcher added; 4F GAMEBOY KID and 5F lass in Crystal's words), B1F's
  BURN HEAL. The roof keeps Quetzal's drawing (no binocular or doll machine art to hang Crystal's lines on).
- Case 120: VIRIDIAN's OLD MAN catches a WEEDLE to show how (battle_setup.c MP_KantoCatchingTutorial, FireRed's back
  picture from tools/quetzal_port/gen_oldman_back.py -> graphics/moemon/oldman_back.bin), then FireRed's advice; no
  TEACHY TV (the user's call). Test kanto_oldman_catch.
- Case 156: JOHTO's SAFARI ZONE gate clerks: the weather clerk sells the terrain seeds he talks about; the modern items
  clerk has GENERATION 5's held items and sells nothing below GENERATION 5 (special MP_Gen_CapNow).

## TM93-TM139 (1.106.0: RED / BLUE's and Crystal's TMs)
- The user's rule: a TM number keeps its Emerald / Platinum move; a RED / BLUE or Crystal TM with another move on the
  same number gets a new slot after the last TM; a move that is a TM or HM here already (on any number: SWORDS DANCE,
  ROCK SMASH = HM06, PSYCH UP, ENDURE, SWAGGER, SLEEP TALK, DREAM EATER, THUNDER WAVE, EXPLOSION, ROCK SLIDE,
  SUBSTITUTE) gets none. 47 new TMs, items 697-743 (ITEM_TM93..ITEM_TM139), in Gen 1 then Gen 2 order by number:
  tools/moemon_tms/gen_tm3.py (`python3 -I tools/moemon_tms/gen_tm3.py POKEAPI_CSV_DIR POKERED_DIR POKECRYSTAL_DIR`)
  writes include/constants/tms_hms_tm3.h (FOREACH_TM3), src/data/items_tm3.h, item_descriptions_tm3.h, item_icons_tm3.h
  (CURSE's disc in GHOST's colors: the ??? type has none) and src/data/pokemon/tm3_learnsets.h (gTm3Learnsets, u64,
  bit k = TM(93 + k): RED / BLUE / Crystal's TM lists, Emerald's tutor lists and PokeAPI's teachable moves).
- The index: TM93-TM139 are 103-149 after ROCK CLIMB / DEFOG / WHIRLPOOL (TMHM_INDEX_TM3); TMHM_INDEX / TMHM_ITEM /
  IS_ITEM_TMHM take the new range first; the BAG shows three digits from 100; the TM pocket holds 160 kinds
  (MP_BAG_TMHM_COUNT) and sorts TM93 on after TM92, the HMs last. MP_Gen_OfItem: 0 (every GENERATION).
- Where (items stay in their region, so each region has its own): JOHTO, Crystal's places: the leaders (FALKNER TM122
  MUD-SLAP, BUGSY TM138 FURY CUTTER, CHUCK TM94 DYNAMICPUNCH, PRYCE TM111 ICY WIND, CLAIR TM118 DRAGONBREATH at the
  DRAGON SHRINE; their words name the new numbers: crystal_words.py renumber_tms), ILEX FOREST's HEADBUTT man (TM96,
  FLAG_JOHTO_GOT_TM_HEADBUTT; then GOLDENROD 5F sells it too), ROUTE 34's ILEX gate teacher (TM108 SWEET SCENT), ROUTE
  31's sleepy man for KENYA's MAIL (TM139 NIGHTMARE), MOOMOO FARM for healing MILTANK with seven BERRIES (TM109 SNORE;
  VAR_QZ_0x501B counts 0-4, 6, 7 and 5 is healed, so Quetzal-era saves stay healed), GOLDENROD DEPT. STORE 5F (TM132,
  TM136, TM123; shop.c sMpBaseLists, HEADBUTT added in MP_ShopItems), balls (ROUTE 35 TM99 ROLLOUT, UNION CAVE B1F TM128
  SWIFT, MT. MORTAR 2F TM130 DEFENSE CURL with Crystal's other five balls, LAKE OF RAGE TM134 DETECT, DARK CAVE TM109
  SNORE). KANTO: CELADON DEPT. STORE 2F's TMs clerk sells every RED / BLUE TM that got a slot plus Crystal's two KANTO
  ones, CURSE and ZAP CANNON (sMpKantoOldTms). fix_item_balls.py leaves TM balls alone.
- Tests tm_gen12 (the pocket, teaching), johto_tm_gifts, shop_lists_gen3 / gen9 (tools/test/check_shop_lists.py);
  tools/moemon_gen59/item_audit.py counts them.

## The TRAINER CARD, the BADGE CASE (1.65.0; one card for every region since 1.66.0)

- **Records** (`src/mp/mp_tcard.c`, `include/mp_tcard.h`): "<save>.card" (format 3; MP_TCard_Forget on a save file
  switch; format 2 files are read and get the default look). The save never changes: a region's badges are its flags
  (mp_region.c MP_Region_BadgeFlag). A badge flag seen set for the first time is a badge just won, whatever script set
  it (MP_TCard_Update, twice a second on the map): its date (the PC's clock), the lead POKéMON, the friends of the co-op
  battle that ended within 10 minutes before (captured while MP_Coop_SeatCount() > 1). Badges had when the file is
  first made are "before records". Format 3 adds the card's look (struct MpCardStyle), the showcase POKéMON
  (MpCardShowcase; its pad byte = chosen on MY CARD, else the party's first is shown), the signature (192x64, a bit a
  pixel, row by row, the lowest bit leftmost) and the play time in each region (counted once a second, saved every
  5 minutes).
- **Polish** is Platinum's (pret/pokeplatinum include/trainer_case.h, trainer_case_badge_dirt.c, applications/
  trainer_case/main.c): 140 when won, 10 less a day (the PC's own local date, never the room host's shared clock:
  MP_ClockShift's rule), FILTHY < 100 <= DIRTY < 140 <= CLEAN < 170 <= 2 SPARKLES < 190 <= 4 SPARKLES <= 199;
  Platinum's rubs per point by level {1, 3, 4, 15, 15}. OPTIONS > GAME > BADGE FADING PLATINUM / SLOW (a third: 10 every
  3 days) / OFF, per save (in the card file). Tests: `mp tcard days N`, `mp tcard rub R B N`, `mp tcard style D A F P H`.
- **The BADGE CASE** (`src/mp/mp_badgecase.c`): SELECT on the card. A 480x320 picture of its own like a VS fight's
  (display.c: MP_BadgeCase_Canvas after Fight_Canvas; sdl2.c ScreenStep: MP_BadgeCase_Step, the game waits), drawn
  with tcg_gfx at scale 2 for the case and text and scale 1 for the badges. Badge art: PokeAPI's official artwork at a
  pinned commit, its white stroke taken off (`tools/moemon_badges/build_badges.py` -> graphics/moemon/badges/
  badges.bin, built in by mp_badge_data.c's .incbin), 64 px in a tray and 128 px up close; dirt is the badge's colors
  turned toward brown plus a grime texture made from its alpha (value noise and specks), sparkles are drawn stars.
  Moving over the tray is silent; A on a badge chimes and opens it up close. Up close, A chimes (SE_NOTE_G turned by
  m4aMPlayPitchControl: an octave down when filthy to an octave up at 199) and A held while either stick goes round
  polishes: a rub every 30 degrees (Gamepad_Sticks, atan2 of the stick pushed further; the D-Pad's quarter turns and
  the mouse circling the badge count too). Each rub rumbles by how dirty it is; a new level glints, rumbles harder and
  spins the badge (its width as a cosine; an idle spin every 5 seconds from CLEAN up). Closing waits for the buttons to
  be let go. A friend's case (MP_BadgeCase_OpenView) is looked at, not polished.
- **The card** (`src/mp/mp_cardscreen.c`): one design for every region, shown over the game's card for the player's
  own card and a friend's with the add-on (trainer_card.c OpenCardScreen in Task_TrainerCard's state 7, before the
  fade: the game's card never shows; the Union Room's and the Cable Club's cards stay the game's). It closes by fading
  to black (white back to the FRONTIER PASS) and stays so (MP_CardScreen_Hide from CloseTrainerCard) while the game's
  card fades out behind it. A 480x320 picture like the BADGE CASE's: the card drawn flat into a 456x288 texture, then
  tilted in perspective as a grid of triangles (SDL_RenderGeometry) by the right stick or the mouse pointing at it
  and turned over between pages; nothing else moves it (no idle sway, the holo follows only the tilt), and let go it
  settles flat (test card_still). The trainer picture is read from the game card's window (WIN_TRAINER_PIC's
  pixels and BG palette 8): every LOOK as the game draws it.
- **The designs**: Pokemon Battle Revolution's Battle Pass designs (the user's upload, docs/user_images/63.zip, as
  graphics/moemon/cards/passes/*.png; `tools/moemon_cards/build_passes.py` -> passes.bin "MPAS", built in by
  mp_pass_data.c's .incbin), decoded with stb_image and resampled to the card's size (premultiplied bilinear); a
  design named "recolorable" turns to any hue (MY CARD > HUE, a rotation of each pixel's hue). The card's color never
  follows achievements: it's the look chosen on MY CARD.
- **The grid** (the user's rule: the RENTAL PASS BLUE pass is the reference, docs/user_images/64.png): every design
  shares its elements in 340x214 pixels: a 3-pixel bevel, the BATTLE PASS label at (233..323, 9..20), the P emblem at
  (8..72, 170..208), the notch in the right edge at y 45..62. On the 228x144 card (GBA pixels) the content runs from
  x 10 to 218 (the label's right margin, both sides), the headings sit on the label's line in its lettering (LabelText:
  the game's font drawn white into a texture, then 6/5 its size from its foot, a picture pixel bolder, a one-pixel dark
  edge, light metal over darker metal, a soft shadow), the pages from y 19 to 111, and a row beside the emblem from
  x 52 (y 116..137). Panels are rounded and bevelled like the pass (a light top edge, a dark bottom one). Nothing is
  drawn over the label, the emblem or the notch; the frame follows the design's own edge (a chamfer distance from its
  alpha, so it goes round the notch). Test card_designs: the PROFILE on all 36 designs, the other pages, panels and
  frames (`mp cardscreen DESIGN PAGE PANEL ACCENT FRAME` shows the card so, held flat).
- **Pages** (L / R, the D-Pad, A for the next): PROFILE (the name on the label's line, the picture with its IDNo.,
  MONEY / MOéDEX / TIME / BADGES / STARS, the showcase POKéMON with its nickname, the title as an accent ribbon and the
  catchphrase (the profile's four words), and each region's stars beside the emblem); BADGES & STARS (each region's
  8 badges as the case shows them, its stars; UP / DOWN picks a region, SELECT opens its BADGE CASE; the region's
  details beside the emblem); RECORDS (12 game stats and the time in each region; link battles and trades beside the
  emblem); TEAM & SIGNATURE; on a friend's card YOU AND <NAME> (what you did together, counted on your own game).
  **Stars**: 0-3 a region (MP_CardView_Stars: its CHAMPION beaten, all 8 badges, all 8 at 4 sparkles).
- **MY CARD** (START on the own card): DESIGN, HUE (recolorable designs), ACCENT (12 colors: the frame, ribbons,
  cursors), FRAME (NONE / THIN / THICK / GLOW / DOUBLE), PANELS (LIGHT / DARK / GLASS / NONE), HOLO (rainbow foil, a
  streak of light and glints that follow the tilt, added light), SHOWCASE (a party POKéMON or none), TITLE, SHOW TITLE
  (also OPTIONS > GAME > CARD TITLE), CARD TEAM (the party as it is, or this team kept), SIGNATURE (a pad: A draws while
  the stick / D-Pad moves the pen or the mouse draws, L / R pen or eraser, SELECT clears) and FRIENDS' CARDS (the
  album). The look is kept in MY CARD's own copy and saved when MY CARD closes; a preview of the card beside the list.
- **Co-op** (protocol 72): LX_CARD ends with the card's add-on (MP_TCard_PackAddon, version 2: every region's badges and
  polish, the CHAMPIONs beaten, the team, the title, the gender, the look, the showcase, the records, the time in each
  region, the profile's words, the signature; at most TCARD_ADDON_MAX). A friend's card shows as they styled it. Every
  friend's card seen is kept with its picture (MP_TCard_KeepFriendCard, 16 friends): MY CARD > FRIENDS' CARDS.
- **Spectating**: friends see the card and the BADGE CASE (Platform_GetFrame: MP_BadgeCase_Frame, MP_CardScreen_Frame:
  the 480x320 canvas read back and halved, each 2x2 averaged, once a drawn frame).
- Tests: card_design (pages, MY CARD, the signature), card_designs, badge_case (the stick polishing with a virtual
  pad), card_friends (two clients), spec_card (two clients: the SPECTATE panel shows both screens).

## HMs a friend's progress made impossible to get (1.65.0)

`src/mp/mp_hmrescue.c`: four of HOENN's HMs come from a scene that happens once, by someone who then leaves: STRENGTH
(RUSTURF TUNNEL, VAR_RUSTURF_TUNNEL_STATE 4/5 -> 6), FLY (ROUTE 119's rival battle), DIVE (STEVEN's house in MOSSDEEP),
WATERFALL (WALLACE in SOOTOPOLIS). Online a friend can move the story past it (a smashed boulder is the room's), so a
player can come back with the scene gone. Only when the scene is over for good (STRENGTH: the tunnel open; FLY: the
rival beaten; DIVE: STEVEN's house empty and the 7th badge; WATERFALL: the 8th badge), the received flag is unset and the
HM is in neither the BAG, the PC nor held by a POKéMON in the party or the boxes, the giver walks up on the map (never on
the scene's own map) and hands it over, setting the flag; the walk-up is mp_tmrefund.c's. CUT, ROCK SMASH, FLASH and SURF
have givers who stay. Debug `mp hmrescue`; tests hm_rescue, hm_rescue_carried.
A friend's smash of RUSTURF TUNNEL's boulder while the player is on the map (mp_world.c WC_OBJ_GONE) sets the rock's
flag for good but never ran TryUpdateRusturfTunnelState on the player's game (only the smasher's EventScript_SmashRock
does): the tunnel stayed shut in their story and Wanda's boyfriend kept waiting (1.87.1). TunnelCatchUp (every half
second on that map) does it once the player's own story is at state 3 (the AQUA grunt's scene done), a rock is gone and
they're in sight of the spot: the map's ON_FRAME scene plays and hands STRENGTH over. Test coop_rusturf.

## Platinum's time of day in the 2D regions (1.67.0)
- src/mp/mp_daytint.c: on an outdoor map outside SINNOH (IsMapTypeOutdoors; SINNOH's 3D maps light themselves), the
  map's layers (BG1-3) and the sprites at OAM priority 1-3 (their palettes: people, POKéMON, field effects) pass
  through the renderer's scene hook (gMpScenePixel, which battle weather holds in battle) and are multiplied by a
  color per half hour, eased between them. The colors: tools/sinnoh/build_daylight.py, run by make_pack.sh, from
  Platinum's outdoor area light set (the one most of matrix 0 uses): flat ground lit by its light 0 (s3d.c Light's sum)
  over noon's, so noon is the maps as drawn. Shipped as sinnoh/platinum_daylight.bin (package.sh), never committed.
  Without it, no tint. Off under the test harness unless MOEMON_DAYTINT is set (pixel-compared pictures stay); `mp
  daytint` prints it. Test day_tint.
- On SINNOH's outdoor maps the same tint goes on the sprites only (the user: the light should tint the sprites as
  well; its 3D world is lit by s3d.c): gMpSceneLayers 0 there; MOEMON_S3D_HOUR (`mp s3dhour`) sets its hour in tests.



## JOHTO's fruit trees and KURT's BALLS (1.68.0)
Crystal's fruit trees (pokecrystal engine/events/fruit_trees.asm) in Quetzal's berry trees' places
(tools/quetzal_port/fix_fruit_trees.py), src/mp/mp_apricorn.c:
- APRICORN trees: AZALEA (WHT), ROUTE 37 (RED, BLU, BLK), ROUTE 42 (PNK, GRN, YLW; Crystal's three in a row, two
  added beside Quetzal's one). One APRICORN each a day, Crystal's words (its PACK is the BAG), script
  Johto_EventScript_FruitTree (data/scripts/mp_region.inc). Drawn as Crystal's fruit tree, the same all day as in
  Crystal (the user: no berries on them, no change when picked): OBJ_EVENT_GFX_FRUIT_TREE, the game's own sprite past
  the port's (data/object_events/kai_objects.h, graphics/object_events/pics/kai/fruit_tree.png from pokecrystal's
  gfx/sprites/fruit_tree.png). The day is gLocalTime.days.
- KURT (JOHTO's KURTS_HOUSE, after the SLOWPOKE WELL): Crystal's flow in place of Quetzal's ball shop. QzKurtChooseApricorn:
  the APRICORNs held and CANCEL, then how many (UP / DOWN one, LEFT / RIGHT ten); a day later the BALLS (RED: LEVEL,
  BLU: LURE, YLW: MOON, GRN: FRIEND, WHT: FAST, BLK: HEAVY, PNK: LOVE). Every ball the shop sold is still obtainable
  (item_audit.py).
- The other 17 trees are BERRY patches (the game's own 1x1 soil, BerryTreeScript) on tree numbers 90-99 / 120-127,
  planted once (MP_JohtoBerries_Init after a JOHTO map's transition scripts) with Crystal's BERRY in its Gen 3 name.
  Before, ten of Quetzal's trees were 100-109, the GARDEN farm's plots too.
- Vars (JOHTO's, the region sidecar): 0x52E0 picked today, 0x52E1 that day, 0x52E2-0x52E4 KURT's APRICORN, count and
  day, 0x52E5 the patches planted. Debug: mp apricorn. Test johto_apricorn.

## JOHTO's POKéGEAR (1.68.0)
src/mp/mp_pokegear.c: a screen of its own, drawn as a 2000s multifunction phone after the user's Crystal screens
(docs/user_images 65): Crystal's orange body (BG1, one solid tile) round a green backlit LCD (BG0: four windows, each
under 448 tiles: a bigger one didn't copy whole); the status bar (signal bars, the four card icons from ASCII bitmaps
with the open one inverted, the time, the battery), Crystal's double-ruled message box, soft keys ({A_BUTTON}CALL /
EXIT{B_BUTTON}); big seven-segment digits on the CLOCK (Digit()); a black FM dial with a red needle (UP / DOWN, 0.0-20.0
in 0.5 steps, a station only on its frequency). LEFT / RIGHT change cards, B off (any button on the CLOCK). CLOCK: the day and time from the game's clock (no setting). MAP:
FieldInitRegionMap, back to the POKéGEAR. PHONE: MOM (Crystal's mom.asm: where you are; her savings, YES / NO keeps,
starts or stops her saving: mp_mombank.c MP_MomBank_*) and PROF. ELM (Crystal's elm.asm lines by JOHTO badges).
RADIO (0.0-20.5): Crystal's stations (pokecrystal pokegear.asm RadioChannels: StationAt) with Crystal's own songs
and words, a line every 100 frames scrolling up the message box as Crystal's (ShowLine). In JOHTO: 4.5 OAK's POKéMON TALK
(MARY and OAK, _OPT_ words, a POKéMON of the region's grass tables as the GENERATION has them; 4-10 AM the POKéDEX SHOW:
a caught POKéMON's name, then its POKéDEX entry line by line), 7.5 POKéMON MUSIC (DJ BEN; the MARCH on Sundays,
Tuesdays, Thursdays, Saturdays, the LULLABY on the other days: gLocalTime.days % 7), 8.5 the LUCKY CHANNEL (REED; the
number is the LOTTERY CORNER's, GetLotteryNumber), 10.5 BUENA's PASSWORD (6 PM to midnight; the day's password, picked
by mp_buena.c when the show says it: "The audit's batch L"; at midnight her goodbye, then off the air), 13.5 the UNOWN at the RUINS OF ALPH, 20.5
the EVOLUTION radio at MAHOGANY / ROUTE 43 / the LAKE OF RAGE from the red GYARADOS (VAR_QZ_0x500C >= 2) until TEAM
ROCKET takes the RADIO TOWER (VAR_QZ_0x500A 6); while they hold it (0x500A 6-9) TEAM ROCKET's broadcast is on every
JOHTO station (show ST_ROCKET under the station's name). Out of JOHTO: 16.5 PLACES AND PEOPLE (DJ LILY on a JOHTO /
KANTO trainer of the QZ table or a place), 18.5 LET'S ALL SING! (DJ FERN, the MARCH / LULLABY: Crystal's song list names
the BICYCLE song there, its show never plays it), 20.0 the POKé FLUTE (no EXPN CARD: Kai has none). The songs:
MUS_JOHTO_RADIO_* 816-826 (tools/kaisong/crystal_radio.py: pokecrystal's audio.o + ram.o linked with a small GBS
driver into banks 1-7, since a GBS player banks like MBC1 and the songs' banks are past 0x1F; built from the decomp
with rgbds 1.0.4, no ROM; the studio converts each track through an .m3u to music/mus_johto_radio_*.kaisong).
Between stations the map's music plays; it comes back when the card or screen closes. Item ITEM_POKEGEAR 693 (key, registrable): START > POKéGEAR in JOHTO
(start_menu.c MENU_ACTION_POKEGEAR, last in the enum), ItemUseOutOfBattle_Pokegear anywhere once JOHTO's LEAGUE is
beaten. MOM hands it over after her first talk (Johto_PlayersHouse1F, Crystal's words); a save past that scene gets it
in JOHTO (mp_region.c MP_Region_GiveDevices). Harness condition "pokegear", debug mp pokegear [open | tune FREQ] (FREQ in
half MHz: 9 = 4.5); tests johto_pokegear, johto_radio (8 PM, every station and place), johto_radio_morning.

## MY ROOM in JOHTO (1.68.0)
Johto_PlayersHouse2F decorated on the bedroom's logic: 12 decoration sprite slots (OBJ_EVENT_GFX_VAR_0..B,
FLAG_DECORATION_1..12), SecretBase_EventScript_SetDecorationFlags / InitDecorations on entering, the PC at (1,1) the
bedroom PC (player_pc.c turns it off with Johto_PlayersHouse2F_EventScript_TurnOffPC, not Littleroot's metatile swap).
Its list is its own: mp_region.c MP_RoomDecorations / MP_RoomDecorationPositions give JOHTO's vars 0x52D0-0x52DB as
bytes in that room (decoration.c, secret_base.c read through them); the in-use check counts both rooms
(sPlayerRoomItemsIndicesBuffer, 24). Quetzal's floor has no decoration behaviors, so the room's plain walkable floor
holds dolls and cushions (MP_RoomFloorHoldsDecor). Test johto_my_room.

## Walking partners, story people, counterpart looks, reflections (after 1.68.0)
- **Walking partners end.** Platinum's ClearHasPartner (gen_scripts.py) also runs SINNOH_MISC 24 (s3d_misc.c): it clears
  VAR_SINNOH_PARTNER_GFX and stops the one following (a facing movement); Platinum's scripts then move or remove the
  person by their own local id. A map that has its own visible copy of the partner (LAKE VERITY's BARRY, same graphics,
  a map local id) uses it: Sinnoh_PartnerUpdate (s3d_scrcmd.c MapHasOwnPartner) neither spawns nor keeps the carried
  0xF2 one. Test sinnoh_partner_ends.
- **Story people show by Platinum's flags.** gen_maps.py hides with 0x3FFF people the old written story had no script
  for; gen_scripts.py people() now gives every such person with a Platinum hide flag their flag, place and look in the
  story table (CYRUS, BARRY and the STARLY at LAKE VERITY, ROWAN on ROUTE 201, the VILLA's visitors... 44 in all).
  story_people.py's NEVER only mattered to the written story (Sinnoh_StoryRefresh is off under Platinum's).
- **16-bit sprite ids.** SET_OBJ_GFX_ID / SET_TEMPLATE_GFX_ID (global.fieldmap.h) work the id out once (an argument that
  read the object's own id came out half old, half new: DAWN's 0x4A4 became Hoenn's 164);
  VarGetObjectEventGraphicsId returns u16; QzVarGraphicsId is JOHTO's / KANTO's only. SINNOH maps start
  VAR_OBJ_GFX_ID_0 as the counterpart (Sinnoh_PlatinumMapScripts) and their VAR_0 people are VAR_0 (sprites.py; no MAY
  stand-in). Test sinnoh_counterpart_look.
- **Reflections in SINNOH** (s3d.c OverReflectiveCell): a reflection pixel shows only where its ray from the eye meets
  the ground's level on a reflective / ice cell (no land tiles' top layer hides it in 3D); SINNOH checks only the next
  tile south, as Platinum. `mp shorespots` finds test spots. Test sinnoh_reflection.
- **JOHTO's gym leaders after the League** stay in their gyms, as in Crystal (audit case 45): Quetzal's postgame MORTY,
  WHITNEY, PRYCE, JASMINE and CLAIR, who promised rematches at a FIGHTING DOJO that has none, are gone (FLAG_KAI_GONE),
  and CLAIR's "challenge the GYM LEADERS again" line with them. Test johto_leaders_after.
- **DAWN / LUCAS looks' actions** (mp_avatar.c ACT_PLATINUM): surfing, field moves and fishing use Platinum's own
  player_f / player_m sheets from the SINNOH graphics pack ("PACT", build_gfx.py player_actions(): one palette per player,
  the sheets' differently ordered colors joined), mapped onto Brendan's / May's frame layout (PlatinumFrameOf); the
  local player's palette tag is OBJ_EVENT_PAL_TAG_MP_PACK. Without the pack: the hybrid body as before. Platinum's
  watering can only faces north, so watering stays hybrid. Test look_platinum_actions.

## The card tables' choices shared with the phone (1.78.0)

- src/tcg/tcg_flow.c (include/tcg/flow.h): what a POKéMON card move asks for (the Trainers' and Pokemon Powers' steps,
  the attacks' menus and targets, the filters for spaces and cards, whether a hand card / attack / retreat can be used
  and why not, the retreat's Energy when there's nothing to choose) moved out of tcg_board.c, which keeps its screen and
  cursor and calls these; the phone drives the same steps through TcgFlow (docs/PHONE_LINK.md "The POKéMON card game on
  the phone"). Never copy them back into the board.
- Fixes the phone's test turned up, in the game too: while setting up, the Active spot is chosen first (a Basic put on
  the Bench with nothing Active could leave a player with no way on); an evolution card targets only Pokemon that can
  evolve this turn (not one put down this turn when another of the name can); Scoop Up / Super Scoop Up don't count as
  playable on your only Pokemon in play.

## YU-GI-OH! shared with the phone (1.79.0)

- The GBA games' duelists' decks as cards that can be played: src/ygo/ygo_rating.c Ygo_NpcDeckCards (it was
  ygo_field.c's GameDeckAt), used by the game's duelists and the phone's FREE DUEL.
- ygo_edo_data.c built with YGO_EDO_PAK_EXTERNAL takes EDOPro's pack from YgoEdo_SetPak (the phone app reads it from its
  files); the game keeps it built in (ygo_edo_pak.c).

## Moemon Maker, M1: quick edits on the base game

The user's own editor (docs/MOEMON_MAKER.md: the design, every decision, the build order). Hidden: the main menu's
MOéMON MAKER row appears only with `AllowSmallTweaks = 1` and "maker" typed since the start (src/maker/maker_gate.c,
text_input.c CheckTypedWords; a fifth main-menu item scrolls as MYSTERY EVENTS' does). Never mentioned in PATCH NOTES
or the README. The updater no longer has a dev channel: AllowSmallTweaks only unlocks the small tweaks.

- **The editor** is C++ in maker/ (Dear ImGui 1.91.9b-docking, maker/README.md), built into the game by the Makefile's
  MAKER_* rules, reaching the game only through include/maker_api.h (src/maker/*.c). Its own SDL window; the game's
  window is hidden meanwhile (display.c Display_SetMainWindowShown) and the game waits in CB2_MakerWaiting.
  Settings in moemon_maker.ini, panels in moemon_maker_layout.ini; the font is Liberation Sans (maker/fonts, OFL).
- **Names, not numbers**: tools/maker/gen_names.py makes include/constants/maker_names.h (every map; each map's people /
  signs / triggers by name from map.json; songs, looks, movement / trainer types, items, species, flags as
  `{"NAME", NAME}` so the compiler works out aliases) and maker_tilesets.h (each tileset's metatile count by sizeof, at
  the end of src/tilesets.c), both when the game is built (map_data_rules.mk); src/maker/maker_names.c holds them.
- **Drawing**: a map's tilesets go into the game's own BG VRAM (the screen is off) and the game's own tile animations
  run on them (tileset_anims.c TilesetAnims_InitForLayout, one step per game frame in CB2_MakerWaiting); the editor draws
  each metatile once into an atlas (field_camera.c DrawMetatile's layering: NORMAL over the 0x3014 filler). While the
  game plays (F5) the tiles go into a buffer of their own and don't animate. People: GetObjectEventGraphicsInfo and
  ObjectEvent_MakerPalette (the field's palette tags, only read). Behavior marks by the game's MetatileBehavior_Is*.
  SINNOH: by what each tile does (the 3D pack's blocks), with a 3D PREVIEW (s3d.c S3D_RenderPreview: the game's camera
  on any tile, the view's state put back).
- **The edits** (MoemonMaker/base/MAP_X.txt, one line each with the value it replaced; the format is at the top of
  src/maker/maker_overrides.c): the game reads them at start (Maker_ReadDir: the working copy MoemonMaker/ where there
  is one, else the published pack MoemonMakerPack/) and patches maps through Overworld_GetMapHeaderByGroupAndId (an
  edited header copy: people, warps, signs, triggers, connections, music) and fieldmap.c Maker_MapBlocks (tiles). An
  edit applies only while the game still has its "was"; else the game's own wins and the editor's PROBLEMS offers
  "Keep mine" / "Take the game's". Nothing for converters to skip: the overrides are never in the files they write.
  Wild slots apply after the GENERATION's pools (mp_region.c MP_Region_WildInfo -> Maker_WildInfo).
- **Added things**: people (script "nothing", "itemball" or one of the map's own by label), hidden items, signs, warps
  (after the map's own: other maps lead to them by number), connections. Item balls and hidden items get Maker flags
  (0x8000+, src/maker/maker_flags.c, "<save>.maker" by name: the save never changes layout); data/scripts/maker.inc
  Maker_EventScript_ItemBall + special Maker_ItemBallItem (the item rides in the template's berry tree / sight field).
- **Music**: MoemonMaker/music/ (mp_kaisong.c also scans it, its files first): <song>[@<place>].kaisong replaces; any
  other name is a new track, song numbers MAKER_SONG_FIRST (0x4000)... by name order, played on MUS_LITTLEROOT's BGM
  entry (m4a.c MP_Kaisong_TableIndex). A map's music edit: "music WAS NOW".
- **Editing**: maker/maker_edits.cpp (the model, undo / redo by change, Ctrl+S, recovery files in MoemonMaker/.recovery/,
  every change sent to the game at once: MakerApi_SetMapEdits), maker_mapview.cpp (MAP, TILES, INSPECTOR, PROBLEMS),
  maker_wild.cpp (ENCOUNTERS: list with chances spread over the fixed slots, and the slots), maker_music.cpp (MUSIC),
  maker_publish.cpp (the checker and PUBLISH).
- **F5** (src/maker/maker_play.c): a copy of a save (Emerald's continue-game warp to the spot) or a story point (a new
  game set up in Maker_PlayNewGame through the quick start's hook); the play's save is MoemonMaker/.play/play.sav, the
  real one is read again afterwards. Edits of the map the player is on: tiles redrawn in place, anything else by a quiet
  warp to the same spot (field_screen_effect.c DoMakerReloadWarp). F12 / closing the game's window: back to editing.
- **Publish** (src/maker/maker_publish.c, on its own thread): GitHub's git data API with the user's token (moemon_maker.ini
  only): changed files as blobs (Git blob ids compared), one tree, one commit with a "Moemon-Maker:" trailer, the
  default branch moved; history from the commits touching MoemonMaker/; a rollback commits the old MoemonMaker tree
  again and writes its files into the working copy. updater.c HttpRequest / Updater_Request (WinHTTP, libcurl).
- **The pack**: .github/workflows/maker-pack.yml checks MoemonMaker/ against the game (tools/maker/check_pack.py) and
  puts MoemonMakerPack.zip + maker-pack.txt (tools/maker/build_pack.sh; the id is a hash of its files) on the
  "maker-pack" pre-release; updater.c MakerPackWorker downloads it at each start of a release folder; package.sh
  ships it in every release as MoemonMakerPack/. The editor's first open on a PC starts its working copy from it.
- **Tests**: tools/test/maker_gate.sh, maker_shell.sh, maker_map.sh, maker_edit.sh, maker_wild.sh, maker_music.sh,
  maker_play.sh, maker_publish.sh (a stand-in for GitHub's API: maker_github_mock.py), maker_pack.sh, maker_sinnoh.sh;
  harness commands `maker ...` (maker_ui.cpp MakerUi_TestCommand) and `makershot NAME`.

## Moemon Maker, M2a: events

A person, sign or trigger gets an event of its own in the Maker: pages (RPG Maker's: the last page whose conditions
all hold runs) with an indented command list, kept in the map's edit file as a block (`event NAME on=...` and its
lines indented by two: src/maker/maker_overrides.c's header; the language: src/maker/maker_events.c's header).

- **Compiled at run time into the game's own script commands** (maker_events.c): MAKER_OP_* from
  data/script_cmd_table.inc (tools/maker/gen_names.py --ops -> include/constants/maker_ops.h, never committed), in
  buffers of its own with native pointers (ScriptReadPointer reads 8 bytes here) to text encoded with MP_AsciiToGame
  ({PLAYER}, \n, \p, \l). No new script engine. A compiled event is cached by its text and never freed (a running
  script may point into it). Conditions compile to checkflag / compare / checkitem, badges and time of day to small
  natives (callnative) that set VAR_RESULT. "choice" uses ScriptMenu_MultichoiceList (script_menu.c: any list of
  answers) through a native and waitstate.
- **Names:** the game's FLAG_ / VAR_ / ITEM_ / SPECIES_ / TRAINER_ / MUS_ / SE_ by name (maker_names.c, new VAR and
  TRAINER tables; specials by name from data/specials.inc, Maker_SpecialIndex); a flag name of the user's own is a
  Maker flag (maker_flags.c, "<save>.maker"); self switches A-D are Maker flags "SELF:MAP:EVENT:L".
- **Binding:** on=person:KEY / sign:KEY / trigger:KEY by the same keys as the other edits (BuildHeader replaces the
  script pointer; a trigger fires on every step, trigger var 1 = index 1 since VarGet(1) is 1, and its pages decide);
  an added person or sign takes `script=event:NAME` (ScriptOnMap); on=map is for autorun pages only.
- **Autorun:** field_control_avatar.c ProcessPlayerFieldInput, beside the map's frame scripts, calls Maker_TryAutorun:
  each event with an autorun page runs its selector (only conditions, RunScriptImmediately, VAR_RESULT = the page)
  and the page that holds starts. As in RPG Maker it runs again until its conditions change (a self switch).
- **The editor** (maker/maker_events_ui.cpp): the inspector's EVENT section for the selected person / sign / trigger
  (and added ones): "Give it an event of its own", the command list (colored by kind, double-click to change a line;
  a page line opens trigger + conditions fields), Insert (Ctrl+Space) opens the command picker (tabs Message, Flow,
  Party & Items, Movement, Screen, Sound, Battle, Advanced; type to find), Delete / up / down / New page, the text view
  (Ctrl+T) of the same text, and the game's check of it under the title (MakerApi_CheckEvent). Events mode's
  right-click has "Quick event here": a talking person, a trainer, a gift POKeMON, an item giver, a nurse, a static
  encounter, a sign.
- **Test:** tools/test/maker_events.sh (pages, a self switch, yes / no, an item, a flag of the user's own, a choice,
  an autorun once). The command `log N` (tests) logs "maker event: line N ran".

The four open questions in docs/MAKER_HANDOFF.md, answered with defaults while the user slept (2026-11-06, the
overnight list included M2-M5; each is easy to change if the user wants otherwise):
1. Existing people's words before M4: **yes**: any person, sign or trigger can be given an event of its own in place of
   the game's script (the game's stays in the build; taking the event away brings it back).
2. SINNOH: **allowed** on SINNOH's maps too (decision 20: the user may edit SINNOH's scripts and words; Claude still
   writes none).
3. Co-op: events run for the player who triggers them, like the game's own scripts; "for everyone" commands later.
4. New maps' tiles: existing tilesets only for now (the tileset editor stays in M5).

## Moemon Maker, M2b: new maps and the World view

- **New maps** (src/maker/maker_newmaps.c): MoemonMaker/maps/MAP_X.txt holds a map the user made: `newmap MAP_X W H`,
  `tilesets PRIMARY SECONDARY` (the TILES panel's names: tilesets.c Tilesets_MakerByName), `header music= type=
  weather= section= region= cycling= running= escape= name= battle=`, `border`, then `row Y` lines of tiles. It joins
  the game as map group MAKER_MAP_GROUP (47, one past MAP_GROUPS_COUNT) with layout id MAKER_LAYOUT_FIRST (0x4000) + n,
  and the Maker's map list after the game's own (maker_names.c Maker_MapCount / Maker_Map / Maker_MapIndex /
  Maker_BaseMapHeader), so its people, warps, connections, events and wild slots are ordinary edits
  (MoemonMaker/base/MAP_X.txt). overworld.c: Overworld_GetMapHeaderByGroupAndId answers group 47 from the new maps
  (LITTLEROOT TOWN if the map's file is gone, so a save made there still loads) and GetMapLayout answers 0x4000+.
  sEdits (maker_overrides.c) grew to 2400 entries (the game's 1701 maps were already past its old 1700).
- **The editor** (maker/maker_world.cpp): File > New map (templates Blank, New Route, New Town, New Gym; name, size,
  region, both tilesets, music, or a copy of another map's tiles) writes the file and sends it (MakerApi_SetNewMap),
  reloads the map list (new maps under "New Maps") and opens it. Tools > World: a region's maps laid out by their
  connections (the game's and the user's edits), the user's unconnected new maps above; double-click opens one, a
  drag that leaves a map against another's edge adds the connection both ways (edits on both maps).
- Test tools/test/maker_newmap.sh (the editor makes one; a game started inside it runs an event there).

## Moemon Maker, M2c: trainers and the checker

- **Trainers** (src/maker/maker_trainers.c, maker/maker_trainers_ui.cpp, Tools > Trainers): MoemonMaker/trainers.txt,
  one block a trainer with a hash of the game's own (`was=`: an update that changes the trainer wins, the editor says
  so). The game reads trainers through gTrainers, now `#define gTrainers gTrainersTable` (include/data.h): data.c
  builds the table as gTrainersBase and points gTrainersTable at it, or at the Maker's patched copy (name, class,
  picture, music, AI flags, double, items, a party with held items and moves: always ItemCustomMoves; a move left 0 is
  the species' own at that level). Level scaling, TEAM PADDING and co-op joining read the edited party like any other.
  Test tools/test/maker_trainers.sh.
- **The checker** (maker/maker_publish.cpp CheckEvents, decision 25): an event the game can't compile (error), an
  autorun page that never turns itself off (error), a flag of the user's own that nothing sets (warning), a letter the
  font doesn't have (error: only English letters, é and É), a line too wide for the message box (warning, measured in
  the game's font: MakerApi_TextWidth, 208 pixels).

## Moemon Maker, M3a: the database

- **The tables through pointers:** gSpeciesInfo, gBattleMoves, gMoveCategories, gLevelUpLearnsets (include/pokemon.h),
  gItems (item.h), gSpeciesNames and gMoveNames (data.h) are `#define`d to pointers (gSpeciesInfoTable...) that point at
  the built tables (renamed ...Base where they're built: pokemon.c, item.c, data.c) or at the Maker's patched copies.
  Code reads them exactly as before. Never take `ARRAY_COUNT` / `sizeof` of these names (use gSpeciesInfoCount,
  gSpeciesNamesCount, gItemsCount, MOVES_COUNT, NUM_SPECIES), and never put `&gSpeciesInfo[x]` in a static initializer.
- **The edits** (src/maker/maker_database.c, maker/maker_database_ui.cpp, Tools > Database): MoemonMaker/database.txt,
  `species` / `move` / `item` blocks, one line a field with the value it replaced (`was=`; a learnset's and an item's
  words' as a hash). A line whose `was` no longer matches the game is left out (the game's update wins) and the window
  says how many. POKeMON: name, base stats, types, abilities, catch rate, EXP yield, EVs, wild held items, gender,
  egg cycles, friendship, growth rate, egg groups, learnset. Moves: name, power, type, accuracy, PP, category,
  priority, effect chance, effect (the game's own effects: decision 23), target, flags. Items: name, price, hold effect
  and value, words. Hot: the editor sends the whole text as it changes (MakerApi_SetDatabase).
- Test tools/test/maker_database.sh (debug `mp dbinfo SPECIES MOVE ITEM` prints what the game reads).
- **Pictures** (src/maker/maker_art.c, DATABASE > POKeMON > PICTURES): MoemonMaker/art/SPECIES_X_front.png (64x64, or
  64x128 for the front's two frames), _back.png, _shiny.png (the front in shiny colors: gives the shiny palette; without
  it the new palette turned a sixth of the way round). Fit to 15 colors + clear by a median cut, the front and back
  sharing one palette (a picture left as the game's is fit with the new one). gMonFrontPicTable / BackPic / Palette /
  ShinyPalette are now `MP_MONART_ART(gMakerArt..., table)` (include/data.h): the Maker's patched copies (whole tables:
  gMonArtCounts_Moe / _Pokemon) whose entries point at all-literal LZ77 data, in both CREATURES sets. MakerApi_SpeciesPicture
  draws what the game shows for the editor. Test: maker_database.sh (a generated PNG, `maker pic SPECIES`).
- **The battle bench** (TRAINERS window, BATTLE BENCH): "Battle this trainer now" starts a test game (a story point's
  team or a copy of save file 1, never the real save) on the open map and battles the trainer as soon as the field is
  up (src/maker/maker_play.c MakerApi_PlayBattle / BenchFrame: the trainer's flag cleared, a one-line Maker event
  `battle TRAINER ...` run). Under it a damage estimate both ways (MakerApi_Damage, maker_database.c: perfect IVs, no
  EVs, neutral natures; the game's formula with the physical / special split, STAB and the type chart from the edited
  tables, before abilities, items and weather). Test commands `maker bench TRAINER KIND`, `maker damage A LV B LV MOVE`
  (tools/test/maker_trainers.sh).

## Moemon Maker, M3b: new POKéMON, moves and items (ids that never move)

- **Slots at build time:** species 1051-1178 (SPECIES_MAKER_FIRST..LAST; the EGG moved to 1179 and Unown's letters after it,
  as Gen 4 and Gens 5-9 moved it before), moves 848-911 (MOVE_MAKER_*; MOVES_COUNT 912), items 746-809 (ITEM_MAKER_*;
  ITEMS_COUNT 810). Every table sized by NUM_SPECIES / MOVES_COUNT / ITEMS_COUNT has their rows; the tables that end at
  the last built entry got GCC range rows (MAKER_SPECIES_RANGE / MAKER_MOVE_RANGE / MAKER_ITEM_RANGE: the circled "?",
  "-", "????????") so an empty slot is always safe to draw. A POKéMON in an empty slot (its pack gone) is SEALED
  (MP_Gen_SealedSpecies), as is one knowing an empty move (MP_Gen_OfMove 99); nothing is deleted.
- **The file:** MoemonMaker/database.txt `new species ID "NAME" base=SPECIES_X` (and `new move` / `new item`), then the
  M3a field lines without was= (nothing in the game to clash with); `# next new species N` keeps the next id so a removed
  one's number is never handed out again. Other files name them SPECIES_NEW_<id> / MOVE_NEW_<id> / ITEM_NEW_<id>
  (maker_names.c: listed after the game's own in every picker, so trainers, wild tables, shops and learnsets can use them).
- **The base:** maker_database.c copies the base's row into the patched tables (species info, name, learnset; battle
  move and category; item) and Maker_SpeciesBase / Maker_MoveBase / Maker_ItemBase (include/pokemon.h) answer the rest:
  the cry (SpeciesToCryId), TM / tutor compatibility, the follower, the footprint, the Pokemon Jump picture; a move's
  animation (LaunchBattleAnimation: the Maker's own animation file for the new move still wins, found by its own id),
  its words, its Gen 5-9 data (battle_gen59.c Data); an item's icon and effect table entry. maker_art.c gives a new
  POKéMON its base's pictures, palettes, coordinates, elevation, front animation and icon under its own tags (copies of
  the tables, gMakerCoords* / gMakerElevation / gMakerFrontAnims, gMonIconTable / gMonIconPaletteIndices through pointers),
  then MoemonMaker/art/NEW_<id>_front.png etc. replace them. METRONOME never calls a new move. New POKéMON have no
  national number (no POKéDEX entry) and no evolutions yet.
- **The editor:** DATABASE > "+ New POKeMON" / "+ New move" / "+ New item" (from the selected one), listed first in green
  with the user's name, a name and "Based on" row and "Remove it" (maker_database_ui.cpp NewHeader / MakeNew).
- Fixed on the way: CanLearnTutorMove read past its 412-row table for every Gen 4+ POKéMON.
- Test tools/test/maker_newspecies.sh (SPARKIT from PIKACHU leads, uses ZAPPER (from THUNDER SHOCK), catches another
  SPARKIT; slot 1052 SEALED; the editor makes a POKéMON, a move and an item and saves them).

## Moemon Maker, M4a: the debugger

- **Breakpoints** on a Maker event's command lines (maker/maker_debug_ui.cpp, Tools > Debugger: a click on the dot
  before a line). The compiler keeps where each command line's code starts (maker_events.c Compiled.lineAt / lineNo,
  numbered as the compiler reads the body: blank lines left out, the first line 1). script.c asks Maker_DebugHold before
  each command of the field's script (sGlobalScriptContext only: an immediate script never waits) while gMakerDebugOn;
  a held script returns TRUE (still running) without running the command. STEP (F10) runs that line and holds at the
  next line of any Maker event; CONTINUE (F8) runs on to the next breakpoint. Stopping the test game lets go.
- **WATCH**: FLAG_... / VAR_... by the game's names, the user's own flags by name and self switches
  (SELF:MAP:EVENT:A) through MakerApi_DebugValue (maker_flags.c Maker_FlagFind never gives a name a flag).
- Test tools/test/maker_debug.sh (`maker break MAP EVENT LINE`, `maker step`, `maker continue`, `maker held`,
  `maker watch NAME`).

## Moemon Maker, M4b: the game's scripts as raw lines (the round trip)

- **`raw MACRO args`**: an event line in the game's own script macros, assembled at run time by src/maker/maker_raw.c
  the way gas builds data/event_scripts*.s: a macro's body line by line (.byte / .short / .2byte / .hword / .int /
  .4byte / .word / .long, ptrvalue and .quad as pointers, .set, .if / .elseif / .else / .endif, .ifb / .ifnb, .ifdef
  / .ifndef, other macros with `\name` put in as text, keyword arguments `name=value`, `:req` and `=default`
  parameters; arguments split at commas, or at spaces between plain names as gas does). Expressions: numbers, the
  constants, `.set` symbols, `.`, C macros of one parameter (MAP_NUM(map), ITEM_TO_BERRY(item): their bodies with the
  argument put in), unary - ~ !, the binary operators and parentheses; a label in an `.if` is 1 (an address).
- **`label NAME`**: a place in the event a raw line can point at. A page whose first line is `label` is a raw page:
  no lock / faceplayer / release / end of its own (the raw lines say them). A pointer argument is a quoted text (a
  GameText), a label of the event, a global label (its address), a constant / number, or else a label further on; a
  name never placed is an error ("no label or constant NAME") before the jump that has nowhere to go.
- **The tables**: tools/maker/gen_macros.py (map_data_rules.mk, never committed) writes include/constants/maker_macros.h
  (the macros of asm/macros/event.inc, qz_event.inc, movement.inc (create_movement_action expanded), map.inc,
  battle_tent.inc, trainer_hill.inc, battle_frontier/*.inc and the `.macro`s of the scripts files themselves; every
  constant of include/constants/*.h, constants/*.inc and the scripts files' own `.set` / `=` lines, evaluated; the
  SCR_OP_ numbers, SPECIAL_ / SPECIAL_WAITSTATE_, the TMs and HMs by move, STR_VAR_1-3; the one-parameter C macros),
  include/constants/maker_labels.h (every label of data/event_scripts*.s and what they include, plus the C names the
  scripts point at that src/ defines: gStringVar4, a callnative's function, gText_...; compiled alone in
  src/maker/maker_labeltab.c so its `extern const u8` lines never meet the game's declarations) and
  data/maker_globals.inc (`.ifdef NAME / .global NAME / .endif` for every file-local label, included at the end of
  every event_scripts*.s: a label is made global where it is defined). The last two are only rewritten when they
  change.
- **The proof** (decision 19): tools/maker/decompile.py --proof writes every global label's block of every scripts
  file (HOENN, KANTO / JOHTO, SINNOH's generated platinum_scripts.inc, ORRE, the STADIUM) as `@ NAME` and raw lines,
  leaving out texts (.string), assembler-only data (.align / .balign / .incbin / .if / .set / .macro / `#` lines) and
  the C code's tables (gName). `mp makerproof FILE` (src/maker/maker_events.c Maker_RawProof) compiles each as an
  event and walks it beside the built script: the same bytes, a pointer into the event the same place as the label of
  that name, any other pointer the same address. tools/test/maker_decompile.sh: 20148 blocks, 0 differ.
- **"Start from the game's script"** (the inspector's EVENT section, beside "Give it an event of its own"): an event
  that does what the person's / sign's / trigger's own script does, to change from there. tools/maker/decompile.py
  --pack (map_data_rules.mk -> include/constants/maker_scripts.h, zlib, never committed) writes every map.json
  script (7671; the 204 it can't: their first block is data) as the event's body: `label` + `raw` lines of the entry
  block, then every block of the same scripts file it reaches (branches, movements; one that runs on into the next
  label keeps the next after it, or a `raw goto`), SINNOH's `goto SinnohP_...` stubs followed into
  platinum_scripts.inc; texts it reaches in that file inlined as quoted strings when the Maker's text says them
  exactly (letters, digits, `!?.-/,:'()&+=%`, é, \n \p \l, {PLAYER}; others stay the game's pointer); a trigger's
  var / value as the page's `var=VAR_X==N`. src/maker/maker_scripts.c unpacks it (stb's zlib) the first time and
  MakerApi_GameScript(script, kind) gives the body. Names the Maker's lists lack fall back to the generated constants
  (maker_events.c NamedValue). Editor colors: `label` purple, raw text green, raw jumps blue, raw battles red; the
  command picker's Advanced tab has "Game Command" and "Label".
- Tests: tools/test/maker_gamescript.sh (`mp makerpackcheck`: all 7671 compile; `mp makergamescript LABEL` equals
  decompile.py's; LITTLEROOT's lab sign with new words and the town sign unchanged both run; the editor's button
  (test command `maker eventgame NAME ON SCRIPT`) and SAVE). `decompile.py MAP_DIR` prints a map's events the same way.

## Moemon Maker, M4c: the three-way merge

- Every edit line keeps the value it replaced (WAS). When an update changes that value, the game leaves the edit out
  (src/maker/maker_overrides.c) and records it (Skip / SkipProp: the editor's key, WAS, NOW, the game's value now, or
  GONE when nothing has that key any more: a person or sign moved or removed, an event's person gone).
  MakerApi_Stale(map) rebuilds the map's header from the edits and lists them, tiles too ("block X Y").
- The map inspector shows THE GAME CHANGED (N) first (maker/maker_merge.cpp): each entry with the game then, the game
  now and yours; KEEP MINE rewrites the edit's WAS to the game's value now (the edit applies again), TAKE THE GAME'S
  drops the edit, REMOVE IT for something gone. Each choice is an undo step and marks the map unsaved like any edit.
- Test tools/test/maker_merge.sh (test commands `maker merge list|keep N|take N`).

## Moemon Maker, M5: Lua hooks

- MoemonMaker/lua/*.lua (the published pack's lua/ for players: tools/maker/build_pack.sh, Publish's third folder) load
  into one Lua state, EDOPro's Lua 5.4 (src/maker/maker_lua.cpp, C++ built with EDOPro's flags: Makefile
  MAKER_LUA_OBJS), in name order, the first time anything asks. Sandboxed and deterministic: base / string / table /
  math only, no print, dofile, loadfile, load, require, collectgarbage, math.random; a budget of 5,000,000
  instructions a call ("the script ran too long", the game carries on).
- `game` (src/maker/maker_luagame.c, the C side): flag / setflag (FLAG_ names or the user's own), var / setvar, item /
  giveitem / takeitem, money / addmoney, partycount / species(slot) / level(slot), map / x / y, random (the game's
  Random(), so a link stays in step), log ("maker lua: ..." in the log).
- Hooks: OnStep(x, y, map) after each player step (field_control_avatar.c; return an event's name to start that event
  of the map: maker_overrides.c Maker_MapEventScript), OnMapEnter(map) where a map loads (overworld.c, before its
  ON_TRANSITION script). Event line `lua FUNCTION args...` (maker_events.c: a registry read through VAR_0x8004 and a
  native): the answer in VAR_RESULT (true 1, false / nil 0) for `if result N`.
- The editor: Tools > Lua scripts (maker/maker_lua_ui.cpp): the files, the text, Lua's check as you type, the game's
  last problem, what a script can use; Save reloads them in the game (MakerApi_LuaReload).
- Battle hooks: OnDamageCalc(attacker, target, move, damage, attackerSide) in Cmd_adjustnormaldamage / 2 after the
  random roll and before FOCUS SASH / ENDURE / FOCUS BAND (SPECIES_ / MOVE_ names, side 0 the player's; a number back is
  the new damage, 0-65535: maker_luagame.c Maker_LuaDamage), OnEndTurn(turn) in battle_main.c as the turn counter goes
  up. Link battles: only the master's engine runs, so its hooks decide for everyone (same pack for all).
- Test tools/test/maker_lua.sh (an event's call and branch, the field hooks, the sandbox, the budget, both battle hooks;
  the editor window).

## Moemon Maker, M5: the tileset editor

- Tools > Tileset editor (maker/maker_tilesets_ui.cpp): the open map's primary or secondary tileset, every metatile as
  the game draws it (edited ones framed orange); a picked metatile's eight entries (bottom 0-3, top 4-7: tile 0-1023,
  palette 0-15, flips; or a click on the tile sheet drawn in that palette) and its attributes (behavior with its MB_
  name, layer type NORMAL / COVERED / SPLIT); "Back to the game's"; "Save tilesets". SINNOH's maps are Platinum's
  models: nothing to edit there.
- MoemonMaker/tilesets/NAME.txt (NAME as the TILES panel shows it: "General", "Petalburg"...): `metatile ID SLOT WAS
  NOW` and `attr ID WAS NOW` in hex, sent to the game as they're made (MakerApi_SetTilesetEdits). src/maker/maker_tilesets.c
  keeps patched copies of a tileset's metatiles / attributes; the game reads them through Maker_TilesetMetatiles /
  Maker_TilesetAttributes (field_camera.c drawing, fieldmap.c behaviors and layers, shop.c's map view, the editor's own
  maker_tiles.c). An edit whose WAS the game no longer has is left out ("[maker] tileset X: N edits left out", the
  window shows how many). Publish and the pack carry tilesets/.
- Test tools/test/maker_tilesets.sh (the editor changes LITTLEROOT's ground metatile's first entry and makes it TALL
  GRASS, saves; the game reads the new behavior there (`mp behaviorat X,Y`); a stale edit is left out). Still to come:
  drawing the tiles' pixels and palettes.

## Moemon Maker, M5: the animation timeline

- Tools > Animations (maker/maker_anims_ui.cpp): a move's own animation, one row an element on a timeline (bars from a
  first frame for a length, dragged to move), the header line (`anim MOVE_X frames=N replace=0|1`) and the picked line
  to edit, ADD buttons (Sound, Flash, Shake, Ring, Burst, Beam, Image), and a preview on a stand-in battle scene
  (MakerApi_AnimPreview) that plays or steps.
- MoemonMaker/anims/MOVE_X.txt (+ PNGs beside it): `sound START SE_X`, `flash START LEN RRGGBB STRENGTH`, `shake START
  LEN attacker|target AMOUNT`, `ring START LEN WHERE RRGGBB R0 R1`, `burst START LEN WHERE RRGGBB COUNT`, `beam START
  LEN RRGGBB WIDTH`, `image START LEN FILE.png FROM TO [SCALE%]` (WHERE / FROM / TO: attacker, target, center, X,Y).
- src/maker/maker_anims.c: battle_anim.c asks MP_MakerAnim_Begin as a move's animation starts; replace=1 swaps the
  Classic script for a generated wait of the animation's frames (delay 0x04 n ... end 0x08), so every game of a link
  waits the same; replace=0 draws over the Classic one. sdl2.c's MP_MakerAnim_Composite draws the elements over the
  finished picture after MODERN (positions from GetBattlerSpriteCoord), plays the sounds on their frames and shakes a
  Pokemon by its sprite's x2 (put back after). Publish and the pack carry anims/.
- Test tools/test/maker_anims.sh (SCRATCH's animation replaced in a wild battle, starts and ends, the battle goes on;
  the editor makes EMBER's and saves it).

## Moemon Maker, M5: SINNOH's 3D models

- MoemonMaker/models/: `.glb` files from Blender (File > Export > glTF 2.0, glTF Binary; one Blender unit is one tile,
  Blender's up is the game's up) and MAP_X.txt per map: `place FILE.glb X Y [HEIGHT] [TURN] [SIZE%]` (HEIGHT in tiles
  above the ground under the tile, TURN in degrees, SIZE 100 = as modelled).
- src/maker/maker_models.c reads the glb (its own small JSON reader: meshes' POSITION / TEXCOORD_0 / indices, each
  node's matrix or TRS, the material's base color texture through stb_image or its base color as a 1x1 texture) once
  per file, and Maker_ModelsMapLoaded (overworld.c, after S3D_Gyms_MapLoaded) puts each placement into the 3D engine:
  s3d.c S3D_AddMesh appends the mesh and its texture after the pack's (baked light, no culling), S3D_DynPropMesh shows
  it in one of the runtime prop slots S3D_MAKER_PROPS_FIRST (112) to 127, so up to 16 a map. The ground is
  S3D_TestGround at the tile's middle; positions from S3D_MapOrigin (S3D_Active isn't set yet at map load).
- The editor: the map INSPECTOR's 3D MODELS section on SINNOH maps (maker/maker_models_ui.cpp): each placement's
  x / y / height / turn / size, Remove, and the glb picker with "Place on the last tile pointed at"; saved when a value
  is let go (MakerApi_ModelsChanged re-places them in a running game). Publish and the pack carry models/.
- Test tools/test/maker_models.sh (tools/maker/make_test_glb.py's textured cube: read once, placed twice on TWINLEAF
  TOWN, its colors in the picture; the editor places one and saves it).

## Moemon Maker: UNOVA and ORRE, and AUTOTILE (2026-11-12)

**UNOVA and ORRE in the editor.** Their maps are listed under their own names in MAPS (MAKER_REGION_UNOVA / _ORRE;
MakerApi_RegionName / RegionByName are the one list, used by the tree, the WORLD view and new maps) and edited like
SINNOH's: top-down by what each tile does, painted in Collision mode. src/maker/maker_tiles.c Maker_World3dOf says which
3D region a group is (MakerTilesInfo.world3d replaces .sinnoh) and RegionBlocks reads its blocks from that region's own
engine (S3D_ / U3D_ / O3D_LayoutBlocks; behavior in the id from 0x300 in all three). Nothing of UNOVA's own code changed
(its session was working in src/unova/, the user 2026-11-12): the Maker only calls u3d.h.
- The 3D PREVIEW (the map INSPECTOR): SINNOH's and ORRE's engines draw a still picture at a tile (s3d.c
  S3D_RenderPreview; o3d.c O3D_RenderPreview, at the end of o3d.c: the view, room and scene put back after). UNOVA's
  engine has none, so its preview is the running game's own picture (maker_play.c Maker_PeekUnova): the game plays at
  the tile, its window hidden and silent (sdl2.c Platform_QueueAudio asks Maker_PeekSilent), as F5 would (a copy of the
  save in use, or the quick test party); 24 frames on UNOVA's field faded in, Platform_GetFrame copied, the play stopped
  (15 seconds at most). MakerApi_Render3D gives 2 while it's on its way; the editor asks each frame. It looks at a tile
  only when asked (P over the map, or LOOK AGAIN), not under the mouse. Without unova/black3d.pak: "no 3D pack".
- check_pack.py doesn't compare UNOVA / ORRE edits' "was" with their layouts (placeholders: the packs hold the blocks).
- Test tools/test/maker_regions3d.sh (ORRE: PHENAC CITY from orre/orre3d.pak, a collision edit, the preview; UNOVA the
  same with unova/black3d.pak; each skipped without its pack). Harness: `maker look X Y` (the preview's tile).

**AUTOTILE** (the user, 2026-11-12: "like RPG Maker autotiles"; their choices: learned then editable, the painted tiles
and the ring round them redrawn, pencil / rectangle / fill / erase to base). The TILES panel's AUTOTILE switch shows the
terrains of the open map's tilesets instead of its metatiles: pick one and paint; ERASE TO paints the base (a land
terrain, GROUND by default) back. Every stroke is one undo. src/maker/maker_autotile.c (format and the whole method at
its top), the editor's side maker/maker_mapview.cpp (AutoPaint, AutotilePanel) and the TILESETS window's TERRAINS tab
(maker/maker_tilesets_ui.cpp).
- Learned, never written by hand, the first time a map of a tileset pair is painted (about a second): the primary's
  terrains from every map using it (24 at most), the pair's own from its maps (14). A terrain is a centre tile the maps
  surround with itself, or a 2x2 / 2x1 / 1x2 repeating pattern (trees; a pattern made of another terrain's centre is
  dropped). Its tiles: the centre, and tiles beside it on the tileset's sheet (8 a row: a path's 3x3 block, the pond's
  rim under its water) that lie beside it on the maps in 40% of their uses, rings outward (a path two tiles thick, its
  top edge over its bottom edge, is found). A tile in none that lies between two kinds (water above, land below: the
  pond's lip, tile 2) goes to the side whose behavior it shares. Kinds: water (surfable), wall (the maps give its centre
  collision), land.
- What a terrain draws: by RPG Maker's 47 shapes (which of the 8 neighbours are the same terrain; a corner only counts
  where both sides beside it do), its place in its pattern (a tree's half) and the kind around it (the four beside it
  count twice; a tie goes to water, then a wall). A rarer land beside a land terrain is no edge to it (a pale patch draws
  its own edges). A tie between tiles goes to the one used most at that shape against anything. Unseen: the nearest
  shape seen against the same kind (when it's seen 40 times), else the plain centre: never a wrong edge.
- Painting: the stroke's tiles become the terrain (a pattern's whole units: whole trees); they and their ring are drawn
  again, the ring only where its own shape or surroundings changed (the map's art stays). Collision and elevation: the
  map's own for a tile it already has, else what the maps give it.
- The user's rules, RPG Maker's way: a terrain is its 3x3 block (corners, edges, centre) and 4 inner corners
  (slots: SlotOf / sSlotShape). TERRAINS: a click on a slot, then on a tile, sets every shape that slot stands for;
  right-click: as learned. NEW AUTOTILE: a click on the top-left tile of a 3x3 block on the sheet (INNER CORNERS FROM A
  2x2 adds those). Hide / rename. MORE SHAPES (folded): the 47 one by one. Kept in MoemonMaker/autotile/
  PRIMARY+SECONDARY.txt (`terrain`, `name`, `hide`, `fix CENTRE SHAPE PHASE TILE`); editor-only, published with the rest.
- Tests tools/test/maker_autotile.sh (ROUTE 101: the pond's rim, water and lip, a bite erased, a sand path, whole trees,
  undo, a slot fix kept and used, an autotile of the user's own from a 3x3 block; the learned rules redraw about 90% of
  ROUTE 101's terrain cells as they are). Harness: `maker autotile on|off`, `terrain CENTRE|NAME`, `erasebase NAME`,
  `autopaint X Y`, `autorect X0 Y0 X1 Y1`, `autofill X Y`, `autoredraw`, `dumpblocks X0 Y0 X1 Y1`, `tileset terrains`,
  `tileset slot CENTRE SLOT TILE`, `tileset newblock TOPLEFT [INNER]`. MOEMON_MAKER_ATDEBUG=1 lists each terrain's tiles.

## The 1.82.0 fixes (SINNOH, JOHTO, KANTO, the GAME CENTER)
- SINNOH's stairs: Platinum's WARP_STAIRS_EAST / WEST are the tile beside the stairs, walked off into them. build_pack.py
  STAIRS gives them Emerald's unused behaviors 0x5C / 0x5D (up, east / west) and 0x5E / 0x5F (down), arrow warps
  (metatile_behavior.c MetatileBehavior_IsSinnohStairs, SINNOH only), carried up or down by DoSinnohRideWarp, no arrow
  sprite. Test sinnoh_* (the house's stairs: walk beside them, nothing; walk into them, the floor changes).
- SINNOH's people: Platinum's sheets stand on row 29 of 32, Emerald's on 30: build_gfx.py feet_shift moves them down.
- Story people on Platinum's story: s3d_legends.c skips the old written story's battle rows (they cleared FLAG_HIDE_
  ROUTE_201_RIVAL on every visit). Test sinnoh_platinum_verity. The lab's first visit: gen_scripts.py converts
  GivePokedex and BufferPlayerCounterpartStarterSpeciesName (sinnoh 6 ..., 1: the counterpart's). Test sinnoh_platinum_lab.
- Quetzal's setmaplayoutindex numbers are Quetzal's layout ids (quetzal_rip/layouts quetzal_layout_id): the scripts name
  LAYOUT_ constants now (import.py fix, tools/test/check_scripts.py refuses a number). Three alternate layouts no map
  header points at were never ripped: SEAFOAM B3F / B4F with the currents stopped (899 / 900) and DUNSPARCE TUNNEL dug
  out (940). tools/quetzal_rip/rip_alt_layouts.py QUETZAL_ROM reads them from Quetzal's layout table (ROM 0x930A8C,
  entry = id - 1; ROM_MAP.md's 0x08939B54 is not it) into the rip and data/layouts (appended: no number moves);
  `mp layout` prints the layout a map shows; test region_alt_layouts.
- JOHTO's / KANTO's PC: FireRed's tiles 0x62 / 0x63 (field_specials.c PcTilePair). Test region_pc_tile.
- The BICYCLE (item 360) rides as the MACH BIKE. Test region_bicycle.
- Fossil lines are never wild before the region's LEAGUE (mp_region.c MP_WildSpeciesOk). Test region_fossils.
- JOHTO's BERRY patches: never a sprite of their own (the map's fruit tree is the tree, ripe or not, as in Crystal; until 1.91.0
  the ripe BERRY tree showed over it), Crystal's "There's nothing here…" otherwise, replanted when picked
  (mp_apricorn.c MP_JohtoBerries_*). Test johto_berry_patch.
- The GAME CENTER away from HOENN: the guide charges the admission, 3F's four patrons are OBJ_EVENT_GFX_VAR_0-3
  (MP_Region_GameCenterLooks), the coin counter names the region's GAME CORNER (MP_Region_BufferGameCorner). The CARD
  CLUB people use MP_Region_BufferName and give no second CARD CASE.
- Map pictures (mp_mappic.c) take the day tint (gMpScenePixel) as the map's tiles do.
- Battle weather keeps off every sprite but the battlers, and half of it off them too: gba_easy_draw.c records each
  pixel's sprite palette (gMpPixelObjPal), mp_battleweather.c MayCover.
- GB2 printed art: tools/tcg/trim_printed_rects.py moves the rectangles' edges past the card border; tcg_gfx.c
  CleanArtCorners cleans what's left in a rounded corner.
- JOHTO's item ball sprite 59 is drawn as 15006 (gen_objects.py DRAWN_AS); ETHAN's back picture frames reordered
  (moemon_chars/import.py BACK_ORDER).
- The TOWER pillar (SPROUT TOWER, TIN TOWER) is Quetzal's object 16066 (five frames), not map tiles: gen_objects.py
  OBSTACLE_ANIMS gives it object_event_anims.h sAnimTable_QzTowerPillar (Crystal's TilesetTowerAnim: 0 1 2 3 4 3 2 1,
  16 frames a step, for every anim index) and event_object_movement.c UpdateObjectEventSpriteAnimPause keeps it
  running (a standing object's facing anim is paused). Test johto_sprout_pillar (check_pillar_sway.py).
- Where Quetzal's KANTO layouts differ from FireRed's, FireRed's win (the user, 2026-11-03): tools/quetzal_port/
  frlg_blocks.py puts FireRed's blocks back in data/layouts at import (the rip keeps Quetzal's bytes); so far SEAFOAM
  B3F's two ledge-side tiles. The three alternate layouts are FireRed's own byte for byte.
- The MAGNET TRAIN (data/scripts/mp_region.inc, MP_MagnetTrainOpen: either LEAGUE + the S.S. TICKET) rides Crystal's
  scene (engine/events/magnet_train.asm) in src/mp/mp_magnettrain.c with art from tools/quetzal_port/gen_magnet_train.py
  POKECRYSTAL_DIR: BG1 the scenery (Crystal's 18 rows a row lower; the GBA's extra top and bottom rows carry on the
  trees), BG0 the train's band (tile 96, past the art, is the clear one: tile 0 is opaque), both VOFS cleared (the
  field's camera leaves BG1's scrolled). Test region_train_ride: tools/test/check_train_scroll.py checks two frames in a
  row differ in every 8-pixel row outside the train's band and that trees fill the top and bottom rows.
- No drop shadow in tall grass (mp_shadow.c InGrass), as the game's own grass covers the feet.

## 1.82.1: no shadow behind a tile drawn over the feet
- mp_shadow.c FeetCovered: a NORMAL / SPLIT metatile's top layer (BG1, over sprites at priority 2) with 8 or more of the
  32 pixels of its bottom two rows drawn hides the owner's feet: no shadow (it peeked out under a 2x1 tree's leaves,
  the user's picture). Followers and Garden POKeMON by their feet against the player's (SpriteFeetCovered). The GAME
  CENTER's counters are its pictures' "over" layer, not tiles: mp_mappic.c MP_MapPic_CoversFeet (the same 8 of the
  bottom rows' 32 pixels). Tests shadow_covered, shadow_covered_tree, shadow_covered_gamecenter (check_shadow_covered.py).

## JOHTO's phone, Crystal's (1.83.0)
- tools/quetzal_port/gen_phone.py POKECRYSTAL_DIR -> src/data/qz_phone.h: Crystal's 28 trainer contacts (data/phone/
  phone_contacts.asm; BILL, BUENA and the BIKE SHOP aren't in), every phone script (engine/phone/scripts but MOM's and
  ELM's, which mp_pokegear.c already has), the number-asking std scripts (engine/events/std_scripts.asm) and each
  contact's trainer `.Script` on its map, as bytecode for src/mp/mp_qzphone.c (Crystal's semantics: `end` returns
  from a call, the conditions test the last value); the words (data/phone/text, data/text, maps) as paragraphs run
  together, paged by the game to its windows; rematch teams Crystal's (data/trainers/parties.asm), the first fight the
  Quetzal trainer of the same name on the contact's map (Quetzal split ROUTE 26 and joined the LIGHTHOUSE floors).
- Field: data/scripts/trainer_battle.inc EventScript_NoNormalTrainerBattle asks QzPhone_TrainerTalk first, so a beaten
  contact runs Crystal's own script (rematch when ready, the gift kept for the player, the number asked once, then
  again); data/scripts/qz_phone.inc's loop asks QzPhone_Step what to show (text in gStringVar4, YES / NO, giveitem, a
  rematch through BattleSetup_ConfigureTrainerBattle's no-intro battle with Crystal's beaten words, the registration
  fanfare). Rematch teams go in through MP_Region_TrainerData (MP_QzPhone_RematchTrainer).
- Calls: field_control_avatar.c, each step in JOHTO or KANTO, a registered contact not on the map calls every few
  hundred steps (QzPhone_EventScript_IncomingCall). OPTIONS > CO-OP > MOENAV CALLS: BATTLES plays the call silently
  first (its own seed, the state put back) and lets only a call asking for a battle ring, as HOENN's MOENAV.
- POKéGEAR: the phone book is MOM, PROF. ELM, then the numbers (CLASS and name, scrolling); calling one plays its
  callee script's words (MP_QzPhone_Call), two lines a page.
- Crystal's story marks: Quetzal's fly flags (0x11BE-0x11C5, VERMILION 0x2262), badge flags, VAR_QZ_0x500A for the RADIO
  TOWER (6-9 ROCKETS in it, 10 cleared; the ROCKET HIDEOUT counted cleared from 6), the LEAGUEs; the day's BUG-CATCHING
  CONTEST, the DEPT. STORE sale and KANTO's SNORLAX read as not yet. Swarm news (RALPH, WILTON, ANTHONY, ARNIE) is told
  but no swarm appears yet.
- State: region vars 0x5240-0x5258 (numbers, Crystal's phone flags, fight counts, the step count). Debug `mp qzphone
  register|ready|fights|steps|moenav|call N [V]`. Tests johto_phone, johto_pokegear_contacts, johto_phone_battles.

## Voyages between regions, the first arrival's guide, KANTO's TVs (1.83.0)
- src/mp/mp_voyage.c MP_Voyage_Begin(eastbound, faded): FireRed's ferry scene (pokefirered src/seagallop.c, its art in
  graphics/moemon/voyage): the sea on BG3 scrolling 0x600 a frame, the ferry crossing with its wake every 5 frames,
  FireRed's letterbox (WIN0, rows 24-136; the backdrop black), 140 frames, then the fade and WarpIntoMap to the warp set
  before it (in DoWarp's place). The port's music plays on through it, as FireRed's. Logs `voyage: east|west|arrived`.
- qz_specials.c TravelNow: every boat trip between regions (and a friend following the host's trip) sails it, east when
  the destination comes later in HOENN, JOHTO, KANTO, SINNOH; the MAGNET TRAIN keeps its own ride.
  QzDoSeagallopFerryScene: the SEVII ferries, east / west by FireRed's sTravelDirectionMatrix (the script has faded the
  screen: faded TRUE).
- The first boat to JOHTO / KANTO (mp_region.c MP_Region_FirstBoatIn) comes in at OLIVINE's port (8,16) / VERMILION's
  dock (24,32) with VAR_REGION_ARRIVAL 0x52FD = the region; the ports' frame scripts (Moemon Kai lines in
  Johto_OlivinePort / Kanto_VermilionCity scripts.inc) run data/scripts/mp_region.inc EventScript_RegionArrival*: the
  port's sailor (local id 1 / 4) says the professor asked him to meet the player and warps them to NEW BARK's / PALLET's
  room. A new game started there and the MAGNET TRAIN still go straight to the house (MP_Region_GoToStartHouse).
  SINNOH's CANALAVE sailor was already that. tools/quetzal_port/story_vars.py reads include/mp_region.h's var names.
- tv.c SetTVMetatilesOnMap does nothing on a FireRed-tileset map (isFrlg): METATILE_Building_TV_On / Off are Emerald's
  numbers, which drew another tile over KANTO's / JOHTO's TVs when a HOENN show was on the air.
- Tests region_voyage (HOENN -> KANTO first trip, the guide, back west), kanto_seagallop (`mp seagallop FROM TO`),
  kanto_tv (`mp tvscreens [off]`).

## SINNOH's doors, moving lakes and the feet row (1.83.0)
- Doors: Platinum's door props (ov5_021D431C.c's list: door01, the wooden, iron, POKéMON CENTER, gym, DEPT. STORE...
  doors; the elevator's, a texture pattern, isn't played) carry 2 or 4 joint animations (open, close; four: walking
  in, then walking out). tools/sinnoh/build_pack.py (pack version 7) bakes each one's frames as meshes (door_frames)
  and turns a step warp with a door prop on it or beside it (door_at, Platinum's three-tile box) into MB_ANIMATED_DOOR,
  so the game's own door warp runs (field_screen_effect.c Task_DoDoorWarp / Task_ExitDoor); field_door.c hands its
  calls to src/sinnoh/s3d.c on SINNOH's maps: S3D_DoorAnimate (0 / 1 walking in, 2 / 3 walking out; a task the field
  waits on), S3D_DoorClose, S3D_DoorSound (sliding / the DEPT. STORE's chime: SE_SLIDING_DOOR, hinged: SE_DOOR). The
  door left open keeps its last frame until it shuts. Logs `[s3d] door N at X,Y: animation K`; `mp s3ddoor K` plays one
  in front of the player.
- Buildings drawn as Platinum draws them: build_model_matshp.dat (fetch_decomp.sh PARTS 22) lists the (material,
  shape) pairs of 478 building models; map_prop.c draws them one by one with the prop's transform and the position
  scale only, their nodes left out (nitro.py Model.draw_matshp). A house's own copy of its door hangs off a node at the
  doorway, and Platinum's way leaves it inside the house, so the door prop is what's seen (14 towns' pictures are
  otherwise the same pixel for pixel).
- Moving textures on props: an NSBTA (texture SRT: nitro.py Bta0 / SrtAnim, translation in texture sizes, rotation
  left out) on a looping prop is baked frame by frame like the joint animations (build_pack.py prop_frames): LAKE
  VERITY's water (prop 311, 61 frames a loop) and the other lakes and pools.
- The feet row: Platinum's sheets stand on row 29 of their frames, Emerald's on 30; build_gfx.py feet_shift now takes
  the standing frames only (112 sheets step down to row 30, and judged by those weren't moved).
- Tests sinnoh_doors, sinnoh_lake_water (tools/test/check_lake_water.py), sinnoh_feet_row (tools/test/check_feet_row.py).
- (1.83.0) Sprite palette slots 16-63 in a palette mask: battle_anim_throw.c SpriteCB_Ball_FadeOut faded
  `1 << (slot + 16)`; with the ball's palette in slot 17 that wrapped to bit 1, BG palette 1, the battle's YES / NO
  frame, left white after every catch. It fades by slot now (MP_BeginSpritePaletteFade); the battle animations' and the
  trade's masks use MP_SPRITE_PAL_BIT (palette.h: 0 for slots 16-63, no fade rather than the wrong palette's).
  Test catch_yesno_frame (tools/test/check_yesno_frame.py); `mp dumppltt FILE` / `mp dumpvram FILE` write into the
  test's picture folder for a relative FILE.

## KANTO / JOHTO restored toward FireRed / Crystal (1.88.0, the audit: docs/REGIONS_AUDIT.md)
The audit's findings are in docs/regions_audit/<AREA>_findings.md, the user's decision per case in docs/REGIONS_AUDIT.md
(JOHTO strictly Crystal; Gen 5+ legendaries only from MOEGATCHA). Tools and conventions for the work:
- `FLAG_KAI_GONE` (include/constants/kai_regions.h, always set by mp_region.c on load / new game): a Quetzal person or
  thing taken out wears it as its object flag, so the map's local ids stay as they are. New JOHTO / KANTO flags of
  this game's own go in kai_regions.h (free numbers in Quetzal's ranges; the map scripts, map events and C see it).
- tools/quetzal_port/crystal_words.py MAP LABEL [OURS]: Crystal's text from pret/pokecrystal as `.string` lines.
- Raw Quetzal trainer numbers in settrainerflag / cleartrainerflag are TRAINER_QZ_<n> now (raw ones went through
  TRAINER_FLAG into the special flags and past them: memory corruption on every gym win).
- qz_specials.c QzClearSeagallopRestrictions does nothing (it cleared KANTO's GAME CLEAR / CHAMPION flags);
  mp_region.c KantoLeagueFlags gives them back to saves with KANTO's LEAGUE on record.
- JOHTO's roaming RAIKOU / ENTEI: src/mp/mp_johto_roamer.c (Crystal's rules and RoamMaps; chunk JRMS; the BURNED TOWER's
  special MP_JohtoRoamer_Init; saves past the scene get them on load: MP_JohtoRoamer_CatchUp); their static objects are
  hidden (RefreshStatics); roamer.c's HOENN roamer only roams HOENN. Debug `mp jroamers [init|SLOT|meet]`; test johto_roamer.
- FireRed's boulders that fall through holes: field_player_avatar.c MP_BoulderFallThroughHole (the reveal flag in the
  template's trainer type; holes are non-animated door warps here), mp_world.c for friends' pushes; SEAFOAM B4F's
  current QzSeafoamCurrentEffect = FireRed's stop-surfing north. Test kanto_boulder_hole.
- KANTO's BIRTH ISLAND: field_specials.c's DEOXYS rock code takes FireRed's vars there (0x5101 level, 0x5102 steps,
  0x220B done) and moves the rock on the current map. Test kanto_birth_island.
- RADIO TOWER 1F: Crystal's RADIO CARD quiz (FLAG_JOHTO_RADIO_CARD gates the POKéGEAR's RADIO card; saves past
  Quetzal's WHITNEY quiz get it); WHITNEY's door guard and quiz gone. Test johto_radio_card.
- CHARCOAL KILN: FLAG_JOHTO_GOT_KILN_CHARCOAL, FARFETCH'D shown once HM01 is given (test johto_kiln). PRIMAL CHAMBER walled up
  (Mansion B1F's warp out, setmetatile 31,2). MAXIE / ARCHIE, ICE PATH's SWINUB, the FLOWER SHOP's gift girl and stalls,
  NEW BARK's ROUTE 27 guard: FLAG_KAI_GONE. Quetzal's NEW BARK berry planting removed.
- Also in 1.88.0: FireRed's hidden COINS (obtain_item.inc EventScript_MpHiddenCoins: a hidden spot with ITEM_NONE holds
  COINS by its flag, mp_region.c MP_HiddenCoinsAmount; test kanto_hidden_coins); VERMILION's pier after the S.S. ANNE
  sails ("The ship set sail.", FireRed's harbor words); start_menu.c sets FireRed's FLAG_OPENED_START_MENU (0x21E7);
  JESSIE & JAMES retired (qz_specials.c TravelingEvent hides them always); tools/quetzal_port/kai_gone.py takes a map's
  Quetzal objects / last warp / signs / triggers out; CERULEAN CAVE 2F's ladder to Quetzal's RAYQUAZA room drawn over.
- 1.89.0 (the audit's batch B):
  - The VICTORY ROAD gate between JOHTO and KANTO is customs, not a walk: its doors are triggers (VAR_TEMP_9) running
    data/scripts/mp_region.inc EventScript_RegionGateToKanto / ToJohto; qz_specials.c MP_RegionGateCross checks both
    LEAGUEs and the GLOBAL PC room, keeps the POKéMON in VAR_0x8005, sends the rest to the PC and travels
    (MP_Region_Travel). EventScript_RegionCustomsPick is customs without the first-visit greeting. Test region_gate_walk.
  - KANTO's rival is named by the player (FireRed's OAK's lab scene): VAR_KANTO_RIVAL_NAME (0x514C-0x514F),
    qz_specials.c NameRival(region) / MP_KantoRivalName / MP_JohtoRivalNameHere; online the room's name rides the
    rules (mp_main.c MP_RoomRivalName(region)); KANTO's lines say {RIVAL} where Quetzal wrote BLUE. Test kanto_rival_lose.
  - POKéMON TOWER 6F's MAROWAK is FireRed's ghost battle: battle_script_commands.c gMpUncatchableWild (set by
    QzStartMarowakGhostBattle_, cleared at the battle's end) makes a ball BattleScript_MpBallDodged. Test kanto_marowak_ghost.
  - FireRed's SELPHY (FIVE ISLAND's RESORT GORGEOUS): her request (VAR_QZ_0x5141 / 0x5142) and 250 steps to show it
    (VAR_KANTO_RESORT_STEPS, field_control_avatar.c MP_ResortGorgeousStep). Test kanto_selphy.
  - ICEFALL CAVE 1F's thin ice: field_tasks.c step callback 8 (FireRed's STEP_CB_ICE, metatiles 0x35A / 0x35B, temp
    flags 1-9 keep the cracks until the map reloads; VAR_TEMP_1 drops the player to B1F). Test kanto_icefall_ice.
  - Crystal's GS BALL: GOLDENROD's POKéMON CENTER (a receptionist, object 10, at the door once JOHTO's LEAGUE is beaten:
    MP_JohtoGsBallReady, FLAG_JOHTO_GOT_GS_BALL); KURT keeps it a day (FLAG_JOHTO_GAVE_GS_BALL, daily
    FLAG_DAILY_JOHTO_KURT_GS_BALL); ILEX's shrine calls CELEBI once. Debug `mp newday` (a new day for the daily events
    without touching the clock: the clock is always the PC's, so `mp weekday` alone never passes a day). Test johto_gs_ball.
  - Crystal's rival after the LEAGUE: INDIGO PLATEAU's POKéMON CENTER on Mondays / Wednesdays (FLAG_DAILY_JOHTO_PLATEAU_RIVAL),
    DRAGON'S DEN B1F on Tuesdays / Thursdays (FLAG_JOHTO_HIDE_DEN_RIVAL); special MP_JohtoWeekday. Test johto_rival_days.
  - Also: LAKE OF RAGE's RED GYARADOS shiny (script_pokemon_util.c MP_MakeScriptedWildShiny), Quetzal's viewpoint pans
    gone, MAHOGANY's old man by VAR_QZ_0x500C, BAOBA (Quetzal's SAFARI quest) gone until case 62's SAFARI ZONE.
- 1.90.0 (the audit's batch C, KANTO):
  - tools/quetzal_port/firered_words.py MAP LABEL [OURS] (FireRed's text, POKéMON as MOéMON, POKéDEX as MOéDEX, ' as
    ’; a local pokefirered under POKEFIRERED_DIR or GitHub) and restore_words.py with its list restore_words.txt
    (OUR_MAP / data path, OUR_LABEL, fr|gsc, THEIR_MAP, THEIR_LABEL): every text put back is listed there, by case.
  - FireRed's move people on Emerald's specials: FUCHSIA's MOVE DELETER, the COPYCAT's MIMIC (a POKé DOLL), TWO
    ISLAND's MOVE MANIAC (MULTI_QZ_0x6D mushroom menu), CAPE BRINK's starter tutor (TUTOR_MOVE_FRENZY_PLANT /
    BLAST_BURN / HYDRO_CANNON 30-32: party_menu.c CanLearnTutorMove gives them to VENUSAUR / CHARIZARD / BLASTOISE
    only; qz_specials.c MP_CapeBrinkLeadMove / MP_CapeBrinkTaught, flags 0x2226-0x2229), CELADON 3F's COUNTER.
    Tests kanto_move_people, kanto_cape_brink.
  - DAISY: the TOWN MAP (item_use.c ItemUseOutOfBattle_TownMap: the region map from the BAG or registered), her rest
    line, grooming after KANTO's LEAGUE every 500 steps (VAR_KANTO_MASSAGE_STEPS, MP_DaisyMassage) and her
    friendship reading. CERULEAN's BIKE SHOP (MULTI_QZ_0x57 is FireRed's BICYCLE ¥1,000,000 row). Test kanto_daisy_bike.
  - Size records on Emerald's code: pokemon_size_record.c Get/CompareMagikarpSize, Get/CompareHeracrossSize (vars
    VAR_KANTO_MAGIKARP_SIZE / VAR_KANTO_HERACROSS_SIZE). Tests kanto_size_records, kanto_size_heracross.
  - RUIN VALLEY: fldeff_cut.c SetUpFieldMove_Cut asks qz_specials.c MP_RuinValleyCutCheck first; CUT from the party
    menu below the door opens it (debug `mp usecut`; test kanto_ruin_valley_cut). ROCK TUNNEL requires FLASH.
  - GIOVANNI leaves VIRIDIAN's GYM after his farewell (FLAG_KANTO_HIDE_GYM_GIOVANNI; debug `mp beattrainer ID`; test
    kanto_giovanni_leaves, with FIVE ISLAND's POKéMON JOURNAL). The WATER LABYRINTH's TOGEPI EGG (test
    kanto_togepi_egg). The SEAGALLOP: FireRed's prompt, VERMILION once BILL's first trip is over, ISLANDS 4-7 by the
    RAINBOW PASS alone. TWO ISLAND's growing shop (the tickets in its last list). MELOETTA out of the CHANSEY dance.
- 1.91.0 (the audit's batch D, JOHTO, first part):
  - crystal_words.py reads Crystal's shared texts too (MAP may be a path: data/text/common_3), and turns text_ram
    buffers into {STR_VAR_1/2/3}, {PLAYER}, {RIVAL}. restore_words.txt lists every JOHTO text put back, by case.
  - MANIA lends SHUCKIE (qz_port.c qz_givestorymon 2: Lv15, ORAN BERRY, OT MANIA / 518 re-keyed after
    GiveMonToPlayer by MP_SetBoxMonOtIdKeepData; VAR_QZ_0x501D 4 lent, 5 done; FLAG_DAILY_JOHTO_SHUCKIE 0x925);
    qz_specials.c MP_ReturnShuckie scans the party (150+ friendship: it stays). The SANDSTORM house's loyalty check
    (MP_LeadFriendship, 150). LAKE OF RAGE's MAGIKARP record (Get/CompareJohtoMagikarpSize, VAR_JOHTO_MAGIKARP_SIZE
    0x5040, FLAG_JOHTO_MAGIKARP_RECORD 0x104A, FLAG_JOHTO_ELIXER_STANDBY 0x104B). The ROUTE 43 toll (1000 while
    FLAG_QZ_0x1051 is unset). Test johto_crystal_people.
  - DRATINI: qz_givestorymon 4 is Lv15 with Crystal's EXTREMESPEED moveset; the wrong-answer one Lv15 too.
  - BLACKTHORN's MOVE DELETER (FUCHSIA's script, Crystal's words; test johto_move_deleter). ECRUTEAK's ITEMFINDER
    (FLAG_JOHTO_GOT_ITEMFINDER 0x10A3). TOHJO FALLS: MOON STONE, the SUPER ROD fisher gone. ROUTE 32's guard: the
    ZEPHYRBADGE, then the EGG errand. MAHOGANY's RAGECANDYBAR and ROUTE 43's MAHOGANY gate follow the hideout
    (VAR_QZ_0x500C >= 14).
  - JOHTO's BERRY patches never draw a sprite (event_object_movement.c SetBerryTreeGraphics /
    MovementType_BerryTreeGrowth_Normal): the map's fruit tree is the tree (docs/user_images 68).
- 1.92.0 (the audit's batch E, JOHTO, second part):
  - Crystal's WEEKDAY siblings (tools/quetzal_port/fix_siblings.py): each object wears FLAG_JOHTO_HIDE_<NAME>, set or
    cleared on entering a JOHTO map by mp_region.c MP_JohtoWeekdayPeople (overworld.c, after MP_JohtoBerries_Init);
    met once (FLAG_JOHTO_MET_<NAME>), the gift keeps Quetzal's got-it flag. UNION CAVE B2F's LAPRAS out on Fridays
    (FLAG_JOHTO_HIDE_LAPRAS, FLAG_DAILY_JOHTO_LAPRAS once fought). GOLDENROD DEPT. STORE 5F's Sunday receptionist
    (FLAG_JOHTO_HIDE_DEPT_LADY, FLAG_DAILY_JOHTO_DEPT_TM 0x927; her counter tile is the clerks' talk-across one). `mp weekday D` works only while FLAG 0x51 is clear
    (FixStuckClockSave resets the offset otherwise). Tests johto_weekday_siblings, johto_friday_lapras, johto_sunday_lady.
  - Item balls hold Crystal's items (fix_item_balls.py; new balls ROUTE 30 / 26 on FLAG_JOHTO_ITEM_*); Crystal's 57
    JOHTO hidden items (gen_hidden_items.py: FLAG_JOHTO_HIDDEN_ITEM_n = 0x1600 + n, each spot checked against Crystal's
    map by eye, SPOTS in the script; elevation 0 so any height finds them; test johto_hidden_item). map_ascii.py prints
    a map's collision and objects for picking spots.
  - ROUTE 29's catching demonstration: battle_setup.c MP_JohtoCatchingTutorial (WALLY's tutorial with
    gWallyTutorialBackPic / Name / ThrowFirst; the DUDE's back picture graphics/moemon/dude_back.bin from
    gen_dude_back.py; FLAG_JOHTO_LEARNED_TO_CATCH). Test johto_catch_tutorial.
  - CHERRYGROVE's rival is qz_trainerbattle_13 (a loss doesn't black out). ELM's messages ring (SE_POKENAV_CALL) with
    Crystal's data/phone/text/elm words. GIOVANNI's leftovers and Quetzal's NUZLOCKE calls are gone. Multichoice menus
    of our own start at KAI_FIRST 240 (gen_multichoice.py checks the stock ids; touch src/script_menu.c after).
  - POKéMON in houses are OBJ_EVENT_GFX_MON_FIRST + dex objects with their cry and Crystal's line (KURT's and AZALEA's
    SLOWPOKE on FLAG_QZ_0x1085, until the WELL is saved).
- 1.93.0 (the audit's batch E, JOHTO, third part):
  - GOLDENROD's move tutor (Crystal's MoveTutorScript): FLAG_JOHTO_HIDE_GOLDENROD_TUTOR (LEAGUE + COIN CASE +
    Wednesday / Saturday, mp_region.c MP_JohtoWeekdayPeople), FLAG_DAILY_JOHTO_TUTOR 0x928, MULTI_KAI_GOLDENROD_TUTOR;
    the moves are TUTOR_MOVE_TM_FLAMETHROWER / THUNDERBOLT / ICE_BEAM (40-42, past TUTOR_MOVE_COUNT): party_menu.c
    GetTutorMove / CanLearnTutorMove use the TM's list, as Crystal did. Test johto_goldenrod_tutor.
  - Qz{Johto,Kanto}TravelingEventCheck run in every JOHTO / KANTO map's ON_RESUME and no longer write VAR_RESULT: a
    script back from the party menu (a tutor after the POKéMON forgot a move) read 0 there and took the "no" branch.
  - fix_johto_tms.crystal_text joins Crystal's "cam- " / "paign" (a split word with a space after its hyphen).
  - CIANWOOD's POKé SEER (the old woman's house; Crystal's engine/events/poke_seer.asm): qz_specials.c MP_PokeSeer
    (+ MP_PokeSeerOT / Level / Advice) on the met location and level (hatched: level 5, Crystal's EGG_LEVEL), own or
    traded by OT ID, METLOC_FATEFUL_ENCOUNTER = level only, METLOC_IN_GAME_TRADE = can't tell; no time of day (this game
    keeps none). crystal_words.py knows the wSeer* buffers and text_ram ... text_start. Test johto_poke_seer.
  - GOLDENROD GAME CORNER's TM prizes (Crystal's TMVendorScript on Quetzal's "prizes are to the right" man):
    MULTI_KAI_GOLDENROD_TM_PRIZES, 5500 coins each, additem (no obtain fanfare, as Crystal). Test johto_tm_prizes.
  - GOLDENROD's NAME RATER: Crystal's words (data/text/common_2 _NameRater*) on KANTO's LAVENDER flow
    (Common_EventScript_NameReceivedPartyMon, no OT check); his bookshelves Crystal's. Test johto_name_rater.
  - GOLDENROD UNDERGROUND as Crystal's: the HAIRCUT BROTHERS (qz_specials.c MP_HaircutBrother: Crystal's odds and
    friendship steps; FLAG_DAILY_JOHTO_HAIRCUT 0x929), the bargain merchant (Monday 4:00-9:59; MULTI_KAI_GOLDENROD_BARGAIN,
    Crystal's prices, one of each a day: FLAG_DAILY_JOHTO_BARGAIN_* 0x935-0x939), the herb lady at weekends (+ REVIVAL
    HERB), each on a FLAG_JOHTO_HIDE_* set by MP_JohtoWeekdayPeople, in the alcoves of Quetzal's flute / METEORITE /
    empty clerks; KUNI's scene gone, its triggers only move VAR_QZ_0x500A to 8. `mp hour H` sets the game clock's hour.
    crystal_words.py puts in {d:NAME} numbers from the map's DEFs. Tests johto_haircut, johto_bargain.
- 1.105.0 (the audit's batch F, JOHTO):
  - ROUTE 36's FLORIA (case 100, tools/quetzal_port/fix_floria.py, run once): by the odd tree (39,21, facing it) until
    met (FLAG_JOHTO_MET_FLORIA 0x1542), then in the FLOWER SHOP; talked to there (FLAG_JOHTO_TALKED_FLORIA 0x1543), back
    at the tree with her second line; with the SQUIRTBOTTLE (or the tree fought) in the shop for good. Her two places
    are FLAG_JOHTO_HIDE_FLORIA_ROUTE / _SHOP (0x1544 / 0x1545), set by MP_JohtoWeekdayPeople as Crystal's scripts move
    EVENT_FLORIA_AT_SUDOWOODO / _AT_FLOWER_SHOP. The teacher gives the bottle on Crystal's conditions (met, talked to in
    the shop, PLAINBADGE FLAG_QZ_0x11B4). Crystal's lines for both, ROUTE 36's lass (the GROWLITHE line gone), and the
    RUINS gate's gramps (obj 2) and officer (obj 1). Test johto_floria.
  - NATIONAL PARK and ROUTE 35 (case 101, tools/quetzal_port/fix_park.py, run once): Quetzal's man "with her by my
    side" is Crystal's PERSIAN again (OBJ_EVENT_GFX_MON_PERSIAN, its cry), the healer the mail mother (POKEFAN F, no
    healing), and the teacher walking by the sticker boys and the boy printing his POKéDEX are back; the balls are
    Crystal's PARLYZ HEAL and TM28 DIG (MOON STONE / SOOTHE BELL gone). ROUTE 35's OFFICER DIRK is no longer a
    trainer who spots you: talked to by day he only says your POKéMON look tough, at night he battles (QzIsNight, a
    special: 20:00-3:59 like JOHTO's night POKéMON). The GOLDENROD gate's fisher says Crystal's "150 kinds". Test
    johto_national_park.
  - The rest of case 138 (Crystal's small people, signs and lines):
    - ROUTE 32's RUINS gate: Crystal's officer and POKéFAN added (Quetzal kept only the boy).
    - Signs placed as primary metatile 3 (a wooden post every JOHTO map can use) with bg events: VIOLET CITY's town
      sign, SPROUT TOWER and EARL'S ACADEMY; ROUTE 33's by UNION CAVE.
    - ELM's lab window (bg 5-7,1): "He broke in through here!" from the theft (VAR_QZ_0x5004 >= 4) until VIOLET CITY
      (FLAG_JOHTO_VISITED_VIOLET 0x154A, set by VIOLET's ON_TRANSITION). ELM's house PC: five new metatiles at the end
      of johto_blackthorn_dragon_speech_house (856-860: the lab's desk computer over the house's wall and floor)
      where Quetzal had a bookshelf, with Crystal's research-paper words. The aide's four lines by stage.
    - ELM's calls follow Crystal's elm.asm by stage (mp_pokegear.c CallElm: MR. POKéMON, the theft, the EGG checked,
      the aide in VIOLET, the TOGEPI EGG, hatched: FLAG_JOHTO_TOGEPI_HATCHED 0x154B from egg_hatch.c, then
      FLAG_JOHTO_TOLD_ELM_TOGEPI 0x154C), so the lab has "I thought the EGG hatched. Where is the POKéMON?".
    - The RUINS OF ALPH chambers: the scientist's lines on Crystal's conditions (cryptic patterns, the tremor, the hole,
      every UNOWN caught: a JOHTO UNOWN dex, "<save>.region" chunk UNOC, mp_region.c MP_JohtoUnownCaught from
      HandleSetPokedexFlag). The four hidden walls as Crystal's unown_walls.asm (qz_specials.c QzRuinsWalls*): this
      one map holds all four chambers (HO-OH top left, KABUTO top right, OMANYTE bottom left, AERODACTYL bottom
      right); HO-OH leading or a WATER STONE carried open theirs on arrival, an ESCAPE ROPE used in the KABUTO chamber
      (item_use.c) or FLASH in the AERODACTYL chamber (fldeff_flash.c: usable there lit, a white flash) mark theirs
      (FLAG_JOHTO_RUINS_WALL_* 0x1546-0x1549) for the next visit; a marked wall opens with Crystal's tremor (ON_FRAME
      on VAR_TEMP_3). Reading a closed wall shows its word (ESCAPE / LIGHT / WATER / HO-OH) spelled with UNOWN icons
      (QzShowUnownWord, Crystal's DisplayUnownWords). `mp ruinsmark` acts as both used where the player stands.
      Tests johto_ruins_walls, johto_ruins_word, johto_elm_lab.
- 1.106.0 (the audit's batch G, JOHTO):
  - Case 105, Quetzal's small rewrites: no CHANSEY beside JOHTO's nurses (13 centers); GOLDENROD's center without
    the two "gold roof" people, its old woman Crystal's POKéFAN asking for EON MAIL (the game has none, so she always
    ends on Crystal's "Too bad"); ECRUTEAK's BILL gives Crystal's TIME CAPSULE speech; OLIVINE without the SAFARI ZONE
    news (JOHTO's SAFARI ZONE is case 62's) or the MARY fan, its sailor and boy Crystal's (POKéGEAR or POKéDEX line by
    ITEM_POKEGEAR); ROUTE 39 without BAOBA's HO-OH shadow scene or the "giant PIDGEY" man; ROUTE 38's TRAINER TIPS
    sign (stopping an evolution with B) where Quetzal had "NO SWIMMING"; OLIVINE GYM without the two cheering people
    and their triggers (nothing read VAR_QZ_0x500D 6 / 7), the MINERALBADGE raising DEFENSE; the warehouse grunt's
    Crystal lines; BURNED TOWER without the FIREBREATHER and BURGLAR; OLIVINE CAFE without JASMINE's dishes, its
    FISHING GURU and STRENGTH sailor in Crystal's words. Test johto_crystal_lines.
  - Case 49's JOHTO half: ILEX FOREST's HEADBUTT man (object 18) gives TM96 HEADBUTT with Crystal's words; the
    other copy (object 6) and OLIVINE's "manage moves from the summary screen" man are gone (kai_gone). Case 104: MOOMOO
    takes seven BERRIES and the farm gives TM109 SNORE. Case 15: LANCE's HM WHIRLPOOL (given since 1.101.0). The TMs
    themselves: "TM93-TM139". Test johto_tm_gifts.

## MAGIC (1.95.0: docs/MTG_DECISIONS.md, docs/MTG_HANDOFF.md)
- The rules are Forge's translated into C (src/mtg/mtg_game.c etc., include/mtg/mtg.h), reading Forge's own card
  scripts for the Premodern pool (graphics/mtg/forge.pak, built in by src/mtg/mtg_pak.c with .incbin; read once by
  mtg_integration.c Mtg_EnsureDb, ~10 ms). A card plays only when every piece of it is translated (docs/MTG_SCOPE.md).
- The collection is "<save>.mtg" (src/mtg/mtg_collection.c: cards and decks by name hash, so a rebuilt pack keeps
  saves; Mtg_GetCollection, written from Tcg_WriteSidecar, forgotten by Tcg_ForgetSidecars). Under the test harness
  its random numbers start the same (12345), so duels are dealt the same.
- Hidden until a deck (decisions 5, 6): TcgUi_CaseTabs shows a fourth tab (MAGIC; the others shorten to POKe / YGO /
  MTG / TT) and the L / R round takes in MAGIC (YU-GI-OH! <- L, TRIPLE TRIAD -> R) only once Mtg_Unlocked(): TRIPLE
  TRIAD is always the last side, tabs and round alike (the user, 2026-11-04: POKeMON, YU-GI-OH!, MAGIC, TRIPLE TRIAD); the case
  opens on MAGIC when it was used last (MTG_FLAG_CASE_SIDE) or is the only game with cards. Before a deck the regulars
  say they're only talking.
- MOSSDEEP's CARD SHOP (the GAME CORNER: data/scripts/mtg_shop.inc): the clerk (the counter man) gives a CARD CASE if
  needed and a starter (src/mtg/mtg_decks.c gMtgStarters: EMBER red, TIDEWATER blue, NIGHTFALL black, WILDWOOD green,
  DAYBREAK white; 40 cards, 17 lands), then offers the way down to the play room (warp to B1F 3,2: 1F's own stairs are
  behind the counter). B1F's stairs come back up by the front door (warp 0). Regulars (gMtgDuelists, by VAR_0x8004):
  AUGUST (the old man) and PIP on 1F, RHEA, MARLOW, TESS, NOLAN on B1F; specials Mtg_DuelistState /
  Mtg_DuelistChallenge. A win: a booster of a set into the CARD CASE (below), wins / beaten saved; a loss costs nothing.
  Once the player has a deck the clerk opens the counter (Mtg_ShopBoosters, waitstate) before offering the way down.
- The look (1.96.0, the user: "not similar to Pokemon or Yugioh at all"; then "tiny details like that to be respected,
  across all card games", and the table "more like Pokemon's ... that style of play area"): every MAGIC screen and the
  table are laid out, worded and keyed as the POKeMON / YU-GI-OH! sides' own. When one of those changes, change MAGIC's
  to match (and the other way round).
- Card faces (src/mtg/mtg_gfx.c, as ygo_gfx.c): the game's own frame (never the printed one) colored by the card's
  color (white, blue, black, red, green; gold for more than one, silver artifacts, brown lands), the mana cost as dots,
  the printed illustration, a type bar with the rarity's dot, text lines, a P/T plate; under 22 px wide the picture
  fills the card. CARD ART (gMpConfig.cardArt): FULL CARD shows the whole scan, the other two the illustration in the
  frame; CARD BACKS: the printed back or the game's own. Textures cached per size (12x17 .. 72x100).
- The printed cards: graphics/mtg/printed.bin (committed), built in by src/mtg/mtg_art_data.c (.incbin;
  json_data_rules.mk), from tools/mtg/fetch_art.py (Scryfall: each playable card's earliest old-frame printing from
  4th Edition to Scourge, the "normal" scan and the art crop; tools/mtg/art.json lists set / number / artist) and
  tools/mtg/build_printed.py (JPEG 160x223, the illustration's rectangle found by matching the art crop against the
  scan, the artist; looked up by name; cards already there kept). Rerun both as more cards play (fetch_art.py's cache
  is ~/.cache/moemon/mtg_art). The card view and the big picture credit the artist ("Art by ..."), as Scryfall asks.
  tools/mtg/test.sh checks every playable card has its picture.
- Screens (src/mtg/mtg_ui.c): HOME (the active deck's ACE CARD floating; DECKS, BINDER, PRACTICE DUEL against
  another starter, DUEL SPEED shared with the other games, CLOSE CASE; SELECT: HOW TO PLAY, tcg_guide.c's eight MAGIC
  pages), DECKS (the 8 slots, DECK RECIPES, BACK; EMPTY SLOT faded, IN USE; menu EDIT / RENAME / ACE CARD / DUEL WITH
  IT / COPY / DELETE, an empty slot BUILD A DECK / FROM A RECIPE; R: duel with it, START copy, SELECT delete), the
  recipes (the five starters built again from the cards owned, what's missing), ACE CARD (MtgCollection.ace, -1: the
  game's pick Mtg_AutoAce), the builder (POKeMON-style chips W U B R G C M L, a 5 x 2 grid with in-deck/owned, the
  deck's list on the right), the BINDER (chips with * for all, 7 x 2, xN, SELECT: every card with the unowned faded,
  NEW by tcg_new.c CARDNEW_MAGIC), a card's view (the face at 72x100, the words, rarity, artist, A: the big picture),
  the starters (CHOOSE A STARTER DECK: each by its best card), the challenge (their sprite and best card, DUEL WITH a
  deck or NOT NOW; their words first on the map: Mtg_DuelistHello -> gStringVar4), the booster (torn open, dealt out,
  turned one by one, RARE!, NEW).
- The save: "<save>.mtg" format 2 adds each deck's ACE CARD (format 1 still reads).
- The table (src/mtg/mtg_board.c), the POKeMON table's way (tcg_board.c): a 240x200 cloth mat (leather brown, gold
  lines, a soft grain) drawn once, nothing in its middle (the user: no POKe BALL-like mark), framed rows for each
  player's lands (15x20 faces, alike ones stacked with a count tab) and creatures and other permanents (22x30, an LCD
  plate of power / toughness under each, like the HP plates), centered; the opponent's cards (rows, graveyard, library,
  their spells on the stack) turned half round to face them, as the other tables do (the user, 2026-11-04); the side columns: graveyard and library piles
  (as DrawPile), the opponent's HAND, each player's LIFE plate. The hand is on the blue tray (count tab, arrow); with
  the cursor in the hand the tray comes up and the mat slides up 37 px (BarY / Pan as tcg_board.c). The step bar (UNT
  UPK DRW M1 CMB M2 END) and what just happened sit in the middle; the stack's cards there with a line to their target.
  Tooltips under / over the card under the cursor (green-framed there, gold here), prompts in the yellow-framed box,
  menus in the game's window beside the card, notes as toasts. Past a row's end the cursor goes to the piles: A on
  your library CONCEDE (asked first), on a graveyard LOOK (a grid, INSPECT for a card). B: the turn's menu (PASS, END
  TURN: passes until the opponent's turn, no attack). YOUR TURN / THEIR TURN sweep; the opponent's spells shown big as
  they're cast; cards slide to their places (7 frames); DUEL SPEED FAST shortens the sweep, the big card and the
  computer's pauses. A plays the card under the cursor (a menu when it can do more, then the target cursor, which
  starts on the opponent's side), START passes, SELECT / INSPECT shows the whole text, L held stops at every priority.
  It passes for the player when nothing else can be done, when their own spell is on top, and outside their main
  phases, the blocks and the opponent's end step.
- What happens is played out (1.98.0, the user: "actions queue up immediately without animations ... text conveyance is
  not enough, there must be clear animations ... especially on the enemy turn"): mtg_board.c draws B.view, a copy of the
  duel that trails the rules' B.duel by one event at a time (Play / StartEvent / EndEvent): each MtgEvent is acted out
  (a card from the hand or library flying to its place, a back flying to the opponent's hand as they draw, the cast spell
  flying to the stack, their spells shown big first, taps turning, attackers lunging, blocks lit with a line, damage as
  a glowing shot to its target and a number, deaths shattering into the graveyard, life plates lit with +N / -N, the
  stack's card lighting as it resolves, the step bar ticking) and told in the middle line; while it plays nobody acts
  (the computer waits, then pauses a moment), a button pressed in the last 45 frames of it is kept and used once it's
  over, and the log says "mtg: ready" when the player may act again (the test harness waits for it). Durations shorten
  with DUEL SPEED FAST (Frames). When every event has played, view = duel.
- Costs at a glance (the user): the card under the cursor shows, on its top edge, what it costs (in the hand: its mana
  cost, the generic amount numbered in a grey orb, a dot per colored mana) or what using it costs (on the table: its
  activated ability's, {T} first when it taps; lands' mana is left to their faces). Only that card, for the table's
  looks (the user, 2026-11-05).
- Tray colors (1.98.0): the hand tray on the MAGIC and POKeMON tables is in the deck's own main color (MAGIC: its cards'
  colors and its lands' mana counted; POKeMON: its Pokemon's types and its Energy cards), or what the deck's menu's TRAY
  COLOR sets (the last item, so older menu positions stay): AUTO, one of the game's colors, or any POKe BALL color the
  player has (the first 11 everyone's, the rest by MP_BallUnlock_Has). Shared kit: tcg_ui.c TcgUi_TrayRgb / DrawTray /
  TrayOpen / TrayStep / TrayDraw; TCG_TRAY_AUTO / GAME + n / BALL + n; saved per deck (TcgCollection.tray: "<save>.cards"
  format 10; MtgCollection.tray: "<save>.mtg" format 3); MP_BallStyle_Rgb gives the ball colors' shades.
- The tray by context (1.99.0, the user: "Pokemon's systems that automatically raise or lower the tray based on context"):
  mtg_board.c Refocus, once the table is still and the player may act: your turn starts -> the cursor in the hand on a
  card you can play, the tray up; their turn -> the cursor on your field, the tray down; a card played from the hand ->
  the next playable card (on your turn), else "nothing left to play" -> the field, the tray down; their spell on the
  stack and an answer in the hand -> the tray up on it; your draw shows the hand a moment (showHand); B in the hand ->
  down to the field (elsewhere B is the turn's menu); B out of a target -> back to the card in the hand; moving the
  cursor into / out of the hand raises / lowers it; DISCARD raises it. Logged "mtg: refocus: ...".
- Keywords under the name (the user): the table's tooltip has a second line with what the card has now (Mtg_Keywords:
  a pump's too; landwalk, protection), and the card views show them under the name (MtgGfx_KeywordLine).
- Choosing attackers and blockers (the user: "a little confusing"): who can't be chosen is dimmed, who can is lit; a
  chosen attacker steps forward framed red with ATTACK over it and a line to the opponent's LIFE; the prompt counts
  ("2 attacking: 5 damage if not blocked  START ATTACK!" / "NO ATTACK"; blocks: "5 damage coming! ... NO BLOCK", "2
  blocking: 1 damage still coming"); the tooltip says what A does there (ATTACK / HOLD BACK, BLOCK / DON'T BLOCK); A
  on one that can't says why (tapped, arrived this turn, DEFENDER); B clears the attackers; when picking which attacker
  to block, the ones it can block are lit. Prompts wrap to two lines as tcg_board.c's.
- The regulars have only their names (no descriptions: the user, 2026-11-05).
- Booster packs (1.100.0, the user: "a true Booster Pack implementation, the same as Pokemon and Yugioh"): the sets are
  gMtgSets (src/mtg/mtg_sets_data.c, generated with tools/mtg/sets.json by tools/mtg/fetch_sets.py from Scryfall: the 28
  core sets and expansions from Fourth Edition to Scourge, no Chronicles, each with the pool's cards printed in it and
  their rarity there; rerun it with --offline to only regenerate the C file), src/mtg/mtg_sets.c draws a booster from a
  set's cards the game plays (Mtg_CanUse), slot by slot by the set's rarity (most sets 11 commons, 3 uncommons, a rare;
  Homelands 6/1/1, Alliances 8/3/1; a rarity with none playable takes the next down), no card twice in a pack while it
  can help it. A set is on offer (Mtg_SetAvailable) once enough of it plays (23 of 28 now; more open as cards are
  translated). Held per set in MtgCollection.packs, opened counts in .opened / .packsOpened ("<save>.mtg" format 4: the
  sets by code). The CARD CASE's HOME has BOOSTER PACKS between BINDER and PRACTICE DUEL (the YU-GI-OH! side's row and
  words), a carousel of the packs (the set's colors, its rare with the highest mana value as the picture
  Mtg_SetMascot, its code, xN; the strip: the set's name and year, owned / playable cards of it), A opens one: torn,
  dealt out face down (15 in rows of eight and seven, 27x38), turned one by one, RARE! and NEW, the strip naming the
  card's rarity in that set; B goes back to the packs on the same set. A win against a regular puts a random available
  set's booster into the CASE; the MOSSDEEP clerk's counter (M_SHOP, the YU-GI-OH! counter's look with one BOOSTERS tab)
  sells any available set's for MTG_PACK_COST (12) CARD POINTS, the shared TcgCollection.dust.
- The result screen (1.100.0, the user: "the win message should be in the card game itself, just like Pokemon"): when
  the duel ends mtg_ui.c DuelEnded counts it (record, booster, achievements) and gives the table its words
  (MtgBoard_Result, as TcgBoard_Result): the regular's quote, then "A PLS booster went into your CARD CASE."; leaving it
  goes back to the map (a practice: to the case's HOME).
- Achievements (1.100.0): a MAGIC tab (C_MAGIC, between YU-GI-OH! and TRIPLE TRIAD) in src/mp/mp_achieve.c: mtgstart,
  mtgwin1 / mtgwin100 (counter mtgwin), mtgregulars6 (each regular's first defeat), mtgpack50, mtgsets5, mtgkinds250,
  mtgflawless (20 life or more), mtgfast (by the duel's 10th turn), mtgdecked, mtgcounter (the table, on their spell
  countered), mtgmono, mtgdomain.
- Triggered abilities (1.100.0): src/mtg/mtg_trigger.c (T: lines; ChangesZone, Phase, SpellCast, DamageDone, Attacks,
  AttackerBlocked, AttackerBlockedByCreature, Blocks, AttackerUnblocked; IsPresent; OptionalDecider$ You). On the table
  a trigger lights its card and flies to the stack (theirs shown big first, as their spells are); a trigger with more
  than one target asks for it (MODE_TARGET, no B; a graveyard card shown big over the middle); "you may" asks YES / NO
  and an unless cost PAY / DON'T PAY beside the card asking, its words (the trigger's description) in the prompt, which
  wraps to as many lines as it needs; a sacrifice of your choice lights the permanents (MODE_PICK), a discard of your
  choice uses the hand as at the end of the turn; +1/+1 and -1/-1 counters float their number.
- The cursor and its tooltip show only once the table has been still for 8 frames with the player to act (B.still,
  ShowFocus): never on and off through the opponent's turn (the user, 2026-11-05).
- The computer is mtg_ai.c, a STAND-IN until forge-ai's translation (docs/MTG_HANDOFF.md).
- Debug: `mp mtg starter N`, `mp mtg state`, `mp mtg duel N` (a regular's challenge), `mp mtg autoplay 1` (the
  computer plays your side too), `mp mtg focus NAME` (the cursor on that card), `mp mtg put PLAYER hand|field|grave
  NAME` (a card put on the table), `mp mtg points N` (CARD POINTS), `mp mtg pack CODE N` (boosters held), `mp mtg
  table`, `mp mtg win` / `lose`, `mp mtg save`. Logs: "mtg: your move: ...", "mtg: you: played / cast / used ...",
  "mtg: duel over: ...", "mtg: opened a CODE booster", "mtg: bought a CODE booster".
- Tests: tools/mtg/test.sh (the rules, triggers, the collection, boosters, the decks), scenarios mtg_shop, mtg_play,
  mtg_show, mtg_triggers.

## One-time legendaries come back (1.101.0)
- The user (2026-11-05): "One-time legendaries (Birth Island, Faraday, etc.): return 24 h after a KO, retroactively".
  src/mp/mp_legends.c keeps each KO's time in "<save>.legends" (lines `FLAG UNIXTIME`, the PC's own clock) and on every
  map entry (script.c RunOnTransitionMapScript, before the map's scripts) clears the done flag of each KO a day old, so
  the map's own scripts show the legendary again. HOENN: sHoenn (Emerald's DEFEATED flags: BIRTH ISLAND, FARAWAY,
  NAVEL ROCK, SOUTHERN ISLAND, the REGIs, MARINE / TERRA CAVE, SKY PILLAR), recorded by battle_setup.c
  CB2_EndScriptedWildBattle on B_OUTCOME_WON. JOHTO / KANTO: every legendary of qz_static_encounters.h (qz_specials.c
  AfterStatic; JOHTO's roaming RAIKOU / ENTEI left out). SINNOH keeps Platinum's own rule.
- Retroactive: a done flag with no time kept whose POKéMON was never caught (its own CAUGHT flag, or the POKéDEX
  where caught and beaten set the same flag) comes back on the next map change. A clock turned back skips the wait.
- Tests legend_return (an old KO back, a fresh one stays, KANTO's MOLTRES back), legend_return_due
  (MOEMON_LEGEND_RETURN=0); harness `mp legendko FLAG`.

## STREAMER MODE (1.101.0)
- The user (2026-11-05): "Streamer Mode in the options menu that obfuscates TRAINER names based on Gender to one of 3
  styles ... Game Style ..., Anime Style ..., Original Style ..., as well as obfuscation of POKEMON NICKNAMES to a
  selection of 3 nicknames per-species. The name you, other players, and Pokemon receive is decided via TID and SID per
  save file, as well as NATURE for Pokémon."
- OPTIONS > CO-OP > STREAMER MODE: OFF / GAME / ANIME / ORIGINAL (gMpConfig.streamer, ini `streamer_mode`).
  src/mp/mp_streamer.c: MP_Streamer_Build lists the names on screen (the player's, friends' in the room, link players'
  in a battle; nicknames that aren't the species' own name in the party, the foe's party and the PC's open box) with
  their stand-ins; mp_textopts.c MP_TextOpts_Filter (every string the text printer gets) swaps each whole word found.
  A trainer: the style's list for their gender (16 / 16 / 20 names a gender) by TID / SID; a POKéMON: one of three made
  from its species' name ("Torcy", "Lil Torch", "Torster") by its OT's TID / SID ^ nature. Only this screen's text
  changes; the naming screen shows what is typed. Test streamer_mode (`mp streamer N`, `mp namefilter`,
  tools/test/check_streamer.py).

## TRAINER HILL's floors and the POKéTCH CALENDAR (1.102.0)
- TRAINER HILL (trainer_hill.c SetUpDataStruct): the GBA copied a challenge's header and "the floors after it" in one
  CpuCopy32 (struct TrainerHillChallenge.floors[0] read out of bounds); on the PC sFloors_* aren't laid out after
  sChallenge_*, so the floors' tiles and trainers came from whatever followed: sFloorData copies each challenge's
  floors on their own. Test trainer_hill_floors.
- POKéTCH CALENDAR (poketch.c Calendar): a touch on a day rings it, another takes the ring off, as Platinum's; marks by
  month in "<save>.poketch" (version 4: calMarks). Its days are the cursor's targets (the targets' array is 40 now: a
  month has 31). The other apps were checked touch by touch (tools: `mp poketch N`, `mp poketchtap X,Y`). Test
  poketch_calendar.
- SINNOH's locked doors (s3d.c S3D_DoorLocked, event_object_movement.c GetCollisionAtCoords): Platinum's scripts keep
  a door shut by moving its warp off it (the VALLEY WINDWORKS until the WORKS KEY); its door tile was still walkable,
  and standing on it the door's sign was under the player, so A did nothing. A door tile with no warp on it is a wall
  now. Saves holding the WORKS KEY get Platinum's "has the key" flag (0x3564) on arriving (the map's own transition
  script). Test sinnoh_works_key.


## Small touches of 1.112.0 (the user, 2026-11-05)
- **MUTE IN BACKGROUND** (OPTIONS > GAME, under SOUND; gMpConfig.muteInBackground, ini `mute_in_background`): while none
  of the game's windows has the keyboard focus (SDL_GetKeyboardFocus() is NULL: a spectate pop-out counts as the game),
  sdl2.c Platform_QueueAudio queues silence instead of the mix (still queued, so the timing stays). Test qol_bgmute.
- **Healing at BATTLE SPEED**: an HP bar that fills (receivedValue < 0: potions, FULL RESTORE, REVIVE, healing moves) takes
  one more step every 20 frames x (ANIM SPEED / 5), the room host's MP_BattleAnimSpeed (+30%: 6, 30% quicker; NORMAL:
  none). In battle every controller's CompleteOnHealthbarDone calls battle_interface.c MP_MoveHealthBar; outside it
  party_menu.c Task_PartyMenuModifyHP (logs "party hp: +N in F frames"). Test qol_heal_speed.
- **A bar never fills twice** (1.115.0, after HP bars filled, dropped to zero and filled again: LEFTOVERS in a
  sandstorm, a trainer's HYPER POTION, a foe's SUPER POTION in a Triple Battle while THUNDER WAVE landed):
  battle_interface.c MoveBattleBar used to set currValue to 0 when a bar reached its end, so any call after the end moved
  it again from empty. A finished bar now keeps its value (every later call answers -1). struct BattleBarInfo.moving
  (set by SetBattleBarStruct when receivedValue != 0, cleared at the end; free after 4 frames no one moved it) makes
  UpdateHealthboxAttribute leave a moving bar's numbers alone (HEALTH_BAR / EXP_BAR / CURRENT_HP skipped, ALL redraws the
  rest and the Triple card without HP). The HP bar and the EXP bar share one BattleBarInfo per battler. A moving HP bar
  that ever turns back logs "battle: health bar N turned back": tests foe_potion_bar, sand_leftovers, tri_foe_potion
  UNEXPECT it.
- **EGGS hatch in half the time**: daycare.c TryProduceOrHatchEgg counts an egg cycle every 128 steps (was 256; 64 in 1.132.0, 32 in 1.171.6: "Each player's own DAY CARE"), so every
  EGG, carried ones too, needs half the steps; FLAME BODY / MAGMA ARMOR still take two cycles a time on top. Test
  qol_egg_hatch (`mp giveegg SPECIES`, `mp eggsteps N`).
- **Skipping the credits**: START during the credits puts "Skip the credits?   START: skip" over the picture for 4 s
  (credits.c MP_Credits_Composite, drawn in VDraw); START again fades out and goes on from the HALL OF FAME's save
  (Task_CreditsSoftReset). THE END already takes any button. Test qol_credits_skip (`mp credits`).
- **The booster pages open on a pack**: the POKéMON side's BOOSTER PACKS page starts on the first kind with an unopened
  pack (tcg_ui.c FirstPack), as YU-GI-OH!'s and MAGIC's did; after a pack, all three stay on its kind while any are left,
  else the first kind that has one.
- **PC boxes: L2 / R2 and the grid of every box** (src/mp/mp_boxgrid.c): in the box screen's input state
  (pokemon_storage_system.c Task_PokeStorageMain, not over the party) MP_BoxGrid_Input reads L2 / R2
  (PLATFORM_KEY_SEARCH / _INSPECT: the controller's LT / RT in the PC's context, gamepad.c; Q / E on the keyboard there,
  sdl2.c, since F is TAG; main.c ReadKeys keeps them in gMpExtraHeld). A tap under 15 frames scrolls a box (as L / R's
  INPUT_SCROLL_*); a hold zooms the box (the frame from the last held frame) into its cell of a 3x3 grid of all 40
  boxes, in pages of nine: box N always has place N mod 9 (the user's rule: each of the nine places has its own zoom
  out and in), the grid scrolling a page at a time (WantScroll), the last page's empty places left empty. The user's rule: the PC's own screen stays (the PKMN DATA panel, the buttons, the arrows): the grid lives only
  in the box's place (the wallpaper at 80,16, its inside 82,42 156x116), each cell the box as the PC draws it made
  48x36 (MP_Storage_BoxWallpaper renders its wallpaper, Walda's too, the icons where CreateBoxMonIconAtPos puts them,
  mean-of-pixels shrinking with icons kept crisp), the title plate and name above in the PC's own art and title colors
  (MP_Storage_BoxTitle) for the box under the PC's own hand (its live palette). While the grid is up MpBoxGridHide
  (CB2_PokeStorage, before the OAM is built) turns BG2 off and hides the sprites on the box (arrows kept), so the
  PC's backdrop shows between the cells; they come back as they were. D-pad moves, A or L2 / R2 picks
  (INPUT_MP_JUMP_BOX: the stock scroll to that box runs hidden behind the grid; once the PC is back in its input state,
  MP_Storage_BoxSettled, the live box grows back from its cell over the backdrop kept from the grid), B goes back to the box it came from. Drawn over the frame
  (MP_BoxGrid_Composite; every pixel with bit 15 set: the frame is ABGR1555 and a clear bit is see-through black).
  Test qol_box_grid.
  1.179.1: the cells' icons take the colors the PC's own icons have (IconColors: a nicknamed Moemon's Stadium hue,
  MP_Hue_OfBoxMon, a Shadow Pokemon's icon as it is; SEALED gray from pokemon_icon.c MP_GrayIconColors). The zoom in
  covers the box's whole place (the backdrop kept for 160x144 from 80,16, the title plate drawn as the grid has it):
  the top row's icons reach 14 px above the box and showed there at full size the moment a box was picked. `mp boxnick
  BOX POS NAME`; test qol_box_grid_hue (log "box grid: box B slot S hue H / sealed", shots zin_*).

## Card players' decks: variety (1.112.0, the user, 2026-11-05: "the same two decks over and over")
- **POKéMON** (src/tcg/tcg_field.c Tcg_FitOpponent): the candidates are as before (their kind's Game Boy decks of every
  tier up to the badges' cap, GB2's of their kind, GB2's practice / starter / copied decks left out: Gb2Plays), but the
  pick (Pick) is no longer "the closest, or one within 30": any deck within max(best + 60, 90) of the target counts,
  weighted by closeness and by game (KANTO 3:2 for the first game's, JOHTO 2:3 for GB2's, elsewhere even), drawn by the
  person's own number (o->pick: the same person brings the same deck while nothing changes), and the last 12 decks the
  player dueled (Tcg_NoteDeckMet at the duel's start) are passed over while others fit. CARD SCALING off: their tier's
  decks by their number, the ones met lately skipped. Special trainers: gen_special_decks.py also builds up to six GB2
  variants each (the GB2 decks of their type sharing most of their Pokemon first): 322 variants (178 + 144), rated in
  tcg_ratings.c (rate_decks.sh). Test cards_variety (`mp tcgvariety`: 20 players of each kind, 5 of each special).
- **YU-GI-OH!** (src/ygo/ygo_field.c PickGameDeck): the Game Boy Advance decks are picked the same way (window, closeness,
  the duelist's number, the last 12 met passed over: Ygo_NoteDeckMet), World Championship 2006's three times as likely
  (GameWeight). goatformat.com's deck guides (tools/ygo/fetch_goat_decks.py: 160 lists from 110 guides, cached outside
  the repository; strength 1-4 from the guide's Overview words) are in tools/ygo/npc_decks.json as game "GOAT", rated by
  rate_npc_decks.sh with the rest: only skilled duelists (level 2+, or the fourth badge on with CARD SCALING off) may
  bring them (weight 1 + strength), and a third of the named duelists (by their number) bring one instead of their own
  type's deck.
- **POKéMON card AI: retreating, as the Game Boy game does** (src/tcg/tcg_ai.c, from pret/poketcg engine/duel/ai/retreat.asm;
  poketcg2's AI is only partly taken apart, its retreat the first game's): WantRetreat scores from 128 (poisoned +2,
  confused +1, the Active can knock out the other one -5 (-35 on its last Prizes), the other can knock it out +2, weakness
  and resistance both ways, a Bench Pokemon that can knock it out +2 (+40 on the last Prize), retreat cost 2 / 3+ -1 / -2,
  no Bench Pokemon that would survive -20...) and retreats at 131, before the turn's Energy, paying with what its attacks
  need least (RetreatEnergy); a Doll or Fossil steps back for anyone who can hurt the other Active and survive it. Who
  goes in, on a retreat and on a Knock Out's promotion, is AIDecideBenchPokemonToSwitchTo's score (SwitchScore). Attacks
  that discard their own Energy or hurt their user count for less unless they knock out (ExpectedDamage). Levels below
  3 sometimes don't retreat (sHoldRetreat). Against the old AI over 3456 duels of the Game Boy decks it wins 54.6%.
  Test tools/tcg/test_ai.c (WeakCharmander).

## The opponent's turn, told (1.112.0)
The user: the card players' turns went by too fast to follow (POKéMON mostly right, YU-GI-OH! needed more, MAGIC
the most). Each table now shows a move before it's made and holds what happened a moment longer:
- **YU-GI-OH!** (ygo_board.c YgoBoard_Telegraph, ygo_ui.c): the AI's answer to a Main / Battle Phase or chain question
  is kept, the card comes out of their hand (OppHandRect shifted) or glows on the field, the line under the table
  says what they're doing ("TEST DUELIST sets a monster.", "... Normal Summons Dark Magician."), and the answer goes in
  once the table is idle again (checked with YgoDuel_Check; online duels unchanged). Every card the opponent summons
  is shown up close (BigCard), whatever its Level; their summons, sets, activations, position changes, flips, equips
  and control changes hold Frames(10) longer; 18 frames between their answers (6 FAST).
- **MAGIC** (mtg_board.c, MtgBoard_Step's computer branch): a land, spell or ability of theirs is telegraphed for
  30 frames (a glowing card back out of their hand, or their permanent lit up, and "PIP is playing a land..." /
  "is casting a spell..." / "is using X..."), their land is then shown big for two thirds of a spell's look, an
  attack is announced ("PIP attacks with 2 creatures!") and each attacker / blocker of theirs holds 24 frames;
  18 frames after each of their moves (passes stay quick). B.autoplay (the harness) skips all of it.
- **POKéMON** (tcg_ui.c): 22 frames after each of the card player's moves (14 after a pass, 8 FAST).

## Deck ratings, fitted as a whole (1.112.0)
- **YU-GI-OH!** (tools/ygo/rate_npc_decks.c): the opponents' decks are now rated by a Bradley-Terry fit of every
  result at once (the POKéMON card game's way), as Elo with the average at 1500; before, a running Elo update after
  each duel against a random opponent made a deck's rating depend on the order its duels came in. Each round every
  deck meets a different opponent (a stride round the list that changes each round), going first on alternate
  rounds; each deck also holds a draw against an average one (the prior that keeps one that won or lost everything
  finite). RATE_TRACE=1 prints each duel; RATE_ONE="A B SEED FIRST" plays just one (to look into it).
- **POKéMON** (tools/tcg/rate_decks.c): the same draw-against-an-average prior in place of half a free win (which
  pushed every rating up), and each special trainer variant now plays every rated deck 10 times (was 6).
- **TRIPLE TRIAD** (tools/tt/rate_cards.c) already fits its card ratings as a whole (a penalized maximum likelihood
  fit, pulled toward the cards' stars); rerun with the rest.
- **EDOPro's engine** (edopro/ocgcore/processor.cpp, marked `Moemon Kai`): an attacker taken away during its attack
  announcement's chain left the battle step reading a null card (steps 9, 11, 13 of BattleCommand); found by the
  rating run (decks 174 vs 370, seed 2918660262), it now just ends the attack. The game, the tests and the phone app
  all build from that source.
- **Yu-Gi-Oh! AI Tributes** (ygo_ai.c, the CARDS answer): a Tribute whose worth the engine doesn't give counts as one,
  and the AI never picks more than the question's max (it picked all three for "1 Tribute": tools/ygo/test_edo.c
  duel 4).

## MAGIC's Cycling
- `K:Cycling:COST` (MtgCardDef.cyclingCost) becomes, once the card's lines are read, the ability Forge's
  CardFactoryUtil makes for it: `AB$ Draw | Cost$ COST Discard<1/CARDNAME> | ActivationZone$ Hand | NumCards$ 1`.
  MtgAbility.fromHand (ActivationZone$ Hand, the only zone so far) and MtgCost.discardSelf (Discard<1/CARDNAME>, only
  with it); BuildPriority offers it for hand cards at any priority (before the land / spell check, so a cycling land
  cycles too) and never on the battlefield; DoAction puts the card in the graveyard as it's paid.
- The table's menu: "COST: CYCLE (DRAW A CARD)". The AI cycles a land with 5+ lands out or a spell 3+ mana beyond its
  lands, best at the end of the other's turn (mtg_ai.c ScoreBase).
- "When you cycle CARDNAME" (T:Mode$ Cycled, MTG_TRIG_CYCLED, TriggeredCard): fired as the cycling is paid; a
  ValidCard$ Card.Self trigger works from the graveyard (where the card is by then). TypeCycling and LandCycling still
  keep their cards out. TestCycling (LONELY SANDBAR, RENEWED FAITH) in tools/mtg/test_rules.c.

## MAGIC's "choose one" (1.129.0)
- `SP$ / AB$ Charm | Choices$ A,B,C` (MTG_API_CHARM, CharmNum 1 only): each mode is parsed as a spell (so it may
  target), then given the charm's kind and cost (MtgAbility.choices / charmOf). BuildPriority offers one action per
  mode (with its own targets); the stack entry is the mode's ability, so the charm itself never resolves.
- The table: a card with several modes opens a menu of the modes' own words (SpellDescription, "until end of turn"
  shortened to "this turn", up to 206 px wide). Scenario mtg_charm; a check in TestAmounts (BLUE ELEMENTAL BLAST).

## MAGIC's */* creatures and other Auras (1.128.0)
- PT:*/N or */*: MtgCardDef.starPT (bit 1 power, 2 toughness), the printed number 0; a characteristic-defining static
  (`CharacteristicDefining$ True`, EffectZone$ All, SetPower$ / SetToughness$ X counted: setPowerX / setToughX) sets
  it, and a card with a * side no such static sets stays out. Mtg_PTText prints "*/3" on the info lines and
  screens; the table's numbers are the counted ones (never green for a * side).
- K:Enchant:<spec> (MtgCardDef.enchantSpec: "Land", "Artifact", "Creature.YouCtrl"...): the Aura's spell targets that
  spec, and state-based actions check it (relative to the Aura's controller). "You may choose not to untap" is read
  (the engine always untaps: a legal choice).

## MAGIC's targets and amounts (1.127.0)
- Valid properties: `!x` and `nonX` turn any property round (one recursion in CardProp); OppOwn, YouDontCtrl,
  ActivePlayerCtrl, attackingYou, blockingSource, blockedBySource(LKI), wasDealtDamageThisTurn (marked damage).
- Amounts (Mtg_Amount): Sacrificed$CardPower (MtgStackEntry.sacPower, set as a cost's sacrifice is picked: FLING),
  Targeted$CardManaCost, Count$Domain, TargetedPlayer$CardsInHand, Count$ValidGraveyard, and /Plus.N /Minus.N /Times.N
  after a Count$Valid. TestAmounts.

## MAGIC's tokens (1.126.0)
- Mtg_TokenDef (mtg_script.c) makes a definition from Forge's token script name (colors_power_toughness[_a]_type
  words[_keywords], landwalk words too: "r_1_1_goblin_scout_mountainwalk"), kept at ids MTG_TOKEN_BASE (0x7000) and
  up, apart from the pool: Mtg_DbCount, collections, boosters and the binder never see them. A name it can't read
  (banding, X/X, TokenPower$...) keeps the card out. `SP$ / AB$ / DB$ Token` (MTG_API_TOKEN): TokenScript$,
  TokenOwner$ (the payer list: You, Opponent, Targeted..., triggered names), TokenAmount$; a new object per token
  entering through Mtg_MoveTo (enter triggers, ETB tapped). State-based actions send a token anywhere but the
  battlefield to MTG_ZONE_NONE (704.5d). Valid property `token` / `nonToken`.
- The table: a token's face is the game's frame with a silver token coin (a T) over its color's bands
  (mtg_gfx.c TokenArt); it appears out of the stack spot. The stand-in AI makes tokens in a main phase.
  Scenario mtg_tokens; TestTokens.

## MAGIC's lands that enter tapped, "doesn't untap", counted statics (1.125.0)
- Two replacement forms read by mtg_static.c Mtg_ParseReplacement into MtgStatic modes: MTG_STATIC_ETB_TAPPED
  (`R:Event$ Moved | Destination$ Battlefield | ReplaceWith$` an SVar `DB$ Tap | ... | ETB$ True`; ValidCard$
  Card.Self, or another card's spec with ActiveZones$ Battlefield: KISMET) checked in Mtg_MoveTo, and
  MTG_STATIC_NO_UNTAP (`Event$ Untap | Layer$ CantHappen | ValidStepTurnToController$ You`) checked in the untap
  step. Every other R: form still keeps a card out.
- Statics: AddPower$ / AddToughness$ X (or -X) whose SVar is Count$Valid ..., Number$ or Count$CardPower, counted each
  time (BLANCHWOOD ARMOR); CantBlockBy without ValidBlocker$ (can't be blocked); the Wards' `Protection:Card.Black:...`
  (and an Aura's own protection doesn't push it off: WHITE WARD). TestStatics2.

## MAGIC's regeneration (1.124.0)
- `AB$ Regenerate` / `SP$ Regenerate` (MTG_API_REGENERATE): a shield on Self, the target or `Defined$ Enchanted`
  (MtgObj.regen, cleared at cleanup). Mtg_Destroy(d, obj, noRegen) uses one instead of destroying: tapped, out of
  combat (attacking / blocking cleared both ways), damage gone; lethal damage in state-based actions goes through it,
  toughness 0 doesn't; `NoRegen$ True` (WRATH OF GOD, TERROR) passes noRegen. Event MTG_EV_REGENERATE (b 1 = a shield
  given, 0 = used). The table: a green shield in a creature's top-right corner while it has one, "X will
  regenerate." / "X regenerates!" with a flash. The stand-in AI regenerates only a creature about to die (lethal
  combat damage after blocks, or the opponent's destroy / damage aimed at it on the stack: mtg_ai.c AboutToDie).
  Scenario mtg_regen; TestRegenerate. MARLOW plays DRUDGE SKELETONS.

## MAGIC's costs beyond mana (1.123.0)
- MtgCost (mtg_internal.h): `Sac<n/Type>`, `Discard<n/Type>` / `Discard<n/Random>`, `PayLife<n>`, `Exile<1/CARDNAME>`,
  `Return<1/CARDNAME>` (a part's description after a second '/' may have spaces: ParseCost joins it). Payable checks
  in BuildPriority (Mtg_CostPayable: the card being cast pays no discard). DoAction pays life, the random discard and
  the self exile / return at once (PayOtherCosts), then Mtg_Answer asks each sacrifice and discard as MTG_Q_CHOOSE's
  PICK with query.forCost (1 / 2) before anyone gets priority; the answers go to PayCostPick, not the resolution.
  Mana abilities with such costs stay out (they're used by paying). Not yet: X amounts, `Discard<0/Hand>`,
  ExileFromGrave / ExileFromHand / ExileFromTop, tapXType, Mill, "Sacrificed" amounts (FLING).
- The table: "Sacrifice which?  <name>" over the lit permanents, "Discard a card to pay the cost." in the hand. The
  stand-in AI takes a cost's price off an action's score (the cheapest sacrifices, 4 a card, life near the end
  counts double: mtg_ai.c CostPrice). Scenario mtg_costs; TestCosts. RHEA plays ARMS DEALER, MARLOW SONIC SEIZURE.

## MAGIC's Auras (1.122.0)
- `K:Enchant:Creature` gives the card Forge's aura spell (`SP$ Attach | ValidTgts$ Creature`, MTG_API_ATTACH): cast
  onto a target creature, it enters attached (MtgObj.attachedTo, set in FinishResolve). State-based actions put an Aura
  in its owner's graveyard when its creature has left, is no longer a creature or has protection from the Aura's color
  (its "goes to the graveyard" triggers fire, so RANCOR comes back). Statics: `AffectedDefined$ Enchanted` (Affected$
  beside it a condition on that creature), `Creature.EnchantedBy` / `enchanted` in Valid specs, `Defined$ Enchanted`
  in effects (FIREBREATHING), `Mode$ CantAttack,CantBlock` read as two statics. The AI follows Forge's
  `SVar:AttachAILogic`: Curse on the other side's best creature, Pump (or none) on its own (mtg_ai.c).
- The table (mtg_board.c DrawCard): a creature wearing an Aura has a gold mark in its corner; with the cursor on an
  Aura its creature is framed in gold, and the other way round; an Aura's line reads "PACIFISM  ON SERRA ANGEL".
  Scenario mtg_auras; TestAuras in tools/mtg/test_rules.c. PIP and RHEA play RANCOR, NOLAN HOLY STRENGTH and PACIFISM.

## MAGIC's static abilities (1.121.0)
- src/mtg/mtg_static.c: lords, anthems, keywords / landwalk / protection given to others, self statics with a
  condition, can't block / can't attack / can't be blocked by (docs/MTG_HANDOFF.md "Status (2026-11-06)"). The table
  shows what they change through Mtg_Power / Mtg_Toughness / Mtg_Keywords as before (a changed creature's numbers in
  green); landwalk or protection given by a static isn't in the keyword line under the name yet.

## MAGIC's screens like the others' (1.112.0)
- **SEARCH & SORT** (src/tcg/tcg_search.c, SEARCH_MAGIC "magic"; mtg_ui.c sSearchGame): {SEARCH} (L2 / LT / ZL, or F)
  in MAGIC's BINDER and on the builder's card side opens the shared menu: a name search, CARD TYPE, RARITY, MIN / MAX
  MANA VALUE, MIN POWER, MIN TOUGHNESS (the colors stay on the L / R chips); sorts COLOR (the list's own order), NAME,
  RARITY, OWNED, MANA VALUE, POWER, TOUGHNESS. BuildList applies it after the basic lands; the badge and empty-list
  words as the others'. tcg_search.c's order table now covers ids up to 8191 (MAGIC's run to 5408). Harness:
  `mp mtg search text X | filter N C | sort N | clear`. Test mtg_search.
- **BOOSTER PACKS** on the case's first page shows how many are waiting and is greyed out at none, as the others'.
- **The registered CARD CASE** in front of one of MAGIC's regulars (EventScript_MtgDuelist0-5) runs their own talk
  script (their words, then MAGIC's challenge), as talking to them does (tcg_field.c Tcg_FieldChallenge).

## SINNOH's JOURNAL (1.113.0)

Platinum's JOURNAL, its rules, words and notebook (src/sinnoh/s3d_journal.c; test sinnoh_journal):
- Ten pages, saved in the region side file as chunk "JRNL" (mp_region.c). A new page each day the game is loaded
  (Platinum's Journal_GetSavedPage: the pages move down, today's starts empty), titled with the date, the weekday and
  "Started from" the place; here also when the player comes to SINNOH from another region and when the JOURNAL is
  given (gen_scripts.py GiveJournal adds `sinnoh SINNOH_JOURNAL, 255`). Only in SINNOH, only with the JOURNAL in the BAG.
- What goes in, as Platinum writes it: the first visit to a town (a FLY spot unlocked on arriving: s3d_townmap.c
  Sinnoh_TownMapArrive; outdoor maps only); on a warp, out of a cave ("Got through", "Departed from" for the
  WINDWORKS, the TEMPLE, the IRONWORKS), out of the player's home ("Rested comfortably at home."), the lab, one of
  Platinum's named buildings ("Exited from" / "Departed from", sMapsInfo), into a GYM without its badge ("... was too
  tough...", taken away when its leader is beaten); wild POKéMON caught, or defeated from the fifth of the session on,
  with the time of day (encounter.c UpdateJournal); gym leaders, the Elite Four (only the last stays) and the Champion
  among the place lines, other trainers on the trainer line, its words shorter for longer names (journal_printer.c);
  a POKé MART visit's shopping (bought, sold, both: shop.c / item_menu.c SellItem; not the VEILSTONE store, the herb
  shop or CELESTIC's house), a PC Box with something moved, field moves (FieldEffectStart's Cut, Surf, Rock Smash,
  Strength, Waterfall, Dig, Sweet Scent; Fly and Teleport written on arriving, with the place; party_menu.c Flash,
  Milk Drink, Softboiled; s3d_misc.c Rock Climb, Defog), item balls (sinnoh_items.inc `sinnoh 64, 18, ITEM`, only when
  picked up), the Underground's digging, the GAME CORNER and the BATTLE FRONTIER (Platinum's CreateJournalEvent ->
  `sinnoh SINNOH_JOURNAL, TYPE, PARAM`, Sinnoh_JournalScript), friends' battles on the two online lines ("Beat X
  (Single)", mp_battle.c JournalPvp).
- The words are Platinum's banks by name (journal_entries, gym_names, month_names, times_of_day: tv_data.py
  TEXT_BANKS); places, trainers, POKéMON and items by the game's own names, as SINNOH's TV writes them.
- The screen: Platinum's notebook (f_note_gra.narc, tools/sinnoh/build_journal.py -> "JRNL" in platinum_gfx.pak, the
  boy's or the girl's, each page in its own palette) drawn as BG3's full-color picture (gba_easy_draw.c
  gMpBgPictureLine), from (8, 12) of the DS page so its title line and nine lines fit; the words printed into a hidden
  window and laid over it; LEFT / RIGHT / A turn the pages (the page lifts away over the next), B / START close.
  ITEM_JOURNAL opens it from the BAG or registered; on CONTINUE it opens first when the last page is two days old or
  more (Journal_CheckOpenOnContinue), then today's page starts. `mp journal [open]` for tests.

## SINNOH after the HALL OF FAME (1.114.0)

The post-LEAGUE places run on Platinum's own scripts (2352 of 2511 entries convert; every entry of the FIGHT AREA,
SURVIVAL AREA, RESORT AREA, STARK MOUNTAIN, ROUTEs 224-230, the BATTLEGROUND and SNOWPOINT's TEMPLE):
- Trainers only Platinum's later scripts battle, appended after every other SINNOH trainer so no id moves
  (tools/sinnoh/gen_trainers.py REMATCHES, ids 2207-2220): the eight gym leaders' rematch teams, CHERYL / MIRA /
  RILEY / MARLEY / BUCK at the BATTLEGROUND, FLINT beside VOLKNER at the FIGHT AREA.
- The BATTLEGROUND (test sinnoh_battleground): its four trainers of the day stand on the map again with the look the
  script picks (gen_maps.py VAR_LOOKS: OBJ_EVENT_GFX_VAR_1-4 through VAR_OBJ_GFX_ID_1-4, their hide flags;
  gen_scripts.py people() keeps them in the story table with Platinum's entries); GetRandomBattlegroundTrainers is
  s3d_misc.c ops 27-28 (Platinum's ScrCmd: three gym leaders, then one of the five partners, each later draw empty one
  time in nine / six; BATTLEGROUND_TRAINER_NONE 0xFFF hides the place).
- The FIGHT AREA's sailor to SNOWPOINT (TakeShipToSnowpoint): Platinum's macro's dock, world tile 356, 246 = SNOWPOINT
  (4, 54), beside its own sailor.
- SNOWPOINT TEMPLE's REGIGIGAS shakes awake (ShakeObject: s3d_misc.c op 26, the statue's sprite two frames to either
  side, the script waiting TIMES x 4 frames).
- ROUTE 224's tablet: OAK only comes with the OAK'S LETTER, a distribution event (closed with the rest of
  CheckDistributionEvent), so the tablet stays unmarked; its commands convert all the same (BufferTabletName: the
  player's name, the naming screen's "no one"). SetPlayerVolume converts to nothing (the BGM fades around it);
  WalkSlightlyFast is walk_fast.
- (gen_maps.py run again: the generated maps had drifted from hand fixes since, so only the BATTLEGROUND's map was
  kept from that run. The decomp's sparse checkout needed include/data/field/hidden_items.h for items.py.)

## MAGIC's CARD SHOP counter and structure decks (1.167.0)

The user (2026-11-07): "Players do not have enough options for structure decks at the moment. Please remember to add
them as cards are available. Expand the card shop to the parity of Pokemon's card shop, allowing rewards to be given
for completion landmarks. Allow duplicates to be sold. Instead of W/L rate in the card game menu, show Card Points
like the rest." Then: "Let's not overwhelm the player with theme decks. Please make a curated selection." And: the
user edits MOSSDEEP's CARD CLUB maps themselves; change only the scripts that point there (data/scripts/mtg_shop.inc).
- The case's HOME strip: CARDS x/y   CARD POINTS n (YU-GI-OH!'s words), no WON / LOST.
- MtgUi_OpenShop is the POKeMON CARD CLUB's counter (tcg_ui.c CounterScreen): tabs TRADE IN / CARD SHOP / PRIZES,
  L / R, the CARD POINTS shared with the other games (Tcg_GetCollection()->dust).
  - TRADE IN: Mtg_Spare (copies past MTG_TRADE_KEEP 4 and past what any deck uses; basic lands never) at
    Mtg_PointValue 1 / 2 / 6 by rarity (the POKeMON cards' values); A one, SELECT all of a card, ALL SPARES.
  - CARD SHOP: the structure decks that play (first: few, above the long list), every available set's booster
    (MTG_PACK_COST), A CARD YOU PICK (the BINDER as a price list, SHOP_BINDER: only cards the shop sells, at full
    brightness, Mtg_PointCost 5 / 15 / 50), RARE CANDY 20, PP UP 25, MOEGATCHA TICKET 30 (the CARD CLUB's).
    A structure deck: its cards into the collection, the deck into the first empty slot, preconsBought++.
  - PRIZES: a row a booster set (its next step: 25 % two boosters, 50 % three and 30 CP, 75 % the set's mascot rare,
    from Mtg_SetOwned's usable cards), the milestones (sMilestones: wins 1 / 10 / 25 / 50 / 100, boosters opened
    10 / 50 / 100, regulars 3 / all, a structure deck, sets 1 / 4 / all; each a named rare, 30 CP if it doesn't play),
    EVERY CARD (500 CP). Read from what the save counts, so old saves get theirs.
- The save: "<save>.mtg" format 5 (MtgCollection.setPrizes per set inside its set record, rewards, preconsBought);
  formats 1-4 read as before.
- Structure decks: tools/mtg/fetch_precons.py reads MTGJSON's deck lists, keeps the Premodern years' precons whose
  main deck is all pool cards (tools/mtg/precons.json, 125), and writes only its CURATED 16 (two Sixth Edition
  starters, nine theme decks, five World Championship decks; names and words of the tool's own, describing what's
  inside: MTGJSON's 7ED theme names don't match their colors) into src/mtg/mtg_precons_data.c. Mtg_PreconPlays
  checks every card at run time, so a deck appears in the shop by itself once its last card translates (test.sh
  prints what each waits for). Prices Mtg_PreconCost: 60 starter, 100 theme, 200 champion.
- Cards translated for them (2793 of 5408): DamageDealtOnce triggers (SPIRIT LINK, ESSENCE SLIVER; each damage dealt,
  as DamageDoneOnce), Counter's Destination$ Graveyard / TopOfLibrary (DARING APPRENTICE, MEMORY LAPSE), Draw's
  OptionalDecider$ True (the drawer is asked: SIBILANT SPIRIT), RearrangeTopOfLibrary (SAGE OWL: picks from the top
  down, MTG_CHOICE_PICK), "if it would die, put it on top of its owner's library instead" (MtgCardDef.diesToLibraryTop
  in Mtg_MoveTo: GRAVEBANE ZOMBIE). Tests: test_rules.c TestDeckCards, TestCollection (spares, prices, format 5,
  every structure deck's cards in the pool and the playing ones legal); scenarios mtg_counter, mtg_shop.
- Debug: `mp mtg own N NAME`, `mp mtg shop`, `mp mtg state` (also CP, decks bought, prizes, deck slots).

## MOSSDEEP's CARD CLUB: the counter's door, the play room's players, the STADIUM's fans (1.168.0)

The user (2026-11-07, verbatim): "I noticed that when you exit the MOSSDEEP B2 CARD CLUB, you appear at the entrance
of the 1F card club. I would like to reincorporate the original MOSSDEEP GAME CORNERS method of letting you step
inside the minigame room, where the table animates and lifts, and your character walks in. I would like to remove the
stairwell at the edge wall, and add a warp point and a warp indicator carpet to the map to show that the player can
walk down. Furthermore, based on any available deck in the game, I would like players of Magic in the B2 card shop to
rotate every 30 minutes, with new card player positions relative to the tables, as well as more NPCs and players who
emphatically talk about Magic in the card club. Furthermore, I would like to add more NPCs to Pokemon Stadium, who
emphatically talk about the Stadiums themselves, similar to trainers in the BATTLE FRONTIER."
- The way down (data/scripts/mtg_shop.inc EventScript_MtgClerk_Regular): the GAME CORNER's own minigame entry
  (cable_club.inc): EventScript_OpenMossdeepGameCornerBarrier (the counter at 5,2 / 5,3 lifts, SE_CLICK), the clerk
  turns to it, the player walks right and up three to the door at 5,1, hideplayer, warp to B1F warp 0.
- The way up: B1F's stairwell (blocks 2-4 x 0-1) is plain wall now; an exit mat (GenericBuilding 0x208 / 0x209,
  MB_SOUTH_ARROW_WARP: the arrow shows when standing on it) at 5,8 / 6,8, both warps to 1F warp 3 = the door at 5,1
  (it used to go to warp 0, the front door). Arriving on that non-animated door steps the player down one (the
  game's own warp exit); 1F's ON_LOAD (MtgClub_1F_OnLoad: Mtg_ClubBackDoor reads the arrival spot) opens the counter
  and sets VAR_TEMP_1, and its ON_FRAME walks the player out to 5,4 and closes the counter (as
  CableClub_EventScript_ExitMinigameRoom). The 1F map scripts point at mtg_shop.inc; CableClub_OnLoad still runs
  otherwise. Only base tiles the user's Maker edits don't touch changed (their B1F file edits rows 0-7 elsewhere).
- The play room's players (src/mtg/mtg_club.c): each half hour of the game clock (RtcCalcLocalTime: days * 48 +
  hours * 2 + minutes / 30; online the room host's clock, so friends see the same room) picks two to four of the four
  room regulars (RHEA, MARLOW, TESS, NOLAN, gMtgDuelists 2-5) and guests for the rest of six (sGuests: 12, each a look,
  words with the deck they brought, a win and a loss line), three of the four tables (the user's own tables) and at
  each the top or the bottom pair of chairs, players facing each other; someone watching one of the games and someone
  chatting stand on the carpet in the middle (its inner columns 5-6: the user, "Make sure NPC concentration is on
  the carpet area, not near the tables"; an early build's watcher in the aisle cut off the bottom right table), so
  the aisle and the tiles in front of the chairs (columns 4 and 7) stay free. B1F's ON_TRANSITION (Mtg_ClubSetUp) keeps the half hour in VAR_TEMP_2 (the room stays as it was
  while the player is there, saved and loaded too), sets VAR_OBJ_GFX_ID_0-5 (the six chairs are OBJ_EVENT_GFX_VAR_0-5)
  and moves the templates (SetObjEventTemplateCoords / MovementType), so the room's people stand where the user's
  Maker edits put them only until the room is set up.
- A guest's deck: any deck that plays, drawn per half hour: the five starters, the six regulars' decks, the structure
  decks that play (Mtg_PreconPlays). Mtg_Opponent(id) gives a regular (id < MTG_DUELISTS) or a guest
  (MTG_DUELISTS + n) with this half hour's deck; MtgUi_OpenChallenge keeps a copy (U.who) for the duel. Guests count
  for wins, boosters and achievements but not as regulars (beaten bits, the ALL REGULARS milestone).
- The chairs' scripts: EventScript_MtgDuelist2-5 keep their names (the Maker's edits key on them) and are chairs 0-3
  now, EventScript_MtgSeat4 / 5 the new two; Mtg_ClubSeat gives VAR_0x8004 from VAR_0x8005. The registered CARD
  CASE asks them too (tcg_field.c's list).
- The talkers (Mtg_ClubTalk, sTalk: 16 lines about MAGIC): two upstairs (by the right wall, the notice board) and the
  two on the play room's carpet; a new line each half hour, four different ones at a time.
- BATTLE ISLAND's STADIUM lobby: seven fans (data/maps/BattleIsland_Stadium: the PETIT, PIKA, POKé and PRIME CUPS,
  the CHALLENGE CUP, the GYM LEADER CASTLE and a reporter), each about their cup's own rules (mp_stadium_cup.c sCups),
  away from the user's Maker edit (blocks 0-1 x 6-8).
- Debug: `mp mtg club N` (the room of half hour N, the next time it's entered); logs "mtg: club slot N: ..." and
  "mtg: club talker K says line L". Scenario mtg_club (mtg_shop uses half hour 5 and the mat).

## AUTO THROW (1.169.0)

The user (2026-11-07, verbatim): "When you hold down the L button that throws a Poke Ball when pressed, you are
prompted, "Would you like to turn on Auto Throw?" If yes, a disclaimer will show at the bottom left - "Auto Throw On",
and the player will skip their turn to to immediately throw out the last ball they threw of that type. This will
continue until the Pokemon is caught, or the player runs out of that type of ball, where the menu will return to their
control. If L is pressed at any time in this interim, Auto Throw will be canceled, and player control will return to
normal. In a CO-OP battle, it works identically. The player automatically uses their turn to throw the last BALL they
used."
- The action menu (battle_controller_player.c HandleInputChooseAction): L where the quick ball works
  (MpQuickBallReady) now counts frames: let go before MP_AUTOTHROW_HOLD (30) and the ball is thrown as before (on the
  release); held, MpAutoThrowAsk asks in the message box (gBattle_BG0_Y 0, as "Switch POKéMON?") and draws the YES / NO
  box once the question is printed (drawing it earlier gives the question the box's colors). YES: MP_AutoThrow_On with
  ball:last and this turn's throw; NO / B: back to the action menu.
- On (src/mp/mp_autothrow.c): every action menu waits 20 frames, then throws (sMpQuickBall, the bag skipped as the
  quick ball does). Off when that ball can't be thrown any more (none left, ball:last changed), the battle ends
  (FreeRestoreBattleData), or L is pressed: in the action menu, or at any other moment (MP_AutoThrow_Frame in
  BattleMainCB2); the press that stops it never throws.
- Co-op: the same on each player's own turns; with two wild Pokémon the target picker is skipped for the one in front
  (the picker's own first choice).
- "AUTO THROW ON": the game's small font in a dark, gold-rimmed tag over the battle picture just above the message box
  (MP_AutoThrow_Composite from MP_BattleOverlay_Composite).
- Tests: auto_throw (on, three POKé BALLS out, NO, L stopping it), coop_auto_throw (at NA-JP lag).

## Card screens: fades, MAGIC's challenge picture and DECKS tab, the opening deal (1.170.0)

The user (2026-11-07): "I think the challenge screens still look off - compare how Pokemon and Yugioh challenge screens
look. The full trainer sprite isn't used, opting instead for the overworld sprite. Additionally, for all 3 card games,
all card game menus, there is no fading between menus or screens, so it feels like it just blinks right at you. It's
too responsive, and inconsistent with how Emerald handles fade ins and outs." Then: "when a duel in Magic begins, all
the cards are drawn to the hand at once! It's unsatisfying." And: "structure decks are still not purchasable ...
the decks shouldn't show up in the Card Points, it should show up like how Pokemon's does it!"
- Fades (src/tcg/tcg_ui.c, the canvas every card game draws through): a change of screen (ScreenKey: POKeMON's
  U.screen, YgoUi_Screen / TtUi_Screen / MtgUi_Screen, HOW TO PLAY) and the CARD CASE opening and closing fade the
  last picture to black (FadeSnap of the old canvas, or of the game's picture on opening), then the new one in, 6 frames
  each way in the game's 16 levels (Kai's whole-screen fade: palette.c, 8 steps of 2, 30% quicker). Closing: the cards'
  last picture darkens, then the live game picture brightens (FadeClosing). The counters run in Tcg_Step on the game's
  frames, not in drawing (a fade never stalls when frames aren't drawn); no buttons during a fade, and buttons held
  through it count once let go (sFadeHeld). Off in the test harness unless MOEMON_CARD_FADE=1: the card scenarios time
  their presses to the screens.
- 1.170.1: L / R from one game's CARD CASE to the next cuts straight, no fade (the user: "switching between TCG, Magic,
  Yugioh, and TT has a fade between them...that's just too much fading"). Each game's ToSide calls Tcg_SkipFade: the
  next screen change is taken as is, and the frame or two between closing one case and opening the next shows the last
  picture (sCanvas) instead of starting the closing fade (at most 3 frames, so a case that really closes still fades).
  Log "[cards] screen 0x...: fade" / ": cut (another game's case)"; the harness draws only on shot frames, so a
  scenario shoots once to start a fade. Test cards_side_cut (MOEMON_CARD_FADE=1).
- MAGIC's and TRIPLE TRIAD's CARD QUEEN's challenge screens get the battle picture as POKeMON's and YU-GI-OH!'s do
  (tcg_field.c Tcg_ChallengePicOfObject: CaptureChallengePic, their sprite only when they have none); MAGIC's shows
  PLAYS with the deck's colors (ColorOrbs) and a BEATEN ribbon for regulars beaten, as POKeMON's PLAYS and WON TODAY.
- MAGIC's structure decks moved off the CARD POINTS list to a DECKS tab first, sold for money one of each as the
  POKeMON side's GAME CENTER theme decks (Mtg_PreconPrice 15000 / 18000 / 24000; MtgCollection.preconsSold bits,
  "<save>.mtg" format 6; SOLD OUT after); the tabs: DECKS, TRADE IN, CARD SHOP, PRIZES.
- MAGIC's opening hands are dealt (mtg_board.c MtgBoard_Start: the view starts with every card in the libraries and the
  opening draws play as draws: yours turned up, theirs flying across), then the turn sweep.
- Tests: mtg_counter (the DECKS tab: bought, SOLD OUT), mtg_club (the challenge picture), mtg_shop / mtg_search
  (half hour 5's room); fades checked by hand with MOEMON_CARD_FADE=1 and rendershotburst.

## The shared PC with a full box (1.173.0)

mp_sharedbox.c keeps each BOX_DATA message (op, box, name, wallpaper, count, then (pos, 112 bytes) per POKéMON) until
the box screen is steady. Its buffer was sized without the box byte, one byte short of a box holding all 30, so such a
box was dropped, never counted as loaded, and the shared PC stayed on "Connecting..." for everyone from 1.7.0 on, as
soon as one box filled. BOX_MSG_MAX now counts it; a message that still doesn't fit is logged. Test shared_pc_full
(a server file with all 40 boxes full).

## The GYM LEADER CASTLE in gyms (1.174.3)

The STADIUM's castle is eight gym runs (three trainers and the leader, each won for its badge, any order, a new team at
each) and then the ELITE FOUR and the RIVAL in one run once all eight badges are won (before, one run of 37 battles).
Badges in the castle's unused class slot of "<save>.stadium" (no layout change); a castle already won counts as all
eight. Details: docs/STADIUM.md "The GYM LEADER CASTLE's gyms". Test stadium_castle_gyms.

## Achievements for each region (1.182.0)

The user (2026-11-08): HOENN had most of the achievements, and its general ones (BATTLE, CATCHING, TOGETHER, EXTRAS)
were already earned by the time a player reached another region. Now each region has its own (src/mp/mp_achieve.c):
- **The table's rows are HOENN's.** JOHTO, KANTO and SINNOH each get a copy of every BATTLE / CATCHING / TOGETHER /
  EXTRAS row (sGroupCats, BuildCopies), except what only HOENN has (sNoCopy: its BATTLE TOWER, outbreaks, BERRY BLENDERS,
  SECRET BASES, gym rematches...). A copy's number is region * 1024 + the row, so later rows never move a TRAINER CARD
  title (titles are numbers). Rows that leave the list stay as C_GONE (MELOETTA's, DARKRAI's) for the same reason.
- **A copy counts only what happens in its region**: game stats (overworld.c IncrementGameStat / SetGameStat ->
  MP_Achieve_OnStat; the two streak stats as records), counters (MP_Achieve_Count adds "acnt:<j|k|s>.<name>" too), POKéDEX
  kinds seen / caught there (pokedex.c GetSetPokedexFlag -> MP_Achieve_OnDex), and from the party each frame
  (TrackRegion): levels and friendship gained, money earned, POKé BALL looks / the follower / the look changed, POKéMON
  owned (that region's own PC), days with friends. Kept in the region side file, chunk "ACHR" (struct AchRegional).
- **HOENN's rows count the rest**: the global count minus the other regions' (so a save's progress before 1.182.0 stays
  HOENN's), HOENN's POKéDEX lists start as the save's (SeedHoenn), and HOENN's "have it now" rows (team levels, money,
  POKéMON owned) are earned only while in HOENN.
- **Region tabs at par**: each takes HOENN's tab rows every region has (sTabCopy: steps, POKéMON CENTERS, shopping,
  money earned, ledges, jackpots...; per region by what its play counts) plus its own story feats (flags from the port's
  scripts, vars by AK_VARGE, flag runs by AK_FLAGRANGE, its code by AK_FUNC; KANTO / JOHTO COMPLETE by AK_NATRANGE).
- The menu (mp_events.c): L / R go JOURNEY, the region's tab, its BATTLE, CATCHING, TOGETHER, EXTRAS, then the games';
  a region's tabs open on the region the player is in, SELECT goes round the regions. The phone lists every tab.
- KANTO's and JOHTO's nurses counted a ledge jump (Quetzal's stat 0x2B) instead of a POKéMON CENTER visit: fixed in
  data/scripts/qz/kanto_shared.inc and johto_shared.inc.
- Tests: ach_per_region (KANTO's copies earned, HOENN's not; the tabs), ach_regions, ach_retro (key ach:retro4),
  ach_sinnoh, ach_hooks. Harness: `mp addstat N COUNT`, `mp achcount NAME N`, `mp dexcatch FIRST [LAST]`.

## Key items stay in their region (1.183.0)

The user's rules and answers: docs/REGION_ITEMS.md. src/mp/mp_regionitems.c: customs leaves a region's KEY ITEMS in
its stash (side file chunk "KIST") but the travellers (CARD CASE, CANDY JAR, BATTLE FLAG, ORRE / BATTLE tickets) and
tools from beaten regions; HMs wait in the GLOBAL PC until their region falls; free items merge into one in the BAG
(MP_RegionItems_Update on every map load, mp_region.c MP_Region_GiveDevices). SINNOH's bike is the MTN. BIKE (811).
Its "here" is gRegionState.current: during a trip the map is still the old region's. Test region_key_items
(check.py: the BAG step by step); harness `mp regionitems`.

## People past a map's edge: KANTO's twin CUT trees (1.185.1)
FireRed's (and Quetzal's) CUT trees where two maps meet stand in both: CERULEAN's object 10 sits at x 50, past its
48-tile edge, on the tile of ROUTE 9's own object 10, both behind FLAG_TEMP_12 (the same at CELADON / ROUTE 7, ROUTE 2,
ROUTE 15, FIVE ISLAND). Walking east from CERULEAN the player is on ROUTE 9 before the tree, and the twin they face is
CERULEAN's (spawned first, found first by GetObjectEventIdByXY): the tree script's `applymovement` / `removeobject
VAR_LAST_TALKED` looked for ROUTE 9's object 10, so the tree stayed and the way to ROCK TUNNEL was shut.
event_object_movement.c: GetObjectEventIdByLocalIdAndMap falls back to the person talked to (gSelectedObjectEvent,
same local id as VAR_LAST_TALKED) when this map has no such person; RemoveObjectEventByLocalIdAndMap also removes any
twin on the same tile behind the same flag. Test kanto_cut_twin (kanto_cut_tree cuts it from CERULEAN's side).

## FireRed's arrow tiles are not SINNOH's bike bridges (1.185.2)
KANTO's kanto_silph_co (ROCKET HIDEOUT, SILPH CO.) and kanto_viridian_gym tilesets carry FireRed's arrow behaviors
0x54-0x57, which are also SINNOH's bike-bridge / ramp behaviors (MB_UNUSED_54-57, src/sinnoh/s3d_bike.c). Since
1.132.0 S3D_Gyms_StepBlocked ran SINNOH's bridge, bike-slope and bike-tile rules on every map, so in KANTO the arrows
were walls (ROCKET HIDEOUT B3F at 8,10: boxed in; its B4F stairs out of reach). The rules after the gym switch now
apply only while S3D_Active(), and item_use.c's "can't get off the bike here" on 0x54/0x55 too. The arrows are plain
floor, as before 1.132.0 (FireRed's spinning slide isn't ported). Test kanto_hideout_arrows.

## KANTO's trainer checks by Quetzal's numbers (1.185.2)
25 `checktrainerflag` lines in KANTO's maps (ROCKET HIDEOUT B1F / B4F, CINNABAR GYM, MT. EMBER, FIVE ISLAND's
ROCKET WAREHOUSE and LOST CAVE, MT. MOON B2F, CERULEAN, the CHAMPION's room) kept Quetzal's own trainer numbers in hex
(0x216E = Quetzal's 8558 = TRAINER_QZ_8558): HasTrainerBeenFought looked at a flag nothing sets, so B4F's door to
GIOVANNI (both guards beaten) never opened. They name TRAINER_QZ_<n> now; tools/test/check_scripts.py fails on a
numeric check / set / cleartrainerflag. Saves that beat the guards before get the door on B4F's next load (its
ON_LOAD script reads the same flags).

## ROUTE 30's battle ends at ELM's (1.185.3)
Crystal's ElmAfterTheftScript (the MYSTERY EGG handed over) sets EVENT_ROUTE_30_BATTLE and clears
EVENT_ROUTE_30_YOUNGSTER_JOEY. Quetzal moved both to MOM's leaving talk (Johto_PlayersHouse1F 83E3B83: FLAG_QZ_0x106D
hides ROUTE 30's two youngsters and their POKéMON at 23,23-25, FLAG_QZ_0x107D shows JOEY), with NEW BARK's teacher
turning the player back at the west edge ("tell your mom") at VAR_QZ_0x5003 4. Her triggers cover rows 12-14 and the
edge is open at row 11 too, so a player could leave without going home and find ROUTE 30 shut between the battle and
its CUT tree (VIOLET out of reach). ELM's egg scene (Johto_ElmsLab 83E2124's end) sets / clears the two flags now, as
Crystal; MOM's talk still does (no change for her BANK offer). Test johto_route30_open.

## Holes you fall through in JOHTO and KANTO (1.185.4)
Quetzal draws its holes as solid blocks (collision 1) with MB_MT_PYRE_HOLE and a warp: the OLIVINE LIGHTHOUSE (all its
floors are one map: the holes at 107-108,11, 136-137,7 and 166-167,7 are the way to JASMINE and AMPHY at the top),
ECRUTEAK GYM's pits (back to the entrance), ICE PATH B1F, the RUINS OF ALPH chambers and word rooms, JOHTO's VICTORY ROAD
3F (tools: a scan of every Johto_ / Kanto_ map's warps for behavior 0x0F). This engine falls only through a hole stepped
onto (field_control_avatar.c TryStartWarpEventScript), so none could be entered and the LIGHTHOUSE's top was out of
reach. field_player_avatar.c IsSolidHoleWarp: outside HOENN, the player's collision check lets them walk into a solid
MB_MT_PYRE_HOLE that has a warp, and the warp drops them as in Crystal (HOENN's MT. PYRE holes are open floor already).
Test johto_holes.

## RADIO TOWER 1F's stairs (1.185.5)
RADIO TOWER 1F's map script (special QzClearRadioTowerFlag14A3) cleared flag 0x14A3 on every entry, and that flag hides
object 7, a ROCKET with an empty script standing on the 1F stairs (22,5, an east arrow warp): Quetzal's CELEBI past
(GIOVANNI's story), like GOLDENROD's 0x14A4 ROCKETs (1.63.11). So the tower could never be climbed and JOHTO stopped at
the takeover after the 7th badge. qz_specials.c: the flag is cleared only in the past (FLAG_QZ_0x1318), set otherwise.
The takeover's own stairs grunt (object 3, flag 0x10A5) is a trainer who leaves after his battle. Test johto_radio_stairs.

## JOHTO's VICTORY ROAD 2F boulder (1.185.6)
Quetzal's VICTORY ROAD (1F -> 2F -> 3F -> ROUTE 23) only goes on from 2F's lower half through the one-tile corridor
x9 rows 9-11 to the ladder at 5,2 (3F 4,6, the exit 28,2); 2F's other warps up lead to a 3F pocket whose hole drops
back down, and 2F's warps 5-9 are holes' landing squares. Its STRENGTH boulder stood at 9,11: pushed from below it
stops at 9,10 against 9,9's wall with the player behind it, so the LEAGUE was out of reach for everyone. The boulder
(object 1) starts at 10,10, the corridor's side pocket: pushed east to 11,10 it clears the way. A save that jammed it
gets it back on entering the floor (object templates load with the map). Test johto_victory_road.

## SINNOH: WaitMovement waits for everyone (1.185.7)
Platinum's WaitMovement waits until every ApplyMovement started has ended; Kai's `waitmovement 0` waits only for the
last object given a movement. gen_scripts.py now converts it to `waitmovement LOCALID_ALL_MOVING` (254), which
scrcmd.c WaitForMovementFinish answers with script_movement.c ScriptMovement_AllFinished. Without it a longer
movement started earlier went on past the script's end, and releaseall (ScriptMovement_UnfreezeObjectEvents destroys
the movement task) cut it short: ROUTE 205 SOUTH's grunt who pushes the player back off the bridge (local 14, 24,77)
was left at 25,77, so the west half of the bridge was open and the VALLEY WINDWORKS story could be skipped. Scenes
now run as long as Platinum's (sinnoh_dw_b1f's waits lengthened). Test sinnoh_route205_bridge.

## SINNOH: the step out of a cave mouth or gate runs its trigger (1.185.8)
Arriving through a SINNOH warp the player takes one step out (field_screen_effect.c Task_ExitNonAnimDoor,
SinnohArrivalDir). That step is a held movement, which never ran a coord event; Platinum's arrival step does, and
ETERNA FOREST's CHERYL waits on exactly that tile (28-29,85, VAR_ETERNA_FOREST_FOLLOWER_CHERYL_STATE 0), so she never
joined. Once the step ends on a SINNOH map, the coord event under the player (GetCoordEventScriptAtMapPosition) runs.
Test sinnoh_cheryl_forest. (The walk harness's MOEMON_TEST_STRONG also gives Defense / Sp. Def 999: beside a partner
two foes could knock one POKéMON out, leaving the test at the party screen.)

## Field moves past the weather's palette table (1.185.9)
A field move's POKéMON picture (CUT, ROCK SMASH...: field_effect.c FldEff_FieldMoveShowMon) has the weather leave its
sprite palette untinted: field_weather.c PreservePaletteInWeather marks it in sFieldEffectPaletteColorMapTypes, a
table of 32 (16 BG + 16 sprite palettes). Kai has 64 sprite palette slots, so with many palettes loaded the index ran
past the table; the bytes after it are gBackupMapLayout, and slot 24 (index 40) zeroed the map's width: every tile read
as the border (walls), and the player could not move a step (SINNOH: CUT on the trees by ETERNA CITY's TEAM GALACTIC
building). A palette past the table is now kept apart (sPreservedHighPal, honored by ColorMapType). A save made while
stuck kept a map view of undefined tiles (SaveMapView read the buffer with width 0) that walled the player in again
on load: fieldmap.c LoadSavedMapView never copies an undefined tile back. Test sinnoh_cut_tree (mp weatherpal N checks
a slot directly).

## Region vars that two regions shared, and SINNOH's gyms kept with the save (1.185.10)
Every region's vars share one block, 0x5000-0x52FF (mp_region.c sVars, the "<save>.region" file). JOHTO's phone
(mp_qzphone.c) kept its state at 0x5240-0x5258, inside SINNOH's Platinum vars (tools/sinnoh/ids.py: 0x5180-0x525D,
TWINLEAF's rival trigger, VALLEY WINDWORKS, VEILSTONE, LAKE VERITY, the VILLA...): JOHTO's phone numbers read as SINNOH
story already played, and SINNOH's story wrote over the phone. VAR_REGION_ARRIVAL (0x52FD) sat inside JOHTO's rival
name (0x52FC-0x52FF): a first boat to KANTO blanked two of its letters. The phone is at 0x5260-0x5278 now,
VAR_REGION_ARRIVAL at 0x52EC, and ids.py stops SINNOH's vars at 0x5260 (it asserts). Save format 3 (mp_savefix.c):
what was at 0x5240 goes to the phone if the player has been to JOHTO and stays for SINNOH only if they have been to
SINNOH (gRegionState.started). Free in the block: 0x525E-0x525F, 0x5279-0x529F, 0x52AC-0x52BF, 0x52C6-0x52CF,
0x52DC-0x52DF, 0x52E6-0x52E7, 0x52EB, 0x52ED-0x52EF, 0x52FE-0x52FF are the rival name's.
VEILSTONE's bags and stacks (VAR_SINNOH_VEIL_TIRES / _BAGS, 0x52A0-0x52A9) and SNOWPOINT's snowballs
(VAR_SINNOH_SNOW_LO / _HI, 0x52AA-0x52AB) are kept with the save as Platinum's persisted map features are: overworld.c's
continue calls S3D_Gyms_SavedMapLoaded, and the gym takes them from there; walking in from another map still puts
them back. A save made in VEILSTONE's gym after solving it used to load with the bags back, walling the player in
beside MAYLENE. A save made in either gym by an older build loads them solved (VEILSTONE's bags as the walk's
solution leaves them, every snowball broken), so nobody is walled in.

## Under SINNOH's bike bridges (1.185.11)
A narrow bike bridge's rules (ridden only along it, never got off on: behaviors 0x54 / 0x55, and the jump ramps
0x56 / 0x57) belong to its deck, the tile's top ground. A step at a height well under the top (s3d_bike.c UnderTop:
more than 12 below) is on the ground beneath and the tile counts as plain there: Sinnoh_BikeTileBlocked, the
BICYCLE's own turn check, and getting off (item_use.c via Sinnoh_OnBikeBridge). ROUTE 210 NORTH's lower bridge
(row 18, height 64) crosses under the bike bridge at x 21 (height 128) on the way to CELESTIC TOWN; the player
could only turn north / south there and never got across. Test sinnoh_bike_under.
1.185.12: UnderTop asks S3D_TileFloor for the top ground nearest 1e5, not 1e9. A float near 1e9 is spaced 64 apart,
so |h - 1e9| came out equal for a deck and the ground under it and the first height stored won, sometimes the lower
one: the tile then never read as under its bridge. Never pass S3D_TileFloor a sentinel past about 1e5.

## CANALAVE LIBRARY's meeting (1.185.13)
Platinum's CanalaveLibrary3F_OnFrame_Explosion (the meeting with PROF. ROWAN, the explosion at LAKE VALOR, the TV news)
never converted: StartLibraryTV wasn't known, so gen_scripts.py left the frame script out and the story stopped at the
library (VAR_CANALAVE_CITY_STATE 0x51A4 stayed 3). StartLibraryTV now holds the faded-out field for the TV's own length
(Platinum's LIBRARY_TV_DURATION 240 frames and its fades: `delay 252`); the TV's picture is still to be drawn
(docs/SINNOH_CHECKLIST.md). Test sinnoh_library_explosion. To list every Platinum map script that doesn't convert (the
`--report` skips them): converter(root, low).check(n) over entries named OnTransition / OnFrame / OnLoad / OnResume.
The harness's `mp gym solve` in CANALAVE's gym prints the way to each person and door ("+" a platform ridden).

## Arcade sound on a PC that can't hold 60 frames (1.185.14)
The user (2026-11-10): "performance issues in the arcade - audio is bad on all CPS cores and" PUZZLE BOBBLE. A board's
sound comes only from its frames, one a game frame (mp_fight.c), while the sound card asks at its own pace; the game's
own music is made per sound call, so a PC that falls short of 60 game frames a second only hurts the arcade: the
stream (1.132.1's queue and its 3% nudge) ran dry, with gaps and clicks. src/platform/arcade_fight.c ArcFight_Step: played
alone (no rollback), the board runs an extra frame, at most two, whenever less than three sound calls' worth would be
waiting (sAudioPerFrame: the board's pairs a frame, averaged; sAudioCall: a sound call's); online the frames stay
locked to the other player's. TGM2's board is 61.68 Hz, so it now also runs at its own speed (a few extra frames a
second). Boards faster than the sound card (PUZZLE BOBBLE's 55.5 kHz) are brought down with a box filter (the pairs
each sample covers averaged) instead of two neighbours, which folded the high notes back as noise. The session's end
logs "[arcade] sound: N dry spells, N extra board frames". Tests (with the sets, scratch only):
MOEMON_TEST_AUDIO_EXTRA=N (sdl2.c: one more sound call every N game frames, a slow PC), MOEMON_ARCADE_NO_CATCHUP=1
(the old way), MOEMON_ARCADE_AUDIO_LOG=1 (the mixer's state, each dry spell). Measured: PUZZLE BOBBLE 10% slow 72 dry
spells in 44 s before, 0 after (25% slow: 0); TGM2 87 before, 0 after.

## SINNOH's named HMs found (1.185.15)
HM ROCK CLIMB / DEFOG / WHIRLPOOL (items 694-696, the move in the item's name) went through obtain_item.inc's TM / HM
message, which adds the move's name: "found one HM ROCK CLIMB ROCK CLIMB!". field_specials.c BufferTMHMMoveName answers
FALSE for them, so they read as items do ("found one HM ROCK CLIMB!"). The walk-only runs: SINNOH's ROCK CLIMB is item
694, not HM08 (346).

## SNOWPOINT's ice: a slide back stops at the foot (1.185.16)
field_player_avatar.c SnowpointSlip: a slide that runs out of speed going up a slope slides back (speed 0). On level
ice between two slopes (the column at x 17, the dip at 7,3 / 8,3 under CANDICE) that sent the player up the other
slope, back again, for ever, the player never getting control back; the gym's trainers had hidden it in the walk-only
run (one sees the column and the battle stopped the slide). Now a slide that has slid back stops once it is on level
ice or would climb again (sBack, carried over the step back by the tile it lands on: that step is a walk, so the
forced move ends there), and stays stopped on that tile until the player moves (sIceStopX / Y; the caller runs the
ice every frame while the player stands on it). tools/sinnoh/gen_gyms.py snow_slide has the same rule (its check:
everyone reached). Test sinnoh_snowpoint_slide_stop. Trace: MOEMON_GYM_TRACE=1 ("[slip]" lines).
The walk-only runs: `mp gym solve` in SNOWPOINT searches with the game's own collision, slopes and ice
(s3d_gyms.c SnowSimMove, SnowpointSlip line for line; the gym's people from the templates, loaded or not); `mp gym sim
MOVES` replays moves; the harness's `gymwalk [FRAMES]` walks to CANDICE solving again after every stop and battle.

## GALACTIC HQ's doors and bollards; Platinum's map entry scripts after the map's own (1.185.17)
- Platinum's objects the converter took for no one to see (tools/sinnoh/sprites.py HIDDEN) included the GALACTIC HQ
  security doors (OBJ_EVENT_GFX_GALACTIC_HQ_DOOR, the GALACTIC / STORAGE KEY doors of HQ 1F, 3F, 4F, B2F and the
  warehouse) and the bollards (HQ 4F, HEARTHOME CITY and FANTINA's room, the FIGHT AREA, FULLMOON / NEWMOON ISLAND).
  Both are Platinum's own 2D sprites (res/graphics/field_sprites/objects): they're shown now and stand in the way. The
  door is 16 x 32, packed in the middle of a 32 x 32 frame (build_gfx.py Padded), and taken last (build_gfx.py LATER)
  so every sprite before keeps its number: saves keep some (VAR_SINNOH_PARTNER_GFX). Without them the 1F warp panel
  by the front door landed on 4F beside the laboratory: the walk-only run reached the control room with no battle.
- FLAG_HIDE_GALACTIC_HQ_TEAM_GALACTIC is set by nothing of Platinum's (its grunts and the 4F bollards stay for good):
  gen_scripts.py SHOWN_FOR_GOOD puts the bollards in the map's people table under it.
- Platinum's map entry scripts (ON_TRANSITION / ON_LOAD / ON_RESUME) on the 21 maps that have one of their own too
  never ran: the generated wrapper `call`ed the map's own script, whose `end` ended the whole script. The wrapper now
  holds a copy of the map's own script (gen_scripts.py inline_ours: its labels renamed, each end / return a goto into
  Platinum's). Among them GALACTIC HQ 1F's first arrival, LAKE VERITY's and ROUTE 201's counterpart look, CANALAVE's and
  PASTORIA's people, the LEAGUE's ELITE FOUR door flags (their doors, OBJ_EVENT_GFX_ELITE_FOUR_ROOM_DOOR, are a
  3D field effect model in Platinum, still left out), VALOR CAVERN's warp (as its ON_LOAD already did).
- Save format 4 (src/mp/mp_savefix.c): a save made inside the HQ or its warehouse gets their doors' flags set (it may be
  inside without the GALACTIC KEY). Test: sinnoh_galactic_doors.
- Platinum's SINNOH_DAY_OF_WEEK (s3d_scrcmd.c) reads the game's calendar (s3d_legends.c Sinnoh_DayOfWeek, as the
  DRIFLOON Friday check; MOEMON_TEST_FRIDAY in tests) rather than the PC's time(). VALLEY WINDWORKS' own entry script
  now running shows DRIFLOON only once the WINDWORKS is freed (0x524E 2): sinnoh_drifloon sets it.
- 1.185.18: the GALACTIC KEY's item ball (HQ B2F 20,5, flag 0x3575) was held back with the other story keys
  (tools/sinnoh/items.py STORY): with the doors standing it has to lie there, as in Platinum. sinnoh_galactic_doors picks
  it up and opens 1F's doors with it. (tools/moemon_gen59/item_audit.py: a Platinum key item in a file put a set where a
  list was expected.)


## The DISTORTION WORLD walked through (1.185.19)
The walk-only SINNOH run went through the DISTORTION WORLD from SPEAR PILLAR to SENDOFF SPRING; what it found:
- Continuing a save made on a floor: the continue path doesn't load the map the way a warp does, so the floor was never
  set up (no platforms, the elevator tiles as they were stored): CB2_ContinueSavedGame -> S3D_Dw_SavedMapLoaded sets it
  up without starting the world over. It also takes the floor's people list fresh from the map
  (LoadObjEventTemplatesFromHeader): a save made right after arriving on B7F with CYNTHIA (the arrival adds her as one
  more person) kept a list one longer than the map now gives, and CYRUS, past its end, could never come out.
- People on platforms block a step (S3D_Dw_PlayerStep PersonAt: their map place and the height the floor's list gives
  them), and a bump turns the player the way the step goes on the map, so A talks to them: B2F's CYNTHIA on her wall
  (Platinum's progress 5 is her talk).
- Chained elevators (sDwPaths next): Platinum changes floors at each leg's point (ChangeMaps -> LoadFloor, the
  platform's own flags only on the last). B3F's large platform rides through B4F to B5F; it used to change once, on its
  last leg, from B3F to B4F, and left the player on B4F off the platforms. A floor passed through keeps the ridden
  platform (sRideNext.mid); the ridden platform is drawn where the ride has it, and stays drawn where it stopped
  (keepRide: Platinum's animator, PreventDeletion), on B5F where that floor's own isn't there.
- Elevator tiles follow their platforms every frame (PlatformTiles in S3D_Dw_Update): B6F's to B7F, which CYNTHIA's talk
  brings (FLAG_DISTORTION_WORLD_STEPPING_STONES), couldn't be stepped on until the floor was left and entered again.
- On SINNOH maps a script moving a person who hasn't come out yet (too far off for the game's spawn range) spawns them
  first (script_movement.c): Platinum keeps a map's people all on it, and B7F's scene walks CYRUS from 7 tiles up.
- Harness: `dwgoto X Y Z [FRAMES]` (s3d_distortion.c MP_TestDwKey), a search over the floor's platforms, walls,
  ceilings, jumps, SURF (A facing water, on a platform or the ground), the ground's ledges (Platinum's jumped twice) and
  people, solved again each frame; elevators only as where it goes; MOEMON_DW_DEBUG=1 prints what it reached, the
  floor's jumps and platforms and the ground's collision (=2: each platform's tiles). Test sinnoh_dw_chain.

## Music loudness at build time; the MAGIC table's songs (1.185.20)
- The user (2026-11-10): some songs still louder or quieter than others; a fast method that keeps dynamics, adds no
  more than a few seconds to a build, and makes every added .kaisong equally loud. tools/kaisong/loudness.py played
  each song in a real-time game for 120 s (minutes per song; it hung the release and was by hand only).
- tools/kaisong/normalize.py: the game measures songs in its own sound engine rendered as fast as it runs
  (MOEMON_MEASURE_MUSIC=OUT with MOEMON_MEASURE_LIST: "<file> <dB>" or "song:<n>" lines; mp_export_sound.c, the phone
  app's sound recorder's loop with no sound device: one pass of the song's loop or 60 s, about 0.25 s a minute of music),
  as loudness.py measured (RMS of 400 ms blocks, EBU R 128's two gates) plus the peak. One static gain a file (no
  compression: the dynamics stay), to the median of the game's own songs these files replace (-19.4 dB), never past a
  -1 dBFS peak, a raised song measured again at its gain and corrected once (notes already at full volume can't go
  louder). Measurements are cached by file content (tools/kaisong/loudness_cache.json): a build with nothing new takes
  0.1 s, every song from scratch 33 s on 4 cores. Gains go to music/kaisong_gains.txt, which the game reads
  (mp_kaisong.c ReadGainTable: it wins over INFO gain=; MoemonMaker/music/ keeps its INFO) and package.sh ships.
  Measured at their gains, the 261 songs went from -37.7..-9.4 dB (deviation 3.7 dB) to deviation 0.55 dB, 248 within
  1 dB; the rest are held by the peak ceiling or the 12 dB limit (SINNOH's music box).
- The MAGIC table (mtg_board.c) picks one of two duel songs a duel: MUS_RG_VS_TRAINER or MUS_VS_TRAINER, each with the
  user's own file as its `@mtg` scene file (Magic Battle 1 and 2). gen.py names the scene MAGIC duels.
- SENDOFF SPRING's arrival (Platinum's OnFrame after the DISTORTION WORLD: CYNTHIA's talk, VAR_EXITED_DISTORTION_WORLD_STATE
  and VAR_SANDGEM_TOWN_LAB_STATE 2, which ROWAN's lab scene and so ROUTE 222's way to SUNYSHORE wait on) never converted:
  its ScrCmd_2B5 (the exit location an ESCAPE ROPE / DIG takes the player to, set by world tiles; here
  MAP_HEADER_UNKNOWN_266, a header without a name: SPRING PATH, found by the tiles) was unsupported, and gen_scripts.py
  leaves out a whole script it can't convert. It is `setescapewarp` now (CANALAVE's harbor inn dream converts too).
  A save that already left the spring plays it on coming back. Found by the walk-only run.

## The first voyage's ship, arrivals as scenes, HOST MOM (1.186.0)
The user's design, 2026-11-10 ("like the boarding of the S.S. TIDAL to the BATTLE FRONTIER"; "all of the arrivals need
more of a scene"; "every game expects you to not have a Pokemon when you begin").
- src/mp/mp_ship.c, data/maps/VoyageShip_Corridor / _Rooms / _Deck (map group 47, a shared map: mp_region.c
  MP_Region_IsSharedMap; the S.S. TIDAL's corridor and cabins' layouts, the S.S. ANNE's deck: one ship, the user fixes
  looks with the Maker). qz_specials.c TravelNow boards it (MP_Ship_Board) when the trip is the player's first to that
  region, HOENN too for a save begun elsewhere; the MAGNET TRAIN doesn't. No battles; FLY / TELEPORT / START > GARDEN
  are off aboard (MP_Ship_Aboard).
- State in gRegionState (the ".region" side file, out of its filler: no save layout change): home (the region the save
  began in: MP_Region_Home works it out for older saves), shipTo / shipState / shipFrom / shipTalked, shipGift, stamps,
  hostMet, heldFor / heldPid / heldOt.
- Ten passengers (mp_ship.c P_*; every word in C by where the ship is bound, sLines, fitted to the box by MP_Text_Wrap:
  write them without line breaks). The trainer shows a POKeMON of the region (sShowSpecies), the granny gives its treat
  once (sKeepsakes), the lookout's spyglass plays the sea scene (mp_voyage.c MP_Voyage_Look; the coast drawn on BG2
  once land is in sight: DrawCoast). Five talked to: the announcement, SHIP_NEAR. The bed in CABIN 2 then rests the
  player and brings the ship in (SHIP_DOCKED, the first town's song from there on); the gangway's sailor lets them off
  (MP_ShipLeave -> MP_Region_FirstBoatIn). Co-op: MPR_SHIP 18 (protocol 80) tells friends aboard who was talked to.
- Each voyage's own cast (1.190.9, the user: "the same NPCs show up in all of the exact same places - it feels
  stilted"): mp_ship.c sCast, by where the ship is bound: each of the ten's look and where they pass the crossing
  (corridor, cabins or deck; standing, looking about or wandering). The three maps each hold all ten (looks
  OBJ_EVENT_GFX_VAR_0-9, hidden by FLAG_TEMP_1-A; local ids: the corridor's 2-11, the others' 1-10 = P_* + first);
  MP_ShipArrange (each map's ON_TRANSITION, VAR_0x8004 the map) shows that map's and writes their places into the
  object templates. The gangway's sailor and the bed stay put; the lookout moves along the rail. KANTO's couple are
  the other way round (its lines). HOENN-bound is the first arrangement.
- Arrivals (data/scripts/mp_region.inc EventScript_RegionArrival*): a sailor of the scene only (local id 0x7D,
  SpawnSpecialObjectEventParameterized) comes up to the player at the pier (SLATEPORT harbor 8,11; OLIVINE port;
  VERMILION; CANALAVE's open quay 5,20), welcomes them, takes the one POKeMON that sailed with them ahead to the
  professor's lab (MP_ArrivalHold: it waits in the GLOBAL PC, found again by personality and OT) and leads them off
  (SINNOH: in his boat, the sea scene). VAR_REGION_ARRIVAL 10 + region: in the first town outside the house
  (MP_Ship_Update starts EventScript_RegionArrivalTown) he shows the door and leaves; the player goes in and is in their
  room, where the region's own opening starts with an empty party, as those games expect. HOENN: MP_Hoenn_SettleIn
  (mp_quickstart.c: the house lived in, no truck).
- The hand-back: in the professor's lab (sLabs) with a first POKeMON of the region in the party, MP_Ship_Update runs
  EventScript_RegionPartnerBack: the professor's own words per region, the kept one back at the region's level.
  Only a trip off the ship keeps it (gRegionState.pad[0]); scenarios without SHIP=1 come straight in with their party.
- HOST MOM: MP_HostFamily_Filter (field_message_box.c, after the placeholders): away from the home region, in the
  player's house there and HOENN's PETALBURG GYM (LITTLEROOT outdoors: MOM's own lines only), MOM / Mom / mom and
  DAD / Dad / dad as whole words get HOST before them, and paragraphs that no longer fit are broken again. The first
  time the region's MOM speaks she welcomes the player first (SINNOH, whose Platinum words name no speaker: the
  first words in the house's 1F). Not covered: the phone's MOM contacts.
- The JOURNAL: LIFE_STORY_SAIL_* ("Sailed to KANTO with <Trainer>."); the TRAINER CARD's BADGES page: a postmark by
  the region's stars (mp_cardscreen.c, own card only).
- Harness: `mp shiptalk MASK`, `mp walkdump`, MOEMON_TEST_NO_SHIP (regress.sh sets it unless the scenario's conf has
  SHIP=1). Scenarios ship_voyage, ship_host_hoenn, region_voyage.

## Exit mats, the catch jingle, ERASE on Windows (1.190.16)

- Exit mats: FireRed's mats inside KANTO / JOHTO are three south-arrow warps under a one-tile mat. A row of three or
  more same-way arrow warps to one map leaves by its inner tiles only (field_control_avatar.c IsWideMatEdge, indoor
  KANTO / JOHTO maps; the story runner skips those tiles: MP_ArrowWarpIsMatEdge). SINNOH's are Platinum's own, left
  as they are. ORRE: o3d.c TrimDoors trims a door's row of warp tiles the same way at load, and the trigger outside
  what's kept is no door for TryOrreWideDoor.
- The catch jingle (src/mp/mp_catchjingle.c): a catch in a battle that goes on (a co-op wild battle with the other
  still out, ORRE's snags in trainer battles) ducks the battle's song (m4a BGM volume, OrreSound_Duck for
  Colosseum's) and plays FireRed's MUS_RG_CAUGHT_INTRO on the SE2 player; the song is never stopped or restarted
  (VARIOUS_MP_COOP_REMOVE_CAUGHT and the snag no longer send PlayBGM(GetBattleBGM())).
- ERASE: the save in use is closed before its files go (Platform_CloseSaveFile): Windows deletes no open file. The
  slot's settings come back as empty "<name>.own" files (an empty one: the file follows File 1), and "<save>.pals"
  is made anew with new keys as the slot is read again.
- Shadows on ORRE's maps: mp_shadow.c FeetCovered skips ORRE's stand-in tiles as it does SINNOH's.

## STADIUM's styles: POKESTADIUM and POKESTADIUM 2 (1.192.0)

OPTIONS > BATTLE > STADIUM SETTINGS (a page of its own: STYLE and ANNOUNCER VOICE). STYLE ORIGINAL draws the
screens as before; POKESTADIUM (the first STADIUM's look) and POKESTADIUM 2 (STADIUM 2's) draw every screen from
graphics/stadium/themes.bin (tools/stadium/restyle/build_themes.py) with the game's things over it
(src/mp/mp_stadium_ui_themes.inc.c), and take STADIUM 2's flow: REGISTER three by three with A's panel and the six-in
menu, the cup's ladder, VS, the choice, the result with HP and crosses, the badge board, Keep battling?. Text in the
themes has a hard 2-pixel outline, never a soft one (the user). Everything about it: docs/POKESTADIUM_2_THEME_HANDOFF.md.
Tests stadium_theme1, stadium_theme2.

## UNOVA's and SINNOH's own battle backgrounds; Black's catches and dark grass (1.198.0)

The user, 2026-11-13: "Use Black's catch rules and battle backgrounds; adapted to Kai standards", the same for
Platinum's, visual only ("function identically to Kai's backgrounds"). Both regions' battles draw their own game's
scene into Kai's own background layer (BG3: tiles at BG_CHAR_ADDR(2), at most 511; the map at BG_SCREEN_ADDR(26),
64 x 32; three palettes at BG_PLTT_ID(2)): src/battle_bg.c asks U3D_BattleBg / S3D_BattleBg first in
DrawMainBattleBackground, DrawBattleEntryBackground (Kai's entry layer left empty) and LoadChosenBattleElement 3-5.
gBattleEnvironment stays Kai's (Camouflage, Secret Power, Nature Power, the intro's slide), so singles, Doubles,
Triples, co-op and joining work as anywhere; PvP keeps Kai's building.
- In full colour (the user, 2026-11-13: "this isn't a GBA game, this is a PC port"): each scene's picture (512 x 128
  BGR555, deflated in the packs: UNOVA's version 4, SINNOH's 2) is drawn over BG3 by src/mp/mp_battlepic.c through
  the renderer's picture hook (gba_easy_draw.c gMpBgPictureLine), at BG3's own scroll each line, faded by the line
  c -> a + b * c that BG3's palettes 2-4 show this frame against their unfaded colours (mp_mappic.c's way). It draws
  only while BG3 is the battle's (char base 2, map 26) and palettes 2 / 3's unused colour 0 hold its signature: a
  move's own background (fadetobg loads BG3 and its palettes), the BAG, the party screen turn it off by themselves.
  The Emerald-format tiles and palettes are still loaded under it (what the fades read; and without the pictures).
- The map's second half (columns 32-63) is the scene going on without its platforms: Kai's intro slides the top 80
  lines from 240 to 0 (the map's 0-480) and the rest from -240 (272-512, then 0-240), so the top rows hold the scene
  further right and the bottom rows further left (Black's field drawn beyond the camera; Platinum's pictures are
  512 wide and go round). Every edge the slide crosses is the game's own ground.
- UNOVA (tools/unova/battle_bg.py -> unova/black_battle.pak; src/unova/u3d_battlebg.c): Black's stage table
  (a/1/5/2: the zone's field effect set the row, the terrain under the player the column, the season the variant;
  the 3D pack's version 6 keeps each tile's column), its field and two stages (a/0/1/1) drawn through Black's battle
  camera scaled x 0.883 so its far stage is Kai's; the lit rows tinted by the area's light now (u3d.c U3D_LightColor).
  Palettes are bands of whole tile rows (a 3D scene's gradients without 8 x 8 blocks); past 511 tiles the second half
  takes the nearest tile (battle_bg.py codebook).
- SINNOH (tools/sinnoh/battle_bg.py -> sinnoh/platinum_battle.pak; src/sinnoh/s3d_battlebg.c): Platinum's
  pl_batt_bg.narc picture the map header's battleBG names (WATER while surfing), the platforms from
  res/graphics/battle/terrain by CalcTerrain (the tile's own Platinum behaviour, kept per tile in the pack: snow and
  mud are plain ground in the 3D pack), day / twilight / night palettes for the six outdoor pictures (rtc.c's hours);
  moved (-16, -24) so the foe's platform is Kai's, the player's round Kai's 64. Scenario sinnoh_battle_bg.
- Black's catches (u3d_battle.c U3D_CatchCase, battle_script_commands.c): CalcCaptureShakes, critical captures (one
  shake: BALL_MP_CRITICAL), the dex factor, Black's balls; dark grass's odds. Dark grass (wild_encounter.c
  U3dStartWild): 40 in 100 two at once with two POKeMON able to battle (Kai's local Double); test mp u3dwild 3 b.

## The CO-OP menu redone; THEME DARK (1.199.0)

The user's design (2026-11-13, mock-ups in the session's scratchpad: rounds 2 and 3; "keep sensible GBA limits",
"allow some of the field to still be visible", "support up to 3 other players"). Approved with: LT / RT stay the
emote / phrase holds, FRIENDS a menu you pick a player from, real item icons scaled down.

**The hub** (src/mp/mp_menu.c DrawHub, HandleMainInput): three windows over the field (SetLayout: LAYOUT_HUB): the
room (MpUi_DrawRoom: up to three others, two lines each so a 7-letter name and a long place both fit, a blue "!" for
in a battle / card duel), the menu at the right in tabs PEOPLE / PLAY / ME (sTabRows; tCursor is still a MAIN_*, so
MP_OpenMenuPageAt(MAIN, MAIN_BERRY) etc. keep working; L / R or left / right change tab), each row an icon, its name
and a line of news (HubRowText: friends online, MOEGATCHA pulls, goals done from MP_Events_PhoneGoals, HEART SCALES,
the room's CODE), and the help line (DrawHubHelp -> MpUi_HelpInto: words left, button prompts right of the second
line). FRIENDS is its own wide page (DrawFriendsList: LAYOUT_WIDE), A opens mp_linkx.c's friend screen. LOOK / CREATE
keep their windows (LAYOUT_LOOK), restyled (title + line, the lit bar).

**Icons**: the game's own item pictures brought to 16x16 as pixel art (crop; or area-average, back to the item's own
colors, outline again): tools/moemon_coopmenu/gen_icons.py -> src/data/mp_coopmenu_icons.h (MP_COOPICON_*: the hub's
11, the A-Life pick's PET / GROOM drawn, PLAY / FEED / KEEPSAKE items). Shown as 16x16 sprites through mp_ui.c's
picture slots (MpUi_PicBegin / MpUi_Icon / MpUi_Head / MpUi_Emote / MpUi_PicEnd; MPUI_PIC_ROWS 0-2, MPUI_PIC_ROOM 4-6).

**MpUi** (every co-op list screen, src/mp/mp_ui.c): the title in FONT_NORMAL with a line under it (no band), the
picked row the lit bar + Emerald's ▶, row text printed with a see-through background (glyph pixel 0 is skipped:
rows close together never clip each other), scroll arrows keep the right text clear. MpUi_Compact() before
MpUi_Begin: the short-list layout (a narrow list at the right, the room at the top left); SOCIAL, SCRIBBLE, SHARED PC,
TOURNAMENT's first step and BERRY GAMES ask for it; anything else is WIDE (windows remade when the layout changes).
MpUi_FriendRow / MpUi_RowBelowFriends: tall rows with heads (TRADE WITH WHO?, PRANK WHO?). MpUi_HelpInto splits a
help line at the first button icon after two spaces.

**The picks** (mp_menu.c, QG_SLOTS / QG_PHRASES windows, see-through but for their boxes): emotes in four boxes round
the player (sSlotPos; their pictures MP_Emote_IconTiles from trainer_see.c MP_EmoteIconGfx / mp_emote_gfx.h),
phrases in balloons (DrawBalloon: up / down centered, left ending beside the player, right starting beside them), the
bar (DrawBarPages: the emote pages by name, the phrase pages as dots). Held (LT / RT), L / R stay in that group;
opened from SOCIAL they go round all. The A-Life pick: the same boxes round the POKéMON (qOffX / qOffY from
MP_Follower_LocalPos; the box on the player's side stays beyond the player), VerbPicture.

**The A-Life answer's sign**: map_name_popup.c MP_ShowPopupText: the map name popup's own sign as wide as the words
(AddMapNamePopUpWindowWide, the edge pieces and stone repeated), one or two lines; the player is free at once, the
interaction task lingers (tState 5, LINGER_FRAMES, ended by walking on) so the POKéMON keeps from its own activities
(mp_life_field.c checks MP_LifeInteract_Busy) and A on it again starts the next pick.

**THEME DARK** (OPTIONS > DISPLAY > THEME, gMpConfig.menuTheme, "menu_theme = dark"): src/mp/mp_darktheme.c swaps
the windows' palettes as they're loaded (palette.c LoadPalette / LoadCompressedPalette -> MP_Theme_Map /
MP_Theme_MapCompressed): std_menu.pal, the four text window palettes, the message box, all 29 frames, the OPTIONS
screen's text (MP_Theme_MapText), battles' text box and action / move text, the PP colors (MP_Theme_TextColor), the
BAG's picture and text (mp_bagui.c sDarkBagColors / sDarkBagStripColors, item_menu.c MP_Theme_BagText). The dark
palettes are designed, not flipped (the user: "make sure it fits across all scenes and all border types"):
tools/moemon_darktheme/gen_dark.py -> src/data/mp_dark_palettes.h: a night-slate fill, warm white text over a shadow
darker than the fill, colored text bright over deep shadows; each frame color by its role (from where it's drawn):
outline kept, its colors at dusk, the light rims that met the white fill the slates a step lighter (tinted ones keep
their tint, greys go blue-grey), OVERRIDES for hand tuning; the message box's edges deep and quiet (the user: "the
dialogue edges are too bright"). `gen_dark.py --preview DIR` draws all 29 frames light and dark, and the BAG.
mp_buttons.c MapColors: in a dark window the controller glyphs take a light face and a dark letter.
Debug: `mp theme dark|default`, `mp verbwheel`, `mp plate TEXT`.
After 1.199.0 (the user, with docs/user_images/86-87): the picked row is Emerald's own ▶ and nothing else (no lit bar,
no side line) in the hub, MpUi lists, FRIENDS, LOOK; the room window only when someone else is here, its height for
who's there (MpUi_RoomWindowFit, remade when it changes; the hub refits it every redraw); the picks' picked emote box
and phrase balloon an outline in MPT_GOLD (the frame's color, deep on light windows), the emote box keeps its size
with a small drawn pointer in its own left margin.

1.199.4: the user's own edits of THEME DARK (2026-11-14, docs/user_images/88.png: five screens painted by hand), applied
in tools/moemon_darktheme/gen_dark.py: the rim nearest each window's fill is the fill itself (RIM[0] = FILL: no lighter
line inside the message box, the frames, the OPTIONS cursor row, the battle menus' strips); OPTIONS' choices that
aren't on a slate (OPTION_OFF, picked so the screen's darkened rows show the user's 405860) and the other tabs white
(option_menu.c, DARK only); the battle menus' cursor an orange-red arrow on the menu's fill (BG0 tiles 1-2 recolored
after the box's tiles load, battle_bg.c -> mp_darktheme.c MP_Theme_BattleCursor, through palette 0's unused index 8);
the BAG's list and plates grey teal (BAG_LIST), its description box blue (BAG_DESC), the item icon's box kept white
(mp_bagui.c); the FRONTIER PASS's TRAINER CARD muted (sDarkPassCards, each card's own hue) and its description line's
words white (frontier_pass.c -> MP_Theme_FrontierPass). The harness's `shot` leaves the backdrop black (the window's
output, `rendershot`, has it): compare with rendershot. Scenario theme_dark_screens (shots of all five).

## The EXP CURVE, BASE SCALING, and LEVEL SCALING in every region (1.199.7)

The user's design (2026-11-14), after a player stayed in one KANTO area to catch and reached Lv25 before a badge. On
with LEVEL SCALING: OPTIONS > GAME > LEVEL SCALING > EXP CURVE (OFF / GENTLE, the default / STRONG), HOST A GAME >
GAME RULES, the host's online (MP_SCALE_EXP, the sixth number of `level_scaling_rules`). src/mp/mp_expcurve.c:

- ANALYZE: the map's highest level without scaling: its grass, and its water once SURF can be used there (the
  region's own badge, UNOVA none, and a POKéMON with SURF); never fishing, ROCK SMASH or UNOVA's dark grass (gated,
  often far higher: Black's ROUTE 1 has Lv32-35 dark grass). gWildMonHeaders for HOENN / KANTO / JOHTO / SINNOH,
  U3D_WildInfo for UNOVA. The trainers met there count as their teams are built (MP_LevelScale_LogTrainer ->
  MP_ExpCurve_NoteTrainer, at most the badge cap).
- The frontier: gRegionState.expFrontier[region] (from the record's filler), the highest area reached; never below
  the last badge's level (MP_LevelScale_BadgeCap(badges - 1) - 3). The ceiling is the higher of the area and the
  frontier, so going back to an early route costs nothing.
- Per POKéMON, last after every other bonus (LUCKY EGG, trades, buddy, TOGETHER, PASS POWERS, catch EXP): +5% a level
  under the ceiling (+100% at most, "a boosted"), the game's own at it, x0.85 (GENTLE) / x0.75 (STRONG) a level over,
  10% at least. Battle code: battle_script_commands.c Cmd_getexp and MpCoopSplitExp; co-op partners send their
  ceiling as MPR_COOP_BONUS's byte 3 (MP_Coop_ExpCeilingFor).
- CATCH-UP: with the curve on, MP_CatchUpPercent is MP_ExpCurve_CatchUp: +5% a level toward the best friend's top-3
  level, never past the ceiling, +30% at most (the badge catch-up otherwise).
- BASE SCALING: MP_BaseScaling, the top three's average rounded down: the catch-up and MoeGatcha's prize levels.
- Off in a region whose LEAGUE is beaten, in ORRE (post-game), the Pike and the Pyramid.
- LUCKY EGG +50% (was +100%), its EXP Share and Shadow paths too.
- Test: `mp expcurve` (area, frontier, floor, ceiling, each slot's %); scenario exp_curve.

SCALED (1.207.0, the user's design, 2026-11-19; the default): players overleveled by the earlier bugs were cut so hard
that trainers stopped being worth fighting ("100 exp is not enough EXP to feel good for a trainer battle"). The user:
trainer battles should still be worth it and wild battles still give good EXP. MP_SCALE_EXP 3: no cut and no boost by
the ceiling (MP_ExpCurve_Apply returns the EXP as it is); a beaten POKeMON's EXP is worked out 5 levels under the level
LEVEL SCALING set it to (MP_ExpCurve_FoeLevel in Cmd_getexp: yield x (level - 5) / 7). The catch-up stays, and so does
the boost for a POKeMON below the ceiling (+5% a level, +100% at most: the user, 2026-11-22, a Lv18 VICTINI in a
Lv41-45 team got next to nothing for a Lv31 foe); only the cut for being past it is gone. A config
still on GENTLE (the old default) moves to SCALED once (exp_curve_rev = 2 marks a config written since); the canonical
list for a new game has it. OPTIONS > GAME > LEVEL SCALING > EXP CURVE: OFF / GENTLE / STRONG / SCALED; online the
host's (protocol 88). Tests set GENTLE with MOEMON_LEVEL_RULES=2,2,0,1,0,1 (commas or spaces). Scenario exp_curve_scaled.

LEVEL SCALING in every region (the user: "HOENN cannot be assumed to be the default"): MP_Badges() is the badges of
the region the player is in (MP_Region_ScaleBadges; ORRE 8), the cap's "after the LEAGUE" that region's
(MP_Region_ClearedHere; ORRE always), the Garden's and BERRY farm's growth the best region's (MP_Region_MostBadges).
UNOVA's trainers now come through MP_LevelScale_TrainerMon (u3d_battle.c BuildTeam; the BATTLE SUBWAY keeps Lv50),
its bosses by Black's classes (U3D_IsBossTrainer). Field moves in UNOVA and ORRE need no badge
(MP_Region_HasFieldMoveBadge: no HOENN fallback). Scenario levelscale_regions.

## UNOVA's POKéMON MUSICALS (1.199.8)

The user's approved mock-ups (docs/unova/mockups/musical_*.png), built with Black's real props ("use Black's real props
when available", 2026-11-14). src/unova/u3d_musical.c; the pack unova/black_musical.pak from tools/unova/build_musical.py
(make_pack.sh; never committed): a/0/4/5's 100 prop textures (BTX0, decoded with tools/sinnoh/nitro.py) and their
12-byte records (position, allowed positions, category, offset), a/1/1/1-4's four shows (category shares, the NPC
performers with their props and names: banks 76 / 77; titles in each show's own text), overlay 10's fan tables.

- Black's flow (ov010 musical_event.c): MUSICAL_StartMusical ends the receptionist's script; Unova_Musical_FieldFrame
  then runs the theater zone's script 3, the DRESS UP screen, script 4, the STAGE, Black's scoring (SplitBonus, then a
  used prop's share again; capped 255), the RESULTS, the save's records and the ten fans with props
  (RollProgramRewards), script 5 and the shared 0x28CC. The scripts read it through MUSICAL_GetValue 30-39 and
  MUSICAL_BufferString (u3d_vm.c); fans through GetProgramInfo. Black's auto message mode (link shows only) is the
  game's text auto-scroll.
- Props sit at body points found from each POKéMON's own picture outline (Point: ears, head, eyes, face, body, waist,
  hands), Black's offsets on top; capes and wings behind. One prop per body slot (Black's nine).
- The saved record is 96 bytes at the end of UNOVA's VM work (owned props, last show's categories, counts, fan points,
  fans, the last outfit).
- Co-op: a dress-up's end sends MPR_MUSICAL (16) with the POKéMON and props; friends' latest dress-ups take NPC places
  on the stage (scored as everyone's). Protocol 82.
- Tests: `mp musical PROPS [SLOT]`, `mp musicaldress SLOT`; scenario unova_musical. A debug warp (`mp u3dzone`) ends
  any script still running where the player was.

## UNOVA's phenomena, fishing, NIMBASA's stadium trainers, greetings (1.199.9)

- Phenomena (src/unova/u3d_phenom.c, Black's ov021 effect_encount.c): the pack keeps each tile's
  MAP_ATTR_GetEncounterEffectKind in the high four bits of its battle byte (tools/unova/build_pack.py phenom_code: 0-3
  grass with flag 4, 4 cave floor, 5 / 6 water, 7 terrain 0x20, a bridge's planks; u3d.c U3D_PhenomKindAt). Each step on
  an UNOVA map (field_control_avatar.c, after the step scripts) counts once UNOVA's first badge is won and the zone has
  an encounter table; the zone's setting (row byte 7: 20 steps at 10%, or 5 at 15%) rolls; a tile is picked in Black's
  search window (sSearchAreaOffsets, inside the player's 32 x 32 block of Black's grid), never under a person. Stepped
  onto: a dust cloud 40% a battle (else a gem 85% / EVERSTONE 5% / a stone 10%), a bird's shadow 20% (else a wing), the
  rest a battle; the battle from Black's type 2 (land) or 4 (water) table, repels ignored (wild_encounter.c
  MP_U3dSpecialWild); the item through Black's script 10133 (PROC_FLD_StoreEffectEncountItemId). Drawn with the game's
  field effects (jump grass leaves, dust, ripples every 16 / 24 frames) and a SHADOW_XL sprite with mpShadow circling;
  sounds once a loop within 10 tiles. Tests: `mp u3dphenom [KIND [1 | 2 | 3 | 4]]` (natural search / in front / the
  zone's setting / in front giving an item / a battle); scenario unova_phenomena.
- UNOVA's fishing (wild_encounter.c U3dFishInfo / U3dFish): Black's fishing table (type 5) at Black's odds 40 / 40 / 15
  / 4 / 1 whichever rod, Kai's Gen 1 bite; at the ripples (type 6) a sure bite (field_player_avatar.c).
- NIMBASA's stadium trainers (u3d_vm.c NpcTable, NpcFromRow): Black's NPC table (a/2/0/9) appended to the scripts pack
  (version 11); SetNpcEvent(Pair)FromTable set a person's script to the row's trainer (3000 / 5000 +), SetNpcTriple
  their look too (U3D_Vm_PersonGfx at spawn, ObjectEventSetGraphicsId if already shown), ApplyTableEventKeys lets every
  table trainer battle again, PickSixDistinctRandom picks the day's crowd rows. Overrides last while the player stays
  in the zone. Scenario unova_stadium.
- Greetings, birthdays, the trade counter (u3d_vm.c): GetNpcGreetingMessage with Black's gGreetingCounterTable, misc and
  random message tables (the clock's minutes, the records, the badges, the player's gender); GetBirthdayMessageIds as
  Black's on any day but the DS owner's birthday (Kai keeps none); StartCountOtherOtIdsTask counts other trainers' IDs
  over the party and every box (50 at most). `mp setot SLOT ID` gives a party POKeMON another trainer's ID for tests.
  Scenario unova_greetings.

## POKéMON forms outside battle, in every region

The user (2026-11-15): "form changes, and they must scale across all regions". One system, src/mp/mp_forms.c
(include/mp_forms.h), for every region's POKéMON:
- Where a form lives: MON_DATA_FORM, the high four bits of the BoxPokemon's language byte (MON_DATA_LANGUAGE masks
  them off; the save's layout is unchanged and the form travels in trades, co-op and the boxes), or worked out:
  GIRATINA (the GRISEOUS ORB, or stored 1), ARCEUS (its PLATE), DEERLING / SAWSBUCK (the season, U3D_Season(), in every
  region), BASCULIN (personality bit 8).
- What a form changes: stats (MP_Form_BaseStat in CALC_STAT; GetDeoxysStat stands aside when the form isn't 0), types
  (MP_Form_MonTypes, MP_Form_FitBattler in battle), Abilities (GetMonAbility), MOéMON and POKéMON pictures, palettes
  (under the species' own tags: sprites look the palette up by that tag) and icons. The data: src/mp/mp_forms_data.c,
  graphics/moemon/forms/, graphics/pokemon/forms/ from tools/moemon_forms/gen_forms.py (Quetzal's ids; separate
  tables, never the species-indexed ones Moemon Maker copies at a fixed size).
- DEOXYS: 0 is Emerald's own Speed Forme, 1 Normal, 2 Attack, 3 Defense; a DEOXYS met in KANTO is FireRed's Attack
  Forme, in SINNOH / UNOVA / JOHTO the Normal Forme (MP_Form_Init). Platinum's and Black's numbers (0 Normal .. 3 Speed)
  go through `f >= 3 ? 0 : f + 1` (s3d_misc.c op 49, u3d_vm.c U3D_Vm_KaiForm / BlackForm).
- The changers: SINNOH's Platinum scripts (tools/sinnoh/gen_scripts.py -> `sinnoh 61` ops in s3d_misc.c: 34
  SetPartyGiratinaForm, 47 GetPartyRotomCountAndFirst, 48 SetRotomForm (the move's slot in VAR_0x8009), 49
  ChangeDeoxysForm (the meteorites), 50 TryRevertPokemonForm); Black's (u3d_vm.c: PROC_GetMonForm, ChangeMonForm (the
  meteorite, script 10270), SetRotomFormMove (slot, the move's slot, form: the appliances, script 10315)); Black's
  trainers' forms from their team records (u3d_battle.c BuildTeam); the GRACIDEA from the BAG on SHAYMIN by day
  (item_use.c ItemUseOutOfBattle_Gracidea, party_menu.c ItemUseCB_Gracidea: the icon redrawn at once); SHAYMIN's Sky
  Forme ends at night (MP_Form_MapLoaded); BURMY takes its last battle ground's cloak (MP_Form_AfterBattle). ROTOM's
  appliances: MP_Form_SetRotom swaps the form's move for the last one's, or puts it in the given slot.
- SINNOH's ROTOM room is open without the SECRET KEY (the user, 2026-11-15; a DS event in Platinum): gen_scripts.py
  answers CheckItem ITEM_SECRET_KEY and CheckDistributionEvent DISTRIBUTION_EVENT_ROTOM with TRUE and drops the
  "used the SECRET KEY" line at ETERNA's Galactic building wall; GetRotomFormsInSave is s3d_misc.c op 51 (a form
  any ROTOM in the party or boxes has: its appliance gone); the appliances are Platinum's sprites (sprites.py no longer
  hides ROTOM_*; gen_maps.py SCENE_PEOPLE shows them by the room's flags). Scenario sinnoh_rotom_forms.
- Tests: `mp form SLOT [FORM]`, `mp sinnohop OP A B [V8009]` (a SINNOH op straight); scenarios forms, forms_changes
  (SINNOH's ops, the GRACIDEA through the BAG), forms_unova (Black's meteorite and appliances).

## SINNOH's BATTLE HALL lobby: the record keeper, SERENA / WINSTON, the day's visitor (1.199.10)

- The HALL keeps each kind's best streak (s3d_hall.c records[640], appended to the HALL chunk: older saves load short
  and their one record goes in once, recordsSeeded); a new POKéMON clears only its own streak and ranks now.
- Platinum's commands: GetNumSpeciesWithBattleHallRecords (op 52), GetBattleHallTotalSinglesRecord (53, at most 10000),
  GetBattleHallRecordKeeperStats (54: Platinum's milestone table and BP, TEXT slots 1-4), CheckIfBattleHallStreakIs50
  (55: the last challenge's end, lastStreak).
- The lobby's load action: the game's counter runs the challenge in the lobby, so Platinum's frame table (its corridor's
  way back) is left out (gen_scripts.py NO_FRAME_TABLE); a challenge's end sets VAR_BATTLE_HALL_LOBBY_LOAD_ACTION to the
  game's 6, the lobby's next load turns it to 1 for Platinum's OnLoad (the day's visitor, the reporter), the one after
  to 0 (Sinnoh_HallLobbyLoad). The FRONTIER's map load sets FLAG_HIDE_BATTLE_HALL_MAJOR_NPC (Platinum's
  BattleFrontier_OnTransition, its first line). SERENA / WINSTON and the visitor are shown by their looks (gen_maps.py
  SCENE_PEOPLE / VAR_LOOKS). Test `mp hallrecord SPECIES BEST`; scenario sinnoh_hall_records.

## The FRONTIER's records boards (1.199.10)

Platinum's boards in the five lobbies (scripts_battle_frontier_records.s, bg events from 10450: gen_words.py lets the
shared file through). OpenFrontierRecordsApp is s3d_misc.c op 56 between the board's own fades: the TOWER's and
FACTORY's records (the game's own halls) in the game's own results window (frontier_util.c ShowFacilityResultsWindow
through CallFrontierUtilFunc), the HALL's, CASTLE's and ARCADE's in that window's frame with Platinum's board words
(s3d_frontier.c Sinnoh_RecordsShow; the bank battle_frontier_records is in tv_data.py's named texts): the HALL a kind's
record, picked from Platinum's letters menu (ShowBattleHallRecordMonSelectionMenu, op 58: s3d_hall.c
Sinnoh_HallRecordMenu), the CASTLE its points. Op 57 answers the board's CallBattleHallLobbyFunction (a streak on, its
POKéMON), op 59 closes the window. DOUBLE and MULTI the game's HALL, CASTLE and ARCADE don't hold (and the FACTORY's
MULTI) show no streak. The TOWER's machines in Platinum are its Wi-Fi results and leaders: closed (online only).
Scenario sinnoh_frontier_records.

## KANTO's and JOHTO's post-game, checked (1.199.10)

The user asked (2026-11-15) whether KANTO's, JOHTO's and SINNOH's post-games were finished. KANTO / JOHTO had the
158-case audit (docs/REGIONS_AUDIT.md) but no pass over the post-game as a whole, so:
- `mp qzpostgame 1|2` leaves a save as JOHTO's / KANTO's HALL OF FAME does (its eight badges, the LEAGUE beaten, the
  HALL OF FAME script's own flags through its own calls: data/scripts/obtain_item.inc EventScript_MpDebugQzPostgame*;
  no credits).
- tools/test/npc_sweep.sh POSTGAME=1 34 39: every person and sign of both regions talked to in that state (crash, hang,
  a script still holding the player, a special not ported).
- New scenarios: kanto_sevii_quest (FireRed's RUBY / SAPPHIRE quest end to end: MT. EMBER, CELIO, DOTTED HOLE,
  GIDEON in the ROCKET WAREHOUSE, the network linked), kanto_legends_battle (MEWTWO 70, MOLTRES, ZAPDOS, ARTICUNO 50).
- Already covered: KANTO's ELITE FOUR rematch teams (kanto_e4_rematch), TRAINER TOWER, BIRTH ISLAND, CAPE BRINK,
  SELPHY, VS SEEKER, SEAGALLOP, ICEFALL CAVE, the TOGEPI EGG; JOHTO's RED on MT. SILVER (johto_red), the weekly rival
  (johto_rival_days), the leaders after the LEAGUE, the BATTLE TOWER, the beasts, LUGIA / HO-OH and the GS BALL.
- Decided earlier, not gaps: FireRed's KANTO roamer (the beasts are JOHTO's: docs/regions_audit/K3_findings.md),
  the wild tables by GENERATION (Quetzal's modern additions at GEN 5+).

## Objects as the original games draw them (the sprite audit, 2026-11-15)
The user: stand-ins (a little kid for KANTO's TOWN MAP and the docked S.S. ANNE, a YOUNGSTER where a 3D thing should
be, things unseen but in the way in SINNOH) are to be the real thing, checked against FireRed, Crystal, Platinum, Black.
- KANTO matches FireRed object for object (position and picture, tools: compare each map.json with pokefirered's). Its
  two stand-ins were sizes the Quetzal import couldn't take (tools/quetzal_port/gen_objects.py): the TOWN MAP (32x16, on
  a 32x32 sheet with its feet's line kept: PADDED) and the S.S. ANNE (128x64: drawn by mp_mappic.c as before, its
  departure too; its object, kept for its flag, a clear 16x16 sprite: BLANK). New ids go after every other (0x258,
  0x259) so saved ids never move.
- JOHTO: Quetzal's maps aren't Crystal's, so each person is matched to Crystal's by their words (their script's texts
  against pokecrystal's), then checked against the sprite Crystal gives them. Quetzal's finer choices stand (a CAMPER
  or PSYCHIC where Crystal had its one YOUNGSTER; MAHOGANY's EXPERTS keep the battle pictures they go with); the wrong
  sex, age or person is fixed: tools/quetzal_port/fix_sprites.py (13 people: TUSCANY, MONICA, WESLEY, a FISHER drawn
  as a woman, the GRUNTS' sexes, BUENA's receptionist...).
- SINNOH: Platinum draws ten object kinds as 3D models (pokeplatinum ov5 sObjectEventGfxModelEntries). The signs and
  mailboxes were already (s3d_signs.c); now the BOOKs too, and the ones its scripts add and remove: the ELITE FOUR's
  room doors (the way in shuts behind the player, the way out opens once the member is beaten: before, they weren't
  there and the way out was open) and the wall before ROTOM's room (its SECRET KEY script). They are solid people
  nobody sees (MOVEMENT_TYPE_INVISIBLE, by their own flags: gen_maps.py sprites.MODEL_OBJECTS) and s3d_signs.c draws
  the model where each is while its flag says it's there (sSinnohModelObjects from gen_signs.py; the models packed by
  gymprops.py). GALACTIC HQ's crowds of grunts (64x32 / 128x32 billboards) are kind 5 in the sprites pack
  (build_gfx.py wide()), drawn whole by the big sprites (S3D_Gfx_Wide, set each frame in s3d_signs.c); new sheets go
  last (build_gfx.py LATER) so saved ids never move.
- UNOVA: Black turns an object code into its table entry piecewise (aletheia FLDMMDL_ObjCodeToTableIndex: under 0xDF
  as is, 0x1000-0x1235 less 0xF21, 0x2000-0x2009 less 0x1CEB, else 10); the maps took codes as entries, so 81 objects
  (STRENGTH boulders, the DRAGON SKULL, ROUTE 13's letter writer...) found no sheet and showed a YOUNGSTER
  (gen_maps.py obj_index, u3d_vm.c ObjIndex). A code with no sheet is one Black never draws as a sprite (its table's
  drawType 0: the blockers, codes 0 and 185; drawType 2: a model): a clear sprite now, the YOUNGSTER only without the
  pack (event_object_movement.c UnovaObjectInfo). The models (a/0/4/9: bigrock, bigrock2, dragon_bone, tr_grass,
  tr_ground, cube) are the pack's gimmick 248 (gimmicks.py OBJMODEL_SETUP), drawn where their objects stand
  (u3d.c ObjModelsDraw). The boulders push with Black's STRENGTH (its event flag 964: field_player_avatar.c
  TryPushBoulder, fldeff_rocksmash.c MP_ObstacleGfxIs).
Tests: kanto_sprite_audit, sinnoh_model_objects, unova_sprite_audit.

## The BATTLE FRONTIER's Scratch-Off Cards (2026-11-15)

Platinum's last unconverted script entry (scripts_scratch_off_cards.s, the attendant north-west of the FRONTIER's
plaza) and its screen (pokeplatinum src/applications/scratch_off_cards), on one 240x160 screen as the user approved
(mock-ups docs/sinnoh/mockups/, tools/sinnoh/mockups_scratch.py, cleaned 2026-11-15: every card whole, all four prize
rows, nothing over the cells).
- The script is Platinum's: BP through the game's own BP box and frontier points (gen_scripts.py ShowBattlePoints,
  CheckBattlePoints, RemoveBattlePoints...), OpenScratchOffCardsApp = special Sinnoh_ScratchOffOpen + waitstate,
  GetScratchOffCardsWonItem = Sinnoh_ScratchOffWonItem (VAR_0x8004 card -> VAR_0x8005 item, VAR_0x8006 count);
  BufferItemNamePlural is the game's plural now ("Received 3 PASSHO BERRIES!").
- The screen (src/sinnoh/s3d_scratch.c, drawn as UNOVA's screens are but in SINNOH's own code: sdl2.c / display.c
  Sinnoh_Scratch_*): Platinum's rules (two DITTO, three of the first prize, two of each other, a NUGGET among the four,
  three cells to scratch, 380 of 500 middle pixels bare to show), its pull-out, slides, flashing boxes, pop-up and
  DITTO's mosaic. Platinum's two screens are one: the prize card (its top screen) slides in as each card begins and
  shows while R is held; the touch screen's stylus is a coin the + Control Pad moves cell to cell, A held scribbling
  Platinum's 6 x 6 strokes across the cell; B is its NEXT CARD / CANCEL button.
- Art: sinnoh/platinum_scratch.bin, the very pictures Platinum's screens show, rendered from the user's ROM by
  tools/sinnoh/build_scratch.py (rom_pack.sh, the release's PLATINUM_ROM_URL secret; never committed); words:
  scratch_off_cards_app through the names table (tv_data.py TEXT_BANKS).
Test: sinnoh_scratch (`mp scratch`, `mp scratchcell [VALUE|w]`).

## UI STYLE (1.200.0)

OPTIONS > DISPLAY > UI STYLE: KAI (the default), RED, CRYSTAL, FIRERED, PLATINUM, BLACK, a setting per save file
(gMpConfig.uiStyle; `mp uistyle NAME` in tests). Design, approval and how each style's art was made:
docs/ui_styles/UI_STYLES.md ("Building it" for the game's side).
- src/mp/mp_uistyle.c reads a style's pack (uistyle/*.pak, sinnoh/ui_platinum.pak, unova/ui_black.pak) and draws over
  KAI's finished frame (MP_UiStyle_Composite): the battle boxes and panels, the field's message box, START, the party,
  OPTIONS, the BAG, the summary, then KAI's pop-ups (PopUps). What it draws over is hidden first (gMpUiHideRects,
  gMpUiHideBg0, sprites' mpNoDraw), so KAI's own boxes never show through.
- Words come from KAI itself: every text printer's string and position is captured per window (text.c
  MP_UiStyle_TextPrinted / TextRun, window.c WindowShown / WindowFilled / WindowRectFilled), the screens' own numbers
  through small view functions (MP_Bag_View, MP_Options_View, MP_Summary_View / Words / BallLine, the party's state).
- Pop-ups: a window is one when menu.c framed it (MP_UiStyle_Framed: dialogue or standard frame) or the battle drew a
  box round it (MP_UiStyle_BattleBox from HandleBattleWindow: YES / NO, the level up's stats); its frame is the
  style's "win" picture, its words "win.text" (C_SEL0 red, C_ALT grey), faded as its own window's palette. A message
  box at the screen's foot is the style's message box. A message ending on its last \p keeps that page up (Msg).
- KAI's button icons and extra symbols ({PLUS}, {LV_2}, PP, ID...) are the style's letters (KeypadWord, SymbolWord).
- Fields past 160: F_CREATURES (1 when the game says POKéMON) for BLACK's re-spelt title.
- 1.200.3 (the user's fix list, 2026-11-16):
  - A pop-up is redrawn in the style's letters only when every line fits (PopUps lays them out first: inside the
    window, clear of each other at the font's height) and nothing is drawn into it but words: a picture blitted into
    it (window.c MP_UiStyle_WindowPicture; the text printer's own ▼ and button icons don't count: gMpUiTextBlit) or a
    sprite shown over it (SpritesOver, the CO-OP menu's icons) keeps KAI's inside as KAI laid it out (KaiInside: the
    window's pixels in its palette on the style's paper, its sprites drawn again) in the style's frame. So nothing a
    style draws runs over a window, and the CO-OP menu keeps its icons and layout in every style.
  - Words longer than a style's box page by themselves as KAI's own descriptions do (AutoPage: the first page 210
    frames, each after 150): the BAG's description, the summary's Ability and move words.
  - The BAG's picture is the pocket's and the player's: C_FEMALE set from the player's gender, each style's own per
    pocket (FIRERED item_menu_icons.c's frames, the TM CASE disc, the BERRY POUCH; CRYSTAL pack.asm's PackGFX frames,
    KRIS's pink pack; PLATINUM bag_sprite_male / female by pocket type; BLACK HILBERT's bag / HILDA's tote cells).
  - OP_MSG ALIGN 2 / 3 centres each line (3 on the 8-pixel grid; CRYSTAL's long pocket name on two lines, OP_MSG 1);
    the summary's POKé BALL lines snap to a list's N-pixel rows when N > 1 and its ball goes where ICON 4 says (BLACK).
  - START is reported to a style from its window's first frame (start_menu.c MP_StartMenu_State, step 3), so the
    style's START shows whole at once instead of KAI's rows printing first.
  - The controller-only buttons (LT, RT, LS, RS, the west / north face buttons) are letters too, named for the pad in
    hand (KeypadWord).
- 1.200.4: the party from a Double, Triple or co-op multi battle is the style's own party screen too (the games these
  styles copy have one party screen for every battle): mp_uistyle.c PartyLayoutStyled (every layout but the multi
  battle's showcase), party_menu.c moves the cursor as the style's single screen does (MP_UiStyle_PartyStyled).
  Every menu's opening, closing and switching was recorded frame by frame in every style against KAI (START, BAG,
  party, its submenu, the summary, OPTIONS, SAVE, the CO-OP menu, a message box, the battle's panels, a whole turn,
  the BAG and party from battle): START's rows printing before the style's START showed was the one flash.
- 1.200.5: closing START, a pop-up or the field's message no longer shows Kai's for a frame (the hidden places stay
  hidden three frames after they close, the screen showing the old tiles that long: PreFrame's tails). The field's
  message box is hidden where BG0's scroll puts it (the map name's pop-up slides away by scrolling BG0, the message's
  tiles with it: HideKaiMessageBox). The caught ball in every style's battle boxes (C_CAUGHT, set by HudUpdate as
  TryAddPokeballIconToHealthbox decides): FIRERED's healthbox element 70, PLATINUM's parts tile 59 at x 8 of the bar
  row (healthbox.c sCaughtIconVRAMTransfer), BLACK's parts tile 0x360 left of the name (btlv_gauge.c
  BTLV_GAUGE_DrawCaughtIcon; boxes move in where it would be off the screen), CRYSTAL's $5D at hlcoord 1, 1 sitting on
  the bracket's corner (doubles and triples too), RED none; KAI's triple cards draw the healthbox's own tile
  (battle_interface.c MP_CaughtBallGfx). SELECT's move swap shows the held move (C_HELD0: grey arrow / corners / ring)
  and works in link battles: the swap goes to the others' games (MPR_BATTLE_MOVESWAP, protocol 83,
  battle_controller_player.c MP_Battle_OnMoveSwap). The move panel keeps the moves it was given once one is picked
  (the battle reuses that buffer: MP_BattleChoosingMove). OPTIONS > DISPLAY > WHITE BG (RED / CRYSTAL only:
  ui_white_bg, C_NOBG drops the boxes' OP_BACKING); THEME is KAI's alone (mp_darktheme.c MP_Theme_Dark, shown as UI
  STYLE'S). RED / CRYSTAL's party has no CANCEL (NavPlace leaves 7 out, the cursor goes round). Pop-ups on the party
  screen are the style's (its icons don't count as sprites over them), a pop-up grows to hold the style's wider
  letters (one at the left edge across the screen, one at the right leftward), lower ones are drawn first and a
  widened one pushes the one over it up. The MOéDEX page after a catch has no battle drawn over it
  (pokedex.c MP_DexCaughtPageShown). The Game Boy fonts have "…" (font_extra $75).
- MENU POKéMON (OPTIONS > DISPLAY, RED / CRYSTAL; ui_menu_mons original / extended / kai): the party screen's icons
  as the Game Boy game drew them. tools/ui_styles/gb_icons.py: the games' own picks for their 151 / 251 (pret's
  data/pokemon/menu_icons.asm; RED's ten built from its sprite sheets as its symmetric OAM writer lays them, the
  helix from the fossil sprite, the ball and helix shaking a pixel), every later POKéMON given its evolution line's
  icon (nearest stage) or the icon the game gave most to its POKéMON of the same body shape and first type, then
  shape, then type (data/species_shapes.csv from PokeAPI). Packs carry spec "icons" (OP_ICONSET: a byte a national
  number, 0 the EGG, the last any other; pictures B + 2 * icon + frame; set 0 ORIGINAL, 1 EXTENDED), drawn by
  mp_uistyle.c StyleMonIcon where the party spec places Kai's icon, its frame Kai's icon's own. EXTENDED (CRYSTAL:
  set 1, shown in OPTIONS once a pack has it, MP_UiStyle_HasIconSet) is Crystal Clear 2.5.11's own icon for each of
  the 251 and its EGG in their own colours, taken from the game as it runs because reading the ROM alone doesn't
  find them: tools/ui_styles/cc_icons.py plays a new game in PyBoy (the inputs in BOOT) to the bedroom, writes six
  POKéMON at a time into the party (wPartyCount $DCD7 as pret's Crystal), opens START > POKéMON and reads each
  slot's four sprites for 90 frames (pixels from VRAM, colours from the screen), two frames each, into
  tools/ui_styles/data/crystal_clear_icons.png (committed; the ROM never is; UNOWN's letter follows the starter's
  random DVs). gb_build.py adds them with every later POKéMON mapped as ORIGINAL's are. `mp menumons
  original|extended|kai`.
- 1.201.0 (the user, 2026-11-16): WHITE BG ON makes RED's and CRYSTAL's whole battle background plain (every region's
  scene and Kai's: mp_battlepic.c PlainBackground, through the full-colour picture hook, MP_BattlePic_AfterKaiBg after
  Kai's BG3 loads, battle_bg.c), and the boxes have no paper of their own any more (C_NOBG always). CRYSTAL lays its
  time of day's light over the whole scene above the message box (the background, the POKéMON, the boxes:
  mp_uistyle.c TintBattleScene, MP_BattlePic_SceneTint: the white of pokecrystal's bg_tiles.pal, MORN 4-9 28,31,16,
  DAY 10-17 27,31,27, NITE 18-3 15,14,24). RED's and CRYSTAL's boxes don't bob on the player's turn (BattleHuds drops
  the healthbox's y2). Every style's drawing in battle shows only inside the intro's opening window (WIN0 / WIN1 while
  WINOUT hides BG0: ClipToBattleWindow), so the message box opens with the screen as Kai's does.
- 1.201.2 / 1.201.3 (the user, 2026-11-17): a pop-up the style's letters widen grows only as far as its lines need
  (the save's box went across the screen over its YES / NO). MENU POKéMON frames are centred across their 16 pixels
  at build time (gb_build.py center_icon) and drawn without Kai's icon's bob. RED / CRYSTAL's SWITCH is theirs
  (party_menu.c Task_GbSwitch, as pokered SwitchPartyMon / pokecrystal _SwitchPartyMons): the first row cleared
  (MP_UiStyle_PartyBlank) with the swap sound, the second cleared at once, then, that sound done, the sound again as
  both are drawn swapped; the sounds are Red's SFX_SWAP (a bank-1 sound, rendered from its own header) and Crystal's
  SFX_SWITCH_POKEMON (tools/moemon_legacy/sfx_render.py, MP_LegacySfx_PlaySwap). A held item is Crystal's own 8 x 8
  tile (gfx/stats/item.png / mail.png, kept in tools/ui_styles/data/; spec "helditem") in place of the icon's
  bottom-left quarter as Crystal lays it, in RED too; with KAI's icons, where Kai's item sprite goes.
Tests: ui_style_battles, ui_style_screens, ui_style_dpad, ui_style_party_battles, coop_move_swap;
tools/ui_styles/check_specs.py.


## UI STYLE fixes (1.202.0)

- Statuses on the battle boxes in every style (Single, Double, Triple): RED / CRYSTAL print PSN / PAR / SLP / FRZ /
  BRN in the level's place (gb_build.py level_or_status; the Triple card's bar takes the two-digit length); FIRERED's
  badge from healthbox_elements 21-35, colour 12 from sStatusIconColors, ending where the HP label began, which gives
  way to B_INTERFACE_GFX_HP_BAR_LEFT_BORDER, the caught ball hidden (fr_build.py status_imgs); PLATINUM's from
  healthbox_parts 41-55 after the caught ball's tile (x 16 a foe's box, 32 the player's single, 24 a double's;
  pt_build.py); BLACK's from the app icons a/0/8/3 (characters 12, palette 11, cells 14: cell = the status's anim)
  at sGaugeStatusIconOffsets (-30, 8) / (-38, 8) (bw.py status_icon, OverlayTables.status). On the Triple cards the
  badge takes the level's place. Test: `mp status SLOT VALUE` before `mp wild` / `mp double` / `mp triple`.
- RED / CRYSTAL with WHITE BG: each battle box is drawn into sOutlineBuf (Put marks drawn pixels with bit 15), then
  ringed with a 1 px white (faded with the box) and laid on the frame (mp_uistyle.c DrawSpecOutlined).
- (Reverted in 1.202.4: a misreading of the user's request, which was about the field message box.) RED / CRYSTAL
  pop-ups once wrapped long lines and grew; they keep Kai's window again (Kai's letters in the style's frame where the
  style's don't fit). struct Run keeps 160 letters.
  `mp popup W H TEXT` (| a new line) / `mp popupclose` make a plain framed window for tests.
- The caught ball in co-op wild Double / Triple battles: they're link battles flagged BATTLE_TYPE_TRAINER, so
  battle_interface.c TryAddPokeballIconToHealthbox, mp_tricards.c and the styles' h->caught also accept
  gMpCoopBattle && gMpCoopWild.
- Battle boxes closed by HandleBattleWindow(WINDOW_CLEAR) take the windows inside them away and copy the tilemap at
  once (YES / NO stayed up through the fade to the party); the style keeps drawing a closed box for 3 frames
  (sLinger) while the clear reaches the screen, so the level up's box never shows Kai's for a frame.
- A catch in a battle that goes on (co-op Double / Triple with another foe out): MP_CatchJingle_GoesOn decides it on
  every game (MP_Coop_OtherWildOut reads the foes' party HP off the master, gBattleMons only on it); the ball's click
  then stops only SE1 / SE3 and starts the ducked jingle (battle_anim_throw.c), never m4aMPlayAllStop. Tests
  coop_catch, tri_catch (log "catch jingle: the song back up ... playing 1" on every game).

## The EXP audit, field moves' badges, card flow fixes, the styles' party SWITCH (1.202.1)

- The EXP CURVE's ceiling (max of the area, the region's frontier and the badge floor) is capped by Top() =
  MP_LevelScale_BadgeCap(MP_Region_ScaleBadges()): water or a frontier past the badges can't raise it. The host's
  ~2000 EXP at Lv30 by NUGGET BRIDGE came from KANTO's water (Lv34-36) counted because SURF was owned (a MoeGatcha
  prize) and the frontier was never lowered. Debug: `mp expfrontier N`; the log prints "top T ceiling C".
  Test exp_curve_cap.
- (2026-11-19) A co-op battle's ceiling is the group's: the highest of the players' own (MP_Coop_ExpCeilingFor), the
  same for every POKeMON in it. Each player's own came from their own save's frontier, which on a friend's game lagged
  the host's: the trainers' teams are built (and noted, MP_LevelScale_LogTrainer) only on the master's game, and the
  water only counts for a party with SURF. With the same badges a friend's Lv30 team was cut to ~11% beside the host's
  boosted one in the same battle ("I got 100, he got 1000"). A friend's game now notes the trainers it fought in co-op
  too (mp_coop.c CB2_MpCoopFinish). Scenario coop_exp_ceiling (before: slot 0 +124, slot 3 +11; now both +124).
- Whole (unsplit) EXP only where LEVEL SCALING is on and this region's LEAGUE is beaten (battle_script_commands.c
  MpExpUnsplit: MP_Region_ClearedHere).
- Field moves' badges: MP_Region_FieldMoveBadge's tables are in FIELD_MOVE order (0 CUT, 1 FLASH, 2 ROCK SMASH, 3
  STRENGTH, 4 SURF, 5 FLY, 6 DIVE, 7 WATERFALL, 8 WHIRLPOOL): KANTO {1,0,5,3,4,2,7,6,7}, JOHTO {1,0,0,2,3,4,7,7,6}.
  Before, SURF asked for FLASH's badge. qz_specials.c's ROCK SMASH is index 2. `mp fmbadge [REGION BADGE]`; test
  region_fieldmove_badges.
- MoeGatcha prizes (OT ID GACHA_OT_ID: MP_OtIsGacha) don't count as traded for the traded EXP bonus, solo or co-op.
- Mail trades carry the sender's region (one byte after the deposit, read only when present); a POKéMON arriving
  from another region starts there at Lv5 like any other (mp_region.c MP_Region_ArriveFrom).
- The party screen's long messages (WIN_MSG: "... HP was restored ...") are drawn after the slots in every style, so
  they sit over the party (mp_uistyle.c PartyScreen); `mp partymsg` shows one.
- Card duels (shared tcg_flow.c, so the board and the phone both): TcgFlow_NeedsDeck lists the Trainers that take from
  the deck (BILL, POKEDEX, both POKE BALLs, ENERGY SEARCH, COMPUTER SEARCH, POKEMON TRADER, MOON STONE, THE BOSS'S
  WAY, MASTER BALL). With an empty deck the flow refuses them ("Your deck is empty.") and TrainerHasUse says no.
  POKEMON BREEDER's Basic follows the evolving rules (not new this turn, not on the first turn). Found by TcgCoreTest
  (android/coretest), which passes now at five seeds. The card test scripts link android/app/src/main/cpp/aw_file_sync.c
  (the collections save through AwFile).
- FIRERED / PLATINUM / BLACK party SWITCH: party_menu.c Task_StyleSwitch slides the style's own boxes. The slots go out
  8 px a frame to their sides (each slot's side from the style's layout), swap, and come back
  (MP_UiStyle_PartySlide / PartySlideSteps). Icons go with them, off the left edge too (NO_PLACE marks "none").
  RED / CRYSTAL keep Task_GbSwitch; KAI keeps its slide. Test ui_style_party_switch.
- (1.202.2) RED / CRYSTAL pop-ups never wrap a run Kai set against the window's right edge (a tile's margin or less,
  past the first third: the CO-OP hub's "A OPEN   B CLOSE", MpUi_HelpInto 4 px in). It keeps its margin and moves left
  (PopUps rightSet). Wrapping it grew the box up under the hub panel and hid the help's first line.
- (1.202.3) RED / CRYSTAL field messages: a page whose lines in the style's letters are more than the box's two keeps the
  box's layout. The f.msg / b.msg / bag OP_MSGs lost their close-up (B / C / D, gb_build.py). text.c RenderText asks
  MP_UiStyle_HoldLine before each letter: at the first letter of a line past the second, the printer waits, the ▼
  shows (Printed's waiting), and A scrolls the line up (MP_UiStyle_HoldDone; Msg shows the last two printed: pokered's
  `cont`). Field box only (AtFoot), never in battle (co-op battles mustn't wait on one player) nor with autoScroll.
  `mp fieldsay TEXT` (| a new line); test ui_style_gb_message.
- (1.202.3) MENU POKéMON as pret: gb_build.py anchor_icon moves both frames by the first frame's anchoring, so the second
  sits where the game draws it (Red's BALL / HELIX shake 1 px, MONSTER hops; Crystal's poses). RED animates only the
  cursor's POKéMON (pokered AnimatePartyMon). CRYSTAL raises the cursor's 2 / 1 / 0 px (green / yellow / red HP, GetHPPal
  on 48 px) every other 16 frames (pokecrystal SpriteAnimFunc_PartyMonSwitch): mp_uistyle.c PartyScreen. Check
  tools/ui_styles/check_icons.py POKERED POKECRYSTAL.
- (1.202.4) The pop-up wrapping above (and 1.202.2's right-set rule that went with it) is gone: PopUps lays words out in
  Kai's window as before 1.202.0 (the user: the CO-OP menu's help box back to its old size). RED / CRYSTAL's long
  messages are the field box's hold and scroll (1.202.3).

## The foes close ranks (1.203.0)

The user's design (2026-11-17): in a Double or Triple Battle, when a foe leaves the field for good, the foes left take
the places that many POKéMON would have had from the start, and their HP boxes close the gap upward (a box only ever
rises). Both move together in one smooth 20-frame move. Only the foes' side, wild and trainer battles alike (PvP too:
each game's foes are the other side). It changes looks only. **Black's Triple Battle rules are never considered**
(CLAUDE.md): reach and adjacency stay Kai's.

- "Leaves the field for good" is gAbsentBattlerFlags: fainted with nobody to send in, caught (co-op wild), an empty
  co-op wild slot. Link battles copy the flag to every game, so every player's screen shifts alike (tests coop_catch,
  tri_catch, tri_one_mon, tri_padded log the same "foe shift" lines on each game).
- src/mp/mp_foeshift.c:
  - Targets: the k foes on the field, in screen order left to right (Triple OPP_RIGHT, CENTER, OPP_LEFT; Double
    OPP_RIGHT, OPP_LEFT), take sBattlerCoords' spots for a battle of k (3 Triple, 2 Double, 1 Single's
    OPP_LEFT 176,40), read through battle_anim_mons.c MP_BattlerSlotCoord. Their boxes, in box order top to bottom
    (Triple OPP_RIGHT, CENTER, OPP_LEFT; Double OPP_LEFT (44,19), OPP_RIGHT (32,44)), take rows 0..k-1.
  - Timing: the move starts once every foe on the field shows its box and no move animation plays. A sprite being
    sent out or faint-waiting for a replacement is never pushed. The move pauses while an animation plays. Two
    fainting together go straight to the layout for those left. A foe coming back (absent cleared) moves them back.
  - Where it reaches: GetBattlerSpriteCoord / GetBattlerSpriteFinal_Y add MP_FoeShift_Dx / Dy. Every move animation,
    POKé BALL, shadow, weather and a sprite rebuilt after the BAG / party uses the new spot. The battler sprites and
    KAI's Double Battle healthboxes are moved here by the change each frame; the box's other half, bar, caught ball and
    type icons follow the box. InitBattlerHealthboxCoords puts a rebuilt box where its row is
    (MP_FoeShift_BoxPos).
  - The Triple cards: mp_tricards.c CardPlace (also the type icons' MP_TriCards_Place) at MP_FoeShift_Row.
  - Every UI STYLE: mp_uistyle.c BattleHuds. Triple rows come from MP_FoeShift_Row, between sTripleFoe's anchors. A
    Double box follows the healthbox sprite. Its spec is the spot it has risen into once it arrives
    (MP_FoeShift_ShownPos: BLACK's hud.foe2.1 / .3).
  - Reset at CB2_InitBattle (before the boxes are made) and BattleStartClearSetData.
- Tests: foe_shift_triple, foe_shift_double (Lv100 foes, the chosen at 1 HP, SURF from all three). Checked by hand
  frame by frame: Triple left / middle / right / two at once and both Double sides in KAI, each style (RED, CRYSTAL,
  FIRERED, PLATINUM, BLACK), and the layout kept after the BAG.

## RED / CRYSTAL text read again, the box filled; KANTO / JOHTO mat arrows (1.203.1)

- A text wait (a page's arrow, RED / CRYSTAL's line waits) takes an A / B press only if no other wait took it on that
  frame (text.c TextPressTaken). Words read before print at once (mp_qol.c MP_Qol_FieldTextSpeed), and an instant
  printer runs every state in one frame, so one press passed every wait after it: lines went by unseen and the second
  reading looked different from the first. The style's waits also start fresh at each printing
  (MP_UiStyle_TextPrinted).
- RED / CRYSTAL fill the box (the user, 2026-11-17: "re-wrap so the dialogue uses the whole message box when
  available, while sticking close to the original text style"). In mp_uistyle.c FlowPage, once a line of Kai's runs
  past the box in the style's letters, its pushed-over words go on at the start of Kai's next line (Kai's break
  becomes a space). Kai's own breaks stay where nothing ran over, and a page still longer than the box waits for A at
  each line past the two. No timed scrolling and no joining of lines that fit (the user turned both down).
- KANTO / JOHTO mats: field_player_avatar.c HideShowWarpArrow shows no arrow on the warp tiles beside a one-tile mat
  (MP_ArrowWarpIsMatEdge, the check that already stopped them leaving). Test kanto_mat_arrow.

## MODERN's glows on the right Pokémon; a Triple's third and center Pokémon in animations (1.203.2)

The user (2026-11-17): MODERN's glows played on Pokémon the move had nothing to do with (THUNDERBOLT in Doubles and
Triples; the foe's confusion in a Single Battle lit up the player's own), and a Triple's middle Pokémon wasn't seen to
be hit by moves that hit them all.
- The glows: sprite.c AddSpritesToOamBuffer marks which OAM entries are an animation's effect (gMpOamFx) and the
  battle UI (gMpOamUi) as it builds the list, but the frame drawn after it is the OAM LoadOam copied the frame before.
  So whenever a sprite came or went (THUNDERBOLT makes dozens) the marks were a frame ahead and fell on whatever
  stood in those entries, a POKéMON too, which then glowed and left a trail. LoadOam now copies them as
  gMpOamFxLive / gMpOamUiLive with the OAM (as the shadows' and fades' were in 1.63.11), and the renderer reads those;
  the marks are cleared every frame, not only while MODERN draws (old marks from the last animation were read at
  the next one's start). Checked against the old build: the foe's confusion no longer touches the player's POKéMON,
  THUNDERBOLT no longer lights three others in a Triple.
- MODERN's bursts follow the battler a shake names (mp_modernanim.c BattlerFor: the partner a Triple's pass means,
  the places SELF-DESTRUCT names; nothing for an argument that isn't a battler, where it used to fall on the target).
- A Triple's third ally (Classic and MODERN alike; the frame count is unchanged, tests anim_classic / anim_modern):
  the scripts name only the target's (the user's) partner, so a spread move shook and flashed two of the three.
  battle_anim.c MpRunAnimTask runs AnimTask_ShakeMon / ShakeMon2 / ShakeMonInPlace / ShakeAndSinkMon /
  BlendMonInAndOut on ANIM_DEF_PARTNER / ANIM_ATK_PARTNER again for the third with gMpAnimThirdPass set
  (battle_anim_mons.c MP_AnimPartner gives it then; MP_AnimThirdAlly), and ShakeMon2 / SetGrayscaleOrOriginalPal on
  ANIM_PLAYER_RIGHT / ANIM_OPPONENT_RIGHT again for the centers (ANIM_PLAYER_CENTER / ANIM_OPPONENT_CENTER:
  SELF-DESTRUCT's and EXPLOSION's shakes, PERISH SONG's grey). GetBattlePalettesMask's partner sides take the third
  ally (F_PAL_DEF_SIDE / ATK_SIDE flashes). monbg still moves two (there are two BGs); the third stays a sprite.
- Nothing was found that hides a center outright: sweeps of SWIFT, SURF, EARTHQUAKE, THUNDERBOLT, PSYCHIC, PSYBEAM, ICE
  BEAM, SLUDGE BOMB, SHADOW BALL, CRUNCH, GIGA DRAIN, FLAMETHROWER, BUBBLEBEAM and others, at a flank and at the
  center, from both sides, show only the game's hit blinks. `mp foebmove MOVE` gives every foe only MOVE (tests).

## OPTIONS > GAME > INSTANT TEXT (after 1.203.2)

The user (2026-11-17): an option to turn on and off the instant text for words read before. INSTANT TEXT (the row
under TEXT SPEED; ON by default, as it always was) is gMpConfig.instantText, "instant_text" in the settings file and in
a new game's canonical list (save_slots.c). OFF: mp_qol.c MP_Qol_FieldTextSpeed prints a line read before at the TEXT
SPEED like the first time; signs and the skip button stay instant either way. `mp instanttext 0 / 1` (tests).

## GB OPTIONS (RED / CRYSTAL), stage 1 (1.203.3)

The user (2026-11-17) asked for OPTIONS > DISPLAY > GB OPTIONS: RED's and CRYSTAL's own ways, as toggles. Each player's
own (whatever changes timing is fitted to Kai's, so co-op never waits or desyncs). Colours follow real GBC rules (4 colours
a palette). The page is a DISPLAY row shown with UI STYLE RED or CRYSTAL. WHITE BG and MENU POKéMON moved onto it. The plan, in
stages:
1. (this) the page; BATTLE SCENERY: Emerald's grass / water / cave strips sliding in as a battle opens, OFF by
   default (battle_bg.c DrawBattleEntryBackground leaves BG1 empty; the real link VS frame and the multi battle
   intro stay); RED's CAUGHT MARK, OFF by default (Red had none): Red's own party POKé BALL (gfx/battle/balls.png's
   first tile, gb_build.py red_ball) where CRYSTAL's sits, in Single, Double and Triple boxes (mp_uistyle.c h->caught).
2. every ball thrown as Red / Crystal throw them (mp_legacy_anim.c, the GENESIS / EPOCH BALLS' engine), other balls
   coloured from their sprite;
3. Red's / Crystal's pre-battle transitions, fitted to Kai's length;
4. colours: battle sprites and the overworld quantized to the hardware (RED: DMG / POCKET / LIGHT / COLOR / GBA;
   CRYSTAL: GBC rules), over DISPLAY > COLOR but not the filters;
5. move animations and sounds from both games (anim_bake.py / sfx_render.py for every Gen 1 / Gen 2 move, the nearest
   for later ones), fitted to Kai's frame count.
Settings: gMpConfig.gbOptions[2] (RED, CRYSTAL), MP_GB_* bits (include/mp.h), "gb_options_red" / "gb_options_crystal"
(hex) in the settings file and the canonical list; MP_Gb_On / MP_Gb_Off (mp_uistyle.c). `mp gboptions red|crystal HEX`.
The GB fonts got a ">" (gbstyle.py SYNTH): the option pages' titles read "DISPLAY > ..." (it was "?").

### Button icons in their own colours; the JOURNAL's breaks; FIRERED's header (2026-11-18)

- Controller button icons (mp_buttons.c) are still drawn into the window in its palette's nearest colours (what anything
  reading the window sees), and each one drawn is remembered (Remember: window, place, icon, the indices used). Over the
  finished frame (sdl2.c VDraw, before UI STYLE's) MP_ButtonIcon_Composite paints each in its own colours
  (sBtnClassColor), moved as far as a fade moved the window's colour, on the pixels that still show it: the window's
  pixel still that icon's index (else the entry is dropped), the window's own tile on its background's map there now
  (WindowShownAt: a summary page's header shares its place with the others'), and the frame's colour the window's.
  The user: "Button icons should always show the correct colors and never change palettes" (a THEME DARK window turned
  them light, the summary's green made them pale). `mp buttonicons playstation` (tests have no pad);
  MOEMON_BUTTONS_PALETTE=1 shows the palette's version, MOEMON_BUTTONS_TRACE=1 logs each icon remembered.
- The JOURNAL in RED / CRYSTAL: FlowPage's joining of KAI's breaks after a wrapped line (the Game Boy's text flow) is
  off while the JOURNAL's page is laid out and drawn (sFlowKeepBreaks), so each sentence starts its own line.
- FIRERED's summary header: the last page keeps the bar's teal tail (empty), so the bar is the same length and shape on
  every page (fr_build.py header_ents; uistyle/firered.pak rebuilt from pret/pokefirered, the unchanged build matching
  the committed pack byte for byte first).

### GB OPTIONS stage 2: BALL THROWS (after 1.203.3)

With RED or CRYSTAL showing and BALL THROWS on its game (MP_GB_KAI_BALLS unset, the default), every ball is thrown the
Game Boy way: AnimTask_MpIsLegacyBall sends the throw to mp_legacy_anim.c (the GENESIS / EPOCH BALLS' engine: Red's
timeline in RED, Crystal's in CRYSTAL). Colours: RED in the Game Boy's greys (sRedGrays; the GENESIS BALL keeps its own
reds). CRYSTAL in Crystal's own BallColors palette for its balls (sGscBallColors, battle_anims.pal's six). Any other ball
gets a palette of that kind from its sprite (BallPaletteFromSprite: the colour its first frame shows most, with a
lighter or darker one of the same hue; mostly grey balls such as LUXURY take GRAY). Art comes through
mp_ballstyle.c MP_BallStyle_ItemArt, because ItemIdToBallId only knows Hoenn's balls. Timing (the user, 2026-11-18:
fitting it to KAI's left the ball still for a while before the fanfare and the words): the throw plays at its game's
own pace, as the GENESIS / EPOCH BALLS do (2 shakes 451 frames, a catch 464), and the battle goes on when it ends.
The way of throwing is the thrower's, on every game: MP_GbThrowStyle (1 RED, 2 CRYSTAL, 0 KAI) rides in the item
choice's byte 3 (BtlController_EmitOneReturnValue) to the engine (battle_main.c gMpThrowStyle by battler), then in the
throw's case id bits 5-6 (BtlController_EmitBallThrowAnim; MP_PROTOCOL_VERSION 86); each controller takes it off with
BtlController_BallCase into gMpThrowStyleShown, which GbThrow reads, so a friend on KAI sees CRYSTAL's throw and both
wait the same. A catch plays that game's own jingle with the "Gotcha!" words, as the GENESIS / EPOCH BALLS do
(mp_legacy_balls.c MP_LegacyBall_PlayCaughtJingle by gMpThrowStyleShown; KAI's fanfare comes from KAI's throw, which
the Game Boy's replaces: without it only the caught song played). Measured with MOEMON_ANIMLEN (battle_anim.c: "anim length: KIND ID FRAMES" for every animation);
`mp forceshakes N` rigs a throw. Scenarios gb_ball_throws, gb_ball_coop.

### GB OPTIONS stage 3: TRANSITIONS

With RED or CRYSTAL showing and TRANSITIONS on its game (MP_GB_KAI_TRANS, bit 8, unset: the default), a battle starts
with Red's or Crystal's own transition. tools/moemon_legacy/trans_bake.py runs both games' routines (pokered
engine/battle/battle_transitions.asm, pokecrystal engine/battle/battle_transition.asm) on the Game Boy's 20x18 tile map
and writes every frame into src/mp/mp_gb_trans_data.h: which cell each cell shows (Red's SHRINK and SPLIT move rows and
columns), the black tile, Crystal's Poke Ball square, rBGP (the flashes, the fade to black), Crystal's palette 7 (a
trainer battle sets every tile to it: trainer_battle.pal) and its wave (SCX per line). Red's eight are picked by its
three bits (a trainer; the foe 3 or more levels above the lead; a dungeon, MAP_TYPE_UNDERGROUND here), Crystal's four by
a cave and stronger, each with its Poke Ball before a trainer's (16 timelines, GB_TRANS_*). A trainer's level comes from
its data (MP_Region_TrainerData, every region's), since its party isn't made yet.

KAI's own transition runs underneath, unchanged (the battle starts when it ends, on the same frame as for a friend
without the option), and mp_gb_trans.c draws the Game Boy's over the finished picture (sdl2.c VDraw, after the other
overlays): the field as it was on the first frame, a Game Boy cell 12 x 8.9 of our pixels. Fitted to KAI's time per
transition (sKaiTransFrames, measured with MOEMON_ANIMLEN: "transition length: ID FRAMES"): a longer timeline spread
over it, a shorter one resting on its last frame (black). `mp gbtrans N` forces timeline N (255: the battle's own),
`mp transition N` starts KAI's N on the field. Scenario gb_transitions.

### GB OPTIONS stage 4: COLORS

GB OPTIONS > COLORS (bits 4-6 of the style's gbOptions, MP_GB_PAL_SHIFT): RED 0 DMG (the default: the first Game
Boy's four greens), 1 POCKET (its greys), 2 LIGHT (its backlight), 3 COLOR (Red on a Game Boy Color: its boot ROM's
palettes for Red, the background red and sprites green; a battle's POKeMON in the background's, since Red draws them
on the background), 4 GBA (COLOR on a GBA's screen), 5 KAI; CRYSTAL 0 COLOR (the default), 1 GBA, 2 KAI.
src/mp/mp_gbpal.c, from sdl2.c VDraw: MP_GbPal_PreDraw puts every 16-colour palette in palette RAM (16 BG + 64 OBJ)
into four shades just before DrawFrame and MP_GbPal_PostDraw puts RAM back. Shades come from the palette as loaded
(gPlttBufferUnfaded), so a fade steps through the shades as a Game Boy's BGP did (Faded); brightness counts a strong
colour darker (GbLum: an HP bar's fill or a fire's orange in the dark shades, as Game Boy art drew them). CRYSTAL:
each palette's four colours by k-means over its colours, weighted by the pixels the background shows of each
(UsedPalettes scans the text BGs' visible tiles; colour 0 is see-through and not counted), each drawn in the palette's
own colour nearest its group's middle; at most eight background and eight sprite palettes on screen (KeepEight merges
the one whose tiles would change least, weighted by how much of the screen it covers); a battle's POKeMON 1-251 in
Crystal's own colours for it, normal or shiny (src/mp/mp_gbpal_data.h from tools/moemon_legacy/gbpal_species.py,
pret/pokecrystal's front.png middle entries and shiny.pal). MP_GbPal_Composite then handles what palette RAM didn't
draw (full-colour pictures, UI STYLE's windows, overlays): mono and RED's COLOR by a 32K-colour table (a colour within
a step of a mode colour, as the renderer's blends leave them, snaps to it, the rest by GbLum), CRYSTAL each to the nearest
colour palette RAM gave that frame, pixel by pixel (Nearest; never cell by cell: four colours to an 8x8 cell drew
blocks round sprites, tints and effects, the user 2026-11-18: never again). The frame's top bit is kept on every pixel (screenshots read it as alpha). Over DISPLAY >
COLOR but not its filters: display.c gMpGbDisplayColor (-1 as chosen, 0 DEFAULT, 1 the GBA profile for GBA), and the
COLOR row reads "GB OPTIONS". MOEMON_GBPAL_TRACE=1 logs CRYSTAL's palettes and merges every 120 frames. Scenario
gb_colors (its check.py: DMG / POCKET / COLOR shots hold only their colours, KAI untouched, CRYSTAL's cells).

CRYSTAL's COLORS under a light drawn into the layers (Platinum's time of day in the field, battle weather's tints:
gMpScenePixel; WHITE BG's light in CRYSTAL's battles: mp_uistyle.c TintBattleScene): mp_gbpal.c Allow takes each palette
RAM colour as that light leaves it too, and GB OPTIONS > MOVES' own Crystal colours (MP_GbPal_AllowColor), so they're
kept as they are. The title screen and the intro before it are never recoloured (title_screen.c MP_TitleScreenShown,
intro.c MP_IntroShown).
RED's modes (DMG, POCKET, LIGHT, COLOR, GBA), readable at every hour (the user, 2026-11-18): UI STYLE RED draws no time of
day (mp_daytint.c Wanted: Red had none), and in a battle the background layer's palettes (BG3 only: sBgsOf) and the
backdrop take the lightest shade, a full-colour background picture too (LightPicLine wraps gMpBgPictureLine
between PreDraw and PostDraw): Red's own battle background, the colour of its text box. With COLORS on (RED or CRYSTAL)
a battle's background is always the game's own, as WHITE BG ON draws it, CRYSTAL's white in its time of day's light
(mp_battlepic.c PlainBackground / MP_BattlePic_SceneTint check MP_GbPal_Active).

### GB OPTIONS stage 5: MOVES

GB OPTIONS > MOVES (MP_GB_KAI_MOVES, bit 0x80, unset by default): every move animated and heard as Red or Crystal show
it. tools/moemon_legacy/move_bake.py builds both games from their pret disassemblies (`make blue_debug` in pokered:
Blue's animations and sounds are Red's; `make crystal` in pokecrystal; rgbds 1.0.4, no ROM) and runs them in PyBoy,
the image patched in memory only:
- Red: the title screen jumps to the debug build's DebugMenu, A picks FIGHT (TestBattle). JoypadLowSensitivity (the
  battle menu polls it) first calls a routine in bank 0's free space ($3FBA): with a WRAM flag at 1 it plays
  MoveAnimation (wAnimationID, hWhoseTurn, wAnimationType 0: no after-hit shake / blink, KAI has its own) through
  Bankswitch, at 3 PlaySound, then sets the flag to 2.
- Crystal: the title screen jumps to $3FB5, which selects WRAM bank 1 and FarCalls StartBattle (a hook on
  _TitleScreen writes a CYNDAQUIL into the party and a wild CHIKORITA); JoyTextDelay calls the routine: 1 plays
  PlayBattleAnim (wFXAnimID, hBattleTurn), 3 PlaySFX.
From the battle menu's saved state every move (Red 1-165, Crystal 1-251) is played from each side and every frame
recorded: the sprites (tiles collected once), BGP / OBP0 / OBP1 and Crystal's CGB palettes (wBGPals2 / wOBPals2), SCX
/ SCY on every line and the window's place (Red draws the battle on the window: its moves are the shakes), and each
picture as it was, gone, or a map of 8x8 cells (each one of the picture's own 49 tiles moved, or a tile of the move's
own such as SUBSTITUTE's doll or MINIMIZE's dot), and the sounds started (Red PlaySound with wFrequencyModifier /
wTempoModifier, Crystal PlayStereoSFX; cries left out: KAI's animation still plays the POKeMON's own). Each sound
is then played alone in the emulator (Red: music stopped with id $FF; Crystal: its music channels switched off) and
its audio kept. tools/moemon_legacy/move_pack.py packs it all into graphics/moemon/legacy/gbmoves.bin (layout at the
top of the tool; frames that repeat are one byte; sounds 4-bit IMA ADPCM at 21024 Hz; Crystal's palettes as BGPs for
the background, palette 7, and each picture, palettes 0 / 1), built in by src/mp/mp_gb_moves_data.c's .incbin.

src/mp/mp_gb_moves.c: battle_anim.c LaunchBattleAnimation tells it a move's animation starts (MP_GbMoves_Begin) and
when any ends (MP_GbMoves_End). KAI's animation runs on unseen; its sound effects play at no volume (sound.c
MpGbMovesSilence, so one waiting for its sounds takes its usual time). The Game Boy's timeline is fitted to KAI's
script's steps (gMpAnimSteps, counted in battle_anim.c's step functions, so ANIM SPEED and turbo change nothing)
against the steps KAI's takes for that move and side (src/mp/mp_gb_moves_kailen.h, from `mp animall` with
MOEMON_ANIM_FRAMES): a longer timeline spread over them, a shorter one at its own pace and resting on its last frame.
The picture: the frame before the move (sStill) with the backdrop drawn once without sprites (sdl2.c renders the
first frame twice: sPlate, then sRaw; a battler's pixels are where they differ and no overlay has drawn since), the
two battlers erased, moved or cut cell by cell (64/7 pixels a cell) as the timeline says, each in its picture's BGP,
the rest in BGP's, each line shifted, and the Game Boy's sprites over it. Sprites that touch are one object (a
flame, a bolt, a ball built of 8x8 tiles: DrawSprites joins them each frame): its centre is mapped and its tiles keep
their 8-pixel spacing, as the GENESIS / EPOCH BALLS' throws do; mapping each tile alone cut them apart (Thunderbolt,
Ember, every move's graphics). A point is mapped from the picture it's nearer (MapPoint: its place from the user's
picture near the user, from the target's near the target, by that picture's size over the Game Boy's, and blended
between as far along as it is on the Game Boy), so what sits on a POKeMON sits on it here. Each picture's centre is
its sprite's as the move starts (KAI's shakes don't move the boxes; a UI STYLE's layout counts). Doubles and Triples
aim at KAI's own target. A sprite behind the background (OAM bit 7) hides behind what's drawn over the backdrop (the
POKeMON, the boxes), as the Game Boy's colours 1-3. Sprite colours: Red's in GB OPTIONS > COLORS' shades (MP_GbPal_ObjShade), Crystal's in its
own CGB palettes. Moves past the game's own: MP_GbMoves_StandIn (by the name's words: PUNCH, KICK, FANG, BEAM...,
else by type and power, status moves by type; Moemon Maker moves by their base). Sounds: mp_legacy_sound.c's move
voice (one at a time, as the Game Boy's channels). MOEMON_GBMOVES_TRACE=1 logs each frame. Scenario gb_moves.

### RED / CRYSTAL letters the Game Boy fonts lack (2026-11-18)
Every code of KAI's charset now has a letter in the RED / CRYSTAL fonts (tools/ui_styles/gbstyle.py glyph(), gb_build.py
fonts()): accented letters are the font's own letter with a small accent laid over it (a capital moved down a row), ▲ is
the font's ▼ turned over, ¿ ¡ the ? and ! turned round, < “ ” · $ ß œ º ª drawn in the font's thin strokes, <PK><MN> the
games' own tiles ($E1 / $E2), the level mark the battle font's, POKéBLOCK's five codes its letters. The arrows sit at the
game's UP_ARROW / RIGHT_ARROW codes, and the d-pad's icons ({UPDOWN}, {LEFTRIGHT}, {DPAD_UP}...) are written with them
in every style (mp_uistyle.c KeypadWord). Only kana are left as ?. FIRERED's builder pictures draw any code by FireRed's
own font (fr.py code()).

### The POKé BALL page in RED / CRYSTAL / FIRERED (1.204.4)
Approved mock-up: docs/ui_styles/mockups/pokeball_page_gb_fr.png. The page is built on each style's INFO page (gb_build.py
summary "the POKé BALL", fr_build.py summary + ball_page_ground) instead of Kai's lines in a plain box. mp_uistyle.c
SummaryScreen hands the page's words over as fields, sorted by where pokemon_summary_screen.c MpBall_Draw prints them:
F_BALL (y 1), F_BALLSUB (y 17), F_BALLCOLOR / F_BALLDECOR (x 52 at y 41 / 81), F_BALLHELP0/1 (the help lines), F_BALLFX
(MP_Summary_BallState's effect name), and flags SB_IDLE (A / SELECT prompts), SB_EDIT (choosing a ball), SB_ASK (use a
ball?), none (a note, or can't change it), SB_NOCOLOR / SB_NODECOR ("Not for this ball": FIRERED shows ---). These reuse
SKILLS-only bits (SM_EV / SM_IV / SM_CLEAREV, the nature bits), cleared on page 4. The ball sprite goes to the spec's
ICON 4. RED: BALL / COLOR / DECOR in the window, EFFECT and the buttons in the line box, the ball where RENAME is; CRYSTAL:
the ball and EFFECT in the left column, the words and buttons on the right; both put KAI's question and notes in a message
box over the foot. FIRERED: tags BALL / - / COLOR / DECOR / EFFECT / -, the memo BALL MEMO with the buttons as FireRed's
keypad icons. PLATINUM / BLACK keep Kai's lines (OP_LIST "sum.4.row"). A button written as letters ({A}OK) gets a space
before a word that follows it (mp_uistyle.c KeyGap). Scenario ui_style_ballpage.

### The Double / Triple Battle party in every UI STYLE (2026-11-18)
Approved mock-up: docs/ui_styles/mockups/party_double_triple.png. A style's pack may hold the party's Double / Triple
Battle screens beside its single one: "party2" / "party3" (the ground: message, CANCEL), "party2.N" / "party3.N" (the
slots), "party2.over" / "party3.over" (drawn over the slots: PLATINUM's / BLACK's rule); any missing falls back to the
single screen's "party" / "party.N" (mp_uistyle.c PartySpec). RED / CRYSTAL: those in battle in a framed box on the left
drawn as the status screens draw one, the rest on the right (gb_build.py party); FIRERED: FRLG's own Double layout
(party_menu.h sDoublePartyMenuWindowTemplate), the Triple's three main slots three rows shorter and three columns wider,
its wide slots two columns narrower (fr_build.py slot_spec kinds main / wide / compact / narrow); PLATINUM / BLACK: the
Double's two along the top under a rule, the Triple's three down the left column (pt_build.py / bw_build.py party).
Moving: a style with its own layout moves as it's laid out (MP_UiStyle_NavMove with PartyColumns: across to the
nearest row of the other column, up / down within a column or to CANCEL); FIRERED's (no NavPlace) takes KAI's own
Double / Triple moves (party_menu.c UpdateCurrentPartySelection, MP_UiStyle_PartyOwnLayout). A solo Triple Battle
(UNOVA's) now opens PARTY_LAYOUT_TRIPLE too, not the Double's (GetPartyLayoutFromBattleType), its slots never in the
co-op partner's colour. Scenario ui_style_party_layouts.
A co-op Double Battle's party (PARTY_LAYOUT_MULTI: yours and your partner's in battle in slots 0 and 1, as a Double's)
takes the style's Double screen too (mp_uistyle.c PartyDouble; it fell back to the single screen, the user
2026-11-19); a co-op Triple's is PARTY_LAYOUT_TRIPLE already. The layout drawn is logged ("party: style layout ...").
Scenario ui_style_party_coop.
Whose each slot is (MpPartyState.owner: 0 the player's, 1 / 2 a partner's, as PartyBoxPal_ParnterOrDisqualifiedInArena)
reaches the styles as P_ALLY and P_TEAMTOP (the first of another player's in its column; mp_uistyle.c PartyScreen; the
user, 2026-11-19): FIRERED draws a partner's slots in FireRed's own partner colours (sPartyBoxMultiPalIds1 / 2, chosen
sPartyBoxCurrSelectionMultiPalIds: fr_build.py party, "fr.slot.KIND.ally"), as KAI does in its own; RED / CRYSTAL
draw a 1-pixel rule in the ink's light shade across the column where another player's begin (gb_build.py
"party2.teamrule" / "party3.teamrule"). Solo battles have no partners: nothing changes there.

### A Game Boy catch's jingle and its kept ball (1.204.6)
"Gotcha!"'s {WAIT_SE} also waits for a Game Boy sound (text.c RENDER_STATE_WAIT_SE: MP_LegacySfx_Playing; its voices
advance in m4aSoundVSync each frame, so it never waits on the audio device), so MUS_CAUGHT starts after the RED / CRYSTAL
/ GENESIS / EPOCH catch jingle. The caught ball a legacy throw keeps on the field (mp_legacy_anim.c sAnim.kept) goes once
the screen has faded for the POKéDEX page (Cmd_displaydexinfo), at the nickname question (Cmd_trygivecaughtmonnick) and
whenever the battle has an outcome (MP_LegacyAnim_Composite): the dex page, naming screen and fade-out are drawn while
BattleMainCB2 still runs.

## The POKéMON card game in every region (the regional sets, 2026-11-18)
Everything is in docs/TCG_REGIONS.md (the plan, the user's four decisions, where each part lives). In short: the nine
regional sets (Gym Heroes / Challenge for KANTO, Neo Genesis to Destiny for JOHTO, Expedition / Aquapolis / Skyridge
for HOENN, SINNOH and UNOVA) and the era's Black Star promos are in the catalogue (ids past 442, tools/tcg/regions/), but
a card plays only once every attack, power and rule on it does (decision 2: all 1,227 since 1.206.0, the last ten
held attacks, borrowed Trainers, Shapeshift and Lt. Surge's Secret Plan: TCG_REGIONS.md "The last ten"). One ruleset, extended: Stadiums, Tools, Supporters, Technical Machines, Darkness / Metal,
Baby, Shining, Pokémon-ex, Poké-Powers / Bodies, choices in the middle of an effect (phase TCG_CHOICE). Aquapolis /
Skyridge have their own e-Card face and cut (tcg_gfx.c EcardFace / AquaArt). Per region: boosters at the CARD CLUB
counters (Tcg_PackSoldIn), 67 special trainers with their own decks and promos (tools/tcg/regions/specials.py), the
sets' 20 real theme decks brought by the region's card players and sold at its counters for 250 CP
(tools/tcg/regions/theme_decks.py), and the CARD CLUB's courier (src/mp/mp_cardcourier.c) bringing the promos a save
was owed for the JOHTO / KANTO / SINNOH trainers it beat before they had their own. Tests: tools/tcg/test_regions.c,
test_special.c; scenarios cards_theme_kanto, cards_courier, cards_variety.

## The card GEN switch (1.206.0)
OPTIONS > GAME > POKeMON CARD GEN and MAGIC GEN, and HOST A GAME > GAME RULES (the host's online: MPR_RULES bytes
23-24, MP_PROTOCOL_VERSION 87): ALL, or the sets up to a step (POKeMON: the Game Boy games' sets, then each regional
set; MAGIC: by its sets' release). Card players only bring decks inside it (tcg_field.c Tcg_FitOpponent,
Tcg_DeckInGen; mtg_club.c), challenge screens list only those. Everything in docs/TCG_REGIONS.md step 7; scenario
cards_gen.

## CHATTER as it was in Platinum (after 1.207.0)

The user (2026-11-19): "allow Chatot's Chatter move to function as it originally did. In the settings, the user will
select or define a Microphone device that's polled from all the user's input methods. Chatter will function as it did
in Platinum, playing back exactly the sound that was recorded, and all players can hear what it sounds like online."
Everything is from pret/pokeplatinum (chatot_cry.c, sound_chatot.c, scrcmd_sound.c, battle_script.c
BtlCmd_CheckChatterActivation, res/field/scripts/scripts_record_chatot_cry.s, res/text/record_chatot_cry.json,
res/moves/chatter/anim.s).

- The microphone (src/platform/mic.c, include/mic.h): SDL's recording devices, open only while the game listens.
  OPTIONS > CONTROLS > MICROPHONE: DEFAULT (the PC's own) or a device by name, LEFT / RIGHT going round them; A listens
  to every device at once and takes the first spoken into (a peak of 3000 / 32768; 15 seconds, B stops), as A on
  CONTROLLER takes the pad a button is pressed on (option_menu.c OPT_MICROPHONE; ini `microphone =`, empty = DEFAULT;
  a name over 20 letters shows in full on the hint line). A recording hears 8000 samples a second and waits up to 5
  seconds for the voice (the first 10 ms at least 300 loud, -41 dBFS, and four times the quietest 10 ms before it, or
  1200 loud from the start; loudness around each window's own middle), then keeps the second from 100 ms before it:
  2000 signed 8-bit samples at 2000 Hz, Platinum's MIC sampling (CHATOT_CRY_SAMPLING_RATE). No voice in 5 seconds:
  "failed to learn a new saying" and "try again?" (the old saying kept). A device that sends nothing for 3 seconds
  ends it the same way.
- The sound (2026-11-29; the user: "HEAVILY distorted, not pitched up, and extremely low quality"): the DS's
  microphone was close and loud, a PC's is quiet, and Platinum's 4-bit saying kept nothing of a normal voice (peaks at
  -24 dBFS left every sample silent, step 8; even -6 dBFS reached 5 of the 16 steps, the voice 5 dB above its
  distortion). Mic_TakeRecording now takes out the line's offset, filters below 900 Hz (31-tap Blackman windowed sinc;
  four averaged let 1-4 kHz fold down into the voice), keeps every fourth, and brings the loud part (99.5th of 100 by
  loudness) to 112 of 127 (at most 64 times), rounded, the last 20 ms faded; mp_chatter.c Store rounds to the nearest
  4-bit step (Platinum's / 16 made -15..15 silence), and the playback is an 8-tap windowed sinc (256 phases) instead
  of a straight line between samples (which buzzed with copies of the steps above 1 kHz). The format, the save, the
  blob and byte 15's rule are Platinum's as before; the speed is still Platinum's 1 to 1.25. Measured on a flite voice
  at -24 dBFS: 15 of 16 steps, about 12 dB above its distortion (scenario chatter_quiet,
  tools/test/check_chatter_quiet.py: the voice starting 1.44 s after A, over the room's hiss).
- The saying (src/mp/mp_chatter.c): kept as Platinum keeps it, 1000 bytes of two 4-bit samples (ChatotCry_StoreAudio:
  sample / 16 + 8, the first in the low half), one per save in "<save>.chatter" (magic CHAT, version 1, the trainer ID,
  the 1000 bytes; written through AwFile; another player's save at the same path isn't read).
- Recording: CHATTER in a CHATOT's party menu (party_menu.c FIELD_MOVE_CHATTER, SetUpFieldMove_Chatter), always usable;
  Platinum's script and words (data/scripts/chatter.inc EventScript_RecordChatotCry): CHATOT's picture, "It will
  forget the saying it now knows. Is that OK?" when it has one, "Press the A or B Button, then speak into the
  microphone." (the music lowered to a third, Platinum's FadeOutBGM 42), the second heard, "CHATOT learned a new
  saying!" and its cry, or "failed to learn a new saying" / "Would you like to try again?" when no microphone opens.
  Platinum's unused "unable to concentrate" line isn't used.
- Playing: every CHATOT cry of Platinum's kinds (Sound_CanPlayChatotCry: normal, short / double, fainting, unwell; here
  also the static encounter's) is the saying when there is one (sound.c PlayCryInternal -> MP_Chatter_TryCry); HOWL,
  HYPER VOICE, ROAR and GROWL keep Chatot's own cry. Upsampled as ChatotCry_GetUpsampledAudio ((nibble - 8) * 16),
  played at 2000 Hz times 1 + a random 0-8191 / 32768 (CHATOT_CRY_SPEED_VARIANCE; its own little random numbers, never
  the game's), with the cry's volume and pan, mixed after the game's sound (music_player.c MP_Chatter_Mix); IsCryPlaying
  / StopCry / the music's ducking count it.
- Whose: outside battle the player's own (Platinum's SOUND_SYSTEM_PARAM_CHATOT_CRY); in battle the trainer's whose
  CHATOT it is (BattleSystem_GetChatotCry): ours, a co-op partner's (MP_Coop_BattlerPlayer), a versus opponent's
  (MP_Battle_PeerId), never a wild one's, an NPC trainer's or STEVEN-like partners' (Chatot's own cry). The cries name
  their battler (MP_Chatter_ForBattler: pokeball.c's send-out cries, every controller's faint cry, the wild intro in
  battle_main.c, CHATTER's animation); a cry without one takes the CHATOT out in the battle. A link battle numbers
  battlers alike in both games. The log says whose ("chatter: CHATOT's saying (ours / player N's, battler B, mode M,
  speed S)").
- Online: the saying is a blob (MP_BLOB_CHATTER 1: a byte 1, then the 1000 bytes; MP_PROTOCOL_VERSION 89), sent when
  it's recorded and on joining (mp_main.c SendLocalBlobs); the room's server keeps each player's blobs and hands them to
  whoever joins later (mp_server.c), so every game in the room plays a friend's CHATOT with the friend's saying, and the
  master's engine rolls CHATTER's chance with it.
- In battle: CHATTER confuses by the saying (battle_script_commands.c Cmd_seteffectwithchance -> MP_Chatter_Confuses):
  a CHATOT that isn't transformed against a target still standing, its saying's byte 15 below -30 level 1, 30 and up
  level 2, else (or no saying) 0; chance 0 / 10 / 30 and "random % 100 > chance" skips it, so 1%, 11%, 31% (Platinum's,
  whatever the GENERATION). Its animation is Platinum's (data/battle_anim_scripts_gen4.inc Move_CHATTER): the
  attacker's cry (SoundTask_PlayChatterCry), the attacker swaying (AnimTask_ShakeMon2 8 px, 4 times, 8 frames) and
  notes from it, then the cry waited for.
- Tests: MOEMON_MIC_WAV=file.wav stands in for a microphone ("TEST MICROPHONE", fed a frame's worth at a time); the
  scenarios' voice (tools/test/scenarios/chatter_record/voice.wav / voice.raw) gives byte 15 = 120 (level 2).
  chatter_record (the party menu, the script, the saying, asking again), chatter_battle (ours in battle, the wild one's
  own, level 2), chatter_microphone (the row, A picks, LEFT / RIGHT, the ini: tools/test/check_mic_ini.sh),
  chatter_online (a friend's saying heard and played in a versus battle), chatter_realmic (SDL's own recording path
  through its disk driver: the same saying as the stand-in). `mp chatter` (the saying), `mp chatter cry`, `mp chatter
  record` (a second from the microphone, no script).

## 1.208.1: the transition's message box, RED's DAY / NIGHT, TRIPLE TRIAD's rules by region (2026-11-19)
- UI STYLE through a battle's transition (the user: "message windows return to the original style"): the field runs as
  CB2_OverworldBasic under battle_transition.c, which InField() didn't count, so Kai's box showed for the transition's
  frames. mp_uistyle.c InTransition() (not in battle, CB2_OverworldBasic) counts as the field for the message box
  (FieldMessageShown, the hide block), and the style's box is clipped by the transition's windows like the battle's
  (BattleWindowClips). Scenario ui_style_transition (YOUNGSTER CALVIN on ROUTE 102, a burst of shots by hand).
- RED's GB OPTIONS > DAY / NIGHT (MP_GB_DAYNIGHT 1 << 8, RED only, off by default as Red had none): Kai's time of day
  back on in RED (mp_daytint.c Wanted). RED's own shades (COLORS DMG / POCKET / LIGHT / COLOR / GBA) are never mixed
  with the light (a mixed four collapsed into the darkest: the screen went black): mp_gbpal.c MP_GbPal_RedNight darkens
  by whole shades as Red's fades shift BGP: dawn / dusk (the light's darkness 56-95 of 256) the lightest shade a step
  (E4 -> E5), night (96 and up) every shade a step (F9). COLORS KAI takes the tint as any style. Scenario red_day_night.
- TRIPLE TRIAD's rules by the region the player is in (the user: "Hoenn's rules are always shown"): tt_field.c
  Tt_CurrentRegion goes by MP_Region_Current for JOHTO / KANTO / SINNOH / UNOVA (UNOVA a TRIPLE TRIAD region now:
  TT_REGION_UNOVA, OPEN / SAME / RANDOM, TRADE DIFF, SLATEPORT's pool; the .tt file and the online world rules carry
  TT_REGIONS, MP_PROTOCOL_VERSION 90), HOENN's eight by the town. The case's row and the rules screen say RULES OF the
  region (Tt_WorldName: HOENN for HOENN's eight), and the rules screen's list shows eight and scrolls to the cursor
  (JOHTO, KANTO, SINNOH were under the strip, so it opened on a row nobody could see). Scenario tt_region_rules.

## TRIPLE TRIAD: every region's own towns (after 1.208.1, 2026-11-20)
- The user: "show specifically the region you're in's towns, instead of always showing Hoenn's, and then Kanto, Johto,
  Sinnoh. Collapse Hoenn if you're in Kanto and show Kanto's specific towns". TT_REGIONS is 40: HOENN's eight, then
  eight towns each for JOHTO, KANTO, SINNOH, UNOVA (include/tt/collection.h). 8-11 (each region whole until now) are
  their first towns (NEW BARK, PALLET, TWINLEAF, NUVEMA), so an old .tt file's rules carry on there; the rest from 12.
  tt_collection.c sWorldTowns lists each region's towns in the order they're met (Tt_WorldOf / Tt_TownIndex /
  Tt_WorldTown / Tt_WorldTitle); start rules a region's first towns plain, its LEAGUE's busiest; TRADE RULEs by place
  as HOENN's (sWorldTrade).
- Which town: tt_field.c Tt_CurrentRegion by the region (MP_Region_Current), then its map section (KantoTown,
  JohtoTown, SinnohTown, UnovaTown; HOENN's RegionOfMapsec); a place of no town keeps the last town if it's the same
  region's, else the region's first.
- Players' cards: a town plays the cards of HOENN's town at the same point (tt_hands.c Tt_PoolOf = Tt_TownIndex; the
  sellers' shelves the same); a traveler's hand tries HOENN's eight.
- The rules screen (tt_ui.c RulesRows): a row per region, the open one's towns under it, the one you're in open with
  the cursor on your town (RulesOpen); A on a region's row opens it and folds the open one, A again folds it
  (RulesToggle); a region's row shows its towns' games and where the CARD QUEEN is (her star on a folded region).
- The CARD QUEEN drifts among the towns of the region the player is in (QueenDrift); her journeys go to the towns of
  the region she's in.
- Online: the world rules carry all 40 and 64-bit change marks (tt_integration.c WORLD_MASK_BYTES 8,
  MP_PROTOCOL_VERSION 91). Scenario tt_region_rules (VERMILION in KANTO, then SINNOH's row opened).

## UI STYLE: the transition covers the style's message box as it covers Kai's (2026-11-20)
- The user: "it stays during the entire battle intro, and doesn't get covered up by it like Kai's style". Kai's
  transitions draw their pictures straight into BG0's screen in VRAM (battle_transition.c GetBg0TilesDst), over Kai's
  box; the style hid BG0 in the box's rectangle, so it hid the transition's drawing too and kept its box on top.
  mp_uistyle.c TransitionCells compares BG0's screen in VRAM with the game's tilemap buffer (what it last copied there)
  cell by cell each frame of a transition: only the cells still Kai's box are hidden (gMpUiHideBg0Cells, read by
  gba_easy_draw.c for BG0 and the sprites under it) and drawn in the style; the rest show the transition.

## YU-GI-OH! to today: the catalog, the summon-type GEN, boosters by region (after 1.209.0, in progress)
- The user (2026-11-20): "finish up work on Magic and Yugioh, incorporating all planned cards, incorporating full Gen
  settings and all Yugioh special summon Gen settings"; their answers in docs/YGO_DECISIONS.md, the steps in
  docs/YGO_HANDOFF.md "What's left (2026-11-20)".
- Catalog: tools/ygo/fetch_db.py (cardinfo.json), cardsets.json from YGOPRODeck's cardsets.php into tools/ygo/metadata/,
  then build_catalog.py and gen_catalog.py. The sets up to SD8 (2006) come from the committed catalog card for card
  (today's data lists their North American printings as "-EN" and would read differently); later sets' codes never take
  an old one (LOB's 25th anniversary edition is LOBR) and repeats get numbers (JUMP_1...), the printed code shown
  (YgoSet.code). Rarities past the seven: LATER_RARITY (Starlight / Collector's / Quarter Century second printings
  skipped). Skill Cards (Speed Duel) aren't cards of this game. Cards new to the catalog take today's TCG list.
- C: YgoFrame SYNCHRO / XYZ / LINK after TOKEN (Ygo_IsMonster / Ygo_IsExtra cover them; deck splits use Ygo_IsExtra),
  YGO_ABILITY_TUNER / PENDULUM, YgoCard.scale / markers (YGO_LINK_*), setFirst / setCount into gYgoCardSets
  (Ygo_CardInSet), era; YgoSet.date / era, YGO_SET_OTHER (never a pack); Ygo_SetIsDeck / Ygo_SetIsClassicDeck. Set
  numbers are u16 everywhere (YgoOpponent.set, the screens' lists). The .ygo file already keeps card and set counts.
- Eras (gen_catalog.py, from the first set printing each kind): SYNCHRO 2008-08-05, XYZ 2011-07-08, PENDULUM
  2014-07-10, LINK 2017-07-20. A card's era is its first printing's.
- Boosters by era, by region: 2002-2006's everywhere as before; later FUSION-era HOENN, SYNCHRO JOHTO / KANTO, XYZ
  SINNOH, PENDULUM / LINK UNOVA (Ygo_SetSoldIn; the phone and tools: every set).
- YU-GI-OH! GEN (OPTIONS > GAME, HOST A GAME > GAME RULES; 0 ALL, 1 FUSION, 2 SYNCHRO, 3 XYZ, 4 PENDULUM; LINK is
  ALL): Ygo_CardInGen / Ygo_DeckInGen; ygo_ui.c GenOk refuses a deck past it before a duel (practice, challenges,
  friends). Duelists' decks are all FUSION-era today (changing them waits on the user).
- The card's words: Rank (black stars) / Link Rating ("LINK-2", no DEF), Tuner / Pendulum and its SCALE on the INSPECT
  page; the BINDER's FUSION tab is EXTRA; SEARCH's Types include the six newer ones.
- EDOPro: tools/ygo/edo/build_pack.py merges cards.cdb with release-*.cdb and prerelease-*.cdb (not Rush) and reads
  pre-release/ scripts; dist_extras/EDOPRO_CREDITS.txt names the commits. The engine (ocgcore) is unchanged: every
  test passes with today's scripts.
- The table (the mock-up the user approved, docs/ygo/table_mockup.png, "shift the DP SP M1 BP M2 EP slightly to the
  right"): the Extra Monster Zones only when the GEN is ALL (gYgoDuelEmz: Master Rule 5 whole, DUEL_EMZONE and
  DUEL_FSX_MMZONE; FUSION to PENDULUM keep five zones a side as those eras had), kept in the duel (YgoEdoDuel.emz,
  YgoState.emz) so copies and rewinds rebuild alike; the game sets it from MP_YgoGen() every frame (ygo_ui.c
  YgoUi_Step) and as a friend's message arrives (ygo_integration.c), so both games of an online duel agree.
  YgoPlayer.monsters[7] (5-6: the Extra Monster Zones, the engine's player 0's left and right) and materials[7] (the
  Xyz Materials under each). The board: EmzRect in the middle band over the 2nd and 4th columns (their left one is
  this screen's right), faint frames behind the band's words while empty; the card's words stop left of an occupied
  left one, the hint goes short while the right one holds a monster; the phases start at x 160 (13 apart). Pendulum
  Scales as blue / red badges on the outer Spell & Trap Zones (a green line under them where a duel can have them),
  the materials' count in a gold badge, Link Arrows round a Link Monster (lit where it points, turned for the other
  side). The zone question offers the Extra Monster Zones (the bridge's MSG_SELECT_PLACE reads Monster Zones 0-6).
  `mp ygo extra ID...` sets the active deck's Extra Deck (tests); scenario ygo_new_summons (an Xyz, a Link Summon and
  the Scales, played by the AI).
- Art: every card's printed picture (tools/ygo/fetch_art.py --from 2312, build_printed.py; a Pendulum card's
  illustration window ART_PENDULUM). printed.bin is kept as three parts under GitHub's 100 MB a file
  (graphics/ygo/printed.0.bin .. 2.bin, 95 MB each at most), joined by the assembler's .incbin one after another
  (src/ygo/ygo_art_data.c) into the same bytes; build_printed.py reads and writes the parts, android/build_assets.py
  joins them. The labels FUSION DECK / EXTRA DECK follow the GEN (FUSION: the era's word).

## MAGIC: Shadow, Flanking, Rampage, Fading (2026-11-20)
- The user: "finish up work on Magic ... incorporating all planned cards" (the whole Premodern pool). This batch:
  Shadow (MTG_KW_SHADOW: Mtg_CanBlock refuses a block when exactly one of the two has shadow), Flanking
  (MTG_KW_FLANKING) and Rampage N (MtgCardDef.rampage) applied in mtg_game.c BlocksDeclared (-1/-1 to each blocker
  without flanking; +N/+N per blocker past the first), Fading N (MtgCardDef.fading: enters with N FADE counters through
  etbKind / etbNum; StartStep's upkeep takes one off or sacrifices it). Those "triggers" resolve at once, not on the
  stack. Keyword words on the card: MtgGfx_KeywordLine's SHADOW / FLANKING. Playable: 2793 -> 2850 (docs/MTG_SCOPE.md).
  Tests: tools/mtg/test_rules.c TestShadow (shadow, flanking, fading). What comes next: docs/MTG_HANDOFF.md.

## MAGIC: choices as something resolves or enters (2026-11-21)
- "Choose a creature type / a color / an opponent / a number", "choose one of these" and "as CARDNAME enters, choose
  ...": the query MTG_Q_CHOOSE's MTG_CHOICE_OPTION (MtgQuery.optKind, optCount, opts: MTG_OPT_TYPE / COLOR / PLAYER /
  NUMBER / MODE; the answer's card is an index into opts, 16 bits now). Forge keeps a choice on the card that made it,
  and so does this: MtgObj chosenType (a subtype index + 1: Mtg_SubtypeName, the pool's subtypes with their kinds,
  MTG_SUBK_CREATURE / LAND / BASIC), chosenColors, chosenPlayer, chosenNumber; cleared as it enters the battlefield;
  an Effect takes its source's as it begins (MtgEffect, read through mtg_valid.c Holder while gMtgEffCtx is set).
  Read by the Valid properties ChosenType / ChosenColor / ChosenCtrl / Player.Chosen, Defined$ ChosenPlayer and
  Count$ChosenNumber. GenericChoice's modes are chains of their own (mtg_script.c), the one chosen run next as a
  coin's branch (MtgDuel.resMode, ContinueResolve).
- K:ETBReplacement:Other:SVAR[:Mandatory|:Optional]: the SVar parsed as an ability of its own (MtgCardDef.etbRepl;
  no targets), queued by Mtg_MoveTo as the card lands (MtgDuel.etbQueue) and resolved by mtg_game.c RunEtb first thing
  in Run, before the step, state-based actions and triggers (so ENGINEERED PLAGUE's choice is made before its -1/-1
  kills anything, and before its own enters triggers go on the stack). Optional: asked as a "you may".
- The table: a list menu over the board (mtg_board.c MODE_OPTION, OptionMenu: 8 rows, UP / DOWN, LEFT / RIGHT a page,
  arrows where there's more), the asking card big at the left, the prompt saying what to choose (a mode's own words,
  the highlighted one's in full). Creature types in the game come first, then the rest, each part A to Z.
- The AI (mtg_ai.c ChooseOption): types and colors counted where Forge's AILogic says (the opponent's cards, its own,
  its graveyard), the opponent as the player, the least or most of a number by AILogic, a mode by a look-ahead on a copy.
- Also: CharacteristicDefining statics on cards with a printed P/T (LOST ORDER OF JARKELD) and EffectZone$ Battlefield.
  Playable: 2870 -> 2907. Tests: tools/mtg/test_rules.c TestChoices; scenario mtg_choices (shots ch_type, ch_mode2).

## MAGIC: Echo, Cumulative upkeep, Kicker, Buyback, Flashback (2026-11-21)
- **The user (2026-11-21): no pushes or releases of MAGIC work until every card plays; then one push, one update.**
  These batches are local commits until then.
- Echo and Cumulative upkeep are made into upkeep triggers as the card loads (mtg_script.c, after the SVars: SVars
  MtgEchoPay / MtgCuPut / MtgCuSac and T: lines, as Forge's CardFactoryUtil writes them): "sacrifice it unless you pay"
  through the UnlessCost$ machinery. Echo's "if it came under your control since your last upkeep" is MtgObj.echoDue
  (1 on entering or a GainControl, 2 during that controller's upkeep, 0 after; Valid cameUnderControlSinceLastUpkeep).
  Cumulative upkeep: an AGE counter, then its cost once per counter (MtgAbility.unlessScale from UnlessScale$ AGE;
  mana and life costs; the table's prompt says the scaled amount).
- Kicker / Buyback / Flashback: their costs in gMtgAltCosts (Mtg_AddExtraCost), MtgCardDef kicker[2] / buyback /
  flashback. Casts are MtgAction.alt MTG_ALT_KICK1 / KICK2 / KICK12 / BUYBACK / FLASHBACK beside the plain one
  (mtg_game.c AddExtraCasts, AddFlashback from the graveyard; CastMana adds their mana, HasOther their other parts,
  paid through costAltIdx / CostNow). MtgObj.kicked (kept onto the battlefield: Valid kicked / kicked 1 / kicked 2,
  Condition$ Kicked, Count$Kicked.A.B, etbCounter's CheckSVar$) and castMode (Buyback: back to the hand as it
  resolves; Flashback: exiled whenever it leaves the stack, Mtg_MoveTo). Also ETBReplacement's fourth part (a
  condition: Anavolver's "Card.Self+kicked 1") and two per card, Condition$ Threshold.
- The table: the card's menu shows CAST, KICKED (+R), BUYBACK (+3)...; the graveyard viewer's A casts a card with
  flashback ({A} FLASHBACK in its hints). The AI kicks when what it pays besides costs little.
- Playable: 2907 -> 2961 -> 3060. Tests: test_rules.c TestUpkeepCosts, TestKickerFlashback; scenario mtg_flashback.

## MAGIC: Morph (2026-11-21)
- A face-down permanent (or spell) takes the definition MTG_FACE_DOWN (mtg_script.c Mtg_Card: a nameless colorless 2/2
  creature with no abilities) and keeps its real card in MtgObj.faceDownOf (+ 1), so every rule reads it as that 2/2
  with no special cases. Cast face down for {3} (MtgAction.alt MTG_ALT_MORPH, sorcery timing); turned face up any time
  its controller has priority for its morph cost (MtgCardDef.morph in gMtgAltCosts; the special action MTG_ACT_TURN_UP,
  no stack: MTG_EV_TURNED_UP, then the TurnFaceUp trigger mode); revealed whenever it leaves the battlefield or stack
  (Mtg_MoveTo, after the leave triggers looked at it face down).
- The table draws its back (MtgGfx_CardTexture), names it "Face-down <card>" to its controller only, and never shows
  the face while the view trails the rules (StartEvent syncs a face-down card first). Menus: CAST FACE DOWN (3), TURN
  FACE UP (cost). The AI casts face down when nothing better, turns up for the bigger card or its trigger.
- Playable: 3060 -> 3129. Tests: test_rules.c TestMorph; scenario mtg_morph.

## MAGIC: more costs, triggers' own costs, mana abilities that do more (2026-11-21)
- Costs: Discard<1/Hand> (the whole hand), Mill<n>, ExileFromTop<n/Card>, SubCounter<All/KIND>, tapXType up to 7,
  "A;B" alternatives in a cost's type (KeepSpec makes them Valid's ','). Mana abilities refuse costs paying can't make.
- A trigger whose Execute$ is an AB$ with a Cost$ ("you may pay {1}. If you do ..."): MtgAbility.optCost, asked as it
  resolves (Mtg_ResolveStep: MTG_CHOICE_PAY; its tap / sacrifice / picks paid, Mtg_PayOptCost with costAlt 4); not
  paid, MtgDuel.resSkip ends the chain. Its OptionalDecider$ is the payment itself.
- R: Moved ... Destination$ Battlefield | ValidCard$ Card.Self[+...] | ReplaceWith$: the same as ETBReplacement
  (mtg_static.c EtbRepl), its ValidCard$ the condition (Duskwalker's +kicked).
- Mana abilities with SubCounter<n/...> costs (paid as auto-pay taps them) and SubAbility$ chains (Draw, a counter,
  sacrifice when empty, "doesn't untap", delayed triggers: MtgAbility.manaFx) queued in MtgDuel.fxQueue and resolved
  first thing in Run (mtg_game.c RunManaFx / ResolveNow, shared with RunEtb). Mana abilities paying can't use
  ({1}, {T}, sacrifice: the Eggs, Chromatic Sphere) are actions of their own resolving at once (ManaByHand,
  ResolveManaNow), "any color" asked (MTG_OPT_COLOR). Floating mana shows by each life plate.
- ChangeZone with no Defined$ from the battlefield: the card itself (Forge's default: "return CARDNAME to its owner's hand").
- Playable: 3129 -> 3234. Tests: test_rules.c TestTriggerCosts, TestManaFx.

## MAGIC: TapAll, any player's abilities, protection this turn, permanent pumps, counted amounts (2026-11-21)
- TapAll / UntapAll (every ValidCards$ permanent). Defined$ Player.Opponent / Player.Other (two players: the other).
- Pump's Duration$ Permanent: MtgObj permPower / permToughness / permKeywords, for as long as it stays (the Chimeras).
- Activator$ Player: MtgAbility.anyPlayer, offered to the other player too (they pay, and control it on the stack:
  the Flailing creatures, Aether Storm); Activator$ You.NonActive: actNotMyTurn (Ghost Town).
- ProtectionEffect (MTG_API_PROTECTION): Gains$ colors, ChosenColor, or Choice of AnyColor (MTG_OPT_COLOR; the AI
  picks the opponent's most common color) into MtgObj.tempProtection until end of turn (Mother of Runes).
- Amounts: TriggeredCard$CardPower / CardToughness, Sacrificed$CardToughness (MtgStackEntry.sacToughness), Count$Valid
  modifiers /Twice /LimitMax.N /NMinus.N; Valid named<Name>, TargetedPlayerCtrl / TargetedPlayerOwn (the resolving
  ability's target player), blockingTriggeredAttacker.
- ChangeZone DefinedPlayer$: each of them chooses from their own cards (Exhume, Curfew, Show and Tell).
- Playable: 3234 -> 3350. Tests: test_rules.c TestTapAllPerm (Deluge, Tin-Wing Chimera, Mother of Runes, Kindle, Exhume,
  Flailing Ogre).

## MAGIC: Debuff, chosen colors in Animate, Threshold amounts, X-valued targets, named tokens (2026-11-21)
- DebuffEffect (MTG_API_DEBUFF): MtgObj loseKeywords until end of turn / permLoseKeywords (Duration$ Permanent),
  taken off in Mtg_Keywords. Animate's Colors$ ChosenColor (its source's choice). Count$Threshold.A.B.
- Valid StrictlyOther, cmcLEX / cmcLTX / cmcGEX / cmcGTX / cmcEQX against X (gMtgValidX while a cast's targets are
  checked, else the resolving one's). A target spec comparing with X (Spell Blast, Detonate) offers each candidate with
  X its own mana value, if affordable (mtg_game.c ValidAt); TargetStillLegal checks against the X paid.
- Forge's tokens named for their card (butterfly, wood, wasp, kelp, carnivore, tombspawn) as their colors_P_T_type
  words (Mtg_TokenDef).
- Playable: 3350 -> 3407. Tests: test_rules.c TestTapAllPerm (Spell Blast, Canopy Claws).
- X chosen (2026-11-21): an action with an X its targets don't set (MtgAction.xFixed: X targets, cmcEQX) asks
  "choose X" first, 0 up to the most it can pay (query CHOOSE OPTION NUMBER with forCost 8, MtgDuel.pendAct; then
  DoAction). The table's list starts on the most; the AI takes the most, as before.
- X costs (2026-11-21): PayLife<X>, Discard<X/...>, Sac<X/...>, SubCounter<X/...>, ExileFromGrave<X/...>
  (MtgCost.xPart): the X offered is at most what that part can pay (Mtg_CostMaxX: the life, the cards, the
  permanents, the counters), paid with the X chosen (PayCost's sCostX). Mana abilities with one (the storage lands)
  are activated on their own (ManaByHand), X asked. Playable: 3407 -> 3424.

## MAGIC: attack taxes, "can't attack you", protection from the chosen color, Menace (2026-11-21)
- CantAttackUnless with a mana Cost$ (a number or a counted SVar): MTG_STATIC_ATTACK_TAX, Mtg_AttackTax per attacker;
  the declared attackers' taxes are paid together, the last chosen dropped while it can't all be paid (mtg_game.c
  ATTACKERS); the table's attack prompt says "pay N". Target$ You: only for attacks on its controller (MtgStatic.taxYou;
  CantAttack's too: Teferi's Moat, Form of the Dragon).
- AddKeyword$ Protection:Card.ChosenColor: protection from its source's chosen color (MtgStatic.protChosen; an Aura's own
  color doesn't push it off: Mtg_AuraOwnProtection).
- Menace (MTG_KW_MENACE): a lone blocker of a menace attacker doesn't block (BLOCKERS answer).
- Playable: 3424 -> 3444. Tests: test_rules.c TestTapAllPerm (Propaganda, Form of the Dragon, Viashino Runner, Voice of All).

## MAGIC: Effects' own triggers, SacrificeAll (2026-11-21)
- An Effect's Triggers$ (MtgAbility.effTrigs, Mtg_ParseEffectTrigger: TriggerZones$ Command, its zones any): checked
  while the Effect lasts with its source as their card (mtg_trigger.c, gMtgEffCtx set while matching: IsRemembered,
  ChosenColor read the Effect's), the Effect's remembered objects carried onto the stack (MtgPending / MtgStackEntry
  effRem) and remembered as it resolves; Defined$ EffectSource is its source. An Effect with only triggers is made too.
- SacrificeAllEffect: every ValidCards$ permanent, or the Defined$ ones (Controller$ You: its controller's own).
- Playable: 3444 -> 3458. Test: test_rules.c (Mountain Titan).

## MAGIC: at end of turn, another's cards you choose (2026-11-21)
- AtEOT$ on Pump / Animate / Token (Sacrifice, Destroy, Exile, Hand): MtgDuel.eot* (the object as it was), done as the
  next end step begins (mtg_game.c StartStep) unless it has left or become a new object.
- ChangeZone's Chooser$ You: from the targeted (or DefinedPlayer$ Targeted) player's library, hand or graveyard, its
  controller picks (mtg_effects.c sChooser in AskPick): Head Games, Jester's Mask.
- Playable: 3458 -> 3473. Tests: test_rules.c (Balduvian Dead, Head Games).
- Valid (2026-11-21): EffectSource, DefenderCtrl, attackedThisTurn (MtgObj.attackedTurn), faceDown, power / toughness
  against X, the Spell type (a card on the stack: "Spell.Blue"). X in a property is the source card's SVar X when it's
  counted (Ensnaring Bridge's cards in hand: mtg_valid.c ValidXOf), else the paid X. Playable: 3473 -> 3493.

## MAGIC: players among several targets, divided amounts (2026-11-21)
- A spell's other targets (TargetMin$ / TargetMax$, now up to 9 or a counted SVar: MTG_TGT_SVAR) may be players for
  DealDamage / PreventDamage ("any target"): MtgStackEntry.extra holds MTG_REM_PLAYER + the player; the table lights the
  life plate (mtg_board.c CandRect / CandName), the AI weighs them below creatures.
- DividedAsYouChoose$ (DealDamage, PreventDamage, PutCounter): once the targets are picked, the caster gives each but
  the last a share (query CHOOSE OPTION NUMBER, forCost 9, candidates[0] the target; the last gets the rest): MtgStackEntry
  .divide, kept with its target if others become illegal (ResolveTop), used as the effect reaches it (mtg_effects.c
  Divided). The AI gives a creature exactly what finishes it.
- Playable: 3493 -> 3509. Tests: test_rules.c (Arc Lightning); scenario mtg_divide.

## MAGIC: ChooseCard, protection from artifacts and from kinds of card (2026-11-21)
- ChooseCard (mtg_effects.c MTG_API_CHOOSE_CARD): a chooser (Defined$, else the controller) picks Amount$ of the
  Choices$ cards on the battlefield or in a graveyard one at a time: the chosen card (Defined$ ChosenCard) or, with
  RememberChosen$, each remembered (Grave Consequences, Circle of Protection: Shadow).
- Protection masks have a bit past the colors, MTG_PROT_ARTIFACT (K:Protection from artifacts, K:Protection:Artifact,
  Gains$ Artifact); K:Protection:SPEC (creatures, Goblins, legendary creatures...) is MtgCardDef.protSpec (text protText).
  Every check goes through Mtg_ProtectedFrom (targeting, damage, blocking, Auras falling off). "Protection from each color".
- ProtectionAll (every ValidCards$ permanent; Gains$ TargetedCardColor: the target's colors).
- Playable: 3509 -> 3527. Tests: test_rules.c TestProtectionKinds.

## MAGIC: statics that change types and colors, protection they give (2026-11-21)
- AddType$ (card types; subtypes by index, ChosenType: its source's), RemoveLandTypes$ / RemoveCreatureTypes$, SetColor$
  (a color, Colorless, ChosenColor) on Continuous statics (MtgStatic addTypes / addSub / setColors).
- The type layer is worked out alone first (mtg_static.c TypeMods, its own guard sTypeDepth) so other statics see it
  (Darkest Hour's "all creatures" includes Living Lands' Forests); Mtg_ObjTypes, Mtg_ObjHasSubtype (every subtype test in
  mtg_valid.c), Mtg_ObjLandTypes (the basic types' mana: mtg_mana.c, Domain, landwalk) read it; colors through
  Mtg_StaticMods (the latest SetColor$, then an Animate's). A land made a basic type with RemoveLandTypes$ loses its own
  abilities and triggers (305.7: Blood Moon, Evil Presence; Mtg_ObjLostText).
- Mtg_TypeLayer: whether any such static is on the battlefield, kept while d->seq (every move, a morph turned up) holds:
  without one nothing is asked (the tests' time stays as it was).
- Statics' AddKeyword$ Protection:SPEC (creatures, Gorgons; ...:Card.CardUID_HostCardUID: not from the Aura itself),
  from artifacts, from cardColors (each creature's own colors): MtgStaticMods.protSpec / protExcept, Mtg_ProtectedFrom.
- Playable: 3527 -> 3558. Tests: test_rules.c TestTypeLayer (Blood Moon on City of Brass, Living Lands, Darkest Hour).

## MAGIC: more static modes (2026-11-21)
- AssignNoCombatDamage (Ophidian, the Laccoliths: CombatDamage skips it), CanAttackDefender (the walls that attack),
  CanAttackIfHaste (Instill Energy), CanBlockIfShadow (Heartwood Dryad: ValidBlocker$ may block ValidAttacker$ with
  shadow), and the modes about no card (MtgStatic.global: in force while present): CantPreventDamage (Flaring Pain: no
  Fog, shield, prevention static or protection prevents damage), IgnoreLandWalk (Staff of the Ages), UnspentMana
  (Upwelling: pools aren't emptied between steps).
- Playable: 3558 -> 3578. Tests: test_rules.c TestNewStaticModes.

## MAGIC: untap limits (Winter Orb, Static Orb, Smoke, Mungha Wurm) (2026-11-21)
- AddKeyword$ UntapAdjust:TYPE:N on Affected$ Player / You is its own static (MTG_STATIC_UNTAP_LIMIT; You: only its
  controller's untap step; IsPresent$ kept: the Orbs only while untapped). In the untap step (mtg_game.c StartStep), for
  each limit in force, when more of that type would untap than it lets, the player picks which (query CHOOSE PICK,
  forCost 10, "Untap" on the table; MtgObj.untapPick bits, MtgDuel.untapStage / untapLimit / untapTight); the rest of
  that type stay tapped, everything else untaps. The AI keeps its best.
- Playable: 3578 -> 3582. Tests: test_rules.c TestUntapLimits.

## MAGIC: maximum hand size, blocker limits (2026-11-21)
- SetMaxHandSize$ (N / Unlimited) and RaiseMaxHandSize$ for Affected$ You / Player / Opponent / Player.Chosen
  (MTG_STATIC_HAND_SIZE; Mtg_MaxHandSize: the latest set, then every raise): the cleanup discards to it.
- MinMaxBlocker (Min$ / Max$: MTG_STATIC_BLOCKERS, Mtg_BlockerLimits): too few blockers of one don't block (as menace),
  past the most only the first do.
- Playable: 3582 -> 3593. Tests: test_rules.c TestHandAndBlockers.

## YU-GI-OH!: the Tribute Summon's zone, the phase bands, CHECK (2026-11-21, the user's list)
- A Tribute Summon from the table answers with zone 0x40 (YgoAnswer.zone): the bridge doesn't place it by itself
  (ygo_edo.c MSG_SELECT_PLACE) and asks the zone after the Tributes; the board's cursor starts on the last Tribute's
  Monster Zone (ygo_board.c B.tribZone from its TO_GRAVE event). TCG_LINK_VERSION 20. Test: test_edo_cards.c
  "tribute summon zone".
- Turn / phase bands: a new one clears the last (they overlapped: 52 frames each, the next after 40, the new band's
  dark fill dimming the old text), and the middle line's text is never drawn under a band. Scenario ygo_phase_sweep.
- A chance to chain: the window lists the cards, CHECK, PASS (item -3). CHECK puts it away (mode M_CHECK): the cursor
  goes round the table, A / LOOK shows a card, B (CANCEL) brings the window back. "mp ygo autochain" (tests: the
  harness plays for you but leaves chances to chain to the table). Scenario ygo_chain_check.

## The player's own POKéDEX on a server: the second ball, "my MOéDEX" (2026-11-21, the user)
- A catch of a species a friend on the server already put in the shared POKéDEX, but not yet in the player's own
  ("<save>.owndex"): it goes in the own POKéDEX with "<NAME>'s data was added to my MOéDEX." and its page, as a first
  catch has (battle_script_commands.c Cmd_trysetcaughtmondexflags, gMpCatchMyDex picks the line in battle_message.c).
  Before, such a catch skipped the dex flags altogether and never reached the own POKéDEX.
- In the SHARED list while connected, a species caught for the own POKéDEX too has a second, identical ball just
  behind the first (1 right, 2 up: pokedex.c CreateCaughtBall).
- Scenario coop_mydex (BOB catches a ZIGZAGOON, then ALICE: the line, the list).

## Stat Abilities on everyone at once (2026-11-21, the user)
- INTIMIDATE in doubles / triples: each foe it lowers is kept (`mpstatgroup 4`, sMpIntimMask) instead of its own
  animation and line; after the last one (`mpstatgroup 5`) one B_ANIM_STATS_CHANGE over all of them (animArg2 0x80 |
  mask) and one line, "X's INTIMIDATE cuts the foes' ATTACK!" / "...the party's ATTACK!" per screen
  (STRINGID_MP_INTIMIDATE_ALL); one foe alone keeps the usual line. CLEAR BODY etc. still say so per foe.
- COTTON DOWN: "Everyone's SPEED was lowered!" with one animation over all it slowed; SUPERSWEET SYRUP: "X's
  SUPERSWEET SYRUP lowered its foes' EVASIVENESS!" (battle_gen59.c G59_MSG_ALL_LOWERED / FOES_LOWERED;
  STRINGID_G59_COUNT 134).
- Scenario intimidate_all (GABBY & TY's double battle, GYARADOS leads).

## A move's several targets hit at once (2026-11-21, the user)
- A damaging move for two or more Pokemon (MOVE_TARGET_BOTH / FOES_AND_ALLY) in a Double / Triple Battle: each target's
  damage is worked out in turn as before (accuracy, damage, HP data, Bide / Counter trackers), but what shows waits
  (battle_script_commands.c sMpSpread, from the move's first attackanimation: MpSpreadStart): its hit flash
  (Cmd_hitanimation), HP bar (Cmd_healthbarupdate), the HP the screens keep (Cmd_datahpupdate's SetMonData), the
  effectiveness sound, critmessage / resultmessage, the added effect (decided now, done later: Cmd_seteffectwithchance)
  and its faint (Cmd_tryfaintmon BS_TARGET). After the last target (MOVEEND_NEXT_TARGET, or `mpstatgroup 20` at the end
  of EARTHQUAKE's / EXPLOSION's own loops) BattleScript_MpSpreadFlush: the sound, every flash, every HP bar together,
  the HP data, then each one's lines ("It's super effective on X!", "A critical hit on X!": STRINGID_MP_*_ON) and
  effect, then every fainted one's cry and faint animation together (BattleScript_FaintTarget skips them: mode 29),
  each one's "fainted!" and EXP; the battle's usual faint handling (switch-ins, blackouts, the win) follows.
- One message a battler a step: the sound is played by the attacker, the flashes in their own step (sent together to
  the same battler, a co-op link lost one and the battle stopped: tri_explode).
- MP_Spread_Reset at each move (battle_util.c HandleAction_UseMove) logs "spread left unshown" if anything waited.
- What the move's per-target move-end does (a target's Ability, an item) still happens between targets, before the
  flush. Scenarios spread_at_once (SURF), spread_quake (EARTHQUAKE on three).
- (2026-11-28, the user: "not calculating damage simultaneously anymore", SURF in co-op) On a friend's screen in a
  co-op battle the hits still went one after another: behind the master, the fast link sync starts one command at a
  time (battle_controllers.c CopyReceivedLinkBuffersData), so each flash and HP bar waited for the last. Now a hit
  flash, HP bar, HP data, fainting cry or faint animation may start while the only ones running are the same command
  for other battlers (SameStepAsBusy): the flush's steps, as the master shows them. Scenario coop_spread_friend
  (check.py measures both foes' bars in both games' frames).
- (2026-11-21, the user) The second ball on the battle screen too: a wild foe's box shows both balls when the player
  has it in their own POKéDEX too (MP_OwnDexBall, mp_dexplus.c): the KAI healthbox's tile drawn twice (battle_interface.c
  MP_CaughtBallsGfx: the front ball 1 down, the back one 1 right, in the same 8x8 tile), the Triple Battle cards
  (MP_CaughtBallGfxFor), and every UI STYLE's own caught ball drawn again just behind it (mp_uistyle.c DrawSpec while
  sOwnBallBox: 1 right 1 up; RED / CRYSTAL's solid ones 3 right 2 up). OPTIONS > CO-OP > MY DEX BALL ON / OFF
  (gMpConfig.noOwnDexBall, "own_dex_ball" in the settings, ON for a new game; `mp owndexball 0|1`) turns it off in the
  list and the battles. Scenario coop_mydex: the list, then a battle box in KAI, FIRERED, CRYSTAL, RED, and OFF.

## YU-GI-OH!'s generic duelists' decks from YGOPRODeck (2026-11-21, the user; in progress)
The user's decisions: docs/YGO_DECISIONS.md "NPC decks from YGOPRODeck". The pipeline, tools/ygo/npc_pool.sh:
1. tools/ygo/fetch_ygoprodeck_decks.py: YGOPRODeck's /api/decks/getDecks.php, format by format (each its own window of
   200,000). Deep offsets are slow on the server (linear: ~5 s a page at 120,000), so a format past 30,000 is cut into
   slices by staples ("has A", "has B but not A" ... "has none"; several cardcodes don't AND there, so "has B" may
   overlap: kept once later). Polite (a request every 0.7 s plus the server's time), resumes (slices.done). Cache:
   ~/.cache/moemon/ygoprodeck_decks (never committed).
2. tools/ygo/fetch_banlists.py: every TCG / OCG Forbidden & Limited list since 2002 from Yugipedia's list pages (171
   lists, every name matched to the catalog): tools/ygo/banlists.json. (EDOPro's LFLists only hold today's.)
3. tools/ygo/text_power.py: every card's power from its text, effects and stats: ~70 features read from the text
   (searches, draws, Special Summons by place, negation, removal kinds, floodgates, hand traps, costs, once-per-turn,
   locks, materials, stats against Level) with the text's 1-3 word phrases (TF-IDF), its first printing's year, one
   ridge regression fitted to what is known (the lists' history, play in tournament decks; the old duel ratings a
   quarter: they agree with neither). r = 0.51 on cards held out. tools/ygo/card_power.json, docs/audit_ygo_text_power.txt.
4. tools/ygo/build_npc_pool.py: passcodes to catalog ids (alternate artworks by EDOPro's aliases), Speed / Rush and
   short decks out, its era = its newest card's first English release, cut to the list in force then (OCG formats the
   OCG lists, GOAT the April 2005 list, Edison April 2010), refilled with more of its own strongest cards, names the
   font can show (an unfit name: its cover card's), the same deck kept once. ~/.cache/moemon/npc_pool.json.
5. tools/ygo/rate_pool.py + rate_pool_worker.c: a prior from the cards' text power (and a tournament placing as an
   anchor), Swiss rounds of AI duels on EDOPro (a worker a core; one that crashes or hangs past 60 s is started again,
   the duel unplayed, the decks' crashes counted), a Bradley-Terry fit held toward the prior (sd ~300). ~90 ms a modern
   duel. The ratings are how the decks do in the game's AI's hands: what an NPC piloting them is worth.
6. tools/ygo/write_npc_pool.py: graphics/ygo/npc_pool.bin (raw deflate; built in by src/ygo/ygo_npc_pool_pak.c), decks
   with 2+ crashes left out; src/ygo/ygo_card_ratings.c from the text power for every card, its deck fit to the
   pool's duel ratings (the player's decks on the same scale).
In the game: src/ygo/ygo_npc_pool.c inflates it on first use, each deck's GEN its newest card's era (Ygo_PoolPick only
offers decks the YU-GI-OH! GEN allows); ygo_field.c gives every ordinary duelist a pool deck (YgoOpponent.gba 2), its
badges' quarter of the GEN's decks the most it may bring, CARD SCALING the one nearest the target; special duelists
keep theirs; the GBA decks stay as a fallback. `mp ygo pool RATING` (tests); scenario ygo_pool.
The full run (2026-11-22): 179,062 decks, 1,093,632 duels over 12 Swiss rounds (about 23-33 duels a second on four
cores, an hour a round; resumed after each stop a duel at a time); the text prior and the duels agree with r = 0.51;
179,023 decks in the pack (13 MB, 22 MB inflated), the player's deck fit r = 0.52. Strongest: Branded / Kashtira /
Tearlament meta decks of 2022-2026 (docs/audit_ygo_npc_pool.txt).
Who brings what (the user, 2026-11-22: "Tearlaments and meta decks shouldn't be played by random people. Assign NPCs
decks based on your ELO, their ELO, and their position in the Pokemon world"):
- Each deck in the pack has how competitive it is (pack version 2, write_npc_pool.py competitive()): 0 casual, 1 strong
  (4-7 copies of the tournament archetypes' cards), 2 meta (8+, or uploaded as a Meta / Master Duel deck), 3 a
  tournament deck (a Tournament Meta format, the Worlds, a placing). The archetypes' cards: not staples (in 6% of all
  decks: Ash Blossom, Called by the Grave...), in 40+ tournament decks, 15%+ of the decks holding them tournament ones
  (Kashtira, Snake-Eye, Labrynth, Sky Striker yes; Blue-Eyes, Dark Magician, Cyber Dragon no). ("Non-Meta Decks" were
  read as "Meta" before: fixed.)
- ygo_field.c sStandings: STAND_TOWN (the townsfolk: casual only, shares 51-461 of 1024 of the decks the GEN allows),
  STAND_TRAINER (trainers, grunts and the looks dressed as them: strong at most, 154-666), STAND_SKILLED (COOLTRAINERS,
  EXPERTS, the ADMINS: meta, 358-870), STAND_ACE (STAND_SKILLED once the region's LEAGUE is beaten: tournament decks,
  563-1024). Below the LEAGUE the badges keep the top back (512 of 1024 with none, all with seven; the region's own
  badges: MP_Badges).
- Band(): their own rating (YgoOpponent.elo) a point in their span by the badges, leaning by their own number (map +
  person: the same every day); with CARD SCALING off they bring a deck near it; on, halfway between it and the
  player's target, clamped to the span (FitOnce). A townsperson against a strong player plays more carefully instead.
- `mp ygo standing STANDING TIER` prints a standing's span and what 24 people bring (scaling off, against the best and
  the weakest player); scenario ygo_pool_standing.

## Evolutions never into nothing (2026-11-22)
- The user's SPRITZEE, traded in CO-OP holding a SACHET, "evolved into ??????????" and fainted: mp_trade.c asked
  GetEvolutionTargetSpecies(EVO_MODE_TRADE) once to see whether it evolves and again to start the scene, and the
  first ask took the held item (the stock code did it there), so the second found none and the scene ran with species
  0. Every EVO_TRADE_ITEM species was hit (METAL COAT, KING'S ROCK, DRAGON SCALE, UP-GRADE, SACHET...).
- GetEvolutionTargetSpecies has no side effects now: a trade's held item (and a LINKING CORD's) is used up in
  MP_AfterEvolution, once the evolution has happened, as Gen 4's held-item evolutions already were. mp_trade.c keeps
  the species it worked out (sTrade.evolveSpecies).
- MP_EvoTargetValid (pokemon.c): a real species with stats (a Maker slot only once filled). GetEvolutionTargetSpecies
  never returns anything else and BeginEvolutionScene refuses anything else (back to gCB2_AfterEvolution).
- `mp evoaudit` checks every evolution table entry (512, none bad); scenarios evo_all (SACHET, LINKING CORD + SACHET,
  the item used up), trade_evo (the CO-OP trade).

## STREAMER MODE on the drawn labels (2026-11-22)
- The user: "Streamer mode doesn't affect these names" (docs/user_images/99.png: a friend's name tag "COOKIE Lv35" and
  a door label "Kazuya"). STREAMER MODE swapped names only in the text printer (mp_textopts.c); the game's own drawn
  labels skipped it. Now each passes its text through mp_streamer.c first: MP_Streamer_FilterN (a run of letters),
  MP_Streamer_Filter (EOS-ended), MP_Streamer_FilterAscii (ASCII lettering). Callers: the name tags (mp_overworld.c
  BuildNametag, redrawn when the mode changes: tagStreamer), the speech bubbles (mp_emote.c RedrawBubble: door labels,
  pings; all redrawn on a change), the FRIEND FINDER (mp_compass.c BuildLabel), SPECTATE (mp_spectate.c: its lettering,
  the panel's labels, the pop-out windows' titles), the Triple Battle cards (mp_tricards.c), the shared PC's friends'
  cursors (pokemon_storage_system.c MpBuildLabel). The pairs are built once a frame and include the Original Trainers
  of the POKeMON on screen. A new drawn label with a name must pass through these too. Scenario streamer_tags.

## YU-GI-OH!: Quick Effects at a phase change (2026-11-22)
- The user: "Witchcrafter's effects are not triggering as written." The engine runs them right (tools/ygo/
  test_edo_cards.c "witchcrafter": Schmietta's Quick Effect, Creation's search, Holiday's End Phase return, Pittore's
  Quick Effect offered in the opponent's Main Phase), but the board passed every quiet chain chance (a phase changing)
  for the player unless L was held (ygo_board.c), and the Witchcrafters' "During the Main Phase (Quick Effect)" is used
  just there, at the start of the opponent's Main Phase. Now a quiet chance is passed by itself only when nothing but
  Spells and Traps are offered (set cards, ready at every phase); a monster's effect among them asks (QuietMonsterEffect).
- Answering the opponent's card (the user, 2026-11-22: "let me have a moment to check what I am responding to.
  Especially if it's a card that was in their hand"): when a chance to chain answers the opponent's chain link
  (ygo_board.c RespondingTo), the window says "Respond to <card>?" and its first row SEE <card> shows that card whole
  (the look up close, from the chain link's card: a hand card too); the window takes no A / B for half a second
  (CHAIN_WINDOW_HOLD) so a held or mashed button never answers it unseen. Scenario ygo_chain_see.

## More decks for money at the GAME CENTER, one each (2026-11-22)
The user: "Let's add more structure decks for purchase with money, both Yugioh and Pokemon. One per customer, of course."
- YU-GI-OH!: the GAME CENTER clerk's DECKS hold every Starter and Structure Deck of 2002-2006 (as before, bits 0-14) and
  then every later one (rows in set order, so a deck released later takes the next row; ygo_ui.c GcDeckRow /
  GcDeckSet), each row a bit of the sold decks: gcDecks, then YgoCollection.gcDecksMore[3] (".ygo" format 7). The
  shelf (GcShelf) shows those that came whole (40+ Main Deck cards as they came, every card playable) inside the
  YU-GI-OH! GEN: 60 of 85 at ALL. Their copies: tools/ygo/fetch_deck_counts.py reads Yugipedia's set lists
  (tools/ygo/deck_counts.json; tokens, Speed Duel Skills and Field Centers left out; a reprint the card database didn't
  list in the set is printed in it), which tools/ygo/build_catalog.py gives the catalog's later decks (the 2002-2006
  ones keep wc2006.json's); rerun it, then build_catalog.py and gen_catalog.py. A bought deck's slot is cut to the
  Forbidden & Limited list in use (FitToList: Black Luster Soldier - Envoy of the Beginning, a third Call of the
  Haunted), every card still added. `mp ygo gamecenter`, `mp ygo gcshelf`; scenario ygo_gc_decks.
- POKeMON: the GAME CENTER CARD SHOP's DECKS hold the 14 structure decks and the regional sets' theme decks
  (gTcgThemeDecks, ¥18000) of the region the player came in from (the GAME CENTER is every region's: JOHTO's six Neo
  decks from GOLDENROD, KANTO's eight Gym decks from CELADON, the e-Card six in HOENN, SINNOH and UNOVA); the clerk's
  deck numbers k 0-31 the structure decks (gcDecks), 32 on the theme decks (TcgCollection.gcThemeDecks, ".cards"
  format 12). A theme deck's line: its two main Energy types and biggest POKeMON (GcDeckBlurb). Bought ones join DECK
  RECIPES. The CARD CLUB counters still sell them for 250 CP. `mp cards gamecenter`, `mp cards gcshelf`; scenario
  cards_gc_theme_decks (MOEMON_DEBUG_REGION=1).
- The card guide (tools/card_guide/build.sh) builds again: the YU-GI-OH! dump is the game font's Latin-1 (it failed on
  "Beast Machine King Barbaros Ür" since the catalog went to today), and the newer frames have names.

## YU-GI-OH!: effects of cards in the Graveyard (2026-11-23)
- The user: "cards that have an effect you can trigger in the Graveyard are not able to be triggered at will." The
  engine offered them (the Main Phase question's items for a card in the Graveyard, Banished or the Extra Deck), but
  the table only let you look in a pile: A on a card there showed its close-up.
- ygo_board.c: a pile opened while choosing what to do (B.pileFree) opens on the first card that can do something,
  framed in the field's blue, the hint "{A} USE {INSPECT} LOOK {B} BACK"; A opens its menu as on the field (OpenMenu:
  USE EFFECT; B back to the field). The pile on the table is framed too when one of its cards can do something
  (PileActs). `mp ygo focus 4 PILE` puts the cursor on your pile (tests). Test tools/ygo/test_ui.sh "grave" (FOOLISH
  BURIAL, then PLAGUESPREADER ZOMBIE's effect from the Graveyard).
- The audit (the user, 2026-11-23: "There may be other effects that should be able to trigger that don't. Find them"):
  tools/ygo/audit_reach.c plays AI duels between the pool's decks (/tmp/ygo-tests/pool.txt from rate_pool.py) and
  checks every Main / Battle Phase offer against what the table can open, and every chain chance it passes for you.
  Found and fixed: (1) a monster Special Summoned from the Deck by its own rule (the Awakening of the Possessed
  monsters): A on your Deck now lists what its cards can do ("<card>: SUMMON") above CONCEDE, the hint "{A}USE"
  (scenario ygo_deck_menu); (2) the phase-change chances the table passed for you dropped what was meant for them: the
  engine's spe_count (YgoQuery.meant: optional triggers such as the Witchcrafter Spells' and Golden Land Traps' End
  Phase / Graveyard effects, and effects whose scripts hint the timing, as Call of the Haunted's End Phase) now always
  asks, and so does any effect of a card out of sight (Graveyard, Banished, Extra Deck: Phantom Knights' Fog Blade...).
  After the fixes, 1,000 duels: no offer out of reach; the chances still passed by themselves are only your own visible
  Spells and Traps (Set, in hand, face-up) with nothing meant for the moment (hold L to stop at those, as before).
  Build: gcc as tools/ygo/npc_pool.sh's worker line with tools/ygo/audit_reach.c; `audit_reach POOL.txt DUELS [SEED]`.

## CO-OP features in every region, not only HOENN (2026-11-23)
The user: "Several CO-OP menu features are HOENN-only, and have not been adapted for Kanto. Find them, and patch them."
- DAILY: the day's outbreak was on HOENN's routes only. Now each region its own (mp_events.c sOutbreakMaps: HOENN,
  KANTO from ROUTE 1 / VIRIDIAN FOREST, JOHTO from ROUTE 29 / ILEX FOREST; SINNOH, UNOVA, ORRE keep HOENN's): the day
  picks a slot, the same everywhere, its first 7 early routes (the outbreak goal only then); the starters by the
  region's GENERATION cap. "Visit a friend's SECRET BASE" only in HOENN (the next together goal elsewhere). Its badge
  counts (the strong-catch level, the consolation prizes) are the region's (MP_Region_ScaleBadges).
- MOVE TUTOR: HEART SCALES are all but nowhere outside HOENN, so there a BIG MUSHROOM pays too (FireRed's MOVE MANIAC's
  price): special MP_MoveTutorPrice (VAR_0x8006 the item, its name in STR_VAR_1), the hub's line counts what's taken.
- FRIENDS > VISIT SECRET BASE from another region: the bases' group counts as every region's (MP_Region_IsSharedMap:
  no customs, no key items sent away on the way in) and the way out is where the visitor was (secret_base.c
  MP_SecretBase_PrepareVisit), never HOENN's entrance.
- The FRIEND FINDER: a world grid for KANTO (from PALLET TOWN) and JOHTO (from NEW BARK TOWN) beside HOENN's
  (mp_compass.c BuildWorld roots, WorldMap.world); a friend in another region gets no arrow (scenario compass_kanto).
- MOEGATCHA TICKETS for KANTO's and JOHTO's gym leaders' TMs too (mp_gatcha.c sStoryItems).
- RARE CANDIES' cap counted HOENN's badges; now the region's, and only with OPTIONS > BATTLE > RARE CANDY CAP on (off
  by default, the user 2026-11-23: gMpConfig.candyCap, "rare_candy_cap"; mp_achieve.c MP_RareCandyCap; scenarios
  candy_many (on), candy_many_nocap).
- Tests: coop_kanto_menu (`mp outbreakwhere`, `mp tutorprice`), compass_kanto; `mp candycap 0|1`.

## YU-GI-OH!: Synchro, Xyz, Link and Pendulum Summons checked (2026-11-23)
- The user: "Special Summons other than effect triggers are not able to be triggered. XYZ summons, Synchros, Pendulums,
  Links, please check them all." The engine offers every one (tools/ygo/test_edo_cards.c "extra deck summons": a
  Tuner and a non-Tuner on the field offer GAIA KNIGHT's Synchro, NUMBER 17's Xyz and PROXY DRAGON's Link from the
  Extra Deck; two Pendulum Scales offer the Pendulum Summon, kind SPECIAL on the left scale's object in its Spell &
  Trap Zone, which brings a Level 3 from the hand). Before 1.218.0 the table couldn't reach the Extra Deck's (a
  pile only showed close-ups); since, the EXTRA DECK pile opens on them. Checked through the table end to end:
  tools/ygo/test_ui.sh "extra" (a Link Summon: the pile, the menu, the materials on the field, the zone).
- Found on the way, fixed: the menu says what the summon is (KindLabel: SYNCHRO / XYZ / LINK / FUSION SUMMON from the
  Extra Deck, PENDULUM SUMMON on a scale); the materials' prompt said "Fusion Materials" for all four (EDOPro's hints
  512 / 513 / 533: YGO_P_SYNCHRO_ / XYZ_ / LINK_MATERIAL, the AI weighs them as Tributes); an optional trigger's
  question ("Activate the Trigger Effect of "%ls" from [%ls]?", system 221) lost its place and was cut at 63
  letters: the second %ls is now where the card is (YgoDuel_QueryText), the window's title as tall as its lines
  (WindowBox: G_TextHeight) so a two-line question no longer runs over NO.
- Test cards to remember: GOYO GUARDIAN needs an EARTH Tuner, TIMEGAZER MAGICIAN's scale only with no monsters of
  yours: the engine is right to hold them back. `mp ygo monsters` lists your Monster Zones.

## Spin tiles and the KANTO elevators (2026-11-23)
- The user: "Rocket Hideout in the Game Corner's basement, the tiles don't actually work at all for sending you to a
  direction and stopping. Additionally, the lift key does nothing. This may affect future dungeons as well, so it must
  be fixed."
- Spin tiles: Moemon Quetzal put FireRed's spin tiles at behaviors 0x54 right, 0x55 left, 0x56 up, 0x57 down, 0x58 STOP
  (Emerald's MB_UNUSED_54..58; the tiles' own arrows agree), which Emerald never acts on. field_player_avatar.c
  TrySpinTileMovement (before the other forced movements): a spin tile starts a spin its way (SE_M_RAZOR_WIND2, the
  player turning a quarter each step, PlayerWalkFast), any floor carries it on, another spin tile turns it, the STOP
  tile or anything in the way ends it, a warp ends it. Never on SINNOH's / UNOVA's / ORRE's maps (0x54-0x57 are
  SINNOH's bike rails, src/sinnoh/s3d_bike.c). Maps with them: the ROCKET HIDEOUT B2F / B3F, VIRIDIAN GYM, FIVE
  ISLAND's ROCKET WAREHOUSE; any later map with these behaviors works the same.
- The elevators: the LIFT KEY's flag (FLAG_QZ_0x2112) opened the panel, but the rip's `multichoicedefault` had the
  starting row and "B ignored" swapped (Emerald's order is default, then ignoreBPress), so every KANTO elevator (the
  ROCKET HIDEOUT's, CELADON's, the TRAINER TOWER's) opened on its second row and ignored B oddly: the ten fixed. And
  QzGetElevatorFloorCursor used SILPH CO.'s order for all: each elevator's own now (the HIDEOUT B1F / B2F / B4F,
  CELADON 5F first, the TRAINER TOWER ROOFTOP then the lobby).
- Scenarios kanto_rocket_hideout (a spin to its STOP tile, a chain of spins, the elevator from B1F to B4F),
  kanto_hideout_arrows (updated: the up-arrow at 8,11 spins the player back to 8,9).

## CO-OP > FRIENDS > GO TO in KANTO and JOHTO (2026-11-23)
- The user: "when we selected GO TO, it took us to Fallarbor, in Hoenn." A friend somewhere KANTO's Town Map doesn't list
  (a building, a cave, the ROCKET HIDEOUT: Quetzal's map sections with no place, QzPlace NULL) fell through to HOENN's
  Town Map, read with KANTO's number: the nearest visited HOENN town, FALLARBOR, across regions with no customs.
  `mp nearestaudit h` (every HOENN town visited): 185 of 670 KANTO / JOHTO maps did it.
- mp_friends.c MP_Friends_DestinationOfMap: outside HOENN the place is the map's own on the region's Town Map, or the one
  its doors lead out to (OutdoorPlace: the fewest warps), and the town must be the region's own (MP_RegionMap_TownIsQz),
  else GO TO isn't offered. JOHTO's map sections are 0x100 on, past MAPSEC_NONE (0xD5): every "< MAPSEC_NONE" check
  (GO TO, its row, a friend's place name) made JOHTO's nowhere; they test "!= MAPSEC_NONE" now.
- After: 0 maps to HOENN; 38 with no GO TO (NAVEL ROCK, BIRTH ISLAND, the elevators, JOHTO's ROUTE 48 / SAFARI ZONE
  that its map leaves out). Scenario coop_goto_kanto (VIRIDIAN, CELADON from the HIDEOUT, GOLDENROD from its GYM);
  `mp gotofriend ID`, `mp nearestaudit [h][k][v]` (h: HOENN visited, k: KANTO / JOHTO visited, v: list the nowheres).

## The hourly weather (1.220.0)

The user, 2026-11-24: "randomized weather effects to outdoor areas across all 5 regions, WITHOUT messing with
pre-existing scripted weather ... Every hour, weather will change. For most routes, this is simply between none, sunny,
and rainy. But other areas can have hail, and desert areas without sandstorm already can have sandstorm applied. This
is VERY rare ... Rain and sun have coverage that moves across regions ... calculated and kept track of both by the
server, and per player, in solo games. Weather will be the same in both regardless. Pokemon that are typically more
rare on the table might come out in greater frequency during some weather effects. This will be noted on the app ...
Brighter sun cannot happen during the night - it will simply reroll to nothing."

- **src/mp/mp_weather.c** (include/mp_weather.h). Each region's sky is two smooth value-noise fields (rain, sun: big
  fronts plus showers, cells of 176 tiles changing shape over 6 hours) drifting with a wind that's new each day (one
  of eight ways, 16-40 tiles an hour, added up from the last 64-day mark: `Drift`). A map's place on it is its middle on
  the region's grid: HOENN / KANTO / JOHTO by connections (`MP_Compass_MapWorldTile`, mp_compass.c), SINNOH and UNOVA
  by Platinum's / Black's matrix 0 (`S3D_MapWorldTile`, `U3D_MapWorldTile`). Rain over 41000 (of 65535; a storm over
  50500), else sun over 40000, else clear. Measured on ROUTE 102 over 60 days: clear 64%, rain 14%, storm 3%, sun 19%;
  the next route (60 tiles) has the same sky 72% of the time, a far place 44%, the same place an hour later 78%.
- **The hour**: UTC hours since 1970 (`MP_Weather_Hour`), the server's clock online (MPMSG_S_WELCOME ends with its
  time since protocol 94), a fixed seed: every game sees the same sky at the same hour, alone or together (test
  sky_coop). Night (before 6:00, from 20:00 on the game's clock) turns sun into clear.
- **Which maps**: ROUTE / TOWN / CITY / OCEAN_ROUTE maps of the five regions (not shared maps, not ORRE) whose own
  weather is NONE / SUNNY / SUNNY_CLOUDS (UNOVA: a day Black's calendar gives nothing) and with no weather triggers on
  their ground (Route 111's desert, 113's ash, the 119 / 123 cycles). Applied where the header's is
  (field_weather_effect.c SetSavedWeatherFromCurrMapHeader, so `resetweather` gives it too); a script's setweather
  wins, and the hour (`MP_Weather_Update`, overworld.c each frame, 1 in 32) never touches a weather it didn't set.
- **Kinds**: rain WEATHER_RAIN, storm RAIN_THUNDERSTORM, sun WEATHER_DROUGHT drawn as a soft warm light (mp_daytint.c
  sSun, eased in: never GROUDON's drought palettes, Drought_Main does nothing for it; it warms SINNOH's 3D picture too)
  while battles still get sun; hail WEATHER_SNOW where it's cold (sCold: JOHTO's north, MT. SILVER, KANTO's ROUTE 20,
  SINNOH's ROUTE 210 north / 211; all of UNOVA in winter), real HAIL in battle (battle_util.c, mp_battleweather.c,
  "It started to hail!") only when it's the hour's; sandstorm, very rarely, on UNOVA's DESERT RESORT / ROUTE 4 on days
  Black's calendar gives them none (HOENN's desert and SINNOH's ROUTE 228 have their own).
- **Wild POKéMON**: `MP_Weather_Likes` (Abilities first: CHLOROPHYLL, SWIFT SWIM, ICE BODY, SAND VEIL...; then
  types: sun FIRE / GRASS, rain WATER / ELECTRIC / BUG, hail ICE, sandstorm ROCK / GROUND / STEEL). In any field
  weather (a map's own rain too) one encounter in five on land or water is one of the table's rare slots (5% or less)
  that likes it, if there is one (wild_encounter.c `MP_Weather_WildIndex`).
- **The app**: data.json's species carry "wl"; the POKéDEX entry's WHERE TO FIND ends "Likes the sun." / "Likes the
  rain." / "Likes the hail." / "Likes sandstorms." (DexEntryPage likesLine).
- **Tests**: the harness keeps plain maps' weather unless MOEMON_SKY=1 (so scenarios don't depend on their hour);
  `mp sky [hours N | force W | off | region | apply]`; scenarios sky_hourly (forced rain / sun / hail, the region's
  sky as letters with the numbers above, 24 hours turning, Route 119 kept), sky_regions (KANTO, JOHTO, SINNOH, UNOVA),
  sky_coop.

## Fog and haze around a UI STYLE's boxes, and over everyone (1.220.0)

The user, 2026-11-24: "when in different UI - any fog or haze or weather effects don't display properly behind the UI,
like the start menu, or messages ... the player is affected by things like overworld haze/fog, but any NPCs are not."

- **Around the boxes**: where a style's box takes BG0's place, the renderer used to drop every sprite behind BG0 in
  Kai's box's whole rectangle (gba_easy_draw.c, for BLACK's see-through battle box); a style's START menu or message box
  is smaller than Kai's or elsewhere, so a strip beside or below it showed the field without its fog sprites (and
  people). Now only in battle (mp_uistyle.c gMpUiHideBg0Sprites). Scenario fog_ui.
- **Over everyone**: the fog's and haze's sprites were made last in the sprite order (subpriority 0xFF), behind every
  person, and the GBA blends a see-through sprite only with the backgrounds, so people were drawn clear over the fog.
  They're now first (subpriority 0) and the renderer blends the field weather's see-through sprites (palette
  PALTAG_WEATHER) with the sprite under them in their layer (PutObjPixel sWeatherObjPal): the player and NPCs alike, on
  the 2D maps and over SINNOH's 3D ones. Scenario weather_npc_tint.
- **No fog in people's palettes** (1.220.2; the user: "the fog/mist effect displays on the player character twice, and it
  can't be cleared on co-op players"): Emerald also lightened a sprite palette loaded during fog (field_weather.c
  UpdateSpritePaletteWithWeather: MarkFogSpritePalToLighten at a fade's first frame, BlendPalette 12/16 toward
  RGB(28, 31, 28) after), which is why only the player looked fogged before, and with the fog's sprites over everyone
  it was fog twice on the player; a friend's avatar palette (past the weather's palettes) kept the tint after the fog
  lifted until a screen reloaded it. Now a sprite palette takes the weather's colour map in fog as in any weather (fog's
  is 0: none). Scenario fog_coop (a friend arriving in the fog, the fog lifting).
- **The level up's stats box**: drawn in the style's window both in battle (MP_UiStyle_BattleBox) and in the party
  menu (a framed BG2 pop-up) in FIRERED, CRYSTAL and RED (scenario ui_style_levelup); PLATINUM and BLACK need their ROM
  packs to check.

## CO-OP > ME > FORECAST (1.221.0)

The user, 2026-11-24: "a weather forecast to the CO-OP menu, to see what the weather will be like all day, and for the
next 7 days"; the mock-up docs/coop_menu/forecast_mockup.png (tools/moemon_coopmenu/forecast_mockup.py, the game's own
window and fonts) approved as drawn ("Yes, that looks great").

- **src/mp/mp_forecast.c**. The hourly weather comes from the hour alone (mp_weather.c), so it reads ahead:
  `MP_Weather_Forecast(group, num, hour, local, &own)` is a map's sky at a UTC hour (sun clear at night by the local
  hour); a map that keeps its own weather (Place() refuses it) says what that is (MP_WX_FOG for fog / ash / shade;
  UNOVA's by `U3D_ZoneFieldWeather`, today's calendar).
- **The screen** (MpUi's window, drawn in BG palette 13 while open: `MpUi_MainWindow` / `MpUi_MainPalette`, the theme's
  colours from `MpTheme_Palette` with ten weather colours in slots 5-12, 14, 15; slot 13 put back on close): TODAY's
  24 hours as 8x8 icons (the night's 8 PM - 6 AM on a pale band, now boxed in orange, "NOW 1 PM: FAIR" in red), the hour
  labels 12A / 6A / 12P / 6P, then seven days (weekday from the clock, MP_ClockShift online) by night / morning /
  afternoon / evening (PartOf: what stands out in the six hours: a storm, hail, a sandstorm, fog, rain, bright sun,
  else clear: fair by day, the moon by night) and a word (DayWord: STORMS, HAIL, SANDSTORM, FOGGY, RAINY, MORNING
  SHOWERS, CLEARING, NIGHT RAIN, RAIN LATER, SHOWERS, BRIGHT SUN, SUNNY, SUNNY SPELLS, FAIR). UP / DOWN picks TODAY or a
  day and the help box says it in words (TodayWords: now, the next stretch of weather, a storm in it; DayWords: up to
  two parts); LEFT / RIGHT goes round the region's places (its outdoor maps, one per map section, in section order);
  it opens on the player's (a building is its town's). The hour turning while it's open redraws it.
- **The row**: the ME tab's third, GO ONLINE always last (the user, 2026-11-24) (MAIN_FORECAST, MP_COOPICON_FORECAST: a drawn sun behind a cloud, appended to
  gen_icons.py's list so the others keep their numbers), its news the sky here now ("RAIN NOW", MP_Forecast_Now).
- **Tests**: `mp forecast [place N | day D]` (opens it, prints the place's eight days); scenario forecast.

## YU-GI-OH!: the Graveyards at any time (2026-11-28)

The user: players couldn't check their Graveyards; "they should be able to check it at any time". A pile only opened
with A while choosing a move or watching (M_FREE / M_WATCH); mid-question (targets, chains, yes / no, lists, names, a
card's menu) the piles weren't reachable, CHECK showed only a pile's top card, and a pile closed back to M_WATCH.
Now (src/ygo/ygo_board.c): R at any moment of a duel opens your Graveyard, R again the opponent's (and back); A on a
pile in CHECK opens it; B goes back to the mode it was opened from (B.pileBack, PileBack: watching if that question
is no longer ours); a new question arriving while a pile is open is set up behind it and the pile stays. The hints
show {R}GY. Logs "[ygo] pile P of side S opened ... (mode M)", "pile closed: back to mode M". Scenario
ygo_grave_any_time.

## A catch's MOéDEX page after a level-up (2026-11-29)
The user's shots: the page's words shifted right and wrapped round the screen, and back in the battle their own
POKéMON's HP box over the caught one (every UI STYLE). Kai's catch EXP (Emerald gave none) can level a POKéMON up
before the page: the level-up banner leaves gBattle_BG2_X at LEVEL_UP_BANNER_START (416), the page's words are on BG2
and the battle's VBlank kept scrolling it. Cmd_displaydexinfo zeroes BG1 / BG2's scroll before the page. The page
clears every sprite, so after it gHealthboxSpriteIds[0] is the caught POKéMON's sprite number: mp_uistyle.c draws a
box only while that sprite IsHealthboxSprite. Scenario dex_catch_levelup (FIRERED; tools/test/check_dex_catch.py).

## The map's song kept playing (2026-11-29)
The user: KANTO's, JOHTO's, SINNOH's and UNOVA's songs "stop for good" after a few minutes standing still (solo and
online), a new map bringing them back; HOENN's fine. Not reproduced: every song those regions' maps play has its GOTO
(the one without, mus_unova_h_02, is Black's own ending piece), and 25 minutes standing in KANTO / JOHTO towns and
routes, rain, storms and sun, ambient cries and autosaves all kept the music. So sound.c MapMusicWatch (from
MapMusicMain's steady state 2): on the field, standing free (no script, menu, fanfare or battle, not fading), the map's
song set and the BGM player paused or every track ended for 2 seconds: it plays on (paused) or starts again (ended),
logs "music: ..." and appends the player's state (map, song, status, ident, fade, tempo, clock) to music_log.txt beside
the game, for finding the cause. `mp bgmstop` pauses it by hand; scenario music_watch.

## Level-ups straight to the next move, each region's SAFARI ZONE (2026-12-01)
- The user: "a level 6 Pokemon that learns a move at level 20 gaining x amount of EXP that would level it to 30 should
  level up to 20, learn the move, then level up to 30" (as RARE CANDIES by the handful already did). pokemon.c
  MP_LevelUpStop: the level CURREXP + GAINED reaches, stopping at the first that teaches a move (one past the GENERATION
  doesn't count); the player's and the partner's controllers (both EXP-bar paths) and mp_coop.c MP_Coop_MirrorExp level
  to it in one step, the stats box showing the whole gain (beforeLvlUp is taken before the EXP update); friendship
  still rises once a level (battle_script_commands.c MpGrewFriendship, sMpLevelBefore). Log "exp: slot S grew to LvN";
  scenario levelup_skip (TORCHIC Lv5 beating a Lv100 CHANSEY: 7, 10, 16). exp_share_egg now expects 1.5x LUCKY EGG.
- The user: "The Safari Zone in each region must follow that region's rules, not Hoenn's rules, including the menu
  options and calculation for battles." src/mp/mp_safari.c over Emerald's safari battle (menu battle_controller_safari.c,
  actions battle_util.c HandleAction_ThrowPokeblock / GoNear / WatchesCarefully, the flee battle_ai_script_commands.c
  Cmd_if_random_safari_flee, the catch Cmd_handleballthrow: catchRate now u16 for the stages, the SAFARI BALL out of
  CAPTURE POWER's 255 cap), from the pret decomps:
  - KANTO, FireRed's: BALL / BAIT / ROCK / RUN; catch factor catchRate*100/1275, BAIT halves it (min 3) for 2-6 turns of
    eating (flee factor /4), a ROCK doubles it (max 20) for 2-6 turns of anger (flee x2, max 20; the catch factor back
    when anger ends); flee factor the species' FireRed rate *100/1275 (min 2), x5 a percent. 600 steps.
  - SINNOH's GREAT MARSH, Platinum's: BALL / BAIT / MUD / RUN on catch and flee stages 0-12 (6 = x1): BAIT catch +1, flee
    +1 9 in 10 ("is eating!" / "is busy eating!"); MUD flee -1, catch -1 9 in 10 ("is angry!" / "is beside itself with
    anger!"); catch rate catchRate x {10/40..40/10}[stage]; it flees when Random() % 255 <= its Platinum rate x the
    flee stage's fraction. 500 steps.
  - JOHTO's, HeartGold's / SoulSilver's: the same stages and flee rule with HeartGold's rates, BAIT and MUD doing each
    other's (BAIT flee -1, catch -1 9 in 10; MUD catch +1, flee +1 9 in 10: battle_controller_player.c SafariThrowMud /
    SafariRun with subscripts 227 / 228); no step limit (its 30 SAFARI BALLS end it: safari_zone.c).
  - HOENN: Emerald's own, untouched.
  Rates by National POKéDEX number in src/data/mp_safari_rates.h (tools/moemon_safari/gen_safari.py from pokefirered,
  pokeplatinum, pokeheartgold). Gen 4's words are Platinum's / HeartGold's; FireRed's ROCK thrown on the POKéBLOCK's arc
  (battle_anim_throw.c gMpSafariRockSpriteTemplate, B_ANIM_MP_SAFARI_ROCK) and the MUD (gMpSafariMudSpriteTemplate,
  B_ANIM_MP_SAFARI_MUD), then FireRed's anger marks; BAIT is the POKéBLOCK throw. Lines through STRINGID_MP_SAFARI / _2.
  Scenarios safari_kanto, safari_johto, safari_sinnoh, safari_hoenn.

## ORRE, finished (1.223.0)
Everything per part is in docs/ORRE_HANDOFF.md (this is only where to look):
- **Materials, blending, colour strength**: "Colosseum's materials" (tools/orre/hsd.py, build_pack.py, src/orre/o3d.c).
- **What scenes move** (lifts, trains, the UFO, HO-OH, the bike): src/orre/o3d_cast.inc.c, tools/orre/cast.py; scenes that
  take their time are coroutines in src/orre/orre_seq.inc.c; the opening, the arrival and the train src/orre/orre_opening.c.
- **The bike ride** between places: src/orre/orre_ride.c, tools/orre/ride.py. The world map is Colosseum's room 910: its
  leaving script sets story flags, so never skip it.
- **The P★DA's e-mail**: src/orre/orre_mail.c (START > P★DA in ORRE), tools/orre/mail.py; its screen, the Snag List and
  the Strategy Memo (1.224.0): src/orre/orre_pda.c.
- **The ending and staff roll**: src/orre/orre_credits.c; story over = flag 0x478.
- **MT. BATTLE's course and POKé COUPONS**: orre_seq.inc.c SeqCourse*, shop.c MP_Shop_Coupons.
- **Colosseum's own items** (Kai items 891-920) and chests: src/orre/orre_items.c, orre_treasure.c, tools/orre/gen_items.py.
- **Shadow POKéMON on the map and in the A-Life**: src/orre/orre_field_aura.c, orre_shadow_life.c.
- **Achievements** (tab 17) and the TRAINER CARD's three stars: the story over, 48 snagged, 48 purified.
- ORRE's tests are the user's: here only pictures of new things.
