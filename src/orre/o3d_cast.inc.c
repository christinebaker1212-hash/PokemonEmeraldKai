// What Colosseum's scripts and scenes move themselves (included by o3d.c; the data: tools/orre/cast.py): a room's own
// pieces (a train, a lift, a machine: std114-117), models that move (the UFO, EVICE's helicopter, HO-OH, the opening's
// bike), the paths they ride (a model of nothing but an animated joint: std070), people as cards in the opening's rooms,
// and its blasts and smoke. Everything here is a "thing": THING_SET + a model set of the room shown, THING_MODEL + a
// moving model, THING_OPEN + one a script opened (std112: a path, or a model). Colosseum's frames: 30 a second.

#define THING_SET 0x100
#define THING_MODEL 0x200
#define THING_OPEN 0x300

typedef float Mtx34[12];

// (the opening's people: DrawCard)
#define CARDS 16
static struct { bool8 on; const u16 *px; u32 thing, part; float height, off[3]; u8 top, rows; } sCards[CARDS];
// (blasts, smoke and dust: DrawEffects)
#define EFFECTS 8
static struct { u8 kind; float at[3], size; s32 start; u32 thing; s32 age; } sFx[EFFECTS];

#define MOVERS 16
static struct
{
    char name[24];
    OMap m;
    bool8 placed;      // drawn at BASE this frame or the last (a rider's place: ThingPart)
    Mtx34 base;
} sMover[MOVERS];

#define OPENS 24
static struct
{
    bool8 on, playing, loop, arrival;
    s8 model;          // a moving model (sMover's), -1: a path
    float *path;       // samples x joints 3x4 matrices
    u32 period, count, joints;
    float frame;
    u32 on2, part;     // what it rides (std070), 0: nothing
} sOpen[OPENS];

static struct { bool8 on; u8 localId; u32 thing, part; float off[3]; } sRiders[8];

static void Identity(Mtx34 m)
{
    memset(m, 0, sizeof(Mtx34));
    m[0] = m[5] = m[10] = 1.0f;
}

static void MtxMul(Mtx34 out, const Mtx34 a, const Mtx34 b)
{
    u32 r, c;
    for (r = 0; r < 3; r++)
        for (c = 0; c < 4; c++)
            out[r * 4 + c] = a[r * 4] * b[c] + a[r * 4 + 1] * b[4 + c] + a[r * 4 + 2] * b[8 + c] + (c == 3 ? a[r * 4 + 3] : 0.0f);
}

static bool8 ZeroMtx(const float *m)
{
    return m[0] == 0.0f && m[1] == 0.0f && m[2] == 0.0f && m[5] == 0.0f && m[10] == 0.0f;
}

// Between samples AT and AT + 1 (a hidden piece is never blended into sight)
static void MtxLerp(Mtx34 out, const float *a, const float *b, float t)
{
    u32 i;
    if (ZeroMtx(a) || ZeroMtx(b))
    {
        memcpy(out, a, sizeof(Mtx34));
        return;
    }
    for (i = 0; i < 12; i++)
        out[i] = a[i] + (b[i] - a[i]) * t;
}

static void SampleAt(float frame, u32 period, u32 count, u32 *a, u32 *b, float *t)
{
    float s = period && count > 1 ? frame * (count - 1) / period : 0.0f;
    if (s < 0.0f)
        s = 0.0f;
    *a = (u32)s;
    if (*a >= count)
        *a = count - 1;
    *b = *a + 1 < count ? *a + 1 : *a;
    *t = s - *a;
    if (*t > 1.0f)
        *t = 1.0f;
}

