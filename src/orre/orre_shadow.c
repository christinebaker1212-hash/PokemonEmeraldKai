// Moemon Kai: Shadow Pokémon (docs/SHADOW_POKEMON.md): Colosseum's table and rules (src/data/orre_shadow.h, from the
// game's own tables by tools/orre/shadow_data.py) and each Shadow Pokémon's state, kept in "<save>.orre" with
// Colosseum's story flags (src/orre/orre_story.c): saves never change layout. A Shadow Pokémon is known by its
// personality and Original Trainer ID (as the Garden's records are).
//
// The heart gauge is Colosseum's "dark points" (DP), kept in hundredths as the game keeps them (status 0xC5 = DP * 100):
//   a drop (pokemon_range_8011F5FC.c pokemonAddDpFormPokemonDpFilterId): DP += source * kake / waru by the nature's
//     rate for that source (scents times their strength), never below 0; ORRE_DP_EMPTY empties it
//   its level (pokemon_range_8011F77C.c pokemonGetDarkPokemonLevel): DP / the gauge's size >= 100% 0, >= 80% 1,
//     >= 60% 2, >= 40% 3, >= 20% 4, > 0 5, else 6 (open: ready to be purified)
//   steps (field_exact_801ED3B8.c): each Shadow Pokémon in the party counts its steps, and on the 257th the walking
//     drop is taken and the count starts again; the day care's the same, with the day care's drop
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "string_util.h"
#include "constants/characters.h"
#include "pokemon.h"
#include "orre.h"
#include "orre_shadow.h"
#include "orre_pda.h"
#include "orre_shadow_life.h"
#include "mp_garden.h"
#include "mp_region.h"
#include "battle.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/battle_gen4.h"
#include "battle_controllers.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "random.h"
#include "o3d.h"
#include "battle_anim.h"
#include "util.h"
#include "pokedex.h"
#include "item.h"
#include "pokemon_storage_system.h"
#include "mp.h"
#include "aw_file.h"   // (sidecars written in the background: src/platform/aw_file.c)

void MPNet_Log(const char *fmt, ...);
extern char gPlatformSavePath[];

#include "../data/orre_shadow.h"
#include "../data/orre_shadow_modern.h"   // (decision 5: the newer generations' Shadow Pokémon)
#include "../data/orre_shadow_palettes.h"

#define ORRE_MAGIC 0x4552524F   // "ORRE"
#define ORRE_FORMAT 2   // 2: the story flags as Colosseum keeps them (orre_story.c); 1: one bit a number
#define MAX_RECS 128
#define STEPS_PER_DROP 0x100

// a Shadow Pokémon's state (written as it is: the sidecar's records)
struct OrreShadowRec
{
    u32 personality, otId;
    u8 id;              // Colosseum's Shadow id
    u8 flags;           // REC_HYPER: in Hyper Mode
    u16 steps;          // toward the next step drop
    s32 dp;             // the heart gauge, hundredths of DP
    u32 storedExp;      // EXP earned while Shadow, given back when purified
    u16 gauge;          // the gauge's size (DP)
    u8 traits[6];       // (the A-Life's dark traits: docs/SHADOW_POKEMON.md "In the A-Life")
    u32 battle;         // the battle its battling drop was last taken in (not kept between runs: sBattle starts at 0)
};

#define REC_HYPER 1
#define REC_ENEMY 2     // an opponent's Shadow Pokémon in this battle (never saved; a snag makes it the player's)
#define REC_CALLED 4    // RUI has called it out this battle (Orre_Shadow_AuraCall)
#define REC_FRESH 8     // made for the battle about to start (kept by that battle's start: PurgeEnemies)

u8 MP_CatchBattler(void);   // battle_script_commands.c
static struct OrreShadowRec sRecs[MAX_RECS];
static u16 sRecCount;

// What Colosseum keeps of each Shadow Pokémon from the first time it's met (darkPokemonSaveSet8, its story flags):
// who it is, the same whenever it's met again, and whether it was called out, snagged, purified
struct OrreMet
{
    u8 id, flags;
    u8 ivs[NUM_STATS];
    u32 personality;
};
#define MET_KNOWN 1      // its personality and IVs are kept
#define MET_CALLED 2     // RUI has pointed it out once
#define MET_SNAGGED 4
#define MET_PURIFIED 8
#define MET_SEEN 16      // it has stood on the field
#define MAX_MET 200
#define MAIL_MAGIC 0x3149414D   // "MAI1": the P·DA's mailbox (orre_mail.c), 32 bytes after its count
#define MET_MAGIC 0x3154454D   // "MET1"
#define PDA_MAGIC 0x31414450   // "PDA1": what the P·DA keeps (orre_pda.c), its size after it
static struct OrreMet sMet[MAX_MET];
static u16 sMetCount;

static struct OrreMet *Met(u8 id, bool8 make)
{
    u32 i;
    for (i = 0; i < sMetCount; i++)
        if (sMet[i].id == id)
            return &sMet[i];
    if (!make || sMetCount == MAX_MET)
        return NULL;
    memset(&sMet[sMetCount], 0, sizeof(sMet[0]));
    sMet[sMetCount].id = id;
    return &sMet[sMetCount++];
}

// ---- Colosseum's table

u8 Orre_Shadow_Count(void)
{
    return ARRAY_COUNT(sOrreShadows);
}

const struct OrreShadowMon *Orre_Shadow_DataAt(u8 index)
{
    return index < ARRAY_COUNT(sOrreShadows) ? &sOrreShadows[index] : NULL;
}

const struct OrreShadowMon *Orre_Shadow_Data(u8 id)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sOrreShadows); i++)
        if (sOrreShadows[i].id == id)
            return &sOrreShadows[i];
    for (i = 0; i < ARRAY_COUNT(sOrreShadowsModern); i++)
        if (sOrreShadowsModern[i].id == id)
            return &sOrreShadowsModern[i];
    return NULL;
}

// ---- its states, in Colosseum's story flags too (battle_range_801ED640.c)

static void ToStory(const struct OrreMet *m)
{
    const struct OrreShadowMon *data = Orre_Shadow_Data(m->id);
    if (data == NULL)
        return;
    if ((m->flags & (MET_SEEN | MET_SNAGGED)) && data->flags[0])
        Orre_SetFlag(data->flags[0], TRUE);
    if ((m->flags & MET_SEEN) && data->flags[4])
        Orre_SetFlag(data->flags[4], TRUE);
    if ((m->flags & MET_SNAGGED) && data->flags[2])
        Orre_SetFlag(data->flags[2], TRUE);
    if ((m->flags & MET_PURIFIED) && data->flags[3])
        Orre_SetFlag(data->flags[3], TRUE);
}

static void MetFlag(u8 id, u8 flag)
{
    struct OrreMet *m = Met(id, TRUE);
    if (m == NULL)
        return;
    if ((m->flags | flag) != m->flags && (flag & (MET_SEEN | MET_SNAGGED | MET_PURIFIED)))
        Orre_Pda_ShadowKnown(id);
    m->flags |= flag;
    ToStory(m);
}

void Orre_Shadow_StatesToStory(void)
{
    u32 i;
    for (i = 0; i < sMetCount; i++)
        ToStory(&sMet[i]);
}

u8 Orre_Shadow_CountOf(u8 what)
{
    u32 i, k;
    u8 n = 0;
    for (i = 0; i < sMetCount; i++)
        if (sMet[i].flags & (what ? MET_PURIFIED : MET_SNAGGED | MET_PURIFIED))
            for (k = 0; k < ARRAY_COUNT(sOrreShadows); k++)
                n += sOrreShadows[k].id == sMet[i].id;
    return n;
}

// (the P·DA's Snag List)
bool8 Orre_Shadow_Known(u8 id, u8 *flags, bool8 *who, u32 *personality)
{
    struct OrreMet *m = Met(id, FALSE);
    if (m == NULL)
        return FALSE;
    *flags = (m->flags & MET_SNAGGED ? 1 : 0) | (m->flags & MET_PURIFIED ? 2 : 0) | (m->flags & MET_SEEN ? 4 : 0);
    *who = (m->flags & MET_KNOWN) != 0;
    *personality = m->personality;
    return TRUE;
}

bool8 Orre_Shadow_IsSnagged(u8 id)
{
    struct OrreMet *m = Met(id, FALSE);
    return m != NULL && (m->flags & MET_SNAGGED);
}

