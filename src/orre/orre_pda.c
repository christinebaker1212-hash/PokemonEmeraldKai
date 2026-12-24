// Moemon Kai: ORRE's P·DA (Colosseum's src/game/menu/pda_*.c, menu_pda_mail.c, memo.c), as its own screen: the main menu
// with the owner's panel, the e-mail (orre_mail.c keeps the mailbox), the Snag List and the Strategy Memo. The pages were
// drawn first as pictures (docs/orre/pda_mockups/, tools/orre/pda_mockups.py) and are drawn here piece by piece as there:
// the same places, colours and icons, so the two can be laid side by side. Every word is Colosseum's own (Orre_Text)
// but the few the font can't hold.
//
// The picture is full colour (gba_easy_draw.c gMpBgPictureLine), drawn again each frame into one buffer and shown
// through palette entries 0 and 1, so the game's fades work on it.
//
// What Colosseum's pages follow, from main.dol:
//   Snag List      every Shadow POKéMON met or heard of (a mail, a scene: Orre_Shadow_SetState), in the order it became
//                  known; how much is shown and where it was seen is common_rel's own list (.data + 0x144F10, 8 bytes:
//                  a flag's value, a level, the flag, the words; the last that holds wins)
//   Strategy Memo  every POKéMON met, in that order; its data is there once EARL (PRE GYM) has next brought the P·DA up
//                  to date (native 189, at each visit), and the memo itself from the first (flag 1008)
//   Alert Tone     ten sounds; the one chosen rings for new mail
#include <stdlib.h>
#include <string.h>
#include "global.h"
#include "battle_main.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/pokemon.h"
#include "constants/region_map_sections.h"
#include "constants/region_map_sections_orre.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "mp.h"
#include "mp_region.h"
#include "o3d.h"
#include "orre.h"
#include "orre_pda.h"
#include "orre_shadow.h"
#include "orre_sound.h"

extern void (*gMpBgPictureLine)(int line, u16 *layer, s32 x0, s32 y0, s32 dx, s32 dy);
extern int gMpBgPictureBg;
extern const u32 gMoveTypes_Gfx[], gMoveTypes_Pal[];
void MP_ExportGlyph(u16 glyphId, u8 out[16][16], u8 *width);              // text.c
void MP_ExportGlyphSmall(u16 glyphId, u8 out[16][16], u8 *width);
void MP_ExportGlyphSmallNarrow(u16 glyphId, u8 out[16][16], u8 *width);
const u8 *MP_TextOpts_Filter(const u8 *str, u8 windowId);                 // mp_textopts.c (names, the creatures' word)
const struct PokedexEntry *MP_DexEntry(u32 num);                          // pokedex.c
u8 MP_TypeIconPal(u8 type);                                               // pokemon_summary_screen.c
bool8 MP_Avatar_PreviewFront(u8 *tiles, u16 *pal);                        // mp_avatar.c
void MPNet_Log(const char *fmt, ...);

#define W 240
#define H 160
#define FLAG_MEMO 1008      // the P·DA has the Strategy Memo

// ------------------------------------------------------------------------------------------------- what the P·DA keeps

#define MAX_IDS 256
#define MAX_MEMO 1280
#define MODERN_FIRST 100    // (orre_shadow_modern.h's ids)
#define MODERN_COUNT 96
#define UNKNOWN 0x8000      // (a memo entry whose data the P·DA hasn't yet)

static struct
{
    u8 version, tone, sort, seeded;
    u8 place[MAX_IDS];                 // where each Shadow POKéMON was last met: its map's place in ORRE + 1
    u8 fresh[MAX_IDS / 8];             // something new to read about it
    u8 order[MAX_IDS];                 // as they became known
    u16 orderCount, memoCount;
    u16 trainer[MODERN_COUNT];
    u16 memo[MAX_MEMO];
} sPda;

static const u16 sTones[10] = {13, 14, 15, 17, 16, 18, 19, 20, 21, 22};   // (words 0x36C3 on)

u32 Orre_Pda_Tone(void)
{
    return sTones[sPda.tone % ARRAY_COUNT(sTones)];
}

const void *Orre_Pda_State(u32 *size)
{
    *size = sizeof(sPda);
    sPda.version = 1;
    return &sPda;
}

void Orre_Pda_Load(const void *data, u32 size)
{
    memset(&sPda, 0, sizeof(sPda));
    if (data != NULL)
        memcpy(&sPda, data, min(size, sizeof(sPda)));
    if (sPda.orderCount > MAX_IDS || sPda.memoCount > MAX_MEMO)
        memset(&sPda, 0, sizeof(sPda));
}

void Orre_Pda_ShadowKnown(u8 id)
{
    u32 i;
    sPda.fresh[id / 8] |= 1 << (id % 8);
    for (i = 0; i < sPda.orderCount; i++)
        if (sPda.order[i] == id)
            return;
    if (sPda.orderCount < MAX_IDS)
        sPda.order[sPda.orderCount++] = id;
}

void Orre_Pda_ShadowAt(u8 id)
{
    u16 sec = gMapHeader.regionMapSectionId;
    if (sec >= MAPSEC_ORRE_FIRST && sec < MAPSEC_ORRE_END)
        sPda.place[id] = sec - MAPSEC_ORRE_FIRST + 1;
}

void Orre_Pda_ShadowTrainer(u8 id, u16 trainer)
{
    if (id >= MODERN_FIRST && id < MODERN_FIRST + MODERN_COUNT)
        sPda.trainer[id - MODERN_FIRST] = trainer;
}

void Orre_Pda_DebugPlace(u8 id, u8 place)
{
    if (place)
        sPda.place[id] = place;
    if (Orre_Shadow_Data(id) != NULL)
        Orre_Pda_Met(Orre_Shadow_Data(id)->species);
}

static void MemoAdd(u16 species, bool8 known)
{
    u32 i;
    if (species == SPECIES_NONE || species >= SPECIES_EGG)
        return;
    for (i = 0; i < sPda.memoCount; i++)
        if ((sPda.memo[i] & ~UNKNOWN) == species)
        {
            if (known)
                sPda.memo[i] = species;
            return;
        }
    if (sPda.memoCount < MAX_MEMO)
        sPda.memo[sPda.memoCount++] = species | (known ? 0 : UNKNOWN);
}

// A save from before the memo was kept: the Shadow POKéMON met; their data known if EARL has been seen to
static void Seed(void)
{
    u32 id, person;
    u8 flags;
    bool8 who;
    if (sPda.seeded)
        return;
    sPda.seeded = TRUE;
    for (id = 1; id < MAX_IDS; id++)
        if (Orre_Shadow_Known(id, &flags, &who, &person) && (flags & 5) && Orre_Shadow_Data(id) != NULL)
            MemoAdd(Orre_Shadow_Data(id)->species, Orre_Flag(FLAG_MEMO));
}

void Orre_Pda_Met(u16 species)
{
    if (gSaveBlock1Ptr == NULL || !O3D_IsOrreGroup(gSaveBlock1Ptr->location.mapGroup))
        return;
    Seed();
    MemoAdd(species, FALSE);
}

bool8 Orre_Pda_MemoData(void)
{
    u32 i;
    bool8 news = FALSE;   // (whether there was anything to add: EARL's words after it)
    Seed();
    for (i = 0; i < sPda.memoCount; i++)
        if (sPda.memo[i] & UNKNOWN)
            sPda.memo[i] &= ~UNKNOWN, news = TRUE;
    return news;
}

// Where each of Colosseum's Shadow POKéMON is met first (its battles in the rooms' scripts): for one met before the
// P·DA kept the place
#define AT(sec) (MAPSEC_ORRE_##sec - MAPSEC_ORRE_FIRST + 1)
static const u8 sFirstPlace[68] = {
    [1] = AT(MAYOR_S_HOUSE), [2] = AT(PHENAC_CITY), [3] = AT(PHENAC_CITY), [4] = AT(PHENAC_CITY),
    [5] = AT(PYRITE_TOWN), [6] = AT(PYRITE_TOWN), [7] = AT(PYRITE_TOWN), [8] = AT(PYRITE_TOWN), [9] = AT(PYRITE_TOWN),
    [10] = AT(PYRITE_BLDG), [11] = AT(PYRITE_TOWN), [12] = AT(PYRITE_TOWN), [13] = AT(PYRITE_BLDG), [14] = AT(PYRITE_BLDG),
    [15] = AT(PYRITE_TOWN), [16] = AT(PYRITE_CAVE), [17] = AT(PYRITE_CAVE), [18] = AT(PYRITE_CAVE),
    [19] = AT(MIROR_S_HIDEOUT), [20] = AT(AGATE_VILLAGE), [21] = AT(MT_BATTLE), [22] = AT(THE_UNDER),
    [23] = AT(THE_UNDER), [24] = AT(THE_UNDER_SUBWAY), [25] = AT(THE_UNDER_SUBWAY), [26] = AT(THE_UNDER_SUBWAY),
    [27] = AT(THE_UNDER_SUBWAY), [28] = AT(LABORATORY), [29] = AT(LABORATORY), [30] = AT(LABORATORY),
    [31] = AT(LABORATORY), [32] = AT(LABORATORY), [33] = AT(LABORATORY), [34] = AT(LABORATORY),
    [35] = AT(REALGAMTWR_DOME), [36] = AT(REALGAMTWR_DOME), [37] = AT(REALGAMTWR_DOME), [38] = AT(REALGAM_TOWER),
    [39] = AT(SNAGEM_HIDEOUT), [40] = AT(TOWER_COLOSSEUM), [41] = AT(TOWER_COLOSSEUM), [42] = AT(TOWER_COLOSSEUM),
    [43] = AT(TOWER_COLOSSEUM), [44] = AT(TOWER_COLOSSEUM), [55] = AT(SNAGEM_HIDEOUT), [56] = AT(SNAGEM_HIDEOUT),
    [57] = AT(DEEP_COLOSSEUM), [67] = AT(OUTSKIRT_STAND),
};

static u8 PlaceOf(u8 id)
{
    if (sPda.place[id])
        return sPda.place[id];
    return id < ARRAY_COUNT(sFirstPlace) && sFirstPlace[id] ? sFirstPlace[id] : AT(PHENAC_CITY);
}

// ------------------------------------------------------------------------------------------------------- the screen

enum { F_N, F_S, F_SN, FONTS };          // the normal font, the small one, the small one narrowed
enum { LEFT, CENTER, RIGHT };
enum { P_MAIN, P_MAILS, P_SORT, P_TONE, P_MAIL, P_PHOTO, P_SNAG, P_SNAGGED, P_MEMO, P_SEARCH, P_DATA };
enum { M_SNAG, M_MEMO, M_MAIL, M_CANCEL };
enum { PAD_DETAIL, PAD_VIEW, PAD_SIZE, PADS };
enum { S_NAME, S_COLOR, S_TYPE, S_ORDER, S_OK, S_ROWS };

#define MAILS_SHOWN 7
#define SNAGS_SHOWN 7
#define READ_LINES 5
#define OPTIONS_SHOWN 8
#define MAX_OPTIONS 24
#define LINES 24
#define LINE_LEN 80

struct Glyph { u8 px[16][16]; u8 width; bool8 ready; };
struct Picture { u16 px[64 * 64]; u16 species; u32 personality; u8 kind; };
enum { PIC_NONE, PIC_FRONT, PIC_BACK, PIC_HERO };

static struct
{
    u16 buf[W * H];
    MainCallback back;
    u8 state, page;
    u32 frame;
    struct Glyph glyphs[FONTS][256];
    struct Picture pic, hero;
    u16 photo[128 * 96];
    bool8 hasPhoto;
    u8 rows[4], rowCount, row;                                   // the main menu
    struct OrreMailRow mails[32];
    u8 mailCount, mail, mailFocus;                               // (focus: 0 the list, 1 Sort, 2 Alert Tone)
    u8 popup;                                                    // (the row of Sort's or Alert Tone's list)
    u32 wind, windVolume, ringing;
    u8 line, lineCount, lines[LINES][LINE_LEN];
    u8 snags[MAX_IDS];
    u16 snagCount, snag, snagTop;
    u16 memo[MAX_MEMO], memoCount, at;                           // (the POKéMON listed: a search leaves some out)
    u8 pad;
    bool8 turned, zoomed;
    u8 search[S_OK], searchRow, optionTop;
    bool8 picking;
    u32 searchMsg;
    u8 str[1000];
} *sUi;

