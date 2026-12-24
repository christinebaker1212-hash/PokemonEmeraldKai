// Moemon Kai: ORRE's opening (docs/ORRE_DECISIONS.md "The SNAG MACHINE: the player plays Colosseum's opening";
// docs/ORRE_HANDOFF.md "The opening"). Colosseum's opening is its own C code, not scripts: the decomp's demoScene00-30
// (src/game/gbaCommunication_*.c), each a camera shot (cameraPlayAnime) in one of the SNAGEM HIDEOUT's rooms, waited
// to its end, then the next room (floorRequestChange); the last goes to the OUTSKIRT STAND (room 1). The rooms aren't
// maps (no collision: kind 5, scenes only): ORRE's engine draws them as scene rooms under the shots (o3d.c
// O3D_SceneRoom). Its cast moves on Colosseum's own paths (sCast: what each demoScene attaches to which): the hero with
// the player's look, GONZAP and his men as their field sprites (ORRE's people: never 3D ones), UMBREON, SKARMORY and
// the bike as Colosseum's models, the hideout's walls, holes and gate as each scene has them (sPieces), its blasts,
// smoke and dust (sFx). It has no words, so none are written. Played on the first landing without the SNAG MACHINE
// (data/maps/Orre_OutskirtStand/scripts.inc), which it gives at its end; START skips it.
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "main.h"
#include "task.h"
#include "palette.h"
#include "script.h"
#include "event_data.h"
#include "orre.h"
#include "orre_people.h"
#include "orre_sound.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "sprite.h"
#include "constants/event_objects.h"
#include "o3d.h"
#include "constants/songs.h"
#include "sound.h"
#include "constants/rgb.h"

void MPNet_Log(const char *fmt, ...);
bool8 Orre_Vm_ScriptsOn(void);
void Orre_Vm_Stop(void);

// demoScene00-30 in order: the room the shot is in (the next scene's room is the one the scene before asked for) and
// the shot's resource id (cameraPlayAnime's; the data pack's index names its file)
static const struct { const char *room; u32 shot; } sScenes[] = {
    {"S2_out_1", 0x0B651800}, {"S2_out_1", 0x0B661800}, {"S2_bossroom_1", 0x0B871800}, {"S2_out_1", 0x0B831800},
    {"S2_bossroom_1", 0x0B881800}, {"S2_bossroom_1", 0x0B891800}, {"S2_out_3", 0x0CEF1800},
    {"S2_snatchroom_1", 0x0C3E1800}, {"S2_snatchroom_1", 0x0C401800}, {"S2_snatchroom_1", 0x0C411800},
    {"S2_snatchroom_1", 0x0C421800}, {"S2_hallway_1", 0x0C391800}, {"S2_out_3", 0x0CF01800},
    {"S2_out_3", 0x0CF11800}, {"S2_out_3", 0x0CF21800}, {"S2_out_3", 0x0CF31800}, {"S2_out_3", 0x0CF41800},
    {"S2_out_3", 0x0CF51800}, {"S2_out_3", 0x0CF61800}, {"S2_out_3", 0x0CF71800}, {"S2_out_3", 0x0CF91800},
    {"S2_out_3", 0x0CFA1800}, {"S2_out_3", 0x0CFB1800}, {"S2_out_3", 0x0CFC1800}, {"S2_out_3", 0x0CFD1800},
    {"S2_out_3", 0x0CFE1800}, {"S2_out_3", 0x0CFF1800}, {"S2_out_3", 0x0D001800}, {"S2_out_3", 0x0D011800},
    {"S2_out_3", 0x0D021800}, {"S2_out_3", 0x0D041800},
};