void Orre_Shadow_SetState(u8 id, u8 value)
{
    const struct OrreShadowMon *data = Orre_Shadow_Data(id);
    if (data == NULL)
        return;
    if (data->flags[0])
        Orre_SetFlag(data->flags[0], TRUE);
    if (data->flags[5])
    {
        if (Orre_FlagValue(data->flags[5]) != value)
            Orre_Pda_ShadowKnown(id);
        Orre_SetFlagValue(data->flags[5], value);
    }
}

// ... as it was last set (darkPokemonGetFlag1C)
u8 Orre_Shadow_State(u8 id)
{
    const struct OrreShadowMon *data = Orre_Shadow_Data(id);
    return data != NULL && data->flags[5] ? Orre_FlagValue(data->flags[5]) : 0;
}

// ---- the records

static struct OrreShadowRec *Find(u32 personality, u32 otId)
{
    u32 i;
    for (i = 0; i < sRecCount; i++)
        if (sRecs[i].personality == personality && sRecs[i].otId == otId)
            return &sRecs[i];
    return NULL;
}

static struct OrreShadowRec *RecOfBox(struct BoxPokemon *box)
{
    if (box == NULL || GetBoxMonData(box, MON_DATA_SPECIES) == SPECIES_NONE)
        return NULL;
    return Find(GetBoxMonData(box, MON_DATA_PERSONALITY), GetBoxMonData(box, MON_DATA_OT_ID));
}

static struct OrreShadowRec *RecOf(struct Pokemon *mon)
{
    return mon ? RecOfBox(&mon->box) : NULL;
}

bool8 Orre_Shadow_IsKey(u32 otId, u32 personality)
{
    return sRecCount != 0 && Find(personality, otId) != NULL;
}

bool8 Orre_Shadow_Recolor(u16 *pal, u16 species, bool8 pokemonArt)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sOrreShadowPalettes); i++)
        if (sOrreShadowPalettes[i].species == species)
        {
            memcpy(pal + 1, (pokemonArt ? sOrreShadowPalettes[i].pokemon : sOrreShadowPalettes[i].moe) + 1, 15 * sizeof(u16));
            return TRUE;
        }
    return FALSE;
}

bool8 Orre_Shadow_IsBox(struct BoxPokemon *box)
{
    return RecOfBox(box) != NULL;
}

bool8 Orre_Shadow_Is(struct Pokemon *mon)
{
    return RecOf(mon) != NULL;
}

u8 Orre_Shadow_Id(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    return r ? r->id : 0;
}

bool8 Orre_Shadow_Make(struct Pokemon *mon, u8 id)
{
    const struct OrreShadowMon *data = Orre_Shadow_Data(id);
    struct OrreShadowRec *r;
    if (data == NULL || mon == NULL || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;
    if ((r = RecOf(mon)) == NULL)
    {
        if (sRecCount == MAX_RECS)
            return FALSE;
        r = &sRecs[sRecCount++];
    }
    memset(r, 0, sizeof(*r));
    r->personality = GetMonData(mon, MON_DATA_PERSONALITY);
    r->otId = GetMonData(mon, MON_DATA_OT_ID);
    r->id = id;
    r->gauge = data->gauge;
    r->dp = data->gauge * 100;   // (closed: the gauge full)
    MPNet_Log("shadow: Shadow %u (species %u) made, gauge %u", id, data->species, data->gauge);
    return TRUE;
}

void Orre_Shadow_Purified(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    if (r == NULL)
        return;
    MPNet_Log("shadow: Shadow %u purified", r->id);
    MetFlag(r->id, MET_SNAGGED | MET_PURIFIED);
    *r = sRecs[--sRecCount];
    Orre_ShadowLife_Purified(mon);   // (its JOURNAL)
}

// ---- the heart gauge

static u8 LevelOf(const struct OrreShadowRec *r)
{
    float level;
    if (r == NULL)
        return ORRE_SHADOW_NONE;
    if (r->dp <= 0)
        return ORRE_SHADOW_OPEN;
    level = 100.0f * (r->dp / 100.0f) / (r->gauge ? r->gauge : 1);
    if (level >= 100.0f)
        return 0;
    if (level >= 80.0f)
        return 1;
    if (level >= 60.0f)
        return 2;
    if (level >= 40.0f)
        return 3;
    if (level >= 20.0f)
        return 4;
    return 5;
}

u8 Orre_Shadow_Level(struct Pokemon *mon)
{
    return LevelOf(RecOf(mon));
}

u8 Orre_Shadow_LevelKey(u32 otId, u32 personality)
{
    u32 i;
    for (i = 0; i < sRecCount; i++)
        if (sRecs[i].personality == personality && sRecs[i].otId == otId)
            return LevelOf(&sRecs[i]);
    return ORRE_SHADOW_NONE;
}

bool8 Orre_Shadow_IsLifeKey(u32 key)
{
    u32 i;
    for (i = 0; i < sRecCount; i++)
        if (MP_Life_MonKey(sRecs[i].personality, sRecs[i].otId) == key)
            return TRUE;
    return FALSE;
}

s32 Orre_Shadow_Dp(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    return r ? r->dp : -1;
}

u8 Orre_Shadow_Gauge(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    return r ? r->gauge : 0;
}

static void DropRec(struct OrreShadowRec *r, u8 nature, u8 source, u8 strength)
{
    float dp, now;
    const u8 *rate;
    if (r == NULL || source >= ARRAY_COUNT(sOrreDpSource) || nature >= ARRAY_COUNT(sOrreShadowNatures))
        return;
    if (source == ORRE_DP_EMPTY)
    {
        r->dp = 0;
        return;
    }
    dp = (float)sOrreDpSource[source];
    if (source == ORRE_DP_SCENT)
        dp *= (float)strength;
    rate = sOrreDpRate[sOrreShadowNatures[nature].rate[source] < ARRAY_COUNT(sOrreDpRate) ? sOrreShadowNatures[nature].rate[source] : 1];
    if (rate[1] == 0)
        return;
    dp = dp * (float)rate[0] / (float)rate[1];
    now = r->dp / 100.0f + dp;
    if (now < 0.0f)
        now = 0.0f;
    r->dp = (s32)(100.0f * now);
}

void Orre_Shadow_Drop(struct Pokemon *mon, u8 source, u8 strength)
{
    struct OrreShadowRec *r = RecOf(mon);
    if (r)
        DropRec(r, GetNature(mon), source, strength);
}

u8 Orre_Shadow_HyperChance(struct Pokemon *mon)
{
    u8 level = Orre_Shadow_Level(mon);
    return level <= ORRE_SHADOW_OPEN ? sOrreShadowNatures[GetNature(mon)].hyperMode[level] : 0;
}

u8 Orre_Shadow_CallChance(struct Pokemon *mon)
{
    u8 level = Orre_Shadow_Level(mon);
    return level <= ORRE_SHADOW_OPEN ? sOrreShadowNatures[GetNature(mon)].call[level] : 0;
}

// a step: field_exact_801ED3B8.c's counts (the party's walking, the day care's)
static void StepRec(struct OrreShadowRec *r, u8 nature, u8 source)
{
    if (r == NULL || r->dp <= 0)
        return;
    if (r->steps >= STEPS_PER_DROP)
    {
        DropRec(r, nature, source, 0);
        r->steps = 0;
    }
    else
        r->steps++;
}

void Orre_Shadow_Step(void)
{
    u32 i;
    if (sRecCount == 0)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG))
            // (decision 7, 2026-11-15: time in the MOéMON GARDEN opens the gauge at the day care's rate, Colosseum's
            // source 3, in the walking steps' place: the party lives there freely)
            StepRec(RecOf(mon), GetNature(mon), MP_Garden_IsHere() ? ORRE_DP_DAYCARE : ORRE_DP_WALK);
    }
    for (i = 0; i < DAYCARE_MON_COUNT; i++)
    {
        struct BoxPokemon *box = &gSaveBlock1Ptr->daycare.mons[i].mon;
        struct OrreShadowRec *r = RecOfBox(box);
        if (r)
            StepRec(r, GetNatureFromPersonality(r->personality), ORRE_DP_DAYCARE);
    }
    {
        // (AGATE's own: daycare.c)
        struct BoxPokemon *box;
        struct OrreShadowRec *r;
        if (MP_OrreDaycare_Has(&box) && (r = RecOfBox(box)) != NULL)
            StepRec(r, GetNatureFromPersonality(r->personality), ORRE_DP_DAYCARE);
    }
}