#define C(r, g, b) ((u16)((r) >> 3 | ((g) >> 3) << 5 | ((b) >> 3) << 10))
#define M0 C(16, 16, 16)      // gunmetal, dark to light
#define M1 C(48, 48, 40)
#define M2 C(80, 80, 72)
#define M3 C(112, 112, 104)
#define M4 C(144, 144, 136)
#define M5 C(192, 192, 184)
#define G0 C(0, 16, 8)        // the glass and its frames, dark to light
#define G1 C(0, 32, 16)
#define G2 C(0, 56, 16)
#define G3 C(0, 88, 24)
#define G4 C(0, 128, 32)
#define G5 C(24, 232, 56)
#define BACK C(8, 32, 24)
#define WIRE C(8, 48, 32)
#define WIRE2 C(16, 72, 48)
#define INK C(232, 248, 232)
#define INKS C(0, 56, 24)
#define LABEL C(72, 240, 72)
#define LABELS C(0, 56, 0)
#define O0 C(56, 16, 0)       // what's chosen, the little screen
#define O1 C(136, 56, 0)
#define O2 C(208, 104, 16)
#define O3 C(248, 136, 40)
#define P0 C(48, 32, 96)      // the page arrows
#define P1 C(112, 88, 192)
#define P2 C(176, 160, 240)
#define RED C(208, 32, 32)
#define REDL C(248, 128, 112)
#define REDD C(136, 16, 16)
#define BLUE C(72, 200, 232)
#define BEIGE C(168, 160, 120)
#define BEIGED C(96, 88, 56)
#define BEIGEL C(216, 208, 168)
#define WHITE C(248, 248, 248)
#define YELLOW C(224, 224, 24)
#define DULL C(152, 200, 160)     // (a mail already read)
#define NONE 0xFFFF

static u16 Key(char c)
{
    switch (c)
    {
    case 'k': return M0;
    case 'w': return WHITE;
    case 'r': return RED;
    case 'R': return REDL;
    case 'g': return M3;
    case 'G': return M5;
    case 'd': return M1;
    case 'O': return O3;
    case 'y': return C(248, 216, 96);
    case 'b': return BLUE;
    case 'n': return G3;
    case 'p': return P1;
    case 'P': return P2;
    case 'q': return P0;
    default:  return NONE;
    }
}

static const char *const sNew[] = {"kkkkkkkkkkk", "kOyyyyyyyOk", "kyOyyyyyOyk", "kyyOyyyOyyk", "kyyyOOOyyyk", "kyyOyyyOyyk", "kyOyyyyyOyk", "kkkkkkkkkkk", NULL};
static const char *const sRead[] = {"....ggg....", "..ggdddgg..", "ggdddddddgg", "gGdddddddGg", "gGGdddddGGg", "gGGGdddGGGg", "gGGGGGGGGGg", "ggggggggggg", NULL};
static const char *const sPhoto[] = {"wwwwwww", "wbbbbbw", "wbbnbbw", "wnnnnnw", "wwwwwww", NULL};
static const char *const sBall[] = {"..kkkkk..", ".krrRRrk.", "krrRRrrrk", "krrkkkrrk", "kkkkwkkkk", "kwwkkkwwk", "kwwwwwwwk", ".kwwwwwk.", "..kkkkk..", NULL};
static const char *const sDarkBall[] = {"..kkkkk..", ".kqqppqk.", "kqqppqqqk", "kqqkkkqqk", "kkkkpkkkk", "kppkkkppk", "kpppppppk", ".kpppppk.", "..kkkkk..", NULL};
static const char *const sUp[] = {"....k....", "...kPk...", "..kPppk..", ".kPpppqk.", "kPppppqqk", "kkkkkkkkk", NULL};
static const char *const sSide[] = {"....kk", "..kkPk", "kkPppk", "kPpppk", "kqpppk", "kkqqpk", "..kkqk", "....kk", NULL};
static const char *const sButton[] = {"..kkkkk..", ".kCCCCck.", "kCCccccck", "kCcccccck", "kcccccccd", "kcccccccd", "kcccccddk", ".kccdddk.", "..kkkkk..", NULL};
static const char *const sA[] = {"www", "w.w", "www", "w.w", "w.w", NULL}, *const sB[] = {"ww.", "w.w", "ww.", "w.w", "ww.", NULL};

// ---- the pieces

static void Dot(s32 x, s32 y, u16 c)
{
    if (c != NONE && x >= 0 && x < W && y >= 0 && y < H)
        sUi->buf[y * W + x] = c;
}

static void Box(s32 x, s32 y, s32 w, s32 h, u16 c)
{
    s32 i, j, x1 = min(x + w, W), y1 = min(y + h, H);
    for (j = max(y, 0); j < y1; j++)
        for (i = max(x, 0); i < x1; i++)
            sUi->buf[j * W + i] = c;
}

static void Art(s32 x, s32 y, const char *const *rows, bool8 flip, bool8 turn)
{
    s32 i, j, n = 0, w = strlen(rows[0]);
    while (rows[n] != NULL)
        n++;
    for (j = 0; j < n; j++)
        for (i = 0; i < w; i++)
            Dot(x + i, y + j, Key(rows[turn ? n - 1 - j : j][flip ? w - 1 - i : i]));
}

#define CUT_A 1
#define CUT_B 2
#define CUT_C 4
#define CUT_D 8
#define CUT_ALL 15
// a box with its corners cut off by N (A B above, C D below)
static void CutBox(s32 x, s32 y, s32 w, s32 h, u16 c, s32 n, u8 corners)
{
    s32 j;
    for (j = 0; j < h; j++)
    {
        s32 top = max(0, n - j), bot = max(0, n - (h - 1 - j));
        s32 a = max(corners & CUT_A ? top : 0, corners & CUT_C ? bot : 0);
        s32 b = max(corners & CUT_B ? top : 0, corners & CUT_D ? bot : 0);
        Box(x + a, y + j, w - a - b, 1, c);
    }
}

static const struct Glyph *GlyphOf(u8 font, u8 c)
{
    struct Glyph *g = &sUi->glyphs[font][c];
    if (!g->ready)
    {
        if (font == F_N)
            MP_ExportGlyph(c, g->px, &g->width);
        else if (font == F_S)
            MP_ExportGlyphSmall(c, g->px, &g->width);
        else
            MP_ExportGlyphSmallNarrow(c, g->px, &g->width);
        g->ready = TRUE;
    }
    return g;
}

static bool8 IsBreak(u8 c)
{
    return c == EOS || c == CHAR_NEWLINE || c == CHAR_PROMPT_SCROLL || c == CHAR_PROMPT_CLEAR;
}

static const u8 *SkipCode(const u8 *s)
{
    while (*s == EXT_CTRL_CODE_BEGIN)
        s += 1 + GetExtCtrlCodeLength(s[1]);
    return s;
}

static s32 WidthRaw(const u8 *s, u8 font)
{
    s32 w = 0;
    for (s = SkipCode(s); !IsBreak(*s); s = SkipCode(s + 1))
        w += GlyphOf(font, *s)->width;
    return w;
}

static s32 Width(const u8 *s, u8 font)
{
    return WidthRaw(MP_TextOpts_Filter(s, 0), font);
}

static s32 Text(s32 x, s32 y, const u8 *s, u8 font, u16 ink, u16 shadow, u8 align)
{
    s32 w, i, j;
    s = MP_TextOpts_Filter(s, 0);
    w = WidthRaw(s, font);
    if (align == CENTER)
        x -= w / 2;
    else if (align == RIGHT)
        x -= w;
    for (s = SkipCode(s); !IsBreak(*s); s = SkipCode(s + 1))
    {
        const struct Glyph *g = GlyphOf(font, *s);
        for (j = 0; j < 16; j++)
            for (i = 0; i < g->width && i < 16; i++)
                if (g->px[j][i] == 2)
                    Dot(x + i, y + j, ink);
                else if (g->px[j][i] == 3)
                    Dot(x + i, y + j, shadow);
        x += g->width;
    }
    return w;
}

static s32 Say(s32 x, s32 y, const u8 *s, u8 font)
{
    return Text(x, y, s, font, INK, INKS, LEFT);
}

static void Label(s32 x, s32 y, const u8 *s, u8 font, u8 align)
{
    Text(x, y, s, font, LABEL, LABELS, align);
}

// the first of the fonts from FONT on that it fits WIDTH in
static u8 Fit(const u8 *s, u8 font, s32 width)
{
    while (font < F_SN && Width(s, font) > width)
        font++;
    return font;
}

static void Button(s32 x, s32 y, const char *const *letter, u16 col, u16 light, u16 dark)
{
    s32 i, j;
    for (j = 0; sButton[j]; j++)
        for (i = 0; i < 9; i++)
        {
            char c = sButton[j][i];
            Dot(x + i, y + j, c == 'k' ? M0 : c == 'c' ? col : c == 'C' ? light : c == 'd' ? dark : NONE);
        }
    Art(x + 3, y + 2, letter, FALSE, FALSE);
}

static void ButtonA(s32 x, s32 y) { Button(x, y, sA, C(0, 128, 112), C(96, 216, 192), C(0, 80, 72)); }
static void ButtonB(s32 x, s32 y) { Button(x, y, sB, RED, REDL, REDD); }

static void Pane(s32 x, s32 y, s32 w, s32 h)
{
    CutBox(x, y, w, h, M0, 1, CUT_ALL);
    Box(x + 1, y + 1, w - 2, h - 2, G1);
    Box(x + 1, y + 1, w - 2, 1, G0);
}

// a page's panel: a green frame round dark glass
static void Glass(s32 x, s32 y, s32 w, s32 h, s32 n)
{
    CutBox(x, y, w, h, M0, n, CUT_ALL);
    CutBox(x + 1, y + 1, w - 2, h - 2, G4, n, CUT_ALL);
    CutBox(x + 2, y + 2, w - 3, h - 3, G2, n, CUT_ALL);
    CutBox(x + 2, y + 2, w - 4, h - 4, G3, n, CUT_ALL);
    Pane(x + 4, y + 4, w - 8, h - 8);
}

static void ScrollBar(s32 x, s32 y, s32 h, u32 top, u32 shown, u32 count)
{
    s32 room = h - 4, size = count > shown ? max(6, room * shown / count) : room;
    s32 at = 2 + (count > shown ? (room - size) * top / (count - shown) : 0);
    Box(x, y, 5, h, M0);
    Box(x + 1, y + 1, 3, h - 2, G1);
    Box(x + 1, y + at, 3, size, RED);
    Box(x + 1, y + at, 1, size, REDL);
}

static void Pointer(s32 x, s32 y, s32 n, u16 c)   // (a small arrow to the right)
{
    s32 k;
    for (k = 0; k < n; k++)
        Box(x + k, y + k, 1, 2 * (n - k) - 1, c);
}

static void Dim(void)
{
    u32 i;
    for (i = 27 * W; i < W * H; i++)
    {
        u16 c = sUi->buf[i];
        sUi->buf[i] = ((c & 31) * 3 / 8) | ((c >> 5 & 31) * 3 / 8) << 5 | ((c >> 10 & 31) * 3 / 8) << 10;
    }
}

// ---- the pictures

