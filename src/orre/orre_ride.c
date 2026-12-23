// Moemon Kai: the ride between ORRE's places (the user's plan, 2026-11-07: docs/ORRE_HANDOFF.md "The bike ride"): the SS
// TIDAL's porthole scene (field_special_scene.c) with Colosseum's bike in the ship's place, over the desert its own
// rides are filmed in (gs_title.c worldMapBikeRide). Drawn into a 240x160 picture the world map's screen shows once a
// place is chosen (worldmap.c WM_RIDE), from "ride/scene.bin" (tools/orre/ride.py, in ORRE's data pack; a pack without
// it: no ride, straight to the place). The player rides as they look on the field, RUI in the sidecar while she's
// along, else the POKeMON walking with the player, or their first. It faces the way the map says the place lies, and
// lasts as long as Colosseum's; A, B or START ends it.
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"
#include "mp.h"
#include "orre.h"
#include "orre_data.h"

#define W 240
#define H 160
#define HORIZON 94          // the desert's rows; the sand from here down
#define TOP 12              // rows above the bike's picture that its riders reach into
#define LAYER_W 104
#define LAYER_H (56 + TOP)
#define SOLID 0x8000
#define PUFFS 6

static struct
{
    u8 *d;
    const u8 *pano, *sand, *bike;
    u16 panoW, panoH, sandS, bikeW, bikeH, wheels;
    u16 rider[32 * 64], mate[32 * 64];   // RGB555, SOLID where drawn; facing right
    u8 riderW, riderH, mateW, mateH;
    bool8 west, icon;
    u16 start;          // the desert's column it starts at
    u16 icon2[32 * 32]; // a POKeMON's second frame
} R;

static u16 Px(const u8 *p, u32 i) { return p[i * 2] | p[i * 2 + 1] << 8; }

// A GBA picture (4bpp, 1D) as pixels
void Orre_TilePic(u16 *out, const u8 *gfx, u32 w, u32 h, const u16 *pal, bool8 flip)
{
    u32 x, y;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
        {
            const u8 *tile = gfx + ((y / 8) * (w / 8) + x / 8) * 32;
            u8 b = tile[(y % 8) * 4 + (x % 8) / 2];
            u8 v = x & 1 ? b >> 4 : b & 15;
            out[y * w + (flip ? w - 1 - x : x)] = v ? pal[v] | SOLID : 0;
        }
}

// Someone on the field (their object), standing and facing right
static bool8 Person(const struct ObjectEvent *obj, u16 graphicsId, u16 *out, u8 *w, u8 *h)
{
    const struct ObjectEventGraphicsInfo *info = GetObjectEventGraphicsInfo(graphicsId);
    const union AnimCmd *cmd;
    const struct SpriteFrameImage *image;
    if (info == NULL || info->images == NULL || info->anims == NULL || obj->spriteId >= MAX_SPRITES
     || info->width > 32 || info->height > 64 || info->width < 16)
        return FALSE;
    cmd = info->anims[ANIM_STD_FACE_EAST];
    image = &info->images[cmd->frame.imageValue];
    if (image->data == NULL || image->size < info->width * info->height / 2)
        return FALSE;
    *w = info->width, *h = info->height;
    Orre_TilePic(out, image->data, *w, *h, &gPlttBufferUnfaded[OBJ_PLTT_ID(gSprites[obj->spriteId].oam.paletteNum)], cmd->frame.hFlip);
    return TRUE;
}

static struct Pokemon *RidingMon(void)
{
    struct Pokemon *mon = MP_Follower_LocalMon();
    u32 i;
    if (mon != NULL)
        return mon;
    for (i = 0; i < PARTY_SIZE; i++)
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            return &gPlayerParty[i];
    return NULL;
}

void Orre_Ride_End(void)
{
    free(R.d);
    memset(&R, 0, sizeof(R));
}