// HYPER MODE over (a SCENT, Colosseum's cologne: item_use.c): TRUE if it was in it
bool8 Orre_Shadow_EndHyper(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    if (r == NULL || !(r->flags & REC_HYPER))
        return FALSE;
    r->flags &= ~REC_HYPER;
    return TRUE;
}

// ---- in battle

const u8 gText_Orre_HiddenMove[] = _("????");

static const u8 sRevealLevel[MAX_MON_MOVES] = {0xFF, 2, 4, 5};   // (slot 0: SHADOW RUSH while Shadow)
static u32 sBattle;   // the battle under way (a record's drop is taken once per battle number)

bool8 Orre_Shadow_SlotHidden(struct Pokemon *mon, u8 slot)
{
    struct OrreShadowRec *r = RecOf(mon);
    return r != NULL && slot > 0 && slot < MAX_MON_MOVES && LevelOf(r) < sRevealLevel[slot];
}

bool8 Orre_Shadow_SlotOverlaid(struct Pokemon *mon, u8 slot)
{
    return Orre_Shadow_Is(mon) && (slot == 0 || Orre_Shadow_SlotHidden(mon, slot));
}

void Orre_Shadow_BattleMoves(struct Pokemon *mon, u16 *moves, u8 *pp)
{
    u8 i;
    if (!Orre_Shadow_Is(mon))
        return;
    moves[0] = MOVE_SHADOW_RUSH;
    pp[0] = gBattleMoves[MOVE_SHADOW_RUSH].pp;
    for (i = 1; i < MAX_MON_MOVES; i++)
        if (Orre_Shadow_SlotHidden(mon, i))
            moves[i] = MOVE_NONE, pp[i] = 0;
}

static void PurgeEnemies(void)
{
    u32 i;
    // (the last battle's opponents go. A story trainer's team is built before its battle starts (orre_battle.c
    // SetTrainer): those records are this battle's, and stay. They went too until 2026-11-11, so every story
    // trainer's Shadow Pokémon fought as an ordinary one: no aura, only its four moves, no snag)
    for (i = 0; i < sRecCount; )
        if ((sRecs[i].flags & (REC_ENEMY | REC_FRESH)) == REC_ENEMY)
            sRecs[i] = sRecs[--sRecCount];
        else
            sRecs[i++].flags &= ~REC_FRESH;
}

void Orre_Shadow_BattleStart(void)
{
    u32 i;
    sBattle++;
    PurgeEnemies();   // (the last battle's opponents)
    for (i = 0; i < PARTY_SIZE; i++)   // (fainted: out of HYPER MODE)
    {
        struct OrreShadowRec *r = RecOf(&gPlayerParty[i]);
        if (r && GetMonData(&gPlayerParty[i], MON_DATA_HP) == 0)
            r->flags &= ~REC_HYPER;
    }
}

void Orre_Shadow_SentOut(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    if (r == NULL || r->battle == sBattle)
        return;
    r->battle = sBattle;
    DropRec(r, GetNature(mon), ORRE_DP_BATTLE, 0);
    MPNet_Log("shadow: Shadow %u sent out, gauge %d", r->id, r->dp);
}

bool8 Orre_Shadow_TakeExp(struct Pokemon *mon, u32 exp)
{
    struct OrreShadowRec *r = RecOf(mon);
    if (r == NULL)
        return FALSE;
    if (LevelOf(r) >= 3)
        r->storedExp = r->storedExp + exp < r->storedExp ? 0xFFFFFFFF : r->storedExp + exp;
    MPNet_Log("shadow: Shadow %u EXP %u (stored %u)", r->id, exp, r->storedExp);
    return TRUE;
}

u32 Orre_Shadow_StoredExp(struct Pokemon *mon)
{
    struct OrreShadowRec *r = RecOf(mon);
    return r ? r->storedExp : 0;
}

// ---- HYPER MODE and CALL: Colosseum's words (fight_common/fight.msg 0x7704-0x771D), its rules (fight_range_8022A504.c,
// fight_range_exact_8022DCB8.c, fight_range_80211A00.c, fight_seq.c)

enum { T_HYPER_ENTER, T_SELFISH, T_ATK_FOE, T_ATK_YOU, T_ATK_SELF, T_CONFUSED, T_ITEM_NOHOW, T_ITEM_NONE,
       T_CALL, T_CALL_RESPONDED, T_CALL_SENSES, T_CALL_IGNORING, T_CALL_NOT_LISTENING, T_CALL_FAILED, T_HYPER_STILL,
       T_SENSES, T_RETURNS, T_RETURN_NOHOW, T_WRONG_TARGET, T_AURA, T_CALL_BUILT, T_COUNT };
static const u8 sT_HyperEnter[] = _("{B_ATK_NAME_WITH_PREFIX}'s emotions rose to\na fever pitch!\pIt entered HYPER MODE!");
static const u8 sT_Selfish[] = _("{B_ATK_NAME_WITH_PREFIX} selfishly used\n{B_BUFF1} without orders!");
static const u8 sT_AtkFoe[] = _("{B_ATK_NAME_WITH_PREFIX} ignored orders and\nattacked the opposing trainer!");
static const u8 sT_AtkYou[] = _("Unbelievable!\n{B_ATK_NAME_WITH_PREFIX} ignored orders and\lattacked {B_PLAYER_NAME}!");
static const u8 sT_AtkSelf[] = _("{B_ATK_NAME_WITH_PREFIX} is in HYPER MODE!\nIt attacked itself!");
static const u8 sT_Confused[] = _("{B_ATK_NAME_WITH_PREFIX} is in HYPER MODE!\nIt's too confused to do anything!");
static const u8 sT_ItemNoHow[] = _("{B_ATK_NAME_WITH_PREFIX} tried to use its item\nwithout permission!\pBut it didn't know how!");
static const u8 sT_ItemNone[] = _("{B_ATK_NAME_WITH_PREFIX} tried to use its item\nwithout permission!\pBut it's not holding anything!");
static const u8 sT_Call[] = _("{B_PLAYER_NAME} called {B_ATK_NAME_WITH_PREFIX}!");
static const u8 sT_CallResponded[] = _("{B_ATK_NAME_WITH_PREFIX} eagerly responded to\nthe call!");
static const u8 sT_CallSenses[] = _("{B_ATK_NAME_WITH_PREFIX} came to its senses\nfrom the trainer's call!");
static const u8 sT_CallIgnoring[] = _("It's no good!\nIt's ignoring orders!");
static const u8 sT_CallNotListening[] = _("It's no good!\nIt's not listening!");
static const u8 sT_CallFailed[] = _("{B_ATK_NAME_WITH_PREFIX} failed to hear!");
// CALL's further answers (the user, 2026-11-11), in the battle's own words for them
static const u8 sT_CallAccuracy[] = _("{B_ATK_NAME_WITH_PREFIX}'s ACCURACY\nrose!");
static const u8 sT_CallConfusion[] = _("{B_ATK_NAME_WITH_PREFIX} snapped out of\nconfusion!");
static const u8 sT_CallPoison[] = _("{B_ATK_NAME_WITH_PREFIX} was cured of\nits poisoning.");
static const u8 sT_CallBurn[] = _("{B_ATK_NAME_WITH_PREFIX}'s burn was\nhealed.");
static const u8 sT_CallParalysis[] = _("{B_ATK_NAME_WITH_PREFIX} was cured of\nparalysis.");
static const u8 sT_CallFreeze[] = _("{B_ATK_NAME_WITH_PREFIX} was defrosted.");
static const u8 sT_HyperStill[] = _("{B_ATK_NAME_WITH_PREFIX} is in HYPER MODE!");          // (0x771C)
static const u8 sT_Senses[] = _("{B_ATK_NAME_WITH_PREFIX} came to its senses.");            // (0x771E)
static const u8 sT_Returns[] = _("{B_ATK_NAME_WITH_PREFIX} ignored orders and\nreturned to its BALL!");        // (0x7713)
static const u8 sT_ReturnNoHow[] = _("{B_ATK_NAME_WITH_PREFIX} tried to return to its\nBALL without permission!\pBut it doesn't know how!");   // (0x7714)
static const u8 *const sTexts[T_COUNT] = {sT_HyperEnter, sT_Selfish, sT_AtkFoe, sT_AtkYou, sT_AtkSelf, sT_Confused,
    sT_ItemNoHow, sT_ItemNone, sT_Call, sT_CallResponded, sT_CallSenses, sT_CallIgnoring, sT_CallNotListening, sT_CallFailed,
    sT_HyperStill, sT_Senses, sT_Returns, sT_ReturnNoHow, NULL};
