// Moemon Kai: the Shadow aura on the map (docs/SHADOW_POKEMON.md "In the A-Life"): dark violet smoke around a Shadow
// Pokémon that follows its Trainer or lives in the MOéMON GARDEN, ours or a friend's. Battles have their own, drawn over
// the frame (orre_aura.c); on the map windows, trees and people must cover it, so here it's a sprite of any size
// (mp_bigsprite.h) right behind the Pokémon's, its picture made from the outline of the frame the Pokémon shows.
// Whoever draws the Pokémon sets its sprite's mpAura (1 a flicker ... 7 the heart gauge full); Orre_FieldAura_Update
// (overworld.c, every frame once everything has moved) does the rest.
#include <string.h>
#include "global.h"
#include "mp.h"
#include "mp_bigsprite.h"
#include "orre_shadow.h"
#include "palette.h"
#include "sprite.h"
#include "constants/rgb.h"

#define TAG_AURA_PAL 0x5730
#define AURA_MAGIC 0x5AD0      // sprite data[7]
#define MAX_AURAS 12
#define SIDE 4                 // the smoke's room beside the outline
#define TOP 12                 // ... and above it
#define MAX_W 160
#define MAX_H 160
#define FRAME_TIME 5           // the smoke moves every so many frames

bool8 MP_IsReflectionSprite(struct Sprite *sprite);
bool8 MP_SpriteFeetRow(const struct Sprite *sp, s16 *row);

// 1 the smoke's edge, 2 its middle, 3 its heart, 4 a flicker
static const u16 sPalette[16] = {
    RGB(31, 0, 31), RGB(14, 5, 22), RGB(9, 2, 16), RGB(4, 1, 9), RGB(23, 11, 31),
};

struct Aura
{
    u8 spriteId, owner;        // MAX_SPRITES: none
    bool8 seen;
    const void *drawnFrom;     // the picture it was made from
    u8 timer;
    u8 seed;
    struct MpBigSprite big;
    u8 picture[8 + (MAX_W / 2) * MAX_H];
};
static struct Aura sAuras[MAX_AURAS];
static bool8 sInit;
static u16 sTime;
static u8 sSolid[MAX_W * MAX_H];   // 1: the Pokémon's own pixel