static void Tiles(const u8 *tiles, const u16 *pal, u16 *out)   // (64x64, 4bpp)
{
    u32 t, y, x;
    for (t = 0; t < 64; t++)
        for (y = 0; y < 8; y++)
            for (x = 0; x < 8; x++)
            {
                u32 v = (tiles[t * 32 + y * 4 + x / 2] >> ((x & 1) * 4)) & 0xF;
                out[(t / 8 * 8 + y) * 64 + t % 8 * 8 + x] = v ? pal[v] | 0x8000 : 0;
            }
}

static const u16 *MonPicture(u16 species, u32 personality, bool8 back)
{
    struct Picture *p = &sUi->pic;
    u8 kind = back ? PIC_BACK : PIC_FRONT;
    if (p->species != species || p->personality != personality || p->kind != kind)
    {
        u8 *tiles = AllocZeroed(64 * 64 / 2 * 4);
        u16 pal[32];
        // (an OT with which it isn't shiny)
        u32 otId = ((personality >> 16) ^ (personality & 0xFFFF)) ^ 0xFFFF;
        if (tiles == NULL)
            return p->px;
        LoadSpecialPokePic(back ? &gMonBackPicTable[species] : &gMonFrontPicTable[species], tiles, species, personality, !back);
        LZDecompressWram(GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality), pal);
        Tiles(tiles, pal, p->px);
        Free(tiles);
        p->species = species, p->personality = personality, p->kind = kind;
    }
    return p->px;
}

static const u16 *HeroPicture(void)
{
    if (sUi->hero.kind != PIC_HERO)
    {
        u8 *tiles = AllocZeroed(64 * 64 / 2 * 4);
        u16 pal[16];
        if (tiles == NULL)
            return sUi->hero.px;
        MP_Avatar_PreviewFront(tiles, pal);
        Tiles(tiles, pal, sUi->hero.px);
        Free(tiles);
        sUi->hero.kind = PIC_HERO;
    }
    return sUi->hero.px;
}

static void Picture(const u16 *px, s32 x, s32 y, s32 sx, s32 sy, s32 w, s32 h, s32 zoom)
{
    s32 i, j;
    for (j = 0; j < h * zoom; j++)
        for (i = 0; i < w * zoom; i++)
        {
            u16 c = px[(sy + j / zoom) * 64 + sx + i / zoom];
            if (c & 0x8000)
                Dot(x + i, y + j, c & 0x7FFF);
        }
}

// A picture's shape in one colour, SCALE / 256 of the POKéDEX's size page (256 = as it is, more is smaller), its middle
// at X, Y, inside CLIP
static void Shape(const u16 *px, s32 cx, s32 cy, u32 scale, u16 c, s32 clipX, s32 clipY, s32 clipW, s32 clipH)
{
    s32 x, y;
    if (scale == 0)
        scale = 256;
    for (y = clipY; y < clipY + clipH; y++)
        for (x = clipX; x < clipX + clipW; x++)
        {
            s32 sx = 32 + ((x - cx) * (s32)scale >> 8), sy = 32 + ((y - cy) * (s32)scale >> 8);
            if (sx >= 0 && sx < 64 && sy >= 0 && sy < 64 && (px[sy * 64 + sx] & 0x8000))
                Dot(x, y, c);
        }
}

static void TypeIcon(s32 x, s32 y, u8 type)
{
    static u8 sTiles[(NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT) * 0x100];
    static u16 sPals[16 * 3];
    static bool8 sReady;
    s32 i, j;
    if (!sReady)
    {
        LZDecompressWram(gMoveTypes_Gfx, sTiles);
        LZDecompressWram(gMoveTypes_Pal, sPals);
        sReady = TRUE;
    }
    for (j = 0; j < 12; j++)
        for (i = 0; i < 32; i++)
        {
            const u8 *t = sTiles + type * 0x100 + (j / 8 * 4 + i / 8) * 32;
            u32 v = (t[j % 8 * 4 + i % 8 / 2] >> ((i & 1) * 4)) & 0xF;
            if (v)
                Dot(x + i, y + j, sPals[16 * MP_TypeIconPal(type) + v] & 0x7FFF);
        }
}

// ---- the words, broken into lines

static const u8 *Expand(const u8 *s)
{
    StringExpandPlaceholders(sUi->str, s);
    return sUi->str;
}

// Kai's pack holds a line as its message box shows it: a break there ends a sentence of Colosseum's or only the box's
// width (the next word wouldn't have fitted). The second kind goes: the page breaks its own lines
#define BOX_WIDTH 200
static void Wrap(const u8 *src, u8 font, s32 width)
{
    static u8 sText[1000];
    const u8 *s;
    s32 lineW = 0, boxW = 0;
    u32 n = 0, len = 0;
    u8 *out = sUi->lines[0];
    StringCopy(sText, MP_TextOpts_Filter(Expand(src), 0));
    s = sText;
    while (*s != EOS && n < LINES)
    {
        u8 word[LINE_LEN];
        u32 k = 0;
        s32 w = 0, boxWord = 0, space = GlyphOf(font, CHAR_SPACE)->width;
        while (*s == CHAR_SPACE || *s == EXT_CTRL_CODE_BEGIN)
            s = *s == CHAR_SPACE ? s + 1 : SkipCode(s);
        while (!IsBreak(*s) && *s != CHAR_SPACE && *s != EXT_CTRL_CODE_BEGIN && k < LINE_LEN - 2)
        {
            w += GlyphOf(font, *s)->width;
            boxWord += GlyphOf(F_N, *s)->width;
            word[k++] = *s++;
        }
        if (k != 0)
        {
            if (len != 0 && (lineW + space + w > width || len + 1 + k >= LINE_LEN))
            {
                out[len] = EOS;
                if (++n == LINES)
                    break;
                out = sUi->lines[n], len = 0, lineW = 0;
            }
            if (len != 0)
                out[len++] = CHAR_SPACE, lineW += space;
            memcpy(out + len, word, k);
            len += k, lineW += w;
            boxW += (boxW ? GlyphOf(F_N, CHAR_SPACE)->width : 0) + boxWord;
        }
        if (IsBreak(*s) && *s != EOS)
        {
            const u8 *t;
            s32 next = GlyphOf(F_N, CHAR_SPACE)->width;
            bool8 hard = *s == CHAR_PROMPT_CLEAR;
            for (t = s + 1; !IsBreak(*t) && *t != CHAR_SPACE; t++)
                next += GlyphOf(F_N, *t)->width;
            if ((hard || boxW + next <= BOX_WIDTH) && len != 0)
            {
                out[len] = EOS;
                if (++n == LINES)
                    break;
                out = sUi->lines[n], len = 0, lineW = 0;
            }
            boxW = 0;
            s++;
        }
    }
    if (n < LINES && len != 0)
        out[len] = EOS, n++;
    sUi->lineCount = n;
}

// S in a box, in the normal font while its lines fit, else in the small one
static void Lines(s32 x, s32 y, s32 w, s32 h, const u8 *s, bool8 middle)
{
    u8 font = F_N;
    s32 step = 13, i, at;
    Wrap(s, font, w);
    if (sUi->lineCount * step > h)
        font = F_S, step = 9, Wrap(s, font, w);
    at = middle ? y + (h - sUi->lineCount * step) / 2 - (font == F_N ? 1 : 3) : y;
    for (i = 0; i < sUi->lineCount; i++)
        Say(x, at + i * step, sUi->lines[i], font);
}

// ---- the back, the case's top, the line at the bottom

static void Ring(s32 cx, s32 cy, s32 r, u16 c)
{
    s32 i, j, lo = (r * 100 - 55) * (r * 100 - 55), hi = (r * 100 + 55) * (r * 100 + 55);
    for (j = -r - 1; j <= r + 1; j++)
        for (i = -r - 1; i <= r + 1; i++)
        {
            s32 d = (i * i + j * j) * 10000;
            if (d > lo && d < hi)
                Dot(cx + i, cy + j, c);
        }
}

static void Bead(s32 r, u32 angle)
{
    s32 x = 60 + ((r * Cos2(angle % 360) + 0x800) >> 12), y = 88 + ((r * Sin2(angle % 360) + 0x800) >> 12);
    Box(x - 1, y - 1, 3, 3, G5);
    Dot(x, y, G1);
}

static void Wire(bool8 rings)   // the circuit board every page has behind it; behind a POKéMON its turning rings
{
    static const u8 sRuns[][4] = {
        {0, 34, 46, 0}, {46, 34, 0, 14}, {46, 48, 26, 0}, {72, 28, 0, 20}, {72, 40, 40, 0}, {112, 40, 0, 26},
        {112, 66, 30, 0}, {142, 30, 0, 36}, {142, 52, 50, 0}, {192, 52, 0, 18}, {192, 70, 48, 0}, {176, 26, 0, 26},
        {0, 62, 20, 0}, {20, 62, 0, 26}, {20, 88, 60, 0}, {80, 66, 0, 22}, {80, 66, 32, 0}, {56, 88, 0, 28},
        {0, 116, 56, 0}, {96, 88, 0, 30}, {80, 88, 62, 0}, {142, 88, 0, 24}, {96, 118, 74, 0}, {170, 92, 0, 26},
        {170, 92, 70, 0}, {206, 92, 0, 32}, {206, 124, 34, 0}, {36, 116, 0, 44}, {36, 142, 80, 0}, {116, 118, 0, 42},
        {116, 150, 60, 0}, {176, 118, 0, 42}, {176, 138, 64, 0}, {0, 134, 36, 0},
    };
    u32 i;
    Box(0, 0, W, H, BACK);
    for (i = 0; i < ARRAY_COUNT(sRuns); i++)
        Box(sRuns[i][0], sRuns[i][1], max(sRuns[i][2], 1), max(sRuns[i][3], 1), WIRE);
    for (i = 0; i < ARRAY_COUNT(sRuns); i += 3)
        Box(sRuns[i][0] - 1, sRuns[i][1] - 1, 3, 3, WIRE2);
    if (rings)
    {
        u32 t = sUi->frame;
        Ring(60, 88, 46, WIRE2);
        Ring(60, 88, 37, G3);
        Ring(60, 88, 26, WIRE2);
        Bead(46, t / 4), Bead(46, t / 4 + 180);
        Bead(37, 90 + t / 2), Bead(37, 270 + t / 2);
        Bead(26, 359 - t / 3 % 360), Bead(26, 539 - t / 3 % 360);
    }
}

static const u8 sTextCancel[] = _("CANCEL");
static const u8 sTextSearch[] = _("SEARCH");