static u8 sLine[2];
static const u8 *sWrongTarget;   // (RUI's words: Orre_Shadow_WrongSnag)
static u8 sAuraText[2][600];      // (RUI's words when a Shadow Pokémon comes out: Orre_Shadow_AuraCall)
static u8 sCallText[400];         // (CALL's answer, its lines joined: Orre_Shadow_Call)
static u8 Snagged(void);

const u8 gText_Orre_BattleMenuCall[] = _("FIGHT{CLEAR_TO 56}BAG\nMOéMON{CLEAR_TO 56}CALL");

const u8 *Orre_Shadow_BattleText(u8 line)
{
    if (sLine[line & 1] == T_WRONG_TARGET)
        return sWrongTarget;
    if (sLine[line & 1] == T_AURA)
        return sAuraText[line & 1];
    if (sLine[line & 1] == T_CALL_BUILT)
        return sCallText;
    return sTexts[sLine[line & 1] < T_COUNT ? sLine[line & 1] : 0];
}

// a battler's Shadow record: the player's own POKéMON in a battle of their own (co-op: the master doesn't know a
// partner's Shadow Pokémon yet)
static struct OrreShadowRec *BattlerRec(u8 battler)
{
    if (battler >= MAX_BATTLERS_COUNT || GetBattlerSide(battler) != B_SIDE_PLAYER || gMpCoopBattle)
        return NULL;
    return RecOf(&gPlayerParty[gBattlerPartyIndexes[battler]]);
}

bool8 Orre_Shadow_InHyper(u8 battler)
{
    struct OrreShadowRec *r = BattlerRec(battler);
    return r != NULL && (r->flags & REC_HYPER) && gBattleMons[battler].hp != 0;
}

u8 Orre_Shadow_BattleCommand(u8 mode)
{
    u8 atk = gBattlerAttacker;
    struct OrreShadowRec *r;
    switch (mode)
    {
    case ORRE_SNAGGED:
        return Snagged();
    case ORRE_HYPER_ROLL:   // (fight_range_exact_8022DCB8.c: not asleep, not already in it, the nature's chance)
        r = BattlerRec(atk);
        if (r == NULL || gCurrentMove != MOVE_SHADOW_RUSH || gBattleMons[atk].hp == 0 || (r->flags & REC_HYPER)
         || (gBattleMons[atk].status1 & STATUS1_SLEEP))
            return 0;
        if (Random() % 100 >= Orre_Shadow_HyperChance(&gPlayerParty[gBattlerPartyIndexes[atk]]))
            return 0;
        r->flags |= REC_HYPER;
        sLine[0] = T_HYPER_ENTER;
        Orre_Aura_Burst(atk, ORRE_AURA_HYPER);
        MPNet_Log("shadow: Shadow %u entered HYPER MODE", r->id);
        return 1;
    }
    return 0;
}

bool8 Orre_Shadow_HyperCrit(void)
{
    return gCurrentMove == MOVE_SHADOW_RUSH && Orre_Shadow_InHyper(gBattlerAttacker) && Random() % 100 < 90;
}

u8 Orre_Shadow_HyperDisobedience(void)
{
    u8 atk = gBattlerAttacker, k, roll, sum = 0, way = 0xFF;
    struct OrreShadowRec *r = BattlerRec(atk);
    struct Pokemon *mon;
    const u8 *chance;
    if (r == NULL)
        return 0xFF;
    if (!(r->flags & REC_HYPER) || gBattleMons[atk].hp == 0 || gCurrentMove == MOVE_SHADOW_RUSH)
        return DISOBEDIENCE_OBEDIENT;   // (a Shadow Pokémon out of HYPER MODE obeys; SHADOW RUSH always)
    mon = &gPlayerParty[gBattlerPartyIndexes[atk]];
    chance = sOrreShadowNatures[GetNature(mon)].disobey;
    roll = Random() % 100;
    for (k = 0; k < 7 && way == 0xFF; k++)
        if (roll < (sum += chance[k]))
            way = k;
    if (way == 0xFF)
        return DISOBEDIENCE_OBEDIENT;
    MPNet_Log("shadow: Shadow %u in HYPER MODE ignores orders (way %u)", r->id, way);
    Orre_Aura_Burst(atk, ORRE_AURA_HYPER);
    if (way == 0)
    {
        // a usable move of its own choosing (not one it can't use now, not a hidden one), else too confused to act
        u8 pick[MAX_MON_MOVES], n = 0, limits = CheckMoveLimitations(atk, 0, MOVE_LIMITATIONS_ALL);
        for (k = 0; k < MAX_MON_MOVES; k++)
            if (gBattleMons[atk].moves[k] != MOVE_NONE && !(limits & gBitTable[k]))
                pick[n++] = k;
        if (n)
        {
            gCurrMovePos = gChosenMovePos = pick[Random() % n];
            gCalledMove = gBattleMons[atk].moves[gCurrMovePos];
            PREPARE_MOVE_BUFFER(gBattleTextBuff1, gCalledMove);
            sLine[0] = T_SELFISH;
            gBattlescriptCurrInstr = BattleScript_OrreHyperOwnMove;
            gBattlerTarget = GetMoveTarget(gCalledMove, NO_TARGET_OVERRIDE);
            gHitMarker |= HITMARKER_DISOBEDIENT_MOVE;
            return DISOBEDIENCE_OTHER;
        }
        way = 4;
    }
    if (way == 3)
    {
        // a blow to itself (fightSeqCalcDamage at power 40, as confusion's)
        gBattleMoveDamage = CalculateBaseDamage(&gBattleMons[atk], &gBattleMons[atk], MOVE_POUND, 0, 40, 0, atk, atk);
        gBattlerTarget = atk;
        sLine[0] = T_ATK_SELF;
        gBattlescriptCurrInstr = BattleScript_OrreHyperHitsItself;
        gHitMarker |= HITMARKER_UNABLE_TO_USE_MOVE;
        return DISOBEDIENCE_OTHER;
    }
    if (way == 6)
    {
        // back to its BALL: another comes out in its place, if there is one
        sLine[0] = T_RETURNS, sLine[1] = T_RETURN_NOHOW;
        gBattlescriptCurrInstr = BattleScript_OrreHyperReturns;
        gHitMarker |= HITMARKER_UNABLE_TO_USE_MOVE;
        return DISOBEDIENCE_OTHER;
    }
    sLine[0] = way == 1 ? T_ATK_FOE : way == 2 ? T_ATK_YOU : way == 4 ? T_CONFUSED
             : gBattleMons[atk].item == ITEM_NONE ? T_ITEM_NONE : T_ITEM_NOHOW;
    gBattlescriptCurrInstr = BattleScript_OrreHyperIgnored;
    return DISOBEDIENCE_IGNORED;
}

// Items in battle: one in HYPER MODE takes none (0x770B)
const u8 *Orre_Shadow_ItemRefusal(struct Pokemon *mon)
{
    static const u8 sText[] = _("{STR_VAR_1} is in HYPER MODE!\nIt won't accept an item!{PAUSE_UNTIL_PRESS}");
    struct OrreShadowRec *r = RecOf(mon);
    if (r == NULL || !(r->flags & REC_HYPER) || GetMonData(mon, MON_DATA_HP) == 0)
        return NULL;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    gStringVar1[POKEMON_NAME_LENGTH] = EOS;
    StringExpandPlaceholders(gStringVar4, sText);
    return gStringVar4;
}

// A snag that failed, by the ball's shakes: Colosseum's words (0x7720, 0x7718-0x771A)
const u8 *Orre_Shadow_BreakFree(u8 shakes)
{
    static const u16 sWords[] = {0x7720, 0x7718, 0x7719, 0x771A};
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || shakes >= ARRAY_COUNT(sWords) || !Orre_Shadow_Snaggable(MP_CatchBattler()))
        return NULL;
    StringExpandPlaceholders(sAuraText[0], Orre_Text(sWords[shakes]));
    return sAuraText[0];
}