// FALSE: the pack has no ride (an old one)
bool8 Orre_Ride_Begin(bool8 west, u32 place)
{
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    const struct ObjectEvent *partner = Orre_Npc_Partner();
    struct Pokemon *mon;
    u32 size, need;
    Orre_Ride_End();
    if ((R.d = OrreData_Read("ride/scene.bin", &size)) == NULL || size < 20 || memcmp(R.d, "RIDE", 4) != 0)
    {
        Orre_Ride_End();
        return FALSE;
    }
    R.panoW = Px(R.d + 4, 0), R.panoH = Px(R.d + 4, 1), R.sandS = Px(R.d + 4, 2);
    R.bikeW = Px(R.d + 4, 4), R.bikeH = Px(R.d + 4, 5), R.wheels = Px(R.d + 4, 6);
    need = 20 + 2 * ((u32)R.panoW * R.panoH + (u32)R.sandS * R.sandS + (u32)R.bikeW * R.bikeH * (R.wheels + 1));
    if (R.panoH != HORIZON || R.bikeW != LAYER_W || R.bikeH + TOP != LAYER_H || R.sandS == 0 || R.panoW == 0 || R.wheels == 0 || size < need)
    {
        Orre_Ride_End();
        return FALSE;
    }
    R.pano = R.d + 20;
    R.sand = R.pano + 2 * (u32)R.panoW * R.panoH;
    R.bike = R.sand + 2 * (u32)R.sandS * R.sandS;
    R.west = west;
    R.start = place * 331 % R.panoW;   // (each place its own stretch of desert, as Colosseum goes round its ten cameras)
    if (!Person(player, GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_STATE_NORMAL), R.rider, &R.riderW, &R.riderH))
        R.riderW = 0;
    if (partner == NULL || !Person(partner, OBJ_GFX_ID(partner), R.mate, &R.mateW, &R.mateH))
    {
        R.mateW = 0;
        if ((mon = RidingMon()) != NULL)
        {
            u16 species = GetMonData(mon, MON_DATA_SPECIES);
            const u8 *icon = GetMonIconPtr(species, GetMonData(mon, MON_DATA_PERSONALITY), TRUE);
            const u16 *pal = GetValidMonIconPalettePtr(species);
            if (icon != NULL && pal != NULL)
            {
                R.mateW = R.mateH = 32;
                R.icon = TRUE;
                Orre_TilePic(R.mate, icon, 32, 32, pal, TRUE);
                Orre_TilePic(R.icon2, icon + 0x200, 32, 32, pal, TRUE);
            }
        }
    }
    return TRUE;
}

static void Lay(u16 *layer, const u16 *pic, u32 w, u32 h, u32 rows, s32 x0, s32 y0)
{
    u32 x, y;
    for (y = 0; y < rows && y < h; y++)
        for (x = 0; x < w; x++)
        {
            s32 lx = x0 + (s32)x, ly = y0 + (s32)y;
            if ((pic[y * w + x] & SOLID) && lx >= 0 && lx < LAYER_W && ly >= 0 && ly < LAYER_H)
                layer[ly * LAYER_W + lx] = pic[y * w + x];
        }
}

static void LayBike(u16 *layer, u32 frame)
{
    const u8 *p = R.bike + 2 * (u32)R.bikeW * R.bikeH * frame;
    u32 i;
    for (i = 0; i < (u32)R.bikeW * R.bikeH; i++)
        if (Px(p, i) & SOLID)
            layer[TOP * LAYER_W + i] = Px(p, i);
}

static u16 Mix(u16 a, u16 b, u32 n)   // A with N sixteenths of B
{
    u32 k, out = 0;
    for (k = 0; k < 15; k += 5)
        out |= ((((a >> k) & 31) * (16 - n) + ((b >> k) & 31) * n) >> 4) << k;
    return out;
}

