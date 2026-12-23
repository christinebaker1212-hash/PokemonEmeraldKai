// Moemon Kai: how a Shadow Pokémon lives in the A-Life (docs/SHADOW_POKEMON.md "In the A-Life", decision 8): the dark
// traits it shows as a follower and in the MOéMON GARDEN, how it takes an interaction, and how the others forgive it
// (src/orre/orre_shadow_life.c). All of it fades with the heart gauge and ends when it's purified.
#ifndef GUARD_ORRE_SHADOW_LIFE_H
#define GUARD_ORRE_SHADOW_LIFE_H

#include "mp_life.h"

enum
{
    SHADOW_WAY_NONE,
    SHADOW_WAY_CLINGY,      // crowds its Trainer, frets when they look elsewhere
    SHADOW_WAY_SELFISH,     // hogs a spot or a toy
    SHADOW_WAY_HATEFUL,     // glares at another from a distance
    SHADOW_WAY_ANNOYED,     // turns its back, wants to be left alone
    SHADOW_WAY_MEAN,        // shoves another
    SHADOW_WAY_OUTBURST,    // HYPER MODE's echo: lashes out at the air, the others scatter
    SHADOW_WAYS
};

u8 Orre_ShadowLife_Strength(struct MpLifeRec *rec);     // 0 not Shadow (or its heart open) ... 6 the gauge full
bool8 Orre_ShadowLife_Is(struct MpLifeRec *rec);
bool8 Orre_ShadowLife_Has(struct MpLifeRec *rec, u8 way);
u8 Orre_ShadowLife_Way(struct MpLifeRec *rec);          // what its next moment is: SHADOW_WAY_*, by the odds
u8 Orre_ShadowLife_Feeling(struct MpLifeRec *rec, u8 emotion, u8 amount);   // mp_life.c MP_Life_Feel
u8 Orre_ShadowLife_Emote(u8 way);                       // LIFE_EMOTE_*
// An interaction it won't have: the line that says so and *SNAPPED (NULL: it takes it)
const u8 *Orre_ShadowLife_Refuses(struct MpLifeRec *rec, u8 verb, bool8 *snapped);
const u8 *Orre_ShadowLife_Talk(struct MpLifeRec *rec);  // spoken to, calm (NULL: not Shadow)
void Orre_ShadowLife_GoodMoment(struct Pokemon *mon, struct MpLifeRec *rec, u8 verb);
void Orre_ShadowLife_Purified(struct Pokemon *mon);
bool8 Orre_ShadowLife_JustPurified(struct MpLifeRec *rec);
// How REC takes meanness from the Shadow Pokémon KEY: calms it (gentle), stands up to it (bold), or is hurt and
// remembers it for a while
enum { SHADOW_MET_HURT, SHADOW_MET_STOOD_UP, SHADOW_MET_CALMED };
u8 Orre_ShadowLife_Hurt(struct MpLifeRec *rec, u32 key);
bool8 Orre_ShadowLife_Remembers(struct MpLifeRec *rec, u32 key);   // (what has faded or is forgiven is let go of)
void Orre_ShadowLife_Forgive(struct MpLifeRec *rec);
u8 Orre_ShadowLife_AuraOf(struct MpLifeRec *rec);       // sprite->mpAura for ours

#endif
