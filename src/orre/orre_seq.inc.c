// Moemon Kai: what Colosseum's scripts leave to its own C code (included by orre_vm.c): a treasure found, the NAME
// RATER, the DAY-CARE, the MOVE DELETER and TAILLOW's BERRIES (std084-087: the decomp's sequences), the TIME FLUTE played
// at the RELIC STONE. Each is a step function over the thread's waits, its words Colosseum's own (message numbers), its
// screens Kai's. A sequence a script asked for hands its result back to the script; one the field started ends its thread.

enum { SEQ_NONE, SEQ_TREASURE, SEQ_RATER, SEQ_DAYCARE, SEQ_DELETER, SEQ_BERRIES, SEQ_FLUTE, SEQ_GIVE, SEQ_COUPONS, SEQ_COURSE, SEQ_COURSE_BATTLE, SEQ_COURSE_END, SEQ_SUSPEND, SEQ_RELIC, SEQ_ENDED, SEQ_LIFT, SEQ_LIFT_STOP };

u8 MP_OrreDaycare_Levels(void);
bool8 MP_OrreDaycare_Has(struct BoxPokemon **mon);
void MP_OrreDaycare_Put(struct Pokemon *mon);
void MP_OrreDaycare_Take(void);
u32 MP_OrreDaycare_Price(void);
void MoveDeleterForgetMove(void);
extern u8 gOrrePurifiedSlot;   // party_menu.c

static void SeqEnd(struct Thread *t)
{
    if (!IsFieldMessageBoxHidden())
        HideFieldMessageBox();
    t->seq = SEQ_NONE;
    if (t->bank == NULL)
        Finish(t);
    else if (t->sp > 0)
        t->st[t->sp - 1].u = 0;
}

static void SeqWords(u8 ctl, u32 value)
{
    u8 words[ORRE_STR_VAR_SIZE];
    WordsOf(words, ctl, value);
    Orre_SetStrVar(ctl, words);
}

static void SeqMonName(struct BoxPokemon *mon)
{
    u8 name[max(32, POKEMON_NAME_BUFFER_SIZE)];
    GetBoxMonNickname(mon, name);
    Orre_SetStrVar(0x32, name);
}

static void SeqScreen(struct Thread *t, u8 screen)
{
    t->wait = W_SCREEN, t->screen = screen, t->screenOpen = FALSE;
    if (!t->holds)
        Hold(t);
}

static void SeqDoor(struct Thread *t, float x, float z)
{
    Orre_Npc_MoveTo(0x4D, 1, x, z);
    t->moveGroup = 0x4D, t->moveIndex = 1, t->wait = W_MOVE;
}

static u32 PartyMoves(struct Pokemon *mon)
{
    u32 i, n = 0;
    for (i = 0; i < MAX_MON_MOVES; i++)
        n += GetMonData(mon, MON_DATA_MOVE1 + i) != MOVE_NONE;
    return n;
}

// (each wait: the state is the line to come back to)
#define SEQ_BEGIN switch (t->seqState) { case 0:
#define SEQ_FINISH } SeqEnd(t); return;
#define AWAIT do { t->seqState = __LINE__; return; case __LINE__:; } while (0)
#define SAY(msg) do { ShowMessage(t, msg, TRUE); AWAIT; } while (0)
#define ASK(msg) do { ShowMessage(t, msg, FALSE); t->seqState = -__LINE__; return; case -__LINE__: DisplayYesNoMenuDefaultYes(); t->wait = W_YESNO; AWAIT; } while (0)
#define YES (t->st[t->sp - 1].u == 0)
#define SCREEN(s) do { HideFieldMessageBox(); SeqScreen(t, s); AWAIT; } while (0)
#define PAUSE(n) do { t->frames = n; t->wait = W_FRAMES; AWAIT; } while (0)
#define END_SAYING(msg) do { SAY(msg); SeqEnd(t); return; } while (0)