static void Head(const u8 *title, bool8 star, bool8 search)
{
    static const u16 sPipes[7] = {M3, M2, M0, M3, M2, M1, M0};
    s32 x, y, i, j, k, w;
    Box(0, 0, W, 9, M2);
    Box(0, 0, W, 1, M0);
    for (y = 1; y < 8; y++)
        Box(0, y, 74, 1, sPipes[y - 1]);
    for (x = 62; x < 74; x += 4)
        Box(x, 1, 2, 7, M1);
    Box(74, 0, 1, 9, M0);
    CutBox(75, 1, 20, 8, M4, 2, CUT_B);
    CutBox(76, 2, 18, 7, M3, 2, CUT_B);
    for (x = 98; x < 166; x += 4)   // (the grille)
        for (y = 2; y <= 5; y += 3)
        {
            Dot(x + (y == 5) * 2, y, M0);
            Dot(x + 1 + (y == 5) * 2, y, M1);
        }
    Box(170, 1, 60, 1, M4);
    Box(170, 6, 50, 1, M1);
    CutBox(3, 8, 232, 18, M0, 3, CUT_ALL);
    CutBox(4, 9, 230, 16, M3, 3, CUT_ALL);
    CutBox(4, 9, 230, 15, M4, 3, CUT_ALL);
    CutBox(5, 10, 229, 14, M2, 3, CUT_ALL);
    Box(13, 10, 214, 14, M0);
    Box(14, 11, 212, 12, G1);
    for (y = 12; y < 23; y += 2)
        Box(14, y, 212, 1, G0);
    CutBox(62, 24, 70, 3, M3, 2, CUT_C | CUT_D);
    Box(64, 26, 66, 1, M0);
    for (x = 150; x <= 165; x += 5)
        Box(x, 24, 3, 2, M1);
    Box(196, 24, 24, 1, O1);
    for (y = 12; y <= 20; y += 8)
    {
        Box(8, y, 2, 2, M0);
        Dot(8, y, M5);
    }
    for (j = -4; j <= 4; j++)   // (the big screw)
        for (i = -4; i <= 4; i++)
            if (i * i + j * j < 18)
                Dot(233 + i, 9 + j, i * i + j * j > 10 ? M0 : i + j < -1 ? M5 : M4);
    for (k = -2; k <= 2; k++)
        Dot(233 + k, 9 + k, M1);
    if (star)   // (the star the font hasn't)
    {
        static const u8 sP[] = _("P"), sDa[] = _("DA");
        static const char *const sStar[7] = {"...#...", "...#...", "#######", ".#####.", "..###..", ".##.##.", ".#...#."};
        w = Say(20, 9, sP, F_N);
        for (k = 1; k >= 0; k--)
            for (j = 0; j < 7; j++)
                for (i = 0; i < 7; i++)
                    if (sStar[j][i] == '#')
                        Dot(20 + w + i + k, 13 + j + k, k ? INKS : INK);
        Say(28 + w, 9, sDa, F_N);
    }
    else
        Say(20, 9, title, F_N);
    x = 220 - Width(sTextCancel, F_S);
    Say(x, 9, sTextCancel, F_S);
    ButtonB(x - 11, 12);
    if (search)
    {
        w = Width(sTextSearch, F_S);
        Say(x - 20 - w, 9, sTextSearch, F_S);
        CutBox(x - 44 - w, 13, 22, 8, M0, 2, CUT_ALL);
        CutBox(x - 43 - w, 14, 20, 6, M4, 2, CUT_ALL);
        Box(x - 39 - w, 16, 12, 2, M1);
    }
}

static void Foot(const u8 *s)
{
    s32 y = 140, k;
    Box(0, y, W, 17, G0);
    CutBox(10, y + 1, 220, 15, G2, 6, CUT_A | CUT_B);
    Box(16, y + 14, 208, 2, G1);
    for (k = 0; k < 5; k++)
    {
        Box(k * 49 - 4, y - 1, 46, 1, k > 2 ? G5 : k % 2 ? M3 : G4);
        Box(k * 49 - 4, y + 16, 46, 1, k < 2 ? G5 : (k + 1) % 2 ? M3 : G4);
    }
    Say(24, y + 1, s, Width(s, F_N) < 196 ? F_N : F_S);
}

// a green frame, its corners cut by 4 (the Snag List's)
static void Frame(s32 x, s32 y, s32 w, s32 h)
{
    CutBox(x, y, w, h, M0, 4, CUT_ALL);
    CutBox(x + 1, y + 1, w - 2, h - 2, G4, 4, CUT_ALL);
    CutBox(x + 2, y + 2, w - 3, h - 3, G2, 4, CUT_ALL);
    CutBox(x + 2, y + 2, w - 4, h - 4, G3, 4, CUT_ALL);
}

// ------------------------------------------------------------------------------------------------------- the main menu

