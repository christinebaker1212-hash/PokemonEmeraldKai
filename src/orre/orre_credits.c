// Moemon Kai: ORRE's staff roll. Colosseum's room 927, where its last scene goes (D4_casino_colo: floorLink(927)), is a
// movie (movie/staffroll.thp, src/game/movie.c staffrollStart) of white words on black: eight cards wiped in from the
// left, the staff scrolling up with a POKeMON fading in and out beside them, five more cards, under song 0x4C9. Drawn
// here with the game's own font and sprites, its words, its order of POKeMON and its times (in seconds of the movie)
// as they are there. Then what the movie's end does: the story's "over" flag (0x478, which every town's scenes ask),
// RUI beside the player, and back to the OUTSKIRT STAND's diner (room 2, entry 1), where the save is asked for (orre_vm.c
// Orre_VmEnded). START skips it, as the other regions' credits.
#include "global.h"
#include "main.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "util.h"
#include "window.h"
#include "field_screen_effect.h"
#include "constants/pokedex.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "orre.h"
#include "orre_sound.h"

void MPNet_Log(const char *fmt, ...);
bool8 MP_Credits_SkipAsked(void);   // credits.c (START, then START again)
void MP_Credits_SkipReset(void);

#define ROLL_SONG 0x4C9
#define ROLL_PITCH 16        // a line's height: the window goes round 256 rows, so it divides them
#define ROLL_CARDS_END (28 * 60)
#define ROLL_LAST (174 * 60)

struct Card
{
    u16 from, to;            // (frames)
    const u8 *title, *names[5];
};

#define SEC(s) ((u16)((s) * 60))
static const u8 sName_Colosseum[] = _("POKéMON COLOSSEUM");
static const struct Card sCards[] =
{
    {SEC(1),     SEC(5.6),   sName_Colosseum, {NULL}},
    {SEC(6),     SEC(8),     (const u8[])_("Directed by"), {(const u8[])_("Manabu Yamana")}},
    {SEC(8.4),   SEC(11.6),  (const u8[])_("Production Concept by"), {(const u8[])_("Akihiko Miura")}},
    {SEC(12),    SEC(14.4),  (const u8[])_("Characters Designed by"), {(const u8[])_("Hiromoto-SIN-ichi")}},
    {SEC(14.8),  SEC(17.4),  (const u8[])_("Scenario Written by"), {(const u8[])_("Kazunori Orio")}},
    {SEC(17.8),  SEC(20),    (const u8[])_("Music Director"), {(const u8[])_("Tsukasa Tawada")}},
    {SEC(20.4),  SEC(23.4),  (const u8[])_("Production Design"), {(const u8[])_("Takanori Wada")}},
    {SEC(23.8),  SEC(26.6),  (const u8[])_("Programming Director"), {(const u8[])_("Masayuki Kawamoto")}},
    // (after the scroll)
    {SEC(156.6), SEC(160.4), (const u8[])_("Producers"), {(const u8[])_("Gakuji Nomoto"), (const u8[])_("Hiroyuki Jinnai"),
                              (const u8[])_("Hiroaki Tsuru"), (const u8[])_("Kenji Miki"), (const u8[])_("Shigeru Miyamoto")}},
    {SEC(160.8), SEC(164),   (const u8[])_("Executive Producer"), {(const u8[])_("Satoru Iwata")}},
    {SEC(164.4), SEC(167.4), (const u8[])_("Executive Producer"), {(const u8[])_("Tsunekaz Ishihara")}},
    {SEC(168),   SEC(173.4), sName_Colosseum, {(const u8[])_("Developed by"), (const u8[])_("Genius Sonority Inc.")}},
};
#define CARDS_BEFORE 8