// floorEventGetTresure: v[0] the item, v[1] how many, v[2] its type (1 an item found, 2 money, 3 an EIN FILE, 4 one a
// person gives: scriptGetItem)
static bool8 SeqGive(struct Thread *t)
{
    // (its own states, run inside a sequence: TRUE once it's done)
    u32 item = t->v[0], count = t->v[1];
    switch (t->giveState)
    {
    case 0:
        PlayFanfare(MUS_OBTAIN_ITEM);
        SeqWords(t->v[2] == 2 ? 0x4B : 0x2D, item);
        SeqWords(0x2F, count);
        t->giveState = 1;
        if (t->v[2] != 4)
        {
            ShowMessage(t, t->v[2] == 2 ? 0x3CB5 : t->v[2] == 3 ? 0x3CBC : count == 1 ? 0x3CB4 : 0x3CB9, TRUE);
            return FALSE;
        }
        // fall through
    case 1:
        {
            u32 msg = count == 1 ? 0x3CB8 : 0x3CBD;
            t->giveState = 2;
            if (t->v[2] == 2)
                AddMoney(&gSaveBlock1Ptr->money, item), msg = 0x3CB7;
            else if (!Orre_AddItem(item, count))
                AddPCItem(Orre_KaiItem(item), count), msg = count == 1 ? 0x3CBA : 0x3CBB;   // (a full BAG: the PC)
            if (t->v[2] == 3)
                msg = 0x3CB6;
            ShowMessage(t, msg, TRUE);
            MPNet_Log("orre vm: item %u x%u", item, count);
            return FALSE;
        }
    }
    t->giveState = 0;
    return TRUE;
}
#define GIVE do { t->seqState = __LINE__; case __LINE__: if (!SeqGive(t)) return; } while (0)

static void SeqTreasure(struct Thread *t)
{
    SEQ_BEGIN
    {
        u32 item = 0, count = 0;
        bool8 chest = FALSE;
        t->v[2] = Orre_Treasure_Take(t->v[3], &item, &count, &chest);
        t->v[0] = item, t->v[1] = count;
        if (t->v[2] == 0)
        {
            SeqEnd(t);
            return;
        }
        if (chest)
            OrreSound_Play(0x3C2, 0xFF, FALSE);
        t->frames = chest ? 20 : 1, t->wait = W_FRAMES;
    }
    AWAIT;
    GIVE;
    if (t->v[2] == 3 && Orre_FileAsk(t->v[0]))
    {
        ASK(Orre_FileAsk(t->v[0]));
        if (YES)
            SAY(Orre_FileText(t->v[0]));
    }
    SEQ_FINISH
}

// std084: the NAME RATER (AGATE's house D)
static u8 sSeqOldName[POKEMON_NAME_BUFFER_SIZE];
static void SeqRater(struct Thread *t)
{
    struct Pokemon *mon = &gPlayerParty[t->slot < PARTY_SIZE ? t->slot : 0];
    u8 now[POKEMON_NAME_BUFFER_SIZE];
    SEQ_BEGIN
    ASK(15137);
    if (!YES)
        END_SAYING(15138);
    SAY(15139);
    SCREEN(SCREEN_PARTY);
    if (t->slot >= PARTY_SIZE || GetMonData(mon, MON_DATA_IS_EGG))
        END_SAYING(15138);
    SeqMonName(&mon->box);
    if (GetMonData(mon, MON_DATA_OT_ID) != T1_READ_32(gSaveBlock2Ptr->playerTrainerId))
        END_SAYING(15140);
    if (Orre_Shadow_Is(mon))
        END_SAYING(15136);
    ASK(15141);
    if (!YES)
        END_SAYING(15138);
    SAY(15142);
    for (;;)
    {
        GetMonData(mon, MON_DATA_NICKNAME, sSeqOldName);
        SCREEN(SCREEN_RENAME);
        GetMonData(mon, MON_DATA_NICKNAME, now);
        SeqMonName(&mon->box);
        if (StringCompare(now, sSeqOldName) != 0)
            END_SAYING(15143);
        ASK(15135);
        if (YES)
            END_SAYING(15175);
    }
    SEQ_FINISH
}