static void DrawMain(void)
{
    static const u16 sRowText[] = {0x36D3, 0x36D1, 0x36D2, 0x36D0}, sRowFoot[] = {0x36D6, 0x36D7, 0x36D8, 0x36D9};
    static const u8 sDollars[] = _("Moé Dollars"), sCoupons[] = _("Moé Coupons");
    s32 i, j, k, x = 124, y = 34, w = 130, h = 100, step = sUi->rowCount == 4 ? 24 : 30;
    u8 num[24], *p;
    Wire(FALSE);
    Head(NULL, TRUE, FALSE);
    for (i = 0; i < sUi->rowCount; i++)
    {
        bool8 on = i == sUi->row;
        u8 what = sUi->rows[i];
        s32 yy = 38 + i * step;
        const u8 *s = Expand(Orre_Text(sRowText[what]));
        for (j = -6; j <= 6; j++)
            for (k = -6; k <= 6; k++)
            {
                s32 d = (j * j + k * k) * 100;
                if ((d > 540 * 540 / 100 && d < 660 * 660 / 100) || (d > 240 * 240 / 100 && d < 360 * 360 / 100) || d == 0)
                    Dot(14 + k, yy + 8 + j, on ? G5 : G3);
            }
        w = Say(26, yy, s, Fit(s, F_N, 88));
        if (on)
            for (k = 0; k < 6; k++)
                Box(26 + w + 4 + k, yy + 8 - k, 1, 2 * k + 1, G5);
        if (what == M_MAIL && Orre_Mail_Unread() != 0)
            Art(3, yy - 3, sNew, FALSE, FALSE);
    }
    w = 130;   // the owner: a gunmetal frame off the right edge
    CutBox(x, y, w, h, M0, 8, CUT_A | CUT_C);
    CutBox(x + 1, y + 1, w, h - 2, M4, 8, CUT_A | CUT_C);
    CutBox(x + 2, y + 2, w, h - 4, M2, 8, CUT_A | CUT_C);
    CutBox(x + 5, y + 7, w, h - 14, M0, 5, CUT_A | CUT_C);
    CutBox(x + 6, y + 8, w, h - 16, G1, 5, CUT_A | CUT_C);
    for (k = 0; k < 5; k++)
    {
        Box(188 + k * 7, y + 3, 4, 3, M1);
        Box(196 + k * 7, y + h - 6, 4, 3, M1);
        Box(x + 2, 66 + k * 5, 2, 3, M1);
    }
    for (j = 0; j < 2; j++)
    {
        s32 sy = j ? y + h - 6 : y + 4;
        Box(x + 11, sy, 2, 2, M0);
        Dot(x + 11, sy, M5);
    }
    for (j = -32; j <= 32; j++)   // (the ball in the glass)
        for (i = -32; i <= 32; i++)
        {
            s32 d = i * i + j * j;
            if (((d < 1024 && abs(j) > 2 && d > 121) || d < 49) && x + 7 < 214 + i && y + 8 < 76 + j && 76 + j < y + h - 9)
                Dot(214 + i, 76 + j, WIRE);
        }
    Picture(HeroPicture(), 134, 42, 8, 0, 48, 42, 1);
    Say(184, 48, gSaveBlock2Ptr->playerName, Fit(gSaveBlock2Ptr->playerName, F_N, 54));
    p = StringCopy(num, Orre_Text(0x36DB));
    ConvertIntToDecimalStringN(p, gSaveBlock2Ptr->playerTrainerId[0] | gSaveBlock2Ptr->playerTrainerId[1] << 8, STR_CONV_MODE_LEADING_ZEROS, 5);
    Say(184, 63, num, F_S);
    Box(132, 84, 108, 1, G3);
    Say(134, 84, sDollars, F_S);
    num[0] = CHAR_CURRENCY;
    ConvertIntToDecimalStringN(num + 1, GetMoney(&gSaveBlock1Ptr->money), STR_CONV_MODE_LEFT_ALIGN, 7);
    Text(236, 84, num, F_S, INK, INKS, RIGHT);
    Say(134, 97, sCoupons, F_S);
    p = ConvertIntToDecimalStringN(num, Orre_Coupons(), STR_CONV_MODE_LEFT_ALIGN, 7);
    *p++ = CHAR_SPACE, *p++ = CHAR_p, *p++ = CHAR_t, *p++ = CHAR_s, *p = EOS;
    Text(236, 97, num, F_S, INK, INKS, RIGHT);
    Say(134, 110, Orre_Text(0x36DE), F_S);
    p = ConvertIntToDecimalStringN(num, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    *p++ = CHAR_COLON;
    ConvertIntToDecimalStringN(p, gSaveBlock2Ptr->playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    Text(236, 110, num, F_S, INK, INKS, RIGHT);
    Foot(Orre_Text(sRowFoot[sUi->rows[sUi->row]]));
}

// ----------------------------------------------------------------------------------------------------------- the e-mail

static s32 Compare(const u8 *a, const u8 *b)
{
    while (*a == *b && *a != EOS)
        a++, b++;
    return *a == EOS ? (*b == EOS ? 0 : -1) : *b == EOS ? 1 : *a - *b;
}

static void SortMails(void)   // (0 newest, 1 oldest, 2 by sender, 3 by subject: the newer first in each)
{
    struct OrreMailRow tmp;
    s32 i, j, n = sUi->mailCount = Orre_Mail_Rows(sUi->mails, ARRAY_COUNT(sUi->mails));
    if (sPda.sort != 1)
        for (i = 0; i < n / 2; i++)
            tmp = sUi->mails[i], sUi->mails[i] = sUi->mails[n - 1 - i], sUi->mails[n - 1 - i] = tmp;
    if (sPda.sort < 2)
        return;
    for (i = 1; i < n; i++)
    {
        tmp = sUi->mails[i];
        for (j = i; j > 0; j--)
        {
            const struct OrreMailRow *o = &sUi->mails[j - 1];
            if (Compare(Orre_Text(sPda.sort == 2 ? o->sender : o->subject), Orre_Text(sPda.sort == 2 ? tmp.sender : tmp.subject)) <= 0)
                break;
            sUi->mails[j] = *o;
        }
        sUi->mails[j] = tmp;
    }
}

static const u8 *MailTitle(void)
{
    static u8 sTitle[40];
    StringCopyN(sTitle, Expand(Orre_Text(0x36B3)), sizeof(sTitle) - 1);
    sTitle[sizeof(sTitle) - 1] = EOS;
    return sTitle;
}

static void DrawMails(void)
{
    const s32 x0 = 13, xs = 31, xt = 120, x1 = 227;   // (every subject and sender fits)
    const s32 cols[4] = {x0, xs, xt, x1};
    s32 i, k, first = sUi->mail / MAILS_SHOWN * MAILS_SHOWN, pages = max(1, (sUi->mailCount + MAILS_SHOWN - 1) / MAILS_SHOWN);
    u8 num[16], *p;
    Wire(FALSE);
    Head(MailTitle(), FALSE, FALSE);
    if (pages > 1)
    {
        Art(3, 80, sSide, FALSE, FALSE);
        Art(231, 80, sSide, TRUE, FALSE);
    }
    CutBox(170, 28, 54, 12, G4, 4, CUT_A | CUT_B);
    CutBox(171, 29, 52, 12, G2, 4, CUT_A | CUT_B);
    p = ConvertIntToDecimalStringN(num, first / MAILS_SHOWN + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    *p++ = CHAR_SPACE, *p++ = CHAR_SLASH, *p++ = CHAR_SPACE;
    ConvertIntToDecimalStringN(p, pages, STR_CONV_MODE_LEFT_ALIGN, 2);
    Text(218, 26, num, F_S, INK, INKS, RIGHT);
    Box(x0, 39, x1 - x0, 14, M0);
    for (k = 0; k < 3; k++)
    {
        s32 a = cols[k], b = cols[k + 1];
        Box(a + 1, 40, b - a - 1, 12, G3);
        Box(a + 1, 40, b - a - 1, 1, G4);
        Box(a + 1, 50, b - a - 1, 2, G2);
    }
    Label((xs + xt) / 2, 38, Orre_Text(0x36BF), F_N, CENTER);
    Label((xt + x1) / 2, 38, Orre_Text(0x36BE), F_N, CENTER);
    for (i = 0; i < MAILS_SHOWN; i++)
    {
        s32 y = 53 + i * 12, n = first + i;
        bool8 here = n < sUi->mailCount, on = here && n == sUi->mail && sUi->mailFocus == 0;
        const struct OrreMailRow *m = &sUi->mails[n];
        Box(x0, y, x1 - x0, 12, on ? O2 : G3);
        for (k = 0; k < 3; k++)
            Box(cols[k] + 1, y + on, cols[k + 1] - cols[k] - (k < 2 ? 1 : 2), 11 - on, on ? O0 : G0);
        if (!here)
            continue;
        Art(x0 + 3, y + 2, m->read ? sRead : sNew, FALSE, FALSE);
        if (m->photo)
            Art(x0 + 11, y + 6, sPhoto, FALSE, FALSE);
        Text(xs + 4, y - 2, Orre_Text(m->subject), Fit(Orre_Text(m->subject), F_S, xt - xs - 5), m->read ? DULL : INK, INKS, LEFT);
        Text(xt + 4, y - 2, Orre_Text(m->sender), Fit(Orre_Text(m->sender), F_S, x1 - xt - 6), m->read ? DULL : INK, INKS, LEFT);
    }
    Box(x0, 137, x1 - x0, 1, G3);
    for (k = 0; k < 2; k++)
    {
        s32 x = k ? 126 : 36;
        bool8 on = sUi->mailFocus == k + 1;
        Box(x, 142, 78, 14, on ? O2 : G4);
        Box(x + 1, 143, 76, 12, on ? O0 : G1);
        Text(x + 39, 141, Orre_Text(k ? 0x36B7 : 0x36B6), F_N, INK, INKS, CENTER);
    }
}

// Sort's and Alert Tone's lists, over the mailbox
static u32 PopupCount(void)
{
    return sUi->page == P_SORT ? 5 : 11;
}

static void DrawPopup(void)
{
    static const u16 sSorts[5] = {0x36BC, 0x36BD, 0x36BE, 0x36BF, 0x36CD};
    bool8 sort = sUi->page == P_SORT;
    s32 i, n = PopupCount(), step = sort ? 14 : 10, h = n * step + 14, x = 70, w = 100;
    s32 y = 28 + (H - 28 - h) / 2;
    u8 font = sort ? F_N : F_S, now = sort ? sPda.sort : sPda.tone;
    DrawMails();
    Dim();
    Glass(x, y, w, h, 5);
    for (i = 0; i < n; i++)
    {
        s32 yy = y + 7 + i * step;
        if (i == sUi->popup)
        {
            Box(x + 5, yy, w - 10, step, O2);
            Box(x + 6, yy + 1, w - 12, step - 2, O0);
            Pointer(x + 10, yy + step / 2 - 3, 4, O3);
        }
        Say(x + 24, yy + step / 2 - 8 - sort, Orre_Text(sort ? sSorts[i] : 0x36C3 + i), font);
        if (i == now && i != n - 1)   // (the one in use)
            Box(x + 17, yy + step / 2 - 1, 3, 3, G5);
    }
}

static void OpenMail(void)
{
    const struct OrreMailRow *m = &sUi->mails[sUi->mail];
    Orre_Mail_Read(m->slot);
    sUi->mails[sUi->mail].read = TRUE;
    sUi->hasPhoto = m->photo != 0 && Orre_Mail_Photo(m->photo, sUi->photo);
    sUi->line = 0;
}

static void DrawMail(bool8 photo)
{
    const struct OrreMailRow *m = &sUi->mails[sUi->mail];
    s32 i, k;
    Wire(FALSE);
    Head(MailTitle(), FALSE, FALSE);
    Art(9, 33, sRead, FALSE, FALSE);
    if (sUi->hasPhoto)
        Art(16, 39, sPhoto, FALSE, FALSE);
    for (i = 0; i < 2; i++)
    {
        s32 y = 28 + i * 14;
        const u8 *s = Orre_Text(i ? m->sender : m->subject);
        Box(29, y, 151, 13, G4);
        Box(30, y + 1, 45, 11, G3);
        Box(30, y + 1, 45, 1, G4);
        Box(76, y + 1, 103, 11, G0);
        Label(52, y - 2, Orre_Text(i ? 0x36BE : 0x36BF), F_N, CENTER);
        Say(80, y - 1, s, Fit(s, F_S, 98));
    }
    if (sUi->hasPhoto)
    {
        Say(185, 26, Orre_Text(0x36B9), F_N);
        ButtonA(202, 42);
    }
    Glass(8, 56, 224, 90, 5);
    Wrap(Orre_Text(m->words), F_N, 200);
    for (i = 0; i < READ_LINES && sUi->line + i < sUi->lineCount; i++)
        Say(20, 61 + i * 15, sUi->lines[sUi->line + i], F_N);
    if (sUi->line + READ_LINES < sUi->lineCount)   // (more of it)
        for (k = 0; k < 4; k++)
            Box(217 - k, 135 - k + (sUi->frame / 16 & 1), 1 + 2 * k, 1, k > 1 ? RED : REDL);
    if (sUi->mailCount > 1)
    {
        Art(146, 149, sUp, FALSE, FALSE);
        Art(157, 149, sUp, FALSE, TRUE);
        Say(170, 146, Orre_Text(0x36BA), F_N);
    }
    if (photo)
    {
        s32 x, y;
        Dim();
        Glass(45, 27, 150, 118, 6);
        for (y = 0; y < 96; y++)
            for (x = 0; x < 128; x++)
                Dot(56 + x, 38 + y, sUi->photo[y * 128 + x] & 0x7FFF);
        for (k = 0; k < 2; k++)
        {
            x = k ? 195 : 39;
            Box(x + 1, 62, 4, 48, G3);
            Box(x + 2, 60, 2, 52, G4);
        }
        ButtonB(98, 147);
        Say(110, 144, Orre_Text(0x36E5), F_N);
    }
}

// ----------------------------------------------------------------------------------------------------------- Snag List

struct Snag
{
    const struct OrreShadowMon *data;
    bool8 met, snagged, purified, who;
    u32 personality, words;
    u8 level;                 // 0 nothing's known, 1 its name, 2 its trainer too
};

static u16 Be16(const u8 *p) { return p[0] << 8 | p[1]; }
static u32 Be32(const u8 *p) { return (u32)Be16(p) << 16 | Be16(p + 2); }

static bool8 SnagOf(u8 id, struct Snag *s)
{
    u8 flags = 0;
    memset(s, 0, sizeof(*s));
    if ((s->data = Orre_Shadow_Data(id)) == NULL)
        return FALSE;
    Orre_Shadow_Known(id, &flags, &s->who, &s->personality);
    s->snagged = (flags & 1) != 0, s->purified = (flags & 2) != 0, s->met = flags != 0;
    if (!s->met && Orre_Shadow_State(id) == 0)
        return FALSE;
    s->words = 0x18D1;
    if (id < MODERN_FIRST)   // Colosseum's own list for it
    {
        u32 size, at, k;
        const u8 *d = Orre_Vm_Data(&size);
        at = 0x1439D8 + id * 0x38 + 0x1E;
        if (d != NULL && at + 2 <= size)
            for (at = 0x144F10 + Be16(d + at) * 8, k = 0; k < 16 && at + 8 <= size && Be32(d + at + 4) != 0; k++, at += 8)
                if (Orre_FlagValue(Be16(d + at + 2)) == d[at])
                    s->level = d[at + 1], s->words = Be32(d + at + 4);
    }
    if (s->met && s->level < 2)   // (a newer generation's, or one whose flags a save from before hasn't)
        s->level = 2, s->words = s->snagged ? 0x18CE : 0x18CF;
    return TRUE;
}

static const u8 *SnagName(const struct Snag *s)
{
    return s->level ? gSpeciesNames[s->data->species] : Orre_Text(0x371F);
}

static const u8 *SnagTrainer(const struct Snag *s)
{
    static u8 sName[48];
    u8 id = s->data->id, kind[24], name[24];
    u16 trainer = s->data->trainers[0];
    if (s->level < 2)
        return Orre_Text(0x3720);
    if (id == 67)   // (the player's double, by the name he gives and what he was)
    {
        StringCopyN(kind, Orre_Text(0x12C0), 23), kind[23] = EOS;
        StringCopyN(name, Orre_Text(0x12B0), 23), name[23] = EOS;
    }
    else
    {
        if (id >= MODERN_FIRST)
            trainer = sPda.trainer[id - MODERN_FIRST];
        else if (s->data->trainers[1] && PlaceOf(id) != AT(PHENAC_CITY))
            trainer = s->data->trainers[1];
        if (trainer == 0 || !Orre_ColoTrainerName(trainer, kind, name, 20))
            return Orre_Text(0x3720);
    }
    StringCopy(sName, kind);
    if (kind[0] != EOS && name[0] != EOS)
    {
        static const u8 sSpace[] = _(" ");
        StringAppend(sName, sSpace);
    }
    return StringAppend(sName, name), sName;
}

static const u8 *SnagStatus(const struct Snag *s)
{
    return Orre_Text(!s->snagged ? 0x36E8 : s->purified ? 0x36E7 : 0x36E6);
}

static void SnagPlace(const struct Snag *s, u8 *out)
{
    const u8 *t = Orre_Text(s->words);
    u8 name[32], line[400];
    u32 i;
    GetMapName(name, MAPSEC_ORRE_FIRST + PlaceOf(s->data->id) - 1, 0);
    Orre_SetStrVar(0x31, name);
    for (i = 0; i < sizeof(line) - 1 && t[i] != EOS; i++)
    {
        line[i] = t[i];
        if (t[i] == PLACEHOLDER_BEGIN && i != 0 && line[i - 1] == CHAR_SPACE && s->words == 0x18CE)
            line[i - 1] = CHAR_PROMPT_CLEAR;   // (the place starts a line of its own, as Colosseum's)
        else if (s->words == 0x18CF && t[i] == CHAR_EXCL_MARK && t[i + 1] == CHAR_SPACE)
            line[++i] = CHAR_PROMPT_CLEAR;     // (and what came of it the next)
    }
    line[i] = EOS;
    if (s->words == 0x18CF)
        for (i = 0; line[i] != EOS; i++)
            if (line[i] == CHAR_NEWLINE || line[i] == CHAR_PROMPT_SCROLL)
                line[i] = CHAR_SPACE;          // (the message box's own break)
    StringExpandPlaceholders(out, line);
}

static void ListSnags(void)
{
    struct Snag s;
    bool8 in[MAX_IDS] = {0};
    u32 i;
    sUi->snagCount = 0;
    for (i = 0; i < sPda.orderCount; i++)
        if (!in[sPda.order[i]] && SnagOf(sPda.order[i], &s))
            in[sPda.order[i]] = TRUE, sUi->snags[sUi->snagCount++] = sPda.order[i];
    for (i = 1; i < MAX_IDS; i++)   // (known before the P·DA kept the order)
        if (!in[i] && SnagOf(i, &s))
            sUi->snags[sUi->snagCount++] = i;
    if (sUi->snag >= sUi->snagCount)
        sUi->snag = sUi->snagTop = 0;
}

static void DrawSnags(void)
{
    static const u8 sPkmn[] = _("PKMN"), sNothing[] = _("");
    static const u8 sCols[3][2] = {{17, 17}, {36, 64}, {102, 114}};
    struct Snag s;
    const u8 *foot = sNothing;
    s32 i, k, x = 12, y = 35, w = 216, h = 102;
    Wire(FALSE);
    Head(Orre_Text(0x36B4), FALSE, FALSE);
    if (sUi->snagTop > 0)
        Art(115, 28, sUp, FALSE, FALSE);
    Frame(x, y, w, h);
    Box(60, y, 120, 2, M0);
    Box(66, y + 2, 108, 1, G5);
    CutBox(17, 39, 84, 11, G1, 3, CUT_ALL);
    CutBox(105, 39, 110, 11, G1, 3, CUT_ALL);
    Art(20, 40, sBall, FALSE, FALSE);
    Label(38, 37, sPkmn, F_N, LEFT);
    Label(114, 37, Orre_Text(0x154), F_N, LEFT);
    for (k = 0; k < 3; k++)
    {
        Box(sCols[k][0] - 1, 52, sCols[k][1] + 1, 82, M0);
        Box(sCols[k][0], 53, sCols[k][1] - 1, 80, G0);
    }
    for (i = 0; i < SNAGS_SHOWN; i++)
    {
        s32 yy = 53 + i * 11 + (i > 0), n = sUi->snagTop + i;
        bool8 here = n < sUi->snagCount, on = here && n == sUi->snag;
        u16 ink;
        for (k = 0; k < 3; k++)
            if (on)
            {
                Box(sCols[k][0], yy, sCols[k][1] - 1, 12, O2);
                Box(sCols[k][0] + 1, yy + 1, sCols[k][1] - 3, 10, O0);
            }
            else if (i && (n != sUi->snag + 1 || sUi->snagCount == 0))
                Box(sCols[k][0], yy, sCols[k][1] - 1, 1, G2);
        if (!here || !SnagOf(sUi->snags[n], &s))
            continue;
        if (s.snagged)
            Art(21, yy + 1, s.purified ? sBall : sDarkBall, FALSE, FALSE);
        ink = sPda.fresh[sUi->snags[n] / 8] >> (sUi->snags[n] % 8) & 1 ? YELLOW : s.level ? INK : C(96, 152, 112);
        Text(40, yy - 2, SnagName(&s), Fit(SnagName(&s), F_S, 58), ink, INKS, LEFT);
        Text(106, yy - 2, SnagTrainer(&s), Fit(SnagTrainer(&s), F_S, 108), ink, INKS, LEFT);
        if (on)
            foot = SnagStatus(&s);
    }
    ScrollBar(218, 52, 82, sUi->snagTop, SNAGS_SHOWN, sUi->snagCount);
    if (sUi->snagTop + SNAGS_SHOWN < sUi->snagCount)
        Art(115, 135, sUp, FALSE, TRUE);
    Foot(foot);
}

static void DrawSnagged(void)
{
    static const u8 sMale[] = _("♂"), sFemale[] = _("♀");
    static u8 sPlace[500];
    struct Snag s;
    s32 yy, i;
    if (!SnagOf(sUi->snags[sUi->snag], &s))
        return;
    Wire(FALSE);
    Head(Orre_Text(0x36B4), FALSE, FALSE);
    Frame(12, 30, 216, 106);
    CutBox(16, 34, 74, 68, M0, 4, CUT_ALL);   // (the picture's silver frame)
    CutBox(17, 35, 72, 66, M5, 4, CUT_ALL);
    CutBox(18, 36, 71, 65, M3, 4, CUT_ALL);
    CutBox(19, 37, 68, 62, M0, 3, CUT_ALL);
    CutBox(20, 38, 66, 60, C(16, 40, 48), 3, CUT_ALL);
    for (yy = 39; yy < 97; yy += 3)
        Box(22, yy, 62, 1, C(16, 48, 56));
    if (s.met)
        Picture(MonPicture(s.data->species, s.who ? s.personality : 0, FALSE), 21, 38, 0, 0, 64, 60, 1);
    CutBox(96, 34, 112, 16, M0, 5, CUT_ALL);
    CutBox(97, 35, 110, 14, G2, 5, CUT_ALL);
    CutBox(98, 36, 108, 12, G0, 5, CUT_ALL);
    Say(108, 34, SnagName(&s), F_N);
    if (s.met && s.who)
    {
        u8 g = GetGenderFromSpeciesAndPersonality(s.data->species, s.personality);
        if (g == MON_FEMALE)
            Text(195, 34, sFemale, F_N, REDL, C(96, 24, 24), LEFT);
        else if (g == MON_MALE)
            Text(195, 34, sMale, F_N, BLUE, C(16, 48, 88), LEFT);
    }
    CutBox(211, 35, 13, 13, M0, 3, CUT_ALL);
    if (s.snagged)
        Art(213, 37, s.purified ? sBall : sDarkBall, FALSE, FALSE);
    for (i = 0; i < 2; i++)
    {
        const u8 *t = i ? SnagStatus(&s) : SnagTrainer(&s);
        yy = i ? 77 : 52;
        CutBox(96, yy, 128, 24, M0, 3, CUT_ALL);
        Box(98, yy + 1, 124, 10, G2);
        Box(97, yy + 11, 126, 12, G1);
        Label(102, yy - 1, Orre_Text(i ? 0x156 : 0x154), F_S, LEFT);
        Say(106, yy + 10, t, Fit(t, StringLength(t) > 14 ? F_S : F_N, 114));
    }
    Pane(16, 104, 208, 29);
    SnagPlace(&s, sPlace);
    Lines(26, 104, 194, 28, sPlace, FALSE);
    Foot(SnagStatus(&s));
}

// ------------------------------------------------------------------------------------------------------- Strategy Memo

static u16 SpeciesAt(s32 i)
{
    return i >= 0 && i < sUi->memoCount ? sUi->memo[i] & ~UNKNOWN : SPECIES_NONE;
}

static void DrawMemo(void)
{
    static const u8 sMet[] = _("PKMN MET");
    static const u16 sBars[4] = {G3, G2, G2, G1};
    s32 i, j, k, x = 126, y = 40, w = 102, h = 97;
    u8 num[8];
    Wire(TRUE);
    Head(Orre_Text(0x36B5), FALSE, TRUE);
    if (sUi->memoCount)
        Picture(MonPicture(SpeciesAt(sUi->at), 0, FALSE), 28, 58, 0, 0, 64, 64, 1);
    Label(172, 25, sMet, F_N, CENTER);
    ConvertIntToDecimalStringN(num, sUi->memoCount, STR_CONV_MODE_LEFT_ALIGN, 4);
    Text(222, 25, num, F_N, INK, INKS, RIGHT);
    CutBox(x - 3, y, 14, 14, G2, 4, CUT_ALL);
    CutBox(x + w - 11, y, 14, 14, G2, 4, CUT_ALL);
    CutBox(x, y, w, h, M0, 5, CUT_ALL);
    CutBox(x + 1, y + 1, w - 2, h - 2, G4, 5, CUT_ALL);
    CutBox(x + 2, y + 2, w - 4, h - 4, G2, 5, CUT_ALL);
    for (i = 0; i < 7; i++)
    {
        s32 yy = 46 + i * 12, edge = abs(i - 3);
        u16 species = SpeciesAt((s32)sUi->at - 3 + i);
        if (i == 3)
            continue;
        Box(131, yy, 84, 11, M0);
        Box(132, yy + 1, 82, 9, sBars[edge]);
        if (species)
            Text(142, yy - 2, gSpeciesNames[species], F_S, edge < 3 ? INK : C(144, 200, 152), INKS, LEFT);
    }
    CutBox(114, 80, 104, 15, M0, 5, CUT_A | CUT_C);   // (the one the rings show)
    CutBox(115, 81, 102, 13, G5, 5, CUT_A | CUT_C);
    CutBox(116, 83, 101, 11, G4, 5, CUT_A | CUT_C);
    for (k = 0; k < 3; k++)
        for (j = 0; j < 4; j++)
        {
            Dot(119 + k * 4 + j, 87 - j, G1);
            Dot(119 + k * 4 + j, 88 + j, G1);
        }
    CutBox(134, 82, 80, 11, P0, 4, CUT_ALL);
    if (sUi->memoCount)
        Say(142, 79, gSpeciesNames[SpeciesAt(sUi->at)], Fit(gSpeciesNames[SpeciesAt(sUi->at)], F_N, 70));
    ScrollBar(219, 46, 84, sUi->at, 1, max(sUi->memoCount, 1));
    if (sUi->at > 0)
        Art(170, 40, sUp, FALSE, FALSE);
    if (sUi->at + 1 < sUi->memoCount)
        Art(170, 131, sUp, FALSE, TRUE);
    Foot(Orre_Text(0x36D7));
}

static u8 *Number(u8 *p, u32 n) { return ConvertIntToDecimalStringN(p, n, STR_CONV_MODE_LEFT_ALIGN, 5); }

static void HeightText(u8 *p, u32 dm)   // (as the POKéDEX: pokedex.c PrintMonHeight, PrintMonWeight)
{
    u32 inches = dm * 10000 / 254, feet;
    if (inches % 10 >= 5)
        inches += 10;
    feet = inches / 120;
    inches = (inches - feet * 120) / 10;
    p = Number(p, feet);
    *p++ = CHAR_SGL_QUOTE_RIGHT;
    p = ConvertIntToDecimalStringN(p, inches, STR_CONV_MODE_LEADING_ZEROS, 2);
    *p++ = CHAR_DBL_QUOTE_RIGHT;
    *p = EOS;
}

static void WeightText(u8 *p, u32 hg)
{
    static const u8 sLbs[] = _(" lbs.");
    u32 lbs = hg * 100000 / 4536;
    if (lbs % 10 >= 5)
        lbs += 10;
    p = Number(p, lbs / 100);
    *p++ = CHAR_PERIOD;
    *p++ = CHAR_0 + lbs / 10 % 10;
    StringCopy(p, sLbs);
}

static void DataPanel(s32 h)
{
    s32 j;
    CutBox(116, 28, 118, h, M0, 6, CUT_ALL);
    CutBox(117, 29, 116, h - 2, G4, 6, CUT_ALL);
    CutBox(118, 30, 114, h - 4, G2, 6, CUT_ALL);
    CutBox(121, 32, 108, h - 8, M0, 3, CUT_ALL);
    for (j = 0; j < h - 10; j++)
        Box(122, 33 + j, 106, 1, j < 8 || j > h - 18 ? G1 : j < 18 || j > h - 28 ? G2 : C(0, 72, 16));
}

static void DataDetail(u16 species, bool8 known, const struct PokedexEntry *dex)
{
    static const u8 sAbility[] = _("ABILITY"), sHt[] = _("HT"), sWt[] = _("WT");
    u8 text[40], text2[24];
    s32 y = 68;
    if (known)
    {
        u8 t1 = MP_Gen_SpeciesType(species, 0), t2 = MP_Gen_SpeciesType(species, 1);
        memcpy(text2, dex->categoryName, sizeof(dex->categoryName));
        text2[sizeof(dex->categoryName)] = EOS;
        Orre_SetStrVar(0x31, text2);
        Say(127, 43, Expand(Orre_Text(0x371E)), F_S);
        TypeIcon(127, 58, t1);
        if (t2 != t1)
            TypeIcon(161, 58, t2);
    }
    else
        Say(127, 43, Orre_Text(0x371F), F_S);
    Label(127, y, sAbility, F_S, LEFT);
    Say(170, y, known ? gAbilityNames[gSpeciesInfo[species].abilities[0]] : Orre_Text(0x371C), F_S);
    y += 10;
    if (known && gSpeciesInfo[species].abilities[1] != 0 && gSpeciesInfo[species].abilities[1] != gSpeciesInfo[species].abilities[0])
    {
        // (two Abilities: the second under the first, the height and weight on one line)
        Say(170, y, gAbilityNames[gSpeciesInfo[species].abilities[1]], F_S);
        y += 10;
        u8 *p;
        Label(127, y, sHt, F_S, LEFT);
        HeightText(text, dex->height);
        Say(137, y, text, F_S);
        WeightText(text, dex->weight);
        for (p = text; *p != CHAR_SPACE; p++)
            ;
        StringCopy(p, p + 1);   // (no gap before "lbs.": SNORLAX's fits)
        Text(227, y, text, F_S, INK, INKS, RIGHT);
        Text(227 - Width(text, F_S) - 2, y, sWt, F_S, LABEL, LABELS, RIGHT);
        return;
    }
    Label(127, y, sHt, F_S, LEFT);
    if (known)
        HeightText(text, dex->height);
    Say(170, y, known ? text : Orre_Text(0x371B), F_S);
    Label(127, y + 10, sWt, F_S, LEFT);
    if (known)
        WeightText(text, dex->weight);
    Say(170, y + 10, known ? text : Orre_Text(0x371A), F_S);
}

static void DrawData(void)
{
    static const u8 sNo[] = _("No"), sOk[] = _("OK"), sCry[] = _("CRY");
    u16 species = SpeciesAt(sUi->at);
    bool8 known = !(sUi->memo[sUi->at] & UNKNOWN), view = sUi->pad == PAD_VIEW;
    u32 dexNum = SpeciesToNationalPokedexNum(species);
    const struct PokedexEntry *dex = MP_DexEntry(dexNum);
    u8 num[8];
    s32 i;
    Wire(TRUE);
    Head(Orre_Text(0x36B5), FALSE, FALSE);
    if (view && sUi->zoomed)
        Picture(MonPicture(species, 0, sUi->turned), -4, 30, 0, 0, 64, 64, 2);
    else
        Picture(MonPicture(species, 0, view && sUi->turned), 28, 58, 0, 0, 64, 64, 1);
    DataPanel(view ? 60 : 77);
    Say(127, 31, gSpeciesNames[species], F_N);
    ConvertIntToDecimalStringN(StringCopy(num, sNo), dexNum, STR_CONV_MODE_LEADING_ZEROS, dexNum > 999 ? 4 : 3);
    Text(222, 31, num, F_S, INK, INKS, RIGHT);
    if (sUi->pad == PAD_DETAIL)
        DataDetail(species, known, dex);
    else if (view)
    {
        ButtonA(128, 51);
        Say(141, 47, Orre_Text(0x36E4), F_N);
        CutBox(125, 69, 14, 7, M0, 2, CUT_ALL);   // (SELECT)
        CutBox(126, 70, 12, 5, M4, 2, CUT_ALL);
        Box(129, 72, 6, 1, M1);
        Say(141, 63, Orre_Text(0x36E3), F_N);
    }
    else
    {
        s32 y = 47, h = 51;
        if (known)
        {
            // (the POKéDEX's size page four fifths as large, its figures nearer each other)
            Shape(HeroPicture(), 149, 72 + (s16)dex->trainerOffset * 4 / 5, dex->trainerScale * 5 / 4, G5, 122, y, 106, h);
            Shape(MonPicture(species, 0, FALSE), 201, 72 + (s16)dex->pokemonOffset * 4 / 5, dex->pokemonScale * 5 / 4, O2, 122, y, 106, h);
        }
        else
            Text(175, 64, Orre_Text(0x371C), F_N, INK, INKS, CENTER);
    }
    // the little beige pad with its orange screen
    CutBox(128, 106, 96, 52, M0, 5, CUT_ALL);
    CutBox(129, 107, 94, 50, BEIGEL, 5, CUT_ALL);
    CutBox(130, 108, 93, 49, BEIGED, 5, CUT_ALL);
    CutBox(130, 108, 91, 47, BEIGE, 5, CUT_ALL);
    CutBox(135, 110, 82, 36, M0, 3, CUT_ALL);
    CutBox(136, 111, 80, 34, O1, 3, CUT_ALL);
    for (i = 0; i < PADS; i++)
    {
        s32 yy = 112 + i * 11;
        bool8 on = i == sUi->pad;
        Box(138, yy, 76, 10, on ? O3 : O2);
        Text(152, yy - 3, Orre_Text(0x3717 + i), F_N, O0, on ? C(248, 184, 104) : O3, LEFT);
        if (on)
            Pointer(143, yy + 2, 4, RED);
    }
    ButtonA(140, 147);
    Text(152, 144, view ? sOk : sCry, F_S, C(56, 48, 24), BEIGEL, LEFT);
}

// ---- Search

static u32 OptionCount(u8 row)
{
    switch (row)
    {
    case S_NAME:  return 10;
    case S_COLOR: return 11;
    case S_TYPE:  return MP_Gen_SpeciesType(SPECIES_CLEFAIRY, 0) == TYPE_NORMAL ? 18 : 19;   // (no FAIRY before Gen 6)
    case S_ORDER: return 6;
    }
    return 0;
}

static u8 TypeOf(u32 option)   // (1 on: the types without the ??? one)
{
    u8 t = option - 1;
    return t >= TYPE_MYSTERY ? t + 1 : t;
}

static const u8 *Option(u8 row, u32 i)
{
    if (row == S_ORDER)
        return Orre_Text(0x3701 + i);
    if (i == 0)
        return Orre_Text(0x3713);
    if (row == S_NAME)
        return Orre_Text(0x36EF + i - 1);
    if (row == S_COLOR)   // (red to gray, white, pink: the game's own order of body colours)
        return Orre_Text(i <= 8 ? 0x36F8 + i - 1 : i == 9 ? 0x3716 : 0x3700);
    return gTypeNames[TypeOf(i)];
}

static bool8 Matches(u16 entry)
{
    u16 species = entry & ~UNKNOWN;
    if (sUi->search[S_NAME])
    {
        s32 c = gSpeciesNames[species][0], first = CHAR_A + (sUi->search[S_NAME] - 1) * 3;
        if (c < first || c > min(first + 2, CHAR_Z))
            return FALSE;
    }
    if (sUi->search[S_COLOR] && gSpeciesInfo[species].bodyColor != sUi->search[S_COLOR] - 1)
        return FALSE;
    if (sUi->search[S_TYPE])
    {
        u8 t = TypeOf(sUi->search[S_TYPE]);
        if ((entry & UNKNOWN) || (MP_Gen_SpeciesType(species, 0) != t && MP_Gen_SpeciesType(species, 1) != t))
            return FALSE;
    }
    return TRUE;
}

static s32 Order(u16 a, u16 b)   // (> 0: B goes first)
{
    u8 by = sUi->search[S_ORDER];
    u32 na, nb;
    a &= ~UNKNOWN, b &= ~UNKNOWN;
    if (by == 0)
        return 0;
    if (by == 1)
        return Compare(gSpeciesNames[a], gSpeciesNames[b]);
    na = GetPokedexHeightWeight(SpeciesToNationalPokedexNum(a), by < 4 ? 1 : 0);
    nb = GetPokedexHeightWeight(SpeciesToNationalPokedexNum(b), by < 4 ? 1 : 0);
    return by == 2 || by == 4 ? (s32)nb - (s32)na : (s32)na - (s32)nb;
}

static bool8 Search(void)   // FALSE: none
{
    u32 i, j, n = 0;
    for (i = 0; i < sPda.memoCount; i++)
        n += Matches(sPda.memo[i]);
    if (n == 0)
        return FALSE;
    for (i = 0, n = 0; i < sPda.memoCount; i++)
    {
        u16 e = sPda.memo[i];
        if (!Matches(e))
            continue;
        for (j = n; j > 0 && Order(sUi->memo[j - 1], e) > 0; j--)
            sUi->memo[j] = sUi->memo[j - 1];
        sUi->memo[j] = e;
        n++;
    }
    sUi->memoCount = n;
    sUi->at = 0;
    return TRUE;
}

static void ShowOption(void)   // (the list so far down that the one chosen shows)
{
    u8 row = sUi->searchRow, at = row < S_OK ? sUi->search[row] : 0;
    u32 n = OptionCount(row);
    sUi->optionTop = n > OPTIONS_SHOWN ? min(at > OPTIONS_SHOWN / 2 ? at - OPTIONS_SHOWN / 2 : 0, n - OPTIONS_SHOWN) : 0;
}

static void DrawSearch(void)
{
    static const u16 sHelp[S_ROWS] = {0x3707, 0x3708, 0x3709, 0x370A, 0x3711};
    static const u8 sTitle[] = _("Search");
    s32 i;
    u8 row = sUi->searchRow;
    u32 n = OptionCount(row), help = sHelp[row];
    Wire(FALSE);
    Head(sTitle, FALSE, FALSE);
    CutBox(8, 30, 130, 82, M0, 5, CUT_ALL);
    CutBox(9, 31, 128, 80, G4, 5, CUT_ALL);
    CutBox(10, 32, 126, 78, G2, 5, CUT_ALL);
    CutBox(13, 34, 120, 74, G1, 3, CUT_ALL);
    for (i = 0; i < S_ROWS; i++)
    {
        s32 yy = 37 + i * 14;
        bool8 on = i == row;
        CutBox(16, yy, 42, 12, M0, 2, CUT_D);
        CutBox(17, yy + 1, 40, 10, on ? O3 : O1, 2, CUT_D);
        Text(37, yy - 2, Orre_Text(0x36E9 + i), F_N, WHITE, O0, CENTER);
        if (i < S_OK)
        {
            bool8 set = sUi->search[i] || i == S_ORDER;
            Pointer(62, yy + 2, 4, on ? O3 : O1);
            Text(72, yy - 2, Option(i, sUi->search[i]), F_N, set ? INK : C(112, 168, 128), INKS, LEFT);
        }
    }
    Glass(8, 117, 130, 36, 4);
    if (sUi->searchMsg)
        help = sUi->searchMsg;
    else if (row == S_ORDER && sUi->picking)
        help = 0x370B + sUi->search[S_ORDER];
    Lines(20, 121, 112, 29, Orre_Text(help), TRUE);
    Glass(144, 30, 88, 123, 5);
    for (i = 0; i < OPTIONS_SHOWN && sUi->optionTop + i < n; i++)
    {
        s32 yy = 37 + i * 13;
        if (sUi->optionTop + i == sUi->search[row])
        {
            Box(149, yy + 1, 78, 13, sUi->picking ? O2 : G4);
            Box(150, yy + 2, 76, 11, sUi->picking ? O0 : G2);
            Pointer(154, yy + 4, 4, sUi->picking ? O3 : G5);
        }
        Say(164, yy, Option(row, sUi->optionTop + i), F_N);
    }
    if (sUi->optionTop > 0)
        Art(184, 27, sUp, FALSE, FALSE);
    if (sUi->optionTop + OPTIONS_SHOWN < n)
        Art(184, 151, sUp, FALSE, TRUE);
}

// --------------------------------------------------------------------------------------------------------- the buttons

static void Draw(void)
{
    switch (sUi->page)
    {
    case P_MAIN:    DrawMain(); break;
    case P_MAILS:   DrawMails(); break;
    case P_SORT:
    case P_TONE:    DrawPopup(); break;
    case P_MAIL:    DrawMail(FALSE); break;
    case P_PHOTO:   DrawMail(TRUE); break;
    case P_SNAG:    DrawSnags(); break;
    case P_SNAGGED: DrawSnagged(); break;
    case P_MEMO:    DrawMemo(); break;
    case P_SEARCH:  DrawSearch(); break;
    case P_DATA:    DrawData(); break;
    }
}

static void Go(u8 page)
{
    PlaySE(SE_SELECT);
    sUi->page = page;
}

// AT moved by the pad in a list of N: up / down one (round its ends at a fresh press), left / right a PAGE; TRUE: moved
static bool8 Move(u16 *at, u32 n, u32 page)
{
    s32 was = *at, to = was;
    if (n == 0)
        return FALSE;
    if (JOY_REPEAT(DPAD_UP))
        to = was > 0 ? was - 1 : JOY_NEW(DPAD_UP) ? (s32)n - 1 : 0;
    else if (JOY_REPEAT(DPAD_DOWN))
        to = was + 1 < (s32)n ? was + 1 : JOY_NEW(DPAD_DOWN) ? 0 : was;
    else if (page && JOY_REPEAT(DPAD_LEFT))
        to = max(was - (s32)page, 0);
    else if (page && JOY_REPEAT(DPAD_RIGHT))
        to = min(was + (s32)page, (s32)n - 1);
    if (to == was)
        return FALSE;
    *at = to;
    PlaySE(SE_SELECT);
    return TRUE;
}

static bool8 Move8(u8 *at, u32 n)
{
    u16 v = *at;
    bool8 moved = Move(&v, n, 0);
    *at = v;
    return moved;
}

static void MemoAll(void)
{
    memcpy(sUi->memo, sPda.memo, sizeof(sPda.memo[0]) * sPda.memoCount);
    sUi->memoCount = sPda.memoCount;
    sUi->at = 0;
}

static void Ring10(u8 tone)   // (Alert Tone's list plays each)
{
    if (sUi->ringing)
        OrreSound_Stop(sUi->ringing, 0);
    sUi->ringing = tone < ARRAY_COUNT(sTones) ? sTones[tone] : 0;
    if (sUi->ringing)
        OrreSound_Play(sUi->ringing, 127, FALSE);
}

static void EndRing(void)
{
    Ring10(0xFF);
    if (sUi->wind != 0)
        OrreSound_Play(sUi->wind, sUi->windVolume, FALSE);   // (the room's wind, which a tone took the place of)
    sUi->wind = 0;
}

static bool8 Leave(void)
{
    PlaySE(SE_SELECT);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sUi->state = 2;
    return TRUE;
}

static void InputMails(void)
{
    u16 at = sUi->mail;
    if (JOY_NEW(B_BUTTON))
    {
        Go(P_MAIN);
        return;
    }
    if (sUi->mailFocus == 0)
    {
        if (JOY_NEW(A_BUTTON) && sUi->mailCount)
        {
            OpenMail();
            Go(P_MAIL);
        }
        else if (sUi->mailCount == 0 || (JOY_NEW(DPAD_DOWN) && at + 1 == sUi->mailCount) || (JOY_NEW(DPAD_UP) && at == 0))
        {
            sUi->mailFocus = 1;
            if (sUi->mailCount)
                PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))   // (a page: the same row of it)
        {
            s32 pages = (sUi->mailCount + MAILS_SHOWN - 1) / MAILS_SHOWN;
            s32 page = at / MAILS_SHOWN + (JOY_REPEAT(DPAD_LEFT) ? pages - 1 : 1);
            if (pages > 1)
            {
                sUi->mail = min(page % pages * MAILS_SHOWN + at % MAILS_SHOWN, sUi->mailCount - 1);
                PlaySE(SE_SELECT);
            }
        }
        else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
        {
            s32 to = at + (JOY_REPEAT(DPAD_UP) ? -1 : 1);
            if (to >= 0 && to < sUi->mailCount)
            {
                sUi->mail = to;
                PlaySE(SE_SELECT);
            }
        }
        return;
    }
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        sUi->mailFocus ^= 3;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(DPAD_UP | DPAD_DOWN) && sUi->mailCount)
    {
        sUi->mail = JOY_NEW(DPAD_UP) ? sUi->mailCount - 1 : 0;
        sUi->mailFocus = 0;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        sUi->popup = sUi->mailFocus == 1 ? sPda.sort : sPda.tone;
        if (sUi->mailFocus == 2)
            sUi->wind = OrreSound_Ambient(&sUi->windVolume);
        Go(sUi->mailFocus == 1 ? P_SORT : P_TONE);
        if (sUi->page == P_TONE)
            Ring10(sUi->popup);
    }
}

static void InputPopup(void)
{
    bool8 tone = sUi->page == P_TONE;
    if (Move8(&sUi->popup, PopupCount()))
    {
        if (tone)
            Ring10(sUi->popup);
    }
    else if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        if (JOY_NEW(A_BUTTON) && sUi->popup != PopupCount() - 1)
        {
            if (tone)
                sPda.tone = sUi->popup;
            else
            {
                sPda.sort = sUi->popup;
                SortMails();
                sUi->mail = 0;
            }
        }
        if (tone)
            EndRing();
        Go(P_MAILS);
    }
}