// ---- a set's pose this frame, on its meshes
static void PoseObj(OMap *g, OObj *o)
{
    const OObjAnim *an = o->anim < o->na ? &o->a[o->anim] : NULL;
    float S = 16.0f / g->tile, t;
    float lo[3], hi[3];
    u32 i, j, k, a, b;
    if (an == NULL || an->count == 0)
        an = NULL;
    else
        SampleAt(o->frame, an->period, an->count, &a, &b, &t);
    for (i = 0; i < o->n; i++)
    {
        OMesh *me;
        if (o->mesh[i] < 0)
            continue;
        me = &g->mesh[o->mesh[i]];
        me->hide = o->hidden;
        if (o->hidden || an == NULL || me->v0 == NULL)
            continue;
        if (o->kind == 1)
        {
            Mtx34 m;
            if (o->mj[i] < 0)
                continue;
            MtxLerp(m, an->mats + (a * o->nj + o->mj[i]) * 12, an->mats + (b * o->nj + o->mj[i]) * 12, t);
            if (ZeroMtx(m))
            {
                me->hide = TRUE;
                continue;
            }
            for (k = 0; k <= me->count; k++)
            {
                const float *src = k < me->count ? &me->v0[k].x : me->c0;
                float *dst = k < me->count ? &me->v[k].x : me->c;
                float px = src[0] / S + g->x0, py = src[1] / S, pz = src[2] / S + g->z0;
                dst[0] = (m[0] * px + m[1] * py + m[2] * pz + m[3] - g->x0) * S;
                dst[1] = (m[4] * px + m[5] * py + m[6] * pz + m[7]) * S;
                dst[2] = (m[8] * px + m[9] * py + m[10] * pz + m[11] - g->z0) * S;
            }
        }
        else if (me->vi)
        {
            const s16 *va = an->vtx + (a * o->nverts + me->vbase) * 3, *vb = an->vtx + (b * o->nverts + me->vbase) * 3;
            for (k = 0; k < me->count; k++)
            {
                j = me->vi[k] * 3;
                me->v[k].x = ((va[j] + (vb[j] - va[j]) * t) / 64.0f - g->x0) * S;
                me->v[k].y = (va[j + 1] + (vb[j + 1] - va[j + 1]) * t) / 64.0f * S;
                me->v[k].z = ((va[j + 2] + (vb[j + 2] - va[j + 2]) * t) / 64.0f - g->z0) * S;
                if (k == 0)
                    memcpy(lo, &me->v[0].x, sizeof(lo)), memcpy(hi, &me->v[0].x, sizeof(hi));
                for (j = 0; j < 3; j++)
                {
                    float q = (&me->v[k].x)[j];
                    lo[j] = q < lo[j] ? q : lo[j], hi[j] = q > hi[j] ? q : hi[j];
                }
            }
            for (j = 0; j < 3 && me->count; j++)
                me->c[j] = (lo[j] + hi[j]) / 2;
            me->r = me->count ? sqrtf((hi[0] - lo[0]) * (hi[0] - lo[0]) + (hi[1] - lo[1]) * (hi[1] - lo[1])
                                      + (hi[2] - lo[2]) * (hi[2] - lo[2])) / 2 : 0.0f;
        }
    }
}

static void Step1(float *frame, u32 period, bool8 loop, bool8 *playing)
{
    if (!*playing)
        return;
    *frame += 0.5f;
    if (*frame < period)
        return;
    if (loop)
        *frame = period ? *frame - period : 0.0f;
    else
        *frame = period, *playing = FALSE;
}

static void StepObjs(OMap *g)
{
    u32 i;
    for (i = 0; i < g->nobj; i++)
    {
        OObj *o = &g->obj[i];
        Step1(&o->frame, o->anim < o->na ? o->a[o->anim].period : 0, o->loop, &o->playing);
        PoseObj(g, o);
    }
}

static void ResetObjs(OMap *g)
{
    u32 i;
    for (i = 0; i < g->nobj; i++)
    {
        g->obj[i].hidden = FALSE;
        g->obj[i].anim = 0, g->obj[i].frame = 0.0f;
        g->obj[i].loop = g->obj[i].playing = TRUE;   // (floorOpenObject: every model's first animation, round and round)
    }
}

// ---- the things
static s32 Mover(const char *name)
{
    u32 i, k;
    char file[32];
    for (i = 0; i < MOVERS; i++)
    {
        if (sMover[i].name[0] == 0)
        {
            snprintf(sMover[i].name, sizeof(sMover[i].name), "%s", name);
            snprintf(file, sizeof(file), "@%s", name);
            if (RoomLoad(&sMover[i].m, file, -1))
            {
                for (k = 0; k < sMover[i].m.nmesh; k++)
                    sMover[i].m.mesh[k].alpha = 31, sMover[i].m.mesh[k].solid = TRUE, sMover[i].m.mesh[k].glow = GLOW_NONE;
                ResetObjs(&sMover[i].m);
            }
        }
        if (strcmp(sMover[i].name, name) == 0)
            return sMover[i].m.ok && sMover[i].m.nobj ? (s32)i : -1;
    }
    return -1;
}

static OObj *ThingObj(u32 thing, OMap **map)
{
    OMap *g = (OMap *)Drawn();
    u32 i, n = thing & 0xFF;
    if ((thing & ~0xFF) == THING_SET && g)
    {
        for (i = 0; i < g->nobj; i++)
            if (g->obj[i].set == n)
            {
                if (map)
                    *map = g;
                return &g->obj[i];
            }
    }
    else if ((thing & ~0xFF) == THING_OPEN && n < OPENS && sOpen[n].on && sOpen[n].model >= 0)
        thing = THING_MODEL + sOpen[n].model, n = sOpen[n].model;
    if ((thing & ~0xFF) == THING_MODEL && n < MOVERS && sMover[n].m.ok && sMover[n].m.nobj)
    {
        if (map)
            *map = &sMover[n].m;
        return &sMover[n].m.obj[0];
    }
    return NULL;
}

static bool8 ResName(u32 res, char *out, int size)
{
    char full[64], *cut;
    if (!OrreData_ResourceName(res, full, sizeof(full)))
        return FALSE;
    cut = strrchr(full, '/');
    snprintf(out, size, "%s", cut ? cut + 1 : full);
    return TRUE;
}

