// Moemon Kai: each region's SAFARI ZONE by its own game's rules (the user, 2026-12-01: "The Safari Zone in each region
// must follow that region's rules, not Hoenn's rules, including the menu options and calculation for battles").
// Every region's safari battle is Emerald's (battle_controller_safari.c, battle_util.c HandleAction_*); here the
// region chooses the menu, what the two middle choices do, the POKéMON's turn and the SAFARI BALL's catch rate:
// - HOENN, Emerald's own: BALL / POKéBLOCK / GO NEAR / RUN (nothing here).
// - KANTO, FireRed's (pokefirered battle_main.c HandleAction_ThrowBait / ThrowRock / WatchesCarefully,
//   battle_ai_script_commands.c Cmd_if_random_safari_flee): BALL / BAIT / ROCK / RUN. A ROCK doubles the catch factor
//   (at most 20) for 2-6 turns of anger, which double the flee chance; BAIT halves it (at least 3) for 2-6 turns of
//   eating, which quarter it. The flee factor is the species' own FireRed rate.
// - SINNOH's GREAT MARSH, Platinum's (pokeplatinum battle_controller_player.c Safari*Command, battle_display.c
//   Task_SafariPokemonSetCommandSelection, battle_script.c BattleScript_CalcCatchShakes): BALL / BAIT / MUD / RUN on two
//   stages from 0 to 12, both starting at 6 (x1): BAIT raises the catch stage, and the flee stage 9 times in 10; MUD
//   lowers the flee stage, and the catch stage 9 times in 10. The catch rate is the species' times its stage's
//   fraction (1/4 to 4); it flees when a random 0-254 is at most its Platinum flee rate times its flee stage's fraction.
// - JOHTO's, HeartGold's / SoulSilver's (pokeheartgold battle_controller_player.c SafariThrowMud / SafariRun, subscripts
//   227 / 228): the same stages and the same turn, but BAIT and MUD do each other's: BAIT lowers the flee stage (and the
//   catch stage 9 times in 10), MUD raises the catch stage (and the flee stage 9 times in 10), the HeartGold flee rate.
#include "global.h"
#include "battle.h"
#include "battle_scripts.h"
#include "pokemon.h"
#include "random.h"
#include "mp.h"
#include "mp_region.h"
#include "constants/battle_anim.h"
#include "constants/battle_string_ids.h"
#include "../data/mp_safari_rates.h"

enum { SAFARI_HOENN, SAFARI_KANTO, SAFARI_JOHTO, SAFARI_SINNOH };
#define STAGE_MAX 12

extern const u8 BattleScript_MpSafariThrowBait[];
extern const u8 BattleScript_MpSafariThrowRock[];
extern const u8 BattleScript_MpSafariThrowMud[];
extern const u8 BattleScript_MpSafariWatch[];

static const u8 sStage[STAGE_MAX + 1][2] = {
    {10, 40}, {10, 35}, {10, 30}, {10, 25}, {10, 20}, {10, 15}, {10, 10}, {15, 10}, {20, 10}, {25, 10}, {30, 10},
    {35, 10}, {40, 10},
};

// The words: FireRed's (battle_message.c), Platinum's (battle_strings.json) and HeartGold's (msg_0197)
static const u8 sText_FrlgBait[] = _("{B_PLAYER_NAME} threw some BAIT\nat the {B_OPPONENT_MON1_NAME}!");
static const u8 sText_FrlgRock[] = _("{B_PLAYER_NAME} threw a ROCK\nat the {B_OPPONENT_MON1_NAME}!");
static const u8 sText_FrlgWatching[] = _("{B_OPPONENT_MON1_NAME} is watching\ncarefully!");
static const u8 sText_FrlgAngry[] = _("{B_OPPONENT_MON1_NAME} is angry!");
static const u8 sText_FrlgEating[] = _("{B_OPPONENT_MON1_NAME} is eating!");
static const u8 sText_G4Bait[] = _("{B_PLAYER_NAME} threw some Bait\nat the {B_OPPONENT_MON1_NAME}!");
static const u8 sText_PtMud[] = _("{B_PLAYER_NAME} threw mud\nat the {B_OPPONENT_MON1_NAME}!");
static const u8 sText_HgMud[] = _("{B_PLAYER_NAME} threw Mud\nat the {B_OPPONENT_MON1_NAME}!");
static const u8 sText_G4Eating[] = _("{B_OPPONENT_MON1_NAME} is eating!");
static const u8 sText_G4BusyEating[] = _("{B_OPPONENT_MON1_NAME} is busy eating!");
static const u8 sText_G4Angry[] = _("{B_OPPONENT_MON1_NAME} is angry!");
static const u8 sText_G4BesideItself[] = _("{B_OPPONENT_MON1_NAME} is beside itself\nwith anger!");
static const u8 sText_FrlgMenu[] = _("BALL{CLEAR_TO 56}BAIT\nROCK{CLEAR_TO 56}RUN");
static const u8 sText_G4Menu[] = _("BALL{CLEAR_TO 56}BAIT\nMUD{CLEAR_TO 56}RUN");