static void InputMail(void)
{
    u16 at = sUi->mail;
    if (JOY_NEW(A_BUTTON) && sUi->line + READ_LINES < sUi->lineCount)
    {
        sUi->line = min(sUi->line + READ_LINES - 1, sUi->lineCount - READ_LINES);
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(A_BUTTON) && sUi->hasPhoto)
        Go(P_PHOTO);
    else if (JOY_NEW(A_BUTTON) && sUi->line)
    {
        sUi->line = 0;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(B_BUTTON))
        Go(P_MAILS);
    else if (Move(&at, sUi->mailCount, 0))
    {
        sUi->mail = at;
        OpenMail();
    }
}

static void InputSearch(void)
{
    u8 row = sUi->searchRow;
    if (sUi->searchMsg)
    {
        if (!JOY_NEW(A_BUTTON | B_BUTTON))
            return;
        if (sUi->searchMsg == 0x3714)
            Go(P_MEMO);
        else
            PlaySE(SE_SELECT);
        sUi->searchMsg = 0;
        return;
    }
    if (sUi->picking)
    {
        if (Move8(&sUi->search[row], OptionCount(row)))
        {
            if (sUi->search[row] < sUi->optionTop)
                sUi->optionTop = sUi->search[row];
            if (sUi->search[row] >= sUi->optionTop + OPTIONS_SHOWN)
                sUi->optionTop = sUi->search[row] - OPTIONS_SHOWN + 1;
        }
        else if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_LEFT))
        {
            sUi->picking = FALSE;
            PlaySE(SE_SELECT);
        }
        return;
    }
    if (Move8(&sUi->searchRow, S_ROWS))
        ShowOption();
    else if (JOY_NEW(A_BUTTON | DPAD_RIGHT) && row != S_OK)
    {
        sUi->picking = TRUE;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        bool8 found = Search();
        PlaySE(found ? SE_SUCCESS : SE_FAILURE);
        sUi->searchMsg = found ? 0x3714 : 0x3712;
    }
    else if (JOY_NEW(B_BUTTON))
        Go(P_MEMO);
}