// A resource of the room shown (0xRRRR10NN: its model set NN)
u32 O3D_SetThing(u32 res)
{
    const char *file = sSceneOn && sScene.ok ? sSceneFile : O3D_RoomFile(NULL);
    char name[40];
    size_t len;
    if ((res & 0xFF00) != 0x1000 || file == NULL || !ResName((res & 0xFFFF0000) | 0x0200, name, sizeof(name)))
        return 0;
    len = strlen(file);
    if (strncmp(name, file, len) != 0 || name[len] != '.' || ThingObj(THING_SET + (res & 0xFF), NULL) == NULL)
        return 0;
    return THING_SET + (res & 0xFF);
}

u32 O3D_ModelThing(const char *name)
{
    s32 i = name && PackOpen() ? Mover(name) : -1;
    return i >= 0 ? THING_MODEL + i : 0;
}

// std112: a resource opened by a script, a path or a model; 0: neither is here
u32 O3D_OpenThing(u32 res)
{
    char file[32];
    u32 i, size;
    u8 *d;
    for (i = 0; i < OPENS && sOpen[i].on; i++)
        ;
    if (i == OPENS)
        return 0;
    snprintf(file, sizeof(file), "path/%08x.bin", res);
    d = OrreData_Read(file, &size);
    memset(&sOpen[i], 0, sizeof(sOpen[i]));
    if (d)
    {
        memcpy(&sOpen[i].period, d, 4), memcpy(&sOpen[i].count, d + 4, 4), memcpy(&sOpen[i].joints, d + 8, 4);
        if (size < 12 || sOpen[i].count == 0 || sOpen[i].joints == 0 || size < 12 + sOpen[i].count * sOpen[i].joints * 48)
        {
            free(d);
            return 0;
        }
        sOpen[i].path = malloc(size - 12);
        memcpy(sOpen[i].path, d + 12, size - 12);
        free(d);
        sOpen[i].model = -1;
    }
    else
    {
        char name[40], stem[24];
        s32 m;
        if (!ResName(res, name, sizeof(name)))
            return 0;
        sOpen[i].arrival = strcmp(name, "bike_pokemon.dat") == 0;
        snprintf(stem, sizeof(stem), "%s", sOpen[i].arrival ? "bike_ride" : name);
        // (the arrival's bike has Colosseum's hero and both their POKeMON on it: the opening's, nobody on it, for the
        // player's own look: cast.py PARTS_OF; its one animation, 9, is the ride's)
        if (strrchr(stem, '.'))
            *strrchr(stem, '.') = 0;
        if (!PackOpen() || (m = Mover(stem)) < 0)
            return 0;
        ResetObjs(&sMover[m].m);
        sOpen[i].model = (s8)m;
    }
    sOpen[i].on = sOpen[i].playing = sOpen[i].loop = TRUE;
    return THING_OPEN + i;
}

void O3D_CloseThing(u32 thing)
{
    u32 n = thing & 0xFF, i;
    if ((thing & ~0xFF) != THING_OPEN || n >= OPENS || !sOpen[n].on)
        return;
    free(sOpen[n].path);
    memset(&sOpen[n], 0, sizeof(sOpen[n]));
    for (i = 0; i < CARDS; i++)
        if (sCards[i].thing == thing)
            sCards[i].on = FALSE;
    for (i = 0; i < EFFECTS; i++)
        if (sFx[i].thing == thing)
            sFx[i].kind = O3D_FX_NONE;
}

void O3D_ThingPlay(u32 thing, u32 anim, float frame, bool8 loop)
{
    OObj *o = ThingObj(thing, NULL);
    u32 n = thing & 0xFF;
    if (o)
    {
        if ((thing & ~0xFF) == THING_OPEN && sOpen[n].arrival)
            anim = 9;
        if (anim < o->na)
            o->anim = anim, o->frame = frame, o->loop = loop, o->playing = TRUE;
    }
    else if ((thing & ~0xFF) == THING_OPEN && n < OPENS && sOpen[n].on)
        sOpen[n].frame = frame, sOpen[n].loop = loop, sOpen[n].playing = TRUE;
}

// ... held at its animation's last frame (a lift where it waits: floorEventCtrlElevator's 0x10)
void O3D_ThingEnd(u32 thing, u32 anim)
{
    OObj *o = ThingObj(thing, NULL);
    if (o && anim < o->na)
        o->anim = anim, o->frame = o->a[anim].period, o->loop = o->playing = FALSE;
}

void O3D_ThingStop(u32 thing)
{
    OObj *o = ThingObj(thing, NULL);
    u32 n = thing & 0xFF;
    if (o)
        o->playing = FALSE;
    else if ((thing & ~0xFF) == THING_OPEN && n < OPENS)
        sOpen[n].playing = FALSE;
}

void O3D_ThingShow(u32 thing, bool8 show)
{
    OObj *o = ThingObj(thing, NULL);
    if (o)
        o->hidden = !show;
}