// The ride at frame T, into OUT (240 x 160, RGB555)
void Orre_Ride_Draw(u16 *out, u32 t)
{
    static const u16 sHaze = RGB(28, 25, 18), sDust = RGB(31, 30, 27), sShade = RGB(11, 8, 4);
    u16 layer[LAYER_W * LAYER_H] = {0};
    s32 way = R.west ? -1 : 1;
    s32 x, y, i, left, top;
    if (R.d == NULL)
        return;
    for (y = 0; y < HORIZON; y++)
        for (x = 0; x < W; x++)
        {
            s32 u = ((s32)R.start + way * (s32)(t / 4) + x) % R.panoW;
            out[y * W + x] = Px(R.pano, y * R.panoW + (u < 0 ? u + R.panoW : u)) & 0x7FFF;
        }
    for (y = HORIZON; y < H; y++)
    {
        // (the sand in perspective: a row's texels across and down by how far it lies, 8.8)
        s32 far = y - HORIZON + 1;
        s32 across = 0x73 * 58 / far;
        s32 v = (1600 / far + 7) % R.sandS;
        s32 along = way * (s32)t * 0x300;
        s32 haze = far < 16 ? 16 - far : 0;
        for (x = 0; x < W; x++)
        {
            s32 u = ((x - W / 2) * across + along) >> 8;
            u %= R.sandS;
            out[y * W + x] = Mix(Px(R.sand, v * R.sandS + (u < 0 ? u + R.sandS : u)) & 0x7FFF, sHaze, haze);
        }
    }
    // the bike and who's on it, facing right; the riders sit a row lower as it jolts
    LayBike(layer, (t / 2) % R.wheels);
    if (R.riderW)
        Lay(layer, R.rider, R.riderW, R.riderH, R.riderH - 3, 44 - R.riderW / 2, TOP + 31 - R.riderH);
    if (R.mateW && R.icon)
        Lay(layer, (t / 16) & 1 ? R.icon2 : R.mate, 32, 32, 30, 11, TOP + 7);
    else if (R.mateW)
        Lay(layer, R.mate, R.mateW, R.mateH, R.mateH - 4, 27 - R.mateW / 2, TOP + 39 - R.mateH);
    LayBike(layer, R.wheels);
    // it draws ahead across the picture as the ship does, and jolts over the sand
    left = 44 + (s32)t * 48 / ORRE_RIDE_FRAMES;
    if (R.west)
        left = W - LAYER_W - left;
    top = 96 - TOP + ((t % 23) == 5 || (t % 23) == 6 || (t % 37) == 20);
    for (y = 0; y < 7; y++)
        for (x = 0; x < 92; x++)
        {
            s32 dx = x * 2 - 91, dy = (y * 2 - 6) * 13;
            if (dx * dx + dy * dy <= 91 * 91)
            {
                u16 *p = &out[(147 + y) * W + left + 5 + x];
                *p = Mix(*p, sShade, 6);
            }
        }
    // the dust its wheel throws up behind it
    for (i = 0; i < PUFFS; i++)
    {
        s32 age = (t + i * 5) % (PUFFS * 5), turn = (t + i * 5) / (PUFFS * 5) * 7 + i * 3;
        s32 r = 2 + age / 5, cx = 8 - age * 3 / 2, cy = 150 - age / 4 - (turn % 4);
        if (R.west)
            cx = LAYER_W - 1 - cx;
        cx += left;
        for (y = -r; y <= r; y++)
            for (x = -r; x <= r; x++)
                if (x * x + y * y <= r * r && cx + x >= 0 && cx + x < W && cy + y >= HORIZON && cy + y < H)
                {
                    u16 *p = &out[(cy + y) * W + cx + x];
                    *p = Mix(*p, sDust, 13 - age / 3);
                }
    }
    for (y = 0; y < LAYER_H; y++)
        for (x = 0; x < LAYER_W; x++)
        {
            u16 c = layer[y * LAYER_W + (R.west ? LAYER_W - 1 - x : x)];
            if ((c & SOLID) && left + x >= 0 && left + x < W)
                out[(top + y) * W + left + x] = c & 0x7FFF;
        }
}
