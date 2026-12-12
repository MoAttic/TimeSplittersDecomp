/* TimeSplitters (USA) v2.00, hud/hud.c. */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk0[268];
    int unk268;
    int unk272;
    int scoretime;
    int scoreval;
    char msg[63];
    u8 msgend;
    int msgtimer;
} HudParms;

typedef struct {
    int id;
    int unk04[73];
    int unk128;
} HudPlayer;

typedef struct {
    int x0, x1, xc, w, hw;
    int y0, y1, yc, h, hh;
    int sx0, sx1, sxc, sw, shw;
    int sy0, sy1, syc, sh, shh;
    float xscale, yscale;
    int xwide, ywide;
} HudWindow;

typedef struct {
    int unk00[3];
    int h;
} HudFont;

typedef struct {
    int pad0;
    u32 col;
} HudTeamData;

typedef struct {
    u16 w;
    u16 h;
    int pad[9];
} HudTexInfo;

typedef struct {
    int pad0;
    HudTexInfo *texinfos;
} HudTexBuf;

typedef struct {
    int pad0[88];
    void *data;
} HudProp;

typedef struct {
    int pad0[4];
    int team;
} HudBagData;

typedef struct {
    int pad0[121];
    HudProp *bagprop;
} HudPlayerData;

typedef struct {
    int unk0[96];
    HudProp *prop;
} HudPlayerFull;

extern u8 flashalpha;
extern int txbag;
extern HudTeamData teamdata[];
extern HudTexBuf *thistexbuf;
extern unsigned char fontflags;
extern HudFont *curfont;
extern int updateframesi;
extern HudParms hudparms[4];
extern HudPlayer *currentplayer;
extern HudWindow window;
extern float bludangle __attribute__((section(".sbss")));
extern int curgameparms[];
extern char *bagiconfiles[];
extern char bagIconPathFormat[];
char *vafmt(char *fmt, ...);
char *strncpy(char *dst, const char *src, unsigned int n);
void hudRestart(void);
void challengeGetDisplayScore(int *v1, int *v2);
int dlSetDitherMatrix(int mode);
int textSelect(int font);
int textWidth(const char *s);
void textOutline(int x, int y, const char *s, u32 fg, u32 outline);
void drawTitleBox(int num, int x, int y, int w, int h, u32 bg);
void dlFillRectangle(int x1, int y1, int x2, int y2, u32 col);
void dlFillRectangleFloat(int col, float x1, float y1, float x2, float y2);
void dlSelectTextureKick(int tex);
void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, u32 col);
void drawValueBox(int num, int v2, int x, int y, int w, int h, u32 bg, u32 fg, int flags);

__asm__(".include \"asm/data/hud/hud.c.0/data.s\"");
#ifdef VERSION_EU
__asm__(".pushsection .rodata,\"a\",@progbits\n.set bagIconPathFormat, . + 0x30\n.set hudBloodTexName, . + 0x50\n.set hudSpotTexName, . + 0x70\n.popsection");
#else
__asm__(".pushsection .rodata,\"a\",@progbits\n.set bagIconPathFormat, . + 0x40\n.set hudBloodTexName, . + 0x60\n.set hudSpotTexName, . + 0x80\n.popsection");
#endif
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/hud/hud.c.0/rodata.0000_0188.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/hud/hud.c.0/rodata.0000_0168.s\"");
#else
__asm__(".include \"asm/data/hud/hud.c.0/rodata.0000_0178.s\"");
#endif
#ifdef VERSION_US_1_1
extern char hudScoreLabel[];
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set hudScoreLabel, . + 0x30\n.popsection");
__asm__(".include \"asm/data/hud/hud.c.0/sdata.0000_0038.s\"");
#else
__asm__(".include \"asm/data/hud/hud.c.0/sdata.0000_0030.s\"");
#endif
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/hud/hud.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/hud/hud.c.0/sbss.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/bss.s\"");

char *hudGetBagIconFileName(int index) {
    return vafmt(bagIconPathFormat, bagiconfiles[index]);
}
__asm__(".include \"asm/fn/hudPreload.s\"");
typedef struct {
    int pad0[5];
    int tex;
} HudTexName;
HudTexName *preloadGetTexName(char *name);
void *memset(void *s, int c, unsigned int n);
extern char hudBloodTexName[], hudSpotTexName[];
extern int txblood, txspot, bagicon;
extern int txammo[15];
extern char *txfilenames[15];

void hudRestart(void)
{
    int i;
    memset(hudparms, 0, sizeof(hudparms));
    txblood = preloadGetTexName(hudBloodTexName)->tex;
    txspot = preloadGetTexName(hudSpotTexName)->tex;
    if (bagicon >= 0) {
        txbag = preloadGetTexName(hudGetBagIconFileName(bagicon))->tex;
    } else {
        txbag = -1;
    }
    for (i = 0; i < 15; i++) {
        if (txfilenames[i]) {
            txammo[i] = preloadGetTexName(txfilenames[i])->tex;
        }
    }
    bludangle = 0.0f;
    txammo[7] = txammo[6];
    txammo[8] = txammo[6];
    txammo[9] = txammo[6];
}