// An animation that ends is still on its way
bool8 O3D_ThingPlaying(u32 thing)
{
    const OObj *o = ThingObj(thing, NULL);
    u32 n = thing & 0xFF;
    if (o)
        return o->playing && !o->loop;
    return (thing & ~0xFF) == THING_OPEN && n < OPENS && sOpen[n].on && sOpen[n].playing && !sOpen[n].loop;
}

void O3D_ThingRide(u32 thing, u32 on, u32 part)
{
    u32 n = thing & 0xFF;
    if ((thing & ~0xFF) == THING_OPEN && n < OPENS && sOpen[n].on)
        sOpen[n].on2 = on == thing ? 0 : on, sOpen[n].part = part;
}

static bool8 OpenBase(u32 n, Mtx34 out, u32 deep);

// Where THING's joint PART is (Colosseum's units)
static bool8 ThingPart(u32 thing, u32 part, Mtx34 out, u32 deep)
{
    u32 n = thing & 0xFF, k, a, b;
    float t;
    OObj *o;
    Mtx34 base, m;
    Identity(out);
    if (deep > 3)
        return FALSE;
    if ((thing & ~0xFF) == THING_OPEN && n < OPENS && sOpen[n].on && sOpen[n].model < 0)
    {
        k = part < sOpen[n].joints ? part : 0;
        SampleAt(sOpen[n].frame, sOpen[n].period, sOpen[n].count, &a, &b, &t);
        MtxLerp(out, sOpen[n].path + (a * sOpen[n].joints + k) * 12, sOpen[n].path + (b * sOpen[n].joints + k) * 12, t);
        return TRUE;
    }
    if ((o = ThingObj(thing, NULL)) == NULL)
        return FALSE;
    Identity(base);
    if ((thing & ~0xFF) == THING_OPEN)
        OpenBase(n, base, deep + 1);
    else if ((thing & ~0xFF) == THING_MODEL)
    {
        if (!sMover[n].placed)
            return FALSE;
        memcpy(base, sMover[n].base, sizeof(base));
    }
    for (k = 0; k < o->np && o->part[k] != part; k++)
        ;
    if (k == o->np && part == 0)
        k = 0;   // (0: the first joint it has listed)
    if (k >= o->np || o->anim >= o->na || o->a[o->anim].count == 0)
    {
        memcpy(out, base, sizeof(base));
        return TRUE;
    }
    SampleAt(o->frame, o->a[o->anim].period, o->a[o->anim].count, &a, &b, &t);
    MtxLerp(m, o->a[o->anim].parts + (a * o->np + k) * 12, o->a[o->anim].parts + (b * o->np + k) * 12, t);
    MtxMul(out, base, m);
    return TRUE;
}

static bool8 OpenBase(u32 n, Mtx34 out, u32 deep)
{
    Identity(out);
    return sOpen[n].on2 == 0 || ThingPart(sOpen[n].on2, sOpen[n].part, out, deep);
}

bool8 O3D_ThingPlace(u32 thing, u32 part, float out[3])
{
    Mtx34 m;
    if (!ThingPart(thing, part, m, 0))
        return FALSE;
    out[0] = m[3], out[1] = m[7], out[2] = m[11];
    return TRUE;
}

// ---- people riding a thing's joint (std070 / std168): where O3D_PlaceSprite draws them
void O3D_Ride(u8 localId, u32 thing, u32 part)
{
    u32 i, k = ARRAY_COUNT(sRiders);
    for (i = 0; i < ARRAY_COUNT(sRiders); i++)
        if (sRiders[i].on && sRiders[i].localId == localId)
            break;
        else if (!sRiders[i].on && k == ARRAY_COUNT(sRiders))
            k = i;
    if (i == ARRAY_COUNT(sRiders))
        i = k;
    if (i == ARRAY_COUNT(sRiders) || thing == 0)
        return;
    memset(&sRiders[i], 0, sizeof(sRiders[i]));
    sRiders[i].on = TRUE, sRiders[i].localId = localId, sRiders[i].thing = thing, sRiders[i].part = part;
}

void O3D_RideOff(u8 localId)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRiders); i++)
        if (sRiders[i].on && sRiders[i].localId == localId)
            sRiders[i].on = FALSE;
}

// std059 for someone riding: their place on the joint. FALSE: they ride nothing
bool8 O3D_RidePlace(u8 localId, float x, float y, float z)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRiders); i++)
        if (sRiders[i].on && sRiders[i].localId == localId)
        {
            sRiders[i].off[0] = x, sRiders[i].off[1] = y, sRiders[i].off[2] = z;
            return TRUE;
        }
    return FALSE;
}

bool8 O3D_RiderPlace(u8 localId, float out[3])
{
    u32 i;
    Mtx34 m;
    for (i = 0; i < ARRAY_COUNT(sRiders); i++)
        if (sRiders[i].on && sRiders[i].localId == localId && ThingPart(sRiders[i].thing, sRiders[i].part, m, 0))
        {
            const float *p = sRiders[i].off;
            out[0] = m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3];
            out[1] = m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7];
            out[2] = m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11];
            return TRUE;
        }
    return FALSE;
}

