// Moemon Kai: a Shadow Pokémon in the A-Life (include/orre_shadow_life.h, docs/SHADOW_POKEMON.md decision 8).
//  - Two or three of five dark traits, by its nature (its raised stat) and its personality: always the same ones.
//  - Each time it picks what to do (mp_life_field.c, mp_garden_life.c) or is approached (mp_life_interact.c), they
//    show with a chance of 40% at a full heart gauge, 7% less for each bar opened, none once its heart is open.
//  - The Garden's rules still hold where they protect the player: time away never makes it worse, Friendship is never
//    lowered, and nothing here is said to be the Trainer's fault.
#include <time.h>
#include "global.h"
#include "mp.h"
#include "mp_garden.h"
#include "mp_life.h"
#include "mp_life_emote.h"
#include "orre_shadow.h"
#include "orre_shadow_life.h"
#include "pokemon.h"
#include "random.h"

#define FULL_ODDS 40
#define BAR_ODDS 7

static u8 Level(struct MpLifeRec *rec)
{
    return rec ? Orre_Shadow_LevelKey(rec->otId, rec->personality) : ORRE_SHADOW_NONE;
}

bool8 Orre_ShadowLife_Is(struct MpLifeRec *rec)
{
    return Level(rec) != ORRE_SHADOW_NONE;
}

u8 Orre_ShadowLife_Strength(struct MpLifeRec *rec)
{
    u8 level = Level(rec);
    return level >= ORRE_SHADOW_OPEN ? 0 : ORRE_SHADOW_OPEN - level;
}

u8 Orre_ShadowLife_AuraOf(struct MpLifeRec *rec)
{
    return Orre_ShadowLife_Is(rec) ? 1 + Orre_ShadowLife_Strength(rec) : 0;
}

static u8 Odds(struct MpLifeRec *rec)
{
    u8 level = Level(rec);
    return level >= ORRE_SHADOW_OPEN ? 0 : FULL_ODDS - BAR_ODDS * level;
}

static bool8 Chance(u8 percent)
{
    return Random() % 100 < percent;
}

// Its dark traits (bit 1 << SHADOW_WAY_*)
static u8 Ways(struct MpLifeRec *rec)
{
    // the stat its nature raises: ATTACK, DEFENSE, SPEED, SP. ATK, SP. DEF
    static const u8 sFirst[5][2] = {
        {SHADOW_WAY_MEAN, SHADOW_WAY_HATEFUL}, {SHADOW_WAY_SELFISH, 0}, {SHADOW_WAY_ANNOYED, 0},
        {SHADOW_WAY_HATEFUL, SHADOW_WAY_ANNOYED}, {SHADOW_WAY_CLINGY, 0},
    };
    u32 p = rec->personality;
    u8 nature = p % 25, up = nature / 5, down = nature % 5, ways = 0, count = 0, i, more = (p >> 8) & 0xFF;
    if (up == down)   // a neutral nature: one of each kind
        return (1 << ((p & 0x100) ? SHADOW_WAY_MEAN : SHADOW_WAY_HATEFUL))
             | (1 << ((p & 0x200) ? SHADOW_WAY_SELFISH : SHADOW_WAY_ANNOYED)) | (1 << SHADOW_WAY_CLINGY);
    for (i = 0; i < 2; i++)
        if (sFirst[up][i])
            ways |= 1 << sFirst[up][i], count++;
    while (count < 2 + ((p >> 16) & 1))
    {
        u8 way = SHADOW_WAY_CLINGY + more % 5;
        if (!(ways & (1 << way)))
            ways |= 1 << way, count++;
        more++;
    }
    return ways;
}

bool8 Orre_ShadowLife_Has(struct MpLifeRec *rec, u8 way)
{
    return Orre_ShadowLife_Is(rec) && (Ways(rec) >> way & 1);
}

static u8 PickWay(struct MpLifeRec *rec)
{
    u8 ways = Ways(rec), way;
    do
        way = SHADOW_WAY_CLINGY + Random() % 5;
    while (!(ways >> way & 1));
    return way;
}