// Who is in each scene, in its order: whose look, the path they ride (the resource, its joint) and what a model plays,
// one after the other (0xFF: no more), the last one round and round with LOOP
enum { W_HERO, W_GONZAP, W_PEON1, W_PEON2, W_PEON3, W_CARDS, W_UMBREON = W_CARDS, W_SKARMORY, W_BIKE, W_RIDDEN };
#define NONE3 {0xFF, 0xFF, 0xFF, 0xFF}, FALSE
static const struct { u8 scene, who; u32 path; u8 joint, anim[4]; bool8 loop; } sCast[] = {
    {0, W_SKARMORY, 0x0B731000, 0, {6, 0xFF, 0xFF, 0xFF}, TRUE},
    {2, W_PEON2, 0x0B841004, 0, NONE3}, {2, W_PEON2, 0x0B841000, 0, NONE3}, {2, W_PEON2, 0x0B841001, 0, NONE3},
    {2, W_PEON2, 0x0B841002, 0, NONE3}, {2, W_PEON2, 0x0B841003, 0, NONE3},
    {4, W_PEON2, 0x0B851004, 0, NONE3}, {4, W_PEON2, 0x0B851003, 0, NONE3}, {4, W_PEON2, 0x0B851001, 0, NONE3},
    {4, W_PEON2, 0x0B851002, 0, NONE3}, {4, W_PEON2, 0x0B851000, 0, NONE3},
    {5, W_GONZAP, 0x0B861000, 0, NONE3}, {5, W_PEON2, 0x0B861001, 0, NONE3},
    {7, W_HERO, 0x10491000, 0, NONE3}, {8, W_HERO, 0x0C3B1000, 0, NONE3}, {9, W_HERO, 0x0C3C1000, 0, NONE3},
    {10, W_HERO, 0x0C3D1000, 0, NONE3},
    {11, W_GONZAP, 0x0C381000, 0, NONE3}, {11, W_PEON1, 0x0C381008, 0, NONE3}, {11, W_PEON2, 0x0C381001, 0, NONE3},
    {11, W_PEON3, 0x0C381002, 0, NONE3}, {11, W_PEON1, 0x0C381003, 0, NONE3}, {11, W_PEON2, 0x0C381004, 0, NONE3},
    {11, W_PEON3, 0x0C381005, 0, NONE3}, {11, W_PEON1, 0x0C381006, 0, NONE3}, {11, W_PEON1, 0x0C381007, 0, NONE3},
    {12, W_HERO, 0x0CE71001, 0, NONE3}, {12, W_UMBREON, 0x0CE71000, 0, {2, 0xFF, 0xFF, 0xFF}, TRUE},
    {13, W_HERO, 0x0CE81001, 0, NONE3}, {13, W_UMBREON, 0x0CE81000, 0, {2, 0xFF, 0xFF, 0xFF}, TRUE},
    {14, W_GONZAP, 0x0CE91000, 0, NONE3},
    {15, W_GONZAP, 0x0CEA1000, 0, NONE3}, {15, W_PEON3, 0x0CEA1006, 0, NONE3}, {15, W_PEON1, 0x0CEA1007, 0, NONE3},
    {15, W_PEON2, 0x0CEA1001, 0, NONE3}, {15, W_PEON1, 0x0CEA1002, 0, NONE3}, {15, W_PEON2, 0x0CEA1003, 0, NONE3},
    {15, W_PEON3, 0x0CEA1004, 0, NONE3}, {15, W_PEON2, 0x0CEA1005, 0, NONE3},
    {16, W_HERO, 0x0CEB1000, 0, NONE3},
    {17, W_BIKE, 0x0CEC1000, 0, {0, 0xFF, 0xFF, 0xFF}, TRUE},
    {18, W_UMBREON, 0x0CED1000, 0, {2, 0xFF, 0xFF, 0xFF}, TRUE}, {18, W_HERO, 0x0CED1001, 0, NONE3},
    {19, W_GONZAP, 0x0CEE1000, 0, NONE3}, {19, W_PEON1, 0x0CEE1002, 0, NONE3}, {19, W_PEON1, 0x0CEE1001, 0, NONE3},
    {20, W_RIDDEN, 0x0CF81000, 0, {0, 1, 2, 3}, FALSE},
    {21, W_RIDDEN, 0x0D031000, 0, {4, 5, 0xFF, 0xFF}, FALSE},
    {22, W_RIDDEN, 0x0D051000, 0, {7, 0xFF, 0xFF, 0xFF}, TRUE},
    {23, W_RIDDEN, 0x0D061000, 2, {7, 8, 0xFF, 0xFF}, FALSE}, {23, W_GONZAP, 0x0D061001, 0, NONE3},
    {23, W_PEON1, 0x0D061002, 0, NONE3},
    {24, W_RIDDEN, 0x0D071000, 0, {10, 0xFF, 0xFF, 0xFF}, FALSE}, {24, W_GONZAP, 0x0D071001, 0, NONE3},
    {24, W_PEON1, 0x0D071003, 0, NONE3}, {24, W_PEON1, 0x0D071002, 0, NONE3},
    {25, W_GONZAP, 0x0D081000, 0, NONE3}, {25, W_PEON1, 0x0D081008, 0, NONE3}, {25, W_PEON3, 0x0D081001, 0, NONE3},
    {25, W_PEON1, 0x0D081002, 0, NONE3}, {25, W_PEON2, 0x0D081003, 0, NONE3}, {25, W_PEON3, 0x0D081004, 0, NONE3},
    {25, W_PEON2, 0x0D081005, 0, NONE3}, {25, W_PEON1, 0x0D081006, 0, NONE3}, {25, W_PEON2, 0x0D081007, 0, NONE3},
    {26, W_RIDDEN, 0x0D091000, 0, {9, 0xFF, 0xFF, 0xFF}, TRUE}, {26, W_GONZAP, 0x0D091001, 0, NONE3},
    {26, W_PEON1, 0x0D091006, 0, NONE3}, {26, W_PEON1, 0x0D091002, 0, NONE3}, {26, W_PEON1, 0x0D091003, 0, NONE3},
    {26, W_PEON1, 0x0D091004, 0, NONE3}, {26, W_PEON1, 0x0D091005, 0, NONE3},
    {27, W_RIDDEN, 0x0D0A1000, 0, {9, 0xFF, 0xFF, 0xFF}, TRUE},
    {28, W_RIDDEN, 0x0D0B1000, 0, {11, 12, 0xFF, 0xFF}, FALSE},
    {29, W_GONZAP, 0x0D0C1000, 0, NONE3},
    {30, W_RIDDEN, 0x0D0D1000, 0, {9, 0xFF, 0xFF, 0xFF}, TRUE}, {30, W_SKARMORY, 0x0D0D1001, 0, {6, 0xFF, 0xFF, 0xFF}, TRUE},
};