static const struct OamData sOam = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 2};
static const union AnimCmd sAnim[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd *const sAnims[] = {sAnim};
static const u8 sNoTile[32];
static const struct SpriteFrameImage sImages[] = {{sNoTile, sizeof(sNoTile)}};

static void SpriteCB_Aura(struct Sprite *sprite)
{
}

static const struct SpriteTemplate sTemplate = {
    .tileTag = TAG_NONE, .paletteTag = TAG_AURA_PAL, .oam = &sOam, .anims = sAnims, .images = sImages,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCB_Aura,
};

static bool8 IsOurs(const struct Aura *a)
{
    return a->spriteId < MAX_SPRITES && gSprites[a->spriteId].inUse && gSprites[a->spriteId].callback == SpriteCB_Aura
        && gSprites[a->spriteId].data[7] == (s16)(AURA_MAGIC + (a - sAuras));
}

static u8 Noise(s32 x, s32 y)
{
    u32 h = (u32)(x * 374761393) ^ (u32)(y * 668265263);
    h = (h ^ (h >> 13)) * 1274126177u;
    return h >> 24;
}

// A tongue's height in this column now (0-255): smooth across the columns and in time, so tongues lean and lap
static u32 Tongue(s32 x, s32 t)
{
    s32 gx = x / 4, fx = x % 4, gt = t / 3, ft = t % 3;
    s32 a = Noise(gx, gt) * (4 - fx) + Noise(gx + 1, gt) * fx, b = Noise(gx, gt + 1) * (4 - fx) + Noise(gx + 1, gt + 1) * fx;
    s32 v = (a * (3 - ft) + b * ft) / 12;
    return v * (Noise(x, t / 2) % 64 + 192) / 255;   // (a ragged top)
}

// The Pokémon's outline as it stands on screen now, into sSolid (W x H with the smoke's room round it); its place from
// the sprite's own point
static bool8 ReadOwner(const struct Sprite *o, s16 *dx, s16 *dy, u16 *w, u16 *h, const void **from)
{
    u16 pw, ph, x, y;
    if (o->mpBig != NULL)
    {
        const u8 *f = o->mpBig->frame, *px;
        u16 stride;
        if (f == NULL)
            return FALSE;
        *dx = (s16)(f[0] | (f[1] << 8));
        *dy = (s16)(f[2] | (f[3] << 8));
        pw = f[4] | (f[5] << 8), ph = f[6] | (f[7] << 8);
        if (pw == 0 || ph == 0 || pw + 2 * SIDE > MAX_W || ph + TOP + SIDE > MAX_H)
            return FALSE;
        *from = f;
        px = f + 8;
        stride = o->mpBig->bpp == 4 ? (pw + 1) / 2 : pw;
        *w = pw + 2 * SIDE, *h = ph + TOP + SIDE;
        memset(sSolid, 0, *w * *h);
        for (y = 0; y < ph; y++)
            for (x = 0; x < pw; x++)
            {
                u8 v = o->mpBig->bpp == 4 ? (px[y * stride + x / 2] >> ((x & 1) * 4)) & 0xF : px[y * stride + x];
                sSolid[(y + TOP) * *w + x + SIDE] = v != 0;
            }
    }
    else
    {
        const union AnimCmd *cmd;
        const u8 *px;
        if (o->images == NULL || o->anims == NULL || o->oam.shape != ST_OAM_SQUARE)
            return FALSE;
        cmd = &o->anims[o->animNum][o->animCmdIndex];
        if (cmd->type < 0)
            return FALSE;
        px = o->images[cmd->frame.imageValue].data;
        pw = ph = 8 << o->oam.size;
        if (px == NULL || o->images[cmd->frame.imageValue].size < pw * ph / 2)
            return FALSE;
        *from = px;
        *dx = o->centerToCornerVecX, *dy = o->centerToCornerVecY;
        *w = pw + 2 * SIDE, *h = ph + TOP + SIDE;
        memset(sSolid, 0, *w * *h);
        for (y = 0; y < ph; y++)
            for (x = 0; x < pw; x++)
            {
                u8 b = px[((y / 8) * (pw / 8) + x / 8) * 32 + (y % 8) * 4 + (x % 8) / 2];
                sSolid[(y + TOP) * *w + x + SIDE] = ((x & 1) ? b >> 4 : b & 0xF) != 0;
            }
    }
    *dx -= SIDE, *dy -= TOP;
    return TRUE;
}

static void Put4(u8 *px, u16 stride, u16 x, u16 y, u8 c)
{
    u8 *b = &px[y * stride + x / 2];
    *b = (x & 1) ? (*b & 0x0F) | (c << 4) : (*b & 0xF0) | c;
}

// The smoke: a thin rim hugging the outline, and tongues rising from its tops, higher the darker its heart
static void Draw(struct Aura *a, u16 w, u16 h, u8 strength)
{
    u8 *px = a->picture + 8;
    u16 stride = (w + 1) / 2;
    s32 x, y, t = sTime / FRAME_TIME + a->seed;
    s32 reach = 2 + strength * (TOP - 3) / 7;   // the tallest tongue
    memset(px, 0, stride * h);
    for (x = 0; x < w; x++)
    {
        s32 above = 0x7FFF;   // how far above its own pixels, in this column (from the bottom up)
        for (y = h - 1; y >= 0; y--)
        {
            const u8 *s = &sSolid[y * w + x];
            bool8 beside;
            u8 c = 0;
            if (*s)
            {
                above = 0;
                continue;
            }
            if (above != 0x7FFF)
                above++;
            beside = (x > 0 && s[-1]) || (x < w - 1 && s[1]) || (y > 0 && s[-w]) || (y < h - 1 && s[w]);
            if (above != 0x7FFF && above <= TOP)
            {
                s32 tall = reach * (Tongue(x, t) + 30) / 230;
                if (above <= tall)
                    c = above * 3 <= tall ? 3 : above * 3 <= tall * 2 ? 2 : 1;
                else if (above == tall + 2 && strength >= 3 && tall > 2 && Noise(x, t / 2) > 215)
                    c = 1;   // (a wisp torn off its top)
                if (c && above > 1 && Noise(x, y + t) > 247)
                    c = 4;
            }
            if (c == 0 && beside && Noise(x / 2 + t / 3, y / 2) < 90 + strength * 22)
                c = 2;
            else if (c == 0 && !beside && strength >= 4 && Noise((x + t) / 2, y / 2) > 215
                  && ((x > 1 && s[-2]) || (x < w - 2 && s[2])))
                c = 1;   // (a wisp at its side)
            if (c)
                Put4(px, stride, x, y, c);
        }
    }
}

static struct Aura *Find(u8 owner)
{
    u8 i;
    struct Aura *none = NULL;
    for (i = 0; i < MAX_AURAS; i++)
    {
        if (IsOurs(&sAuras[i]))
        {
            if (sAuras[i].owner == owner)
                return &sAuras[i];
        }
        else if (none == NULL)
            none = &sAuras[i];
    }
    if (none == NULL)
        return NULL;
    if (IndexOfSpritePaletteTag(TAG_AURA_PAL) == 0xFF && MP_AllocCoopPalette(TAG_AURA_PAL, sPalette) == 0xFF)
        return NULL;
    none->spriteId = CreateSprite(&sTemplate, 0, 0, 0);
    if (none->spriteId >= MAX_SPRITES)
    {
        none->spriteId = MAX_SPRITES;
        return NULL;
    }
    gSprites[none->spriteId].data[7] = AURA_MAGIC + (none - sAuras);
    gSprites[none->spriteId].mpBig = &none->big;
    none->owner = owner;
    none->drawnFrom = NULL;
    none->seed = owner * 13;
    return none;
}

static void Around(u8 owner)
{
    struct Sprite *o = &gSprites[owner], *s;
    struct Aura *a = Find(owner);
    const void *from;
    s16 dx, dy, feet = 0;
    u16 w, h;
    u8 pal;
    if (a == NULL)
        return;
    s = &gSprites[a->spriteId];
    a->seen = TRUE;
    if (a->timer)
        a->timer--;
    if (!ReadOwner(o, &dx, &dy, &w, &h, &from))
    {
        s->invisible = TRUE;
        return;
    }
    if (from != a->drawnFrom || a->timer == 0)
    {
        u8 *f = a->picture;
        a->drawnFrom = from;
        a->timer = FRAME_TIME;
        Draw(a, w, h, o->mpAura > 7 ? 7 : o->mpAura);
        f[0] = dx & 0xFF, f[1] = (dx >> 8) & 0xFF, f[2] = dy & 0xFF, f[3] = (dy >> 8) & 0xFF;
        f[4] = w & 0xFF, f[5] = w >> 8, f[6] = h & 0xFF, f[7] = h >> 8;
        a->big.frame = f;
    }
    a->big.bpp = 4;
    a->big.colorCount = 16;
    a->big.lift = o->mpBig ? o->mpBig->lift : 0;
    a->big.shift = o->mpBig ? o->mpBig->shift : 0;
    // (sprite scaling shrinks it toward the same point as the Pokémon: mp_bigsprite.c)
    a->big.footed = TRUE;
    if (o->mpBig)
        a->big.footY = o->mpBig->footY, a->big.footed = o->mpBig->footed;
    else if (MP_SpriteFeetRow(o, &feet))
        a->big.footY = feet;
    pal = IndexOfSpritePaletteTag(TAG_AURA_PAL);
    if (pal != 0xFF)
        s->oam.paletteNum = pal;
    s->x = o->x, s->y = o->y, s->x2 = o->x2, s->y2 = o->y2;
    s->coordOffsetEnabled = o->coordOffsetEnabled;
    s->centerToCornerVecX = o->centerToCornerVecX;   // (a 3D map places a sprite by its feet: with its Pokémon, sprite.c)
    s->centerToCornerVecY = o->centerToCornerVecY;
    s->mpScale = o->mpScale;
    s->oam.priority = o->oam.priority;
    s->subpriority = o->subpriority < 255 ? o->subpriority + 1 : 255;
    s->invisible = pal == 0xFF;
}

void Orre_FieldAura_Update(void)
{
    u32 i;
    if (!sInit)
    {
        for (i = 0; i < MAX_AURAS; i++)
            sAuras[i].spriteId = MAX_SPRITES;
        sInit = TRUE;
    }
    sTime++;
    for (i = 0; i < MAX_AURAS; i++)
        sAuras[i].seen = FALSE;
    for (i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *o = &gSprites[i];
        // (none in the water, up a tree or in the ground: only part of it shows then)
        if (o->inUse && o->mpAura && !o->invisible && !o->mpClipOn && !MP_IsReflectionSprite(o))
            Around(i);
    }
    for (i = 0; i < MAX_AURAS; i++)
        if (!sAuras[i].seen && sAuras[i].spriteId != MAX_SPRITES)
        {
            if (IsOurs(&sAuras[i]))
                DestroySprite(&gSprites[sAuras[i].spriteId]);
            sAuras[i].spriteId = MAX_SPRITES;
        }
}