// The scroll: a title is written "=..."; an empty line is a gap
#define GAP NULL
static const u8 *const sRoll[] =
{
    (const u8[])_("=System Programming"), (const u8[])_("Hajime Kitamura"), (const u8[])_("Michael Tedder"), GAP,
    (const u8[])_("=Application Programming"), (const u8[])_("Akihiro Yoshida"), (const u8[])_("Masaaki Kobayashi"), (const u8[])_("Masakatsu Watanabe"), (const u8[])_("Miki Obata"),
        (const u8[])_("Nayuta Taga"), (const u8[])_("Yoshihiro Hatta"), (const u8[])_("Hisato Matsumoto"), GAP,
    (const u8[])_("=Battle Unit Programming"), (const u8[])_("Makoto Hirashima"), (const u8[])_("Dimitrios Chamouratidis"), GAP,
    (const u8[])_("=Battle Unit Programming Assistants"), (const u8[])_("Mariko Akagi"), (const u8[])_("Tomohiro Ogawa"), GAP,
    (const u8[])_("=Development Support Programming"), (const u8[])_("Manabu Nakamura"), (const u8[])_("Takayuki Soga"), GAP,
    (const u8[])_("=Connectivity Programming"), (const u8[])_("Satoshi Mitsuhara"), (const u8[])_("Yosuke Suma"), (const u8[])_("Yuki Matsui"), GAP,
    (const u8[])_("=Game Design"), (const u8[])_("Kazunori Orio"), (const u8[])_("Gakuji Nomoto"), (const u8[])_("Akihiko Miura"), (const u8[])_("Sayaka Yamazaki"), (const u8[])_("Ryota Aomi"),
        (const u8[])_("Chiharu Sugaya"), GAP,
    (const u8[])_("=Game Design Assistant"), (const u8[])_("Kouji Ohno"), GAP,
    (const u8[])_("=Scenario Writing Assistants"), (const u8[])_("Tetsuya Kawasaki"), (const u8[])_("Naomi Fukuoka"), GAP,
    (const u8[])_("=Art Director"), (const u8[])_("Hiromoto-SIN-ichi"), GAP,
    (const u8[])_("=Character Modeling"), (const u8[])_("Chika Hotani"), GAP,
    (const u8[])_("=Character Motion Design"), (const u8[])_("Takeshi Komada"), GAP,
    (const u8[])_("=Special Effects Art"), (const u8[])_("Hiroyuki Ikeda"), (const u8[])_("Jamie Turner"), (const u8[])_("Akira Fukumoto"), GAP,
    (const u8[])_("=Special Effects Manager"), (const u8[])_("Maiko Suzuki"), GAP,
    (const u8[])_("=3-D CG Art"), (const u8[])_("Masao Horiguchi"), (const u8[])_("Kenji Kawashima"), (const u8[])_("Motokazu Sakai"), (const u8[])_("Jyu Ikeda"), (const u8[])_("Akira Fukumoto"),
        (const u8[])_("Takuma Arakawa"), GAP,
    (const u8[])_("=Additional 3-D CG by"), (const u8[])_("Koji Eto"), (const u8[])_("Miki Naruse"), (const u8[])_("Eiji Senke"), (const u8[])_("Taichi Higashino"), (const u8[])_("Takahiro Tsushima"), GAP,
    (const u8[])_("=3-D CG Art Assistants"), (const u8[])_("Tetsuya Emoto"), (const u8[])_("Jyunichi Fukayama"), (const u8[])_("Takao Fukuhara"), GAP,
    (const u8[])_("=Camera Animation"), (const u8[])_("Jamie Turner"), GAP,
    (const u8[])_("=2-D CG Art"), (const u8[])_("Maki Wada"), (const u8[])_("Ryosuke Takeuchi"), (const u8[])_("Takahiro Okada"), (const u8[])_("Takeshi Okamoto"), (const u8[])_("Muneo Kojima"),
        (const u8[])_("Tomonori Ishiguro"), (const u8[])_("Toshihiro Umekita"), GAP,
    (const u8[])_("=2-D CG Art Assistant"), (const u8[])_("Tadashi Miyazawa"), GAP,
    (const u8[])_("=POKéMON 3-D Modeling Director"), (const u8[])_("Kei Hoshiba"), GAP,
    (const u8[])_("=Lead POKéMON 3-D Modeling"), (const u8[])_("Kazuo Yazawa"), GAP,
    (const u8[])_("=POKéMON 3-D Modeling"), (const u8[])_("Takeshi Iizuka"), (const u8[])_("Ken Ikuji"), (const u8[])_("Atsuko Ujiie"), (const u8[])_("Satomi Kokubo"), (const u8[])_("Keita Komatsu"),
        (const u8[])_("Hiromichi Sugiyama"), (const u8[])_("Jungo Suzuki"), (const u8[])_("Katsura Tabata"), (const u8[])_("Shinichi Yoshikawa"), (const u8[])_("Kiyoshi Utsunomiya"),
        (const u8[])_("Misaki Nakaoka"), (const u8[])_("Yosuke Yamashita"), (const u8[])_("Masahiro Abeki"), (const u8[])_("Yuji Kawarada"), (const u8[])_("Yuichi Sawayama"),
        (const u8[])_("Nachi Sugiyama"), (const u8[])_("Yoshiyuki Tagawa"), (const u8[])_("Mikio Menjo"), (const u8[])_("Masaya Akiyama"), (const u8[])_("Kumiko Oka"),
        (const u8[])_("Toshiyuki Honda"), (const u8[])_("Kiyotaka Hirata"), GAP,
    (const u8[])_("=POKéMON 3-D Modeling Manager"), (const u8[])_("Yasunori Yanagisawa"), GAP,
    (const u8[])_("=Artwork Crew"), (const u8[])_("Hideyuki Nakajima"), (const u8[])_("Hidenori Saeki"), (const u8[])_("Chiaki Shinkai"), (const u8[])_("Sakae Kimura"), (const u8[])_("Yosuke Hamada"), GAP,
    (const u8[])_("=Sound Design"), (const u8[])_("Tsukasa Tawada"), GAP,
    (const u8[])_("=Sound Effects"), (const u8[])_("Masataka Saito"), GAP,
    (const u8[])_("=Sound Crew"), (const u8[])_("Tomomi Ozu"), GAP,
    (const u8[])_("=Script Directors"), (const u8[])_("Manabu Nakamura"), (const u8[])_("Motokazu Sakai"), GAP,
    (const u8[])_("=Script Programming"), (const u8[])_("Satoshi Iwai"), (const u8[])_("Teruhito Yamaki"), (const u8[])_("Ryouhei Endou"), (const u8[])_("Tomohiro Yoshikawa"),
        (const u8[])_("Junichi Matsushita"), (const u8[])_("Tomoyuki Honda"), (const u8[])_("Yuki Tsutsui"), (const u8[])_("Yoshikazu Kita"), GAP,
    (const u8[])_("=Script Assistants"), (const u8[])_("Akira Douke"), (const u8[])_("Mitsuna Fukazawa"), (const u8[])_("Yuki Fukushima"), (const u8[])_("Hiroaki Ooshima"),
        (const u8[])_("Toshihiro Sasaki"), GAP,
    (const u8[])_("=Script Manager"), (const u8[])_("Shiori Yokoyama"), GAP,
    (const u8[])_("=Battle Data Design"), (const u8[])_("Yasuhiro Suenaga"), (const u8[])_("Norihide Okamura"), (const u8[])_("Takahiro Onishi"), (const u8[])_("Shunsuke Kohori"),
        (const u8[])_("Masahiro Okuda"), (const u8[])_("Etsuko Fukushima"), (const u8[])_("Osamu Fujita"), (const u8[])_("Rika Sugo"), GAP,
    (const u8[])_("=English Localization"), (const u8[])_("Hiro Nakamura"), (const u8[])_("Seth McMahill"), (const u8[])_("Yoshiaki Iwasawa"), GAP,
    (const u8[])_("=Text Translated by"), (const u8[])_("Nob Ogasawara"), GAP,
    (const u8[])_("=Text Edited by"), (const u8[])_("Teresa Lillygren"), GAP,
    (const u8[])_("=NOA Product Testing"), (const u8[])_("Thomas Hertzog"), (const u8[])_("David Santiago"), (const u8[])_("Mika Kurosawa"), GAP,
    (const u8[])_("=POKéMON Games Designed by"), (const u8[])_("Satoshi Tajiri"), (const u8[])_("Junichi Masuda"), (const u8[])_("Ken Sugimori"), GAP,
    (const u8[])_("=POKéMON Characters Designed by"), (const u8[])_("Motofumi Fujiwara"), (const u8[])_("Hironobu Yoshida"), (const u8[])_("Satoshi Ohta"), (const u8[])_("Asuka Iwashita"),
        (const u8[])_("Aimi Tomita"), (const u8[])_("Takao Unno"), (const u8[])_("Kanako Eo"), (const u8[])_("Atsuko Nishida"), (const u8[])_("Muneo Saito"), (const u8[])_("Rena Yoshikawa"),
        (const u8[])_("Jun Okutani"), GAP,
    (const u8[])_("=POKéMON Advisors"), (const u8[])_("Shigeki Morimoto"), (const u8[])_("Kouji Nishino"), (const u8[])_("Tetsuya Watanabe"), (const u8[])_("Hisashi Sogabe"), GAP,
    (const u8[])_("=POKéMON Supervisors"), (const u8[])_("Kazuyuki Terada"), (const u8[])_("Hiroki Enomoto"), (const u8[])_("Akihito Tamura"), GAP,
    (const u8[])_("=Production Manager"), (const u8[])_("Chihiro Kobayashi"), GAP,
    (const u8[])_("=Production Assistant"), (const u8[])_("Minako Higashi"), GAP,
    (const u8[])_("=Production Coordinators"), (const u8[])_("Tatsuya Hishida"), (const u8[])_("Tsutomu Koganezawa"), (const u8[])_("Yoshihito Ikebata"), (const u8[])_("Retsuji Nomoto"),
        (const u8[])_("Rui Kawaguchi"), GAP,
    (const u8[])_("=Technical Support"), (const u8[])_("Yoshito Yasuda"), GAP,
    (const u8[])_("=Network Administrator"), (const u8[])_("Akira Fukushima"), GAP,
    (const u8[])_("=Very Special Thanks to"), (const u8[])_("Creatures, Inc."), (const u8[])_("Ambrella Co., Ltd."), (const u8[])_("MANGA FORCE"), (const u8[])_("Root, Inc."),
        (const u8[])_("Aboardgraphics"), GAP,
    (const u8[])_("=Special thanks to"), (const u8[])_("Yasuhiro Kawaguchi"), (const u8[])_("Tomoaki Kuroume"), (const u8[])_("Satoshi Furukawa"), (const u8[])_("Shunsaku Kitamura"),
        (const u8[])_("Yasushi Ebisawa"), (const u8[])_("Koji Kondo"), (const u8[])_("Yoji Inagaki"), (const u8[])_("Yasuo Inoue"), (const u8[])_("Kiyomi Itani"), (const u8[])_("Fujiko Nomura"),
        (const u8[])_("Azusa Tajima"), (const u8[])_("Hitoshi Yamagami"), (const u8[])_("Kazuyuki Namikawa"), (const u8[])_("Kenjiro Ito"), (const u8[])_("Susumu Fukunaga"),
        (const u8[])_("Tomotaka Komura"), (const u8[])_("Kunimi Kawamura"), (const u8[])_("Takanao Kondo"), (const u8[])_("Makiko Takada"), (const u8[])_("Hizuki Misono"),
        (const u8[])_("Naoki Kanatsu"), (const u8[])_("Motoyasu Tojima"), (const u8[])_("Kiyohiko Ando"), (const u8[])_("Yoshinobu Mantani"), (const u8[])_("HAL Laboratory, Inc."),
};

