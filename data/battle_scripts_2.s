#include "constants/battle.h"
#include "constants/battle_script_commands.h"
#include "constants/battle_gen4.h"
#include "constants/battle_anim.h"
#include "constants/battle_string_ids.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/game_stat.h"
	.include "asm/macros.inc"
	.include "asm/macros/battle_script.inc"
	.include "constants/constants.inc"

	.section script_data, "aw"

	.align 2
gBattlescriptsForBallThrow::
	ptrvalue BattleScript_BallThrow        /* ITEM_NONE*/
	ptrvalue BattleScript_BallThrow        /* ITEM_MASTER_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_ULTRA_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_GREAT_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_POKE_BALL*/
	ptrvalue BattleScript_SafariBallThrow  /* ITEM_SAFARI_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_NET_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_DIVE_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_NEST_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_REPEAT_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_TIMER_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_LUXURY_BALL*/
	ptrvalue BattleScript_BallThrow        /* ITEM_PREMIER_BALL*/

	.align 2
gBattlescriptsForUsingItem::
	ptrvalue BattleScript_PlayerUsesItem
	ptrvalue BattleScript_OpponentUsesHealItem        /* AI_ITEM_FULL_RESTORE*/
	ptrvalue BattleScript_OpponentUsesHealItem        /* AI_ITEM_HEAL_HP*/
	ptrvalue BattleScript_OpponentUsesStatusCureItem  /* AI_ITEM_CURE_CONDITION*/
	ptrvalue BattleScript_OpponentUsesXItem           /* AI_ITEM_X_STAT*/
	ptrvalue BattleScript_OpponentUsesGuardSpec       /* AI_ITEM_GUARD_SPEC*/

	.align 2
gBattlescriptsForRunningByItem::
	ptrvalue BattleScript_RunByUsingItem

	.align 2
gBattlescriptsForSafariActions::
	ptrvalue BattleScript_ActionWatchesCarefully
	ptrvalue BattleScript_ActionGetNear
	ptrvalue BattleScript_ActionThrowPokeblock
	ptrvalue BattleScript_ActionWallyThrow

BattleScript_BallThrow::
	jumpifword CMP_COMMON_BITS, gBattleTypeFlags, BATTLE_TYPE_WALLY_TUTORIAL, BattleScript_BallThrowByWally
	printstring STRINGID_PLAYERUSEDITEM
	handleballthrow

BattleScript_BallThrowByWally::
	printstring STRINGID_WALLYUSEDITEM
	handleballthrow

BattleScript_SafariBallThrow::
	printstring STRINGID_PLAYERUSEDITEM
	updatestatusicon BS_ATTACKER
	handleballthrow

BattleScript_SuccessBallThrow::
	jumpifhalfword CMP_EQUAL, gLastUsedItem, ITEM_SAFARI_BALL, BattleScript_PrintCaughtMonInfo
	incrementgamestat GAME_STAT_POKEMON_CAPTURES
BattleScript_PrintCaughtMonInfo::
	printstring STRINGID_GOTCHAPKMNCAUGHTPLAYER
	call BattleScript_MpCatchExp
	trysetcaughtmondexflags BattleScript_TryNicknameCaughtMon
	printstring STRINGID_PKMNDATAADDEDTODEX
	waitstate
	setbyte gBattleCommunication, 0
	displaydexinfo
BattleScript_TryNicknameCaughtMon::
	printstring STRINGID_GIVENICKNAMECAPTURED
	waitstate
	setbyte gBattleCommunication, 0
	trygivecaughtmonnick BattleScript_GiveCaughtMonEnd
	givecaughtmon
	printfromtable gCaughtMonStringIds
	waitmessage B_WAIT_TIME_LONG
	goto BattleScript_SuccessBallThrowEnd
BattleScript_GiveCaughtMonEnd::
	givecaughtmon
BattleScript_SuccessBallThrowEnd::
	setbyte gBattleOutcome, B_OUTCOME_CAUGHT
	finishturn

@ Moemon Co-op: a catch in a co-op wild double. The catcher gets it after the battle.
@ With two wild Pokémon, catching the first one doesn't end the battle.
BattleScript_MpCoopBallCaught::
	incrementgamestat GAME_STAT_POKEMON_CAPTURES
	various BS_TARGET, VARIOUS_MP_COOP_CAUGHT_ONE
	ptrvalue BattleScript_MpCoopBallCaughtGoOn
	printstring STRINGID_GOTCHAPKMNCAUGHTPLAYER
	waitmessage B_WAIT_TIME_LONG
	call BattleScript_MpCatchExp
	givecaughtmon
	setbyte gBattleOutcome, B_OUTCOME_CAUGHT
	endlinkbattle
	waitmessage B_WAIT_TIME_LONG
	finishturn