// std085: AGATE's DAY-CARE (house D): one POKeMON; a step an EXP Point; a Shadow POKeMON's heart opens instead
static void SeqDaycare(struct Thread *t)
{
    struct Pokemon *mon = &gPlayerParty[t->slot < PARTY_SIZE ? t->slot : 0];
    struct BoxPokemon *box;
    SEQ_BEGIN
    if (!MP_OrreDaycare_Has(&box))
    {
        ASK(15121);
        if (!YES)
            END_SAYING(15131);
        if (CalculatePlayerPartyCount() < 2)
            END_SAYING(15123);
        SAY(15127);
        SCREEN(SCREEN_PARTY);
        if (t->slot >= PARTY_SIZE || GetMonData(mon, MON_DATA_IS_EGG))
            END_SAYING(15131);
        gSpecialVar_0x8004 = t->slot;
        if (CountPartyAliveNonEggMons_IgnoreVar0x8004Slot() == 0)
            END_SAYING(15123);
        SeqMonName(&mon->box);
        PlayCry_Normal(GetMonData(mon, MON_DATA_SPECIES), 0);
        PAUSE(90);
        MP_OrreDaycare_Put(mon);
        END_SAYING(15129);
    }
    SeqMonName(box);
    t->v[0] = MP_OrreDaycare_Price(), t->v[1] = MP_OrreDaycare_Levels();
    SAY(15132);
    if (t->v[1] > 0)
    {
        SeqWords(0x2F, t->v[1]);
        SAY(15133);
    }
    ASK(15134);
    if (!YES)
        END_SAYING(15125);
    if (CalculatePlayerPartyCount() >= PARTY_SIZE)
    {
        SAY(15122);
        END_SAYING(15125);
    }
    SeqWords(0x4B, t->v[0]);
    ASK(15124);
    if (!YES)
        END_SAYING(15125);
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, t->v[0]))
    {
        SAY(15126);
        END_SAYING(15125);
    }
    RemoveMoney(&gSaveBlock1Ptr->money, t->v[0]);
    OrreSound_Play(0x3CB, 0xFF, FALSE);
    PAUSE(42);
    HideFieldMessageBox();
    // (she goes out to the yard for it and comes back)
    SeqDoor(t, -15.0f, -12.1f);
    AWAIT;
    CtrlDoor(0x2C, 0);
    PAUSE(20);
    SeqDoor(t, -15.0f, -33.1f);
    AWAIT;
    CtrlDoor(0x2C, 2);
    PAUSE(120);
    CtrlDoor(0x2C, 0);
    PAUSE(20);
    SeqDoor(t, -15.0f, -12.1f);
    AWAIT;
    CtrlDoor(0x2C, 2);
    Orre_Npc_GoHome(1);
    t->moveGroup = 0x4D, t->moveIndex = 1, t->wait = W_MOVE;
    AWAIT;
    Orre_Npc_SetAngle(0x4D, 1, 0.0f);
    if (MP_OrreDaycare_Has(&box))
        PlayCry_Normal(GetBoxMonData(box, MON_DATA_SPECIES), 0);
    SAY(15128);
    MP_OrreDaycare_Take();
    SAY(15130);
    SAY(15131);
    SEQ_FINISH
}

// std086: the MOVE DELETER (MT. BATTLE's reception)
static void SeqDeleter(struct Thread *t)
{
    struct Pokemon *mon = &gPlayerParty[t->slot < PARTY_SIZE ? t->slot : 0];
    SEQ_BEGIN
    ASK(15144);
    if (!YES)
        END_SAYING(15149);
    for (;;)
    {
        SAY(15145);
        SCREEN(SCREEN_PARTY);
        if (t->slot >= PARTY_SIZE || GetMonData(mon, MON_DATA_IS_EGG))
            END_SAYING(15149);
        SeqMonName(&mon->box);
        if (Orre_Shadow_Is(mon) || PartyMoves(mon) < 2)
        {
            ASK(Orre_Shadow_Is(mon) ? 15150 : 17578);
            if (!YES)
                END_SAYING(15149);
            continue;
        }
        for (;;)
        {
            SAY(15146);
            SCREEN(SCREEN_FORGET);
            if (t->v[0] >= MAX_MON_MOVES)
                break;
            SeqWords(0x39, GetMonData(mon, MON_DATA_MOVE1 + t->v[0]));
            ASK(15147);
            if (!YES)
                continue;
            gSpecialVar_0x8004 = t->slot, gSpecialVar_0x8005 = t->v[0];
            MoveDeleterForgetMove();
            OrreSound_Play(0x48, 0xFF, FALSE);
            ASK(15148);
            if (!YES)
                END_SAYING(15149);
            if (PartyMoves(mon) < 2)
                break;
        }
    }
    SEQ_FINISH
}

