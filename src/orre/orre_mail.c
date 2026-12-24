// Moemon Kai: the P·DA's e-mail in ORRE (Colosseum's src/game/mail.c, mailMain.c, menu_pda_mail.c). The rooms' scripts
// send it (native 173, by a mail's number) and the shared bank's function 21 the rest, as the player arrives in a town;
// reading one for the first time sets its story flag, tells of Shadow POKéMON (Orre_Shadow_SetState: where and with
// whom they were seen) and starts what it says to look at (the TV's news). Several scenes wait for a mail to be read:
// EAGUN's call to MT. BATTLE, THE UNDER's challenges, SNAGEM's holdouts at REALGAM TOWER.
//
// The mails and their photos: "mail/..." in ORRE's data pack (tools/orre/mail.py), their words Colosseum's own by
// message id. The mailbox is kept in the Shadow POKéMON's sidecar (orre_shadow.c), each player's own, as the story is.
// START > P·DA in ORRE: its own screen (orre_pda.c).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "main.h"
#include "map_name_popup.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "mp.h"
#include "orre.h"
#include "orre_data.h"
#include "orre_pda.h"
#include "orre_shadow.h"
#include "orre_sound.h"
#include "o3d.h"

void MPNet_Log(const char *fmt, ...);

#define MAX_MAILS 32
#define MAX_SHADOWS 32
#define HEAD 6
#define RECORD (12 + 2 * MAX_SHADOWS)
#define READ 0x80               // (a mailbox entry: the mail's number, and whether it has been read)

#define MSG_RECEIVED 20849      // ("The P·DA received an e-mail!")
#define RING_AT 30              // frames after it's sent, so a room's own music and wind have started
#define RING_FOR 150

#define PHOTO_W 16
#define PHOTO_H 12
#define PHOTO_PALS 3
#define PHOTO_SIZE (PHOTO_PALS * 32 + PHOTO_W * PHOTO_H * (1 + 32))

static u8 *sData;
static u32 sCount;
static bool8 sTried;

static u8 sBox[MAX_MAILS];      // the mailbox, oldest first
static u8 sBoxCount;
static bool8 sBoxKnown;         // it was in the save (or has been worked out: Catch up)
static u16 sRing;               // counting up: a mail has just come

static u32 U16(const u8 *p) { return p[0] | p[1] << 8; }

static const u8 *Mail(u32 id)
{
    u32 size = 0;
    if (!sTried)
    {
        sTried = TRUE;
        sData = OrreData_Read("mail/mail.bin", &size);
        if (sData != NULL && size >= HEAD && memcmp(sData, "ORML", 4) == 0)
            sCount = min(min(U16(sData + 4), (size - HEAD) / RECORD), MAX_MAILS);
        else
            MPNet_Log("orre mail: none in ORRE's data pack");
    }
    return id < sCount ? sData + HEAD + id * RECORD : NULL;
}
#define SENDER(m) U16(m)
#define SUBJECT(m) U16((m) + 2)
#define WORDS(m) U16((m) + 4)
#define FLAG(m) U16((m) + 6)
#define SCRIPT(m) U16((m) + 8)
#define PHOTO(m) (m)[10]
#define SHADOWS(m) (m)[11]

static bool8 Has(u32 id)
{
    u32 i;
    for (i = 0; i < sBoxCount; i++)
        if ((sBox[i] & ~READ) == id)
            return TRUE;
    return FALSE;
}

static bool8 Add(u32 id)
{
    if (Mail(id) == NULL || sBoxCount >= MAX_MAILS || Has(id))
        return FALSE;
    sBox[sBoxCount++] = id;
    return TRUE;
}

// A save from before the P·DA took mail: the scenes that sent one have been played (their flag is set) and what
// reading it says hasn't: it's waiting in the mailbox. The shared bank sends its own again by itself.
static void CatchUp(void)
{
    static const struct { u8 mail; u16 sent; } sSent[] = {
        {0, 1068}, {10, 2597}, {14, 2681}, {16, 2608}, {17, 3517}, {18, 2727}, {19, 2729}, {20, 2730}, {29, 2603},
        {9, 2780}, {5, 2785},
    };
    u32 i;
    if (sBoxKnown)
        return;
    sBoxKnown = TRUE;
    for (i = 0; i < ARRAY_COUNT(sSent); i++)
    {
        const u8 *m = Mail(sSent[i].mail);
        if (m != NULL && Orre_Flag(sSent[i].sent) && !Orre_Flag(FLAG(m)) && Add(sSent[i].mail))
        {
            MPNet_Log("orre mail: %u was sent before", sSent[i].mail);
            sRing = max(sRing, 1);
        }
    }
}

// mailMainSendByScrpt: once each
void Orre_Mail_Send(u32 id)
{
    CatchUp();
    if (Add(id))
    {
        MPNet_Log("orre mail: %u", id);
        sRing = 1;
    }
}

u8 Orre_Mail_Unread(void)
{
    u32 i, n = 0;
    for (i = 0; i < sBoxCount; i++)
        n += !(sBox[i] & READ);
    return n;
}