static const u8 *sMsg[2];   // the action's line, its reaction (STRINGID_MP_SAFARI / _2)

static u8 Rules(void)
{
    switch (MP_Region_Current())
    {
    case REGION_KANTO:  return SAFARI_KANTO;
    case REGION_JOHTO:  return SAFARI_JOHTO;
    case REGION_SINNOH: return SAFARI_SINNOH;
    default:            return SAFARI_HOENN;
    }
}

static u16 Dex(void)
{
    u16 dex = SpeciesToNationalPokedexNum(GetMonData(&gEnemyParty[0], MON_DATA_SPECIES));
    return dex < ARRAY_COUNT(sFrlgFlee) ? dex : 0;
}

// The battle's start (battle_main.c, after Emerald's own): the region's factors / stages
void MP_Safari_BattleStart(void)
{
    u8 rules = Rules();
    if (rules == SAFARI_HOENN)
        return;
    gBattleStruct->safariGoNearCounter = 0;      // (KANTO: the ROCK's turns of anger)
    gBattleStruct->safariPkblThrowCounter = 0;   // (KANTO: the BAIT's turns of eating)
    if (rules == SAFARI_KANTO)
    {
        gBattleStruct->safariCatchFactor = gSpeciesInfo[GetMonData(&gEnemyParty[0], MON_DATA_SPECIES)].catchRate * 100 / 1275;
        gBattleStruct->safariEscapeFactor = sFrlgFlee[Dex()] * 100 / 1275;
        if (gBattleStruct->safariEscapeFactor <= 1)
            gBattleStruct->safariEscapeFactor = 2;
    }
    else
    {
        gBattleStruct->safariCatchFactor = 6;    // (the catch stage)
        gBattleStruct->safariEscapeFactor = 6;   // (the flee stage)
    }
    MPNet_Log("safari: %s's rules (catch %d, flee %d)", rules == SAFARI_KANTO ? "KANTO" : rules == SAFARI_JOHTO ? "JOHTO" : "SINNOH",
              gBattleStruct->safariCatchFactor, gBattleStruct->safariEscapeFactor);
}

// The menu (battle_controller_safari.c): NULL = Emerald's
const u8 *MP_Safari_MenuText(void)
{
    switch (Rules())
    {
    case SAFARI_KANTO: return sText_FrlgMenu;
    case SAFARI_JOHTO:
    case SAFARI_SINNOH: return sText_G4Menu;
    default: return NULL;
    }
}

// The POKéBLOCK choice is BAIT outside HOENN: no POKéBLOCK CASE to choose from (battle_main.c)
bool8 MP_Safari_NoPokeblockCase(void)
{
    return Rules() != SAFARI_HOENN;
}

static void StageUp(u8 *stage)
{
    if (*stage < STAGE_MAX)
        (*stage)++;
}

static void StageDown(u8 *stage)
{
    if (*stage > 0)
        (*stage)--;
}