// std087: AGATE's TAILLOW, a BERRY at a time: the first meeting, then once 500 steps have gone by
#define FLAG_TAILLOW_MET 0xD0
#define FLAG_TAILLOW_STEPS 0xD1
#define FLAG_TAILLOW_WORDS 0xAFE
static void SeqBerries(struct Thread *t)
{
    static const struct { u16 item, weight; } sBerries[] = {
        {138, 250}, {142, 167}, {143, 167}, {144, 167}, {145, 167}, {146, 167}, {147, 167}, {141, 83}, {133, 333},
        {134, 333}, {135, 333}, {136, 333}, {137, 333}, {139, 333}, {140, 333},
    };
    SEQ_BEGIN
    if (Orre_Flag(FLAG_TAILLOW_MET) && Orre_FlagValue(FLAG_TAILLOW_STEPS) < 500)
    {
        if (Orre_Flag(FLAG_TAILLOW_WORDS))
        {
            Orre_SetFlag(FLAG_TAILLOW_WORDS, FALSE);
            END_SAYING(21875);
        }
        END_SAYING(21876);
    }
    Orre_SetFlag(FLAG_TAILLOW_MET, TRUE);
    Orre_SetFlagValue(FLAG_TAILLOW_STEPS, 0);
    SAY(21873);
    {
        u32 i, sum = 0, r;
        for (i = 0; i < ARRAY_COUNT(sBerries); i++)
            sum += sBerries[i].weight;
        r = Random() % sum;
        for (i = 0; i + 1 < ARRAY_COUNT(sBerries) && r >= sBerries[i].weight; i++)
            r -= sBerries[i].weight;
        t->v[0] = sBerries[i].item, t->v[1] = 1, t->v[2] = 4;
    }
    GIVE;
    SEQ_FINISH
}

// The TIME FLUTE from the BAG, at the RELIC STONE: for which Shadow POKeMON (v[0] the stone's script for it)
static void SeqFlute(struct Thread *t)
{
    SEQ_BEGIN
    SCREEN(SCREEN_PARTY);
    if (t->slot >= PARTY_SIZE)
    {
        SeqEnd(t);
        return;
    }
    if (Orre_Shadow_Dp(&gPlayerParty[t->slot]) <= 0)
        END_SAYING(16993);
    Orre_Vm_AutoEvent(t->v[0], COLO_TIME_FLUTE, t->slot);
    SEQ_FINISH
}

// scriptGetItem: v[0] the item, v[1] how many, given by a person
static void SeqGiven(struct Thread *t)
{
    SEQ_BEGIN
    GIVE;
    SEQ_FINISH
}

// menuShopOpen(13): MT. BATTLE's COUPON EXCHANGE: its greeting, the prizes on Kai's mart screen (src/shop.c)
static void SeqCoupons(struct Thread *t)
{
    u32 i, least = 0xFFFFFFFF;
    SEQ_BEGIN
    SAY(15169);
    for (i = 0; i < ARRAY_COUNT(sOrreCouponPrices); i++)
        least = min(least, sOrreCouponPrices[i]);
    if (Orre_Coupons() < least)
    {
        SAY(15168);
        END_SAYING(15162);   // (how they're earned)
    }
    SAY(15163);
    SCREEN(SCREEN_SHOP);
    SAY(15174);
    SEQ_FINISH
}

// ---- MT. BATTLE for POKe COUPONS: Colosseum's Battle Mode run of the mountain, played in the story's own rooms, whose
// scripts have its scenes and words (flag 0x8AE: 0 the story's, 1 Single Battles, 2 Double). Colosseum starts it from
// its main menu; here it's what an "entirely new challenge" at the reception is once SOMEK was beaten: the story's
// coupons are paid once, too few for the dearer prizes
static bool8 CourseOn(void)
{
    return Orre_FlagValue(FLAG_COURSE) != 0;
}

static void SeqCourse(struct Thread *t)
{
    SEQ_BEGIN
    t->choices[0] = 15655, t->choices[1] = 15656, t->nchoices = 2;   // (SINGLE BATTLE, DOUBLE BATTLE)
    SCREEN(SCREEN_CHOICE);
    Orre_SetFlagValue(FLAG_COURSE, t->st[t->sp - 1].u == 1 ? 2 : 1);
    Orre_SetFlagValue(FLAG_COURSE_WINS, 0);
    Orre_SetFlagValue(0xAFC, 0);
    Orre_SetFlagValue(0xB11, 0);
    Orre_SetFlagValue(0xDE1, 0);
    Orre_CourseSetRun(0);
    MPNet_Log("orre vm: MT. BATTLE's course for coupons (%s)", Orre_FlagValue(FLAG_COURSE) == 1 ? "single" : "double");
    SEQ_FINISH
}