// ---- the opponents' Shadow Pokémon and snagging (docs/SHADOW_POKEMON.md "S4")

static u8 sPendingFoe[PARTY_SIZE];   // `mp shadow foe SLOT ID`: the next trainer battle's (tests, until ORRE's trainers)

static bool8 MakeEnemyAt(struct Pokemon *mon, u8 id, u8 levelOver, u16 gaugeOver);

bool8 Orre_Shadow_MakeEnemy(struct Pokemon *mon, u8 id)
{
    return MakeEnemyAt(mon, id, 0, 0);
}

// decision 5 (docs/SHADOW_POKEMON.md, 2026-11-15): from GENERATION 4 a Cipher trainer whose team holds a Shadow
// Pokémon has one more, of a newer generation (src/data/orre_shadow_modern.h): which one the trainer's KEY picks, the
// same each time (its generation from 4 to the GENERATION, then its place in that generation's list), at LEVEL with a
// gauge of GAUGE (the trainer's own Shadow Pokémon's). FALSE at GENERATION 3 (Colosseum's 48 alone) or for one the
// GENERATION doesn't allow
bool8 Orre_Shadow_MakeModernEnemy(struct Pokemon *mon, u16 key, u8 level, u16 gauge)
{
    u8 gen = MP_Gen_Cap(REGION_HOENN), pick, first = 0, i;
    u32 h = key * 2654435761u;
    if (gen < 4)
        return FALSE;
    pick = 4 + (h >> 8) % (min(gen, 9) - 3);
    for (i = 4; i < pick; i++)
        first += sOrreShadowsModernCount[i - 4];
    i = first + (h >> 16) % sOrreShadowsModernCount[pick - 4];
    if (!MP_Gen_Allowed(sOrreShadowsModern[i].species) || Orre_Shadow_IsSnagged(sOrreShadowsModern[i].id))
        return FALSE;
    Orre_Pda_ShadowTrainer(sOrreShadowsModern[i].id, key);
    return MakeEnemyAt(mon, sOrreShadowsModern[i].id, level, gauge);
}

static bool8 MakeEnemyAt(struct Pokemon *mon, u8 id, u8 levelOver, u16 gaugeOver)
{
    const struct OrreShadowMon *data = Orre_Shadow_Data(id);
    struct OrreShadowRec *r;
    u32 otId, personality;
    struct OrreMet *met = Met(id, TRUE);   // (who it is, kept from the first time: Colosseum's darkPokemonSaveSet8)
    u8 i, iv, nature;
    u16 ev;
    if (data == NULL || mon == NULL)
        return FALSE;
    // Colosseum's own Pokémon (its trainer Pokémon table's row): species, level, nature, IVs, EVs, moves, friendship,
    // Ability slot; the trainer's OT kept
    otId = GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE ? GetMonData(mon, MON_DATA_OT_ID) : Random32();
    nature = data->nature < NUM_NATURES ? data->nature : Random() % NUM_NATURES;
    do
        personality = Random32();
    while (GetNatureFromPersonality(personality) != nature);
    if (met && (met->flags & MET_KNOWN))
        personality = met->personality;
    // (made with the trainer's OT ID: it's part of the data's key, so it can't be changed after)
    CreateMon(mon, data->species, levelOver ? levelOver : data->level, USE_RANDOM_IVS, TRUE, personality, OT_ID_PRESET, otId);
    for (i = 0; i < NUM_STATS; i++)
    {
        iv = data->ivs[i] > MAX_PER_STAT_IVS ? MAX_PER_STAT_IVS : data->ivs[i];
        if (met && (met->flags & MET_KNOWN))
            iv = met->ivs[i];
        else if (met)
            met->ivs[i] = iv = data->ivs[i] > MAX_PER_STAT_IVS ? Random() % (MAX_PER_STAT_IVS + 1) : iv;
        SetMonData(mon, MON_DATA_HP_IV + i, &iv);
        ev = data->evs[i] > 255 ? 255 : data->evs[i];
        SetMonData(mon, MON_DATA_HP_EV + i, &ev);
    }
    if (met && !(met->flags & MET_KNOWN))
        met->personality = personality, met->flags |= MET_KNOWN;
    if (data->moves[0] != MOVE_NONE)   // (a newer generation's row: the moves its level gives it)
        for (i = 0; i < MAX_MON_MOVES; i++)
            SetMonMoveSlot(mon, data->moves[i] < MOVES_COUNT ? data->moves[i] : MOVE_NONE, i);
    if (data->ability <= 1)   // (255: its personality's, as any POKeMON's)
    {
        iv = data->ability;
        SetMonData(mon, MON_DATA_ABILITY_NUM, &iv);
    }
    iv = data->friendship < 0 ? 0 : data->friendship > 255 ? 255 : data->friendship;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &iv);
    CalculateMonStats(mon);
    if (!Orre_Shadow_Make(mon, id) || (r = RecOf(mon)) == NULL)
        return FALSE;
    if (gaugeOver)
        r->gauge = gaugeOver, r->dp = gaugeOver * 100;
    r->flags |= REC_ENEMY | REC_FRESH;
    return TRUE;
}

void Orre_Shadow_EnemyParty(void)
{
    u8 i;
    for (i = 0; i < PARTY_SIZE; i++)
        if (sPendingFoe[i])
        {
            if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER) && Orre_Shadow_MakeEnemy(&gEnemyParty[i], sPendingFoe[i]))
                MPNet_Log("shadow: the opponent's POKéMON %u is Shadow %u", i, sPendingFoe[i]);
            sPendingFoe[i] = 0;
        }
}

static struct OrreShadowRec *EnemyRec(u8 battler)
{
    struct OrreShadowRec *r;
    if (battler >= MAX_BATTLERS_COUNT || GetBattlerSide(battler) != B_SIDE_OPPONENT)
        return NULL;
    r = RecOf(&gEnemyParty[gBattlerPartyIndexes[battler]]);
    return r != NULL && (r->flags & REC_ENEMY) ? r : NULL;
}

// decisions 2 and 3 (docs/SHADOW_POKEMON.md): a Shadow Pokémon battles only ORRE's own battles (co-op story battles
// too), never outside ORRE, in PvP / link battles or a facility (MP_Gen_SealedMon: it can't be sent out)
bool8 Orre_Shadow_Barred(struct Pokemon *mon)
{
    if (!gMain.inBattle || !Orre_Shadow_Is(mon))
        return FALSE;
    if (!O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup))
        return TRUE;
    return (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK | BATTLE_TYPE_FRONTIER)) && !gMpCoopBattle;
}

bool8 Orre_Shadow_PartyHasShadow(void)
{
    u8 i;
    for (i = 0; i < PARTY_SIZE; i++)
        if (Orre_Shadow_Is(&gPlayerParty[i]))
            return TRUE;
    return FALSE;
}

bool8 Orre_Shadow_HasSnagMachine(void)
{
    return Orre_Flag(ORRE_FLAG_SNAG_MACHINE);
}

bool8 Orre_Shadow_Snaggable(u8 battler)
{
    return (gBattleTypeFlags & BATTLE_TYPE_TRAINER) && Orre_Shadow_HasSnagMachine() && EnemyRec(battler) != NULL
        && gBattleMons[battler].hp != 0 && !(gAbsentBattlerFlags & gBitTable[battler])   // (one that fainted isn't there to snag)
        && !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK));
}

u8 Orre_Shadow_SnagRate(u8 battler)
{
    struct OrreShadowRec *r = EnemyRec(battler);
    const struct OrreShadowMon *data = r ? Orre_Shadow_Data(r->id) : NULL;
    return data && data->catchRate ? data->catchRate : gSpeciesInfo[gBattleMons[battler].species].catchRate;
}