// The POKeMON beside them: when each stands there, and which side
static const struct { u16 from, to, dex; bool8 right; } sMons[] =
{
    {SEC(29.5),  SEC(34),    NATIONAL_DEX_SKARMORY,  TRUE},  {SEC(38),    SEC(42),    NATIONAL_DEX_SNEASEL,   FALSE},
    {SEC(41),    SEC(45),    NATIONAL_DEX_SUNFLORA,  TRUE},  {SEC(45.4),  SEC(48.6),  NATIONAL_DEX_TREECKO,   TRUE},
    {SEC(48),    SEC(51.4),  NATIONAL_DEX_MUDKIP,    FALSE}, {SEC(51),    SEC(54),    NATIONAL_DEX_TORCHIC,   TRUE},
    {SEC(54.4),  SEC(58),    NATIONAL_DEX_SWABLU,    TRUE},  {SEC(59),    SEC(63.6),  NATIONAL_DEX_YANMA,     FALSE},
    {SEC(63.4),  SEC(69),    NATIONAL_DEX_SUDOWOODO, TRUE},  {SEC(69),    SEC(75),    NATIONAL_DEX_MINUN,     FALSE},
    {SEC(72.4),  SEC(76.6),  NATIONAL_DEX_PLUSLE,    TRUE},  {SEC(76),    SEC(83.6),  NATIONAL_DEX_SKIPLOOM,  FALSE},
    {SEC(86.6),  SEC(93),    NATIONAL_DEX_ROSELIA,   TRUE},  {SEC(93),    SEC(96.4),  NATIONAL_DEX_CHIMECHO,  FALSE},
    {SEC(96),    SEC(99),    NATIONAL_DEX_PIKACHU,   TRUE},  {SEC(101.6), SEC(111),   NATIONAL_DEX_KIRLIA,    FALSE},
    {SEC(113.6), SEC(119.6), NATIONAL_DEX_CROCONAW,  FALSE}, {SEC(119.6), SEC(123),   NATIONAL_DEX_QUILAVA,   TRUE},
    {SEC(122.6), SEC(128),   NATIONAL_DEX_BAYLEEF,   FALSE}, {SEC(129),   SEC(138),   NATIONAL_DEX_JIRACHI,   TRUE},
    {SEC(143),   SEC(149.6), NATIONAL_DEX_SUICUNE,   FALSE}, {SEC(147.4), SEC(152.6), NATIONAL_DEX_RAIKOU,    TRUE},
    {SEC(152.4), SEC(156),   NATIONAL_DEX_ENTEI,     FALSE}, {SEC(161),   SEC(164),   NATIONAL_DEX_CELEBI,    TRUE},
};