u8 Orre_ShadowLife_Way(struct MpLifeRec *rec)
{
    u8 odds = Odds(rec);
    if (odds == 0 || !Chance(odds))
        return SHADOW_WAY_NONE;
    if (Level(rec) <= 3 && Random() % 10 == 0)
        return SHADOW_WAY_OUTBURST;
    return PickWay(rec);
}

u8 Orre_ShadowLife_Emote(u8 way)
{
    switch (way)
    {
    case SHADOW_WAY_CLINGY:  return LIFE_EMOTE_TEAR;
    case SHADOW_WAY_ANNOYED: return LIFE_EMOTE_DOTS;
    }
    return LIFE_EMOTE_ANGRY;
}

// Anger, frustration and fear come easily; joy, affection and calm hardly reach it (by how shut its heart is)
u8 Orre_ShadowLife_Feeling(struct MpLifeRec *rec, u8 emotion, u8 amount)
{
    u8 strength = Orre_ShadowLife_Strength(rec);
    u32 v = amount;
    if (strength == 0 || amount == 0)
        return amount;
    switch (emotion)
    {
    case EMO_FEAR:
    case EMO_FRUSTRATION:
        v = v * (12 + strength) / 12;      // up to half as much again
        break;
    case EMO_JOY:
    case EMO_AFFECTION:
    case EMO_CALM:
        v = v * (12 - strength) / 12;      // down to half
        break;
    }
    return v > 255 ? 255 : v ? v : 1;
}

// ---------------------------------------------------------------------------
// Its Trainer

const u8 *Orre_ShadowLife_Refuses(struct MpLifeRec *rec, u8 verb, bool8 *snapped)
{
    static const u8 sClingy[] = _("{STR_VAR_1} clings to you and won't let go. It frets when you look away.");
    static const u8 sSelfish[] = _("{STR_VAR_1} plants itself where it is. This spot is its own.");
    static const u8 sHateful[] = _("{STR_VAR_1} glares at you with cold eyes.");
    static const u8 sAnnoyed[] = _("{STR_VAR_1} sighs and turns its back.");
    static const u8 sMean[] = _("{STR_VAR_1} shoves your hand aside.");
    static const u8 sSnap[] = _("{STR_VAR_1} snaps at you! The dark around it flares up.");
    static const u8 *const sLines[] = {
        [SHADOW_WAY_CLINGY] = sClingy, [SHADOW_WAY_SELFISH] = sSelfish, [SHADOW_WAY_HATEFUL] = sHateful,
        [SHADOW_WAY_ANNOYED] = sAnnoyed, [SHADOW_WAY_MEAN] = sMean,
    };
    u8 odds = Odds(rec), way;
    *snapped = FALSE;
    if (odds == 0 || verb == LIFE_VERB_WATCH || !Chance(odds))   // (it can always be watched)
        return NULL;
    way = PickWay(rec);
    if (Random() % 2)
    {
        *snapped = TRUE;
        MP_Life_Feel(rec, EMO_FRUSTRATION, 20);
        return sSnap;
    }
    MPNet_Log("shadow life: refuses verb %u (way %u, odds %u)", verb, way, odds);
    return sLines[way];
}

const u8 *Orre_ShadowLife_Talk(struct MpLifeRec *rec)
{
    static const u8 sShut[] = _("{STR_VAR_1} stares right through you. Its heart is shut tight.");
    static const u8 sStirs[] = _("{STR_VAR_1} looks your way for a moment. Something in its eyes has changed.");
    static const u8 sOpen[] = _("{STR_VAR_1} gazes at you. The door to its heart is about to open!");
    u8 level = Level(rec);
    if (level == ORRE_SHADOW_NONE)
        return NULL;
    return level >= ORRE_SHADOW_OPEN ? sOpen : level >= 2 ? sStirs : sShut;
}

static void RememberKnown(struct MpLifeRec *rec, u8 kind, u8 strength, u32 who, u16 param)
{
    struct MpLifeMemory *m = MP_Life_Remember(rec, kind, strength, TIER_PART, who, param);
    if (m)
        MP_Life_Reveal(rec, LIFE_FACT_MEMORY(m - rec->mem));
}