// The hideout's own pieces a scene plays (the others wait: the walls whole, the gate shut to scene 14, open after)
#define WALLS_1 0x0B631000
#define WALLS_3 0x0CE61000
#define GATE_3 0x0CE61004
static const struct { u8 scene; u32 res; u8 anim; } sPieces[] = {
    {1, WALLS_1, 0}, {3, WALLS_1, 1}, {6, WALLS_3, 3}, {7, 0x06DC1000, 0}, {8, 0x06DC1000, 2}, {9, 0x06DC1000, 3},
    {10, 0x06DC1000, 4}, {13, WALLS_3, 3}, {14, GATE_3, 0}, {19, WALLS_3, 3}, {20, WALLS_3, 3}, {23, WALLS_3, 3},
    {24, WALLS_3, 3}, {25, WALLS_3, 0}, {26, WALLS_3, 1}, {29, WALLS_3, 2},
};

// Colosseum's particle banks (smallexplosion, bigexplosion, roomsmoke...) where their models have them, by O3D_FX_*
static const struct { u8 scene, kind; s16 x, y, z, size, start; } sFx[] = {
    {1, O3D_FX_BLAST, -51, 45, 120, 70, 14}, {1, O3D_FX_SMOKE, -51, 45, 120, 40, 60},
    {3, O3D_FX_BLAST, -51, 39, 120, 45, 0}, {3, O3D_FX_FIRE, -51, 39, 120, 35, 20},
    {6, O3D_FX_FIRE, -51, 39, 120, 35, -60},
    {7, O3D_FX_SMOKE, 0, 0, 0, 25, -60}, {8, O3D_FX_SMOKE, -10, 2, 42, 25, -60}, {9, O3D_FX_SMOKE, -20, 0, 9, 25, -60},
    {10, O3D_FX_SMOKE, -6, 10, 50, 25, -60},
    {13, O3D_FX_FIRE, -51, 39, 120, 35, -60}, {19, O3D_FX_FIRE, -51, 39, 120, 35, -60},
    {20, O3D_FX_FIRE, -51, 39, 120, 35, -60}, {23, O3D_FX_FIRE, -51, 39, 120, 35, -60},
    {24, O3D_FX_FIRE, -51, 39, 120, 35, -60},
    {25, O3D_FX_FIRE, -51, 39, 120, 35, -60}, {25, O3D_FX_BLAST, 10, 100, 100, 130, 58},
    {25, O3D_FX_BLAST, 60, 60, 110, 90, 76}, {25, O3D_FX_BLAST, -60, 60, 110, 90, 90},
    {26, O3D_FX_BLAST, 10, 100, 100, 150, 0}, {26, O3D_FX_BLAST, 60, 50, 110, 100, 20},
    {26, O3D_FX_FIRE, 10, 40, 100, 110, 20},
    {29, O3D_FX_FIRE, 0, -10, 150, 70, -60}, {29, O3D_FX_SMOKE, 0, 0, 120, 110, -60},
};