static struct
{
    u32 frame;
    u16 drawn;               // the lines of the scroll drawn so far
    s8 card;                 // the card on screen, -1 none
    bool8 ending;
    struct { u16 sprite; u8 mon; bool8 on; } slot[2];
} sC;

static const struct BgTemplate sBg[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
};
static const struct WindowTemplate sWindows[] =
{
    {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 32, .paletteNum = 0, .baseBlock = 1},
    DUMMY_WIN_TEMPLATE,
};
// (the movie's words: cream, their shadow a dark olive; its titles a shade quieter)
static const u16 sPal[16] = {RGB_BLACK, RGB(31, 31, 27), RGB(9, 9, 5), RGB(25, 25, 19), RGB(7, 7, 4)};

static void VBlankCB_Roll(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void Line(const u8 *s, u16 y)
{
    bool8 title = s[0] == CHAR_EQUALS;
    u8 color[3] = {TEXT_COLOR_TRANSPARENT, title ? 3 : 1, title ? 4 : 2}, font = FONT_SMALL;
    if (title)
        s++;
    if (GetStringWidth(font, s, 0) > 150)
        font = FONT_SMALL_NARROW;
    AddTextPrinterParameterized4(0, font, (DISPLAY_WIDTH - GetStringWidth(font, s, 0)) / 2, y, 0, 0, color, TEXT_SKIP_DRAW, s);
}

static void Clear(void)
{
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    CopyWindowToVram(0, COPYWIN_GFX);
}

// The words' darkness by scanline (BLDY on BG0): the scroll fades out at the picture's top and foot, a card all at once
static void Darkness(bool8 edges, u8 all)
{
    u16 *buf = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    s32 y;
    for (y = 0; y < DISPLAY_HEIGHT; y++)
    {
        s32 d = all;
        if (edges)
            d = y < 40 ? 16 - y * 16 / 40 : y > 104 ? (y - 104) * 16 / 56 : 0;
        buf[y] = d > 16 ? 16 : d;
    }
}

static void Cards(void)
{
    u32 i, k, f = sC.frame;
    for (i = 0; i < ARRAY_COUNT(sCards); i++)
        if (f >= sCards[i].from && f < sCards[i].to)
            break;
    if (i == ARRAY_COUNT(sCards))
    {
        if (sC.card >= 0)
            Clear();
        sC.card = -1;
        return;
    }
    if (sC.card != (s8)i)
    {
        const struct Card *c = &sCards[i];
        u32 y = c->names[2] ? 24 : 56;
        sC.card = i;
        FillWindowPixelBuffer(0, PIXEL_FILL(0));
        Line(c->title, c->names[0] == NULL ? 72 : y);
        for (k = 0; k < ARRAY_COUNT(c->names) && c->names[k]; k++)
            Line(c->names[k], y + 20 + k * 16);
        CopyWindowToVram(0, COPYWIN_GFX);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    }
    // wiped in from the left, faded out
    k = (f - sCards[i].from) * 5;
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, k > DISPLAY_WIDTH ? DISPLAY_WIDTH : k));
    k = sCards[i].to - f;
    Darkness(FALSE, k < 32 ? 16 - k / 2 : 0);
}