// ... the whole joint, for a rider drawn as a model
static bool8 RiderOn(u8 localId, Mtx34 out)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRiders); i++)
        if (sRiders[i].on && sRiders[i].localId == localId)
            return ThingPart(sRiders[i].thing, sRiders[i].part, out, 0);
    return FALSE;
}

static bool8 AnyRider(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRiders); i++)
        if (sRiders[i].on)
            return TRUE;
    return FALSE;
}

// The rider whose sprite SPRITEID is, or the player's while it's their POKéMON beside them: its spot in the world
static bool8 RiderSprite(u16 spriteId, float *wx, float *wy, float *wz)
{
    const struct ObjectEvent *hero = &gObjectEvents[gPlayerAvatar.objectEventId];
    const OMap *g = sCur;
    float p[3], S;
    u32 i;
    if (g == NULL || spriteId >= MAX_SPRITES || !AnyRider())
        return FALSE;
    S = 16.0f / g->tile;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
        if (gObjectEvents[i].active && gObjectEvents[i].spriteId == spriteId)
        {
            if (O3D_RiderPlace(gObjectEvents[i].localId, p))
            {
                *wx = (p[0] - g->x0) * S, *wy = p[1] * S, *wz = (p[2] - g->z0) * S;
                return TRUE;
            }
            // (Kai's own: a follower stands by the player, carried as they are)
            if (abs(gObjectEvents[i].currentCoords.x - hero->currentCoords.x) <= 2
             && abs(gObjectEvents[i].currentCoords.y - hero->currentCoords.y) <= 2 && O3D_RiderPlace(hero->localId, p))
            {
                const struct Sprite *s = &gSprites[hero->spriteId];
                *wx += (p[0] - g->x0) * S - (sView.camX + s->x + s->x2 + gSpriteCoordOffsetX);
                *wz += (p[2] - g->z0) * S - (sView.camY + s->y + s->y2 + gSpriteCoordOffsetY - s->centerToCornerVecY - 8);
                *wy = p[1] * S;
                return TRUE;
            }
            return FALSE;
        }
    return FALSE;
}

// ---- drawing
// Model PM at BASE (Colosseum's units), in the room G
static void DrawModelAt(const OMap *g, const OMap *pm, const Mtx34 b)
{
    float S = 16.0f / g->tile, P = pm->tile / 16.0f, right[3], up[3];
    u32 pass, k, j, ch;
    for (j = 0; j < 3; j++)   // (the model's turn taken off the camera's directions: its reflections)
    {
        float len = sqrtf(b[j] * b[j] + b[4 + j] * b[4 + j] + b[8 + j] * b[8 + j]);
        len = len > 1e-6f ? len : 1.0f;
        right[j] = (b[j] * sView.right[0] + b[4 + j] * sView.right[1] + b[8 + j] * sView.right[2]) / len;
        up[j] = (b[j] * sView.up[0] + b[4 + j] * sView.up[1] + b[8 + j] * sView.up[2]) / len;
    }
    sShineRight = right, sShineUp = up;
    for (pass = 0; pass < 2; pass++)
        for (k = 0; k < pm->nmesh; k++)
        {
            const OMesh *src = &pm->mesh[k];
            float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
            OVtx *keep;
            if (src->sky || src->hide || (src->alpha < 31) != pass)
                continue;
            if (src->count > sPropMeshCap)
            {
                sPropMeshCap = src->count + 256;
                sPropMesh.v = realloc(sPropMesh.v, sizeof(OVtx) * sPropMeshCap);
            }
            keep = sPropMesh.v;
            sPropMesh = *src;
            sPropMesh.v = keep;
            for (j = 0; j < src->count; j++)
            {
                const OVtx *v = &src->v[j];
                OVtx *d = &sPropMesh.v[j];
                float x = v->x * P, y = v->y * P, z = v->z * P;
                *d = *v;
                d->x = (b[0] * x + b[1] * y + b[2] * z + b[3] - g->x0) * S;
                d->y = (b[4] * x + b[5] * y + b[6] * z + b[7]) * S;
                d->z = (b[8] * x + b[9] * y + b[10] * z + b[11] - g->z0) * S;
                for (ch = 0; ch < 3; ch++)
                {
                    float q = ch == 0 ? d->x : ch == 1 ? d->y : d->z;
                    lo[ch] = q < lo[ch] ? q : lo[ch];
                    hi[ch] = q > hi[ch] ? q : hi[ch];
                }
            }
            for (j = 0; j < 3; j++)
                sPropMesh.c[j] = (lo[j] + hi[j]) / 2;
            sPropMesh.r = sqrtf((hi[0] - lo[0]) * (hi[0] - lo[0]) + (hi[1] - lo[1]) * (hi[1] - lo[1])
                                + (hi[2] - lo[2]) * (hi[2] - lo[2])) / 2;
            DrawMesh(&sPropMesh, pass);
        }
    sShineRight = sView.right, sShineUp = sView.up;
}