void hudReset(void) {
    hudRestart();
}

void hudMessage(int player, const char *msg) {
    HudParms *hp = &hudparms[player];
    if (msg == 0) {
        hp->msgtimer = 0;
    } else {
        strncpy(hp->msg, msg, 64);
        hp->msgend = 0;
        hp->msgtimer = 1;
    }
}

void hudMessageTick(int player) {
    HudParms *hp = &hudparms[player];
#ifdef VERSION_EU
    const int msg_frames = 150;
#else
    const int msg_frames = 180;
#endif
    if (hp->msgtimer != 0) {
        if (hp->msgtimer < msg_frames) {
            hp->msgtimer += updateframesi;
            if (hp->msgtimer < msg_frames) {
                return;
            }
        }
        hp->msgtimer = 0;
    }
}
#ifdef VERSION_EU
#define HUD_TIMER_TICKS 500
#else
#define HUD_TIMER_TICKS 600
#endif

__asm__(".include \"asm/fn/hudMessageDraw.s\"");
void hudTick(void) {
    HudParms *hp = &hudparms[currentplayer->id];
    if (currentplayer->id == 0) {
        bludangle += 0.6f;
        while (bludangle >= 360.0f) {
            bludangle -= 360.0f;
        }
    }
    if (currentplayer->unk128 == 4) {
        hp->unk268 = HUD_TIMER_TICKS;
    } else {
        hp->unk268 -= updateframesi;
        if (hp->unk268 < 0) {
            hp->unk268 = 0;
        }
    }
    hp->unk272 -= updateframesi;
    if (hp->unk272 < 0) {
        hp->unk272 = 0;
    }
    if (hp->scoretime) {
        if (hp->scoretime < hp->scoreval) {
            hp->scoretime += updateframesi;
            if (hp->scoretime >= hp->scoreval) {
                hp->scoretime = 0;
            }
        } else {
            hp->scoretime = 0;
        }
    }
    hudMessageTick(currentplayer->id);
}

void hudShowScore(int player, int val) {
    HudParms *hp = &hudparms[player];
    hp->scoreval = val;
    if (hp->scoretime == 0) {
        hp->scoretime = 1;
    } else if (hp->scoretime >= val - 32) {
        hp->scoretime = val - hp->scoretime;
    }
}

__asm__(".include \"asm/fn/drawTitleBox.s\"");
__asm__(".include \"asm/fn/hudBaseGfx.s\"");
__asm__(".include \"asm/fn/hudAmountBarGfx.s\"");
void drawValueBox(int num, int str_arg, int x, int y, int w, int h, u32 bg, u32 fg, int flags) {
    char *str = (char *)str_arg;
    int bottom = y + h;
    int oldfont = textSelect(3);
    int y2;
    fontflags |= 1;
    y2 = y + ((fontflags & 1) ? (curfont->h >> 1) : curfont->h);
    fontflags &= ~1;
    drawTitleBox(num, x, y, w, h, bg);
    if (flags) {
        fontflags |= 2;
    }
    x += (w - textWidth(str)) >> 1;
    y = y2 + (((bottom - y2) - ((fontflags & 1) ? (curfont->h >> 1) : curfont->h)) >> 1) + 2;
    textOutline(x, y, str, fg, fg & 0xff);
    if (flags) {
        fontflags &= ~2;
    }
    textSelect(oldfont);
}
int hudScoreWidth(void) {
    return (curgameparms[18] == 1) ? 100 : 54;
}
__asm__(".include \"asm/fn/hudScoreGfx.s\"");
extern int cur_language;
extern char **languages[];
int GetChallengeTimeLeft(void);
void hudChallengeTimeLeftGfx(int y)
{
    int x = window.x0 + (32 >> window.xwide);
#ifdef VERSION_EU
    int t = (GetChallengeTimeLeft() + 49) / 50;
#else
    int t = (GetChallengeTimeLeft() + 59) / 60;
#endif
    char *s = vafmt("%02d:%02d", t / 60 % 60, t % 60);
#ifdef VERSION_US_1_1
    drawValueBox((int)"TIME LEFT", (int)s, x, y, 112, 22, 0x50505080U, 0x7f7f7f80U, 1);
#else
    drawValueBox((int)languages[cur_language][812], (int)s, x, y, 112, 22, 0x50505080U, 0x7f7f7f80U, 1);
#endif
}
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(".pushsection .rodata,\"a\",@progbits\n\t.p2align 3\n\t.popsection");
#endif
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/hud/hud.c.0/rodata.01a8_01d0.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/hud/hud.c.0/rodata.0178_0190.s\"");
#endif
int hudChallengeScoreGfx(int y) {
    int v1, v2;
    int x = window.x0 + (32 >> window.xwide);
    challengeGetDisplayScore(&v1, &v2);
    if (!v1) {
        return 0;
    } else {
        int prev = dlSetDitherMatrix(2);
        drawValueBox(v1, v2, x, y, 112, 22, 0x50505080U, 0x7f7f7f80U, 0);
        dlSetDitherMatrix(prev);
        return 1;
    }
}
typedef struct {
    int pad0[5];
    u32 col;
    int pad18[56];
    int score;
} HudLSData;