static const char *const sLook[W_CARDS] = {[W_GONZAP] = "boss_s_b1", [W_PEON1] = "snach_zako_b1",
                                           [W_PEON2] = "snach_zako_b2", [W_PEON3] = "snach_zako_b3"};
static const u8 sHeight[W_CARDS] = {17, 23, 17, 17, 17};   // (their models' heights, Colosseum's units)
#define CARD_FRAMES (9 * CARD_PX * CARD_PX)
static u16 *sCardPics;     // W_CARDS sheets of nine frames; the player's alone for the arrival's bike
static u32 sMoving[4];     // the scene's models: the things, what each plays next
static u8 sMovingCast[4], sMovingAt[4], sMovings;

// The player's look, their nine field frames (S N W, two steps each), whatever sprite they wear
static bool8 HeroFrames(u16 *out)
{
    static const u8 sAnim[9][2] = {{ANIM_STD_FACE_SOUTH, 0}, {ANIM_STD_FACE_NORTH, 0}, {ANIM_STD_FACE_WEST, 0},
                                   {ANIM_STD_GO_SOUTH, 0}, {ANIM_STD_GO_SOUTH, 2}, {ANIM_STD_GO_NORTH, 0},
                                   {ANIM_STD_GO_NORTH, 2}, {ANIM_STD_GO_WEST, 0}, {ANIM_STD_GO_WEST, 2}};
    const struct ObjectEvent *hero = &gObjectEvents[gPlayerAvatar.objectEventId];
    const struct ObjectEventGraphicsInfo *info = GetObjectEventGraphicsInfo(GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_STATE_NORMAL));
    static u16 sPic[32 * 64], sSmall[32 * 32];
    u32 i, x, y;
    if (info == NULL || info->images == NULL || info->anims == NULL || hero->spriteId >= MAX_SPRITES
     || info->width > 32 || info->height > 64 || info->width < 16 || info->height < 16)
        return FALSE;
    for (i = 0; i < 9; i++)
    {
        const union AnimCmd *cmd = &info->anims[sAnim[i][0]][sAnim[i][1]];
        const struct SpriteFrameImage *image = &info->images[cmd->frame.imageValue];
        u32 rows = info->height < 32 ? info->height : 32, x0 = (32 - info->width) / 2;
        if (image->data == NULL || image->size < info->width * info->height / 2)
            return FALSE;
        Orre_TilePic(sPic, image->data, info->width, info->height,
                     &gPlttBufferUnfaded[OBJ_PLTT_ID(gSprites[hero->spriteId].oam.paletteNum)], cmd->frame.hFlip);
        memset(sSmall, 0, sizeof(sSmall));
        for (y = 0; y < rows; y++)
            for (x = 0; x < info->width; x++)
                sSmall[(32 - rows + y) * 32 + x0 + x] = sPic[(info->height - rows + y) * info->width + x];
        O3D_CardFrame(out + i * CARD_PX * CARD_PX, sSmall);
    }
    return TRUE;
}

