/* TimeSplitters (USA) v2.00, hud/hud.c. */
#include "../../include/types.h"
#include "../../include/boss.h"
#include "../../include/enemy.h"
#include "../../include/hud.h"
#include "../../include/hud_layout.h"
#include "../../include/hud.h"
typedef signed char i8;
#include "../../include/lv.h"
#include "../../include/timer.h"











char *vafmt(char *fmt, ...);
char *strncpy(char *dst, const char *src, unsigned int n);
void hudRestart(void);
void challengeGetDisplayScore(int *score1, int *score2);
int dlSetDitherMatrix(int mode);
int textSelect(int font);
int textWidth(const char *s);
void textOutline(int x, int y, const char *s, u32 fg, u32 outline);
void drawTitleBox(int num, int x, int y, int w, int h, u32 bg);
void dlFillRectangle(int x1, int y1, int x2, int y2, u32 col);
void dlFillRectangleFloat(int col, float x1, float y1, float x2, float y2);
void dlSelectTextureKick(int tex);
void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, u32 col);
void drawValueBox(int num, int v2, int x, int y, int w, int h, u32 bg, u32 fg, int flags);

/* Icon file name of each bag item, indexed by bagicon. */
#ifdef VERSION_EU
/* The EU "cyberbrain" string belongs to the preceding unit, so the table and its names stay assembly. */
__asm__(".include \"asm/data/hud/hud.c.0/data.0000_0028.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/rodata.0000_0030.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/sdata.0000_0028.s\"");
#else
char *bagiconfiles[10] __attribute__((section(".data"))) = {
    "icon", "artifact", "cashbag", "bones", "eyeofra", "lobster", "spaceways", "minidisc", "cyberbrain", 0
};
#endif
/* Format of a bag icon texture path; the argument is a bagiconfiles entry. */
char bagIconPathFormat[] __attribute__((section(".rodata"))) = "host0:textures/misc/bag_%s.qpm";
/* Texture of the blood ring in the pain flash. */
char hudBloodTexName[] __attribute__((section(".rodata"))) = "host0:textures/misc/blood.qpm";
/* Texture of the radar blips. */
char hudSpotTexName[] __attribute__((section(".rodata"))) = "host0:textures/misc/radarspot.qpm";

/* Angle of the pain flash texture in degrees. */
float bludangle __attribute__((section(".sbss"))) = 0;
/* Texture numbers of the radar blip, the blood ring and the bag icon. */
int txspot __attribute__((section(".sbss"))) = 0;
int txblood __attribute__((section(".sbss"))) = 0;
int txbag __attribute__((section(".sbss"))) = 0;
/* Index into bagiconfiles of the level's bag item, or -1. */
int bagicon __attribute__((section(".sbss"))) = 0;

/* Blips of the radar, refilled every frame. */
RadarSpot spots[128] __attribute__((section(".bss"))) = { { 0 } };
/* Ammunition icon texture numbers by ammunition type, -1 when none. */
int txammo[15] __attribute__((section(".bss"))) = { 0 };
/* Ammunition icon file names by ammunition type, null when none. */
char *txfilenames[15] __attribute__((section(".bss"))) = { 0 };
/* Preload options of the blood texture and of the other HUD textures. */
int ti1[4] __attribute__((section(".bss"))) = { 0 };
int ti2[4] __attribute__((section(".bss"))) = { 0 };

/**
 * Builds the texture path of a bag icon.
 * @behavior Formats bagiconfiles[index] with bagIconPathFormat through vafmt, overwriting its
 *   shared buffer.
 * @param index Index into the bag icon file table.
 * @return Path in the shared vafmt buffer, valid only until the next vafmt call.
 * @hazard index is not range checked.
 */
char *hudGetBagIconFileName(int index) {
    return vafmt(bagIconPathFormat, bagiconfiles[index]);
}
HudTexName *preloadGetTexName(char *name);
void *memset(void *s, int c, unsigned int n);





void preloadAddTexName(char *name, int *options);
int *lvGetGunComboNums(void);
int *challengeGetSetup(void);
HudSetup *lvGetARCADESetup(int level);
int lvCheckCreateFlags(int flags);

/**
 * Queues the HUD textures of the level: blood and spot overlays, weapon ammo icons and the bag
 * icon.
 * @behavior Sets ti2[1] and ti2[2], calls preloadAddTexName for each texture, clears txammo to -1
 *   and txfilenames to 0, then records the ammo icons of the five combo slots (plus the challenge
 *   weapon when curgameparms[20] has 0x20). Sets bagicon from the game mode, level and arcade bag
 *   items, or -1.
 * @note hudRestart later turns the queued names into texture ids.
 */