BattleScript_MpCoopBallCaughtGoOn::
	printstring STRINGID_GOTCHAPKMNCAUGHTPLAYER
	waitmessage B_WAIT_TIME_LONG
	call BattleScript_MpCatchExp
	givecaughtmon
	various BS_ATTACKER, VARIOUS_MP_COOP_REMOVE_CAUGHT
	finishaction

@ Moemon Co-op: catch EXP. The caught Pokemon gives EXP like a faint, scaled by the damage dealt (10-100%), to
@ everyone (getexp skips the Safari Zone)
BattleScript_MpCatchExp::
	various BS_TARGET, VARIOUS_MP_CATCH_EXP
	setbyte sGIVEEXP_STATE, 0
	getexp BS_TARGET
	return

@ Moemon Co-op: the ball's target was caught or fainted earlier this turn: the ball went back
BattleScript_MpCoopBallNoTarget::
	printstring STRINGID_MPCOOP_BALL_NO_TARGET
	waitmessage B_WAIT_TIME_LONG
	finishaction

@ Moemon Co-op: a player chose RUN in a co-op wild battle, but not everyone did
@ Moemon Kai: CALL (ORRE's trainer battles, in RUN's place: src/orre/orre_shadow.c Orre_Shadow_Call): "X called Y!", then
@ what came of it (a HYPER MODE snapped out of, a sleeper woken, or nothing)
@ Moemon Kai: a trainer's Shadow Pokémon snagged (src/orre/orre_shadow.c): the player's now, it leaves the battle as if
@ it had fainted (its catch EXP given, no faint EXP) and the trainer sends out the next one, or has lost: `end`, not
@ `finishaction`, so the fainted check after an action runs as it does after a KO (with `finishaction` the rest of the
@ turn played on with the snagged one's place empty, the trainer's last one snagged didn't end the battle until the
@ turn did, and the next one came out only then)
BattleScript_OrreSnagged::
	incrementgamestat GAME_STAT_POKEMON_CAPTURES
	printstring STRINGID_GOTCHAPKMNCAUGHTPLAYER
	waitmessage B_WAIT_TIME_LONG
	call BattleScript_MpCatchExp
	setbyte cMULTISTRING_CHOOSER, 0xFF
	givecaughtmon
	gen4 ORRE_SNAGGED, BattleScript_OrreSnaggedEnd
	printfromtable gCaughtMonStringIds
	waitmessage B_WAIT_TIME_LONG
BattleScript_OrreSnaggedEnd::
	waitstate
	end

BattleScript_OrreSnagWrong::
	waitmessage B_WAIT_TIME_LONG
	printstring STRINGID_ORRE_TEXT
	waitmessage B_WAIT_TIME_LONG
	finishaction

BattleScript_OrreAuraCall::
	pause B_WAIT_TIME_SHORT
	printstring STRINGID_ORRE_TEXT
	waitmessage B_WAIT_TIME_LONG
	end3

BattleScript_OrreAuraCallFirst::
	pause B_WAIT_TIME_SHORT
	printstring STRINGID_ORRE_TEXT
	waitmessage B_WAIT_TIME_LONG
	printstring STRINGID_ORRE_TEXT2
	waitmessage B_WAIT_TIME_LONG
	end3

BattleScript_OrreTurnMsg::
	printstring STRINGID_ORRE_TEXT
	waitmessage B_WAIT_TIME_LONG
	end2

BattleScript_OrreCall::
	printstring STRINGID_ORRE_TEXT
	waitmessage B_WAIT_TIME_LONG
	printstring STRINGID_ORRE_TEXT2
	waitmessage B_WAIT_TIME_LONG
	updatestatusicon BS_ATTACKER
	waitstate
	end2

BattleScript_MpCoopWantsToRun::
	printstring STRINGID_MPCOOP_WANTS_RUN
	waitmessage B_WAIT_TIME_LONG
	end2

@ Moemon Co-op: everyone chose RUN and the team got away: end the link for everyone
BattleScript_MpCoopGotAway::
	printstring STRINGID_GOTAWAYSAFELY
	waitmessage B_WAIT_TIME_LONG
