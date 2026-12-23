// Moemon Kai: ORRE's own items (docs/ORRE_HANDOFF.md "ORRE's items"): what Colosseum's scripts, treasures and shops
// give that Kai's games have no number for (tools/orre/gen_items.py: the story's keys, the EIN FILES, the SCENTS, the
// TIME FLUTE), and MT. BATTLE's POKe COUPONS.
//
// The story's items are Colosseum's record: one of Kai's ORRE flags each (ORRE_KEY_ITEM_FLAG, "<save>.orre"), asked
// and set by its scripts. The BAG shows them while the player is in ORRE and only there (Orre_Items_Sync, every map
// load and whenever one is won or used up): they belong to ORRE as each region's story items do to theirs, and no
// customs or GLOBAL PC has to know them. The SCENTS are plain items, counted in the BAG.
#include <stdio.h>
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "o3d.h"
#include "orre.h"
#include "constants/items.h"

void MPNet_Log(const char *fmt, ...);

#include "../data/orre_items.h"

#define LAST_COLO_ITEM 348        // (Colosseum's items to here are Gen 3's numbers, Kai's own)
#define COLO_TIME_FLUTE 537
#define KAI_COUPONS 0xF00         // 24 flags: the POKe COUPONS held, bit by bit
#define KAI_COUPONS_TOTAL 0xF18   // 24 flags: ... earned in all
#define KAI_FLUTES 0xF30          // 3 flags: how many TIME FLUTES (VANDER's, and two in boxes)
#define COUPONS_MAX 9999999       // (Colosseum's: heroGetStatus 0x27's limit)

static u32 KaiValue(u16 first, u8 bits)
{
    u32 i, v = 0;
    for (i = 0; i < bits; i++)
        if (Orre_Flag(first + i))
            v |= 1u << i;
    return v;
}

static void SetKaiValue(u16 first, u8 bits, u32 v)
{
    u32 i;
    for (i = 0; i < bits; i++)
        Orre_SetFlag(first + i, v >> i & 1);
}

u16 Orre_KaiItem(u32 colo)
{
    u32 i;
    if (colo <= LAST_COLO_ITEM)
        return colo;
    for (i = 0; i < ARRAY_COUNT(sOrreItems); i++)
        if (sOrreItems[i].colo == colo)
            return sOrreItems[i].item;
    return ITEM_NONE;
}

u16 Orre_ColoItem(u16 item)
{
    if (!IS_ORRE_ITEM(item))
        return item <= LAST_COLO_ITEM ? item : 0;
    return sOrreItems[item - FIRST_ORRE_ITEM].colo;   // (the table's order is the items')
}

// Kept as one of Colosseum's story items (a flag), not counted in the BAG
static bool8 IsStory(u32 colo)
{
    return colo >= 500 && ORRE_KEY_ITEM_FLAG(colo) < 0xFD7 && !IS_ORRE_SCENT(Orre_KaiItem(colo));
}

static u32 Flutes(void)
{
    u32 n = KaiValue(KAI_FLUTES, 3);
    return n ? n : Orre_Flag(ORRE_KEY_ITEM_FLAG(COLO_TIME_FLUTE));   // (a save from before they were counted: one)
}

bool8 Orre_HasItem(u32 colo)
{
    u16 item;
    if (IsStory(colo))
        return Orre_Flag(ORRE_KEY_ITEM_FLAG(colo));
    item = Orre_KaiItem(colo);
    return item != ITEM_NONE && CheckBagHasItem(item, 1);
}

// COUNT of Colosseum's item COLO won (or, below 0, used up). FALSE: no room in the BAG
bool8 Orre_AddItem(u32 colo, s32 count)
{
    u16 item = Orre_KaiItem(colo);
    if (count == 0)
        return TRUE;
    if (IsStory(colo))
    {
        if (colo == COLO_TIME_FLUTE)
        {
            s32 n = (s32)Flutes() + count;
            n = n < 0 ? 0 : n > 7 ? 7 : n;
            SetKaiValue(KAI_FLUTES, 3, n);
            Orre_SetFlag(ORRE_KEY_ITEM_FLAG(colo), n > 0);
        }
        else
            Orre_SetFlag(ORRE_KEY_ITEM_FLAG(colo), count > 0);
        Orre_Items_Sync();
        return TRUE;
    }
    if (item == ITEM_NONE)
        return TRUE;   // (nothing Kai has)
    return count > 0 ? AddBagItem(item, count) : RemoveBagItem(item, -count);
}