// Every frame on ORRE's maps: the P·DA rings for new mail, the wind it was heard over coming back after it
void Orre_Mail_Frame(void)
{
    static u32 sWind, sWindVolume, sTone;
    static u16 sMap;
    u16 map = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;
    CatchUp();
    if (sRing == 0)
        return;
    if (sRing == RING_AT)
    {
        sMap = map;
        sWind = OrreSound_Ambient(&sWindVolume);
        sTone = Orre_Pda_Tone();
        OrreSound_Play(sTone, 127, FALSE);
        MP_Toast(Orre_Text(MSG_RECEIVED));
    }
    if (++sRing > RING_AT + RING_FOR)
    {
        sRing = 0;
        if (sMap == map && sWind != 0 && sWind != sTone)
            OrreSound_Play(sWind, sWindVolume, FALSE);
    }
}

// Reading one: what Colosseum's mailbox does the first time (mailMain.c fn_801D228C)
static void MarkRead(u32 slot)
{
    const u8 *m = Mail(sBox[slot] & ~READ);
    u32 i;
    if (m == NULL || (sBox[slot] & READ))
        return;
    sBox[slot] |= READ;
    if (FLAG(m) != 0)
        Orre_SetFlag(FLAG(m), TRUE);
    for (i = 0; i < SHADOWS(m); i++)
    {
        u8 id = m[12 + 2 * i], known = m[13 + 2 * i];
        Orre_Shadow_SetState(id, max(known, Orre_Shadow_State(id)));
    }
    if (SCRIPT(m) != 0)   // (the TV's news: the shared bank's functions 24 and 25, one flag each)
        Orre_SetFlag(SCRIPT(m) == 24 ? 2779 : 2778, TRUE);
    MPNet_Log("orre mail: %u read (flag %u)", sBox[slot] & ~READ, FLAG(m));
}

// ---- the sidecar (orre_shadow.c)

u32 Orre_Mail_State(u8 *out)   // OUT: 32 bytes; how many (-1: not worked out yet, a save from before)
{
    if (!sBoxKnown)
        return 0xFFFFFFFF;
    memcpy(out, sBox, sizeof(sBox));
    return sBoxCount;
}

void Orre_Mail_Load(const u8 *in, u32 count, bool8 known)
{
    sBoxCount = min(count, MAX_MAILS);
    memset(sBox, 0, sizeof(sBox));
    if (sBoxCount)
        memcpy(sBox, in, sBoxCount);
    sBoxKnown = known;
    sRing = 0;
}

// ---- for the P·DA's screen (orre_pda.c)

u32 Orre_Mail_Rows(struct OrreMailRow *out, u32 max)
{
    u32 i, n = 0;
    CatchUp();
    for (i = 0; i < sBoxCount && n < max; i++)
    {
        const u8 *m = Mail(sBox[i] & ~READ);
        if (m == NULL)
            continue;
        out[n].sender = SENDER(m), out[n].subject = SUBJECT(m), out[n].words = WORDS(m);
        out[n].photo = PHOTO(m), out[n].slot = i, out[n].read = (sBox[i] & READ) != 0;
        n++;
    }
    return n;
}

void Orre_Mail_Read(u8 slot)
{
    if (slot < sBoxCount)
        MarkRead(slot);
}

bool8 Orre_Mail_Photo(u8 number, u16 *out)
{
    char name[24];
    u32 size = 0, i, x, y;
    u8 *photo;
    snprintf(name, sizeof(name), "mail/photo%u.bin", number);
    photo = OrreData_Read(name, &size);
    if (photo == NULL || size < PHOTO_SIZE)
    {
        free(photo);
        return FALSE;
    }
    for (i = 0; i < PHOTO_W * PHOTO_H; i++)
    {
        const u8 *tile = photo + PHOTO_PALS * 32 + PHOTO_W * PHOTO_H + i * 32;
        const u8 *pal = photo + min(photo[PHOTO_PALS * 32 + i], PHOTO_PALS - 1) * 32;
        for (y = 0; y < 8; y++)
            for (x = 0; x < 8; x++)
            {
                u32 c = (tile[y * 4 + x / 2] >> ((x & 1) * 4)) & 0xF;
                out[(i / PHOTO_W * 8 + y) * PHOTO_W * 8 + i % PHOTO_W * 8 + x] = 0x8000 | U16(pal + 2 * c);
            }
    }
    free(photo);
    return TRUE;
}

static void Task_OpenPda(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    DestroyTask(taskId);
    CleanupOverworldWindowsAndTilemaps();
    Orre_Pda_Open(CB2_ReturnToFieldContinueScript);
}

// (special; the script waits) the P·DA from a script
void Orre_Mail_Open(void)
{
    HideMapNamePopUpWindow();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenPda, 8);
}

// START > P·DA: ORRE's device, there from the first (Colosseum's hero has it already)
bool8 Orre_Mail_HasPda(void)
{
    return O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup) && Mail(0) != NULL;
}

// `mp orremail N|all|open`
void Orre_Mail_Debug(const char *arg)
{
    extern const u8 Orre_EventScript_Pda[];
    u32 i;
    if (strcmp(arg, "open") == 0)
    {
        ScriptContext_SetupScript(Orre_EventScript_Pda);
    }
    else if (strcmp(arg, "all") == 0)
        for (i = 0; i < MAX_MAILS; i++)
            Orre_Mail_Send(i);
    else
        Orre_Mail_Send(atoi(arg));
    printf("[test] orremail %s: %u mails, %u new\n", arg, sBoxCount, Orre_Mail_Unread());
}