BattleScript_MpCoopRanEnd::
	endlinkbattle
	waitmessage B_WAIT_TIME_LONG
	end2

BattleScript_MpCoopSmokeBallEscape::
	playanimation BS_ATTACKER, B_ANIM_SMOKEBALL_ESCAPE
	printstring STRINGID_PKMNFLEDUSINGITS
	waitmessage B_WAIT_TIME_LONG
	goto BattleScript_MpCoopRanEnd

BattleScript_MpCoopRanUsingAbility::
	printstring STRINGID_PKMNFLEDUSING
	waitmessage B_WAIT_TIME_LONG
	goto BattleScript_MpCoopRanEnd

@ Moemon Co-op: RUN in a co-op trainer battle (shown to the player who chose it)
BattleScript_MpCoopCantRunFromTrainer::
	printselectionstring STRINGID_NORUNNINGFROMTRAINERS
	endselectionscript

@ Moemon Co-op: a player used a healing item on one of the six Moemon (theirs or
@ their partner's). The link master's game applies it and both games get the result.
BattleScript_MpCoopUseItem::
	printstring STRINGID_EMPTYSTRING3
	playse SE_USE_ITEM
	printstring STRINGID_PLAYERUSEDITEM
	waitmessage B_WAIT_TIME_MED
	various BS_ATTACKER, VARIOUS_MP_COOP_USE_ITEM
	ptrvalue BattleScript_MpCoopItemActiveStatus
	ptrvalue BattleScript_MpCoopItemBench
	orword gHitMarker, HITMARKER_IGNORE_SUBSTITUTE
	healthbarupdate BS_TARGET
	datahpupdate BS_TARGET
BattleScript_MpCoopItemActiveStatus::
	various BS_TARGET, VARIOUS_MP_COOP_ITEM_STATUS
	updatestatusicon BS_TARGET
	printfromtable gMpCoopItemStringIds
	waitmessage B_WAIT_TIME_MED
	moveendcase MOVEEND_MIRROR_MOVE
	finishaction

BattleScript_MpCoopItemBench::
	various BS_ATTACKER, VARIOUS_MP_COOP_ITEM_STATUS
	printfromtable gMpCoopItemStringIds
	waitmessage B_WAIT_TIME_MED
	moveendcase MOVEEND_MIRROR_MOVE
	finishaction

BattleScript_WallyBallThrow::
	printstring STRINGID_GOTCHAPKMNCAUGHTWALLY
	setbyte gBattleOutcome, B_OUTCOME_CAUGHT
	finishturn

BattleScript_ShakeBallThrow::
	printfromtable gBallEscapeStringIds
	waitmessage B_WAIT_TIME_LONG
	jumpifword CMP_NO_COMMON_BITS, gBattleTypeFlags, BATTLE_TYPE_SAFARI, BattleScript_ShakeBallThrowEnd
	jumpifbyte CMP_NOT_EQUAL, gNumSafariBalls, 0, BattleScript_ShakeBallThrowEnd
	printstring STRINGID_OUTOFSAFARIBALLS
	waitmessage B_WAIT_TIME_LONG
	setbyte gBattleOutcome, B_OUTCOME_NO_SAFARI_BALLS
BattleScript_ShakeBallThrowEnd::
	finishaction

BattleScript_MpBallDodged::   @ Moemon Kai: FireRed's ghost dodge (POKéMON TOWER's MAROWAK)
	waitmessage B_WAIT_TIME_LONG
	printstring STRINGID_ITDODGEDBALL
	waitmessage B_WAIT_TIME_LONG
	finishaction

BattleScript_TrainerBallBlock::
	waitmessage B_WAIT_TIME_LONG
	printstring STRINGID_TRAINERBLOCKEDBALL
	waitmessage B_WAIT_TIME_LONG
	printstring STRINGID_DONTBEATHIEF
	waitmessage B_WAIT_TIME_LONG
	finishaction

BattleScript_PlayerUsesItem::
	moveendcase MOVEEND_MIRROR_MOVE
	end

BattleScript_OpponentUsesHealItem::
	printstring STRINGID_EMPTYSTRING3
	pause B_WAIT_TIME_MED
	playse SE_USE_ITEM
	printstring STRINGID_TRAINER1USEDITEM
	waitmessage B_WAIT_TIME_LONG
	useitemonopponent
	orword gHitMarker, HITMARKER_IGNORE_SUBSTITUTE
	healthbarupdate BS_ATTACKER
	datahpupdate BS_ATTACKER
	printstring STRINGID_PKMNSITEMRESTOREDHEALTH
	waitmessage B_WAIT_TIME_LONG
	updatestatusicon BS_ATTACKER
	moveendcase MOVEEND_MIRROR_MOVE
	finishaction