// RUI sees an opponent's Shadow Pokémon come out (Colosseum's fight code, the decomp's fight_range_exact_8022DCB8.c:
// the first time each comes out, with RUI along): in the first such battle (Colosseum's battle 17: TRUDLY in the
// Mayor's house) "It's that one! That POKéMON! ... I can see a black aura coming from it." and "...Get that POKéMON
// back from the bad guys!" (0x7729, 0x772A); after it "Oh! PLAYER! There's a POKéMON with a black aura!" (0x7717)
// until flag 0x9A0, then "Oh! There's a SHADOW POKéMON!" (0x770A). Colosseum's own words (orre_text.c), their
// field placeholders filled in here (a battle's are other codes). TRUE: its script was pushed (the caller comes back)
bool8 Orre_Shadow_AuraCall(u8 battler)
{
    struct OrreShadowRec *r;
    bool8 first;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
     || (r = EnemyRec(battler)) == NULL || (r->flags & REC_CALLED) || gBattleMons[battler].hp == 0)
        return FALSE;
    r->flags |= REC_CALLED;
    MetFlag(r->id, MET_SEEN);
    Orre_Pda_ShadowAt(r->id);
    {
        // (she points each one out once, the first time it's ever met)
        struct OrreMet *m = Met(r->id, TRUE);
        if (m == NULL || (m->flags & MET_CALLED))
            return FALSE;
    }
    if (!Orre_Flag(ORRE_FLAG_RUI_FOLLOWS) || !O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup))
        return FALSE;
    MetFlag(r->id, MET_CALLED);
    first = Orre_BattleCurrent() == 17;
    StringExpandPlaceholders(sAuraText[0], Orre_Text(first ? 0x7729 : Orre_Flag(0x9A0) ? 0x770A : 0x7717));
    sLine[0] = T_AURA;
    if (first)
    {
        u8 *end;
        u16 ball;
        StringExpandPlaceholders(sAuraText[1], Orre_Text(0x772A));
        for (ball = FIRST_BALL; ball <= LAST_BALL && !CheckBagHasItem(ball, 1); ball++)
            ;
        if (ball > LAST_BALL)
        {
            end = sAuraText[1] + StringLength(sAuraText[1]);   // ("Why don't you have any POKe BALLS with you?")
            *end++ = CHAR_PROMPT_CLEAR;
            StringExpandPlaceholders(end, Orre_Text(0x772B));
        }
        sLine[1] = T_AURA;
    }
    gBattleScripting.battler = battler;
    BattleScriptPushCursorAndCallback(first ? BattleScript_OrreAuraCallFirst : BattleScript_OrreAuraCall);
    MPNet_Log("shadow: RUI calls out Shadow %u (battler %u%s)", r->id, battler, first ? ", the first" : "");
    return TRUE;
}

// a ball thrown at a trainer's POKéMON that isn't Shadow, with the SNAG MACHINE: RUI's words (fight_menu.c: 0x7716
// before flag 0x99F, else 0x7702); NULL: the usual "The TRAINER blocked the BALL!"
// (Colosseum's own lines from ORRE's text: they carry Kai's word for the creatures, which OPTIONS > CREATURES swaps as
// it's shown. Written out here they said POKéMON whatever the option: the user, 2026-11-11)
bool8 Orre_Shadow_WrongSnag(void)
{
    if (!Orre_Shadow_HasSnagMachine() || !O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup))
        return FALSE;
    StringExpandPlaceholders(sAuraText[0], Orre_Text(Orre_Flag(0x99F) ? 0x7702 : 0x7716));
    sWrongTarget = sAuraText[0];
    sLine[0] = T_WRONG_TARGET;
    return TRUE;
}

// a ball chosen in the BAG in ORRE's trainer battle, with the SNAG MACHINE, while no Shadow Pokémon stands on the
// other side: Colosseum never throws it (fight_menu.c: RUI's line, and the player chooses again), so the ball and the
// turn aren't spent. NULL: it can be thrown (a Shadow Pokémon is out to snag, or it's not that kind of battle)
const u8 *Orre_Shadow_BallRefusal(void)
{
    u8 b;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || gMpCoopWild)
        return NULL;
    for (b = 0; b < gBattlersCount; b++)
        if (GetBattlerSide(b) == B_SIDE_OPPONENT && Orre_Shadow_Snaggable(b))
            return NULL;
    return Orre_Shadow_WrongSnag() ? sWrongTarget : NULL;
}

// the snag done (the battle script's ORRE_SNAGGED, after givecaughtmon gave it to the player): its record becomes the
// player's (its OT is the player's now), the POKéDEX knows it, and it leaves the battle as if it had fainted (no EXP:
// the catch's was given), so the trainer sends out the next one or has lost. TRUE: it went into the party (no PC line)
static u8 Snagged(void)
{
    u8 target = MP_CatchBattler();   // (the one the ball was thrown at: gBattlerTarget has moved on by now)
    struct Pokemon *mon = &gEnemyParty[gBattlerPartyIndexes[target]];
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY), i;
    u16 zero = 0, species = GetMonData(mon, MON_DATA_SPECIES);
    bool8 toParty = gBattleCommunication[MULTISTRING_CHOOSER] == 0xFF;
    for (i = 0; i < sRecCount; i++)
        if ((sRecs[i].flags & REC_ENEMY) && sRecs[i].personality == personality)
        {
            sRecs[i].flags &= ~(REC_ENEMY | REC_CALLED | REC_FRESH);
            sRecs[i].otId = GetMonData(mon, MON_DATA_OT_ID);
            MPNet_Log("shadow: Shadow %u snagged (%s)", sRecs[i].id, toParty ? "party" : "PC");
            MetFlag(sRecs[i].id, MET_SEEN | MET_SNAGGED);
            Orre_Pda_ShadowAt(sRecs[i].id);
            Orre_Pda_Met(species);
            {
                // (its "snagged" story flag, as Colosseum's battle sets it (the Shadow table's + 0x12): the story asks it
                // after the battle. PHENAC's MAKUHITA, 0x84E: without it TRUDLY said it was knocked out, the user 2026-11-11)
                const struct OrreShadowMon *data = Orre_Shadow_Data(sRecs[i].id);
                if (data != NULL && data->flags[2] != 0)
                    Orre_SetFlag(data->flags[2], TRUE);
            }
            break;
        }
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_SEEN);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
    gBattleMons[target].hp = 0;
    SetMonData(mon, MON_DATA_HP, &zero);
    gBattleStruct->givenExpMons |= gBitTable[gBattlerPartyIndexes[target]];
    // its health bar goes (the battle's song went on under the catch's jingle: src/mp/mp_catchjingle.c)
    gActiveBattler = target;
    BtlController_EmitSpriteInvisibility(B_COMM_TO_CONTROLLER, 2);
    MarkBattlerForControllerExec(gActiveBattler);
    return toParty;
}

// fight_range_exact_8022DCB8.c _fightCheckDarkPokemonAppear: each turn in HYPER MODE it may come to its senses on its
// own (1 in 256: message 0x771E), else at the turn's end its aura flares and "...is in HYPER MODE!" (0x771C)
const u8 *Orre_Shadow_EndTurn(u8 battler)
{
    struct OrreShadowRec *r = BattlerRec(battler);
    if (r == NULL || !(r->flags & REC_HYPER) || gBattleMons[battler].hp == 0)
        return NULL;
    gBattlerAttacker = battler;
    if (Random() % 256 == 0)
    {
        r->flags &= ~REC_HYPER;
        sLine[0] = T_SENSES;
        MPNet_Log("shadow: Shadow %u came to its senses", r->id);
    }
    else
    {
        sLine[0] = T_HYPER_STILL;
        Orre_Aura_Burst(battler, ORRE_AURA_PULSE);
        MPNet_Log("shadow: Shadow %u is in HYPER MODE (end of turn)", r->id);
    }
    return BattleScript_OrreTurnMsg;
}

bool8 Orre_Shadow_CallAvailable(void)
{
    return O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup) && (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        && !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK)) && !gMpCoopBattle;
}

static void SetStatus1(u8 battler, u32 status1)
{
    gBattleMons[battler].status1 = status1;
    gActiveBattler = battler;
    BtlController_EmitSetMonData(B_COMM_TO_CONTROLLER, REQUEST_STATUS_BATTLE, 0, sizeof(gBattleMons[battler].status1),
                                 &gBattleMons[battler].status1);
    MarkBattlerForControllerExec(battler);
}

static void Wake(u8 battler)
{
    gBattleMons[battler].status2 &= ~STATUS2_NIGHTMARE;
    SetStatus1(battler, gBattleMons[battler].status1 & ~STATUS1_SLEEP);
}

// one more line after CALL's answer (the lines joined with a paragraph into sCallText)
static void CallAdd(const u8 *text)
{
    static const u8 sBreak[] = {CHAR_PROMPT_CLEAR, EOS};
    if (sLine[1] != T_CALL_BUILT)
    {
        StringCopy(sCallText, sTexts[sLine[1]]);
        sLine[1] = T_CALL_BUILT;
    }
    if (StringLength(sCallText) + StringLength(text) + 2 >= sizeof(sCallText))
        return;
    StringAppend(sCallText, sBreak);
    StringAppend(sCallText, text);
}

