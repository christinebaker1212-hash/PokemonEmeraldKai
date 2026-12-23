// Moemon Kai: the P·DA's e-mail in ORRE (Colosseum's src/game/mail.c, mailMain.c, menu_pda_mail.c). The rooms' scripts
// send it (native 173, by a mail's number) and the shared bank's function 21 the rest, as the player arrives in a town;
// reading one for the first time sets its story flag, tells of Shadow POKéMON (Orre_Shadow_SetState: where and with
// whom they were seen) and starts what it says to look at (the TV's news). Several scenes wait for a mail to be read:
// EAGUN's call to MT. BATTLE, THE UNDER's challenges, SNAGEM's holdouts at REALGAM TOWER.
//
// The mails and their photos: "mail/..." in ORRE's data pack (tools/orre/mail.py), their words Colosseum's own by
// message id. The mailbox is kept in the Shadow POKéMON's sidecar (orre_shadow.c), each player's own, as the story is.
// START > P·DA in ORRE: the list in the game's own list window, newest first, one not read yet in red; a mail's words
// in the field's message box, a photo in a window over it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "field_message_box.h"
#include "list_menu.h"
#include "main.h"
#include "malloc.h"
#include "map_name_popup.h"
#include "menu.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"
#include "mp.h"
#include "orre.h"
#include "orre_data.h"
#include "orre_shadow.h"
#include "orre_sound.h"
#include "o3d.h"

void MPNet_Log(const char *fmt, ...);

#define MAX_MAILS 32
#define MAX_SHADOWS 32
#define HEAD 6
#define RECORD (12 + 2 * MAX_SHADOWS)
#define READ 0x80               // (a mailbox entry: the mail's number, and whether it has been read)

#define MSG_CANCEL 14001
#define MSG_TITLE 14003         // ("{PLAYER}'s e-mail")
#define MSG_RECEIVED 20849      // ("The P·DA received an e-mail!")
#define SOUND_BELL 13           // (Alert Tone "Bell 1", the P·DA's first)
#define RING_AT 30              // frames after it's sent, so a room's own music and wind have started
#define RING_FOR 150

#define PHOTO_W 16
#define PHOTO_H 12
#define PHOTO_PALS 3
#define PHOTO_PAL 10            // (ORRE's rooms are drawn by its own engine: the maps' palettes are free there)
#define PHOTO_SIZE (PHOTO_PALS * 32 + PHOTO_W * PHOTO_H * (1 + 32))

static u8 *sData;
static u32 sCount;
static bool8 sTried;

static u8 sBox[MAX_MAILS];      // the mailbox, oldest first
static u8 sBoxCount;
static bool8 sBoxKnown;         // it was in the save (or has been worked out: Catch up)
static u16 sRing;               // counting up: a mail has just come

static struct
{
    struct ListMenuItem rows[MAX_MAILS + 1];
    u8 listWindow, titleWindow, photoWindow, listTask, mail;
    u16 scroll, row;
    u16 oldPals[PHOTO_PALS * 16];
    u8 *photo;
} *sM;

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
    static u32 sWind, sWindVolume;
    static u16 sMap;
    u16 map = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;
    CatchUp();
    if (sRing == 0)
        return;
    if (sRing == RING_AT)
    {
        sMap = map;
        sWind = OrreSound_Ambient(&sWindVolume);
        OrreSound_Play(SOUND_BELL, 127, FALSE);
        MP_Toast(Orre_Text(MSG_RECEIVED));
    }
    if (++sRing > RING_AT + RING_FOR)
    {
        sRing = 0;
        if (sMap == map && sWind != 0 && sWind != SOUND_BELL)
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

// ---- the screen

static const u8 sTextRead[3] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};
static const u8 sTextNew[3] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_RED, TEXT_COLOR_LIGHT_RED};
static const u8 sTextNone[] = _("");

#define LIST_W 28
#define SUBJECT_X 124

static void PrintRow(u8 windowId, u32 id, u8 y)   // (the sender, the subject)
{
    const u8 *m, *colors;
    if (id >= sBoxCount || (m = Mail(sBox[id] & ~READ)) == NULL)
        return;
    colors = sBox[id] & READ ? sTextRead : sTextNew;
    AddTextPrinterParameterized4(windowId, FONT_NARROW, 8, y, 0, 0, colors, TEXT_SKIP_DRAW, Orre_Text(SENDER(m)));
    AddTextPrinterParameterized4(windowId, FONT_NARROW, SUBJECT_X, y, 0, 0, colors, TEXT_SKIP_DRAW,
                                 Orre_Text(SUBJECT(m)));
}