BattleScript_OpponentUsesStatusCureItem::
	printstring STRINGID_EMPTYSTRING3
	pause B_WAIT_TIME_MED
	playse SE_USE_ITEM
	printstring STRINGID_TRAINER1USEDITEM
	waitmessage B_WAIT_TIME_LONG
	useitemonopponent
	printfromtable gTrainerItemCuredStatusStringIds
	waitmessage B_WAIT_TIME_LONG
	updatestatusicon BS_ATTACKER
	moveendcase MOVEEND_MIRROR_MOVE
	finishaction

BattleScript_OpponentUsesXItem::
	printstring STRINGID_EMPTYSTRING3
	pause B_WAIT_TIME_MED
	playse SE_USE_ITEM
	printstring STRINGID_TRAINER1USEDITEM
	waitmessage B_WAIT_TIME_LONG
	useitemonopponent
	printfromtable gStatUpStringIds
	waitmessage B_WAIT_TIME_LONG
	moveendcase MOVEEND_MIRROR_MOVE
	finishaction

BattleScript_OpponentUsesGuardSpec::
	printstring STRINGID_EMPTYSTRING3
	pause B_WAIT_TIME_MED
	playse SE_USE_ITEM
	printstring STRINGID_TRAINER1USEDITEM
	waitmessage B_WAIT_TIME_LONG
	useitemonopponent
	printfromtable gMistUsedStringIds
	waitmessage B_WAIT_TIME_LONG
	moveendcase MOVEEND_MIRROR_MOVE
	finishaction

BattleScript_RunByUsingItem::
	playse SE_FLEE
	setbyte gBattleOutcome, B_OUTCOME_RAN
	finishturn

BattleScript_ActionWatchesCarefully:
	printstring STRINGID_PKMNWATCHINGCAREFULLY
	waitmessage B_WAIT_TIME_LONG
	end2

BattleScript_ActionGetNear:
	printfromtable gSafariGetNearStringIds
	waitmessage B_WAIT_TIME_LONG
	end2

BattleScript_ActionThrowPokeblock:
	printstring STRINGID_THREWPOKEBLOCKATPKMN
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_ATTACKER, B_ANIM_POKEBLOCK_THROW, NULL
	printfromtable gSafariPokeblockResultStringIds
	waitmessage B_WAIT_TIME_LONG
	end2

@ Moemon Kai: SAFARI ZONES by region (mp_safari.c): the throw's line, the throw, and the reaction when the region
@ words one (MULTISTRING_CHOOSER 1: Platinum's / HeartGold's "is eating!", "is angry!"...)
BattleScript_MpSafariThrowBait::
	printstring STRINGID_MP_SAFARI
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_ATTACKER, B_ANIM_POKEBLOCK_THROW, NULL
	goto BattleScript_MpSafariReaction

BattleScript_MpSafariThrowRock::
	printstring STRINGID_MP_SAFARI
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_ATTACKER, B_ANIM_MP_SAFARI_ROCK, NULL
	goto BattleScript_MpSafariReaction

BattleScript_MpSafariThrowMud::
	printstring STRINGID_MP_SAFARI
	waitmessage B_WAIT_TIME_LONG
	playanimation BS_ATTACKER, B_ANIM_MP_SAFARI_MUD, NULL
BattleScript_MpSafariReaction:
	jumpifbyte CMP_EQUAL, cMULTISTRING_CHOOSER, 0, BattleScript_MpSafariEnd
	printstring STRINGID_MP_SAFARI2
	waitmessage B_WAIT_TIME_LONG
BattleScript_MpSafariEnd:
	end2

BattleScript_MpSafariWatch::
	printstring STRINGID_MP_SAFARI
	waitmessage B_WAIT_TIME_LONG
	end2

BattleScript_ActionWallyThrow:
	printstring STRINGID_RETURNMON
	waitmessage B_WAIT_TIME_LONG
	returnatktoball
	waitstate
	trainerslidein BS_TARGET
	waitstate
	printstring STRINGID_YOUTHROWABALLNOWRIGHT
	waitmessage B_WAIT_TIME_LONG
	end2