static void RunScript(const u8 *script, const u8 *line, const u8 *reaction)
{
    sMsg[0] = line;
    sMsg[1] = reaction;
    gBattleCommunication[MULTISTRING_CHOOSER] = reaction != NULL;   // (the script prints the reaction when there is one)
    gBattlescriptCurrInstr = script;
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// BAIT (battle_util.c HandleAction_ThrowPokeblock): FALSE = HOENN's POKéBLOCK
bool8 MP_Safari_Bait(void)
{
    u8 r;
    switch (Rules())
    {
    case SAFARI_KANTO:
        gBattleStruct->safariPkblThrowCounter += Random() % 5 + 2;
        if (gBattleStruct->safariPkblThrowCounter > 6)
            gBattleStruct->safariPkblThrowCounter = 6;
        gBattleStruct->safariGoNearCounter = 0;
        gBattleStruct->safariCatchFactor >>= 1;
        if (gBattleStruct->safariCatchFactor <= 2)
            gBattleStruct->safariCatchFactor = 3;
        RunScript(BattleScript_MpSafariThrowBait, sText_FrlgBait, NULL);
        break;
    case SAFARI_SINNOH:
        r = Random() % 10;
        StageUp(&gBattleStruct->safariCatchFactor);
        if (r != 0)
            StageUp(&gBattleStruct->safariEscapeFactor);
        RunScript(BattleScript_MpSafariThrowBait, sText_G4Bait, r != 0 ? sText_G4Eating : sText_G4BusyEating);
        break;
    case SAFARI_JOHTO:
        r = Random() % 10;
        StageDown(&gBattleStruct->safariEscapeFactor);
        if (r != 0)
            StageDown(&gBattleStruct->safariCatchFactor);
        RunScript(BattleScript_MpSafariThrowBait, sText_G4Bait, r != 0 ? sText_G4Eating : sText_G4BusyEating);
        break;
    default:
        return FALSE;
    }
    MPNet_Log("safari: BAIT (catch %d, flee %d)", gBattleStruct->safariCatchFactor, gBattleStruct->safariEscapeFactor);
    return TRUE;
}

// ROCK / MUD (battle_util.c HandleAction_GoNear): FALSE = HOENN's GO NEAR
bool8 MP_Safari_Rock(void)
{
    u8 r;
    switch (Rules())
    {
    case SAFARI_KANTO:
        gBattleStruct->safariGoNearCounter += Random() % 5 + 2;
        if (gBattleStruct->safariGoNearCounter > 6)
            gBattleStruct->safariGoNearCounter = 6;
        gBattleStruct->safariPkblThrowCounter = 0;
        gBattleStruct->safariCatchFactor <<= 1;
        if (gBattleStruct->safariCatchFactor > 20)
            gBattleStruct->safariCatchFactor = 20;
        RunScript(BattleScript_MpSafariThrowRock, sText_FrlgRock, NULL);
        break;
    case SAFARI_SINNOH:
        r = Random() % 10;
        StageDown(&gBattleStruct->safariEscapeFactor);
        if (r != 0)
            StageDown(&gBattleStruct->safariCatchFactor);
        RunScript(BattleScript_MpSafariThrowMud, sText_PtMud, r != 0 ? sText_G4Angry : sText_G4BesideItself);
        break;
    case SAFARI_JOHTO:
        r = Random() % 10;
        StageUp(&gBattleStruct->safariCatchFactor);
        if (r != 0)
            StageUp(&gBattleStruct->safariEscapeFactor);
        RunScript(BattleScript_MpSafariThrowMud, sText_HgMud, r != 0 ? sText_G4Angry : sText_G4BesideItself);
        break;
    default:
        return FALSE;
    }
    MPNet_Log("safari: %s (catch %d, flee %d)", Rules() == SAFARI_KANTO ? "ROCK" : "MUD", gBattleStruct->safariCatchFactor,
              gBattleStruct->safariEscapeFactor);
    return TRUE;
}

// The POKéMON's turn when it stays (battle_util.c HandleAction_WatchesCarefully): KANTO's anger and eating wear off;
// FALSE = Emerald's "watching carefully" (Platinum's and HeartGold's own words)
bool8 MP_Safari_Watch(void)
{
    const u8 *line = sText_FrlgWatching;
    if (Rules() != SAFARI_KANTO)
        return FALSE;
    if (gBattleStruct->safariGoNearCounter != 0)
    {
        if (--gBattleStruct->safariGoNearCounter == 0)
            gBattleStruct->safariCatchFactor = gSpeciesInfo[GetMonData(&gEnemyParty[0], MON_DATA_SPECIES)].catchRate * 100 / 1275;
        else
            line = sText_FrlgAngry;
    }
    else if (gBattleStruct->safariPkblThrowCounter != 0)
    {
        if (--gBattleStruct->safariPkblThrowCounter != 0)
            line = sText_FrlgEating;
    }
    RunScript(BattleScript_MpSafariWatch, line, NULL);
    return TRUE;
}

// Whether the POKéMON runs this turn (battle_ai_script_commands.c Cmd_if_random_safari_flee): FALSE = Emerald's rule
bool8 MP_Safari_Flees(bool8 *flees)
{
    u8 rules = Rules();
    u32 rate;
    if (rules == SAFARI_HOENN)
        return FALSE;
    if (rules == SAFARI_KANTO)
    {
        if (gBattleStruct->safariGoNearCounter)
            rate = min(gBattleStruct->safariEscapeFactor * 2, 20);
        else if (gBattleStruct->safariPkblThrowCounter)
            rate = max(gBattleStruct->safariEscapeFactor / 4, 1);
        else
            rate = gBattleStruct->safariEscapeFactor;
        *flees = (u8)(Random() % 100) < rate * 5;
    }
    else
    {
        u8 stage = min(gBattleStruct->safariEscapeFactor, STAGE_MAX);
        rate = (rules == SAFARI_JOHTO ? sHgssFlee : sPlatinumFlee)[Dex()];
        rate = rate * sStage[stage][0] / sStage[stage][1];
        *flees = Random() % 255 <= rate;
    }
    return TRUE;
}

// The SAFARI BALL's catch rate (battle_script_commands.c Cmd_handleballthrow)
u16 MP_Safari_CatchRate(u16 species)
{
    u8 stage;
    switch (Rules())
    {
    case SAFARI_JOHTO:
    case SAFARI_SINNOH:
        stage = min(gBattleStruct->safariCatchFactor, STAGE_MAX);
        return gSpeciesInfo[species].catchRate * sStage[stage][0] / sStage[stage][1];
    default:   // (HOENN's and KANTO's: the catch factor)
        return gBattleStruct->safariCatchFactor * 1275 / 100;
    }
}

// STRINGID_MP_SAFARI / _2 (battle_message.c)
const u8 *MP_Safari_Text(u8 n)
{
    static const u8 sNone[] = _("");
    return n < 2 && sMsg[n] != NULL ? sMsg[n] : sNone;
}
