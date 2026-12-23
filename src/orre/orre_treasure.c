// Moemon Kai: ORRE's treasures (docs/ORRE_HANDOFF.md "Treasures"): the red chests, the sparkles on the ground and EIN's
// FILES, Colosseum's own table (common_rel .data + 1163180, read from ORRE's data pack), its own models (t_box_00,
// kirari, bbook: tools/orre/build_pack.py POSES, drawn by o3d.c DrawProps) and its own words (orre_vm.c's treasure
// sequence: the decomp's floor_event.c floorEventCtrlTresure and floorEventGetTresure).
//
// A row's story flag says it was taken; another, if it has one, hides it until the story sets it. A chest stays, open;
// the others go. A chest closes its tile while it's there (as a story gate does: the map's grid has the floor under it).
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "o3d.h"
#include "orre.h"
#include "constants/event_object_movement.h"

void MPNet_Log(const char *fmt, ...);
const u8 *Orre_Vm_Data(u32 *size);
extern const u8 Orre_EventScript_Treasure[];

#define TREASURES 1163180         // common_rel .data (docs/ORRE_HANDOFF.md)
#define TREASURE_COUNT 1353424
#define TREASURE_SIZE 0x1C
#define ROOM_MAX 16
#define NEAR 6.0f                 // (Colosseum's units, a tile is 8: a chest is often off the middle of its own)

enum { KIND_CHEST = 1, KIND_FLOOR, KIND_FILE };

struct Treasure
{
    u8 kind, type, row;
    bool8 off;        // (its room's script keeps it out of sight: VANDER's gift in MT. BATTLE's crater)
    u16 count, got, appears;
    s16 angle;
    u32 item;
    float x, y, z;
    s16 tx, ty;
    bool8 here;       // (its story flag lets it be there, and it wasn't taken: a chest taken stays)
    u8 opening;       // frames since it was opened (the lid's poses), 0xFF: open
};

static struct Treasure sTre[ROOM_MAX];
static u32 sCount;
static u32 sTick;