// ---- the opening's people: upright cards of their field sprites (9 frames: S N W, their two steps each), turned the
// way their path goes, a step at a time while it moves. The shots come close, so the frames are CARD_PX wide: the
// 32x32 ones doubled twice with their corners cut (O3D_CardFrame: Scale2x), pixel art still and never blocks
void O3D_CardFrame(u16 *out, const u16 *in)
{
    static u16 sTwo[64 * 64];
    u32 pass;
    for (pass = 0; pass < 2; pass++)
    {
        const u16 *s = pass ? sTwo : in;
        u16 *d = pass ? out : sTwo;
        s32 n = pass ? 64 : 32, x, y;
        for (y = 0; y < n; y++)
            for (x = 0; x < n; x++)
            {
                u16 e = s[y * n + x], b = y ? s[(y - 1) * n + x] : 0, h = y < n - 1 ? s[(y + 1) * n + x] : 0;
                u16 l = x ? s[y * n + x - 1] : 0, r = x < n - 1 ? s[y * n + x + 1] : 0;
                u16 *q = &d[y * 2 * n * 2 + x * 2];
                bool8 on = b != h && l != r;
                q[0] = on && l == b ? l : e, q[1] = on && b == r ? r : e;
                q[n * 2] = on && l == h ? l : e, q[n * 2 + 1] = on && h == r ? r : e;
            }
    }
}

void O3D_Card(u32 i, const u16 *px, u32 thing, u32 part, float height, float ox, float oy, float oz)
{
    u32 k;
    if (i >= CARDS)
        return;
    sCards[i].on = px != NULL && thing != 0;
    sCards[i].px = px, sCards[i].thing = thing, sCards[i].part = part, sCards[i].height = height;
    sCards[i].off[0] = ox, sCards[i].off[1] = oy, sCards[i].off[2] = oz;
    if (!sCards[i].on)
        return;
    for (k = 0; k < CARD_PX * CARD_PX && !(px[k] & 0x8000); k++)
        ;
    sCards[i].top = k / CARD_PX;
    for (k = CARD_PX * CARD_PX; k > 0 && !(px[k - 1] & 0x8000); k--)
        ;
    sCards[i].rows = k ? (k - 1) / CARD_PX + 1 - sCards[i].top : 0;
}

static void DrawCard(const OMap *g, u32 i)
{
    static const u8 sFrame[3][4] = {{0, 3, 0, 4}, {1, 5, 1, 6}, {2, 7, 2, 8}};
    Mtx34 m;
    float S = 16.0f / g->tile, x, y, z, sx, sy, d, sc, side, front, len;
    s32 x0, y0, w, px, py;
    u32 step = 0, way, n = sCards[i].thing & 0xFF;
    bool8 flip = FALSE;
    const u16 *src;
    const float *o = sCards[i].off;
    if (sCards[i].rows == 0 || !ThingPart(sCards[i].thing, sCards[i].part, m, 0))
        return;
    x = m[0] * o[0] + m[1] * o[1] + m[2] * o[2] + m[3], y = m[4] * o[0] + m[5] * o[1] + m[6] * o[2] + m[7];
    z = m[8] * o[0] + m[9] * o[1] + m[10] * o[2] + m[11];
    if (!Project((x - g->x0) * S, y * S, (z - g->z0) * S, &sx, &sy, &d) || d < 8.0f)
        return;
    // (Colosseum's people face + Z)
    side = m[2] * sView.right[0] + m[10] * sView.right[2];
    len = sqrtf(sView.fwd[0] * sView.fwd[0] + sView.fwd[2] * sView.fwd[2]);
    front = len > 0.01f ? -(m[2] * sView.fwd[0] + m[10] * sView.fwd[2]) / len : 1.0f;
    way = fabsf(front) >= fabsf(side) ? front >= 0.0f ? 0 : 1 : 2;
    flip = way == 2 && side > 0.0f;
    if ((sCards[i].thing & ~0xFF) == THING_OPEN && sOpen[n].model < 0 && sOpen[n].playing && sOpen[n].count > 1)
    {
        const float *p = sOpen[n].path;
        u32 a = (u32)sOpen[n].frame, j = sOpen[n].joints;
        if (a + 1 < sOpen[n].count
         && fabsf(p[(a + 1) * j * 12 + 3] - p[a * j * 12 + 3]) + fabsf(p[(a + 1) * j * 12 + 11] - p[a * j * 12 + 11]) > 0.05f)
            step = (a / 4 + i) & 3;
    }
    src = sCards[i].px + sFrame[way][step] * CARD_PX * CARD_PX;
    sc = sCards[i].height * S / sCards[i].rows * sView.focal / d;   // (as tall as Colosseum's model, feet on their path)
    w = (s32)(CARD_PX * sc + 0.5f);
    if (w < 2 || w > 4 * W)
        return;
    x0 = (s32)floorf(sx - CARD_PX / 2 * sc + 0.5f), y0 = (s32)floorf(sy - (sCards[i].rows + sCards[i].top) * sc + 0.5f);
    for (py = y0 < 0 ? -y0 : 0; py < w && y0 + py < H; py++)
        for (px = x0 < 0 ? -x0 : 0; px < w && x0 + px < W; px++)
        {
            u32 u = (u32)((px + 0.5f) / sc), v = (u32)((py + 0.5f) / sc);
            u16 c;
            if (u >= CARD_PX || v >= CARD_PX)
                continue;
            c = src[v * CARD_PX + (flip ? CARD_PX - 1 - u : u)];
            if (!(c & 0x8000) || sDepth[y0 + py][x0 + px] < d - 4.0f)
                continue;
            sColor[y0 + py][x0 + px] = c & 0x7FFF;
            sDepth[y0 + py][x0 + px] = d;
            sIds[y0 + py][x0 + px] = -1;
            sPropMask[y0 + py][x0 + px] = 0;
        }
}