static void InputData(void)
{
    if (Move8(&sUi->pad, PADS))
        return;
    if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT) && sUi->memoCount > 1)
    {
        sUi->at = (sUi->at + (JOY_REPEAT(DPAD_LEFT) ? sUi->memoCount - 1 : 1)) % sUi->memoCount;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(A_BUTTON) && sUi->pad == PAD_VIEW)
    {
        sUi->turned ^= TRUE;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(A_BUTTON))
        PlayCry_Normal(SpeciesAt(sUi->at), 0);
    else if (JOY_NEW(SELECT_BUTTON) && sUi->pad == PAD_VIEW)
    {
        sUi->zoomed ^= TRUE;
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(B_BUTTON))
        Go(P_MEMO);
}

static void Input(void)
{
    u16 at;
    switch (sUi->page)
    {
    case P_MAIN:
        if (Move8(&sUi->row, sUi->rowCount))
            break;
        if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && sUi->rows[sUi->row] == M_CANCEL))
            Leave();
        else if (JOY_NEW(A_BUTTON))
            switch (sUi->rows[sUi->row])
            {
            case M_SNAG:
                ListSnags();
                Go(P_SNAG);
                break;
            case M_MEMO:
                MemoAll();
                memset(sUi->search, 0, sizeof(sUi->search));
                Go(P_MEMO);
                break;
            case M_MAIL:
                SortMails();
                sUi->mail = sUi->mailFocus = 0;
                Go(P_MAILS);
                break;
            }
        break;
    case P_MAILS: InputMails(); break;
    case P_SORT:
    case P_TONE:  InputPopup(); break;
    case P_MAIL:  InputMail(); break;
    case P_PHOTO:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            Go(P_MAIL);
        break;
    case P_SNAG:
    case P_SNAGGED:
        at = sUi->snag;
        if (Move(&at, sUi->snagCount, sUi->page == P_SNAG ? SNAGS_SHOWN : 0))
        {
            sUi->snag = at;
            if (at < sUi->snagTop)
                sUi->snagTop = at;
            if (at >= sUi->snagTop + SNAGS_SHOWN)
                sUi->snagTop = at - SNAGS_SHOWN + 1;
        }
        else if (JOY_NEW(A_BUTTON) && sUi->page == P_SNAG && sUi->snagCount)
            Go(P_SNAGGED);
        else if (JOY_NEW(B_BUTTON))
            Go(sUi->page == P_SNAG ? P_MAIN : P_SNAG);
        if (sUi->page == P_SNAGGED && sUi->snagCount)   // (read now)
            sPda.fresh[sUi->snags[sUi->snag] / 8] &= ~(1 << (sUi->snags[sUi->snag] % 8));
        break;
    case P_MEMO:
        if (Move(&sUi->at, sUi->memoCount, 7))
            break;
        if (JOY_NEW(A_BUTTON) && sUi->memoCount)
        {
            sUi->pad = PAD_DETAIL;
            sUi->turned = sUi->zoomed = FALSE;
            Go(P_DATA);
        }
        else if (JOY_NEW(SELECT_BUTTON) && sPda.memoCount)
        {
            sUi->searchRow = 0;
            sUi->picking = FALSE;
            ShowOption();
            Go(P_SEARCH);
        }
        else if (JOY_NEW(B_BUTTON))
            Go(P_MAIN);
        break;
    case P_SEARCH: InputSearch(); break;
    case P_DATA:   InputData(); break;
    }
}