static void Scroll(void)
{
    // the whole of it from below the picture to above it, in the movie's time
    const u32 span = sCards[CARDS_BEFORE].from - 20 - ROLL_CARDS_END;
    u32 total = ARRAY_COUNT(sRoll) * ROLL_PITCH + DISPLAY_HEIGHT;
    u32 at = (sC.frame - ROLL_CARDS_END) * total / span;   // (the row of the list, from its top, at the picture's foot)
    while (sC.drawn < ARRAY_COUNT(sRoll) + 6 && sC.drawn * ROLL_PITCH < at + ROLL_PITCH)
    {
        u16 y = (sC.drawn * ROLL_PITCH) % 256;
        FillWindowPixelRect(0, PIXEL_FILL(0), 0, y, DISPLAY_WIDTH, ROLL_PITCH);
        if (sC.drawn < ARRAY_COUNT(sRoll) && sRoll[sC.drawn] != NULL)
            Line(sRoll[sC.drawn], y);
        CopyWindowRectToVram(0, COPYWIN_GFX, 0, y / 8, DISPLAY_WIDTH / 8, ROLL_PITCH / 8);
        sC.drawn++;
    }
    SetGpuReg(REG_OFFSET_BG0VOFS, (at - DISPLAY_HEIGHT) & 0xFF);
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    Darkness(TRUE, 0);
}