// ---- blasts, smoke and dust (Colosseum's particle banks: smallexplosion, bigexplosion, roomsmoke, bike_effct), drawn
// as puffs of three flat shades, uneven, a fire's drawn up to a point, their edges a checkerboard, as a GBA's would be

void O3D_Effect(u32 i, u8 kind, float x, float y, float z, float size, s32 start, u32 thing)
{
    if (i >= EFFECTS)
        return;
    sFx[i].kind = kind, sFx[i].at[0] = x, sFx[i].at[1] = y, sFx[i].at[2] = z, sFx[i].size = size;
    sFx[i].start = start, sFx[i].thing = thing, sFx[i].age = -start;
}

static u32 Hash(u32 a)
{
    a = (a ^ 61) ^ (a >> 16);
    a *= 9;
    a ^= a >> 4;
    a *= 0x27D4EB2D;
    return a ^ (a >> 15);
}

static float Rnd(u32 seed) { return (Hash(seed) & 0xFFFF) / 65535.0f; }

// A puff at Colosseum's X Y Z, R across; SHADE 0 a flash, 1 fire, 2 embers, 3 smoke, 4 dust; SEED its shape
static void Puff(const OMap *g, float x, float y, float z, float r, u32 shade, bool8 thin, u32 seed)
{
    static const u8 sTone[5][3][3] = {
        {{31, 31, 29}, {31, 30, 18}, {31, 25, 9}}, {{31, 29, 13}, {31, 21, 5}, {27, 12, 3}},
        {{29, 16, 4}, {23, 9, 3}, {13, 6, 4}}, {{12, 11, 11}, {9, 8, 9}, {6, 5, 6}}, {{27, 23, 17}, {25, 21, 15}, {21, 17, 12}}};
    float S = 16.0f / g->tile, sx, sy, d, rad, turn = Rnd(seed + 77) * 6.2832f;
    s32 px, py, x0, x1, y0, y1;
    if (!Project((x - g->x0) * S, y * S, (z - g->z0) * S, &sx, &sy, &d) || d < 6.0f)
        return;
    rad = r * S * sView.focal / d;
    if (rad < 0.75f)
        return;
    if (rad > 70.0f)
        rad = 70.0f;
    x0 = (s32)(sx - rad), x1 = (s32)(sx + rad), y0 = (s32)(sy - rad * 1.5f), y1 = (s32)(sy + rad);
    for (py = y0 < 0 ? 0 : y0; py <= y1 && py < H; py++)
        for (px = x0 < 0 ? 0 : x0; px <= x1 && px < W; px++)
        {
            float u = (px - sx) / rad, v = (py - sy) / rad, q, a;
            const u8 *c;
            if ((shade == 1 || shade == 2) && v < 0.0f)   // (a flame: narrower the higher)
                v /= 1.5f, u /= 1.0f + 0.75f * v;
            q = u * u + v * v;
            if (q > 1.0f)
                continue;
            a = atan2f(v, u);
            q /= 0.80f + 0.13f * sinf(a * 3.0f + turn) + 0.07f * sinf(a * 7.0f + turn * 3.0f);
            if (q > 1.0f || sDepth[py][px] < d - (shade == 4 ? 0.0f : r * S * 0.5f) || ((q > 0.80f || thin) && ((px + py) & 1)))
                continue;
            // (smoke and dust are lit from above)
            if (shade >= 3)
                q += v * 0.5f;
            c = sTone[shade][q < 0.30f ? 0 : q < 0.62f ? 1 : 2];
            if (shade >= 3)
            {
                u16 old = sColor[py][px];   // (they let half of what's behind through)
                sColor[py][px] = (((old & 31) + c[0]) / 2) | ((((old >> 5) & 31) + c[1]) / 2) << 5 | ((((old >> 10) & 31) + c[2]) / 2) << 10;
            }
            else
                sColor[py][px] = c[0] | c[1] << 5 | c[2] << 10;
            sPropMask[py][px] = 0;
        }
}