void hudLSScoreGfx(int unused, int y, int xoff)
{
    int x = window.x0 + (32 >> window.xwide) + xoff;
#ifdef VERSION_US_1_1
    drawValueBox((int)hudScoreLabel, (int)vafmt("%d", ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->score), x, y, 125, 22,
                 ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->col, 0x7f7f7f80U, 1);
#else
    drawValueBox((int)languages[cur_language][813], (int)vafmt("%d", ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->score), x, y, 125, 22,
                 ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->col, 0x7f7f7f80U, 1);
#endif
}
__asm__(".pushsection .sdata,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/hud/hud.c.0/sdata.0040_0078.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/hud/hud.c.0/sdata.0038_00a8.s\"");
#else
__asm__(".include \"asm/data/hud/hud.c.0/sdata.0038_00a0.s\"");
#endif
__asm__(".include \"asm/fn/hudRankGfx.s\"");
void hudBagIconGfx(int y) {
    HudProp *bag = ((HudPlayerData *)((HudPlayerFull *)currentplayer)->prop->data)->bagprop;
    if (bag && txbag >= 0) {
        int x = window.x0 + (32 >> window.xwide);
        HudBagData *bd = (HudBagData *)bag->data;
        int prevdither = dlSetDitherMatrix(2);
        u32 col = (curgameparms[20] & 1) ? (teamdata - 1)[bd->team].col : 0x7f7f7f80U;
        u32 w;
        int h;
        col = (col & 0xffffff00U) | flashalpha;
        {
            int cx = x + 27;
            w = thistexbuf->texinfos[txbag].w;
            h = thistexbuf->texinfos[txbag].h;
            x = cx - (w >> 1);
        }
        dlSelectTextureKick(txbag);
        dlTextureRectangle(x, y, x + w, y + (h >> 1), 0, 0, w << 4, h << 4, col);
        dlSetDitherMatrix(prevdither);
    }
}
static const float lit4_h01 __attribute__((section(".lit4"))) = 0.12f;
static const float lit4_h02 __attribute__((section(".lit4"))) = 325.94931f;
static const float lit4_h03 __attribute__((section(".lit4"))) = 0.12f;
static const float lit4_h04 __attribute__((section(".lit4"))) = 325.94931f;
static const float lit4_h05 __attribute__((section(".lit4"))) = 0.12f;
static const float lit4_h06 __attribute__((section(".lit4"))) = 325.94931f;
static const float lit4_h07 __attribute__((section(".lit4"))) = 3.14159274f;
static const float lit4_h08 __attribute__((section(".lit4"))) = 3.14159274f;
static const float lit4_h09 __attribute__((section(".lit4"))) = 325.94931f;
static const float lit4_h10 __attribute__((section(".lit4"))) = 325.94931f;
static const float lit4_h11 __attribute__((section(".lit4"))) = 3.14159274f;
static const float lit4_h12 __attribute__((section(".lit4"))) = 325.94931f;
__asm__(".include \"asm/fn/hudAmmoGfx.s\"");
__asm__(".include \"asm/fn/hudMinesGfx.s\"");
__asm__(".include \"asm/fn/hudRadarGfx.s\"");
__asm__(".include \"asm/fn/hudPainGfx.s\"");
void hudMeterGfx(int x, int y, int w, int h, u32 col, int flash_arg, float f1, float f2) {
    s8 flash = (s8)flash_arg;
    int x1 = x + (int)((float)w * f1);
    int x2 = x + (int)((float)w * f2);
    dlFillRectangleFloat(79, (float)(x - 1), (float)y - 0.5f, (float)(x + w), (float)(y + h) - 0.5f);
    dlFillRectangle(x, y, x1, y + h - 1, col);
    if (x1 < x2 && flash > 0) {
        u32 f = flash & 0xff;
        u32 fc = (f << 24) | (f << 16) | (f << 8) | 0x7f;
        dlFillRectangle(x1, y, x2, y + h - 1, fc);
        x1 = x2;
    }
    dlFillRectangle(x1, y, x + w - 1, y + h - 1, 0x28282864U);
}
__asm__(".include \"asm/fn/hudGfx.s\"");

void hudEnd(void) {
}