static void Mons(void)
{
    u32 i, s, f = sC.frame;
    for (s = 0; s < ARRAY_COUNT(sC.slot); s++)
        if (sC.slot[s].on && f >= sMons[sC.slot[s].mon].to)
        {
            FreeAndDestroyMonPicSprite(sC.slot[s].sprite);
            sC.slot[s].on = FALSE;
        }
    for (i = 0; i < ARRAY_COUNT(sMons); i++)
        if (f == sMons[i].from)
            for (s = 0; s < ARRAY_COUNT(sC.slot); s++)
                if (!sC.slot[s].on)
                {
                    sC.slot[s].sprite = CreateMonSpriteFromNationalDexNumber(sMons[i].dex, sMons[i].right ? 204 : 36, 80, s);
                    if (sC.slot[s].sprite >= MAX_SPRITES)
                        break;
                    gSprites[sC.slot[s].sprite].oam.priority = 1;
                    sC.slot[s].mon = i, sC.slot[s].on = TRUE;
                    break;
                }
    for (s = 0; s < ARRAY_COUNT(sC.slot); s++)
        if (sC.slot[s].on)
        {
            u32 in = f - sMons[sC.slot[s].mon].from, out = sMons[sC.slot[s].mon].to - f, d = in < out ? in : out;
            BlendPalette(OBJ_PLTT_ID(gSprites[sC.slot[s].sprite].oam.paletteNum), 16, d >= 48 ? 0 : 16 - d / 3, RGB_BLACK);
        }
}