static bool8 CardPics(void)
{
    static u16 sPic[32 * 32];
    u32 who, i;
    if (sCardPics)
        return TRUE;
    if ((sCardPics = calloc(W_CARDS, CARD_FRAMES * 2)) == NULL)
        return FALSE;
    HeroFrames(sCardPics);
    for (who = W_GONZAP; who < W_CARDS; who++)
    {
        const u8 *frames;
        const u16 *pal;
        if (Orre_People_Field(Orre_People_Find(sLook[who]), &frames, &pal))
            for (i = 0; i < 9; i++)
            {
                Orre_TilePic(sPic, frames + i * 32 * 32 / 2, 32, 32, pal, FALSE);
                O3D_CardFrame(sCardPics + who * CARD_FRAMES + i * CARD_PX * CARD_PX, sPic);
            }
    }
    return TRUE;
}

static void CardsEnd(void)
{
    O3D_ThingsClear();
    free(sCardPics);
    sCardPics = NULL;
    sMovings = 0;
}

// The seat, from the joint the bike's body is on; the bike hides their legs
#define SEAT 1, 14.5f, 0.0f, -2.6f, 2.8f

void Orre_HeroOnBike(u32 thing)
{
    if (thing && CardPics() && HeroFrames(sCardPics))
    {
        O3D_Card(0, sCardPics, thing, SEAT);
        O3D_Effect(7, O3D_FX_DUST, 0, 0, -19.0f, 6.0f, 0, thing);
    }
}

static void Direct(u32 scene)
{
    u32 i, card = 0, fx = 0;
    O3D_ThingsClear();
    sMovings = 0;
    if (!CardPics())
        return;
    if (strcmp(sScenes[scene].room, "S2_out_1") == 0)
        O3D_ThingPlay(O3D_SetThing(WALLS_1), 0, 0.0f, FALSE), O3D_ThingStop(O3D_SetThing(WALLS_1));
    else if (strcmp(sScenes[scene].room, "S2_out_3") == 0)
    {
        O3D_ThingPlay(O3D_SetThing(WALLS_3), 0, 0.0f, FALSE), O3D_ThingStop(O3D_SetThing(WALLS_3));
        O3D_ThingEnd(O3D_SetThing(GATE_3), scene < 14 ? 1 : 0);
    }
    for (i = 0; i < ARRAY_COUNT(sPieces); i++)
        if (sPieces[i].scene == scene)
            O3D_ThingPlay(O3D_SetThing(sPieces[i].res), sPieces[i].anim, 0.0f, FALSE);
    for (i = 0; i < ARRAY_COUNT(sCast); i++)
    {
        u32 path, who = sCast[i].who, thing;
        if (sCast[i].scene != scene || (path = O3D_OpenThing(sCast[i].path)) == 0)
            continue;
        O3D_ThingPlay(path, 0, 0.0f, FALSE);
        if (who < W_CARDS)
        {
            O3D_Card(card++, sCardPics + who * CARD_FRAMES, path, sCast[i].joint, sHeight[who], 0.0f, 0.0f, 0.0f);
            continue;
        }
        thing = O3D_OpenThing(who == W_UMBREON ? 0x06BA0400 : who == W_SKARMORY ? 0x0B720400 : 0x06AF0400);
        if (thing == 0 || sMovings == ARRAY_COUNT(sMoving))
            continue;
        O3D_ThingRide(thing, path, sCast[i].joint);
        O3D_ThingPlay(thing, sCast[i].anim[0], 0.0f, sCast[i].loop && sCast[i].anim[1] == 0xFF);
        sMoving[sMovings] = thing, sMovingCast[sMovings] = i, sMovingAt[sMovings++] = 0;
        if (who == W_RIDDEN)
            O3D_Card(card++, sCardPics, thing, SEAT);
        if (who >= W_BIKE)
            O3D_Effect(7, O3D_FX_DUST, 0, 0, -19.0f, 6.0f, 0, path);
    }
    for (i = 0; i < ARRAY_COUNT(sFx); i++)
        if (sFx[i].scene == scene && fx < 7)
            O3D_Effect(fx++, sFx[i].kind, sFx[i].x, sFx[i].y, sFx[i].z, sFx[i].size, sFx[i].start, 0);
}