void hudPreload(void)
{
    int i, *combos;
    ti2[1] = ti2[2] = 1;
    preloadAddTexName(hudBloodTexName, ti1);
    preloadAddTexName(hudSpotTexName, ti2);
    combos = lvGetGunComboNums();
    for (i = 0; i < 15; i++) {
        txammo[i] = -1;
        txfilenames[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        int id = -1;
        if (i < 5)
            id = combos[i];
        else if (curgameparms[20] & 0x20)
            id = challengeGetSetup()[14];
        if (id > 0) {
            int ammo = guns[guncombos[id].right].ammo;
            char *icon = ammoinfo[ammo].icon;
            if (icon) {
                txfilenames[ammo] = icon;
                preloadAddTexName(icon, ti2);
            }
        }
    }
    bagicon = -1;
    if (curgameparms[18] == 7) {
        switch (lvlevelnum) {
        case 23: bagicon = 4; break;
        case 14: bagicon = 7; break;
        case 2: bagicon = 1; break;
        case 9: bagicon = 8; break;
        case 8: bagicon = 3; break;
        case 27: bagicon = 6; break;
        default: bagicon = 0; break;
        }
    } else if (curgameparms[18] == 5 || curgameparms[18] == 1 || curgameparms[18] == 2) {
        bagicon = 0;
        if (lvlevelnum != 100) {
            HudSetup *setup = lvGetARCADESetup(lvlevelnum);
            for (i = 0; i < setup->count; i++) {
                HudItem *item = &setup->items[i];
                if (lvCheckCreateFlags(item->flags) && item->type == 1) {
                    switch (item->id) {
                    case 324: bagicon = 0; break;
                    case 325: bagicon = 5; break;
                    case 326: bagicon = 4; break;
                    case 327: bagicon = 2; break;
                    case 337: bagicon = 6; break;
                    case 331: bagicon = 7; break;
                    case 334: bagicon = 8; break;
                    case 335: bagicon = 3; break;
                    }
                }
            }
        }
    }
    if (bagicon >= 0)
        preloadAddTexName(hudGetBagIconFileName(bagicon), ti2);
}

/**
 * Clears the state of all players' HUDs and resolves the queued textures.
 * @behavior Zeroes hudparms, sets txblood, txspot and txbag (-1 without a bag icon), fills txammo
 *   for every recorded file name, resets bludangle, and copies txammo[6] into slots 7 to 9.
 * @invariant hudPreload MUST have queued the textures first.
 */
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

/**
 * Resets the HUD by restarting it.
 * @behavior Calls hudRestart, with all its side effects.
 */
void hudReset(void) {
    hudRestart();
}

/**
 * Shows a text message on a player's HUD, or cancels the current one.
 * @behavior A non null msg is copied into the player's message buffer and msgtimer is set to 1. A
 *   null msg sets msgtimer to 0.
 * @param player Player index, 0 to 3. Not checked.
 * @param msg Message text, or null to cancel.
 * @note The text is cut to 63 characters: 64 bytes are copied and the last is then cleared.
 * @hazard In versions other than us-1.1, drawing an empty string calls exit (see hudMessageDraw).
 */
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

/**
 * Ages a player's message and expires it when its display time is over.
 * @behavior Adds updateframesi to a running msgtimer and sets it to 0 once it reaches 150 ticks
 *   (eu) or 180 (other versions).
 * @param player Player index, 0 to 3. Not checked.
 */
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

int ilinkGetNumLocalPlayers(void);
unsigned int strlen(const char *s);
char *strchr(const char *s, int c);
void exit(int status);

#define HUD_LINE_HEIGHT ((fontflags & 1) ? curfont->h >> 1 : curfont->h)
/* Keep the saved font below the dither value in the EE stack frame. */
__asm__(".macro hudSlots op\n"
        ".macro \\op reg,addr\n.purgem \\op\n"
        ".ifc \\addr,0($sp)\n\\op \\reg,4($sp)\n"
        ".else\n.ifc \\addr,4($sp)\n\\op \\reg,0($sp)\n"
        ".else\n\\op \\reg,\\addr\n.endif\n.endif\n"
        "hudSlots \\op\n.endm\n.endm\n"
        "hudSlots lw\nhudSlots sw");

/* The first slide branch loads the high half on both paths. The exit
   path still has it in s0 when it forms the sine table address. */
__asm__(".macro hudHigh seen\n"
        ".macro lui reg,value\n.purgem lui\n"
        ".ifc \\value,%hi(g_SinTable)\n"
        ".ifnc \\reg,$16\n.error \"Unexpected HUD sine register\"\n.endif\n"
        ".if \\seen == 0\nlui \\reg,\\value\nhudHigh 1\n.endif\n"
        ".else\nlui \\reg,\\value\nhudHigh \\seen\n.endif\n"
        ".endm\n.endm\nhudHigh 0");

/**
 * Draws a player's HUD message centred near the bottom of the window, sliding in and out.
 * @behavior Does nothing while msgtimer is 0. Draws each newline separated line with textOutline:
 *   it slides in from the right for the first slide ticks and out to the left after 5 slides. A
 *   leading ~ picks a second colour, a leading backquote adds half a line of space. Changes the
 *   font and dither matrix, then restores them; temporarily overwrites newlines in the message.
 * @param player Player index, 0 to 3. Not checked.
 * @note The slide lasts 25 ticks in eu and 30 in the other versions.
 * @hazard Except in us-1.1, calls exit(0) if the line offset is at or past the message length,
 *   which happens for an empty message.
 */
void hudMessageDraw(int player)
{
    HudParms *hp = &hudparms[player];
    u8 *msg = (u8 *)hp->msg;
#ifdef VERSION_EU
    const int slide = 25;
#else
    const int slide = 30;
#endif
    if (hp->msgtimer) {
        int dither = dlSetDitherMatrix(2);
        int font = textSelect(ilinkGetNumLocalPlayers() >= 3 ? 1 : 2);
        int lines = 1;
        int i, y, xoff;
#ifndef VERSION_US_1_1
        int length;
#endif
        u8 *line;
        u8 *scan = msg;
        __asm__("" : "+r"(scan) : : "memory");
        line = msg;
        for (i = 0; line[i]; i++) {
            if (scan[i] == '\n')
                lines++;
            line = scan;
        }
        y = window.y1 - window.h / 4 - HUD_LINE_HEIGHT * lines;
        if (hp->msgtimer < slide) {
            float t = (float)hp->msgtimer / slide;
            xoff = (1.0f - g_SinTable[(int)(t * 3.141592653589793 * 0.5 * 325.94931f + 0.5) & 2047]) * window.w;
#ifndef VERSION_US_1_1
            __asm__(".set push\n\t.set noreorder\n\t.set pop" : "+r"(xoff));
#endif
        } else {
            xoff = 0;
            if (hp->msgtimer >= 5 * slide && hp->msgtimer < 6 * slide) {
                float t = (float)(hp->msgtimer - 5 * slide) / slide;
                xoff = -((1.0f - g_SinTable[((int)(t * 3.141592653589793 * 0.5 * 325.94931f + 0.5) + 512) & 2047]) * window.w);
            }
#ifdef VERSION_US_1_1
            else {
                __asm__ volatile ("" : : "r"(xoff));
            }
#endif
        }
#ifndef VERSION_US_1_1
        {
            register int len __asm__("$2");
            __asm__ volatile (".set push\n\t.set noreorder\n\tjal strlen\n\tdaddu $4,%1,$0\n\t.set pop"
                              : "=r"(len) : "r"(msg)
                              : "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory");
            length = len;
        }
#endif
        i = 0;
#ifndef VERSION_US_1_1
        __asm__("" : "+r"(i));
#endif
        do {
            char *end = strchr((char *)msg + i, '\n');
            u32 fg = 0x64806480;
            u32 outline = 0x280060;
#ifndef VERSION_US_1_1
            if (i >= length)
                exit(0);
#endif
            if (end)
                *end = 0;
            if (msg[i] == '~') {
                fg = 0x40787880;
                outline = 0x5080;
                i++;
            } else if (msg[i] == 96) {
                y += HUD_LINE_HEIGHT / 2;
                i++;
            }
            if (msg[i])
                textOutline(window.xc - textWidth((char *)msg + i) / 2 + xoff, y, (char *)msg + i, fg, outline);
            i += strlen((char *)msg + i) + 1;
            y += HUD_LINE_HEIGHT;
            if (end)
                *end = '\n';
        } while (i < strlen((char *)msg));
        textSelect(font);
        dlSetDitherMatrix(dither);
    }
}
__asm__(".purgem hudHigh\n.purgem lw\n.purgem sw\n.purgem hudSlots");
#undef HUD_LINE_HEIGHT
/**
 * Advances the HUD timers of the current player each frame.
 * @behavior Player 0 also turns bludangle by 0.6 degrees, wrapped below 360. Holds painTimer at
 *   full (500 eu, 600 others) while deathState is 4, else counts it down; counts down flashTimer;
 *   advances the score popup and calls hudMessageTick.
 */
void hudTick(void) {
    HudParms *hp = &hudparms[currentplayer->id];
    if (currentplayer->id == 0) {
        bludangle += 0.6f;
        while (bludangle >= 360.0f) {
            bludangle -= 360.0f;
        }
    }
    if (currentplayer->deathState == 4) {
        hp->painTimer = HUD_TIMER_TICKS;
    } else {
        hp->painTimer -= updateframesi;
        if (hp->painTimer < 0) {
            hp->painTimer = 0;
        }
    }
    hp->flashTimer -= updateframesi;
    if (hp->flashTimer < 0) {
        hp->flashTimer = 0;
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

/**
 * Starts or extends the score popup of a player.
 * @behavior Sets scoreval to val. An idle popup starts at scoretime 1. A popup in its last 32 ticks
 *   is mirrored (scoretime = val - scoretime) so it slides back in; otherwise it keeps running.
 * @param player Player index, 0 to 3. Not checked.
 * @param val Popup duration in frame ticks. The slide in and out each take 32 ticks.
 */
void hudShowScore(int player, int val) {
    HudParms *hp = &hudparms[player];
    hp->scoreval = val;
    if (hp->scoretime == 0) {
        hp->scoretime = 1;
    } else if (hp->scoretime >= val - 32) {
        hp->scoretime = val - hp->scoretime;
    }
}

void guiVGradient(int x, int y, int right, int bottom, u32 col, int a, int b);

/**
 * Draws a title bar with a centred caption and a shaded body below it.
 * @behavior Fills the bar, adds a vertical gradient body if h exceeds the line height, and draws
 *   the outlined caption in font 2. Restores the font, but clears bit 0 of fontflags.
 * @param num Address of the caption string, passed as an int.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param w Width in pixels, or -1 to fit the caption plus 8.
 * @param h Total height in pixels.
 * @param bg Packed RGBA colour; the low byte is alpha and also the caption alpha.
 * @note The caption pointer comes in as an int for call compatibility with the original.
 */
void drawTitleBox(int num, int x, int y, int w, int h, u32 bg) {
    register char *str = (char *)num;
    int oldfont = textSelect(2);
    int right;
    int bottom;
    int split;
    register u32 alpha __asm__("$16");
    fontflags |= 1;
    if (w == -1)
        w = textWidth(str) + 8;
    right = x + w;
    bottom = y + h - 1;
    split = y + ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 1;
    fontflags &= ~1;
    alpha = bg;
    dlFillRectangle(x, y, right, split - 1, alpha);
    if (h > ((fontflags & 1) ? (curfont->h >> 1) : curfont->h)) {
        alpha = bg & 255;
        guiVGradient(x, split, right + 1, bottom, bg, (alpha + 8) >> 2, (alpha + 8) >> 1);
    } else {
        alpha &= 255;
    }
    fontflags |= 1;
    textOutline(x + (w - textWidth(str)) / 2, y + 1, str, alpha | 0x7f7f7f00, 32);
    textSelect(oldfont);
    fontflags &= ~1;
}


float *enemyGetBase(int);
int enemyGetNumBases(void);


/* Base box title: the base label and number. */
#ifdef VERSION_US_1_1
char hudBaseFormat[] __attribute__((section(".sdata"))) = "BASE%d";
/* Title of the score boxes. */
char hudScoreLabel[] __attribute__((section(".sdata"))) = "SCORE";
#else
char hudBaseFormat[] __attribute__((section(".sdata"))) = "%s%d";
#endif

/**
 * Draws one labelled bar per enemy base down the top left of the window.
 * @behavior For each base draws a title box in the player's colour and a bar 50 pixels wide scaled
 *   by 1 minus the float at word 133 of the base prop, shading from green toward red. A bar at
 *   40/128 or less blinks with tickframenum bit 16.
 * @note us-1.1 uses hudBaseFormat with the base number only; other versions also pass a language
 *   table label.
 */
void hudBaseGfx(void) {
    int x = window.x0 + (32 >> window.xwide);
    register int yy __asm__("$6") = window.y0;
    int y = yy + (window.ywide ? 38 : 50);
    int i;
#ifdef VERSION_US_1_1
    int width;
    width = 50;
#endif
    for (i = 0; i < enemyGetNumBases(); i++) {
        float *base = enemyGetBase(i);
#ifdef VERSION_US_1_1
        int v = 128 - (int)(base[133] * 128.0f);
        int top = y + 9;
        int product = v * width;
        int split = x + product / 128;
        u32 col = ((u32)(128 - v) << 24) | ((((v >> 1) + 64) & 255) << 16) | 0x80;

        drawTitleBox((int)vafmt(hudBaseFormat, i + 1), x, y, 50, 16, ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->col);
        
#else
        char *fmt = hudBaseFormat;
        register int v __asm__("$18") = (int)(base[133] * 128.0f);
        int top = y + 9;
        register int split __asm__("$16");
        int test = -1;
        u32 col;
        register int width __asm__("$2");
        int product;
        register int green __asm__("$2");
        register char **lang __asm__("$2") = languages[cur_language];
        char *label;
        __asm__("lw %0,3236(%1)" : "=r"(label) : "r"(lang), "r"(v));
        v = 128 - v;
        __asm__("li %0,50" : "=r"(width) : "r"(v));
        product = v * width;
        green = v >> 1;
        green = (green + 64) & 255;
        __asm__("slt %0,%0,%3\n\taddiu %1,%3,127\n\tsll %2,%2,16"
                : "+r"(test), "=r"(split), "+r"(green) : "r"(product));
        if (test) split = product;
        col = ((u32)(128 - v) << 24) | green | 0x80;
        split = x + (split >> 7);

        drawTitleBox((int)vafmt(fmt, label, i + 1), x, y, 50, 16, ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->col);
#endif
        if (v > 40 || (tickframenum & 16))
            dlFillRectangle(x, top, split, y + 16, col);
        y += 17;
    }
}

/**
 * Draws a horizontal bar filled to a fraction.
 * @behavior Fills the first amount * w pixels with a colour shading from red (empty) to green
 *   (full) and the rest dark. At 40/128 or less the fill alternates with grey on tickframenum bit
 *   16.
 * @param x Left edge in pixels.
 * @param in_y Top edge in pixels.
 * @param w Full width in pixels.
 * @param h Height in pixels.
 * @param amount Fill fraction, 0 to 1. Not clamped.
 */
void hudAmountBarGfx(int x, int in_y, int w, int h, float amount) {
    int py = in_y;
    int y;
    u32 col;
    register int low __asm__("$2");
    register float scaled __asm__("$f0") = amount * 128.0f;
    float width = amount * w;
    float one = 1.0f;
    int v = (int)scaled;
    int split;

    /* The EE sets its floating-point condition here but does not clamp the bar. */
    __asm__("c.olt.s %1,%2" : "+f"(width) : "f"(one), "f"(amount));
    __asm__("" : "+f"(width) : "r"(v));
    {
        register int pixels __asm__("$2") = (int)width;
        split = x + pixels;
    }
    y = py;
    low = v <= 40;
    if (!low || (tickframenum & 16)) {
        col = ((u32)(128 - v) << 24) | ((((v >> 1) + 64) & 255) << 16) | 0x60;
    } else {
        col = 0x64646460;
    }
    dlFillRectangle(x, y, split - 1, y + h - 1, col);
    dlFillRectangle(split, y, x + w - 1, y + h - 1, 64);
}
/**
 * Draws a title box with a value string centred in its body.
 * @behavior Calls drawTitleBox, then draws the value with textOutline in font 3. Restores the font
 *   and clears the fontflags bit 2 it set for flags; bit 0 is left clear.
 * @param num Address of the title string, passed as an int.
 * @param str_arg Address of the value string, passed as an int.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param w Width in pixels.
 * @param h Height in pixels.
 * @param bg Packed background colour.
 * @param fg Packed text colour; its low byte is also passed as the outline colour.
 * @param flags Nonzero sets fontflags bit 2 (value 2) while drawing the value.
 * @note Both strings come in as ints for call compatibility with the original.
 */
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
/**
 * Gets the width of the score box for the current game mode.
 * @behavior Reads curgameparms[18] only; no side effects.
 * @return 100 for game mode 1, else 54.
 */
int hudScoreWidth(void) {
    return (curgameparms[18] == 1) ? 100 : 54;
}
int teamGetScore(int team);
int gameFormatBagTagTime(int score);

#ifdef VERSION_US_1_1
/* Title of the bag tag time box. */
char hudBagTimeLabel[] __attribute__((section(".rodata"))) = "BAG TIME";
#endif

/**
 * Draws the team score box of a player for the current game mode.
 * @behavior Mode 1 draws the team's bag tag time; modes 2 to 7 draw its score, red text when
 *   negative. Other modes draw nothing. Alpha fades with how far the box has slid in. Uses
 *   drawValueBox.
 * @param input Player prop data; word 5 is the box colour and word 6 the team.
 * @param y Top edge in pixels.
 * @param xoff Offset from the left margin in pixels. The caller passes values from -(box width + 4)
 *   up to 0 while sliding.
 */
void hudScoreGfx(int *input, int y, int xoff) {
#ifdef VERSION_US_1_1
    int *data = input;
    int left = window.x0;
    int margin = 32;
    int x = left + (margin >> window.xwide) + xoff;
#else
    int *data = input;
    int x = window.x0 + (32 >> window.xwide) + xoff;
#endif
    int w = hudScoreWidth();
    int alpha = (((xoff + w + 4) * 100) / (w + 4)) & 255;
    u32 fg = 0x7f7f7f00 | alpha;
    switch (curgameparms[18]) {
    case 1:
    {
#ifdef VERSION_US_1_1
        register int label __asm__("$20");
        register int high __asm__("$2");
        __asm__("lui %0,%%hi(hudBagTimeLabel)" : "=r"(high));
        __asm__("addiu %0,%1,%%lo(hudBagTimeLabel)" : "=r"(label) : "r"(high));
#else
        register int label __asm__("$17") = (int)languages[cur_language][810];
#endif
        drawValueBox(label, gameFormatBagTagTime(teamGetScore(data[6])), x, y, w, 22, 0x5a5a5a00 | alpha, fg, 1);
        break;
    }
    case 2: case 3: case 4: case 5: case 6: case 7:
    {
        u32 red;
#ifdef VERSION_US_1_1
        int score = teamGetScore(data[6]);
        register int label __asm__("$20");
        register int high __asm__("$2");
#else
        int score = teamGetScore(data[6]);
        int label = (int)languages[cur_language][811];
#endif
        u32 bg;
        int text;
        int limit;
#ifdef VERSION_US_1_1
        __asm__("lui %0,%%hi(hudScoreLabel)" : "=r"(high));
        __asm__("addiu %0,%1,%%lo(hudScoreLabel)" : "=r"(label) : "r"(high));
#endif
        text = (int)vafmt("%d", score);
        bg = (data[5] & 0xffffff00) | alpha;
        red = 0x7f000080;
        limit = -1;
        drawValueBox(label, text, x, y, w, 22, bg, limit < score ? fg : red, 1);
        break;
    }
    }
}
int getChallengeTimeLeft(void);
/**
 * Draws the remaining challenge time as minutes and seconds.
 * @behavior Rounds getChallengeTimeLeft up to seconds (50 ticks per second in eu, else 60), formats
 *   MM:SS with vafmt and draws it in a 112 pixel value box.
 * @param y Top edge in pixels.
 */
void hudChallengeTimeLeftGfx(int y)
{
    int x = window.x0 + (32 >> window.xwide);
#ifdef VERSION_EU
    int t = (getChallengeTimeLeft() + 49) / 50;
#else
    int t = (getChallengeTimeLeft() + 59) / 60;
#endif
    char *s = vafmt("%02d:%02d", t / 60 % 60, t % 60);
#ifdef VERSION_US_1_1
    drawValueBox((int)"TIME LEFT", (int)s, x, y, 112, 22, 0x50505080U, 0x7f7f7f80U, 1);
#else
    drawValueBox((int)languages[cur_language][812], (int)s, x, y, 112, 22, 0x50505080U, 0x7f7f7f80U, 1);
#endif
}
#ifdef VERSION_US_1_1
/* Title of the escort bar. */
char escortText[] __attribute__((section(".rodata"))) = "ESCORTEE";
#endif
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
/* Clock template of the rtc module, stored with this unit's constants. */
char rtcTimeText[] __attribute__((section(".rodata"))) = "xx/xx/xx xx:xx:xx";
#endif
/**
 * Draws the challenge score box when the challenge has a score to show.
 * @behavior Calls challengeGetDisplayScore; if it returns a label, draws label and value with
 *   drawValueBox under dither mode 2, then restores the dither mode.
 * @param y Top edge in pixels.
 * @return 1 when the box was drawn, else 0.
 * @hazard The value pointer is not initialized here, so a label returned without a value draws an
 *   indeterminate string.
 */
int hudChallengeScoreGfx(int y) {
    int score1, score2;
    int x = window.x0 + (32 >> window.xwide);
    challengeGetDisplayScore(&score1, &score2);
    if (!score1) {
        return 0;
    } else {
        int prev = dlSetDitherMatrix(2);
        drawValueBox(score1, score2, x, y, 112, 22, 0x50505080U, 0x7f7f7f80U, 0);
        dlSetDitherMatrix(prev);
        return 1;
    }
}
/**
 * Draws the Last Stand score box in the current player's colour.
 * @behavior Formats the score from the current player's prop data with vafmt and draws it with
 *   drawValueBox, 125 by 22 pixels.
 * @param unused Unused.
 * @param y Top edge in pixels.
 * @param xoff Horizontal offset added to the left margin.
 */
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
#ifdef VERSION_US_1_1
/* Ordinal ranks, the rank format and the rank box title. */
char hudFirst[] __attribute__((section(".sdata"))) = "1st";
char hudSecond[] __attribute__((section(".sdata"))) = "2nd";
char hudThird[] __attribute__((section(".sdata"))) = "3rd";
char hudRankFormat[] __attribute__((section(".sdata"))) = "%dth";
char hudRankLabel[] __attribute__((section(".sdata"))) = "RANK";
int gameGetRankTeam(int team);
/**
 * Draws the team's rank in the match as a box with an ordinal label.
 * @behavior Takes gameGetRankTeam plus 1, formats it, and draws it with drawValueBox in the current
 *   player's colour.
 * @param p Player prop data; word 6 is the team.
 * @param y Top edge in pixels.
 * @param xoff Horizontal offset added to the left margin.
 * @note us-1.1 uses fixed english strings: first, second, third, else a numbered format.
 */
void hudRankGfx(int *p, int y, int xoff) {
    int x = window.x0 + (32 >> window.xwide) + xoff;
    int n = gameGetRankTeam(p[6]) + 1;
    char *s;
    switch (n) {
    case 1: s = hudFirst; break;
    case 2: s = hudSecond; break;
    case 3: s = hudThird; break;
    default: s = vafmt(hudRankFormat, n); break;
    }
    drawValueBox((int)hudRankLabel, (int)s, x, y, 54, 22,
                 ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->col, 0x7f7f7f80U, 0);
}
#else
/* Ordinal suffixes of the four ranks in each language. */
char *nth[][4] __attribute__((section(".data"))) = {
    { "1st", "2nd", "3rd", "th" },
    { "1er", "2\xe8", "3\xe8", "\xe8" },
    { "1\xba", "2\xba", "3\xba", "\xba" },
    { "1\xba", "2\xba", "3\xba", "\xba" },
    { "1\xba", "2\xba", "3\xba", "\xba" }
};
int gameGetRankTeam(int team);
/**
 * Draws the team's rank in the match as a box with an ordinal label.
 * @behavior Takes gameGetRankTeam plus 1, formats it, and draws it with drawValueBox in the current
 *   player's colour.
 * @param p Player prop data; word 6 is the team.
 * @param y Top edge in pixels.
 * @param xoff Horizontal offset added to the left margin.
 * @note Non us-1.1 versions take the ordinals from nth and the title from the language table.
 * @hazard A rank below 1 or above 3 uses the fourth ordinal of nth.
 */
void hudRankGfx(int *p, int y, int xoff) {
    int x = window.x0 + (32 >> window.xwide) + xoff;
    int rank = gameGetRankTeam(p[6]);
    int n = rank + 1;
    char *s;
    if (n < 4) {
        if (n > 0) {
            s = nth[cur_language][rank];
            goto draw;
        }
    }
    s = vafmt("%d%s", n, nth[cur_language][3]);
draw:
    drawValueBox((int)languages[cur_language][814], (int)s, x, y, 54, 22,
                 ((HudLSData *)((HudPlayerFull *)currentplayer)->prop->data)->col, 0x7f7f7f80U, 0);
}
#endif
/* Frames into the blink cycle of the pause text. */
#ifdef VERSION_US_2_0
int flashcount __attribute__((section(".sdata.p1"), aligned(8))) = 0;
#else
int flashcount __attribute__((section(".sdata"), aligned(8))) = 0;
#endif
#ifdef VERSION_US_1_1
/* Pause text of the English-only build. */
char pausedText[] __attribute__((section(".sdata"))) = "DEMO";
#endif

/**
 * Draws the icon of the bag the current player carries.
 * @behavior Draws nothing without a carried bag or bag texture. Otherwise draws txbag at half
 *   height, tinted by the bag's team colour when curgameparms[20] bit 0 is set, else grey, with
 *   flashalpha as alpha. Sets dither mode 2 and restores it.
 * @param y Top edge in pixels.
 */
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
void textPrint(int *x, int *y, const char *text, u32 colour);

/**
 * Draws the ammo icon and ammo counts of one hand's weapon.
 * @behavior Draws the icon if txammo has one, the reserve count from the player prop data to its
 *   right and, for guns with a capacity, the loaded count to its left, near the window bottom.
 *   Changes font and dither mode and restores both.
 * @param weapon Weapon state of the hand: word 0 is the gun index, words from 1 are loaded counts
 *   indexed by ammo type.
 * @param unused Unused.
 * @param x Horizontal anchor in pixels.
 * @hazard The gun index and ammo type are not range checked.
 */
void hudAmmoGfx(int *weapon, int unused, int x)
{
    HudGun *gun = &guns[weapon[0]];
    int *state = ((HudPlayerFull *)currentplayer)->prop->data;
    int oldFont;
    int oldDither = dlSetDitherMatrix(2);
    int y = window.y1 - (int)(window.yscale * 20.0f);
    int tx, ty;
    char *s;
    int texture;
    int font;

    if (!window.ywide) {
        font = 0;
    } else {
        __asm__("" : "+r"(y));
        y -= 4;
        font = 1;
    }
    oldFont = textSelect(font);
    {
        int type = gun->ammo;
        int *tex;
        __asm__("" : : "r"(type));
        tex = txammo;
        __asm__("" : : "r"(tex));
        texture = tex[type];
    }
    if (texture >= 0) {
        int offset = texture * sizeof(HudTexInfo);
        HudTexInfo *info = (HudTexInfo *)(offset + (int)thistexbuf->texinfos);
        int w = info->w;
        int h = info->h;
        int left = x - 16;
        int top = window.ywide ? y - 2 : y;
        tx = left;
        dlSelectTextureKick(texture);
        dlTextureRectangle(tx, top, tx + w, top + (h >> 1), 0, 0, w << 4, h << 4, 0x7f7f7f7f);
    }
    {
        int offset = gun->ammo * 4;
        s = vafmt("%d", ((int *)((int)state + offset))[155]);
    }
    tx = x + 20;
    ty = y + 2;
    textPrint(&tx, &ty, s, 64);
    tx = x + 16;
    ty = y;
    textOutline(tx, ty, s, 0x7f7f7f80, 100);
    if (gun->capacity > 0) {
        int offset = gun->ammo * 4;
        s = vafmt("%d", ((int *)((int)weapon + offset))[1]);
        {
            int width = textWidth(s) + 16;
            tx = x - width;
        }
        ty = y + 2;
        textPrint(&tx, &ty, s, 64);
        tx = x - textWidth(s) - 20;
        ty = y;
        textOutline(tx, ty, s, 0x7f7f7f80, 100);
    }
    dlSetDitherMatrix(oldDither);
    textSelect(oldFont);
}
void bulletGetMinesAttachedToProp(HudProp *, int *, int *, int *);

/**
 * Draws a pulsing icon for each kind of mine a prop has attached.
 * @behavior Calls bulletGetMinesAttachedToProp and draws up to three icons (txammo 13, 11 and 12)
 *   stacked down the right side, pulsing with gameframe. Icons are narrower with three or more
 *   local players.
 * @param prop Player prop whose mines are counted.
 * @param y Top edge of the first icon in pixels.
 * @hazard The three txammo slots are not checked for -1 before indexing the texture table.
 */
void hudMinesGfx(HudProp *prop, int y)
{
    int a = 0, b = 0, c = 0;
    int small = ilinkGetNumLocalPlayers() >= 3;
    int left, right, height, edge;
    bulletGetMinesAttachedToProp(prop, &a, &b, &c);
    edge = window.x1;
    left = small ? edge - 36 : edge - 62;
    if (ilinkGetNumLocalPlayers() == 2)
        left = window.x1 - 50;
    {
        int second = window.x1;
        right = small ? second - 6 : second - 14;
    }
    height = window.ywide ? 16 : 22;
    if (a > 0) {
        register int bottom __asm__("$20") = y + height;
        int flash = (int)((g_SinTable[(int)(gameframe * 0.12f * 325.94931f + 0.5f) & 2047] + 1.0f) * 100.0 * 0.5) + 27;
        int tex = txammo[13];
        int w = thistexbuf->texinfos[tex].w;
        int h = thistexbuf->texinfos[tex].h;
        dlSelectTextureKick(tex);
        dlTextureRectangle(left, y, right, bottom, 0, 0, w << 4, h << 4,
            0x7f000000 | (flash << 8) | (flash << 16) | 127);
    }
    {
        register int next = y + 2;
        y = next + height;
    }
    if (b > 0) {
        register int bottom __asm__("$20") = y + height;
        int flash = (int)((g_SinTable[(int)(gameframe * 0.12f * 325.94931f + 0.5f) & 2047] + 1.0f) * 100.0 * 0.5) + 27;
        int tex = txammo[11];
        int w = thistexbuf->texinfos[tex].w;
        int h = thistexbuf->texinfos[tex].h;
        dlSelectTextureKick(tex);
        dlTextureRectangle(left, y, right, bottom, 0, 0, w << 4, h << 4,
            0x7f000000 | (flash << 8) | (flash << 16) | 127);
    }
    {
        register int next = y + 2;
        y = next + height;
    }
    if (c > 0) {
        register int bottom __asm__("$20") = y + height;
        int flash = (int)((g_SinTable[(int)(gameframe * 0.12f * 325.94931f + 0.5f) & 2047] + 1.0f) * 100.0 * 0.5) + 27;
        int tex = txammo[12];
        int w = thistexbuf->texinfos[tex].w;
        int h = thistexbuf->texinfos[tex].h;
        dlSelectTextureKick(tex);
        dlTextureRectangle(left, y, right, bottom, 0, 0, w << 4, h << 4,
            0x7f000000 | (flash << 8) | (flash << 16) | 127);
    }
}
/**
 * One vertex of a triangle strip passed to dlDrawTriangleStrip.
 * @behavior The radar builds a strip of these on the stack for the frame it draws.
 */
typedef struct {
    /** Packed vertex colour. */
    u32 col;
    /** Screen position and texel. */
    int x, y, u, v;
} HudVertex;
void dlDrawTriangleStrip(HudVertex *, int, int);



/**
 * One segment of the radar ellipse: the centre vertex followed by a rim vertex.
 * @behavior hudRadarGfx writes these into the triangle strip it draws.
 */
typedef struct {
    /** Colour of the centre vertex. */
    u32 centreColour;
    /** Centre of the ellipse in pixels. */
    int cx, cy;
    /** Colour of the rim vertex. */
    u32 edgeColour;
    /** Rim position in pixels. */
    int x, y;
} RadarPair;


/**
 * One pickup bag spawn record as the radar reads it.
 * @behavior hudRadarGfx reads the prop of each of the first numPickupBags records.
 */
extern struct {
    /** Not read by the radar. */
    int pad;
    /** Prop of the bag. */
    RadarProp *prop;
} bagspawn[];
float atan2f(float y, float x);
float sqrtf(float x);
void dlTextureRectangleFloat(float x0, float y0, float x1, float y1, int texU0, int texV0, int texU1, int texV1, u32 colour);

#define RADAR_SPOT(prop, colourValue) { \
    float dx = (prop)->pos[0] - currentplayer->pos[0]; \
    float dz = -((prop)->pos[2] - currentplayer->pos[2]); \
    spots[count].distance = sqrtf(dx * dx + dz * dz) / 50.0f; \
    spots[count].angle = atan2f(dz, dx) - heading; \
    spots[count].colour = (colourValue); \
}

/**
 * Draws the radar in the top right corner with blips placed relative to the current player's
 * heading.
 * @behavior Fills spots for other active characters, pickup bags (modes 1 and 5) and the escort
 *   (mode 4), then draws a 16 segment ellipse, a centre dot and the blips. Blips at 50 units or
 *   more are clamped to the rim and greyed.
 * @return Radar height in pixels: 40 when window.xwide, else 50.
 * @hazard spots is indexed by character and target count with no bounds check.
 */
int hudRadarGfx(void)
{
    RadarPair pairs[17];
    float heading = currentplayer->heading * 3.14159274f / 180.0f;
    register int *out;
    int count, i;
    float rx, ry, cx, cy;

    count = 0;
    __asm__("" : "+f"(heading) : "r"(lvnumplayers), "r"(numactivechars));
    {
        register float angle __asm__("$f23") = heading;
        __asm__("" : "+f"(angle), "=r"(out));
        heading = angle;
    }
    out = (int *)pairs;
    if (lvnumplayers + numactivechars > 0) do {
        RadarProp *prop = chrinfo[count].prop;
        if (count == currentplayer->id || !chrinfo[count].active) {
            spots[count].colour = 0;
        } else {
            float dx = prop->pos[0] - currentplayer->pos[0];
            float dz = -(prop->pos[2] - currentplayer->pos[2]);
            spots[count].distance = sqrtf(dx * dx + dz * dz) / 50.0f;
            spots[count].angle = atan2f(dz, dx) - heading;
            if (curgameparms[20] & 1)
                spots[count].colour = chrinfo[count].colour;
            else
                spots[count].colour = teamdata[0].col;
        }
        count++;
    } while (count < lvnumplayers + numactivechars);
    if (curgameparms[18] == 1 || curgameparms[18] == 5) {
        for (i = 0; i < numPickupBags; i++) {
            RadarProp *prop = bagspawn[i].prop;
            if (prop->flags & 1) {
                RADAR_SPOT(prop, (tickframenum & 16) ? 0x7f7f7f80 : 0);
                count++;
            }
        }
    }
    if (curgameparms[18] == 4 && escort.prop) {
        RADAR_SPOT(escort.prop, (tickframenum & 16) ? 0x7f7f7f80 : 0);
        count++;
    }
    rx = window.xwide ? 40.0f : 50.0f;
    ry = rx * 0.5f;
    cx = (window.x1 - 8) - rx;
    cy = (window.y0 + 4) + ry;
    for (i = 0, heading = 0.0f; i < 17; i++, heading += 22.5f) {
        int phase = (int)(heading * 3.14159274f / 180.0f * 325.94931f + 0.5f);
        float sine = g_SinTable[phase & 2047];
        float cosine = g_SinTable[(phase + 512) & 2047];
        if (i == 16) {
            *(RadarPair *)out = pairs[0];
        } else {
            *out++ = 0x64007f;
            *out++ = cx;
            *out++ = cy;
            *out++ = 0x640000;
            *out++ = cx + cosine * rx;
            *out++ = cy - sine * ry;
        }
    }
    dlDrawTriangleStrip((HudVertex *)pairs, 34, 0);
    dlSelectTextureKick(txspot);
    dlTextureRectangle(cx - 2, cy - 1, cx + 2, cy + 1, 0, 0, 80, 80, 0x7f7f7f80);
    for (i = 0; i < count; i++) {
        u32 colour = spots[i].colour;
        if (colour) {
            int phase;
            float x, y;
            if (spots[i].distance >= 1.0f) {
                spots[i].distance = 1.0f;
                colour = 0x5050507f;
            }
            phase = (int)(spots[i].angle * 325.94931f + 0.5f);
            x = cx - g_SinTable[(phase + 512) & 2047] * spots[i].distance * rx;
            y = cy + g_SinTable[phase & 2047] * spots[i].distance * ry;
            dlTextureRectangleFloat(x - 2, y - 1, x + 2, y + 1, 0, 0, 80, 80, colour);
        }
    }
    return ry + ry;
}
#undef RADAR_SPOT

/**
 * Draws the pain flash as a textured ring from the window centre out past the edges.
 * @behavior Builds 38 vertices for two ellipses, transparent inside and colour outside, with
 *   texture coordinates turned by bludangle. Draws them as a triangle strip with txblood under
 *   dither mode 2, then restores the dither mode.
 * @param colour Packed RGBA colour of the outer ring; the inner ring uses alpha 0.
 */
void hudPainGfx(u32 colour)
{
    HudVertex verts[38];

    u32 col = colour;
    register HudWindow *win __asm__("$6") = &window;
    float cy = win->yc;
    float width = win->w;
    float cx = win->xc;
    float scale = 0.75f;
    int h = win->h;
    register int half __asm__("$5") = h / 2;
    int quarter = h / 4;
    float iy = quarter;
    float ix = half;
    float rx = width * scale;
    float height = h;
    float ry = height * scale;
    u32 mask = 0xffffff00;
    float a = 0.0f, b = bludangle;
    u32 clear = col & mask;
    int i;
    int old;
    HudVertex *p = verts;
    int *xy;
    for (i = 0, xy = &verts[0].x; i < 19; i++, a += 20.0f) {
        int angle = (int)(a * 3.14159274f / 180.0f * 325.94931f + 0.5f);
        int phase = (int)(b * 3.14159274f / 180.0f * 325.94931f + 0.5f);
        float c = g_SinTable[(angle + 512) & 2047];
        int x = cx + c * ix;
        float s = g_SinTable[angle & 2047];
        int y = cy - s * iy;
        register int u __asm__("$3") = g_SinTable[(phase + 512) & 2047] * 64.0f + s * 16.0f;
        register int v __asm__("$2") = g_SinTable[phase & 2047] * 64.0f + c * 16.0f;

        b += 20.0f;
        p[0].col = clear;
        xy[0] = x;
        xy[1] = y;
        xy[2] = (x + u + 1024) << 2;
        xy[3] = (y + v + 1024) << 3;
        xy[4] = col;
        xy[5] = x = cx + c * rx;
        xy[6] = y = cy - s * ry;
        u = (u >> 1) + 1024;
        xy[7] = (x + u) << 2;
        v = (v >> 1) + 1024;
        p[1].v = (y + v) << 3;
        xy += 10;
        {
            /* Close both rings with the first pair of positions. */
            int *end;
            __asm__("addiu %0,%1,28" : "=r"(end) : "r"(xy));
            p += 2;
            if (i == 18) {
                int x0 = verts[0].x;
                register int y0 __asm__("$3");
                __asm__ volatile("sw %1,-68(%0)" : : "r"(end), "r"(x0) : "memory");
                y0 = verts[0].y;
                __asm__ volatile("sw %1,-64(%0)" : : "r"(end), "r"(y0) : "memory");
                x0 = verts[1].x;
                __asm__ volatile("sw %1,-48(%0)" : : "r"(end), "r"(x0) : "memory");
                y0 = verts[1].y;
                __asm__ volatile("sw %1,-44(%0)" : : "r"(end), "r"(y0) : "memory");
            }
        }
    }
    dlSelectTextureKick(txblood);
    old = dlSetDitherMatrix(2);
    
    {
        int count;
        int mode;
        __asm__("li %0,38\n\tli %1,1" : "=r"(count), "=r"(mode) : "r"(old) : "$4");
        dlDrawTriangleStrip(verts, count, mode);
    }
    dlSetDitherMatrix(old);
}
/**
 * Draws a framed meter with a filled span and an optional flashing section.
 * @behavior Draws the frame, fills up to startFrac with col, then, if flash is positive and endFrac
 *   lies further, fills that section in a grey of the flash level. Fills the remainder dark.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param w Width in pixels.
 * @param h Height in pixels.
 * @param col Packed fill colour.
 * @param startFrac Filled fraction of the width. Not clamped.
 * @param endFrac End of the flash section as a fraction of the width. Not clamped.
 * @param flash_arg Flash level; only the low byte is used, as signed, and values of 0 or less
 *   disable the section.
 */
void hudMeterGfx(int x, int y, int w, int h, u32 col, float startFrac, float endFrac, int flash_arg) {
    i8 flash = (i8)flash_arg;
    int x1 = x + (int)((float)w * startFrac);
    int x2 = x + (int)((float)w * endFrac);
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
int dlSetZB(int);
void dlSetBlend(int);
int gameModeDisplayRank(void);
int gunIsLeftGunVisible(int *, int *);

#define HUD_PROP (((HudPlayerFull *)currentplayer)->prop)
#define HUD_DATA ((int *)HUD_PROP->data)
#define HUD_GUN(offset) ((int *)currentplayer + (offset) / 4)
#define HUD_HEALTH(prop) (*(float *)((char *)(prop) + 520))
#define HUD_RGBA(c) (((u32)(c)[0] << 24) | (c)[3] | (((c)[2] << 8) | ((c)[1] << 16)))

/**
 * Draws the whole HUD of the current player for the frame.
 * @behavior Does nothing on level 6 or outside game state 3. Draws the pain flash while front[5] is
 *   0. With flag 0x2000 it only adds the blinking pause text (player 0); otherwise, while front[5]
 *   is 0, it draws timers, scores, bag, messages, meters, radar, ammo, mines and mode extras.
 *   Updates the pain fields of hudparms and flashcount. Restores font and depth mode, not blend.
 */
void hudGfx(void)
{
    HudParms *hp = &hudparms[currentplayer->id];
    int font, zb;
    register int *menu __asm__("$3");
    if (lvlevelnum == 6 || gamestate != 3)
        return;
    font = textSelect(ilinkGetNumLocalPlayers() >= 3);
    zb = dlSetZB(0);
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    menu = front;
    if (!menu[5] && hp->painTimer) {
        int colour[4];
        int limit = HUD_TIMER_TICKS / 2;
        int value = limit;
        register int within __asm__("$4") = hp->painTimer < HUD_TIMER_TICKS / 2 + 1;
        if (within)
            value = hp->painTimer;
        colour[0] = 127;
        colour[1] = 20;
        colour[2] = 10;
        if (hp->painTimer == HUD_TIMER_TICKS) {
            colour[0] = 63;
            colour[2] = 20;
        }
        colour[3] = (value * 160 / (HUD_TIMER_TICKS / 2)) & 255;
        hudPainGfx(HUD_RGBA(colour));
    }
    if (hp->painTimer) {
        if (hp->lastPain < hp->painTimer) {
            hp->lastPain = hp->painTimer;
            hp->flash = 127;
        } else if (hp->flash > 0) {
            hp->flash--;
        }
    } else {
        hp->flash = -1;
        hp->lastPain = hp->painTimer;
        hp->health = HUD_HEALTH(HUD_PROP);
    }
    if (curgameparms[20] & 0x2000) {
        if (!currentplayer->id) {
            int previous = textSelect(2);
            int x = 32 >> window.xwide;
            flashcount = (flashcount + updateframesi) % (HUD_TIMER_TICKS / 10);
            if (flashcount < HUD_TIMER_TICKS / 20) {
#ifdef VERSION_US_1_1
                textOutline(x, 22, pausedText, 0x40787880, 0x5080);
#else
                textOutline(x, 22, languages[cur_language][815], 0x40787880, 0x5080);
#endif
            }
            textSelect(previous);
        }
    } else if (!front[5]) {
        int y = window.y0 + (window.ywide ? 14 : 26);
        if ((curgameparms[20] & 0x20) && getChallengeTimeLeft()) {
            hudChallengeTimeLeftGfx(y);
            y += 22 + (2 >> window.ywide);
        }
        if (gameModeDisplayRank()) {
            int time = hp->scoretime;
            int offset = 0;
            int width = hudScoreWidth() + 4;
            if (time) {
                if (time < 32)
                    offset = time * width / 32;
                else if (time >= hp->scoreval - 32)
                    offset = (hp->scoreval - time) * width / 32;
                else
                    offset = width;
            }
            if (offset > 0)
                hudScoreGfx(HUD_DATA, y, offset - width);
            if (curgameparms[18] == 6)
                hudLSScoreGfx((int)HUD_DATA, y, offset);
            else
                hudRankGfx(HUD_DATA, y, offset);
            y += 22 + (2 >> window.ywide);
        }
        if ((curgameparms[20] & 0x20) && hudChallengeScoreGfx(y))
            y += 22 + (2 >> window.ywide);
        hudBagIconGfx(y);
        if (hp->flashTimer) {
            int dither = dlSetDitherMatrix(2);
            int alpha = (hp->flashTimer * 128 / (HUD_TIMER_TICKS * 3 / 10)) & 255;
            u32 fg = 0x407f7f00 | alpha;
            u32 outline = 0x5000 | alpha;
            int previous = textSelect(ilinkGetNumLocalPlayers() >= 3 ? 1 : 2);
            int width = textWidth((char *)hp);
            textOutline(window.xc - width / 2, window.y1 - window.h / 4, (char *)hp,
                        fg, outline);
            textSelect(previous);
            dlSetDitherMatrix(dither);
        }
        hudMessageDraw(currentplayer->id);
        if (currentplayer->deathState != 4) {
            int height = 8 >> window.ywide;
            int width = 160 >> window.xwide;
            int x = window.x0 + (32 >> window.xwide);
            int top = window.y0;
            int meters = top + height;
            int bottom = top;
            float value = ((float *)HUD_DATA)[3];
            u8 colour[4];
            colour[0] = 0;
            colour[1] = 50 + (int)(value * 50.0f);
            colour[2] = 100;
            colour[3] = 96;
            if (hp->painTimer)
                colour[3] = 159;
            hudMeterGfx(x, meters, width, height, HUD_RGBA(colour), value, value, 127);
            meters += 1 + height;
            value = HUD_HEALTH(HUD_PROP);
            if (value < 0.5f) {
                colour[0] = 127;
                colour[1] = (int)(value * 127);
            } else {
                colour[0] = (int)(127 - value * 127);
                colour[1] = 127;
            }
            colour[2] = (int)(30 - value * 30);
            colour[3] = 96;
            if (hp->lastPain)
                colour[3] = 127;
            hudMeterGfx(x, meters, width, height, HUD_RGBA(colour), value, hp->health, (i8)hp->flash);
            if (curgameparms[20] & 2)
                bottom += hudRadarGfx();
            if (gunIsLeftGunVisible(HUD_GUN(408), HUD_DATA + 67))
                hudAmmoGfx(HUD_DATA + 67, (int)HUD_GUN(408), window.x0 + (window.xwide ? 60 : 80));
            if (*HUD_GUN(600))
                hudAmmoGfx(HUD_DATA + 94, (int)HUD_GUN(600), window.x1 - (window.xwide ? 60 : 80));
            hudMinesGfx(HUD_PROP, bottom + 3);
        }
        switch (curgameparms[18]) {
        case 6:
            hudBaseGfx();
            break;
        case 4:
            if (escort.prop) {
                int x, top;
                register int left = window.x0;
                register int offset;
                if (lvnumplayers < 3 ? (offset = left + 1) : left)
                    x = window.xc - 70;
                else
                    x = (32 >> window.xwide) + 62;
                top = window.y0 + (window.ywide ? 14 : 26);
#ifdef VERSION_US_1_1
                drawTitleBox((int)escortText, x, top, -1, 9, teamdata[0].col);
#else
                drawTitleBox((int)languages[cur_language][808], x, top, -1, 9, teamdata[0].col);
#endif
                hudAmountBarGfx(x, top + 9, 140, 8, HUD_HEALTH(escort.prop));
            }
            break;
        }
    }
    textSelect(font);
    dlSetZB(zb);
}
#undef HUD_PROP
#undef HUD_DATA
#undef HUD_GUN
#undef HUD_HEALTH
#undef HUD_RGBA


/**
 * Ends the HUD of a level; there is nothing to release.
 * @behavior Does nothing.
 */
void hudEnd(void) {
}

/* HUD state of each player. */
HudParms hudparms[4] __attribute__((section(".data"))) = { { { 0 } } };