// The movie's end: the story is over, RUI is with the player, and the OUTSKIRT STAND
static void CB2_RollOver(void)
{
    UpdatePaletteFade();
    if (gPaletteFade.active)
        return;
    SetVBlankCallback(NULL);
    ScanlineEffect_Stop();
    FreeAllWindowBuffers();
    Free(GetBgTilemapBuffer(0));
    UnsetBgTilemapBuffer(0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    Orre_VmEndingWarp();
}

static void CB2_Roll(void)
{
    if (!sC.ending)
    {
        sC.frame++;
        if (sC.frame >= ROLL_CARDS_END && sC.frame < sCards[CARDS_BEFORE].from - 20)
            Scroll();
        else
            Cards();
        Mons();
        if (sC.frame >= ROLL_LAST || MP_Credits_SkipAsked())
        {
            MPNet_Log("orre: the staff roll ends (%u s)", sC.frame / 60);
            sC.ending = TRUE;
            OrreSound_StopBgm(1000);
            BeginNormalPaletteFade(PALETTES_ALL, 3, 0, 16, RGB_BLACK);
            SetMainCallback2(CB2_RollOver);
        }
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_RollInit(void)
{
    struct ScanlineEffectParams params;
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ScanlineEffect_Stop();
    ScanlineEffect_Clear();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    ResetAllPicSprites();
    memset(&sC, 0, sizeof(sC));
    sC.card = -1;
    MP_Credits_SkipReset();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBg, ARRAY_COUNT(sBg));
    SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
    InitWindows(sWindows);
    DeactivateAllTextPrinters();
    LoadPalette(sPal, BG_PLTT_ID(0), sizeof(sPal));
    FillWindowPixelBuffer(0, PIXEL_FILL(0));
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, DISPLAY_HEIGHT));
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_DARKEN | BLDCNT_TGT1_BG0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
    ShowBg(0);
    memset(gScanlineEffectRegBuffers, 0, sizeof(gScanlineEffectRegBuffers));
    params.dmaDest = &REG_BLDY;
    params.dmaControl = SCANLINE_EFFECT_DMACNT_16BIT;
    params.initState = 1;
    params.unused9 = 0;
    ScanlineEffect_SetParams(params);
    BlendPalettes(PALETTES_ALL, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_Roll);
    OrreSound_StopEffects();
    OrreSound_StopAmbient(0);
    OrreSound_MasterVolume(127, 0);   // (no room's quiet on it)
    OrreSound_Play(ROLL_SONG, 0x7F, TRUE);
    MPNet_Log("orre: the staff roll");
    SetMainCallback2(CB2_Roll);
}

static void Task_StaffRoll(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    DestroyTask(taskId);
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_RollInit);
}

// (special, waitstate) SCREEN_STAFF_ROLL: never comes back to its script (the warp ends it)
void Orre_VmStaffRoll(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_StaffRoll, 10);
}