// ----------------------------------------------------------------------------------------------------- the GBA's side

#define SIG_A 0x1235   // (the palette's signature: another screen's palette turns the picture off)
#define SIG_B 0x0422
static const u16 sPal[16] = {0x7FFF, 0x0000, SIG_A, SIG_B};

static const struct BgTemplate sBgs[] = {
    {.bg = 3, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0},
};

static u16 Shade(u16 c, s32 white, s32 black)
{
    s32 wr = (white & 31), wg = (white >> 5 & 31), wb = (white >> 10 & 31);
    s32 br = (black & 31), bg = (black >> 5 & 31), bb = (black >> 10 & 31);
    return 0x8000 | ((c & 31) * (wr - br) / 31 + br) | ((c >> 5 & 31) * (wg - bg) / 31 + bg) << 5
         | ((c >> 10 & 31) * (wb - bb) / 31 + bb) << 10;
}

static void Line(int line, u16 *layer, s32 x0, s32 y0, s32 dx, s32 dy)
{
    const u16 *pal = (const u16 *)PLTT + BG_PLTT_ID(0);
    s32 x;
    if (sUi == NULL || line < 0 || line >= H || gPlttBufferUnfaded[2] != SIG_A || gPlttBufferUnfaded[3] != SIG_B)
        return;
    for (x = 0; x < W; x++)
        layer[x] = Shade(sUi->buf[line * W + x], pal[0], pal[1]);
}

static void VBlankCB_Pda(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Pda(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    DoScheduledBgTilemapCopiesToVram();
}

static void Task_Pda(u8 taskId)
{
    MainCallback back;
    sUi->frame++;
    if (sUi->state == 0 && !gPaletteFade.active)
        sUi->state = 1;
    else if (sUi->state == 1)
        Input();
    else if (sUi->state == 2 && !gPaletteFade.active)
    {
        DestroyTask(taskId);
        back = sUi->back;
        gMpBgPictureLine = NULL;
        gMpBgPictureBg = -1;
        FreeAllWindowBuffers();
        Free(sUi);
        sUi = NULL;
        SetMainCallback2(back);
        return;
    }
    Draw();
}

void Orre_Pda_Open(MainCallback back)
{
    u32 i;
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgs, ARRAY_COUNT(sBgs));
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    DeactivateAllTextPrinters();
    LoadPalette(sPal, BG_PLTT_ID(0), sizeof(sPal));
    SetBgTilemapBuffer(3, AllocZeroed(BG_SCREEN_SIZE));
    CopyBgTilemapBufferToVram(3);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    sUi = AllocZeroed(sizeof(*sUi));
    sUi->back = back;
    Seed();
    for (i = 0; i < gPlayerPartyCount; i++)   // (those along: met too)
        MemoAdd(GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG), FALSE);
    sUi->rows[sUi->rowCount++] = M_SNAG;
    if (Orre_Flag(FLAG_MEMO))
        sUi->rows[sUi->rowCount++] = M_MEMO;
    sUi->rows[sUi->rowCount++] = M_MAIL;
    sUi->rows[sUi->rowCount++] = M_CANCEL;
    Draw();
    gMpBgPictureBg = 3;
    gMpBgPictureLine = Line;
    ShowBg(3);
    CreateTask(Task_Pda, 80);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_Pda);
    SetMainCallback2(CB2_Pda);
}

void CB2_Orre_Pda(void)
{
    Orre_Pda_Open(CB2_ReturnToFieldWithOpenMenu);
}