// The models go on to the next animation of theirs as one ends
static void DirectNext(void)
{
    u32 i;
    for (i = 0; i < sMovings; i++)
    {
        const u8 *anim = sCast[sMovingCast[i]].anim;
        if (sMovingAt[i] < 3 && anim[sMovingAt[i] + 1] != 0xFF && !O3D_ThingPlaying(sMoving[i]))
        {
            sMovingAt[i]++;
            O3D_ThingPlay(sMoving[i], anim[sMovingAt[i]], 0.0f, FALSE);
        }
    }
}

#define FLAG_ARRIVAL 0x8D0   // (Colosseum's: the opening is over, the bike drives up to the OUTSKIRT STAND: S1_out's)

enum { OP_ARRIVE = 100, OP_FADE_OUT = 0, OP_NEXT, OP_FADE_IN, OP_PLAY, OP_END, OP_END_FADE };

#define tState data[0]
#define tScene data[1]

static bool8 Play(u32 i)
{
    if (!O3D_SceneRoom(sScenes[i].room))
        return FALSE;
    if (!O3D_CamPlayId(sScenes[i].shot, 0.0f, FALSE))
        return FALSE;
    O3D_CamSetKeep(TRUE);
    Direct(i);
    MPNet_Log("orre opening: scene %u (%s)", i, sScenes[i].room);
    return TRUE;
}

static void Task_OrreOpening(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (JOY_NEW(START_BUTTON) && tState != OP_END && tState != OP_END_FADE)
    {
        tState = OP_END;   // (skipped)
        MPNet_Log("orre opening: skipped");
    }
    DirectNext();
    switch (tState)
    {
    case OP_FADE_OUT:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        tState = OP_NEXT;
        break;
    case OP_NEXT:
        if (gPaletteFade.active)
            break;
        // (a scene that won't play is passed over: the rest still plays)
        while (tScene < (s16)ARRAY_COUNT(sScenes) && !Play(tScene))
            tScene++;
        tState = tScene < (s16)ARRAY_COUNT(sScenes) ? OP_FADE_IN : OP_END;
        break;
    case OP_FADE_IN:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        tState = OP_PLAY;
        break;
    case OP_PLAY:
        if (!O3D_CamDone())
            break;
        tScene++;
        // (a cut within a room: straight on; a new room: through black, as floorRequestChange fades)
        if (tScene < (s16)ARRAY_COUNT(sScenes) && strcmp(sScenes[tScene].room, sScenes[tScene - 1].room) == 0)
        {
            if (!Play(tScene))
                tState = OP_FADE_OUT;
        }
        else
            tState = OP_FADE_OUT;
        break;
    case OP_END:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        tState = OP_END_FADE;
        break;
    case OP_END_FADE:
        if (gPaletteFade.active)
            break;
        O3D_CamSetKeep(FALSE);
        O3D_CamStop();
        O3D_SceneRoom(NULL);
        CardsEnd();
        Orre_SetFlag(ORRE_FLAG_SNAG_MACHINE, TRUE);   // (taken from the hideout: the opening's whole point)
        MPNet_Log("orre opening: done, the SNAG MACHINE");
        Orre_SetFlag(FLAG_ARRIVAL, TRUE);
        Orre_Vm_Stop();   // (the room starts anew, still black, and has the player drive up: its function 16)
        ScriptContext_Enable();
        gTasks[taskId].data[2] = 0;
        tState = OP_ARRIVE;
        break;
    case OP_ARRIVE:
        if (++gTasks[taskId].data[2] < 12)
            break;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        DestroyTask(taskId);
        break;
    }
}

// (special, waitstate) the opening, start to end
void Orre_Opening(void)
{
    u8 taskId = CreateTask(Task_OrreOpening, 80);
    gTasks[taskId].tState = OP_FADE_OUT;
    gTasks[taskId].tScene = 0;
}