static void OpenList(void)
{
    struct ListMenuTemplate t = {0};
    struct WindowTemplate title = CreateWindowTemplate(0, 1, 1, 13, 2, 0xF, 0x164);
    struct WindowTemplate w = CreateWindowTemplate(0, 1, 5, LIST_W, 12, 0xF, 0x14);
    u32 i;
    for (i = 0; i < sBoxCount; i++)   // (the newest first)
    {
        sM->rows[i].name = sTextNone;
        sM->rows[i].id = sBoxCount - 1 - i;
    }
    sM->rows[i].name = Orre_Text(MSG_CANCEL);
    sM->rows[i].id = LIST_CANCEL;
    sM->titleWindow = AddWindow(&title);
    SetStandardWindowBorderStyle(sM->titleWindow, FALSE);
    StringExpandPlaceholders(gStringVar4, Orre_Text(MSG_TITLE));
    AddTextPrinterParameterized(sM->titleWindow, FONT_NORMAL, gStringVar4, 0, 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(sM->titleWindow, COPYWIN_FULL);
    sM->listWindow = AddWindow(&w);
    SetStandardWindowBorderStyle(sM->listWindow, FALSE);
    t.items = sM->rows;
    t.itemPrintFunc = PrintRow;
    t.totalItems = sBoxCount + 1;
    t.maxShowed = min(sBoxCount + 1, 6);
    t.windowId = sM->listWindow;
    t.item_X = 8;
    t.upText_Y = 1;
    t.cursorPal = 2;
    t.fillValue = 1;
    t.cursorShadowPal = 3;
    t.scrollMultiple = LIST_MULTIPLE_SCROLL_DPAD;
    t.fontId = FONT_NARROW;
    t.cursorKind = CURSOR_BLACK_ARROW;
    sM->listTask = ListMenuInit(&t, sM->scroll, sM->row);
    CopyWindowToVram(sM->listWindow, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
}

static void CloseList(void)
{
    DestroyListMenuTask(sM->listTask, &sM->scroll, &sM->row);
    ClearStdWindowAndFrameToTransparent(sM->listWindow, TRUE);
    RemoveWindow(sM->listWindow);
    ClearStdWindowAndFrameToTransparent(sM->titleWindow, TRUE);
    RemoveWindow(sM->titleWindow);
}

static void OpenPhoto(u32 number)
{
    struct WindowTemplate w = CreateWindowTemplate(0, (30 - PHOTO_W) / 2, 1, PHOTO_W, PHOTO_H, PHOTO_PAL, 0x14);
    char name[24];
    u32 size = 0, i;
    snprintf(name, sizeof(name), "mail/photo%u.bin", number);
    sM->photo = OrreData_Read(name, &size);
    if (sM->photo == NULL || size < PHOTO_SIZE)
    {
        free(sM->photo);
        sM->photo = NULL;
        return;
    }
    memcpy(sM->oldPals, &gPlttBufferUnfaded[BG_PLTT_ID(PHOTO_PAL)], sizeof(sM->oldPals));
    LoadPalette(sM->photo, BG_PLTT_ID(PHOTO_PAL), PHOTO_PALS * 32);
    sM->photoWindow = AddWindow(&w);
    SetStandardWindowBorderStyle(sM->photoWindow, FALSE);
    CopyToWindowPixelBuffer(sM->photoWindow, sM->photo + PHOTO_PALS * 32 + PHOTO_W * PHOTO_H,
                            PHOTO_W * PHOTO_H * 32, 0);
    for (i = 0; i < PHOTO_W * PHOTO_H; i++)   // (each tile in its own palette)
        PutWindowRectTilemapOverridePalette(sM->photoWindow, i % PHOTO_W, i / PHOTO_W, 1, 1,
                                            PHOTO_PAL + sM->photo[PHOTO_PALS * 32 + i]);
    CopyWindowToVram(sM->photoWindow, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(0);
}

static void ClosePhoto(void)
{
    if (sM->photo == NULL)
        return;
    ClearStdWindowAndFrameToTransparent(sM->photoWindow, TRUE);
    RemoveWindow(sM->photoWindow);
    LoadPalette(sM->oldPals, BG_PLTT_ID(PHOTO_PAL), sizeof(sM->oldPals));
    free(sM->photo);
    sM->photo = NULL;
}

#define tState data[0]

static void Task_Mail(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const u8 *m;
    s32 input;
    switch (tState)
    {
    case 0:
        input = ListMenu_ProcessInput(sM->listTask);
        if (input == LIST_NOTHING_CHOSEN)
            break;
        PlaySE(SE_SELECT);
        CloseList();
        if (input == LIST_CANCEL || input >= sBoxCount)
        {
            FREE_AND_SET_NULL(sM);
            DestroyTask(taskId);
            ScriptContext_Enable();
            break;
        }
        m = Mail(sBox[input] & ~READ);
        if (PHOTO(m) != 0)
            OpenPhoto(PHOTO(m));
        StringExpandPlaceholders(gStringVar4, Orre_Text(WORDS(m)));
        ShowFieldMessage(gStringVar4);
        MarkRead(input);
        tState = 1;
        break;
    case 1:
        if (!IsFieldMessageBoxHidden() || !JOY_NEW(A_BUTTON | B_BUTTON))
            break;
        PlaySE(SE_SELECT);
        HideFieldMessageBox();
        ClosePhoto();
        OpenList();
        MPNet_Log("orre mail: back to the list");
        tState = 0;
        break;
    }
}

// (special; the script waits) the mailbox over the field
void Orre_Mail_Open(void)
{
    CatchUp();
    HideMapNamePopUpWindow();
    sM = AllocZeroed(sizeof(*sM));
    OpenList();
    CreateTask(Task_Mail, 8);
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
        if (sM == NULL)
            ScriptContext_SetupScript(Orre_EventScript_Pda);
    }
    else if (strcmp(arg, "all") == 0)
        for (i = 0; i < MAX_MAILS; i++)
            Orre_Mail_Send(i);
    else
        Orre_Mail_Send(atoi(arg));
    printf("[test] orremail %s: %u mails, %u new\n", arg, sBoxCount, Orre_Mail_Unread());
}