// The run over (stopped at a rest stop, lost or won): its coupons, and the reception
static void CoursePay(void)
{
    if (CourseOn() && Orre_CourseRun() > 0)
        Orre_AddCoupons(Orre_CourseRun());
    Orre_CourseSetRun(0);
    Orre_SetFlagValue(FLAG_COURSE, 0);
}

static void SeqCourseEnd(struct Thread *t)
{
    SEQ_BEGIN
    if (CourseOn() && Orre_CourseRun() > 0)
    {
        SeqWords(0x2F, Orre_CourseRun());
        OrreSound_Play(972, 0xFF, FALSE);
        SAY(21335);
    }
    CoursePay();
    HealPlayerParty();
    HideFieldMessageBox();
    if (O3D_RoomEntry(ROOM_MT_BATTLE_PC, 0, &sWarpMap, &sWarpX, &sWarpY))
    {
        sLinked = TRUE, sLinkEntry = 0;
        t->seq = SEQ_NONE;
        SeqScreen(t, SCREEN_WARP);
        return;
    }
    SEQ_FINISH
}

static void SeqCourseBattle(struct Thread *t)
{
    u32 wins = Orre_FlagValue(FLAG_COURSE_WINS);
    SEQ_BEGIN
    t->course = TRUE, t->wait = W_BATTLE;
    if (!t->holds)
        Hold(t);
    AWAIT;
    t->course = FALSE;
    HealPlayerParty();   // (each battle starts with the party as it entered)
    if (Orre_BattleResult() == ORRE_BATTLE_WON && (wins + 1) % 10 == 0)
        Orre_CourseSetRun(Orre_CourseRun() + Orre_CourseEarned((wins + 1) / 10));
    if (Orre_BattleResult() != ORRE_BATTLE_WON || wins >= 99)
    {
        t->seq = SEQ_COURSE_END, t->seqState = 0;
        return;
    }
    SEQ_FINISH
}

// std223: "Would you like to suspend your game?": saved here, the run goes on from this spot whenever it's loaded
static void SeqSuspend(struct Thread *t)
{
    SEQ_BEGIN
    ASK(15430);
    if (YES)
    {
        ShowMessage(t, 15365, FALSE);
        PAUSE(30);
        TrySavingData(SAVE_NORMAL);
        PlaySE(SE_SAVE);
        SAY(15366);
    }
    SEQ_FINISH
}

// After the staff roll: "Would you like to save your progress?"
static void SeqEnded(struct Thread *t)
{
    SEQ_BEGIN
    ASK(0x444C);
    if (YES)
    {
        ShowMessage(t, 15365, FALSE);
        PAUSE(30);
        TrySavingData(SAVE_NORMAL);
        PlaySE(SE_SAVE);
        SAY(15366);
    }
    SEQ_FINISH
}

// preReliveSetParameter: the RELIC STONE's (or the TIME FLUTE's) purification on the party screen (party_menu.c), then
// Colosseum's offer of a nickname (reliveCeremonyAll)
static void SeqRelic(struct Thread *t)
{
    SEQ_BEGIN
    gOrrePurifiedSlot = PARTY_SIZE;
    SCREEN(SCREEN_RELIC);
    if (gOrrePurifiedSlot < PARTY_SIZE)
    {
        t->slot = gOrrePurifiedSlot;
        SeqMonName(&gPlayerParty[t->slot].box);
        ASK(15117);
        if (YES)
            SCREEN(SCREEN_RENAME);
    }
    SEQ_FINISH
}