// A good moment with its Trainer (one it'll remember: mp_life_interact.c). In the GARDEN it opens the gauge as the day
// care's steps do
void Orre_ShadowLife_GoodMoment(struct Pokemon *mon, struct MpLifeRec *rec, u8 verb)
{
    if (!Orre_ShadowLife_Is(rec))
        return;
    if (MP_Garden_IsHere() && Orre_Shadow_Dp(mon) > 0)
        Orre_Shadow_Drop(mon, ORRE_DP_DAYCARE, 0);
    RememberKnown(rec, MEM_REACHED, 130, MP_Life_LocalTrainerKey(), verb);
    MPNet_Log("shadow life: a good moment (verb %u), gauge %d", verb, (int)Orre_Shadow_Dp(mon));
}

// The door to its heart opened (orre_shadow.c): remembered for good
void Orre_ShadowLife_Purified(struct Pokemon *mon)
{
    struct MpLifeRec *rec = MP_Life_Get(&mon->box, TRUE);
    if (rec == NULL)
        return;
    rec->emo[EMO_FEAR] = rec->emo[EMO_FRUSTRATION] = rec->emo[EMO_SADNESS] = 0;
    RememberKnown(rec, MEM_PURIFIED, 230, MP_Life_LocalTrainerKey(), 0);
}

bool8 Orre_ShadowLife_JustPurified(struct MpLifeRec *rec)
{
    u8 i;
    u32 now = MP_Life_PlayMinutes();
    for (i = 0; i < LIFE_MEMORIES; i++)
        if (rec->mem[i].kind == MEM_PURIFIED && now - rec->mem[i].when < 60)
            return TRUE;
    return FALSE;
}

// ---------------------------------------------------------------------------
// The others: they know its heart was closed off, and let it go: a gentle or close one in a day, a proud one in three

static u16 Today(void)
{
    return (u16)(time(NULL) / 86400);
}

static u8 ForgivesIn(struct MpLifeRec *rec, u32 key)
{
    struct MpLifeBond *b = MP_Life_Bond(MP_Life_MonKey(rec->personality, rec->otId), key, FALSE);
    if (rec->cur[LIFE_WARM] >= 150 || (b && b->v[BOND_AFFECTION] >= 100))
        return 1;
    return rec->cur[LIFE_PROUD] >= 170 ? 3 : 2;
}

void Orre_ShadowLife_Forgive(struct MpLifeRec *rec)
{
    u8 i;
    if (rec == NULL)
        return;
    for (i = 0; i < LIFE_MEMORIES; i++)
    {
        struct MpLifeMemory *m = &rec->mem[i];
        u8 fact = LIFE_FACT_MEMORY(i);
        if (m->kind != MEM_SHADOW_HURT)
            continue;
        if ((u16)(Today() - m->param) < ForgivesIn(rec, m->who) && Orre_Shadow_IsLifeKey(m->who))
            continue;
        memset(m, 0, sizeof(*m));   // (it has let go of it: nothing is held against it for good)
        rec->known[fact / 32] &= ~(1u << (fact % 32));
    }
}

bool8 Orre_ShadowLife_Remembers(struct MpLifeRec *rec, u32 key)
{
    u8 i;
    Orre_ShadowLife_Forgive(rec);
    for (i = 0; i < LIFE_MEMORIES; i++)
        if (rec->mem[i].kind == MEM_SHADOW_HURT && rec->mem[i].who == key)
            return TRUE;
    return FALSE;
}

u8 Orre_ShadowLife_Hurt(struct MpLifeRec *rec, u32 key)
{
    if (!Orre_ShadowLife_Is(rec))
    {
        if (rec->cur[LIFE_WARM] >= 190 && Chance(60))
            return SHADOW_MET_CALMED;
        if (rec->cur[LIFE_BOLD] >= 180 && Chance(60))
            return SHADOW_MET_STOOD_UP;
    }
    RememberKnown(rec, MEM_SHADOW_HURT, 100, key, Today());
    return SHADOW_MET_HURT;
}