static u32 Be32(const u8 *p) { return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static u16 Be16(const u8 *p) { return p[0] << 8 | p[1]; }
static float BeF(const u8 *p) { union { u32 u; float f; } v; v.u = Be32(p); return v.f; }

static void Look(struct Treasure *t)
{
    bool8 got = Orre_Flag(t->got);
    t->here = !t->off && (t->appears == 0 || Orre_Flag(t->appears)) && (t->kind == KIND_CHEST || !got);
}

void Orre_Treasure_RoomEntered(u16 room)
{
    u32 size, n, i;
    const u8 *d = Orre_Vm_Data(&size);
    sCount = 0;
    if (d == NULL || size < TREASURE_COUNT + 4)
        return;
    n = Be32(d + TREASURE_COUNT);
    for (i = 0; i < n && TREASURES + (i + 1) * TREASURE_SIZE <= size && sCount < ROOM_MAX; i++)
    {
        const u8 *r = d + TREASURES + i * TREASURE_SIZE;
        struct Treasure *t = &sTre[sCount];
        // (no item: the LAB's DNA samples, the e-Reader's, never handed out in this game)
        if (Be16(r + 4) != room || Be32(r + 12) == 0 || (r[0] >> 5) == 0 || (r[0] >> 5) > KIND_FILE)
            continue;
        memset(t, 0, sizeof(*t));
        t->row = i;
        t->kind = r[0] >> 5, t->type = r[0] >> 2 & 7, t->count = r[1] ? r[1] : 1;
        t->angle = (s16)Be16(r + 2);
        t->got = Be16(r + 6), t->appears = Be16(r + 8);
        t->item = Be32(r + 12);
        t->x = BeF(r + 16), t->y = BeF(r + 20), t->z = BeF(r + 24);
        if (!O3D_ColoToTile(t->x, t->z, &t->tx, &t->ty))
            continue;
        if (Orre_Flag(t->got))
            t->opening = 0xFF;
        Look(t);
        sCount++;
    }
}

void Orre_Treasure_SetDisp(u32 row, bool8 on)
{
    u32 i;
    for (i = 0; i < sCount; i++)
        if (sTre[i].row == row)
            sTre[i].off = !on, Look(&sTre[i]);
}

void Orre_Treasure_Clear(void)
{
    sCount = 0;
}

// Every overworld frame in a room: the story's flags, the lids opening, the chests' tiles closed
void Orre_Treasure_Frame(void)
{
    struct ObjectEvent *p = &gObjectEvents[gPlayerAvatar.objectEventId];
    u32 i;
    sTick++;
    for (i = 0; i < sCount; i++)
    {
        struct Treasure *t = &sTre[i];
        Look(t);
        if (t->opening && t->opening != 0xFF && ++t->opening > 12)
            t->opening = 0xFF;
        if (t->here && t->kind == KIND_CHEST && !(p->currentCoords.x - MAP_OFFSET == t->tx && p->currentCoords.y - MAP_OFFSET == t->ty))
            MapGridSetMetatileImpassabilityAt(t->tx + MAP_OFFSET, t->ty + MAP_OFFSET, TRUE);
    }
}

// The treasure the player faces (or, one lying on the ground, stands on): Orre_EventScript_Treasure with VAR_0x8004
const u8 *Orre_Treasure_InFront(void)
{
    struct ObjectEvent *p = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 x = p->currentCoords.x - MAP_OFFSET, y = p->currentCoords.y - MAP_OFFSET;
    s16 fx = x + (p->facingDirection == DIR_EAST) - (p->facingDirection == DIR_WEST);
    s16 fy = y + (p->facingDirection == DIR_SOUTH) - (p->facingDirection == DIR_NORTH);
    float cx, cz, best = 1e9f;
    s32 found = -1;
    u32 i;
    if (!O3D_TileToColo(fx, fy, &cx, &cz))
        return NULL;
    for (i = 0; i < sCount; i++)
    {
        const struct Treasure *t = &sTre[i];
        float dx = fabsf(t->x - cx), dz = fabsf(t->z - cz);
        if (!t->here || Orre_Flag(t->got))
            continue;   // (Colosseum: an open chest says nothing)
        if (t->kind != KIND_CHEST && t->tx == x && t->ty == y)
            dx = dz = 0;
        if (dx <= NEAR && dz <= NEAR && dx + dz < best)
            best = dx + dz, found = i;
    }
    if (found < 0)
        return NULL;
    gSpecialVar_0x8004 = found;
    return Orre_EventScript_Treasure;
}

// ... what it holds; it's opened (or taken) now. The type: 1 an item, 2 money, 3 an EIN FILE. 0: none
u32 Orre_Treasure_Take(u32 index, u32 *item, u32 *count, bool8 *chest)
{
    struct Treasure *t = &sTre[index];
    if (index >= sCount || !t->here || Orre_Flag(t->got))
        return 0;
    Orre_SetFlag(t->got, TRUE);
    t->opening = 1;
    *item = t->item, *count = t->count, *chest = t->kind == KIND_CHEST;
    MPNet_Log("orre: treasure %u: item %u x%u (flag %u)", index, t->item, t->count, t->got);
    return t->type;
}

// The models to draw this frame (o3d.c DrawProps)
u32 Orre_Treasure_Props(const char **model, float *x, float *y, float *z, float *angle, u32 max)
{
    static const char *const sChest[] = {"t_box_00@0", "t_box_00@1", "t_box_00@2", "t_box_00@3"};
    static const char *const sSparkle[] = {"kirari@0", "kirari@1", "kirari@2", "kirari@3", "kirari@4", "kirari@5", "kirari@6"};
    u32 i, n = 0;
    for (i = 0; i < sCount && n < max; i++)
    {
        const struct Treasure *t = &sTre[i];
        if (!t->here)
            continue;
        if (t->kind == KIND_CHEST)
            model[n] = sChest[t->opening == 0 ? 0 : t->opening == 0xFF ? 3 : t->opening < 5 ? 1 : t->opening < 10 ? 2 : 3];
        else
            model[n] = t->kind == KIND_FILE ? "bbook@0" : sSparkle[(sTick + i * 11) / 6 % ARRAY_COUNT(sSparkle)];
        x[n] = t->x, y[n] = t->y, z[n] = t->z, angle[n] = t->angle;
        n++;
    }
    return n;
}