// ... the BAG's copies as the flags say, in ORRE; none anywhere else
void Orre_Items_Sync(void)
{
    bool8 here = O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup);
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sOrreItems); i++)
    {
        u16 colo = sOrreItems[i].colo, item = sOrreItems[i].item, n;
        bool8 has;
        if (IS_ORRE_SCENT(item))
        {
            // (a SCENT was a flag until the BAG had them: one of it)
            if (here && Orre_Flag(ORRE_KEY_ITEM_FLAG(colo)) && AddBagItem(item, 1))
                Orre_SetFlag(ORRE_KEY_ITEM_FLAG(colo), FALSE);
            continue;
        }
        has = here && Orre_Flag(ORRE_KEY_ITEM_FLAG(colo));
        n = CountTotalItemQuantityInBag(item);
        if (has && n == 0)
            AddBagItem(item, 1);
        else if (n > (has ? 1 : 0))
            RemoveBagItem(item, n - (has ? 1 : 0));
    }
}

// An EIN FILE's words (Colosseum's: main.dol 0x80266C54), 0 none
u32 Orre_FileText(u32 colo)
{
    switch (colo)
    {
    case 538: return 15156;
    case 539: return 15152;
    case 540: return 15160;
    case 541: return 15158;
    case 547: return 17605;
    }
    return 0;
}

// ... its "Read it?" as it's found
u32 Orre_FileAsk(u32 colo)
{
    switch (colo)
    {
    case 538: return 15155;
    case 539: return 15161;
    case 540: return 15159;
    case 541: return 15157;
    case 547: return 17604;
    }
    return 0;
}

// ---- POKe COUPONS (Colosseum's scriptAddPokecoupon: those held, and all ever earned for MT. BATTLE's titles)

// ---- MT. BATTLE's course for coupons (Colosseum's Battle Mode run: toolentry.c couponCalcEarned): what the run has
// earned so far (16 of Kai's flags), paid when it ends
#define KAI_RUN 0xF78

s32 Orre_CourseRun(void)
{
    u32 i, v = 0;
    for (i = 0; i < 16; i++)
        v |= Orre_Flag(KAI_RUN + i) << i;
    return v;
}

void Orre_CourseSetRun(s32 v)
{
    u32 i;
    v = min(v, 0xFFFF);
    for (i = 0; i < 16; i++)
        Orre_SetFlag(KAI_RUN + i, (v >> i) & 1);
}

// AREA AREA (1-10) won: its coupons, 0.85 times for each of the strongest legends in the party
s32 Orre_CourseEarned(u32 area)
{
    static const u16 sArea[11] = {0, 50, 100, 200, 400, 800, 1600, 1800, 2000, 3000, 5000};
    static const u16 sLegends[] = {
        SPECIES_MEW, SPECIES_MEWTWO, SPECIES_HO_OH, SPECIES_LUGIA, SPECIES_ENTEI, SPECIES_RAIKOU, SPECIES_SUICUNE,
        SPECIES_CELEBI, SPECIES_KYOGRE, SPECIES_GROUDON, SPECIES_LATIAS, SPECIES_LATIOS, SPECIES_REGICE, SPECIES_REGISTEEL,
        SPECIES_REGIROCK, SPECIES_RAYQUAZA, SPECIES_JIRACHI, SPECIES_DEOXYS, SPECIES_MOLTRES, SPECIES_ZAPDOS, SPECIES_ARTICUNO,
    };
    float v = 1.0f;
    u32 i, k;
    for (i = 0; i < PARTY_SIZE; i++)
        for (k = 0; k < ARRAY_COUNT(sLegends); k++)
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) == sLegends[k])
                v *= 0.85f;
    return (s32)(v * sArea[min(area, 10)]);
}

u32 Orre_Coupons(void)
{
    return KaiValue(KAI_COUPONS, 24);
}

u32 Orre_CouponsTotal(void)
{
    return KaiValue(KAI_COUPONS_TOTAL, 24);
}

u32 Orre_AddCoupons(s32 delta)
{
    s32 now = (s32)Orre_Coupons() + delta, total = (s32)Orre_CouponsTotal() + (delta > 0 ? delta : 0);
    now = now < 0 ? 0 : now > COUPONS_MAX ? COUPONS_MAX : now;
    total = total > COUPONS_MAX ? COUPONS_MAX : total;
    SetKaiValue(KAI_COUPONS, 24, now);
    SetKaiValue(KAI_COUPONS_TOTAL, 24, total);
    MPNet_Log("orre: %d coupons: %d now, %d in all", (int)delta, (int)now, (int)total);
    return now;
}