static void DrawEffects(const OMap *g)
{
    u32 i, k;
    for (i = 0; i < EFFECTS; i++)
    {
        float x = sFx[i].at[0], y = sFx[i].at[1], z = sFx[i].at[2], s = sFx[i].size, t;
        s32 age = sFx[i].age;
        if (sFx[i].kind == O3D_FX_NONE || age < 0)
            continue;
        if (sFx[i].thing)
        {
            Mtx34 m;
            if (!ThingPart(sFx[i].thing, 0, m, 0))
                continue;
            {
                float lx = x, ly = y, lz = z;
                x = m[0] * lx + m[1] * ly + m[2] * lz + m[3], y = m[4] * lx + m[5] * ly + m[6] * lz + m[7];
                z = m[8] * lx + m[9] * ly + m[10] * lz + m[11];
            }
        }
        switch (sFx[i].kind)
        {
        case O3D_FX_BLAST:   // a flash, a ball of fire opening out, its smoke rising after
            for (k = 0; k < 26; k++)
            {
                float a = Rnd(i * 97 + k) * 6.2832f, e = Rnd(i * 97 + k + 500) * 1.4f - 0.2f, sp = 0.35f + 0.65f * Rnd(k + 1000);
                float life = 40.0f + 50.0f * Rnd(k + 1500), rr;
                t = (age - (s32)(k % 5) * 3) / life;
                if (t < 0.0f || t > 1.0f)
                    continue;
                sp *= s * (1.0f - (1.0f - t) * (1.0f - t));
                rr = s * (0.18f + 0.30f * t) * (t > 0.75f ? (1.0f - t) * 4.0f : 1.0f);
                Puff(g, x + cosf(a) * cosf(e) * sp, y + sinf(e) * sp + t * t * s * 0.6f, z + sinf(a) * cosf(e) * sp, rr,
                     t < 0.10f ? 0 : t < 0.35f ? 1 : t < 0.55f ? 2 : 3, t > 0.6f, k + i * 40);
            }
            break;
        case O3D_FX_SMOKE:   // a hole or a wreck smoking: puffs rising one after another
        case O3D_FX_FIRE:
            for (k = 0; k < 16; k++)
            {
                u32 life = 96, at = (u32)age + 600 + k * 6, round = at / life;
                t = (at % life) / (float)life;
                Puff(g, x + (Rnd(k + round * 31) - 0.5f) * s * (0.5f + t), y + t * s * 1.8f, z + (Rnd(k + round * 57 + 9) - 0.5f) * s * 0.5f,
                     s * (0.12f + 0.28f * t), sFx[i].kind == O3D_FX_FIRE && t < 0.4f ? (t < 0.22f ? 1 : 2) : 3, t > 0.5f, k + round * 16);
            }
            break;
        case O3D_FX_DUST:   // the bike's wheels in the sand
            for (k = 0; k < 8; k++)
            {
                u32 life = 32, at = (u32)age + 64 + k * 4, round = at / life;
                t = (at % life) / (float)life;
                Puff(g, x + (Rnd(k + round * 13) - 0.5f) * s, y + t * s * 0.6f, z + (Rnd(k + round * 29 + 3) - 0.5f) * s,
                     s * (0.10f + 0.25f * t), 4, t > 0.4f, k + round * 8);
            }
            break;
        }
    }
}

// What the scripts and scenes have in room G, after its own meshes
static void DrawThings(const OMap *g)
{
    u32 i;
    for (i = 0; i < OPENS; i++)
    {
        Mtx34 m;
        if (!sOpen[i].on || sOpen[i].model < 0 || !OpenBase(i, m, 0) || sMover[sOpen[i].model].m.obj[0].hidden)
            continue;
        DrawModelAt(g, &sMover[sOpen[i].model].m, m);
    }
    for (i = 0; i < CARDS; i++)
        if (sCards[i].on)
            DrawCard(g, i);
}

static void StepThings(void)
{
    u32 i;
    OMap *g = (OMap *)Drawn();
    if (g)
        StepObjs(g);
    for (i = 0; i < MOVERS; i++)
        if (sMover[i].m.ok)
            StepObjs(&sMover[i].m);
    for (i = 0; i < OPENS; i++)
        if (sOpen[i].on && sOpen[i].model < 0)
            Step1(&sOpen[i].frame, sOpen[i].period, sOpen[i].loop, &sOpen[i].playing);
    for (i = 0; i < EFFECTS; i++)
        if (sFx[i].kind != O3D_FX_NONE)
            sFx[i].age++;
}

// Everything a scene brought, gone (its next shot; a room's end)
void O3D_ThingsClear(void)
{
    u32 i;
    for (i = 0; i < OPENS; i++)
        O3D_CloseThing(THING_OPEN + i);
    memset(sCards, 0, sizeof(sCards));
    memset(sFx, 0, sizeof(sFx));
    memset(sRiders, 0, sizeof(sRiders));
}

// The player's come into a room: its pieces and the moving models as Colosseum loads them
void O3D_ThingsRoom(void)
{
    OMap *g = (OMap *)Drawn();
    u32 i;
    O3D_ThingsClear();
    if (g)
        ResetObjs(g);
    for (i = 0; i < MOVERS; i++)
        if (sMover[i].m.ok)
            ResetObjs(&sMover[i].m);
}