static bool8 CallAccuracy(u8 battler)
{
    if (gBattleMons[battler].statStages[STAT_ACC] >= MAX_STAT_STAGE)
        return FALSE;
    gBattleMons[battler].statStages[STAT_ACC]++;
    CallAdd(sT_CallAccuracy);
    return TRUE;
}

static void CallCureStatus(u8 battler)
{
    u32 st = gBattleMons[battler].status1;
    const u8 *text = (st & STATUS1_PSN_ANY) ? sT_CallPoison : (st & STATUS1_BURN) ? sT_CallBurn
                   : (st & STATUS1_PARALYSIS) ? sT_CallParalysis : (st & STATUS1_FREEZE) ? sT_CallFreeze : NULL;
    if (text == NULL)
        return;
    SetStatus1(battler, st & ~(STATUS1_PSN_ANY | STATUS1_TOXIC_COUNTER | STATUS1_BURN | STATUS1_PARALYSIS | STATUS1_FREEZE));
    CallAdd(text);
}

// CALL: Colosseum's rules for a Shadow Pokémon (fight_range_80211A00.c), with Pokémon XD's raised ACCURACY for one
// neither in HYPER MODE nor asleep, and Friendship's part (the user, 2026-11-11): it adds up to 25 to the nature's
// chance of coming out of HYPER MODE; a Pokémon that isn't Shadow answers by its Friendship: under 70 it isn't
// listening, from 70 it wakes and snaps out of confusion, from 150 its ACCURACY rises too, from 220 it's also cured
// of a poisoning, burn, paralysis or freeze
#define CALL_FRIEND_MID  70
#define CALL_FRIEND_HIGH 150
#define CALL_FRIEND_MAX  220
void Orre_Shadow_Call(u8 battler)
{
    struct OrreShadowRec *r = BattlerRec(battler);
    struct Pokemon *mon = &gPlayerParty[gBattlerPartyIndexes[battler]];
    u8 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
    bool8 asleep = (gBattleMons[battler].status1 & STATUS1_SLEEP) != 0;
    sLine[0] = T_CALL;
    if (r != NULL && (r->flags & REC_HYPER))
    {
        u32 chance = Orre_Shadow_CallChance(mon) + friendship * 25 / 255;
        if (chance > 100)
            chance = 100;
        if (Random() % 100 < chance)
        {
            // came to its senses: HYPER MODE over, CALL's drop of the heart gauge, and awake
            sLine[1] = T_CALL_SENSES;
            r->flags &= ~REC_HYPER;
            DropRec(r, GetNature(mon), ORRE_DP_CALL, 0);
            if (asleep)
                Wake(battler);
        }
        else
        {
            sLine[1] = T_CALL_IGNORING;
            if (asleep && Random() % 100 < chance / 2)
                Wake(battler);
        }
    }
    else if (r != NULL)
    {
        sLine[1] = T_CALL_RESPONDED;
        if (asleep)
            Wake(battler);
        else if (!CallAccuracy(battler))
            sLine[1] = T_CALL_FAILED;
    }
    else if (friendship < CALL_FRIEND_MID)
        sLine[1] = T_CALL_NOT_LISTENING;
    else
    {
        sLine[1] = T_CALL_RESPONDED;
        if (asleep)
            Wake(battler);
        if (gBattleMons[battler].status2 & STATUS2_CONFUSION)
        {
            gBattleMons[battler].status2 &= ~STATUS2_CONFUSION;
            CallAdd(sT_CallConfusion);
        }
        if (friendship >= CALL_FRIEND_HIGH)
            CallAccuracy(battler);
        if (friendship >= CALL_FRIEND_MAX)
            CallCureStatus(battler);
    }
    MPNet_Log("shadow: CALL to battler %u (friendship %u): outcome %u", battler, friendship, sLine[1]);
}

// ---- "<save>.orre": {magic, format, story flag bytes, records}

static void Path(char *out, size_t size, int backup)
{
    if (backup)
        snprintf(out, size, "%s.bak%d.orre", gPlatformSavePath, backup);
    else
        snprintf(out, size, "%s.orre", gPlatformSavePath);
}

void Orre_Shadow_Reset(void)
{
    sRecCount = 0;
    memset(sRecs, 0, sizeof(sRecs));
    sMetCount = 0;
    Orre_Mail_Load(NULL, 0, FALSE);
    Orre_Pda_Load(NULL, 0);
    Orre_StoryReset();
}

static bool8 LoadFrom(const char *path)
{
    FILE *f = fopen(path, "rb");
    u32 head[4], size;
    u8 *flags = Orre_StoryState(&size);
    bool8 ok;
    u8 *pdaData = NULL;
    u32 pdaSize = 0;
    if (f == NULL)
        return FALSE;
    ok = fread(head, sizeof(head), 1, f) == 1 && head[0] == ORRE_MAGIC && head[3] <= MAX_RECS
      && ((head[1] == ORRE_FORMAT && head[2] == size) || (head[1] == 1 && head[2] == 0x1000 / 8));
    if (ok && head[1] == 1)   // format 1: one bit a number (converted: orre_story.c)
    {
        u8 old[0x1000 / 8];
        ok = fread(old, sizeof(old), 1, f) == 1;
        if (ok)
            Orre_StoryFromOldBits(old, sizeof(old));
    }
    else if (ok)
        ok = fread(flags, size, 1, f) == 1;
    if (ok)
        ok = head[3] == 0 || fread(sRecs, sizeof(sRecs[0]), head[3], f) == head[3];
    sMetCount = 0;
    if (ok)
    {
        // (after the records since 2026-12-23: what was met; a file from before it hasn't any)
        u32 tail[2];
        if (fread(tail, sizeof(tail), 1, f) == 1 && tail[0] == MET_MAGIC && tail[1] <= MAX_MET
         && (tail[1] == 0 || fread(sMet, sizeof(sMet[0]), tail[1], f) == tail[1]))
        {
            u8 box[32];
            sMetCount = tail[1];
            while (fread(tail, sizeof(tail), 1, f) == 1)   // (the mailbox isn't there until it has been worked out)
            {
                if (tail[0] == MAIL_MAGIC && fread(box, sizeof(box), 1, f) == 1)
                    Orre_Mail_Load(box, tail[1], TRUE);
                else if (tail[0] == PDA_MAGIC && tail[1] <= 0x10000)
                {
                    u8 *pda = malloc(tail[1] + 1);
                    if (pda != NULL && fread(pda, 1, tail[1], f) == tail[1])
                        pdaSize = tail[1], pdaData = pda;
                    else
                        free(pda);
                    break;
                }
                else
                    break;
            }
        }
    }
    fclose(f);
    if (!ok)
    {
        free(pdaData);
        Orre_Shadow_Reset();
        return FALSE;
    }
    sRecCount = head[3];
    {
        u32 i;
        // (a file from before: what the story's flags and the POKeMON held say)
        for (i = 0; i < sRecCount; i++)
            MetFlag(sRecs[i].id, MET_SEEN | MET_SNAGGED | MET_CALLED);
        for (i = 0; i < ARRAY_COUNT(sOrreShadows); i++)
            if (sOrreShadows[i].flags[2] && Orre_Flag(sOrreShadows[i].flags[2]) && !Orre_Shadow_IsSnagged(sOrreShadows[i].id))
                MetFlag(sOrreShadows[i].id, MET_SEEN | MET_SNAGGED | MET_CALLED);
        for (i = 0; i < sRecCount; i++)
            sRecs[i].battle = 0xFFFFFFFF;   // (a battle number of the run that wrote it)
    }
    Orre_Pda_Load(pdaData, pdaSize);   // (last: what was worked out above is no news to it)
    free(pdaData);
    return TRUE;
}

void Orre_Shadow_LoadFromSave(void)
{
    char path[600];
    int i;
    Orre_Shadow_Reset();
    for (i = 0; i <= 3; i++)
    {
        Path(path, sizeof(path), i);
        if (LoadFrom(path))
        {
            MPNet_Log("orre: %u Shadow Pokemon%s", sRecCount, i ? " (from a backup)" : "");
            return;
        }
    }
}