// floorEventCtrlElevator's commands that take their time (gs_range_801C766C.c, floorElevatorSetupCharacters with RUI):
// 1 the doors open, on they walk, the doors close; 2 the doors open, off they walk, the doors close (+ 0x80: its sounds)
static void SeqLift(struct Thread *t)
{
    u32 thing = O3D_SetThing(sLifts[t->v[0]].res), part = sLifts[t->v[0]].part;
    bool8 loud = (t->v[1] & 0x80) != 0, on = t->v[1] & 1;
    float at[3] = {0};
    SEQ_BEGIN
    if (sLifts[t->v[0]].open >= 0)
        O3D_ThingPlay(thing, sLifts[t->v[0]].open, 0.0f, FALSE);
    if (loud)
        OrreSound_Play(0x44, 100, FALSE);
    t->thing = thing, t->wait = W_THING;
    AWAIT;
    if (O3D_ThingPlace(thing, part, at))
    {
        if (on)
        {
            Orre_Npc_MoveTo(t->v[2], t->v[3], at[0], at[2] - (t->slot ? 5.0f : 0.0f));
            if (t->slot)
                Orre_Npc_MoveTo(0, 101, at[0], at[2] + 5.0f);
        }
        else
        {
            O3D_RideOff(Orre_Npc_LocalId(t->v[2], t->v[3]));
            Orre_Npc_SetPosition(t->v[2], t->v[3], at[0], at[1], at[2] + (t->slot ? 5.0f : 0.0f));
            if (t->slot)
            {
                O3D_RideOff(Orre_Npc_LocalId(0, 101));
                Orre_Npc_SetPosition(0, 101, at[0], at[1], at[2] - 5.0f);
                Orre_Npc_MoveTo(0, 101, at[0], at[2] + 20.0f);
            }
            Orre_Npc_MoveTo(t->v[2], t->v[3], at[0], at[2] + (t->slot ? 30.0f : 25.0f));
        }
    }
    t->moveGroup = t->v[2], t->moveIndex = t->v[3], t->wait = W_MOVE;
    AWAIT;
    if (t->slot)
        t->moveGroup = 0, t->moveIndex = 101, t->wait = W_MOVE;
    AWAIT;
    if (on)
    {
        Orre_Npc_SetAngle(t->v[2], t->v[3], 0.0f);
        if (t->slot)
            Orre_Npc_SetAngle(0, 101, 0.0f);
    }
    if (sLifts[t->v[0]].close >= 0)
        O3D_ThingPlay(thing, sLifts[t->v[0]].close, 0.0f, FALSE);
    if (loud)
        OrreSound_Play(0x44, 100, FALSE);
    t->thing = thing, t->wait = W_THING;
    AWAIT;
    SEQ_FINISH
}

// ... 0xC0 (and + 0x40): until it stops, with its sound (0x45 on its way, 0x46 there)
static void SeqLiftStop(struct Thread *t)
{
    SEQ_BEGIN
    t->wait = W_THING;
    AWAIT;
    OrreSound_Stop(0x45, 0);
    OrreSound_Play(0x46, 100, FALSE);
    SEQ_FINISH
}

static void SeqStep(struct Thread *t)
{
    switch (t->seq)
    {
    case SEQ_TREASURE: SeqTreasure(t); break;
    case SEQ_LIFT: SeqLift(t); break;
    case SEQ_LIFT_STOP: SeqLiftStop(t); break;
    case SEQ_RATER: SeqRater(t); break;
    case SEQ_DAYCARE: SeqDaycare(t); break;
    case SEQ_DELETER: SeqDeleter(t); break;
    case SEQ_BERRIES: SeqBerries(t); break;
    case SEQ_FLUTE: SeqFlute(t); break;
    case SEQ_GIVE: SeqGiven(t); break;
    case SEQ_COUPONS: SeqCoupons(t); break;
    case SEQ_COURSE: SeqCourse(t); break;
    case SEQ_COURSE_BATTLE: SeqCourseBattle(t); break;
    case SEQ_COURSE_END: SeqCourseEnd(t); break;
    case SEQ_SUSPEND: SeqSuspend(t); break;
    case SEQ_RELIC: SeqRelic(t); break;
    case SEQ_ENDED: SeqEnded(t); break;
    default: SeqEnd(t); break;
    }
}

#undef SEQ_BEGIN
#undef SEQ_FINISH
#undef AWAIT
#undef SAY
#undef ASK
#undef YES
#undef SCREEN
#undef PAUSE
#undef END_SAYING
#undef GIVE

// A sequence the field starts (no script of Colosseum's): it holds the player as a scene does
static struct Thread *StartSeq(u8 seq, s32 arg)
{
    u32 i;
    if (sHolder != NULL)
        return NULL;
    for (i = 0; i < VM_THREADS; i++)
        if (sThreads[i].state == T_FREE || sThreads[i].state == T_DONE)
        {
            struct Thread *t = &sThreads[i];
            memset(t, 0, sizeof(*t));
            t->state = T_RUN, t->seq = seq, t->sp = 1, t->scriptId = 0xFFFF0000 | seq;
            t->v[seq == SEQ_TREASURE ? 3 : 0] = arg;
            return t;
        }
    return NULL;
}

// (special) Orre_EventScript_Treasure: treasure VAR_0x8004 (orre_treasure.c) opened
void Orre_VmTreasure(void)
{
    struct Thread *t = StartSeq(SEQ_TREASURE, gSpecialVar_0x8004);
    if (t)
        t->holds = TRUE, sHolder = t;
}