// (special) VAR_RESULT: the opening is to play (ORRE's story on, no SNAG MACHINE yet)
void Orre_OpeningNeeded(void)
{
    gSpecialVar_Result = Orre_Vm_ScriptsOn() && !Orre_Flag(ORRE_FLAG_SNAG_MACHINE)
                      && !getenv("MOEMON_ORRE_NO_OPENING");   // (tests that start after it)
}

// ---- the train between THE UNDER's subway and the LAB's garage. Its rides are rooms of their own (138-141: no floor,
// a shot of the train going and one of it coming in, each a script that waits for both and links to the next:
// M4_subway_B3_ev_1 and the others' last function), shown here as the opening's rooms are. The SUBWAY KEY's
// floorLink(138) found no map before, and the train never left

static const struct
{
    u16 room, sound, next;
    const char *file;
    u32 train, shot;
} sTrain[] = {
    {138, 1216, 141, "M4_subway_B3_ev_1", 0x10851001, 0x10851800},
    {141, 1217, 0, "D1_garage_B2_2_ev_2", 0x10831001, 0x10831800},
    {140, 1216, 139, "D1_garage_B2_2_ev_1", 0x10841001, 0x10841800},
    {139, 1217, 0, "M4_subway_B3_ev_2", 0x10861001, 0x10861800},
};

enum { TR_BLACK, TR_ROOM, TR_PLAY, TR_NEXT, TR_DONE };
static u8 sTrainAt;
static bool8 sTraining;

static bool8 TrainRoom(void)
{
    u32 train;
    O3D_ThingsClear();
    if (!O3D_SceneRoom(sTrain[sTrainAt].file) || !O3D_CamPlayId(sTrain[sTrainAt].shot, 0.0f, FALSE))
        return FALSE;
    O3D_CamSetKeep(TRUE);
    train = O3D_SetThing(sTrain[sTrainAt].train);
    O3D_ThingPlay(train, 0, 0.0f, FALSE);
    if (CardPics())
        O3D_Card(0, sCardPics, train, 12, sHeight[W_HERO], 0.0f, 4.0f, 0.0f);   // (std070: the hero on its joint 12;
                                                                               // a sprite's face sits lower: over the console)
    OrreSound_Play(sTrain[sTrainAt].sound, 127, TRUE);
    MPNet_Log("orre train: room %u (%s)", sTrain[sTrainAt].room, sTrain[sTrainAt].file);
    return TRUE;
}

static void Task_OrreTrain(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (gPaletteFade.active)
        return;
    switch (tState)
    {
    case TR_BLACK:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        tState = TR_ROOM;
        break;
    case TR_ROOM:
        if (TrainRoom())
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            tState = TR_PLAY;
        }
        else
            tState = TR_NEXT;   // (an older pack without it: the train is there all the same)
        break;
    case TR_PLAY:
        if (!O3D_CamDone() || O3D_ThingPlaying(O3D_SetThing(sTrain[sTrainAt].train)))
            break;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        tState = TR_NEXT;
        break;
    case TR_NEXT:
        tState = TR_DONE;
        if (sTrain[sTrainAt].next)
        {
            u32 i;
            for (i = 0; i < ARRAY_COUNT(sTrain); i++)
                if (sTrain[i].room == sTrain[sTrainAt].next)
                    break;
            sTrainAt = i, tState = TR_ROOM;
        }
        break;
    case TR_DONE:
        O3D_CamSetKeep(FALSE);
        O3D_CamStop();
        O3D_SceneRoom(NULL);
        CardsEnd();
        sTraining = FALSE;
        DestroyTask(taskId);
        break;
    }
}

// floorLink(ROOM) to one of the train's rides: it plays; FALSE: not one
bool8 Orre_Train(u16 room)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sTrain); i++)
        if (sTrain[i].room == room)
        {
            sTrainAt = i, sTraining = TRUE;
            gTasks[CreateTask(Task_OrreTrain, 80)].tState = TR_BLACK;
            return TRUE;
        }
    return FALSE;
}

// The ride is still on (0), or the room the train came in by, the picture still black: floorGetPrevFloorID's answer
// for the train's own scripts, which put the player at that end
u16 Orre_TrainFrom(void)
{
    return sTraining ? 0 : sTrain[sTrainAt].room;
}