void Orre_Shadow_WriteSidecar(void)
{
    char path[600];
    AwFile *f;
    u32 head[4], size, i;
    u8 *flags = Orre_StoryState(&size);
    if (gSaveBlock2Ptr == NULL || MOEMON_DEV_BUILD)   // (a dev build never writes a save or its side files)
        return;
    Path(path, sizeof(path), 0);
    if ((f = AwFile_Open(path)) == NULL)
        return;
    head[0] = ORRE_MAGIC;
    head[1] = ORRE_FORMAT;
    head[2] = size;
    head[3] = 0;
    for (i = 0; i < sRecCount; i++)
        head[3] += !(sRecs[i].flags & REC_ENEMY);
    AwFile_Write(head, sizeof(head), 1, f);
    AwFile_Write(flags, size, 1, f);
    for (i = 0; i < sRecCount; i++)   // (an opponent's are the battle's only)
        if (!(sRecs[i].flags & REC_ENEMY))
            AwFile_Write(&sRecs[i], sizeof(sRecs[0]), 1, f);
    head[0] = MET_MAGIC, head[1] = sMetCount;
    AwFile_Write(head, sizeof(head[0]) * 2, 1, f);
    if (sMetCount)
        AwFile_Write(sMet, sizeof(sMet[0]), sMetCount, f);
    {
        u8 box[32];
        head[1] = Orre_Mail_State(box);
        head[0] = MAIL_MAGIC;
        if (head[1] != 0xFFFFFFFF)
        {
            AwFile_Write(head, sizeof(head[0]) * 2, 1, f);
            AwFile_Write(box, sizeof(box), 1, f);
        }
    }
    {
        u32 pdaSize;
        const void *pda = Orre_Pda_State(&pdaSize);
        head[0] = PDA_MAGIC, head[1] = pdaSize;
        AwFile_Write(head, sizeof(head[0]) * 2, 1, f);
        AwFile_Write(pda, pdaSize, 1, f);
    }
    AwFile_Close(f);
}

// ---- tests: `mp shadow ...`

void Orre_Shadow_Debug(const char *arg)
{
    int slot = 0, a = 0, b = 0;
    char cmd[16] = "";
    struct Pokemon *mon;
    sscanf(arg, "%15s %d %d %d", cmd, &slot, &a, &b);
    mon = slot >= 0 && slot < PARTY_SIZE ? &gPlayerParty[slot] : NULL;
    if (strcmp(cmd, "make") == 0)   // make SLOT ID: the party's SLOT made Colosseum's Shadow ID
        printf("[test] shadow make %d %d: %d\n", slot, a, Orre_Shadow_Make(mon, a));
    else if (strcmp(cmd, "drop") == 0)   // drop SLOT SOURCE [STRENGTH]
        Orre_Shadow_Drop(mon, a, b);
    else if (strcmp(cmd, "known") == 0)   // known ID 1|2|3 [PLACE]: for the P·DA: met / snagged / purified (at ORRE's PLACE)
    {
        struct Pokemon foe;
        ZeroMonData(&foe);
        if (MakeEnemyAt(&foe, slot, 0, 0))   // (who it is)
        {
            MetFlag(slot, MET_SEEN | (a > 1 ? MET_SNAGGED : 0) | (a > 2 ? MET_PURIFIED : 0));
            Orre_Pda_DebugPlace(slot, b);
        }
        return;
    }
    else if (strcmp(cmd, "memo") == 0)   // memo [SPECIES]: the P·DA told every POKéMON's data (EARL's upgrade), SPECIES met first
    {
        Orre_Pda_Met(slot);
        Orre_Pda_MemoData();
        return;
    }
    else if (strcmp(cmd, "steps") == 0)   // steps N: N steps taken
        for (a = 0; a < slot; a++)
            Orre_Shadow_Step();
    else if (strcmp(cmd, "purify") == 0)
        Orre_Shadow_Purified(mon);
    else if (strcmp(cmd, "makebox") == 0)   // makebox BOX POS ID: a boxed Pokémon (BOX from 1) made Shadow ID
    {
        struct Pokemon tmp;
        if (slot >= 1 && slot <= TOTAL_BOXES_COUNT && a >= 0 && a < IN_BOX_COUNT)
        {
            BoxMonToMon(GetBoxedMonPtr(slot - 1, a), &tmp);
            printf("[test] shadow makebox %d %d %d: %d\n", slot, a, b, Orre_Shadow_Make(&tmp, b));
        }
        return;
    }
    else if (strcmp(cmd, "exp") == 0)   // exp SLOT N: N EXP earned (stored from the gauge's level 3)
        Orre_Shadow_TakeExp(mon, a);
    else if (strcmp(cmd, "relic") == 0)   // relic: the RELIC STONE (party_menu.c Orre_RelicStone)
    {
        void Orre_RelicStone(void);
        Orre_RelicStone();
        return;
    }
    else if (strcmp(cmd, "out") == 0)   // out: the battlers out (species, party slot)
    {
        u8 i;
        printf("[test] shadow out:");
        for (i = 0; i < gBattlersCount; i++)
            printf(" %u/%u", gBattleMons[i].species, gBattlerPartyIndexes[i]);
        printf("\n");
        return;
    }
    else if (strcmp(cmd, "foes") == 0)   // foes: the opponent's party (species, Shadow id)
    {
        u8 i;
        printf("[test] shadow foes:");
        for (i = 0; i < PARTY_SIZE; i++)
            printf(" %u/%u", (unsigned)GetMonData(&gEnemyParty[i], MON_DATA_SPECIES), Orre_Shadow_Id(&gEnemyParty[i]));
        printf("\n");
        return;
    }
    else if (strcmp(cmd, "foe") == 0)   // foe SLOT ID: the next trainer battle's SLOT is Colosseum's Shadow ID
    {
        if (slot >= 0 && slot < PARTY_SIZE && Orre_Shadow_Data(a))
            sPendingFoe[slot] = a;
        printf("[test] shadow foe %d %d\n", slot, a);
        return;
    }
    else if (strcmp(cmd, "hyper") == 0)   // hyper SLOT 0|1: HYPER MODE off / on
    {
        struct OrreShadowRec *r = RecOf(mon);
        if (r)
            r->flags = a ? (r->flags | REC_HYPER) : (r->flags & ~REC_HYPER);
        printf("[test] shadow hyper %d: %d\n", slot, r ? (r->flags & REC_HYPER) != 0 : -1);
        return;
    }
    else if (strcmp(cmd, "reload") == 0)   // reload: "<save>.orre" read back (after a save)
    {
        void AwFile_Flush(void);
        AwFile_Flush();
        Orre_Shadow_LoadFromSave();
    }
    else if (strcmp(cmd, "stepcount") == 0)   // stepcount SLOT: the steps toward its next walking drop
    {
        struct OrreShadowRec *r = RecOf(mon);
        printf("[test] shadow steps %d: %d\n", slot, r ? r->steps : -1);
        return;
    }
    else if (strcmp(cmd, "table") == 0)
    {
        u32 i;
        for (i = 0; i < ARRAY_COUNT(sOrreShadows); i++)
            printf("[test] shadow table %u species %u level %u gauge %u catch %u\n", sOrreShadows[i].id,
                   sOrreShadows[i].species, sOrreShadows[i].level, sOrreShadows[i].gauge, sOrreShadows[i].catchRate);
        return;
    }
    if (strcmp(cmd, "table") != 0 && mon)   // and every command: the slot's state
        printf("[test] shadow %d: id %u dp %d gauge %u level %u hyper %u call %u nature %u moves %u/%u %u/%u %u/%u %u/%u"
               " exp %u stored %u\n", slot,
               Orre_Shadow_Id(mon), Orre_Shadow_Dp(mon), Orre_Shadow_Gauge(mon), Orre_Shadow_Level(mon),
               Orre_Shadow_HyperChance(mon), Orre_Shadow_CallChance(mon), GetNature(mon),
               GetMonData(mon, MON_DATA_MOVE1), GetMonData(mon, MON_DATA_PP1), GetMonData(mon, MON_DATA_MOVE2),
               GetMonData(mon, MON_DATA_PP2), GetMonData(mon, MON_DATA_MOVE3), GetMonData(mon, MON_DATA_PP3),
               GetMonData(mon, MON_DATA_MOVE4), GetMonData(mon, MON_DATA_PP4), GetMonData(mon, MON_DATA_EXP),
               Orre_Shadow_StoredExp(mon));
}
