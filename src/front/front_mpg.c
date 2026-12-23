/* TimeSplitters (USA) v2.00, front/front_mpg.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

typedef struct {
    void *tick;
    void *draw;
    u16 firstbox;
    u16 unkA;
    int unkc;
    int unk10;
    int x;
    int y;
    int w;
    int h;
    int closing;
} PageDef40;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 id;
    u16 flags;
    void *gfx;
    void *data;
    int unk14;
} Box;

typedef struct {
    void *text;
    u16 unk4;
    u16 flags;
    u16 id;
    u16 itemflags;
    void *data;
    u16 dir[4];
    int unk18;
    int unk1c;
} MenuItem;

typedef struct {
    u16 w;
    u16 h;
    u16 id;
    u16 unk6;
    u16 flags;
    u16 cur_sel;
    u8 cur[4];
} MenuBox;

typedef struct {
    int count;
    u16 x;
    u16 y;
    int unk8;
    int unkc;
} MenuDef;

typedef struct {
    PageDef40 *def;
    u16 cur;
    u16 unk6;
    void *boxes;
    int numboxes;
} PageInfo;

typedef struct {
    int unk0;
    PageInfo *pages;
    int unk8;
    int flags;
    int joyhold;
    int numpages;
    int pad18[4];
    int unk28;
} FrontState;

typedef struct {
    u8 pad[1024];
    int (*func)(int);
    int colour;
    int arg;
    int state;
} MsgBox;

typedef struct {
    int step;
    int min;
    int max;
    u32 flags;
} GvVal;

typedef struct {
    char *title;
    void *def;
} MTreeEntry;

typedef struct {
    int unk0;
    int unk4;
    int playerFlags[4];
    int messageTimer;
    int gamemode;
    int story_lvl;
    int pad24[2];
    int challenge;
    int unk30;
    int demotimer;
    int unk38;
    u8 allowedteams[4];
} MpgState;

typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int p0 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int p1 : 9;
} GsDisplay;

typedef struct {
    unsigned long pmode;
    unsigned long smode2;
    unsigned long dispfb;
    GsDisplay display;
    unsigned long bgcolor;
} GsDispEnv;

typedef struct {
    GsDispEnv disp[2];
} DispDB;

typedef struct {
    int unk0;
    u8 text[256];
} SplitMsg;

typedef struct {
    u8 pad0[4];
    s16 id;
    u8 pad6[2966];
    float angle;
} CharData;

typedef struct {
    int pad[3];
    int mode;
} FrontAnimState;

typedef struct {
    int id;
    u8 pad4[84];
    FrontAnimState *state;
    int *parts;
    int anim;
    float frame;
    u8 pad68[24];
    float offset[3];
    float speed;
    u8 pad90[148];
    u16 bits;
} FrontAnimOb;

typedef struct {
    u8 pad0[12];
    int owner;
    u32 flags;
    u8 pad14[12];
    FrontAnimOb *ob;
    u8 pad24[12];
    float x, y, z;
    u8 pad3c[16];
    float heading;
    int unk50;
    float angle;
    u8 pad58[256];
    int unk158;
    int unk15c;
    CharData *chr;
#ifdef VERSION_US_1_1
    u8 pad164[204];
#else
    u8 pad164[220];
#endif
    int player;
} CharProp;

typedef struct {
    int x;
    int w;
    int centerX;
    int padc[2];
    int y;
    int h;
    int pad1c[15];
    int xwide, ywide;
} WindowInfo;

typedef struct {
    char pad0[8];
    int cur;
    int width;
} FontInfo;

typedef struct {
#ifdef VERSION_US_1_1
    char *title;
#else
    s16 title_idx;
    s16 pad2;
#endif
    int level, mode, flags;
    u8 pad10[32];
    int *chrs;
    u8 pad34[8];
#ifdef VERSION_US_1_1
    char *name;
#else
    s16 name_idx;
#endif
} ChallengeSetup;

typedef struct {
#ifdef VERSION_US_1_1
    char *name;
    u8 pad[16];
#else
    s16 name_idx, long_idx;
    u8 pad[12];
#endif
    int gender;
    u8 tail[24];
} ChrDef;

typedef struct {
#ifdef VERSION_US_1_1
    int id;
    int unk2;
    u16 unk4;
    u16 unk6;
#else
    s16 id;
    s16 unk2;
    s16 unk4;
    s16 unk6;
#endif
} StoryEntry;

extern FrontState *front;
extern MsgBox msgboxes[];
extern PageDef40 zoomboxes[];
extern int menuitem_fgcol;
extern int menuitem_bgcol;
extern ChrDef chrs[];
extern MTreeEntry mtree[];
extern int mtreepos;
extern u16 tofocus[4];
extern char mtreetitle[];
#ifdef VERSION_EU
extern u8 state__003ca130[4];
#define mpg_state state__003ca130
#elif defined(VERSION_US_1_1)
extern u8 state[4];
#define mpg_state state
#else
extern u8 state__003aff28[4];
#define mpg_state state__003aff28
#endif
extern SplitMsg splitmsgs[];
typedef struct {
    int value;
    u8 pad[20];
    char *units;
    u8 pad1c[12];
} FrontGameVar;

typedef struct {
    int chr;
    int team;
    int pad8;
    int active;
} ChrSelSlot;

extern FrontGameVar gv_weaponset;
extern FrontGameVar gv_chrset;
extern FrontGameVar gv_teamplay;
extern FrontGameVar gv_friendfire;
extern FrontGameVar gv_dispradar;
extern FrontGameVar gv_timelimit;
extern FrontGameVar gv_killlimit;
extern FrontGameVar gv_scoremethod;
extern FrontGameVar gv_scorelimit;
extern FrontGameVar gv_oneshotkill;
typedef struct {
    int opts[8];
} GmOptions;

extern ChrSelSlot chrsel[];
extern GmOptions gmoptions[];
extern int gunpresets[][5];
extern int gunzpack[];
extern int so_player;
void windowSet(int x, int y, int w, int h);
void windowGfx(void);
void drawLittleGuys(void);
void splitMessageDraw(int idx);
extern WindowInfo window;
extern u8 fontflags;
extern FontInfo *curfont;
extern char **languages[];
extern int cur_language;
extern MpgState mpg;
extern u32 selectedcheats;
extern u32 tickframenum;
extern int frontmpg_numplayers;
typedef struct {
    int players, localPlayers, bots, teamCount;
    u8 teams[5], chr[14], team[14], skill[14], pad3f;
    int level, challenge, mode, difficulty, flags, pad54;
    int time, kills, score;
    int pad64[3];
} GameParams;
extern GameParams gameparms;
extern StoryEntry storydata[];
extern PageDef40 characterselect_page;
extern PageDef40 storychr_page;
extern PageDef40 challengechr_page;
extern PageDef40 gametype_page;
extern PageDef40 arcadeoptions_page;
extern PageDef40 signon_page;
extern PageDef40 nplayers_page;
extern PageDef40 signonplr_page;
extern PageDef40 goodies_page;
extern PageDef40 cheats_page;
extern PageDef40 statsupdate_page;
extern u8 signondelete;
extern u8 signonmessage;
extern int sozoomframes;
extern int sozoomstarted;
extern int sozoomfrom[4];

typedef struct {
    int slot;
    int fileid;
} MpgSignonInfo;

extern MpgSignonInfo signoninfo[];
void soZoomGfx(void);
#ifdef VERSION_EU
extern PageDef40 story_page __asm__("story_page__003551a0");
extern PageDef40 challenge_page __asm__("challenge_page__00355250");
#elif defined(VERSION_US_1_1)
extern PageDef40 story_page __asm__("story_page__00349c00");
extern PageDef40 challenge_page __asm__("challenge_page__00349cb0");
#else
extern PageDef40 story_page __asm__("story_page__00354e08");
extern PageDef40 challenge_page __asm__("challenge_page__00354eb8");
#endif
extern PageDef40 chrplayer_page;
extern PageDef40 storychrsel_page;
extern GvVal gv_dispx;
extern MenuDef story_menu;
extern MenuItem i0440[];
extern MenuDef challenge_menu;
extern MenuItem i0700[];

void zoomboxGfx(int idx);
void zoomboxTick(int idx);
void guiDrawFormattedText(MsgBox *mb, int x, int y, int align, int col, int maxw);
int joyNewBut(int pad);
int soundStart(int id, int);
void joyClearAll(int arg);
MenuItem *menuitem(MenuDef *m, u16 id);
MenuBox *isinlist(MenuDef *m, u16 id);
void gvSetValue(GvVal *gv, int val);
void menuitemSelect(MenuDef *m, u16 id);
void pageOut(void);
void actingsoundStop(int idx);
void frontfxPreload(void);
void guiPreload(void);
void zoomboxPreload(void);
void propAddPreLoad(int prop);
void mmfilePreloadBuiltinMaps(void);
char *strcat(char *dst, const char *src);
char *strcpy(char *dst, const char *src);
char *vafmt(char *fmt, ...);
extern int frontmpg_numplayers;
extern char dialogTitle[] __asm__("sDialogTitle.187");
extern char playerDialogTitleFormat[];
extern char playerSignOnFormat[];
extern char signOnMessage[] __asm__("sDialogMessage.191");
extern char badLoadFormat[];
extern char *signOnMessageCall(int player, const char *message) __asm__("GetPlayerSignOnMessage");
char *mcseqSlotGetLongName(void);
void mcseqMessage(int flags, const char *message, const char *prompt);
#ifdef VERSION_US_1_1
extern char badLoadPrompt[];
extern char goodieContinueText[];
#endif
typedef struct {
    int values[4];
} WeaponSetUnlock;
extern const WeaponSetUnlock weaponSetUnlock;
int unlockedEx(WeaponSetUnlock *def, int mode);
extern DispDB db;
extern int *mmtempbuffer;
extern u32 unlockedcheats;
extern u8 soupstate;
extern int actingsound[];
extern int fxCameraFlash[];
extern float fxCameraFlashScalar[];
extern int goodies_cheats;
extern int goodies_levels;
extern int goodies_botsets;
extern u8 goodies_misc;
extern int goodiemsgtimer;
extern char *goodiemsg;
extern u32 goodies_availablechrs[3];
extern u32 goodies_playablechrs[3];
extern FrontState *front;
extern u8 characterorder[64];
extern u8 curdemo;
extern int chrpresets[];
extern signed char custombotsets[3][10];
extern FrontGameVar gv_cheats[];
extern u32 selectedcheats;

void frontSet(int plr);
int joyBut(int pad);
void demoStart(int n);
int chrAvail(int chr);
int chrPlayable(int chr);

void *mmfileGetInfo(void *buf);
void soundDelayStop(int id);
int weaponsetAvail(int set);
int challengeModeAvail(void);
int levelAvail(int lvl);
int botsetAvail(int set);
int selectableTeam(int team);
int goodiesGetLevels(void);
int goodiesGetBotSets(void);
void goodiesGetAvailableChrs(u8 *buf);
void goodiesGetPlayableChrs(u8 *buf);
char *getNextGoodieString(void);
void splitMessageClear(int idx);
void frontPageSet(int idx, void *def);
void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, u32 col);
int textHeight(char *s);
void SetWindow(int a, int b, int c);
void frontGfx(void);
void frontTick(void);
int signonGet(int idx);

typedef struct {
    u8 name[32];
    int prefs[24];
    u8 pad80[2936 - 128];
} MpgSignon;

extern MpgSignon *signonarray;
void fxSelectCharGfx(void);
extern void drawCharNameCall(PageInfo *page, u16 id, char *name, int selected) __asm__("drawCharName");
void pageIn(PageInfo *page);
int textSelect(int idx);
int dlSetBlend(int mode);
void dlSetClip(int x, int y, int w, int h);
void frontfxGfx(int mode);
int frontfxFinished(int a);
int dlSetDitherMatrix(int m);
Box *frontGetBox(PageInfo *page, u16 id);
void guiHGradient(int x1, int y1, int x2, int y2, u32 col, int, int);
void textOutline(int x, int y, char *s, u32 col, int flags);
u32 cheatsStory(void);
u32 cheatsArcade(void);
int textWidth(char *s);
void menuitemHighlight(PageInfo *page);
void pageSet(void *title, void *def);
void pageSetTitle(void *title);
void makemtreeTitle(void);
void musicSetFrontEndVolume(void);
void resetchrprops(void);
void *memset(void *dst, int c, unsigned int n);
void frontfxTick(int a);
int storyDifficultyAvail(int lvl, int diff);
int levelAvailSTORY(int id, int coop);
void setStates(int s);
int std_menumake(void *boxes, MenuDef *m);
ChallengeSetup *challengeGetSetupNum(int num);
int challengeAvail(int num);
int *settingsGet(void);
void mcseqUnvalidateCards(void);
void signonLoadRetry(void *p);
void drawBotSet(int x, int y);
void guiDrawImage(int img, u32 col, float x, float y);
extern u8 flashalpha;
void splitpageDraw(PageInfo *page, PageDef40 *def);
void strncpy(char *dst, const char *src, int n);
__asm__(".include \"asm/data/front/front_mpg.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata,\"a\",@progbits\n.set playerDialogTitleFormat, . + 0x30\n.set playerSignOnFormat, . + 0x40\n.set weaponSetUnlock, . + 0x508\n.set badLoadFormat, . + 0x90\n.set badLoadPrompt, . + 0xd8\n.set signonLoadTitle, . + 0x50\n.set signonPath, . + 0x60\n.set storyDiffUnlock, . + 0xe20\n.set s_audiovideo, . + 0x938\n.popsection");
#else
__asm__(".pushsection .rodata,\"a\",@progbits\n.set playerDialogTitleFormat, .\n.set playerSignOnFormat, . + 0x10\n.set weaponSetUnlock, . + 0x230\n.set badLoadFormat, . + 0x50\n.set signonPath, . + 0x20\n.set storyDiffUnlock, . + 0x498\n.popsection");
#endif
#ifdef VERSION_US_1_1
extern char s_cheats_on[];
extern char s_cheats_menu[];
extern char s_select[];
extern char s_select_level[];
extern char s_select_challenge[];
extern char s_story[];
__asm__(
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"s_cheats_on:\n"
	"\t.asciz \"CHEATS ON\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.0010_0020.s\"\n"
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"s_cheats_menu:\n"
	"\t.asciz \"^1 Cheats Menu\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.0030_0160.s\"\n"
);
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0000_0080.s\"");
#endif

#ifdef VERSION_US_1_1
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set goodieContinueText, . + 0x5c\n.set signonLoadingText, . + 0xc\n.set s_bots, . + 0x34\n.set s_nobots, . + 0x3c\n.popsection");
__asm__(
	".include \"asm/data/front/front_mpg.c.0/sdata.0000_00cc.s\"\n"
	"\t.pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
"s_story:\n"
	"\t.asciz \"STORY\"\n"
	"\t.p2align 2\n"
	"\t.popsection\n"
	".include \"asm/data/front/front_mpg.c.0/sdata.00d4_0174.s\"\n"
);
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/sdata.s\"");
#endif
__asm__(".include \"asm/data/front/front_mpg.c.0/sbss.s\"");
__asm__(".include \"asm/data/front/front_mpg.c.0/bss.s\"");

/**
 * Sets the multiplayer setup state of all four players.
 *
 * @param s State value.
 */
void setStates(int s) {
    memset(mpg_state, (unsigned char)s, 4);
}
/**
 * Rebuilds the menu path title from the titles on the menu tree stack.
 */
void makemtreeTitle(void) {
    char *t = mtreetitle;
    int i;
    t[0] = '\0';
    i = mtreepos;
    do {
        if (mtree[i].title != 0) {
            strcat(t, mtree[i].title);
        }
        i++;
    } while (i <= mtreepos);
}
/**
 * Resets the menu tree stack to its root.
 */
void pageRoot(void) {
    mtreepos = 0;
}
/**
 * Leaves a page, stops the acting sounds and pops the menu tree.
 */
void pageOut(void) {
    int i;
    for (i = 0; i < 4; i++) {
        actingsoundStop(i);
    }
    mtreepos--;
    if (mtreepos >= 0) {
        frontPageSet(0, mtree[mtreepos].def);
    } else {
        mtreepos = -1;
    }
    soundStart(142, 0);
}
/**
 * Enters a page, pushes it on the menu tree and plays the select sound.
 *
 * @param page Page being entered.
 */
void pageIn(PageInfo *page) {
    mtreepos++;
    mtree[mtreepos].title = 0;
    page->def->firstbox = page->cur;
    soundStart(143, 0);
}
/**
 * Sets the title of the current menu tree level.
 *
 * @param title Title text.
 */
void pageSetTitle(void *title) {
    mtree[mtreepos].title = title;
    makemtreeTitle();
}
/**
 * Sets the definition and title of the current menu tree level.
 *
 * @param title Title text.
 * @param def Definition of the page.
 */
void pageSet(void *title, void *def) {
    mtree[mtreepos].def = def;
    pageSetTitle(title);
}
#ifdef VERSION_EU
static void menutick(PageInfo *page, MenuDef *m) __asm__("menutick__00230558");
#elif defined(VERSION_US_1_1)
static void menutick(PageInfo *page, MenuDef *m) __asm__("menutick__0022f2b0");
#else
static void menutick(PageInfo *page, MenuDef *m) __asm__("menutick__00230238");
#endif
/**
 * Tick of a menu page that moves between items and edits their values.
 *
 * @param page Page being ticked.
 * @param m Menu definition of the page.
 */
static void menutick(PageInfo *page, MenuDef *m) {
    MenuItem *mi;
    MenuBox *box;
    int dir;
    if (!page->cur) return;
    mi = menuitem(m, page->cur);
    if (mi) {
        for (dir = 0; dir < 4; dir++) {
            if (front->flags & (4 << dir)) {
                if (mi->dir[dir]) {
                    do {
                        page->cur = mi->dir[dir];
                        mi = menuitem(m, page->cur);
                    } while ((mi->itemflags & 0x4000) && mi->dir[dir]);
                    soundStart(140, 0);
                    front->flags &= ~0x3c;
                    break;
                }
            }
        }
        box = isinlist(m, page->cur);
        if (box) {
            u8 *curs = box->cur;
            MenuItem *items = (MenuItem *)(box + 1);
            int idx = mi - items;
            int diff = idx - curs[front->unk0];
            if (diff <= 0) {
                int nv = idx - 1;
                curs[front->unk0] = (nv >= 0) ? nv : 0;
            } else if (diff >= box->h - 1) {
                curs[front->unk0] = (idx - (u8)box->h) + 2;
            }
            if (idx >= box->w - 1) {
                curs[front->unk0] = (u8)box->w - (u8)box->h;
            }
        }
        if ((front->flags & 0x30) && (mi->itemflags & 4)) {
            if (!(mi->itemflags & 0x40)) {
                int step = front->joyhold;
                if (((GvVal *)mi->data)->flags & 2) {
                    step *= 655;
                }
                step >>= 5;
                if (step) {
                    soundStart(141, 0);
                    gvSetValue((GvVal *)mi->data, ((GvVal *)mi->data)->step + step);
                    return;
                }
            } else {
                soundStart(142, 0);
            }
        }
        if (joyNewBut(front->unk0) & 0x40) {
            box = isinlist(m, page->cur);
            if (box && (box->flags & 1)) {
                if (!(mi->itemflags & 0x40)) {
                    menuitemSelect(m, page->cur);
                    box->cur_sel = page->cur;
                    soundStart(142, 0);
                    return;
                }
                front->flags &= ~0x3c;
            }
        }
        if (joyNewBut(front->unk0) & 0x40) {
            box = isinlist(m, page->cur);
            if (box && (box->flags & 1)) {
                if (!(mi->itemflags & 0x40)) {
                    menuitemSelect(m, page->cur);
                    box->cur_sel = page->cur;
                    soundStart(142, 0);
                    return;
                } else {
                    soundStart(142, 0);
                }
            } else if (mi->itemflags & 1) {
                if (!(mi->itemflags & 0x40)) {
                    if (mi->id != 0x8000) {
                        frontPageSet(0, mi->data);
                        pageIn(page);
                    } else {
                        pageOut();
                    }
                    return;
                }
                soundStart(142, 0);
            }
        }
    }
    if (!(joyNewBut(front->unk0) & 0x10)) {
        return;
    }
    pageOut();
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

#ifdef VERSION_EU
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__002309a8");
#elif defined(VERSION_US_1_1)
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0022f700");
#else
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__00230688");
#endif
/**
 * Draws the background, border and title of a page.
 *
 * @param page Page being drawn.
 */
static void pagebackgroundGfx(PageInfo *page) {
    int oldtext = textSelect(4);
    int rect[4];
    PageDef40 *def;
    int mode;
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    dlSetClip(window.x, window.y, window.w, window.h);
    if (rect[2] - rect[0] < 240) {
        rect[2] = rect[0] + 240;
    }
    def = page->def;
    mode = (def == &nplayers_page);
    if (def == &gametype_page) {
        mode = 3;
    }
    if (def == &characterselect_page || def == &storychr_page || def == &challengechr_page) {
        mode = 2;
    }
    frontfxGfx((page->def == &goodies_page) ? 4 : mode);
    if (!frontfxFinished(0)) return;
    dlSetDitherMatrix(2);
    if (page->def != &characterselect_page && page->def != &storychr_page && page->def != &signon_page && page->def != &nplayers_page) {
        Box *b = frontGetBox(page, page->cur);
        if (b && b->data && !(((MenuItem *)b->data)->itemflags & 0x8000)) {
            int extra = (((MenuItem *)b->data)->itemflags & 0x100) ? 15 : 11;
            rect[0] = window.x + b->x;
            rect[1] = window.y + b->y + 1;
            rect[2] = window.x + b->x + b->w;
            rect[3] = window.y + b->y + extra - 1;
#ifdef VERSION_US_1_1
            dlSetBlend(3);
            guiHGradient(window.x, rect[1], rect[0] + (b->w >> 1), rect[3], 0x28285040, 0, 128);
            guiHGradient(rect[0] + (b->w >> 1), rect[1], window.w, rect[3], 0x28285040, 128, 0);
            dlSetBlend(2);
#else
            dlSetBlend(2);
            guiHGradient(window.x, rect[1], rect[0] + (b->w >> 1), rect[3], 0x28285040, 0, 128);
            guiHGradient(rect[0] + (b->w >> 1), rect[1], window.w, rect[3], 0x28285040, 128, 0);
            dlSetBlend(1);
#endif
        }
    }
    if (page->def != &characterselect_page && page->def != &storychr_page && page->def != &nplayers_page) {
        if (mtreetitle[0]) {
            int x;
            if (fontflags & 1) {
                x = (curfont->width >> 1) + 12;
            } else {
                x = curfont->width + 12;
            }
            guiHGradient(0, 8, 192, x, 0x000a1480, 128, 0);
            textOutline(32, 10, mtreetitle, 0x40787880, 20608);
        }
        if (mtreepos >= 3) {
            int avail = 0;
            if (mpg.gamemode == 2 && (cheatsStory() & selectedcheats)) {
                avail = 1;
            } else if (mpg.gamemode == 3 && (cheatsArcade() & selectedcheats)) {
                avail = 1;
            }
            if (avail) {
                u32 col = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
                int x;
                char *s;
                fontflags |= 1;
                textSelect(1);
#ifdef VERSION_US_1_1
                s = s_cheats_on;
#else
                s = languages[cur_language][407];
#endif
                x = window.w - 111;
                textOutline(x - (textWidth(s) / 2), 26, s, col, 20608);
                fontflags &= ~1;
            }
        }
    }
    menuitemHighlight(page);
    textSelect(oldtext);
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

/**
 * Starts a message in one of the split screen message slots.
 *
 * @param idx Slot index.
 * @param val Message type or timing value.
 * @param str Text of the message.
 * @note Text is cut to 255 characters.
 */
void splitMessageStart(int idx, int val, const char *str) {
    SplitMsg *m = &splitmsgs[idx];
    strncpy(((char *)m) + 4, str, 256);
    m->unk0 = val;
    (((char *)m) + 4)[255] = 0;
}
/**
 * Clears a split screen message slot.
 *
 * @param idx Slot index.
 */
void splitMessageClear(int idx) {
    splitmsgs[idx].unk0 = 0;
}
/**
 * Draws the message of a split screen slot.
 *
 * @param idx Slot index.
 */
void splitMessageDraw(int idx) {
    SplitMsg *m = &splitmsgs[idx];
    if (m->unk0 != 0) {
#ifdef VERSION_EU
        const int y1 = 72;
        const int y2 = 183;
        const int h = 256;
#else
        const int y1 = 56;
        const int y2 = 167;
        const int h = 224;
#endif
        int b[4];
        b[0] = 80;
        b[1] = y1;
        b[2] = 559;
        b[3] = y2;
        zoomboxDraw(b[0], b[1], b[2], b[3], 10368, 0x7f7f7f80);
        {
            char *s = (char *)m->text;
            guiDrawFormattedText((MsgBox *)s, 0, (h - textHeight(s)) / 2, 1, menuitem_fgcol, menuitem_bgcol);
        }
    }
}
extern int split_joybutton[4] __asm__("joybutton.147");
/**
 * Advances the message of a split screen slot and handles its control markers.
 *
 * @param idx Slot index.
 * @return 1 when the message finished, else 0.
 */
int splitMessageTick(int idx) {
    SplitMsg *m = &splitmsgs[idx];
    int i;
    if (m->unk0 != 0) {
        for (i = 0; m->text[i] != 0; i++) {
            if (m->text[i] == '^') {
                int c = m->text[i + 1];
                if ((unsigned int)(c - '1') < 4) {
                    if (joyNewBut(idx) & split_joybutton[c - '1']) {
                        return c - '0';
                    }
                }
            }
        }
    }
    return 0;
}
typedef struct {
    int player;
    unsigned char pad4[148];
    float pos[3];
    unsigned char pada4[12];
    float forward[3];
    unsigned char padbc[1572];
    u32 *projection, *view, *combined;
} FrontStageCamera;
extern FrontStageCamera *currentplayer;
typedef struct {
    u16 qwc;
    u8 pad, id;
    void *next;
    int tail[2];
} FrontGfxTag;
extern FrontGfxTag *gfxtag;
void *memdbAlloc(int size);
void matrixPerspective(void *m, float aspect, float fovy, float near, float far);
void sceVu0MulMatrix(void *dst, void *a, void *b);
/**
 * Sets the screen window for one player of a split screen layout.
 *
 * @param player Player index.
 * @param players Total number of players.
 * @param draw Non zero to also set the drawing offset.
 * @note The screen height is 256 in eu and 224 in the other versions.
 */
void SetWindow(int player, int players, int draw) {
#ifdef VERSION_EU
    const int height = 256;
    const float aspect = 1.33333325f;
    int top = (mpg.unk4 & 0x100) ? 38 : 0;
#else
    const int height = 224;
    const float aspect = 1.33333333f;
    int top = (mpg.unk4 & 0x100) ? 32 : 0;
#endif
    /* The original frame reserves two rectangles. */
    int bounds[8];
    switch (players) {
    case 1:
        {
            /* Keep the bounds in registers across the stores. */
            register int bottom __asm__("$3") = height - 1;
            __asm__("" : "+r"(bottom));
            __asm__("" : : "r"(bottom), "r"(top), "r"(639));
            bounds[0] = 0;
            bounds[1] = top;
            bounds[2] = 639;
            bounds[3] = bottom;
            windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
        }
        if (draw) windowGfx();
        break;
    case 2:
        if (draw) {
            u32 *p, *matrix;
            bounds[0] = !player ? -240 : 80;
            bounds[1] = -height / 8;
            bounds[2] = bounds[0] + 800;
            bounds[3] = height + height / 8;
            windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
            windowGfx();
            matrixPerspective(currentplayer->projection, aspect, 1.388584f, 0.15f, 1000.0f);
            sceVu0MulMatrix(currentplayer->combined, currentplayer->projection, currentplayer->view);
            p = memdbAlloc(80);
            gfxtag->id = 48;
            *p = 0x6c048000;
            matrix = currentplayer->projection;
            gfxtag->next = p++;
            gfxtag->qwc = 5;
            gfxtag++;
            *p++ = matrix[0];
            *p++ = matrix[1];
            *p++ = matrix[2];
            *p++ = matrix[3];
            *p++ = matrix[4];
            *p++ = matrix[5];
            *p++ = matrix[6];
            *p++ = matrix[7];
            *p++ = matrix[8];
            *p++ = matrix[9];
            *p++ = matrix[10];
            *p++ = matrix[11];
            *p++ = matrix[12];
            *p++ = matrix[13];
            *p++ = matrix[14];
            *p++ = matrix[15];
            *p++ = 0x1400079d;
            *p++ = 0x11000000;
            *p = 0;
        }
        bounds[0] = player & 1 ? 322 : 0;
        bounds[1] = top;
        bounds[2] = bounds[0] + 320;
        bounds[3] = height - 1;
        windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
        break;
    case 3: case 4: {
        int half;
        int space = height - top;
        register int left __asm__("$3") = player & 1 ? 322 : 0;
        half = space >> 1;
        bounds[0] = left;
        bounds[1] = top + (player & 2 ? 1 + half : 0);
        bounds[2] = bounds[0] + (player & 1 ? 319 : 317);
        bounds[3] = bounds[1] + half - (player & 2 ? 0 : 1);
        windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
        if (draw) windowGfx();
        break;
    }
    }
    window.ywide = window.xwide = frontmpg_numplayers >= 2;
    if (draw) {
        if (players != 2) dlSetClip(window.x, window.y, window.w, window.h);
        else dlSetClip(bounds[0], top, bounds[2], height - 1);
    }
}

/**
 * Draws the pages of the secondary players in their own windows.
 *
 * @param page Page being drawn.
 * @param def Page definition.
 */
void splitpageDraw(PageInfo *page, PageDef40 *def) {
    int i;
    for (i = 1; i < frontmpg_numplayers; i++) {
        frontSet(i);
        SetWindow(i, frontmpg_numplayers, 1);
        frontGfx();
    }
    frontSet(0);
    SetWindow(0, frontmpg_numplayers, 1);
    if (def->draw != 0) {
        ((void (*)(PageInfo *))def->draw)(page);
    }
}
/**
 * Ticks the pages of the secondary players and keeps the title bar flag in sync.
 *
 * @param page Page being ticked.
 * @param def Page definition.
 */
void splitpageTick(PageInfo *page, PageDef40 *def) {
    int i;
    mpg.unk4 &= ~0x100;
    if (mtree[mtreepos].title != 0) {
        mpg.unk4 |= 0x100;
    }
    frontSet(0);
    SetWindow(0, frontmpg_numplayers, 0);
    ((void (*)(PageInfo *))def->tick)(page);
    for (i = 1; i < frontmpg_numplayers; i++) {
        frontSet(i);
        SetWindow(i, frontmpg_numplayers, 0);
        frontTick();
    }
    frontSet(0);
}
/**
 * Prepares the secondary players for a split page.
 *
 * @param def Page definition.
 */
void splitpageInit(void *def) {
    int i;
    for (i = 1; i < frontmpg_numplayers; i++) {
        splitMessageClear(i);
        tofocus[i] = 0;
        frontSet(i);
        frontPageSet(0, def);
        front->flags &= ~3;
    }
    frontSet(0);
}
/**
 * Applies the horizontal display offset option to both display buffers.
 *
 * @param val Option value.
 */
void displayoffsetx_onchange(int *val) {
    db.disp[0].display.DX = (*val * 4 + 676) & 0xffc;
    db.disp[1].display.DX = db.disp[0].display.DX;
}
/**
 * Applies a change of the music volume option.
 */
void musicvolume_onchange(void) {
    musicSetFrontEndVolume();
}
/**
 * Gets the text of the cheats menu item.
 *
 * @param idx Selector, 0 for none.
 * @return Text of the entry.
 */
char *cheatOption(int idx) {
    if (idx != 0) {
#ifdef VERSION_US_1_1
        return s_cheats_menu;
#else
        return languages[cur_language][134];
#endif
    }
    return 0;
}
#ifdef VERSION_EU
int messageGetState(int idx) __asm__("messageGetState__002315e0");
#elif defined(VERSION_US_1_1)
int messageGetState(int idx) __asm__("messageGetState__00230308");
#else
int messageGetState(int idx) __asm__("messageGetState__002312c0");
#endif
/**
 * Gets the state of a message box.
 *
 * @param idx Message box index.
 * @return State value, non zero once the box is done.
 */
int messageGetState(int idx) {
    return msgboxes[idx].state;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

#ifdef VERSION_EU
void message_pageDraw(void) __asm__("message_pageDraw__00231600");
#elif defined(VERSION_US_1_1)
void message_pageDraw(void) __asm__("message_pageDraw__00230328");
#else
void message_pageDraw(void) __asm__("message_pageDraw__002312e0");
#endif
/**
 * Draws the message box page.
 */
void message_pageDraw(void) {
    MsgBox *mb = &msgboxes[front->unk0];
    zoomboxGfx(front->unk0);
    if (zoomboxes[front->unk0].closing == 0) {
        guiDrawFormattedText(mb, zoomboxes[front->unk0].x + (zoomboxes[front->unk0].w / 2), zoomboxes[front->unk0].y + 3, 1, mb->colour, menuitem_bgcol);
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

#ifdef VERSION_EU
int defaultmessagetick(int pad) __asm__("defaultmessagetick__002316a8");
#elif defined(VERSION_US_1_1)
int defaultmessagetick(int pad) __asm__("defaultmessagetick__002303d0");
#else
int defaultmessagetick(int pad) __asm__("defaultmessagetick__00231388");
#endif
/**
 * Default message wait that ends on a press of the confirm or cancel buttons.
 *
 * @param pad Controller whose buttons are tested.
 * @return 1 when a button was pressed, else 0.
 */
int defaultmessagetick(int pad) {
    return (unsigned int)(joyNewBut(pad) & 0x50) > 0;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

#ifdef VERSION_EU
void message_pageTick(void) __asm__("message_pageTick__002316d0");
#elif defined(VERSION_US_1_1)
void message_pageTick(void) __asm__("message_pageTick__002303f8");
#else
void message_pageTick(void) __asm__("message_pageTick__002313b0");
#endif
/**
 * Ticks the message box and records whether it is done.
 */
void message_pageTick(void) {
    MsgBox *mb = &msgboxes[front->unk0];
    if (mb->func) {
        mb->state = mb->func(mb->arg);
    } else {
        mb->state = defaultmessagetick(mb->arg);
    }
    if (messageGetState(front->unk0)) {
        soundStart(140, 0);
        front->numpages--;
        joyClearAll(mb->arg);
    } else {
        zoomboxTick(front->unk0);
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

void textSize(int *w, int *h, char *s);
void zoomboxInit(int index, int *rect, int fill);
#ifdef VERSION_US_1_1
extern char message_page__00348878[];
#define MESSAGE_PAGE message_page__00348878
#elif defined(VERSION_EU)
extern char message_page__00353e18[];
#define MESSAGE_PAGE message_page__00353e18
#else
extern char message_page__00353a80[];
#define MESSAGE_PAGE message_page__00353a80
#endif

/**
 * Opens a message box page.
 *
 * @param arg Argument passed to the wait function.
 * @param text Text of the message.
 * @param colour Packed text color.
 * @param func Wait function that returns non zero to close, or null for the default.
 */
void frontStartMessage(int arg, unsigned char *text, int colour, int (*func)(int)) {
    int rect[4];
    int w, h;
    int i = 0;
    MsgBox *mb = &msgboxes[front->unk0];
    while (text[i] && i < 1023) {
        mb->pad[i] = text[i];
        ++i;
    }
    mb->pad[i] = 0;
    mb->func = func;
    mb->colour = colour;
    mb->arg = arg;
    textSize(&w, &h, (char *)text);
    w += 32;
    h += 16;
    rect[0] = window.centerX - w / 2;
    rect[1] = window.pad1c[0] - h / 2;
    rect[2] = rect[0] + w;
    rect[3] = rect[1] + h;
    zoomboxInit(front->unk0, rect, 10368);
    frontPageSet(front->numpages, MESSAGE_PAGE);
}
#undef MESSAGE_PAGE
/**
 * Builds a dialog title with the player number appended in multiplayer.
 *
 * @param player Player index.
 * @param title Base title.
 * @return Title text in a shared buffer.
 */
char *GetPlayerDialogTitle(int player, const char *title) {
    strcpy(dialogTitle, title);
    if (frontmpg_numplayers >= 2) {
#ifdef VERSION_US_1_1
        strcat(dialogTitle, vafmt(playerDialogTitleFormat, player + 1));
#else
        strcat(dialogTitle, vafmt(playerDialogTitleFormat, languages[cur_language][354], player + 1));
#endif
    }
    return dialogTitle;
}
/**
 * Builds a sign on message with the player number added in multiplayer.
 *
 * @param player Player index.
 * @param message Base message.
 * @return Message text in a shared buffer.
 */
char *GetPlayerSignOnMessage(int player, const char *message) {
    char local[256];
    strcpy(local, message);
    signOnMessage[0] = 0;
    if (frontmpg_numplayers >= 2) {
#ifdef VERSION_US_1_1
        strcpy(signOnMessage, vafmt(playerSignOnFormat, player + 1));
#else
        strcpy(signOnMessage, vafmt(playerSignOnFormat, languages[cur_language][355], player + 1));
#endif
    }
    strcat(signOnMessage, local);
    return signOnMessage;
}
extern char signonPath[];
#ifdef VERSION_US_1_1
extern char signonLoadTitle[];
extern char signonLoadingText[];
#endif
extern void *signon_buf;
extern int signonloadfileid;
int mcseqGetCurCard(void);
void mcseqSetCurCard(int card);
void mcseqLoad(int user, char *title, char *activeTitle, const char *filename, void *buffer, int length, int seek);
void mcseqController(int c);
int signonFileSize(void);
/**
 * Starts or restarts reading the profile of a player from the memory card.
 *
 * @param p Player index.
 */
void signonLoadRetry(void *p)
{
    char *title;
#ifdef VERSION_US_1_1
    title = GetPlayerDialogTitle((int)p, signonLoadTitle);
#else
    title = GetPlayerDialogTitle((int)p, languages[cur_language][479]);
#endif
    if (mcseqGetCurCard() >= 0) {
        mcseqSetCurCard(mcseqGetCurCard());
    }
#ifdef VERSION_US_1_1
    mcseqLoad(10, title, signonLoadingText, signonPath, signon_buf, signonFileSize(), 0);
#else
    mcseqLoad(10, title, languages[cur_language][472], signonPath, signon_buf, signonFileSize(), 0);
#endif
    mcseqController((int)p);
    signonloadfileid = 0;
    mpg.unk4 |= 1;
    mpg.unk4 &= ~4;
    mpg.unk4 &= ~8;
}
/**
 * Starts loading a profile after rechecking the memory cards.
 *
 * @param p Player index.
 */
void signonLoadStart(void *p) {
    mcseqUnvalidateCards();
    signonLoadRetry(p);
}
/**
 * Shows the message for a corrupt save file.
 *
 * @param player Player index.
 */
void corruptLoadMessage(int player) {
#ifdef VERSION_US_1_1
    char *message = vafmt(badLoadFormat, mcseqSlotGetLongName());
    mcseqMessage(6, signOnMessageCall(player, message), badLoadPrompt);
#else
    char *format = badLoadFormat;
    char **lang = languages[cur_language];
    int who = player;
    char *slot = mcseqSlotGetLongName();
    char *message = vafmt(format, lang[136], lang[137], slot, languages[cur_language][138]);
    message = signOnMessageCall(who, message);
    mcseqMessage(6, message, languages[cur_language][404]);
#endif
    mpg.unk4 |= 8;
}
int mcseqGetState(void);
int mcseqGetResult(void);
char *mcseqGetMsg(int message);
void mcseqWindowClose(void);
void mcseqSave(int user, char *title, char *activeTitle, const char *filename, void *buffer, int length, int seek);
int memcardFileCheck(void *buf, int version, int size);
void memcardFileMakeCRC(void *buf, int version, int size);
int signonFileGetName(void *file, const char *name);
void signonFileDelete(void *file, int index);
void signonDelete(int index);
typedef struct {
    int header, selected, id;
    int pad[2];
    u8 data[1];
} SignonFile;
#ifdef VERSION_US_1_1
extern char deleteLoad[], deleteSave[], deletePrompt[], deleteMismatch[], deleteUnavailable[];
__asm__(".set deleteLoad, playerDialogTitleFormat + 0x3e0\n"
        ".set deleteSave, playerDialogTitleFormat + 0x430\n"
        ".set deleteMismatch, playerDialogTitleFormat + 0x3f0\n"
        ".set deleteUnavailable, playerDialogTitleFormat + 0x440");
#else
extern char deleteMismatch[], deleteUnavailable[];
__asm__(".set deleteMismatch, playerDialogTitleFormat + 0x1e0\n"
        ".set deleteUnavailable, playerDialogTitleFormat + 0x70");
#define deleteLoad languages[cur_language][475]
#define deleteSave languages[cur_language][474]
#define deletePrompt languages[cur_language][403]
#endif
extern unsigned int mcseq_flags;
extern int mcseq_msgflags;
int mcseqGetNumCards(void);
int signonCount(void);
int signonFileCount(void *data);
void signonAddFile(void *file, int slot);
extern char emptyFormat[], duplicateFormat[];
#ifdef VERSION_US_1_1
__asm__(".set emptyFormat, playerDialogTitleFormat + 0xc0\n"
        ".set duplicateFormat, playerDialogTitleFormat + 0xf8");
#define retryPrompt badLoadPrompt
extern char loadedPrompt[];
extern char *emptySignOnMessage(int player, const char *message);
__asm__(".set emptySignOnMessage, GetPlayerSignOnMessage\n.set loadedPrompt, signonLoadingText + 8");
#else
__asm__(".set emptyFormat, playerDialogTitleFormat + 0x60\n"
        ".set duplicateFormat, playerDialogTitleFormat + 0x70");
#define retryPrompt languages[cur_language][404]
#define loadedPrompt deletePrompt
#define emptySignOnMessage signOnMessageCall
#endif
/**
 * Steps the memory card load of a profile and reports when it finishes.
 *
 * @param player Player index.
 * @return 1 when the load is done, else 0.
 */
int signonLoadTick(int player) {
    int done = 0;
    switch (mcseqGetState()) {
    case 10:
        switch (mcseqGetResult()) {
        case 1:
            if (memcardFileCheck(signon_buf, 0x21315354, 0xb790)) {
                SignonFile *file = signon_buf;
                int *header = (int *)signon_buf + 1;
                int duplicate = 0;
                int i;
                char *msg;
                if (!signonFileCount(file->data)) {
        case 5:
                    soundStart(142, 0);
#ifdef VERSION_US_1_1
                    msg = vafmt(emptyFormat, mcseqSlotGetLongName());
#else
                    msg = vafmt(emptyFormat, languages[cur_language][139], languages[cur_language][140], mcseqSlotGetLongName());
#endif
                    mcseqMessage(2, emptySignOnMessage(player, msg), deletePrompt);
                    break;
                }
                for (i = 0; i < signonCount(); i++) {
                    if (signoninfo[i].fileid == header[1]) {
                        duplicate = 1;
                        break;
                    }
                }
                signonloadfileid = header[1];
                signonAddFile(header, mcseqGetCurCard());
                if (duplicate) {
#ifdef VERSION_US_1_1
                    msg = vafmt(duplicateFormat, mcseqSlotGetLongName());
#else
                    msg = vafmt(duplicateFormat, languages[cur_language][141], mcseqSlotGetLongName(),
                                languages[cur_language][142], languages[cur_language][143]);
#endif
                } else {
                    msg = mcseqGetMsg(4);
                }
                mcseqMessage(2, signOnMessageCall(player, msg), loadedPrompt);
                break;
            }
        case 2:
            corruptLoadMessage(player);
            break;
        case 3:
            soundStart(142, 0);
            mcseqMessage(6, signOnMessageCall(player, mcseqGetMsg(3)), retryPrompt);
            mpg.unk4 |= 4;
            break;
        case 6:
            soundStart(142, 0);
            mcseqMessage(6, signOnMessageCall(player, mcseqGetMsg(2)), retryPrompt);
            mpg.unk4 |= 4;
            break;
        case 4:
            soundStart(142, 0);
            mcseqMessage(6, signOnMessageCall(player, mcseqGetCurCard() == -1 ? mcseqGetMsg(0) : mcseqGetMsg(1)), deletePrompt);
            mpg.unk4 |= 4;
            break;
        case 8:
            soundStart(142, 0);
            done = 1;
            break;
        default:
            soundStart(142, 0);
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(3)), deletePrompt);
            break;
        }
        break;
    case 1: case 4:
        done = 1;
        break;
    case 2:
        if (mpg.unk4 & 12) signonLoadRetry((void *)player);
        else done = 1;
        break;
    case 3:
        if (mcseqGetResult() == 4) signonLoadStart((void *)player);
        else if (mpg.unk4 & 12) {
            if (mcseqGetNumCards() >= 2) signonLoadStart((void *)player);
            else done = 2;
        } else done = 1;
        break;
    case 0:
        if (!(mcseq_msgflags & 15)) done = --mpg.messageTimer == 0;
        break;
    default:
#ifdef VERSION_EU
        mpg.messageTimer = 150;
#else
        mpg.messageTimer = 180;
#endif
        break;
    }
    if (done) {
        mcseqWindowClose();
        mpg.unk4 &= ~1;
    }
    return done;
}
#ifdef VERSION_US_1_1
__asm__(".set deletePrompt, signonLoadingText + 8");
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.01b0_0350.s\"");
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.00d0_0120.s\"");
#endif

/**
 * Prepares the state machine that saves the profile of a player.
 *
 * @param player Player index.
 */
void signonUpdateStart(int player) {
    soupstate = 0;
    mpg.unk4 |= 1;
    mpg.unk4 &= ~4;
    mpg.unk4 &= ~8;
    mpg.unk4 &= ~0x20;
}

void mcseqAddOption(int option);
int signonMakeFileId(void);
void signonCheckSlot(int *header, int slot);
int signonFileGetFree(MpgSignon *data);
extern char fullFormat[], nameFormat[], changedFormat[];
#ifdef VERSION_US_1_1
extern char updateTitle[], skipOption[], replacePrompt[], removedFormat[], savingTitle[];
__asm__(".set updateTitle, playerDialogTitleFormat + 384\n"
        ".set skipOption, playerDialogTitleFormat + 400\n"
        ".set replacePrompt, playerDialogTitleFormat + 416\n"
        ".set fullFormat, playerDialogTitleFormat + 432\n"
        ".set nameFormat, playerDialogTitleFormat + 528\n"
        ".set changedFormat, playerDialogTitleFormat + 592\n"
        ".set removedFormat, playerDialogTitleFormat + 696\n"
        ".set savingTitle, signonLoadingText + 16");
#else
__asm__(".set fullFormat, playerDialogTitleFormat + 208\n"
        ".set nameFormat, playerDialogTitleFormat + 232\n"
        ".set changedFormat, playerDialogTitleFormat + 256");
#define updateTitle languages[cur_language][480]
#define skipOption languages[cur_language][482]
#define replacePrompt languages[cur_language][406]
#define savingTitle languages[cur_language][473]
#endif

/**
 * Steps the memory card save of a profile and reports when it finishes.
 *
 * @param player Player index.
 * @return 1 when the save is done, else 0.
 */
int signonUpdateTick(int player) {
    int done = 0;
    int index = signonGet(player);
    char *title = GetPlayerDialogTitle(player, updateTitle);
    switch (soupstate) {
    case 0:
        if (signoninfo[index].slot == 8) {
            done = 1;
            goto finish;
        }
        if (signoninfo[index].slot == -1) {
            mcseqUnvalidateCards();
            mcseqLoad(10, title, 0, signonPath, signon_buf, signonFileSize(), 0);
            mcseqController(player);
            mcseqAddOption((int)skipOption);
            soupstate = 1;
            mcseq_flags |= 32;
        } else {
            mcseqSetCurCard(signoninfo[index].slot);
            mcseqLoad(10, title, 0, signonPath, signon_buf, signonFileSize(), 0);
            mcseqController(player);
            soupstate = 6;
            mcseq_flags |= 32;
        }
        break;
    case 1:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1:
            if (memcardFileCheck(signon_buf, 0x21315354, 0xb790)) {
                soupstate = 3;
                break;
            }
        case 2:
corrupt:
            mcseqMessage(5, signOnMessageCall(player, mcseqGetMsg(10)), replacePrompt);
            soupstate = 9;
            mpg.unk4 |= 8;
            break;
        case 9:
            done = 1;
            signoninfo[index].slot = 8;
            break;
        case 5: case 6:
            soupstate = 2;
            break;
        case 4:
            soundStart(142, 0);
            mcseqMessage(6, signOnMessageCall(player, mcseqGetCurCard() == -1 ? mcseqGetMsg(0) : mcseqGetMsg(1)), deletePrompt);
            soupstate = 9;
            mpg.unk4 |= 4;
            break;
        case 7:
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(11)), deletePrompt);
            soupstate = 9;
            break;
        case 8:
            done = 2;
            break;
        default:
            goto failed;
        }
        break;
    case 2: {
        SignonFile *file = signon_buf;
        int *header = &file->selected;
        header[1] = signonMakeFileId();
        memset(file->data, 0, 0xb780);
    }
    case 3: {
        SignonFile *file = signon_buf;
        int *header = &file->selected;
        MpgSignon *data;
        int slot;
        char *msg;
        signonCheckSlot(header, mcseqGetCurCard());
        data = (MpgSignon *)file->data;
#ifndef VERSION_US_1_1
        index = signonGet(player);
#endif
        slot = signonFileGetFree(data);
        if (slot < 0) {
#ifdef VERSION_US_1_1
            msg = vafmt(fullFormat, mcseqSlotGetLongName());
#else
            msg = vafmt(fullFormat, languages[cur_language][145], languages[cur_language][146],
                        languages[cur_language][147], mcseqSlotGetLongName(), languages[cur_language][148]);
#endif
            mcseqMessage(6, signOnMessageCall(player, msg), deletePrompt);
            soupstate = 9;
            mpg.unk4 |= 4;
            break;
        }
        if (signonFileGetName(data, (char *)signonarray[index].name) >= 0) {
#ifdef VERSION_US_1_1
            msg = vafmt(nameFormat, signonarray[index].name, mcseqSlotGetLongName());
#else
            msg = vafmt(nameFormat, languages[cur_language][149], signonarray[index].name,
                        languages[cur_language][150], languages[cur_language][151], mcseqSlotGetLongName());
#endif
            mcseqMessage(6, signOnMessageCall(player, msg), deletePrompt);
            soupstate = 9;
            mpg.unk4 |= 4;
            break;
        }
        ((MpgSignon *)(header + 4))[slot] = signonarray[index];
        *header = slot;
        memcardFileMakeCRC(signon_buf, 0x21315354, 0xb790);
        mcseqSave(10, title, savingTitle, signonPath, signon_buf, signonFileSize(), 0);
        mcseqController(player);
        soupstate = 4;
        break;
    }
    case 4:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1:
            soupstate = 5;
            break;
        case 7:
saveError:
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(11)), deletePrompt);
            soupstate = 9;
            mpg.unk4 |= 4;
            break;
        case 8:
            done = 2;
            break;
        case 2: case 3: case 4: case 5: case 6: default:
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(5)), deletePrompt);
            soupstate = 9;
            mpg.unk4 |= 4;
            break;
        }
        break;
    case 5: {
        int *header = (int *)signon_buf + 1;
        signoninfo[index].slot = mcseqGetCurCard();
        signoninfo[index].fileid = header[1];
        soupstate = 8;
        break;
    }
    case 6:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1: {
            SignonFile *file;
            int *header;
            int slot;
            if (!memcardFileCheck(signon_buf, 0x21315354, 0xb790)) goto corrupt;
            file = signon_buf;
            header = &file->selected;
            if (header[1] != signoninfo[index].fileid)
changed:
            {
#ifdef VERSION_US_1_1
                char *msg = vafmt(changedFormat, mcseqSlotGetLongName(), signonarray[index].name, mcseqSlotGetLongName());
#else
                char *msg = vafmt(changedFormat, languages[cur_language][152], mcseqSlotGetLongName(),
                                  languages[cur_language][153], languages[cur_language][154], signonarray[index].name,
                                  languages[cur_language][155], mcseqSlotGetLongName());
#endif
                mcseqMessage(6, signOnMessageCall(player, msg), retryPrompt);
                soupstate = 9;
                mpg.unk4 |= 32;
                break;
            }
            slot = signonFileGetName(file->data, (char *)signonarray[index].name);
            if (slot < 0) goto changed;
            ((MpgSignon *)(header + 4))[slot] = signonarray[index];
            *header = slot;
            memcardFileMakeCRC(signon_buf, 0x21315354, 0xb790);
            mcseqSave(11, title, savingTitle, signonPath, signon_buf, signonFileSize(), 0);
            mcseqController(player);
            soupstate = 7;
            break;
        }
        case 2: goto corrupt;
        case 4: case 5: case 6: case 7: {
#ifdef VERSION_US_1_1
            char *msg = vafmt(removedFormat, mcseqSlotGetLongName(), signonarray[index].name, mcseqSlotGetLongName());
#else
            char *msg = vafmt(changedFormat, languages[cur_language][156], mcseqSlotGetLongName(),
                              languages[cur_language][157], languages[cur_language][158], signonarray[index].name,
                              languages[cur_language][159], mcseqSlotGetLongName());
#endif
            mcseqMessage(6, signOnMessageCall(player, msg), retryPrompt);
            soupstate = 9;
            mpg.unk4 |= 32;
            break;
        }
        case 3: case 8: default: goto failed;
        }
        break;
    case 7:
        if (mcseqGetState() != 11) break;
        switch (mcseqGetResult()) {
        case 1: soupstate = 8; break;
        case 7: goto saveError;
        case 2: case 3: case 4: case 5: case 6:
        case 8: default:
failed:
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(5)), deletePrompt);
            soupstate = 9;
            break;
        }
        break;
    case 8:
        mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(7)), deletePrompt);
        soupstate = 10;
        break;
    case 9:
        soundStart(142, 0);
        soupstate = 10;
        break;
    case 10:
        if (mcseqGetState() == 1 && (mpg.unk4 & 8)) {
            soupstate = 2;
            mpg.unk4 &= ~8;
        }
        if (mcseqGetState() == 2) {
            if (mpg.unk4 & 36) signonUpdateStart(player);
            else done = 1;
        } else if (mcseqGetState() == 3) {
            if (mpg.unk4 & 12) signonUpdateStart(player);
            else {
                done = 1;
                if (mpg.unk4 & 32) done = 2;
            }
        }
        break;
    }
    if (done) {
        mcseqWindowClose();
finish:
        mpg.unk4 &= ~1;
    }
    return done;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0410_04b0.s\"");
#else
#undef updateTitle
#undef skipOption
#undef replacePrompt
#undef savingTitle
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.01e0_01f0.s\"");
#endif

/**
 * Prepares the state machine that deletes a profile from the memory card.
 *
 * @param player Player index.
 */
void signonDeleteStart(int player) {
    soupstate = 0;
    mpg.unk4 |= 1;
    mpg.unk4 &= ~8;
}
extern u8 signontodelete;
/**
 * Steps the memory card delete of a profile and reports when it finishes.
 *
 * @param player Player index.
 * @return 1 when the delete is done, else 0.
 */
int signonDeleteTick(int player) {
    int done = 0;
    switch (soupstate) {
    case 0:
        mcseqSetCurCard(signoninfo[signontodelete].slot);
        mcseqLoad(10, deleteLoad, 0, signonPath, signon_buf, signonFileSize(), 0);
        mcseqController(player);
        soupstate = 1;
        break;
    case 1:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1:
            if (memcardFileCheck(signon_buf, 0x21315354, 0xb790)) {
                SignonFile *file = signon_buf;
                int idx;
                if (file->id != signoninfo[signontodelete].fileid) {
mismatch:
                    {
#ifdef VERSION_US_1_1
                        char *msg = vafmt(deleteMismatch, mcseqSlotGetLongName(), signonarray[signontodelete].name);
#else
                        char *msg = vafmt(deleteMismatch, languages[cur_language][161], languages[cur_language][162],
                            mcseqSlotGetLongName(), languages[cur_language][163], languages[cur_language][164]);
#endif
                        mcseqMessage(2, signOnMessageCall(player, msg), deletePrompt);
                        soupstate = 3;
                    }
                    break;
                }
                idx = signonFileGetName(file->data, (char *)signonarray[signontodelete].name);
                if (idx < 0) goto mismatch;
                signonFileDelete(file->data, idx);
                if (file->selected == idx) file->selected = -1;
                memcardFileMakeCRC(signon_buf, 0x21315354, 0xb790);
                mcseqSave(11, deleteSave, 0, signonPath, signon_buf, signonFileSize(), 0);
                mcseqController(player);
                soupstate = 2;
            } else {
                corruptLoadMessage(player);
                soupstate = 3;
            }
            break;
        case 2:
            corruptLoadMessage(player);
            soupstate = 3;
            break;
        case 4: case 5: case 6: case 7: {
#ifdef VERSION_US_1_1
            char *msg = vafmt(deleteUnavailable, mcseqSlotGetLongName());
#else
            char *msg = vafmt(deleteUnavailable, languages[cur_language][165], mcseqSlotGetLongName(),
                languages[cur_language][166], languages[cur_language][167]);
#endif
            mcseqMessage(2, signOnMessageCall(player, msg), deletePrompt);
            soupstate = 3;
            break;
        }
        case 8:
        default:
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(8)), deletePrompt);
            soupstate = 3;
            break;
        }
        break;
    case 2:
        if (mcseqGetState() != 11) break;
        if (mcseqGetResult() == 1) {
            signonDelete(signontodelete);
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(9)), deletePrompt);
            soupstate = 4;
        } else {
            mcseqMessage(2, signOnMessageCall(player, mcseqGetMsg(8)), deletePrompt);
            soupstate = 3;
        }
        break;
    case 3:
        soundStart(142, 0);
        soupstate = 4;
        break;
    case 4:
        if (mcseqGetState() == 2) done = 1;
        else if (mcseqGetState() == 3) {
            if (mpg.unk4 & 8) signonDeleteStart(player);
            else done = 2;
        }
        break;
    }
    if (done) {
        mcseqWindowClose();
        mpg.unk4 &= ~1;
    }
    return done;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.04f0_0640.s\"");
#else
#undef deleteLoad
#undef deleteSave
#undef deletePrompt
#undef loadedPrompt
#undef retryPrompt
#undef emptySignOnMessage
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0230_0260.s\"");
#endif
/**
 * Gets the gun combo of the selected weapon set at an index.
 *
 * @param idx Index in the set.
 * @return Combo number, or 0 for an empty entry.
 */
int frontmpgGetGunComboNum(int idx) {
    int *table = (gv_weaponset.value != 0) ? gunpresets[gv_weaponset.value + 8] : gunzpack;
    int val = table[idx];
    return (val == -1) ? 0 : val;
}
/**
 * Tells whether a weapon set is unlocked.
 *
 * @param set Weapon set index.
 * @return 1 when available, else 0.
 * @note Only the last set depends on an unlock.
 */
int weaponsetAvail(int set) {
    WeaponSetUnlock unlock = weaponSetUnlock;
    if (set + 9 == 17) {
        return unlockedEx(&unlock, 0);
    }
    return 1;
}
/**
 * Selects the previous available weapon set, wrapping around.
 */
void weaponSetDec(void) {
    soundStart(141, 0);
    do {
        gv_weaponset.value--;
        if (gv_weaponset.value < 0) {
            gv_weaponset.value = 9;
        }
    } while (gv_weaponset.value != 0 && !weaponsetAvail(gv_weaponset.value - 1));
}

/**
 * Selects the next available weapon set, wrapping around.
 */
void weaponSetInc(void) {
    soundStart(141, 0);
    do {
        gv_weaponset.value++;
        if (gv_weaponset.value >= 10) {
            gv_weaponset.value = 0;
        }
    } while (gv_weaponset.value != 0 && !weaponsetAvail(gv_weaponset.value - 1));
}
extern int gunzlist[], gunzlistnum, gunzlistrow, gunzlistrowtop;
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
void dlDrawLine(int x0, int y0, int x1, int y1, u32 col);
void textPrint(int *x, int *y, char *s, u32 colour);
typedef struct { u32 row[5]; } WeaponColours;
extern const WeaponColours weaponColours;
#ifdef VERSION_US_1_1
extern struct { int pad[3]; char *name; } guncombos[];
#define comboName(n) guncombos[n].name
extern char presetLabel[], customLabel[], listLabel[];
__asm__(".set weaponColours, playerDialogTitleFormat + 0x4e8\n"
        ".set presetLabel, playerDialogTitleFormat + 0x500\n"
        ".set customLabel, playerDialogTitleFormat + 0x510\n"
        ".set listLabel, playerDialogTitleFormat + 0x528");
#else
extern struct { s16 pad[3]; s16 name; } guncombos[];
#define comboName(n) languages[cur_language][guncombos[n].name]
#define presetLabel languages[cur_language][412]
#define customLabel languages[cur_language][413]
#define listLabel languages[cur_language][411]
__asm__(".set weaponColours, playerDialogTitleFormat + 0x240");
#endif
/**
 * Draws the weapon list page.
 *
 * @param page Page being drawn.
 * @note Row layout constants differ for eu.
 */
void weapons_pageDraw(PageInfo *page) {
#ifdef VERSION_EU
    enum { TOP = 58, FIRST = 73, STEP = 14, OFFSET = 1, BOTTOM = 212, DOWN = 200 };
#else
    enum { TOP = 52, FIRST = 64, STEP = 11, OFFSET = 0, BOTTOM = 173, DOWN = 164 };
#endif
    int i, y, x, ty, old, gun;
    int *set;
    char *label;
    u32 fg, bg;
    old = textSelect(1);
    pagebackgroundGfx(page);
    {
        WeaponColours colours = weaponColours;
        char number[2];
        set = gv_weaponset.value ? gunpresets[gv_weaponset.value + 8] : gunzpack;
        zoomboxDraw(312, TOP, 575, FIRST + STEP * 5, 8256, 0x6e6e6e80);
        label = gv_weaponset.value ? presetLabel : customLabel;
        textOutline(312 + (264 - textWidth(label)) / 2, TOP, label, 0x6e6e6e80, 8256);
        for (i = 0; i < 5; i++) {
            gun = set[i];
            y = FIRST + i * STEP;
            number[0] = '1' + i;
            number[1] = 0;
            guiHGradient(312, y + 1, 575, y + STEP, colours.row[i], 128, 0);
            textOutline(302 - textWidth(number), y + OFFSET, number, 0x6e6e6e80, 8256);
            if (gun >= 0) textOutline(314, y + OFFSET, comboName(gun), 0x6e6e6e80, 80);
            dlDrawLine(312, y, 575, y, 0x6e6e6e80);
        }
    }
    if (page->cur == 1) {
        u32 highlight;
        int row = gunzlistrow - gunzlistrowtop;
        dlFillRectangle(64, TOP, 263, BOTTOM, 8256);
        y = FIRST + STEP * row;
        highlight = 0x8000 | flashalpha;
        __asm__("" : "+r"(highlight));
        dlFillRectangle(64, y, 263, y + STEP - 1, highlight);
    }
    fg = page->cur == 1 ? 0x6e6e6e80 : gv_weaponset.value ? 0x20202040 : 0x40404080;
    bg = page->cur == 1 ? 8256 : 128;
    zoomboxDraw(64, TOP, 263, BOTTOM, bg, fg);
    label = listLabel;
    textOutline(64 + (200 - textWidth(label)) / 2, TOP, label, fg, bg);
    for (i = 0; i < 10; i++) {
        y = FIRST + i * STEP;
        dlDrawLine(64, y, 263, y, fg);
        if (gunzlistrowtop + i < gunzlistnum) {
            x = 66;
            ty = y + OFFSET;
            textPrint(&x, &ty, comboName(gunzlist[gunzlistrowtop + i]), fg);
        }
    }
    if (page->cur == 1) {
        int row = gunzlistrow - gunzlistrowtop;
        fg = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 0x80;
        zoomboxDraw(65, FIRST + 1 + STEP * row, 264, FIRST + STEP - 1 + STEP * row, 0, fg);
    }
    if (!gv_weaponset.value) {
        fg = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 0x80;
        if (gunzlistnum - gunzlistrowtop > 10) guiDrawImage(5, fg, 40.0f, DOWN);
        if (gunzlistrowtop > 0) guiDrawImage(6, fg, 40.0f, FIRST + 2);
    }
    textSelect(old);
}
/**
 * Stub test for a weapon set with no guns.
 *
 * @return Always 0.
 */
int checkNoGuns(void) {
    return 0;
}
extern MenuDef weapons_menu;
extern MenuItem i0600[];
extern PageDef40 weapons_page;
#ifdef VERSION_US_1_1
extern char weaponsTitle[], weaponsEdit[], weaponsBack[];
__asm__(".set weaponsTitle, playerDialogTitleFormat + 0x540\n"
        ".set weaponsEdit, playerDialogTitleFormat + 0x550\n"
        ".set weaponsBack, playerDialogTitleFormat + 0x560");
#else
#define weaponsTitle languages[cur_language][125]
#define weaponsEdit languages[cur_language][414]
#define weaponsBack languages[cur_language][415]
#endif
/**
 * Ticks the weapon list page, handling toggles of each weapon.
 *
 * @param page Page being ticked.
 */
void weapons_pageTick(PageInfo *page) {
    int i;
    pageSet(weaponsTitle, &weapons_page);
    frontfxTick(0);
    gunzlistnum = 0;
    for (i = 1; i <= 32; i++) {
        if (i != 32 || weaponsetAvail(8)) {
            gunzlist[gunzlistnum++] = i;
        }
    }
    if (front->flags & 8) {
        if (page->cur == 1) {
            if (++gunzlistrow >= gunzlistnum) {
                gunzlistrow = 0;
                gunzlistrowtop = 0;
            }
            if (gunzlistrow >= gunzlistrowtop + 10) gunzlistrowtop = gunzlistrow - 9;
        }
    } else if (front->flags & 4) {
        if (page->cur == 1) {
            if (--gunzlistrow < 0) {
                gunzlistrow = gunzlistnum - 1;
                gunzlistrowtop = gunzlistnum - 10;
            }
            if (gunzlistrow < gunzlistrowtop) gunzlistrowtop = gunzlistrow;
        }
    } else if (front->flags & 0x10) {
        if (page->cur == 2) {
            weaponSetDec();
#ifdef VERSION_US_1_1
            front->flags &= ~0x10;
#endif
        }
    } else if (front->flags & 0x20) {
        if (page->cur == 2) {
            weaponSetInc();
#ifdef VERSION_US_1_1
            front->flags &= ~0x20;
#endif
        }
    } else if (joyNewBut(front->unk0) & 0x40) {
        if (page->cur == 2) {
            if (!gv_weaponset.value) {
                soundStart(140, 0);
                page->cur = 1;
            }
        } else if (page->cur == 1) {
            for (i = 0; i < 5 && gunzpack[i] >= 0; i++) {}
            if (i < 5) {
                gunzpack[i] = gunzlist[gunzlistrow];
                soundStart(143, 0);
            } else {
                soundStart(142, 0);
            }
        }
    } else if (joyNewBut(front->unk0) & 0x80) {
        if (page->cur == 1) {
            for (i = 0; i < 5 && gunzpack[i] >= 0; i++) {}
            if (i > 0) {
                gunzpack[i - 1] = -1;
                soundStart(142, 0);
            }
        }
    } else if (joyNewBut(front->unk0) & 0x10) {
        if (page->cur == 1) {
            soundStart(140, 0);
            page->cur = 2;
            joyClearAll(0);
        }
    }
    if (page->cur == 2) {
        i0600[2].text = gv_weaponset.value == 0 ? weaponsEdit : 0;
#ifndef VERSION_US_1_1
        front->flags &= ~0x30;
#endif
    } else {
        i0600[2].text = weaponsBack;
    }
    menutick(page, &weapons_menu);
    page->numboxes = std_menumake(page->boxes, &weapons_menu);
}
/* The EE passes image coordinates separately from the integer arguments. */
extern void drawBotImage(float x, int image, float y, u32 colour) __asm__("guiDrawImage");
extern int chrlistnum, chrmovefromrow, chrmovefromcol, chrgridrow, chrgridcol;
extern int chrlistrowtop, chrlistrow, chrgridfirstcol, chrselflags, chrlist[];
void guiTriGradient(int x, int y, int right, int bottom, u32 colour, int, int);
void drawWarning(int x, int y, char *msg);
#ifdef VERSION_US_1_1
extern struct { char *name; u32 colour; } teamdata[];
extern char botsPreset[], botsCustom[], botsList[], botsLeft[], botsRight[], botsWarn[], botsModeWarn[];
__asm__(".set botsPreset, playerDialogTitleFormat + 1424\n"
        ".set botsCustom, playerDialogTitleFormat + 1440\n"
        ".set botsList, playerDialogTitleFormat + 1456\n"
        ".set botsLeft, playerDialogTitleFormat + 1472\n"
        ".set botsRight, playerDialogTitleFormat + 1488\n"
        ".set botsWarn, playerDialogTitleFormat + 1528\n"
        ".set botsModeWarn, playerDialogTitleFormat + 1504");
#define shortName(c) chrs[c].name
#define longName(c) (*(char **)chrs[c].pad)
#else
extern struct { s16 name; u32 colour; } teamdata[];
#define botsPreset languages[cur_language][418]
#define botsCustom languages[cur_language][419]
#define botsList languages[cur_language][417]
#define botsLeft languages[cur_language][425]
#define botsRight languages[cur_language][426]
#define botsModeWarn languages[cur_language][427]
#define botsWarn languages[cur_language][428]
#define shortName(c) languages[cur_language][chrs[c].name_idx]
#define longName(c) languages[cur_language][chrs[c].long_idx]
#endif
/**
 * Draws the character set page with its team columns.
 *
 * @param page Page being drawn.
 * @note Row layout constants differ for eu.
 */
void chrsets_pageDraw(PageInfo *page) {
#ifdef VERSION_EU
    enum { TOP=53, FIRST=68, STEP=14, BOTTOM=207, COL=491, WIDTH=28, LEGEND=209, DOWN=195,
           TEAM=499, LEFT=523, MID=528, RIGHT=534, ACTIVE=549, SHIFT=1 };
#else
    enum { TOP=47, FIRST=59, STEP=11, BOTTOM=168, COL=509, WIDTH=22, LEGEND=170, DOWN=159,
           TEAM=517, LEFT=533, MID=538, RIGHT=544, ACTIVE=555, SHIFT=0 };
#endif
    int i, j, old, x, y, w, h;
    u32 fg, bg;
    u32 selected = 0x6e6e6e80;
    char *label;
    pagebackgroundGfx(page);
    x = y = h = w = 0;
    if (page->cur == 2) dlFillRectangle(64, TOP, 263, BOTTOM, 8256);
    else if (page->cur == 3) dlFillRectangle(288, TOP, 575, BOTTOM, 8256);
    if (page->cur == 3) {
        int width;
        x = chrgridcol > 0 ? COL + (chrgridcol - 1) * WIDTH : 288;
        y = FIRST + chrgridrow * STEP;
        width = chrgridcol > 0 ? WIDTH : COL - 288 + (chrgridfirstcol - 1) * WIDTH;
        dlFillRectangle(x, y, (x - 1) + width, y + STEP - 1, 0x8000 | flashalpha);
    } else if (page->cur == 2) {
        dlFillRectangle(64, FIRST + chrlistrow * STEP, 263, FIRST + chrlistrow * STEP + STEP - 1, 0x8000 | flashalpha);
    }
    old = textSelect(1);
    fg = page->cur == 3 ? selected : 0x40404080;
    bg = page->cur == 3 ? 8256 : 128;
    zoomboxDraw(288, TOP, 575, BOTTOM, bg, fg);
    label = gv_chrset.value < 8 ? botsPreset : botsCustom;
    textOutline(288 + (288 - textWidth(label)) / 2, TOP, label, fg, bg);
    for (i = 0; i < 10; i++) {
        int tx, ty;
        y = FIRST + i * STEP;
        dlDrawLine(288, y, 575, y, fg);
        if (chrsel[i].chr >= 0) {
            tx = 290 + SHIFT * 2;
            ty = y + SHIFT * 2;
            textPrint(&tx, &ty, shortName(chrsel[i].chr), chrsel[i].active ? fg : 0x20202040);
        }
        if (chrsel[i].chr < 0) continue;
        if (gv_teamplay.value) {
            guiTriGradient(COL + 1, y + 1, COL + WIDTH - 1, y + STEP - 1, (teamdata + chrsel[i].team)->colour, 128, 64);
            if (!mpg.allowedteams[chrsel[i].team])
                guiDrawImage(36, (flashalpha << 24) | (flashalpha << 16) | 128, TEAM, y + 2);
        }
        switch (chrsel[i].pad8) {
        case 0:
            drawBotImage(MID, 17, y + 3 + SHIFT, 0x80502880);
            break;
        case 1:
            drawBotImage(LEFT + 1, 17, y + 3 + SHIFT, 0x60504080);
            drawBotImage(RIGHT, 17, y + 3 + SHIFT, 0x60504080);
            break;
        case 2:
            drawBotImage(LEFT, 17, y + 1 + SHIFT, 0x60606080);
            drawBotImage(MID, 17, y + 3 + SHIFT, 0x60606080);
            drawBotImage(RIGHT + 1, 17, y + 6 + SHIFT, 0x60606080);
            break;
        case 3:
            drawBotImage(LEFT, 17, y + 1 + SHIFT, 0x80804080);
            drawBotImage(LEFT, 17, y + 6 + SHIFT, 0x80804080);
            drawBotImage(RIGHT, 17, y + 1 + SHIFT, 0x80804080);
            drawBotImage(RIGHT, 17, y + 6 + SHIFT, 0x80804080);
            break;
        case 4:
            drawBotImage(LEFT, 17, y + 1 + SHIFT, 0x80802080);
            drawBotImage(LEFT, 17, y + 6 + SHIFT, 0x80802080);
            drawBotImage(RIGHT, 17, y + 1 + SHIFT, 0x80802080);
            drawBotImage(RIGHT, 17, y + 6 + SHIFT, 0x80802080);
            drawBotImage(MID, 17, y + 3 + SHIFT, 0x80802080);
            break;
        }
        x = ACTIVE;
        guiDrawImage(chrsel[i].active ? 18 : 19, chrsel[i].active ? 0x800080 : 0x80000080, x + SHIFT * 2, y + 2 + SHIFT);
    }
    for (i = !gv_teamplay.value; i < 3; i++) {
        x = COL + i * WIDTH;
        dlDrawLine(x, FIRST, x, BOTTOM, fg);
    }
    fg = page->cur == 2 ? 0x6e6e6e80 : gv_chrset.value < 8 ? 0x20202040 : 0x40404080;
    bg = page->cur == 2 ? 8256 : 128;
    zoomboxDraw(64, TOP, 263, BOTTOM, bg, fg);
    label = botsList;
    textOutline(64 + (200 - textWidth(label)) / 2, TOP, label, fg, bg);
    for (i = 0; i < 10; i++) {
        int tx = 66, ty = FIRST + i * STEP;
        dlDrawLine(64, ty, 263, ty, fg);
        if (chrlistrowtop + i < chrlistnum) {
#ifdef VERSION_US_1_1
            int id = chrlist[chrlistrowtop + i];
            label = longName(id);
#else
            label = longName(chrlist[chrlistrowtop + i]);
#endif
#ifdef VERSION_EU
            ty += 2;
#endif
            textPrint(&tx, &ty, label, fg);
        }
    }
    y = LEGEND;
    if (mpg.unk30 == 4) {
        fontflags |= 1;
        guiTriGradient(293, LEGEND + 1, 313 + SHIFT * 6, LEGEND + STEP - 1, teamdata[0].colour, 128, 64);
        textOutline(324, LEGEND + 3, botsLeft, 0x40787880, 20608);
        /* Keep the second legend column in the cursor register. */
        x = 436;
        
        guiTriGradient(437, LEGEND + 1, 457 + SHIFT * 6, LEGEND + STEP - 1, teamdata[1].colour, 128, 64);
        textOutline(468, LEGEND + 3, botsRight, 0x40787880, 20608);
        fontflags &= ~1;
        y += curfont->width;
    }
    for (i = 0; i < 4; i++) {
        if (mpg.allowedteams[i]) continue;
        for (j = 0; j < 10; j++)
            if (chrsel[j].team == i && chrsel[j].chr >= 0) break;
        if (j < 10) {
            label = mpg.unk30 == 4 ? botsModeWarn : botsWarn;
            drawWarning(292, y, label);
            break;
        }
    }
    fg = chrselflags & 1 ? ((64 + (flashalpha >> 1)) << 16) | 128 :
        ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
    if (page->cur == 3) {
        x = chrgridcol > 0 ? COL + (chrgridcol - 1) * WIDTH : 288;
        y = FIRST + chrgridrow * STEP;
        w = chrgridcol > 0 ? WIDTH : COL - 288 + (chrgridfirstcol - 1) * WIDTH;
        h = STEP;
    } else if (page->cur == 2) {
        x = 64;
        y = FIRST + chrlistrow * STEP;
        w = 200;
        h = STEP;
    }
    if (page->cur == 2 || page->cur == 3)
        zoomboxDraw(x + 1, y + 1, x + w, y + h - 1, 0, fg);
    if (chrselflags & 1) {
        if (!chrmovefromcol) {
            x = 64;
            y = FIRST + chrmovefromrow * STEP;
            w = 200;
            h = STEP;
        } else if (chrmovefromcol == 1) {
            x = 288;
            y = FIRST + chrmovefromrow * STEP;
            w = COL - 288 + (chrgridfirstcol - 1) * WIDTH;
            h = STEP;
        }
        zoomboxDraw(x, y + 1, x + w - 1, y + h - 1, 0, ((64 + (flashalpha >> 1)) << 16) | 128);
        y = FIRST + 2 + chrgridrow * STEP;
        guiDrawImage(3, ((64 + (flashalpha >> 1)) << 16) | 128, 264, y);
    } else if (gv_chrset.value >= 8) {
        fg = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
        if (chrlistnum - chrlistrowtop > 10) guiDrawImage(5, fg, 32, DOWN);
        if (chrlistrowtop > 0) guiDrawImage(6, fg, 32, FIRST + 2);
    }
    textSelect(old);
}
#undef shortName
#undef longName
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0654_0990.s\"");
#else
#undef botsPreset
#undef botsCustom
#undef botsList
#undef botsLeft
#undef botsRight
#undef botsModeWarn
#undef botsWarn
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0274_0280.s\"");
#endif

/**
 * Fills the bot character list from a preset bot set.
 *
 * @param set Bot set index.
 */
void botsetInit(int set) {
    int i;
    if (set < 8) {
        int *bots = ((int (*)[11])(chrpresets + 99))[set];
        for (i = 0; i < 10; i++) {
            chrsel[i].chr = bots[i];
        }
    } else {
        for (i = 0; i < 10; i++) {
            chrsel[i].chr = custombotsets[set - 8][i];
        }
    }
}
/**
 * Selects the previous available character set, wrapping around.
 */
void chrsetDec(void) {
    soundStart(141, 0);
    do {
        gv_chrset.value--;
        if (gv_chrset.value < 0) {
            gv_chrset.value = 10;
        }
    } while (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value));
}
/**
 * Selects the next available character set, wrapping around.
 */
void chrsetInc(void) {
    soundStart(141, 0);
    do {
        gv_chrset.value++;
        if (gv_chrset.value >= 11) {
            gv_chrset.value = 0;
        }
    } while (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value));
}
extern PageDef40 chrsets_page;
extern MenuDef chrsets_menu;
extern MenuItem i0500[];
void *memcpy(void *dst, const void *src, unsigned int size);

#ifdef VERSION_US_1_1
extern char chrSetText126[];
__asm__(".set chrSetText126, playerDialogTitleFormat + 0x628");
extern char chrSetText420[];
__asm__(".set chrSetText420, playerDialogTitleFormat + 0x638");
extern char chrSetText169[];
__asm__(".set chrSetText169, playerDialogTitleFormat + 0x648");
extern char chrSetText170[];
__asm__(".set chrSetText170, playerDialogTitleFormat + 0x658");
extern char chrSetText171[];
__asm__(".set chrSetText171, playerDialogTitleFormat + 0x670");
extern char chrSetText172[];
__asm__(".set chrSetText172, playerDialogTitleFormat + 0x698");
extern char chrSetText173[];
__asm__(".set chrSetText173, playerDialogTitleFormat + 0x6b8");
extern char chrSetText168[];
__asm__(".set chrSetText168, signonLoadingText + 32");
#define CHRSET_TEXT(i) chrSetText##i
#else
#define CHRSET_TEXT(i) languages[cur_language][i]
#endif
/**
 * Ticks the character set page, handling the choice of players and bots.
 *
 * @param page Page being ticked.
 */
void chrsets_pageTick(PageInfo *page) {
    int set = gv_chrset.value;
    int preset = set < 8;
    int i, j;
    char *hint;
    pageSet(CHRSET_TEXT(126), &chrsets_page);
    frontfxTick(0);
    chrgridfirstcol = gv_teamplay.value ? 1 : 2;
    chrlistnum = 0;
    for (i = 0; (u32)i < sizeof(characterorder); i++) {
        int c = characterorder[i];
        if (chrAvail(c)) {
            for (j = 0; j < chrlistnum; j++) if (chrlist[j] == c) break;
            if (j == chrlistnum) chrlist[chrlistnum++] = c;
        }
    }
    botsetInit(set);
    if (front->flags & 8) {
        if (page->cur == 3) {
            if (++chrgridrow >= 10) chrgridrow = 0;
            soundStart(140, 0);
        } else if (page->cur == 2) {
            if (++chrlistrow >= 10) {
                if (chrlistnum - chrlistrowtop > 10) {
                    chrlistrow = 9;
                    chrlistrowtop++;
                } else {
                    chrlistrow = 0;
                    chrlistrowtop = 0;
                }
            }
            soundStart(140, 0);
        }
    } else if (front->flags & 4) {
        if (page->cur == 3) {
            if (--chrgridrow < 0) chrgridrow = 9;
            soundStart(140, 0);
        } else if (page->cur == 2) {
            if (--chrlistrow < 0) {
                if (chrlistrowtop > 0) {
                    chrlistrow = 0;
                    chrlistrowtop--;
                } else {
                    chrlistrow = 9;
                    chrlistrowtop = chrlistnum >= 10 ? chrlistnum - 10 : 0;
                }
            }
            soundStart(140, 0);
        }
    } else if (front->flags & 16) {
        if (page->cur == 1) {
            chrsetDec();
#ifdef VERSION_US_1_1
            front->flags &= ~60;
#endif
        } else if (page->cur == 3) {
            if (chrgridcol > 0) {
                chrgridcol--;
                if (chrgridcol < chrgridfirstcol) chrgridcol = 0;
                if (chrgridcol < chrgridfirstcol && preset) {
                    soundStart(142, 0);
                    chrgridcol = chrgridfirstcol;
                } else soundStart(141, 0);
            } else if (preset) soundStart(142, 0);
            else {
                soundStart(141, 0);
                page->cur = 2;
                chrlistrow = chrgridrow;
            }
        }
    } else if (front->flags & 32) {
        if (page->cur == 1) {
            chrsetInc();
#ifdef VERSION_US_1_1
            front->flags &= ~60;
#endif
        } else if (page->cur == 3 && chrgridcol < 3 && !(chrselflags & 1)) {
            soundStart(141, 0);
            chrgridcol++;
            if (chrgridcol < chrgridfirstcol) chrgridcol = chrgridfirstcol;
        } else if (page->cur == 2) {
            soundStart(141, 0);
            page->cur = 3;
            chrgridrow = chrlistrow;
        } else soundStart(142, 0);
    } else if (joyNewBut(0) & 64) {
        if (page->cur == 1) {
            if (preset) {
                soundStart(140, 0);
                page->cur = 3;
                chrgridcol = chrgridfirstcol;
                chrgridrow = 0;
            } else {
                soundStart(140, 0);
                for (i = 0; i < 10; i++) if (chrsel[i].chr >= 0) break;
                if (i < 10) page->cur = 3;
                else {
                    chrlistrow = 0;
                    page->cur = 2;
                    chrlistrowtop = 0;
                }
                chrgridrow = 0;
                chrgridcol = 0;
            }
        } else if (page->cur == 3) {
            if (!chrgridcol) {
                if (chrselflags & 1) {
                    if (chrmovefromcol == 1 && chrmovefromrow != chrgridrow) {
                        ChrSelSlot tmp = chrsel[chrgridrow];
                        chrsel[chrgridrow] = chrsel[chrmovefromrow];
                        chrsel[chrmovefromrow] = tmp;
                        chrselflags &= ~1;
                        soundStart(141, 0);
                    } else if (!chrmovefromcol) {
assign:
                        for (i = chrgridrow - 1; i >= 0; i--) if (chrsel[i].chr >= 0) break;
                        if (i >= 0) chrsel[chrgridrow] = chrsel[i];
                        else chrsel[chrgridrow].pad8 = 2;
                        chrsel[chrgridrow].chr = chrlist[chrlistrowtop + chrlistrow];
                        chrselflags &= ~1;
                        chrsel[chrgridrow].active = 1;
                        page->cur = !chrmovefromcol ? 2 : 3;
                        soundStart(143, 0);
                    } else chrselflags &= ~1;
                } else if (!preset) {
                    chrselflags |= 1;
                    chrmovefromrow = chrgridrow;
                    chrmovefromcol = 1;
                    soundStart(141, 0);
                }
            } else if (chrgridcol == 1) {
                chrsel[chrgridrow].team = (chrsel[chrgridrow].team + 1) % 4;
                soundStart(140, 0);
            } else if (chrgridcol == 2) {
                chrsel[chrgridrow].pad8 = (chrsel[chrgridrow].pad8 + 1) % 5;
                soundStart(140, 0);
            } else if (chrgridcol == 3) {
                chrsel[chrgridrow].active ^= 1;
                soundStart(140, 0);
            }
        } else if (page->cur == 2) {
            if (chrselflags & 1) {
                if (chrlistrow + chrlistrowtop < chrlistnum) {
                    page->cur = 3;
                    chrgridrow = chrmovefromrow;
                    chrgridcol = 0;
                    goto assign;
                }
                soundStart(142, 0);
            } else if (chrlistrowtop + chrlistrow < chrlistnum && !preset) {
                soundStart(143, 0);
                chrselflags |= 1;
                page->cur = 3;
                chrmovefromrow = chrlistrow;
                chrmovefromcol = 0;
                for (chrgridrow = 0; chrgridrow < 10; chrgridrow++)
                    if (chrsel[chrgridrow].chr < 0) break;
                if (chrgridrow == 10) chrgridrow = chrlistrow;
            }
        }
    } else if (joyNewBut(front->unk0) & 16) {
        if (chrselflags & 1) {
            if (!chrmovefromcol) {
                page->cur = 2;
                chrlistrow = chrmovefromrow;
            } else {
                page->cur = 3;
                chrgridrow = chrmovefromrow;
            }
            chrselflags &= ~1;
            soundStart(142, 0);
            joyClearAll(0);
        } else if (page->cur != 1) {
            page->cur = 1;
            joyClearAll(0);
        }
    } else if (joyNewBut(0) & 128) {
        if (!(chrselflags & 1) && page->cur == 3 && !preset) {
            soundStart(142, 0);
            if (chrgridrow < 9) memcpy(&chrsel[chrgridrow], &chrsel[chrgridrow + 1], (9 - chrgridrow) * sizeof(ChrSelSlot));
            chrsel[9].chr = -1;
        }
    } else if (joyNewBut(0) & 32) {
        if (!(chrselflags & 1) && page->cur == 3 && (chrgridcol || !preset) && chrsel[chrgridrow].chr >= 0) {
            soundStart(144, 0);
            for (i = 0; i < 10; i++) {
                if (i == chrgridrow) continue;
                switch (chrgridcol) {
                case 0: chrsel[i].chr = chrsel[chrgridrow].chr; break;
                case 1: chrsel[i].team = chrsel[chrgridrow].team; break;
                case 2: chrsel[i].pad8 = chrsel[chrgridrow].pad8; break;
                case 3: chrsel[i].active = chrsel[chrgridrow].active; break;
                }
            }
        }
    }
    if (!preset) for (i = 0; i < 10; i++) custombotsets[set - 8][i] = chrsel[i].chr;
    hint = 0;
    i0500[4].text = CHRSET_TEXT(168);
    if (page->cur == 1) hint = CHRSET_TEXT(420);
    else if (page->cur == 2) hint = CHRSET_TEXT(169);
    else if (page->cur == 3) {
        if (chrselflags & 1) {
            hint = CHRSET_TEXT(170);
            i0500[4].text = 0;
        } else if (!chrgridcol) {
            if (!preset) hint = CHRSET_TEXT(171);
        } else if (chrgridcol > 0) {
            if (preset) hint = CHRSET_TEXT(172);
            else hint = CHRSET_TEXT(173);
        }
    }
    i0500[3].text = hint;
#ifndef VERSION_US_1_1
    if (page->cur == 1) front->flags &= ~48;
#endif
    menutick(page, &chrsets_menu);
    page->numboxes = std_menumake(page->boxes, &chrsets_menu);
}

#undef CHRSET_TEXT
extern int chrlistrow;
extern int chrlistrowtop;
extern int gunzlistrow;
extern int gunzlistrowtop;
/**
 * Drops chosen characters and weapons that are not available.
 */
void checkUnavailableThings(void) {
    int i, j;
    chrlistrow = 0;
    chrlistrowtop = 0;
    gunzlistrow = 0;
    gunzlistrowtop = 0;
    if (!weaponsetAvail(8)) {
        if (gv_weaponset.value - 1 == 8) {
            gv_weaponset.value = 3;
        }
        for (i = 0; i < 5; i++) {
            if (gunzpack[i] == 32) {
                for (j = i; j < 4; j++) {
                    gunzpack[j] = gunzpack[j + 1];
                }
                gunzpack[j] = -1;
            }
        }
    }
    if (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value)) {
        gv_chrset.value = 0;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 10; j++) {
            if (custombotsets[i][j] >= 0 && !chrAvail(custombotsets[i][j])) {
                custombotsets[i][j] = -1;
            }
        }
    }
}
/**
 * Counts the teams the current mode allows.
 *
 * @return Number of allowed teams.
 */
int numAllowedTeams(void) {
    int i;
    int count = 0;
    for (i = 0; i < 4; i++) {
        if (mpg.allowedteams[i]) {
            count++;
        }
    }
    return count;
}
extern FrontGameVar gv_useteamstarts;
typedef struct {
    int name;
    int requiresStarts;
    int requiresBases;
} GameModeData;
extern GameModeData gamemodedata[];
int mmfileGetItemCount(int *map, int item);

/**
 * Computes which teams the current mode and map allow.
 */
void checkAllowedTeams(void) {
    int i;
    memset(mpg.allowedteams, 1, 4);
    if (mpg.pad24[0] == 18 && mmtempbuffer[0] == 0x1324626) {
        if (((mpg.unk30 == 3 || mpg.unk30 == 1) && gv_teamplay.value && gv_useteamstarts.value)
            || (gamemodedata + mpg.unk30)->requiresStarts) {
            for (i = 0; i < 4; i++) {
                if (!mmfileGetItemCount(mmtempbuffer, i + 1)) mpg.allowedteams[i] = 0;
            }
        }
        if ((gamemodedata + mpg.unk30)->requiresBases) {
            for (i = 0; i < 4; i++) {
                if (!mmfileGetItemCount(mmtempbuffer, i + 5)) mpg.allowedteams[i] = 0;
            }
        }
    }
    if (mpg.unk30 == 4) {
        memset(mpg.allowedteams, 0, 4);
        mpg.allowedteams[1] = mpg.allowedteams[0] = 1;
    }
}
/**
 * Counts the active bots in a team or in all allowed teams.
 *
 * @param team Team number, or 0 for every team.
 * @return Number of bots.
 */
int countBots(int team) {
    int i;
    int count = 0;
    for (i = 0; i < 10; i++) {
        if (chrsel[i].active && chrsel[i].chr >= 0 && mpg.allowedteams[chrsel[i].team]) {
            if (team == 0) {
                count++;
            } else if (chrsel[i].team + 1 == team) {
                count++;
            }
        }
    }
    return count;
}
extern int playerteams[];
/**
 * Tells whether a team can be chosen in the current mode.
 *
 * @param team Team number.
 * @return 1 when selectable, else 0.
 */
int selectableTeam(int team) {
    int i;
    int count;
    int unavail;
    if (mpg.unk30 == 4) {
        return team == 1;
    }
    if (mpg.unk30 == 6) {
        return team == 1;
    }
    if (!mpg.allowedteams[team - 1]) {
        return 0;
    }
    count = 0;
    unavail = 0;
    {
    register int t __asm__("$10") = team;
    for (i = 0; i < 10; i++) {
        if (chrsel[i].active && chrsel[i].chr >= 0 && mpg.allowedteams[chrsel[i].team]) {
            if (chrsel[i].team + 1 != t) {
                count++;
            }
        }
    }
    }
    for (i = 0; i < frontmpg_numplayers; i++) {
        if (playerteams[i] >= 0) {
            if (playerteams[i] + 1 != team) {
                count++;
            }
        } else {
            unavail++;
        }
    }
    if (!unavail) {
        return count != 0;
    }
    return 1;
}
/**
 * Tells whether exactly one team can be chosen.
 *
 * @return The number of the team when there is one, else 0.
 */
int onlyoneselectableteam(void) {
    int last = 0;
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (selectableTeam(i + 1)) {
            last = i;
            count++;
        }
    }
    return (count == 1) ? last + 1 : 0;
}
#ifdef VERSION_US_1_1
extern u8 needOpponents[], needTeamMates[], needPlayers[], needStarts[];
__asm__(".set needOpponents, playerDialogTitleFormat + 0x6e0\n"
        ".set needTeamMates, playerDialogTitleFormat + 0x740\n"
        ".set needPlayers, playerDialogTitleFormat + 0x7b0\n"
        ".set needStarts, playerDialogTitleFormat + 0x808");
#else
#define needOpponents ((u8 *)languages[cur_language][429])
#define needTeamMates ((u8 *)languages[cur_language][430])
#define needPlayers ((u8 *)languages[cur_language][431])
#define needStarts ((u8 *)languages[cur_language][432])
#endif

/**
 * Checks that the match setup can start, and shows a message when it cannot.
 *
 * @return 1 when the match may start, else 0.
 */
int checkOkToGo(void) {
    int i, count;
    switch (mpg.unk30) {
    case 4:
        if (!countBots(2)) {
            frontStartMessage(0, needOpponents, 0x6464647f, 0);
            return 0;
        }
        if (!countBots(1)) {
            frontStartMessage(0, needTeamMates, 0x6464647f, 0);
            return 0;
        }
        break;
    case 6:
        break;
    default:
        if (!gv_teamplay.value) break;
        if (!countBots(0) && frontmpg_numplayers < 2) {
            frontStartMessage(0, needPlayers, 0x6464647f, 0);
            return 0;
        }
        if (mpg.pad24[0] == 18 && mmtempbuffer[0] == 0x1324626) {
            if (((mpg.unk30 == 3 || mpg.unk30 == 1) && gv_teamplay.value && gv_useteamstarts.value)
                || (gamemodedata + mpg.unk30)->requiresStarts) {
                count = 0;
                for (i = 0; i < 4; i++) {
                    if (mmfileGetItemCount(mmtempbuffer, i + 1)) count++;
                }
                if (count < 2) {
                    frontStartMessage(0, needStarts, 0x6464647f, 0);
                    return 0;
                }
            }
        }
    }
    return 1;
}
/**
 * Draws the icons of the human players of a team.
 *
 * @param team Team number.
 * @param x Horizontal cursor, advanced for each icon.
 * @param y Top edge, or negative to only advance the cursor.
 */
void drawTeamPlayers(int team, int *x, int y) {
    int i;
    for (i = 0; i < frontmpg_numplayers; i++) {
        if ((!gv_teamplay.value || playerteams[i] + 1 == team) && mpg_state[i] >= 4) {
            if (y >= 0) {
                int image = chrs[signonarray[signonGet(i)].prefs[21]].gender == 1 ? 23 : 22;
                guiDrawImage(image, 64, *x + 3, y + 1);
                guiDrawImage(image, 0x80800080, *x, y);
                *x += 16;
            } else {
                (*x)++;
            }
        }
    }
}

/**
 * Draws the icons of the bots of a team.
 *
 * @param team Team number.
 * @param x Horizontal cursor, advanced for each icon.
 * @param y Top edge, or negative to only advance the cursor.
 * @param flag Drawing flag passed to the icon draw.
 */
void drawTeamBots(int team, int *x, int y, int flag) {
    int i;
    for (i = 0; i < 10; i++) {
        if ((!gv_teamplay.value || (chrsel[i].team + 1 == team && mpg.allowedteams[chrsel[i].team]))
            && chrsel[i].active && chrsel[i].chr >= 0) {
            if (y >= 0) {
                u32 color;
                int image;
                if (gv_teamplay.value && flag)
                    color = (teamdata + team - 1)->colour;
                else
                    color = 0x80808080;
                image = chrs[chrsel[i].chr].gender == 1 ? 23 : 22;
                guiDrawImage(image, 64, *x + 3, y + 1);
                guiDrawImage(image, color, *x, y);
                *x += 16;
            } else {
                (*x)++;
            }
        }
    }
}

#ifdef VERSION_US_1_1
extern char s_bots[];
extern char s_nobots[];
#endif
/**
 * Draws the bot set label and its icons.
 *
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 */
void drawBotSet(int x, int y)
{
    char *label;
    int i;
#ifdef VERSION_US_1_1
    label = countBots(0) ? s_bots : s_nobots;
#else
    label = countBots(0) ? languages[cur_language][362] : languages[cur_language][363];
#endif
    if (mpg.unk30 != 6) {
        textOutline(x, y, label, menuitem_fgcol, menuitem_bgcol);
        if (countBots(0)) {
            y += 2;
            x += 32 + textWidth(label);
            if (!gv_teamplay.value) {
                drawTeamBots(0, &x, y, 0);
            } else {
                for (i = 0; i < 4; i++) {
                    drawTeamBots(i + 1, &x, y, 1);
                }
            }
        }
    }
}

void guiVGradient(int, int, int, int, u32, int, int);
#ifdef VERSION_US_1_1
extern char defendersLabel[], attackersLabel[];
__asm__(".set defendersLabel, playerDialogTitleFormat + 0x8b8\n"
        ".set attackersLabel, playerDialogTitleFormat + 0x8c8");
#endif

/**
 * Draws the rows of small character icons for each team.
 */
void drawLittleGuys(void)
{
    int i, left, width;
    register int y __asm__("$19");
    int right;
    int extra, shrink, large, largeWidth;
    register int available __asm__("$19");
    int count, x;

    if (mpg.unk30 == 6)
        return;
    if (!gv_teamplay.value) {
        int start = 20;
        int bottom = window.pad1c[1];
        y = bottom - 10;
        guiVGradient(16, bottom - 9, window.padc[0] - 17, bottom - 1, 0x50505080, 0, 128);
        drawTeamPlayers(0, &start, y);
        drawTeamBots(0, &start, y, 0);
        return;
    }
    if (!numAllowedTeams())
        return;
    width = (window.padc[0] - 32) / numAllowedTeams();
    available = width - 8;
    
    extra = shrink = 0;
    large = -1;
    for (i = 0; i < 4; i++) {
        if (mpg.allowedteams[i]) {
            count = 0;
            drawTeamPlayers(i + 1, &count, -1);
            drawTeamBots(i + 1, &count, -1, 0);
            if (count * 16 + 8 > width) {
                large = i;
                extra = count * 16 - available;
                if (numAllowedTeams() > 1)
                    shrink = extra / (numAllowedTeams() - 1);
                break;
            }
        }
    }
    largeWidth = width + extra;
    {
        register int bottom __asm__("$4") = window.pad1c[1];
        y = bottom - 10;
    }
    left = 16;
    for (i = 0; i < 4; i++) {
        if (!mpg.allowedteams[i])
            continue;
        {
            int span = width - shrink;
            if (i == large)
                span = largeWidth;
            right = left + span;
        }
        {
            register int edge __asm__("$4") = window.padc[0];
            register int test __asm__("$3") = edge - 16;
            /* Keep the clamp in the taken branch delay slot. */
            __asm__ volatile(".set push\n\t.set noreorder\n\tslt %1,%1,%0\n\tbnezl %1,1f\n\taddiu %0,%2,-16\n1:\n\t.set pop"
                : "+r"(right), "+&r"(test) : "r"(edge) : "memory");
        }
        guiVGradient(left, y + 1, right - 1, y + 9, (teamdata + i)->colour, 0, 128);
        x = left + 4;
        if (mpg.unk30 == 4) {
            fontflags |= 1;
#ifdef VERSION_US_1_1
            textOutline(left + 4, y + 2, i + 1 == 1 ? defendersLabel : attackersLabel, 0x40787880, 20608);
#else
            textOutline(left + 4, y + 2, i + 1 == 1 ? languages[cur_language][423] :
                        languages[cur_language][424], 0x40787880, 20608);
#endif
            fontflags &= ~1;
            x += (window.padc[0] - 32) / 5;
            count = 0;
            drawTeamPlayers(i + 1, &count, -1);
            drawTeamBots(i + 1, &count, -1, 0);
            if (x + count * 16 + 4 > right)
                x = right - (count * 16 + 4);
        }
        drawTeamPlayers(i + 1, &x, y);
        drawTeamBots(i + 1, &x, y, 0);
        left = right;
    }
}

/**
 * Draws a flashing warning with an icon.
 *
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param msg Warning text.
 */
void drawWarning(int x, int y, char *msg) {
    u32 col = ((u32)flashalpha << 24) | ((u32)flashalpha << 16) | 0x80;
    int old = textSelect(1);
    guiDrawImage(36, col, (float)x, (float)(y + 2));
    textOutline(x + 16, y, msg, col, 128);
    textSelect(old);
}
extern u8 quickflash;
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
void dlDrawLine(int x0, int y0, int x1, int y1, u32 col);

/**
 * Draws the audio and video options page and the screen position guide.
 *
 * @param page Page being drawn.
 */
void audiovideo_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (page->cur == 5) {
        int left = window.x + 2;
        int y = window.y;
        int right = window.w - 2;
        int bottom = window.h;
        u32 corner = 0x800000 | quickflash;
        u32 edge = 0x7f7f7f00 | flashalpha;
        dlFillRectangle(left, y + 2, left + 200, y + 11, corner);
        dlFillRectangle(left, y + 12, left + 20, y + 52, corner);
        dlFillRectangle(right - 200, y + 2, right, y + 11, corner);
        dlFillRectangle(right - 19, y + 12, right, y + 52, corner);
        dlFillRectangle(right - 19, bottom - 52, right, bottom - 2, corner);
        dlFillRectangle(right - 200, bottom - 12, right - 20, bottom - 2, corner);
        dlFillRectangle(left, bottom - 52, left + 19, bottom - 2, corner);
        dlFillRectangle(left + 20, bottom - 12, left + 200, bottom - 2, corner);
        dlDrawLine(left, y + 2, right, y + 2, edge);
        dlDrawLine(left, bottom - 2, right, bottom - 2, edge);
        dlDrawLine(left, y + 2, left, bottom - 3, edge);
        dlDrawLine(right, y + 2, right, bottom - 3, edge);
    }
}
extern PageDef40 audiovideo_page;
extern MenuDef audiovideo_menu;
extern MenuItem i04b00[];
extern FrontGameVar gv_playmusic;
extern FrontGameVar gv_playsound;
#ifdef VERSION_US_1_1
extern char s_audiovideo[];
#endif
/**
 * Ticks the audio and video options page.
 *
 * @param page Page being ticked.
 */
void audiovideo_pageTick(PageInfo *page)
{
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(s_audiovideo, &audiovideo_page);
#else
    pageSet(languages[cur_language][120], &audiovideo_page);
#endif
    frontfxTick(0);
    if (gv_playmusic.value) {
        i04b00[1].itemflags &= ~0x4040;
    } else {
        i04b00[1].itemflags |= 0x4040;
    }
    if (gv_playsound.value) {
        i04b00[3].itemflags &= ~0x4040;
    } else {
        i04b00[3].itemflags |= 0x4040;
    }
    menutick(page, &audiovideo_menu);
    page->numboxes = std_menumake(page->boxes, &audiovideo_menu);
}
/**
 * Nudges the stage position of characters whose model is off center.
 *
 * @param p Stage prop of the character.
 */
void tlhAdjustChrPosition(CharProp *p) {
    switch (p->chr->id) {
    case 2:
    case 27:
    case 28:
    case 62:
        p->x += -0.95;
        p->y += 0.0f;
        p->z += 0.3;
        break;
    case 40:
    case 46:
    case 60:
        p->x += 0.0;
        p->y += 0.0f;
        p->z += 0.29;
        break;
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0aa0_0ab0.s\"");
#endif
extern CharProp *chrprops[4], *stageprop[4], *gun[4], *gun2[4];
extern int propdrawflag[4], gundrawflag[4], gundrawflag2[4];
extern int fe_animation_list[][5];
void obFreeTextures(int id);
void propDelete(CharProp *p);
/* The EE passes the preview coordinates in a separate floating point register bank. */
CharProp *previewChrNew(int type, int head, int alt, int chrnum,
                       float x, float y, float z, float angle, int pad, int bbox) __asm__("chrNew");
void obInstSetAnim(FrontAnimOb *ob, int anim, float frame);
void animStopImmediately(void);

/**
 * Puts a character on the stage of a player.
 *
 * @param player Player index.
 * @param chr Character number.
 */
void selectChar(int player, int chr) {
    int i, n;
    CharProp *p;
    if (stageprop[player]) {
        propDelete(stageprop[player]);
        stageprop[player] = 0;
        propdrawflag[player] = 0;
    }
    if (gun[player]) {
        propDelete(gun[player]);
        gun[player] = 0;
        gundrawflag[player] = 0;
    }
    if (gun2[player]) {
        propDelete(gun2[player]);
        gun2[player] = 0;
        gundrawflag2[player] = 0;
    }
    if (chrprops[player]) {
        n = 0;
        for (i = 0; i < 4; i++) {
            if (chrprops[i] && chrprops[i]->ob->id == chrprops[player]->ob->id) n++;
        }
        if (n == 1) obFreeTextures(chrprops[player]->ob->id);
        propDelete(chrprops[player]);
        chrprops[player] = 0;
    }
    p = previewChrNew(chr, chr, 1, player, 0.0f, 0.0f, 0.0f, 0.0f, -1, 1);
    p->player = player;
    p->flags |= 0x01000000;
    p->flags &= ~0x0e000000;
    p->unk158 = 0;
    if (chr >= 41 && chr <= 43) {
        obInstSetAnim(p->ob, fe_animation_list[chr][0], 0.0f);
    } else if (chr == 29) {
        obInstSetAnim(p->ob, fe_animation_list[chr][0], 0.55f);
    } else {
        obInstSetAnim(p->ob, fe_animation_list[chr][0], 1.0f);
    }
    p->unk158 = 0;
    p->x = currentplayer->pos[0] + currentplayer->forward[0] * 2.3f;
    p->y = currentplayer->pos[1] + currentplayer->forward[1] * 2.3f - 1.0f;
    p->z = currentplayer->pos[2] + currentplayer->forward[2] * 2.3f;
    tlhAdjustChrPosition(p);
    chrprops[player] = p;
}
/**
 * Turns a stage character to an angle.
 *
 * @param p Stage prop of the character.
 * @param angle New angle in degrees.
 */
void rotateChar(CharProp *p, float angle) {
    p->angle = angle;
    p->chr->angle = angle;
    p->unk50 = 0;
}
typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    FrontAnimOb *ob;
    unsigned char pad24[12];
    float pos[3];
#ifdef VERSION_US_1_1
    unsigned char pad3c[500];
#else
    unsigned char pad3c[516];
#endif
    int player;
} FrontStage;

extern FrontStage *stage[4];
extern float fxStageOffset[4];
void matrixRotY(float *matrix, float radians);
void matrixVecRotAligned(float *matrix, float *v);
int dlSetZB(int mode);
void obInstGfx(FrontAnimOb *ob, int pass);

#define DRAW_PREVIEW(prop, enabled, pass) \
    if (prop[front->unk0] && enabled[front->unk0] && !(prop[front->unk0]->flags & 0x100)) \
        obInstGfx(prop[front->unk0]->ob, pass)

/**
 * Draws the stage character with its transform.
 *
 * @param p Stage prop of the character.
 */
void drawChar(CharProp *p) {
    float matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int zb;
    offset[0] = p->ob->offset[0];
    offset[1] = p->ob->offset[1];
    offset[2] = p->ob->offset[2];
    matrixRotY(matrix, p->heading * 3.1415927f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    p->x += offset[0];
    switch (p->chr->id) {
    case 40:
    case 46:
    case 60:
        rotateChar(p, 198.0f);
        break;
    default:
        rotateChar(p, 180.0f);
        break;
    }
    p->z += offset[2];
    if (stageprop[front->unk0] && propdrawflag[front->unk0]) {
        offset[0] = stageprop[front->unk0]->ob->offset[0];
        offset[1] = stageprop[front->unk0]->ob->offset[1];
        offset[2] = stageprop[front->unk0]->ob->offset[2];
        matrixRotY(matrix, stageprop[front->unk0]->heading * 3.1415927f / 180.0f);
        matrixVecRotAligned(matrix, offset);
        stageprop[front->unk0]->x += offset[0];
        stageprop[front->unk0]->z += offset[2];
        stageprop[front->unk0]->angle = 180.0f;
        stageprop[front->unk0]->heading = 180.0f;
    }
    if (p->flags & 1) {
#ifdef VERSION_US_1_1
        dlSetBlend(1);
#else
        dlSetBlend(0);
#endif
        zb = dlSetZB(3);
        obInstGfx(p->ob, 0);
        DRAW_PREVIEW(gun, gundrawflag, 0);
        DRAW_PREVIEW(gun2, gundrawflag2, 0);
        if (stage[front->unk0]) obInstGfx(stage[front->unk0]->ob, 0);
        DRAW_PREVIEW(stageprop, propdrawflag, 0);
#ifdef VERSION_US_1_1
        dlSetBlend(2);
#else
        dlSetBlend(1);
#endif
        dlSetZB(2);
        obInstGfx(p->ob, 1);
        DRAW_PREVIEW(gun, gundrawflag, 1);
        DRAW_PREVIEW(gun2, gundrawflag2, 1);
        DRAW_PREVIEW(stageprop, propdrawflag, 1);
        dlSetZB(zb);
    }
    p->x += fxStageOffset[front->unk0];
    stage[front->unk0]->pos[0] += fxStageOffset[front->unk0];
    if (stageprop[front->unk0]) stageprop[front->unk0]->x += fxStageOffset[front->unk0];
}
#undef DRAW_PREVIEW
/**
 * Draws the left and right arrows around the character name.
 *
 * @param y Top edge in pixels.
 * @param text Name text that sets the arrow spacing, or null.
 */
void drawSelectCharArrows(int y, char *text) {
    int width = 400 >> window.xwide;
    float arrowY;
    if (text && width < textWidth(text)) {
        width = textWidth(text);
    }
    arrowY = y + 3;
    guiDrawImage(20, 0x00800080, (float)(window.centerX - width / 2 - 18), arrowY);
    guiDrawImage(21, 0x00800080, (float)(window.centerX + width / 2), arrowY);
}
extern void drawSelectCharArrowsCall(int y, char *text) __asm__("drawSelectCharArrows");

/**
 * Draws the name of a character in the box of a page.
 *
 * @param page Page holding the box.
 * @param id Box id.
 * @param name Name text.
 * @param selected Non zero when the character is selected.
 */
void drawCharName(PageInfo *page, u16 id, char *name, int selected) {
    Box *box = frontGetBox(page, id);
    if (box) {
        int y = window.y + box->y;
        u32 color;
        int flags;
        if (selected) {
            drawSelectCharArrowsCall(y, name);
            {
                register u32 rgb __asm__("$16");
                register u32 selectedColor __asm__("$2");
                register u32 phase __asm__("$3");
                /* Match the EE compiler's ordering of the color immediates. */
                __asm__ volatile("lui %0,0x7f7f\n\t"
                                 "lw %2,%3\n\t"
                                 "lui %1,0x4078\n\t"
                                 "ori %0,%0,0x7f80\n\t"
                                 "ori %1,%1,0x7880\n\t"
                                 "andi %2,%2,0x20\n\t"
                                 "movn %0,%1,%2"
                                 : "=&r"(rgb), "=&r"(selectedColor), "=&r"(phase)
                                 : "m"(tickframenum));
                color = rgb;
            }
            flags = 20608;
        } else {
            color = menuitem_fgcol;
            flags = menuitem_bgcol;
        }
        textOutline(window.centerX - textWidth(name) / 2, y, name, color, flags);
    }
}
extern int framenum;
#ifdef VERSION_US_1_1
extern char *handicapstrings[];
extern char handicapTitle[];
__asm__(".set handicapTitle, playerDialogTitleFormat + 0xa70");
#else
extern s16 handicapstrings[];
#define handicapTitle languages[cur_language][421]
#endif
/**
 * Draws the character select page of one player.
 *
 * @param page Page being drawn.
 */
void chrplayer_pageDraw(PageInfo *page) {
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    int chr = prefs[21];
    Box *box;
    int rect[4];
    int x, y, old;
    u32 fg, bg, selected;
    char *s;
    if (front->unk0 > 0) menuitemHighlight(page);
    fxSelectCharGfx();
    box = frontGetBox(page, page->cur);
    if (box && box->unk14) {
        rect[0] = window.centerX - window.padc[0] / 4;
        rect[1] = window.y + box->y + 1;
        rect[2] = window.centerX + window.padc[0] / 4;
        rect[3] = window.y + box->y + box->h - 1;
        dlFillRectangle(rect[0], rect[1], rect[2], rect[3], flashalpha | 0x8000);
    }
    switch (mpg_state[front->unk0]) {
    case 2:
#ifdef VERSION_US_1_1
        drawCharNameCall(page, 1, chrs[chr].name, 1);
#else
        drawCharNameCall(page, 1, languages[cur_language][chrs[chr].name_idx], 1);
#endif
        break;
    case 3:
#ifdef VERSION_US_1_1
        s = handicapstrings[prefs[23]];
#else
        s = languages[cur_language][handicapstrings[prefs[23]]];
#endif
        x = window.centerX - textWidth(s) / 2;
        y = window.y + frontGetBox(page, 1)->y;
        textOutline(x, y, s, (framenum & 32) ? 0x7f7f7f80 : 0x40787880, 20608);
        drawSelectCharArrowsCall(y, s);
        s = handicapTitle;
        textOutline(window.centerX - textWidth(s) / 2, y - 12, s, menuitem_fgcol, menuitem_bgcol);
        break;
    case 4:
        if (page->numboxes) {
            int x, y;
            char *s;
            register int ty __asm__("$5");
#ifdef VERSION_US_1_1
            register int phase __asm__("$5");
            s = (teamdata + playerteams[front->unk0])->name;
            phase = tickframenum;
            selected = (phase & 32) ? 0x7f7f7f80 : 0x40787880;
#else
            s = languages[cur_language][teamdata[playerteams[front->unk0]].name];
            selected = (tickframenum & 32) ? 0x7f7f7f80 : 0x40787880;
#endif
            old = textSelect(2);
            box = frontGetBox(page, 1);
            ty = window.y;
            y = ty + box->y;
            x = window.centerX - (180 >> window.xwide);
            guiHGradient(x, y - 1, x + (360 >> window.xwide),
                         y + ((fontflags & 1) ? curfont->width >> 1 : curfont->width),
                         (teamdata + playerteams[front->unk0])->colour, 128, 0);
            fg = page->cur == 1 ? selected : menuitem_fgcol;
            bg = page->cur == 1 ? 20608 : menuitem_bgcol;
            textOutline(window.centerX - textWidth(s) / 2, y, s, fg, bg);
            textSelect(old);
            if (page->cur == 1) {
                register int center __asm__("$3");
                register int ax __asm__("$6");
                center = window.centerX;
                ax = center - (200 >> window.xwide) - 18;
                {
                    register float ay __asm__("$f13") = y + 3;
                    guiDrawImage(20, 0x800080, ax, ay);
                }
                center = window.centerX;
                ax = center + (200 >> window.xwide);
                guiDrawImage(21, 0x800080, ax, y + 3);
            }
        }
        break;
    }
}
void obResetTextures(void);
/**
 * Deletes the stage props of all players.
 */
void resetchrprops(void)
{
    int i, j, n;
    for (i = 0; i < 4; i++) {
        n = 0;
        if (chrprops[i]) {
            for (j = 0; j < 4; j++) {
                if (chrprops[j] && chrprops[j]->ob->id == chrprops[i]->ob->id) {
                    n++;
                }
            }
            if (n == 1) {
                obFreeTextures(chrprops[i]->ob->id);
            }
            propDelete(chrprops[i]);
            chrprops[i] = 0;
        }
    }
    obResetTextures();
}
extern MenuDef chrselect_main_menu, chrselect_main_menu_p234;
extern MenuDef chrselect_handicap_menu, chrselect_team_menu;
extern MenuDef chrselect_ready_waiting, chrselect_ready_go;
extern FrontGameVar gv_handicaps;
extern int fxCurChr[4], fxNewChr[4], fxStageDirection[4], fxSelect[4];
void fxSelectCharTick(int story);
void fxSelectCharLeft(int story);
void fxSelectCharRight(int story);
void fxSelectCharInit(int player, int chr);
void fxSelectCharFlashInit(int player);
void animTick(PageInfo *page);
void joyClearButs(int player, int mask);
void frontmpgStartGame(void);

/**
 * Ticks the character select page of one player, handling choice, team and confirm.
 *
 * @param page Page being ticked.
 */
void chrplayer_pageTick(PageInfo *page) {
    MenuDef *m = 0;
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    int i, team;
    fxSelectCharTick(0);
    animTick(page);
    switch (mpg_state[front->unk0]) {
    case 2:
        playerteams[front->unk0] = -1;
        if (!front->unk0 && (joyNewBut(0) & 16)) {
            pageOut();
            return;
        }
        joyClearButs(front->unk0, 16);
        if (((joyNewBut(front->unk0) & 0x840) || fxSelect[front->unk0]) && page->cur == 1) {
            if (fxCurChr[front->unk0] == fxNewChr[front->unk0]) fxSelect[front->unk0] = 1;
            if (!fxStageDirection[front->unk0]) {
                fxSelectCharFlashInit(front->unk0);
                fxSelect[front->unk0] = 0;
                if (!gv_handicaps.value) goto chooseTeam;
                mpg_state[front->unk0] = 3;
                m = &chrselect_handicap_menu;
                joyClearAll(0);
                break;
            }
        }
        if (page->cur == 1) {
            for (i = 0; (u32)i < sizeof(characterorder); i++)
                if (characterorder[i] == prefs[21]) break;
            if ((front->flags & 16) && fxStageDirection[front->unk0] != -1) {
                soundStart(140, 0);
                fxSelectCharLeft(0);
                fxSelectCharInit(front->unk0, prefs[21]);
            } else if ((front->flags & 32) && fxStageDirection[front->unk0] != 1) {
                soundStart(140, 0);
                fxSelectCharRight(0);
                fxSelectCharInit(front->unk0, prefs[21]);
            }
        }
        m = front->unk0 > 0 ? &chrselect_main_menu_p234 : &chrselect_main_menu;
        break;
    case 3:
        m = &chrselect_handicap_menu;
        if (front->flags & 48) {
            int handicap = prefs[23];
            soundStart(140, 0);
            if (front->flags & 16) {
                if (--handicap < 0) handicap = 6;
            } else if (front->flags & 32) {
                soundStart(140, 0);
                if (++handicap > 6) handicap = 0;
            }
            if (prefs[23] != handicap) prefs[23] = handicap;
        } else if (joyNewBut(front->unk0) & 0x840) {
            soundStart(140, 0);
chooseTeam:
            if (gv_teamplay.value) {
                team = onlyoneselectableteam();
                if (!team) {
                    mpg_state[front->unk0] = 4;
                    page->cur = 1;
                    playerteams[front->unk0] = prefs[20];
                    m = &chrselect_team_menu;
                    joyClearAll(front->unk0);
                    break;
                }
                playerteams[front->unk0] = team - 1;
            }
            mpg_state[front->unk0] = 5;
            joyClearAll(front->unk0);
            goto waiting;
        } else if (joyNewBut(front->unk0) & 16) {
backToCharacter:
            mpg_state[front->unk0] = 2;
            page->cur = 1;
            fxSelectCharFlashInit(front->unk0);
            actingsoundStop(front->unk0);
            return;
        }
        break;
    case 4:
        while (!selectableTeam(playerteams[front->unk0] + 1)) {
            if (++playerteams[front->unk0] >= 4) playerteams[front->unk0] = 0;
        }
        if (page->cur == 1) {
            if (front->flags & 16) {
                soundStart(140, 0);
                do {
                    if (--playerteams[front->unk0] < 0) playerteams[front->unk0] = 3;
                } while (!selectableTeam(playerteams[front->unk0] + 1));
            } else if (front->flags & 32) {
                soundStart(140, 0);
                do {
                    if (++playerteams[front->unk0] >= 4) playerteams[front->unk0] = 0;
                } while (!selectableTeam(playerteams[front->unk0] + 1));
            }
        }
        if (joyNewBut(front->unk0) & 0x840) {
            soundStart(140, 0);
            prefs[20] = playerteams[front->unk0];
            mpg_state[front->unk0] = 5;
            joyClearAll(front->unk0);
            goto waiting;
        }
        if (joyNewBut(front->unk0) & 16) {
backToHandicap:
            if (!gv_handicaps.value) goto backToCharacter;
            soundStart(142, 0);
            mpg_state[front->unk0] = 3;
            m = &chrselect_handicap_menu;
            joyClearAll(front->unk0);
        } else m = &chrselect_team_menu;
        break;
    case 5:
waiting:
        page->cur = 0;
        if (joyNewBut(front->unk0) & 16) {
            if (!gv_teamplay.value) goto backToHandicap;
            if (onlyoneselectableteam()) goto backToCharacter;
            soundStart(142, 0);
            mpg_state[front->unk0] = 4;
            page->cur = 1;
            joyClearButs(front->unk0, 16);
            return;
        }
        m = &chrselect_ready_waiting;
        if (!front->unk0) {
            for (i = 0; i < frontmpg_numplayers; i++) {
                if (mpg_state[i] != 5) break;
            }
            if (i == frontmpg_numplayers) {
                if (joyNewBut(0) & 0x840) {
                    soundStart(143, 0);
                    animStopImmediately();
                    frontmpgStartGame();
                    setStates(6);
                }
                m = &chrselect_ready_go;
            }
        }
        break;
    case 6:
        break;
    }
    if (m) {
        switch (frontmpg_numplayers) {
        case 1: m->y = 170; break;
        case 2: m->y = 300; break;
        default: m->y = 150; break;
        }
        menutick(page, m);
        page->numboxes = std_menumake(page->boxes, m);
    }
}

/**
 * Draws the arcade character select page.
 *
 * @param page Page being drawn.
 */
void characterselect_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    splitpageDraw(page, &chrplayer_page);
}
/**
 * Restores the full screen window after the split pages are drawn.
 *
 * @note The window height is 256 in eu and 224 in the other versions.
 */
void characterselect_pageDrawAfter(void) {
#ifdef VERSION_EU
    windowSet(0, 0, 639, 255);
#else
    windowSet(0, 0, 639, 223);
#endif
    dlSetClip(window.x, window.y, window.w, window.h);
    windowGfx();
    drawLittleGuys();
}
extern u32 allowedcheats;
u32 cheatsChrSelect(void);
void fxSelectCharReset(void);
void fxSelectCharInit(int player, int chr);
void fxCreateStage(int player);
/**
 * Ticks the arcade character select page.
 *
 * @param page Page being ticked.
 */
void characterselect_pageTick(PageInfo *page)
{
    int i;
    pageSet(0, &characterselect_page);
    allowedcheats = cheatsArcade() & cheatsChrSelect();
    frontfxTick(2);
    if (mpg_state[front->unk0] == 1) {
        fxSelectCharReset();
        splitpageInit(&chrplayer_page);
        setStates(2);
        for (i = 0; i < frontmpg_numplayers; i++) {
            int *prefs = signonarray[signonGet(i)].prefs;
            while (!chrPlayable(prefs[21])) {
                if (++prefs[21] >= 80) {
                    prefs[21] = 0;
                }
            }
            fxCreateStage(i);
            fxSelectCharInit(i, prefs[21]);
        }
    }
    splitpageTick(page, &chrplayer_page);
}
FrontStage *propNew(int type, float x, float y, float z, float angle);

/**
 * Creates the stage prop and camera of a player.
 *
 * @param player Player index.
 */
void fxCreateStage(int player) {
    FrontStage *p = stage[player];
    FrontStageCamera *camera;
    if (!p) {
        stage[player] = propNew(497, 0.0f, 0.0f, 0.0f, 180.0f);
        p = stage[player];
    }
    camera = currentplayer;
    p->player = player;
    p->pos[0] = camera->pos[0] + camera->forward[0] * 2.3f;
    p->flags |= 0x01000000;
    p->pos[1] = camera->pos[1] + camera->forward[1] * 2.3f - 1.0f;
    p->pos[2] = camera->pos[2] + camera->forward[2] * 2.3f;
}
extern int fxCurChr[4], fxNewChr[4], fxStageDirection[4], fxStageSkip[4];
extern float theta[4][3], phi[4][3], lighty[4][3];
extern float fxStageScalar[4], fxStageSpeed[4];
extern int fxSelect[4], frontambient;

/**
 * Resets the stage animation state of all players.
 */
void fxSelectCharReset(void) {
    int i;
    for (i = 0; i < 4; i++) {
        fxStageScalar[i] = 0.0f;
        fxStageOffset[i] = 0.0f;
        fxStageDirection[i] = 0;
        fxCurChr[i] = -1;
        fxNewChr[i] = -1;
        fxSelect[i] = 0;
        fxCameraFlash[i] = 0;
        fxCameraFlashScalar[i] = 0.0f;
#ifdef VERSION_US_1_1
        fxStageSpeed[i] = 0.05f;
#else
        fxStageSpeed[i] = 3.0f;
#endif
        theta[i][0] = 270.0f;
        theta[i][1] = 270.0f;
        theta[i][2] = 270.0f;
        phi[i][0] = 180.0f;
        phi[i][1] = 180.0f;
        phi[i][2] = 180.0f;
        lighty[i][0] = 1.5f;
        lighty[i][1] = 1.5f;
        lighty[i][2] = 1.5f;
        actingsound[i] = -1;
    }
    frontambient = 0;
}
/**
 * Selects the previous character on the stage.
 *
 * @param story Non zero in story mode, where the choice swaps between two characters.
 */
void fxSelectCharLeft(int story) {
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    if (story) {
        StoryEntry *level = &storydata[mpg.story_lvl];
        prefs[21] = prefs[21] != (u16)level->unk4 ? (u16)level->unk4 : (u16)level->unk6;
    } else {
        int i = 0;
        while ((unsigned int)i < sizeof(characterorder) && characterorder[i] != prefs[21]) {
            i++;
        }
        do {
            if (--i < 0) {
                i = sizeof(characterorder) - 1;
            }
        } while (!chrPlayable(characterorder[i]));
        if (prefs[21] != characterorder[i]) {
            prefs[21] = characterorder[i];
        }
    }
}

/**
 * Selects the next character on the stage.
 *
 * @param story Non zero in story mode, where the choice swaps between two characters.
 */
void fxSelectCharRight(int story) {
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    if (story) {
        StoryEntry *level = &storydata[mpg.story_lvl];
        prefs[21] = prefs[21] != (u16)level->unk4 ? (u16)level->unk4 : (u16)level->unk6;
    } else {
        int i = 0;
        while ((unsigned int)i < sizeof(characterorder) && characterorder[i] != prefs[21]) {
            i++;
        }
        do {
            if ((unsigned int)++i >= sizeof(characterorder)) {
                i = 0;
            }
        } while (!chrPlayable(characterorder[i]));
        if (prefs[21] != characterorder[i]) {
            prefs[21] = characterorder[i];
        }
    }
}
/**
 * Stops the acting sound of a player.
 *
 * @param idx Player index.
 */
void actingsoundStop(int idx) {
    if (actingsound[idx] >= 0) {
        soundDelayStop(actingsound[idx]);
        actingsound[idx] = -1;
    }
}
extern float fxStageAlt[4];

/**
 * Starts the stage transition to a new character.
 *
 * @param player Player index.
 * @param chr Character number.
 */
void fxSelectCharInit(int player, int chr) {
    if (fxCurChr[player] != -1) {
        if (front->flags & 0x10) {
            fxStageDirection[player] = -1;
        } else {
            fxStageDirection[player] = 1;
        }
    } else {
        fxCurChr[player] = chr;
        selectChar(player, chr);
    }
    fxNewChr[player] = chr;
    fxStageSkip[player] = 0;
    fxStageAlt[player] = 1.0f;
    actingsoundStop(player);
}
extern float updateframesf;
extern double fabs(double x);
#ifdef VERSION_US_1_1
#define STAGE_FAST 0.075f
#define STAGE_NORMAL 0.05f
#define STAGE_STEP(p) fxStageSpeed[p]
#define FLASH_STEP (updateframesf * 0.08f)
#else
#ifdef VERSION_EU
#define STAGE_FRAME (1.0f / 50.0f)
#else
#define STAGE_FRAME (1.0f / 60.0f)
#endif
#define STAGE_FAST 4.5f
#define STAGE_NORMAL 3.0f
#define STAGE_STEP(p) (fxStageSpeed[p] * updateframesf * STAGE_FRAME)
#define FLASH_STEP (updateframesf * 4.8f * STAGE_FRAME)
#endif

/* The EE uses 32-bit address addition for the two fxNewChr loads. */
__asm__(".macro la reg, symbol\n"
        "lui \\reg, %hi(\\symbol)\n"
        "addiu \\reg, \\reg, %lo(\\symbol)\n"
        ".endm");
/**
 * Advances the stage transition and animation of a player's character.
 *
 * @param story Non zero in story mode.
 */
void fxSelectCharTick(int story) {
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    if (fxStageDirection[front->unk0] == -1) {
        if (fxStageSkip[front->unk0]) fxStageSpeed[front->unk0] = STAGE_FAST;
        else fxStageSpeed[front->unk0] = STAGE_NORMAL;
        fxStageScalar[front->unk0] -= STAGE_STEP(front->unk0);
        if (fxNewChr[front->unk0] != fxCurChr[front->unk0]) {
            if (fxStageScalar[front->unk0] <= -1.0f) {
                selectChar(front->unk0, fxNewChr[front->unk0]);
                fxCurChr[front->unk0] = fxNewChr[front->unk0];
                fxStageScalar[front->unk0] = 1.0f;
                if (front->flags & 0x100) fxStageSkip[front->unk0] = 1;
                else fxStageSkip[front->unk0] = 0;
            }
        } else {
            if (fxStageSkip[front->unk0] && !(front->flags & 0x100)) {
                fxStageSkip[front->unk0] = 0;
                fxStageAlt[front->unk0] = 1.0f / fxStageScalar[front->unk0];
            }
            if (fxStageScalar[front->unk0] <= 0.0f) {
                if (fxStageSkip[front->unk0] == 1) {
                    fxSelectCharLeft(story);
                    fxNewChr[front->unk0] = prefs[21];
                } else {
                    fxNewChr[front->unk0] = -1;
                    fxStageDirection[front->unk0] = 0;
                    fxStageScalar[front->unk0] = 0.0f;
                }
            }
        }
    } else if (fxStageDirection[front->unk0] == 1) {
        if (fxStageSkip[front->unk0]) fxStageSpeed[front->unk0] = STAGE_FAST;
        else fxStageSpeed[front->unk0] = STAGE_NORMAL;
        fxStageScalar[front->unk0] += STAGE_STEP(front->unk0);
        if (fxNewChr[front->unk0] != fxCurChr[front->unk0]) {
            if (fxStageScalar[front->unk0] >= 1.0f) {
                selectChar(front->unk0, fxNewChr[front->unk0]);
                fxCurChr[front->unk0] = fxNewChr[front->unk0];
                fxStageScalar[front->unk0] = -1.0f;
                if (front->flags & 0x200) fxStageSkip[front->unk0] = 1;
                else fxStageSkip[front->unk0] = 0;
            }
        } else {
            if (fxStageSkip[front->unk0] && !(front->flags & 0x200)) {
                fxStageSkip[front->unk0] = 0;
                fxStageAlt[front->unk0] = 1.0f / fabs(fxStageScalar[front->unk0]);
            }
            if (fxStageScalar[front->unk0] >= 0.0f) {
                if (fxStageSkip[front->unk0]) {
                    fxSelectCharRight(story);
                    fxNewChr[front->unk0] = prefs[21];
                } else {
                    fxNewChr[front->unk0] = -1;
                    fxStageDirection[front->unk0] = 0;
                    fxStageScalar[front->unk0] = 0.0f;
                }
            }
        }
    }
    if (fxStageSkip[front->unk0]) {
        fxStageOffset[front->unk0] = fxStageScalar[front->unk0] * -2.7f;
    } else {
        fxStageOffset[front->unk0] = fxStageScalar[front->unk0] * fabs(fxStageScalar[front->unk0])
            * -2.7f * fxStageAlt[front->unk0];
    }
    if (fxCameraFlash[front->unk0]) {
        fxCameraFlashScalar[front->unk0] += FLASH_STEP;
        if (fxCameraFlashScalar[front->unk0] >= 1.0f) {
            fxCameraFlash[front->unk0] = 0;
            fxCameraFlashScalar[front->unk0] = 0;
        }
    }
    if (frontmpg_numplayers >= 2)
        phi[front->unk0][0] = 180.0f - fxStageScalar[front->unk0] * 180.0f;
    else
        phi[front->unk0][0] = 180.0f - fxStageScalar[front->unk0] * 60.0f;
}
__asm__(".purgem la");
#undef STAGE_FAST
#undef STAGE_NORMAL
#undef STAGE_STEP
#undef STAGE_FRAME
#undef FLASH_STEP

extern int gamestate;
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
#ifdef VERSION_US_1_1
#define FXSEL_BLEND_ADD 2
#define FXSEL_BLEND_NORMAL 1
#else
#define FXSEL_BLEND_ADD 1
#define FXSEL_BLEND_NORMAL 0
#endif
/**
 * Draws the stage character and the camera flash.
 */
void fxSelectCharGfx(void) {
    int n;
    drawChar(chrprops[front->unk0]);
    n = front->unk0;
    if (fxCameraFlash[n] && gamestate != 5 && gamestate != 6) {
        float f = fxCameraFlashScalar[n] + fxCameraFlashScalar[n];
        float h, d, e;
        int alpha;
        if (f > 1.0f) {
            f = 2.0f - f;
        }
        h = (float)window.pad1c[1];
        d = h * 0.5f * f;
        alpha = (int)(f * 127.0f);
        e = h - d;
        dlSetBlend(FXSEL_BLEND_ADD);
        dlFillRectangle(window.x, window.y, window.w, window.h, alpha | 0x7f7f7f00);
        dlSetBlend(FXSEL_BLEND_NORMAL);
        dlFillRectangle(window.x, window.y, window.w, (int)((float)window.y + d), 0x7f000000);
        dlFillRectangle(window.x, (int)((float)window.y + e), window.w, window.h, 0x7f000000);
        dlSetBlend(FXSEL_BLEND_ADD);
    }
}
/**
 * Starts the camera flash of a player and plays its sound.
 *
 * @param idx Player index.
 */
void fxSelectCharFlashInit(int idx) {
    fxCameraFlash[idx] = 1;
    fxCameraFlashScalar[idx] = 0;
    soundStart(146, 0);
}
extern FrontGameVar gv_spawngun, gv_handicaps, gv_bagshoot;

/**
 * Sets the default game options and mode option tables.
 */
void gameoptionsMake(void) {
    int i;
    gv_handicaps.value = 0;
    gv_spawngun.value = 1;
    gv_bagshoot.value = 0;
    for (i = 0; i < 8; i++) {
        GmOptions *o = &gmoptions[i];
        memset(o, 0, sizeof(*o));
        o->opts[0] = 1;
        o->opts[1] = 1;
        o->opts[2] = 1;
        o->opts[7] = 0;
        o->opts[6] = 0;
        switch (i) {
        case 1:
            o->opts[0] = 0;
            o->opts[3] = 5;
            break;
        case 3:
            o->opts[0] = 0;
            o->opts[4] = 20;
            o->opts[3] = 0;
            break;
        case 4:
        case 6:
            o->opts[5] = 0;
            o->opts[3] = 0;
            break;
        case 2:
        case 5:
            o->opts[3] = 0;
            o->opts[5] = 10;
            break;
        }
    }
}
#ifdef VERSION_US_1_1
__asm__(
	".include \"asm/data/front/front_mpg.c.0/rodata.0ae8_0bc0.s\"\n"
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"s_select:\n"
	"\t.asciz \"^2 Select\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.03c8_03d0.s\"");
#endif
/**
 * Loads the saved options of a game mode into the option variables.
 *
 * @param idx Game mode index.
 */
void getGameModeOptions(int idx) {
    GmOptions *o = &gmoptions[idx];
    gvSetValue((GvVal *)&gv_teamplay, o->opts[0]);
    gvSetValue((GvVal *)&gv_friendfire, o->opts[1]);
    gvSetValue((GvVal *)&gv_dispradar, o->opts[2]);
    gvSetValue((GvVal *)&gv_timelimit, o->opts[3]);
    gvSetValue((GvVal *)&gv_killlimit, o->opts[4]);
    gvSetValue((GvVal *)&gv_scorelimit, o->opts[5]);
    gvSetValue((GvVal *)&gv_scoremethod, o->opts[6]);
    gvSetValue((GvVal *)&gv_oneshotkill, o->opts[7]);
}
/**
 * Saves the option variables into the options of a game mode.
 *
 * @param idx Game mode index.
 */
void storeGameModeOptions(int idx) {
    GmOptions *o = &gmoptions[idx];
    o->opts[0] = gv_teamplay.value;
    o->opts[1] = gv_friendfire.value;
    o->opts[2] = gv_dispradar.value;
    o->opts[3] = gv_timelimit.value;
    o->opts[4] = gv_killlimit.value;
    o->opts[5] = gv_scorelimit.value;
    o->opts[6] = gv_scoremethod.value;
    o->opts[7] = gv_oneshotkill.value;
}
/**
 * Draws the arcade options page.
 *
 * @param page Page being drawn.
 */
void arcadeoptions_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
#ifdef VERSION_EU
    drawBotSet(364, 240);
#else
    drawBotSet(364, 206);
#endif
}
extern MenuItem null_menuitem, i0410[], bagtag_menuitems[], ctf_menuitems[];
extern MenuItem deathmatch_menuitems[], escort_menuitems[], knockout_menuitems[], laststand_menuitems[];
extern MenuDef arcadeoptions_menu;
extern PageDef40 chrsets_page;
#ifdef VERSION_US_1_1
extern char optionsTitle[], optionsEdit[], optionsMinutes[], optionsPoints[];
__asm__(".set optionsTitle, s_story - 0x50\n"
        ".set optionsEdit, s_story - 0x48\n"
        ".set optionsMinutes, s_story - 0x40\n"
        ".set optionsPoints, s_story - 0x38");
#else
#define optionsTitle languages[cur_language][124]
#define optionsEdit languages[cur_language][231]
#define optionsMinutes languages[cur_language][229]
#define optionsPoints languages[cur_language][230]
#endif

/**
 * Ticks the arcade options page and shows the hint of the focused item.
 *
 * @param page Page being ticked.
 */
void arcadeoptions_pageTick(PageInfo *page) {
    MenuItem *items, *slots;
    int count;
    char *hint;
    int i, j;
    pageSet(optionsTitle, &arcadeoptions_page);
    frontfxTick(0);
    botsetInit(gv_chrset.value);
    checkAllowedTeams();
    slots = i0410 + 1;
    items = 0;
    count = 0;
    hint = 0;
    for (i = 0; i < 10; i++) slots[i] = null_menuitem;
    switch (mpg.unk30) {
    case 1: items = bagtag_menuitems; count = 8; break;
    case 2: items = ctf_menuitems; count = 6; break;
    case 3: items = deathmatch_menuitems; count = 10; break;
    case 4: items = escort_menuitems; count = 4; break;
    case 5: items = knockout_menuitems; count = 6; break;
    case 6: items = laststand_menuitems; count = 3; break;
    }
    for (i = 0; i < count; i++) {
        slots[i] = items[i];
        slots[i].id = i + 2;
        slots[i].dir[0] = i > 0 ? i + 1 : 14;
        slots[i].dir[1] = i < count - 1 ? i + 3 : 12;
    }
    i0410[11].dir[0] = count + 1;
#ifdef VERSION_US_1_1
    i0410[0].text = (void *)gamemodedata[mpg.unk30].name;
#else
    i0410[0].text = languages[cur_language][(short)gamemodedata[mpg.unk30].name];
#endif
    for (i = 1; i <= 10; i++) {
        if (i0410[i].data == &gv_teamplay) {
            for (j = 1; j <= 10; j++) {
                if (i0410[j].data == &gv_useteamstarts || i0410[j].data == &gv_friendfire) {
                    if (gv_teamplay.value) i0410[j].itemflags &= ~0x4040;
                    else i0410[j].itemflags |= 0x4040;
                }
            }
            break;
        }
    }
#ifndef VERSION_US_1_1
    if (cur_language) {
        i0410[11].itemflags &= ~0x100;
        i0410[12].itemflags &= ~0x100;
    }
#endif
#ifdef VERSION_EU
    i0410[11].flags = 133;
    i0410[12].flags = 149;
    i0410[13].flags = 174;
    if (count == 10) {
        i0410[11].flags = 141;
        i0410[12].flags = 157;
        i0410[13].flags = 178;
    }
#else
    i0410[11].flags = 111;
    i0410[12].flags = 125;
    i0410[13].flags = 146;
    if (count == 10) {
        i0410[11].flags = 118;
        i0410[12].flags = 132;
        i0410[13].flags = 150;
    }
#endif
    if (mpg.unk30 == 6) {
        if (page->cur == 12 || page->cur == 13) page->cur = 14;
        i0410[12].itemflags |= 0x4200;
        i0410[11].itemflags |= 0x4200;
    } else {
        i0410[12].itemflags &= ~0x4200;
        i0410[11].itemflags &= ~0x4200;
    }
    switch (page->cur) {
    case 12: case 13: hint = optionsEdit; break;
    case 14:
#ifdef VERSION_US_1_1
        hint = s_select;
#else
        hint = languages[cur_language][128];
#endif
        break;
    }
    i0410[15].text = hint;
    storeGameModeOptions(mpg.unk30);
    if (joyNewBut(front->unk0) & 0x40) {
        switch (page->cur) {
        case 14:
start:
            if (checkOkToGo()) {
                checkNoGuns();
                setStates(1);
                frontPageSet(0, &characterselect_page);
                pageIn(page);
            } else soundStart(142, 0);
            break;
        case 12: frontPageSet(0, &weapons_page); pageIn(page); break;
        case 13: frontPageSet(0, &chrsets_page); pageIn(page); break;
        }
    } else if (joyNewBut(front->unk0) & 0x800) goto start;
    if (page->cur == 12) {
        if (front->flags & 16) weaponSetDec();
        else if (front->flags & 32) weaponSetInc();
        front->flags &= ~48;
    } else if (page->cur == 13) {
        if (front->flags & 16) chrsetDec();
        else if (front->flags & 32) chrsetInc();
        front->flags &= ~48;
    }
    menutick(page, &arcadeoptions_menu);
    page->numboxes = std_menumake(page->boxes, &arcadeoptions_menu);
    gv_timelimit.units = gv_timelimit.value > 0 ? optionsMinutes : 0;
    gv_scorelimit.units = gv_scorelimit.value > 0 ? optionsPoints : 0;
    gv_killlimit.units = gv_killlimit.value > 0 ? optionsPoints : 0;
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0be8_0d70.s\"");
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.03e8_0450.s\"");
#endif
/**
 * Applies a change of a cheat option, turning off the cheats that conflict with it.
 *
 * @param val Changed option value.
 */
void cheatOnChange(int *val) {
    int idx = (FrontGameVar *)val - gv_cheats;
    int bit = 1 << idx;
    if (bit & 0x3) {
        selectedcheats &= ~0x3;
    } else if (bit & 0xc0) {
        selectedcheats &= ~0xc0;
    } else if (bit & 0x1f00) {
        selectedcheats &= ~0x1f00;
    }
    if (*val) {
        selectedcheats |= bit;
    } else {
        selectedcheats &= ~bit;
    }
}
typedef struct {
    u16 count, rows;
    short x, y;
    int pad;
    u8 scroll[4];
} CheatList;
extern CheatList cheats_list;

/**
 * Draws the cheats page with its scroll arrows.
 *
 * @param page Page being drawn.
 */
void cheats_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (cheats_list.rows < cheats_list.count) {
        int x;
        register u32 col __asm__("$18");
        register u32 alpha __asm__("$2") = flashalpha;
        register int left __asm__("$3") = cheats_list.x;
        register u32 value __asm__("$4") = alpha;
        register u32 red __asm__("$5") = value << 16;
        /* Keep the EE colour packing and coordinate calculations in order. */
        __asm__("" : "+r"(alpha), "+r"(value), "+r"(left), "+r"(red) : : "memory");
        alpha = (alpha >> 1) << 24;
        __asm__("" : "+r"(left), "+r"(alpha));
        x = left - 32;
        __asm__("" : "+r"(value), "+r"(alpha), "+r"(red) : : "memory");
        alpha |= 0x80;
        value = (value << 8) | red;
        col = alpha | value;
        if (cheats_list.scroll[0]) {
            guiDrawImage(6, col, x, cheats_list.y + 2);
        }
        {
            register int rows __asm__("$6") = cheats_list.rows;
            if (cheats_list.scroll[0] < cheats_list.count - rows) {
                register int row __asm__("$3") = cheats_list.y + (rows - 1) * 11;
                register int y __asm__("$2") = row + 2;
                guiDrawImage(5, col, x, y);
            }
        }
    }
}
extern MenuDef cheats_menu;
extern MenuItem cheats_mi[15];
extern FrontGameVar gv_cheat;
typedef struct {
#ifdef VERSION_US_1_1
    char *name;
#else
    s16 name, pad;
#endif
    int data[2];
} CheatDef;
extern CheatDef cheatdefs[];
#ifdef VERSION_US_1_1
extern char arcadeCheats[], storyCheats[];
__asm__(".set arcadeCheats, playerDialogTitleFormat + 0xbb8\n.set storyCheats, playerDialogTitleFormat + 0xbc8");
#endif

/**
 * Ticks the cheats page, listing the cheats that the mode allows.
 *
 * @param page Page being ticked.
 */
void cheats_pageTick(PageInfo *page) {
    int i, j, count;
    MenuItem *item;
    u32 allowed = mpg.unk4 & 0x40 ? cheatsArcade() : cheatsStory();
#ifdef VERSION_US_1_1
    char *title = mpg.unk4 & 0x40 ? arcadeCheats : storyCheats;
#else
    char *title = mpg.unk4 & 0x40 ? languages[cur_language][233] : languages[cur_language][234];
#endif
    mtree[mtreepos - 1].title = 0;
    pageSet(title, &cheats_page);
    frontfxTick(0);
    memset(cheats_mi, 0, sizeof(cheats_mi));
    item = cheats_mi;
    for (j = i = 0; i < 15; i++) {
        if (allowed & (unlockedcheats & (1 << i))) {
            item->id = 1000 + j++;
            item++;
        }
    }
    count = j;
    item = cheats_mi;
    for (j = i = 0; i < 15; i++) {
        if (allowed & (unlockedcheats & (1 << i))) {
            gv_cheats[i] = gv_cheat;
            gv_cheats[i].value = (selectedcheats & unlockedcheats) & (1 << i) ? 1 : 0;
#ifdef VERSION_US_1_1
            item->text = cheatdefs[i].name;
#else
            item->text = languages[cur_language][cheatdefs[i].name];
#endif
            item->unk4 = 0;
            item->flags = 0;
            item->itemflags = 4;
            item->data = &gv_cheats[i];
            item->dir[0] = j > 0 ? cheats_mi[j - 1].id : cheats_mi[count - 1].id;
            item->dir[1] = j < count - 1 ? cheats_mi[j + 1].id : cheats_mi[0].id;
            j++;
            item++;
        }
    }
    cheats_list.count = count;
    cheats_list.rows = count > 15 ? 15 : count;
    menutick(page, &cheats_menu);
    page->numboxes = std_menumake(page->boxes, &cheats_menu);
}
typedef struct {
    char name[32];
    u32 timestamp;
    u16 block, length;
} MapEntry;
typedef struct {
    u32 crc, state;
    int count;
    MapEntry files[100];
} MapDirectory;
extern MapDirectory *mapdir1;
#ifdef VERSION_EU
extern int firstmap __asm__("firstmap__003c8aa8");
extern int numdispfiles __asm__("numdispfiles__003ca17c");
extern u8 mfstate __asm__("mfstate__003ca180");
extern MenuDef mapfile_menu __asm__("mapfile_menu__00354bd8");
#elif defined(VERSION_US_1_1)
extern int firstmap __asm__("firstmap__003a2c30");
extern int numdispfiles __asm__("numdispfiles__003a466c");
extern u8 mfstate __asm__("mfstate__003a4670");
extern MenuDef mapfile_menu __asm__("mapfile_menu__00349638");
#else
extern int firstmap __asm__("firstmap__003ae840");
extern int numdispfiles __asm__("numdispfiles__003aff74");
extern u8 mfstate __asm__("mfstate__003aff78");
extern MenuDef mapfile_menu __asm__("mapfile_menu__00354840");
#endif
void frontGetPageSize(PageInfo *page, int *rect);
int mcseqPollCount(void);
char *rtcFormatTime(u32 time);

/**
 * Draws the map file picker page.
 *
 * @param page Page being drawn.
 * @note The list height is 180 in eu and 160 in the other versions.
 */
void arcade_mmload_pageDraw(PageInfo *page) {
#ifdef VERSION_EU
    enum { HEIGHT = 180 };
#else
    enum { HEIGHT = 160 };
#endif
    int rect[4], i;
    u32 colour;
    Box *box;
    frontGetPageSize(page, rect);
    rect[0] = (s16)mapfile_menu.x - 20;
    rect[2] = (s16)mapfile_menu.x + 510;
    rect[1] = (s16)mapfile_menu.y - 5;
    rect[3] = (s16)mapfile_menu.y + HEIGHT;
    zoomboxDraw(rect[0], rect[1], rect[2], rect[3], 10368,
        page - front->pages == front->numpages - 1 ? 0x7f7f7f7f : 0x3f3f3f7f);
    if (mfstate != 3 && mfstate != 4) return;
    if (!(mpg.unk4 & 16) && mcseqPollCount() <= 0) return;
    colour = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 0x80;
    if (page - front->pages == front->numpages - 1) {
        box = frontGetBox(page, page->cur);
        if (box) {
            int y = window.y + box->y;
            dlFillRectangle(rect[0] + 20, y + 1, rect[2], y + box->h - 1, flashalpha | 0x8000);
        }
        menuitemHighlight(page);
    }
    if (firstmap > 0) guiDrawImage(6, colour, window.centerX, (s16)mapfile_menu.y + 16);
    if (mapdir1->count - (firstmap + numdispfiles) > 0)
        guiDrawImage(5, colour, window.centerX, (s16)mapfile_menu.y + HEIGHT - 33);
    if (numdispfiles > 0 && !(mpg.unk4 & 16)) {
        box = frontGetBox(page, 1);
        if (box) {
            for (i = 0; i < numdispfiles; i++, box++) {
                char *time = rtcFormatTime(mapdir1->files[firstmap + i].timestamp);
                int y, width;
                time[8] = 0;
                y = box->y;
                fontflags |= 2;
                width = textWidth(time + 9) + 10;
                textOutline(rect[2] - width, y, time + 9, menuitem_fgcol, menuitem_bgcol);
                width = textWidth(time) + 110;
                textOutline(rect[2] - width, y, time, menuitem_fgcol, menuitem_bgcol);
                fontflags &= ~2;
            }
        }
    }
}
#ifdef VERSION_EU
extern MenuItem mi_dirtop __asm__("mi_dirtop__00354da8");
extern MenuItem mi_dirfile __asm__("mi_dirfile__00354dc8");
extern MenuItem mi_dirempty __asm__("mi_dirempty__00354de8");
extern MenuItem mi_dirback __asm__("mi_dirback__00354e08");
extern unsigned int entrynum __asm__("entrynum__003ca184");
extern int curmapentry __asm__("curmapentry__003ca188");
extern char titletop[] __asm__("titletop__01fbfa70");
extern char dispfiles[][34] __asm__("dispfiles__01fbfab0");
extern MapEntry entryinfo __asm__("entryinfo__01fbfc08");
#elif defined(VERSION_US_1_1)
extern MenuItem mi_dirtop __asm__("mi_dirtop__00349808");
extern MenuItem mi_dirfile __asm__("mi_dirfile__00349828");
extern MenuItem mi_dirempty __asm__("mi_dirempty__00349848");
extern MenuItem mi_dirback __asm__("mi_dirback__00349868");
extern unsigned int entrynum __asm__("entrynum__003a4674");
extern int curmapentry __asm__("curmapentry__003a4678");
extern char titletop[] __asm__("titletop__01fbb6c0");
extern char dispfiles[][34] __asm__("dispfiles__01fbb6e0");
extern MapEntry entryinfo __asm__("entryinfo__01fbb838");
#else
extern MenuItem mi_dirtop __asm__("mi_dirtop__00354a10");
extern MenuItem mi_dirfile __asm__("mi_dirfile__00354a30");
extern MenuItem mi_dirempty __asm__("mi_dirempty__00354a50");
extern MenuItem mi_dirback __asm__("mi_dirback__00354a70");
extern unsigned int entrynum __asm__("entrynum__003aff7c");
extern int curmapentry __asm__("curmapentry__003aff80");
extern char titletop[] __asm__("titletop__01fc2ff0");
extern char dispfiles[][34] __asm__("dispfiles__01fc3030");
extern MapEntry entryinfo __asm__("entryinfo__01fc3188");
#endif
void mmfileDirReset(void);
void mmfileDirBuiltinMaps(void);
int mmfileDirSize(void);
int mmfileOffset(int block);
int mmfileLoadBuiltinMap(int n);
int crcCheck(void *data, int size, u32 crc);
void mcseqPollLoop(void);
char *mcseqSlotGetShortName(void);
extern unsigned int strlen(const char *);
#ifdef VERSION_US_1_1
extern char mapLoadTitle[] __asm__("playerDialogTitleFormat+3096");
extern char mapPath[] __asm__("playerDialogTitleFormat+3120");
extern char sampleMaps[];
__asm__(".set sampleMaps, playerDialogTitleFormat + 3168");
extern char badDirectory[] __asm__("playerDialogTitleFormat+3184");
extern char noCard[] __asm__("playerDialogTitleFormat+3216");
extern char mapSlotFmt[] __asm__("playerDialogTitleFormat+3256");
extern char badMapVersion[] __asm__("playerDialogTitleFormat+3272");
extern char badMapData[] __asm__("playerDialogTitleFormat+3320");
extern char mapLoadFailed[] __asm__("playerDialogTitleFormat+3360");
#define MAP_TEXT(id, text) text
#else
extern char mapPath[] __asm__("playerDialogTitleFormat+1000");
extern char badMapVersion[] __asm__("playerDialogTitleFormat+1048");
#ifdef VERSION_EU
extern char mapSlotFmt[] __asm__("firstmap__003c8aa8+8");
#else
extern char mapSlotFmt[] __asm__("firstmap__003ae840+8");
#endif
#define MAP_TEXT(id, text) languages[cur_language][id]
#endif

/**
 * Ticks the map file picker, which reads the map directory and loads the chosen map.
 *
 * @param page Page being ticked.
 */
void arcade_mmload_pageTick(PageInfo *page) {
    MenuItem *item;
    int i, y, len, state, offset;
    switch (mfstate) {
    case 0:
        if (mapdir1->state) {
            mfstate = 2;
            return;
        }
        mcseqUnvalidateCards();
        mcseqLoad(1, MAP_TEXT(486, mapLoadTitle), MAP_TEXT(472, signonLoadingText),
            mapPath, mapdir1, mmfileDirSize(), 0);
        mcseqAddOption((int)MAP_TEXT(488, sampleMaps));
        mfstate = 1;
        mpg.unk4 &= ~16;
        curmapentry = -1;
        firstmap = 0;
        return;
    case 1:
        if (mcseqGetState() != 1) return;
        mcseqWindowClose();
        switch (mcseqGetResult()) {
        case 1:
            if (!crcCheck(&mapdir1->state, mmfileDirSize() - 4, mapdir1->crc)) {
                frontStartMessage(0, MAP_TEXT(239, badDirectory), 0x7f3c3c7f, 0);
                mmfileDirReset();
                mapdir1->state = 1;
                mfstate = 2;
                return;
            }
            mfstate = 2;
            return;
        case 9:
            mmfileDirBuiltinMaps();
            mfstate = 2;
            mpg.unk4 |= 16;
            return;
        case 4:
            front->numpages = 1;
            frontStartMessage(0, MAP_TEXT(240, noCard), 0x6464647f, 0);
            return;
        case 8:
            front->numpages = 1;
            return;
        case 5:
            mmfileDirReset();
            mapdir1->state = 1;
            mfstate = 2;
            return;
        default:
            mmfileDirReset();
            mapdir1->state = -666;
            mfstate = 2;
            return;
        }
    case 2:
        if (!(mpg.unk4 & 16)) mcseqPollLoop();
        if (mapdir1->count > 0)
            page->cur = curmapentry >= 0 ? curmapentry - firstmap + 1 : 1;
        else if (mapdir1->state != -666) page->cur = 1;
        else page->cur = 666;
    case 3:
        numdispfiles = mapdir1->count - firstmap;
        if (numdispfiles > 10) numdispfiles = 10;
        /* The menu header is followed by its fourteen item slots. */
        item = (MenuItem *)(&mapfile_menu + 1);
        mapfile_menu.count = 0;
#ifdef VERSION_US_1_1
        if (mpg.unk4 & 16) __builtin_memcpy(titletop, sampleMaps, 12);
        else if (mcseqSlotGetLongName())
            strcpy(titletop, vafmt(mapSlotFmt, mcseqSlotGetLongName()));
#else
        if (mpg.unk4 & 16) strcpy(titletop, languages[cur_language][488]);
        else if (mcseqSlotGetLongName())
            strcpy(titletop, vafmt(mapSlotFmt, languages[cur_language][241], mcseqSlotGetShortName()));
#endif
        if ((mpg.unk4 & 16) || mcseqSlotGetLongName()) {
            *item++ = mi_dirtop;
            mapfile_menu.count++;
        }
        for (i = 0, y = 25; i < numdispfiles; i++, item++) {
            *item = mi_dirfile;
            item->flags = y;
            len = 0;
            strcpy(dispfiles[i], mapdir1->files[firstmap + i].name);
            while (textWidth(dispfiles[i]) > 260) {
                len = strlen(dispfiles[i]);
                if (len == 1) break;
                dispfiles[i][len - 1] = 0;
            }
            if (len) {
                dispfiles[i][len - 1] = '.';
                dispfiles[i][len] = '.';
                dispfiles[i][len + 1] = '.';
                dispfiles[i][len + 2] = 0;
            }
            item->text = dispfiles[i];
            item->id = i + 1;
            item->dir[0] = i;
            item->dir[1] = i < numdispfiles - 1 ? i + 2 : 0;
            mapfile_menu.count++;
#ifdef VERSION_EU
            y += 12;
#else
            y += 10;
#endif
        }
        /* The empty list places Back one slot after the message. */
        if (mapdir1->state == -666 || !mapdir1->count) {
            *item++ = mi_dirempty;
            mapfile_menu.count++;
            *item = mi_dirback;
            mapfile_menu.count++;
        } else {
            *item = mi_dirback;
            mapfile_menu.count++;
        }
        mfstate = 4;
    case 4:
        if (!(mpg.unk4 & 16)) {
            state = mcseqGetState();
            switch (state) {
            case 6:
            case 7:
                goto reload;
            case 8:
                if (mapdir1->count) goto reload;
                break;
            }
            if (!mcseqPollCount()) break;
        }
        if (joyNewBut(0) & 0x80) {
reload:
            mmfileDirReset();
            mfstate = 0;
            return;
        }
        entrynum = page->cur - 1 + firstmap;
        if (page->cur == 1 && (front->flags & 4)) {
            soundStart(140, 0);
            if (--firstmap < 0) {
                firstmap = mapdir1->count < 10 ? 0 : mapdir1->count - 10;
                page->cur = mapdir1->count > 10 ? 10 : mapdir1->count;
            }
            front->flags &= ~60;
            mfstate = 3;
        } else if (page->cur == numdispfiles && (front->flags & 8)) {
            soundStart(140, 0);
            if (++firstmap > mapdir1->count - 10) {
                firstmap = 0;
                page->cur = 1;
            }
            front->flags &= ~60;
            mfstate = 3;
        } else if (joyNewBut(0) & 0x10) {
            soundStart(142, 0);
            front->numpages = 1;
            return;
        } else if ((joyNewBut(0) & 0x40) && entrynum < mapdir1->count) {
            if (mpg.unk4 & 16) {
                if (!mmfileLoadBuiltinMap(entrynum)) {
                    front->numpages = 1;
                    frontStartMessage(0, badMapVersion, 0x7f3c3c7f, 0);
                    return;
                }
                mpg.unk4 |= 128;
                front->numpages = 1;
                return;
            }
            offset = mmfileOffset(mapdir1->files[entrynum].block);
            __builtin_memcpy(&entryinfo, &mapdir1->files[entrynum], sizeof(MapEntry));
            mcseqLoad(1, MAP_TEXT(472, signonLoadingText), 0, mapPath, mmtempbuffer, entryinfo.length, offset);
            mfstate = 5;
            return;
        } else menutick(page, &mapfile_menu);
        break;
    case 5:
        if (mcseqGetState() != 1) break;
        mcseqWindowClose();
        if (mcseqGetResult() == 1) {
            if (!crcCheck(mmtempbuffer, entryinfo.length - 4,
                    *(u32 *)((char *)mmtempbuffer + entryinfo.length - 4))) {
                mmtempbuffer[0] = 0;
                front->numpages = 1;
                frontStartMessage(0, MAP_TEXT(242, badMapData), 0x6464647f, 0);
                return;
            }
            if (mmtempbuffer[0] != 0x1324626 || mmtempbuffer[1] != 114) {
                mmtempbuffer[0] = 0;
                front->numpages = 1;
                frontStartMessage(0, badMapVersion, 0x7f3c3c7f, 0);
                return;
            }
            front->numpages = 1;
            mpg.unk4 |= 128;
            return;
        }
        mmtempbuffer[0] = 0;
        front->numpages = 1;
        frontStartMessage(0, MAP_TEXT(243, mapLoadFailed), 0x6464647f, 0);
        mfstate = 2;
    }
    page->numboxes = std_menumake(page->boxes, &mapfile_menu);
}
#undef MAP_TEXT

#ifdef VERSION_US_1_1
__asm__(
	".include \"asm/data/front/front_mpg.c.0/rodata.0db4_0dd8.s\"\n"
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"s_select_level:\n"
	"\t.asciz \"Select Level\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.0de8_0e30.s\"\n"
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"s_select_challenge:\n"
	"\t.asciz \"Select Challenge\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.0e48_1150.s\"\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.p1.s\"\n"
);
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.0494_04b0.s\"");
#endif
/**
 * Stores a changed tile set option in the loaded map file.
 *
 * @param val New option value.
 * @note Does nothing unless a map file is loaded.
 */
void tileset_onchange(u16 *val) {
    if (mmtempbuffer[0] == 0x1324626) {
        ((u16 *)mmfileGetInfo(mmtempbuffer))[4] = *val;
    }
}
extern PageDef40 arcade_mmload_page;
char *lvGetNameFromNum(int num);
#ifdef VERSION_US_1_1
extern char mapMakerName[];
__asm__(".set mapMakerName, playerDialogTitleFormat + 0xd98");
#endif

/**
 * Draws the arcade mode page.
 *
 * @param page Page being drawn.
 */
void arcade_pageDraw(PageInfo *page) {
    int old, x, y, right;
    Box *box;
    char *name;

    pagebackgroundGfx(page);
    if (front->numpages >= 2 && front->pages[1].def == &arcade_mmload_page) return;
    old = textSelect(2);
    right = window.w;
    box = frontGetBox(page, 2);
    x = box->x;
    y = box->y;
    if (front->numpages < 2) {
        if (mpg.playerFlags[0] & 0x10) guiDrawImage(20, 0x800080, x - 32, y + 5);
        if (mpg.playerFlags[0] & 0x20) guiDrawImage(21, 0x800080, right - 64, y + 5);
    }
    if (mpg.pad24[0] != 18) {
        name = lvGetNameFromNum(mpg.pad24[1]);
    } else {
#ifdef VERSION_US_1_1
        name = mapMakerName;
#else
        name = languages[cur_language][250];
#endif
    }
    textOutline(x, y, name, 0x40787880, 20608);
    if (mpg.pad24[0] == 18 && mmtempbuffer[0] == 0x1324626) {
        char *info = mmfileGetInfo(mmtempbuffer);
        x = box->x;
#ifdef VERSION_EU
        y = window.y + 38;
#else
        y = window.y + 32;
#endif
        textSelect(2);
        textOutline(x, y, info + 12, 0x40787880, 20608);
        info += 44;
        if (info) {
            x += 32;
            y += 18;
            textSelect(1);
            textOutline(x, y, info, menuitem_fgcol, menuitem_bgcol);
        }
    }
    textSelect(old);
}
extern PageDef40 arcade_page;
extern MenuDef arcade_menu1;
extern MenuItem i0400[];
extern int arcadelevels[], setup_tileset[];
extern u8 gmtab[][2];
#ifdef VERSION_EU
extern FrontGameVar gv_tileset __asm__("gv_tileset__00354e98");
#elif defined(VERSION_US_1_1)
extern FrontGameVar gv_tileset __asm__("gv_tileset__003498f8");
#else
extern FrontGameVar gv_tileset __asm__("gv_tileset__00354b00");
#endif
int *lvGetARCADESetup(int level);
void gameDeferedReset(void *start);
#ifdef VERSION_US_1_1
extern char arcadeTitle[], loadMapTitle[], editMapTitle[], arcadeOptionsTitle[];
__asm__(".set arcadeTitle, playerDialogTitleFormat + 0xda8\n"
        ".set loadMapTitle, playerDialogTitleFormat + 0xdb8\n"
        ".set editMapTitle, playerDialogTitleFormat + 0xdc8\n"
        ".set arcadeOptionsTitle, s_story - 0x28");
#else
#define arcadeTitle languages[cur_language][121]
#define loadMapTitle languages[cur_language][408]
#define editMapTitle languages[cur_language][409]
#define arcadeOptionsTitle languages[cur_language][252]
#endif

/**
 * Ticks the arcade mode page and picks the game mode and level.
 *
 * @param page Page being ticked.
 */
void arcade_pageTick(PageInfo *page) {
    int prev, next, i;
    int count;
    int modes[6];
    int *setup;
    MenuItem *item;
    s16 y;
    char *hint;
    mtree[mtreepos - 1].title = 0;
    pageSet(arcadeTitle, &arcade_page);
    frontfxTick(0);
    if (front->numpages >= 2 && front->pages[1].def == &arcade_mmload_page) return;
    mpg.playerFlags[0] &= ~48;
    next = mpg.pad24[0];
    do {
        if (++next >= 19) next = 0;
    } while (!levelAvail(arcadelevels[next]));
    mpg.playerFlags[0] |= 32;
    prev = mpg.pad24[0];
    do {
        if (--prev < 0) prev = 18;
    } while (!levelAvail(arcadelevels[prev]));
    mpg.playerFlags[0] |= 16;
    if (page->cur >= 2) {
        if (front->flags & 16) {
            if (mpg.playerFlags[0] & 16) {
                mpg.pad24[0] = prev;
                soundStart(140, 0);
            } else soundStart(142, 0);
        } else if (front->flags & 32) {
            if (mpg.playerFlags[0] & 32) {
                mpg.pad24[0] = next;
                soundStart(140, 0);
            } else soundStart(142, 0);
        }
    }
    mpg.pad24[1] = arcadelevels[mpg.pad24[0]];
    if (mpg.pad24[0] == 18 && mmtempbuffer[0] == 0x1324626) {
        setup_tileset[0] = *(int *)mmfileGetInfo(mmtempbuffer);
        i0400[0].itemflags &= ~0x4200;
    } else i0400[0].itemflags |= 0x4200;
    if ((mpg.unk4 & 128) && mpg.pad24[0] == 18 && mmtempbuffer[0] == 0x1324626) {
        gv_tileset.value = ((u16 *)mmfileGetInfo(mmtempbuffer))[4];
        mpg.unk4 &= ~128;
        page->cur = 3;
    }
    y = i0400[1].flags + 15;
    hint = 0;
    setup = lvGetARCADESetup(mpg.pad24[1]);
    mpg.unk38 = 0;
    item = &i0400[2];
    for (i = 0; i < 6; i++) item[i].itemflags |= 0x4240;
    if (mpg.pad24[0] != 18 || mmtempbuffer[0] == 0x1324626) {
        for (i = 0; i < 6; i++) {
            if (gmtab[i][0] == 6 && frontmpg_numplayers >= 3) continue;
            if (setup && (*setup & gmtab[i][1])) {
                item->flags = y;
                item->itemflags &= ~0x4240;
#ifdef VERSION_US_1_1
                item->text = (void *)gamemodedata[gmtab[i][0]].name;
#else
                item->text = languages[cur_language][(s16)gamemodedata[gmtab[i][0]].name];
#endif
                if (*setup & (gmtab[i][1] << 7)) item->itemflags |= 64;
                item++;
                modes[mpg.unk38++] = i;
                y += ((fontflags & 1) ? curfont->width >> 1 : curfont->width) - 1;
            }
        }
    }
    count = mpg.unk38;
    if (mpg.pad24[0] == 18) {
        if (count > 0) y += 9;
        item->flags = y;
        item->itemflags &= ~0x4240;
        item->text = loadMapTitle;
        item++;
        y += ((fontflags & 1) ? curfont->width >> 1 : curfont->width) - 1;
        item->flags = y;
        item->itemflags &= ~0x4240;
        item->text = editMapTitle;
        count += 2;
    }
    if (page->cur >= count + 3) page->cur = count + 2;
    if (page->cur >= 3 && !(i0400[page->cur - 1].itemflags & 64)) {
#ifdef VERSION_US_1_1
        hint = s_select;
#else
        hint = languages[cur_language][128];
#endif
    }
    i0400[9].text = hint;
    i0400[10].text = cheatOption(cheatsArcade());
    if ((joyNewBut(0) & 32) && cheatsArcade()) {
        mpg.unk4 |= 64;
        frontPageSet(0, &cheats_page);
        pageIn(page);
    } else if (joyNewBut(0) & 0x840) {
        if ((unsigned)(page->cur - 3) < (unsigned)mpg.unk38) {
            if (!(menuitem(&arcade_menu1, page->cur)->itemflags & 64)) {
                mtree[mtreepos].title = arcadeOptionsTitle;
                frontPageSet(0, &arcadeoptions_page);
                pageIn(page);
                mpg.unk30 = gmtab[modes[page->cur - 3]][0];
                getGameModeOptions(mpg.unk30);
            }
        } else if (page->cur == mpg.unk38 + 3) {
            mmfileDirReset();
            frontPageSet(front->numpages, &arcade_mmload_page);
            mfstate = 0;
            soundStart(140, 0);
        } else if (page->cur == mpg.unk38 + 4) {
            GameParams start;
            memset(&start, 0, sizeof(start));
            start.level = 103;
            start.localPlayers = start.players = 1;
            start.bots = 0;
            start.mode = 0;
            start.difficulty = 0;
            start.flags = 0;
            gameDeferedReset(&start);
            mpg.unk0 = 5;
            soundStart(140, 0);
        }
    }
    menutick(page, &arcade_menu1);
    page->numboxes = std_menumake(page->boxes, &arcade_menu1);
}

/**
 * Draws the story character select page of one player.
 *
 * @param page Page being drawn.
 */
void storychrsel_pageDraw(PageInfo *page) {
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    if (front->unk0 > 0) {
        menuitemHighlight(page);
    }
    fxSelectCharGfx();
    if (mpg_state[front->unk0] == 2) {
        int chr = prefs[21];
#ifdef VERSION_US_1_1
        drawCharNameCall(page, 1, chrs[chr].name, 1);
#else
        drawCharNameCall(page, 1, languages[cur_language][chrs[chr].name_idx], 1);
#endif
    }
}
extern MenuDef storychrsel_menu, chrselect_ready_waiting, chrselect_ready_go;
void fxSelectCharTick(int a);
void animTick(PageInfo *page);
void joyClearButs(int player, int mask);
void frontmpgStartGame(void);

/**
 * Ticks the story character select page of one player.
 *
 * @param page Page being ticked.
 */
void storychrsel_pageTick(PageInfo *page) {
    MenuDef *m = 0;
    int *prefs = signonarray[signonGet(front->unk0)].prefs;
    int i;
    fxSelectCharTick(1);
    animTick(page);
    switch (mpg_state[front->unk0]) {
    case 2:
        if (!front->unk0 && (joyNewBut(0) & 0x10)) {
            pageOut();
            return;
        }
        joyClearButs(front->unk0, 16);
        if ((joyNewBut(front->unk0) & 0x840) || fxSelect[front->unk0]) {
            if (page->cur == 1) {
                if (fxCurChr[front->unk0] == fxNewChr[front->unk0]) fxSelect[front->unk0] = 1;
                if (!fxStageDirection[front->unk0]) {
                    fxSelectCharFlashInit(front->unk0);
                    fxSelect[front->unk0] = 0;
                    mpg_state[front->unk0] = 5;
                    page->cur = 0;
                    return;
                }
                break;
            }
        } else if (page->cur == 1) {
            if ((front->flags & 16) && fxStageDirection[front->unk0] != -1) {
                soundStart(140, 0);
                fxSelectCharLeft(1);
                fxSelectCharInit(front->unk0, prefs[21]);
            } else if ((front->flags & 32) && fxStageDirection[front->unk0] != 1) {
                soundStart(140, 0);
                fxSelectCharRight(1);
                fxSelectCharInit(front->unk0, prefs[21]);
            }
        }
        m = &storychrsel_menu;
        break;
    case 5:
        if (joyNewBut(front->unk0) & 0x10) {
            mpg_state[front->unk0] = 2;
            page->cur = 1;
            fxSelectCharFlashInit(front->unk0);
            actingsoundStop(front->unk0);
            joyClearButs(front->unk0, 16);
        }
        m = &chrselect_ready_waiting;
        if (!front->unk0) {
            for (i = 0; i < frontmpg_numplayers; i++) {
                if (mpg_state[i] != 5) break;
            }
            if (i == frontmpg_numplayers) {
                if (joyNewBut(0) & 0x840) {
                    soundStart(143, 0);
                    animStopImmediately();
                    frontmpgStartGame();
                    setStates(6);
                }
                m = &chrselect_ready_go;
            }
        }
        break;
    case 6:
        break;
    }
    if (m) {
        switch (frontmpg_numplayers) {
        case 1: m->y = 170; break;
        case 2: m->y = 300; break;
        default: m->y = 150; break;
        }
        menutick(page, m);
        page->numboxes = std_menumake(page->boxes, m);
    }
}
/**
 * Draws the story character select page.
 *
 * @param page Page being drawn.
 */
void storychr_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    splitpageDraw(page, &storychrsel_page);
}
extern PageDef40 storychrsel_page;
/**
 * Ticks the story character select page.
 *
 * @param page Page being ticked.
 */
void storychr_pageTick(PageInfo *page)
{
    int i;
    pageSet(0, &storychr_page);
    allowedcheats = cheatsStory() & cheatsChrSelect();
    frontfxTick(2);
    if (mpg_state[front->unk0] == 1) {
        fxSelectCharReset();
        splitpageInit(&storychrsel_page);
        setStates(2);
        for (i = 0; i < frontmpg_numplayers; i++) {
            int *prefs = signonarray[signonGet(i)].prefs;
            StoryEntry *level = &storydata[mpg.story_lvl];
            if (prefs[21] != (u16)level->unk4 && prefs[21] != (u16)level->unk6) {
                prefs[21] = (front->unk0 & 1) ? (u16)level->unk6 : (u16)level->unk4;
            }
            fxCreateStage(i);
            fxSelectCharInit(i, prefs[21]);
        }
    }
    splitpageTick(page, &storychrsel_page);
}
typedef struct {
    int completed;
    int score;
} ChallengeScore;

typedef struct {
    int games, frames, kills, losses, killsWithoutDying, rapidKills, longestStreak;
    int shots, hits;
    float headshots, otherHits[3];
    int headsShotOff, headsPunchedOff, glassBroken;
    int unk40[34];
    float gunTime[34];
    int splitters;
    int wins;
    float distance;
    signed char earned[48];
} LifeStats;

typedef struct {
    u32 usage[80];
    struct {
        int arcade, pad, solo[3], coop[3], story;
    } levels[30];
    ChallengeScore challenges[27];
    LifeStats life[3];
} FrontStats;

FrontStats *statsGetPlayer(int player);
FrontStats *statsGet(void);
char *gameFormatTime(int time);
#ifdef VERSION_US_1_1
extern char noScore[];
#endif

/**
 * Draws the story level select page with its times.
 *
 * @param page Page being drawn.
 */
void story_pageDraw(PageInfo *page) {
    int old, x, y, i, level, time;
    char *text;
    u32 colour;
    pagebackgroundGfx(page);
    old = textSelect(2);
    x = frontGetBox(page, 1)->x;
    y = frontGetBox(page, 1)->y;
    colour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
    if (mpg.playerFlags[0] & 0x10) guiDrawImage(20, 0x800080, x - 32, y + 5);
    if (mpg.playerFlags[0] & 0x20) guiDrawImage(21, 0x800080, window.w - 64, y + 5);
#ifdef VERSION_US_1_1
    textOutline(x, y, (char *)storydata[mpg.story_lvl].id, colour, 20608);
#else
    textOutline(x, y, languages[cur_language][storydata[mpg.story_lvl].id], colour, 20608);
#endif
    textSelect(1);
    for (i = 0; i < 3; i++) {
        int tx, ty;
        level = storydata[mpg.story_lvl].unk2;
        if (frontmpg_numplayers == 1) {
            time = statsGetPlayer(0)->levels[level].solo[i];
        } else {
            time = statsGet()->levels[level].coop[i];
        }
#ifdef VERSION_US_1_1
        text = time > 0 ? gameFormatTime(time) : noScore;
#else
        text = time > 0 ? gameFormatTime(time) : languages[cur_language][257];
#endif
        tx = window.w - 100 - textWidth(text);
        ty = frontGetBox(page, i + 2)->y;
        textOutline(tx, ty, text, 0x407f7f80, 20608);
    }
    textSelect(old);
}
extern const WeaponSetUnlock storyDiffUnlock;
extern signed char pcarray[];
/**
 * Tells whether a story difficulty is unlocked on a level.
 *
 * @param lvl Level number.
 * @param diff Difficulty.
 * @return 1 when available, else 0.
 * @note Levels below 3 and the unlock cheat always pass.
 */
int storyDifficultyAvail(int lvl, int diff)
{
    WeaponSetUnlock unlock = storyDiffUnlock;
    int i, end, ok;
    if (pcarray[0] != 0 || lvl < 3) {
        return 1;
    }
    {
        int last = 5;
        int first = 3;
        i = (lvl > last) ? first : 0;
    }
    end = i + 3;
loop:
    ok = i < end;
    if (ok) {
        unlock.values[1] = (storydata[i].unk2 << 16) | (diff & 0xffff);
        if (unlockedEx(&unlock, frontmpg_numplayers >= 2)) {
            i++;
            goto loop;
        }
    }
    return !ok;
}
#ifdef VERSION_EU
static void story_pageTick(PageInfo *page) __asm__("story_pageTick__0023c228");
#elif defined(VERSION_US_1_1)
static void story_pageTick(PageInfo *page) __asm__("story_pageTick__0023a5d0");
#else
static void story_pageTick(PageInfo *page) __asm__("story_pageTick__0023bee8");
#endif
/**
 * Ticks the story level select page.
 *
 * @param page Page being ticked.
 */
static void story_pageTick(PageInfo *page) {
    MenuItem *mi = menuitem(&story_menu, page->cur);
    int prev, next;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(s_select_level, &story_page);
#else
    pageSet(languages[cur_language][121], &story_page);
#endif
    frontfxTick(0);
    if (!storyDifficultyAvail(mpg.story_lvl, 1)) {
        i0440[2].itemflags |= 0x40;
    } else {
        i0440[2].itemflags &= ~0x40;
    }
    if (!storyDifficultyAvail(mpg.story_lvl, 2)) {
        i0440[3].itemflags |= 0x40;
    } else {
        i0440[3].itemflags &= ~0x40;
    }
    {
        void *txt = 0;
        int cur = page->cur;
        if (cur < 5) {
            if (cur >= 2 && !(i0440[cur - 1].itemflags & 0x40)) {
#ifdef VERSION_US_1_1
                txt = s_select;
#else
                txt = languages[cur_language][128];
#endif
            }
        }
        i0440[5].text = txt;
    }
    i0440[6].text = (void *)(u32)cheatOption(cheatsStory());
    prev = (mpg.story_lvl < 1) ? 8 : (mpg.story_lvl - 1);
    next = (mpg.story_lvl + 1 > 8) ? 0 : (mpg.story_lvl + 1);
    mpg.playerFlags[0] &= ~0x30;
    if (levelAvailSTORY(storydata[prev].unk2, frontmpg_numplayers >= 2)) {
        mpg.playerFlags[0] |= 0x10;
    }
    if (levelAvailSTORY(storydata[next].unk2, frontmpg_numplayers >= 2)) {
        mpg.playerFlags[0] |= 0x20;
    }
    if (page->cur != 0) {
        if (front->flags & 0x10) {
            if (mpg.playerFlags[0] & 0x10) {
                mpg.story_lvl = prev;
                soundStart(140, 0);
            } else {
                soundStart(142, 0);
            }
        } else if (front->flags & 0x20) {
            if (mpg.playerFlags[0] & 0x20) {
                mpg.story_lvl = next;
                soundStart(140, 0);
            } else {
                soundStart(142, 0);
            }
        }
    }
    if (cheatsStory() && (joyNewBut(0) & 0x20)) {
        mpg.unk4 &= ~0x40;
        frontPageSet(0, &cheats_page);
        pageIn(page);
    } else if (joyNewBut(0) & 0x840) {
        if (page->cur == 1) {
            int cur;
            for (cur = 4; cur >= 2; cur--) {
                if (!(i0440[cur - 1].itemflags & 0x40)) break;
            }
            page->cur = cur;
        } else {
            int cur = page->cur;
            if (cur >= 2 && cur < 5 && !(mi->itemflags & 0x40)) {
#ifdef VERSION_US_1_1
                mtree[mtreepos].title = s_story;
#else
                mtree[mtreepos].title = languages[cur_language][258];
#endif
                frontPageSet(0, &storychr_page);
                setStates(1);
                pageIn(page);
                gameparms.difficulty = page->cur - 2;
            }
        }
    }
    menutick(page, &story_menu);
    page->numboxes = std_menumake(page->boxes, &story_menu);
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

/**
 * Draws the challenge character page.
 *
 * @param page Page being drawn.
 */
void challengechr_pageDraw(PageInfo *page) {
    int chr = challengeGetSetupNum(mpg.challenge)->chrs[0];
    pagebackgroundGfx(page);
    fxSelectCharGfx();
    if (mpg_state[front->unk0] == 2) {
#ifdef VERSION_US_1_1
        drawCharNameCall(page, 1, chrs[chr].name, 0);
#else
        drawCharNameCall(page, 1, languages[cur_language][chrs[chr].name_idx], 0);
#endif
    }
}
extern MenuDef chrselect_main_menu;
/**
 * Ticks the challenge character page.
 *
 * @param page Page being ticked.
 */
void challengechr_pageTick(PageInfo *page) {
    MenuDef *m = 0;
    pageSet(0, &challengechr_page);
    allowedcheats = 0;
    frontfxTick(2);
    if (mpg_state[front->unk0] == 1) {
        int chr = challengeGetSetupNum(mpg.challenge)->chrs[0];
        fxSelectCharReset();
        setStates(2);
        fxCreateStage(0);
        fxSelectCharInit(0, chr);
    }
    fxSelectCharTick(1);
    animTick(page);
    switch (mpg_state[front->unk0]) {
    case 2:
        if (joyNewBut(front->unk0) & 0x10) {
            pageOut();
            return;
        }
        if (joyNewBut(front->unk0) & 0x840) {
            fxSelectCharFlashInit(front->unk0);
            mpg_state[front->unk0] = 5;
        } else {
            m = &chrselect_main_menu;
        }
        break;
    case 5:
        if (joyNewBut(front->unk0) & 0x10) {
            mpg_state[front->unk0] = 2;
            fxSelectCharFlashInit(front->unk0);
            actingsoundStop(front->unk0);
            joyClearButs(front->unk0, 16);
        }
        m = &chrselect_ready_go;
        if (joyNewBut(0) & 0x840) {
            soundStart(143, 0);
            animStopImmediately();
            setStates(6);
            frontmpgStartGame();
        }
        break;
    case 6:
        break;
    }
    if (m) {
        m->y = 170;
        menutick(page, m);
        page->numboxes = std_menumake(page->boxes, m);
    }
}
char *challengeFormatScore(int challenge, int score);
#ifdef VERSION_US_1_1
extern char scoreLabel[], noScore[];
__asm__(".set scoreLabel, goodieContinueText + 0x78\n.set noScore, goodieContinueText + 0x68");
#else
#define scoreLabel languages[cur_language][260]
#define noScore languages[cur_language][261]
#endif

/**
 * Draws the challenge select page with its records.
 *
 * @param page Page being drawn.
 */
void challenge_pageDraw(PageInfo *page) {
    int old, x, y;
    u32 colour;
    char *score;
    ChallengeSetup *setup;
    pagebackgroundGfx(page);
    old = textSelect(2);
    x = (s16)challenge_menu.x;
#ifdef VERSION_EU
    y = frontGetBox(page, 2)->y + 65;
#else
    y = frontGetBox(page, 2)->y + 60;
#endif
    textOutline(x, y, scoreLabel, menuitem_fgcol, menuitem_bgcol);
    if (statsGetPlayer(0)->challenges[mpg.challenge].completed) {
        score = challengeFormatScore(mpg.challenge, statsGetPlayer(0)->challenges[mpg.challenge].score);
    } else {
        score = noScore;
    }
    x = window.w - 100 - textWidth(score);
    textOutline(x, y, score, 0x40787880, 20608);
    x = frontGetBox(page, 1)->x;
    y = frontGetBox(page, 1)->y;
    colour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
    if (mpg.playerFlags[0] & 0x10) guiDrawImage(20, 0x800080, x - 32, y + 5);
    if (mpg.playerFlags[0] & 0x20) guiDrawImage(21, 0x800080, window.w - 64, y + 5);
    setup = challengeGetSetupNum(mpg.challenge);
#ifdef VERSION_US_1_1
    textOutline(x, y, setup->title, colour, 20608);
#else
    textOutline(x, y, languages[cur_language][setup->title_idx], colour, 20608);
#endif
    textSelect(old);
}
#ifdef VERSION_EU
static void challenge_pageTick(PageInfo *page) __asm__("challenge_pageTick__0023cb48");
#elif defined(VERSION_US_1_1)
static void challenge_pageTick(PageInfo *page) __asm__("challenge_pageTick__0023ae48");
#else
static void challenge_pageTick(PageInfo *page) __asm__("challenge_pageTick__0023c808");
#endif
/**
 * Ticks the challenge select page.
 *
 * @param page Page being ticked.
 */
static void challenge_pageTick(PageInfo *page) {
    ChallengeSetup *cs;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(s_select_challenge, &challenge_page);
#else
    pageSet(languages[cur_language][122], &challenge_page);
#endif
    frontfxTick(0);
    cs = challengeGetSetupNum(mpg.challenge);
#ifdef VERSION_US_1_1
    i0700[1].text = cs->name;
#else
    i0700[1].text = languages[cur_language][cs->name_idx];
#endif
    mpg.playerFlags[0] |= 0x30;
    if (front->flags & 0x10) {
        soundStart(140, 0);
        do {
            mpg.challenge--;
            if (mpg.challenge < 0) mpg.challenge = 26;
        } while (!challengeAvail(mpg.challenge));
    } else if (front->flags & 0x20) {
        soundStart(140, 0);
        do {
            mpg.challenge++;
            if (mpg.challenge >= 27) mpg.challenge = 0;
        } while (!challengeAvail(mpg.challenge));
    }
    if (joyNewBut(0) & 0x840) {
        frontPageSet(0, &challengechr_page);
        setStates(1);
        pageIn(page);
    }
    menutick(page, &challenge_menu);
    page->numboxes = std_menumake(page->boxes, &challenge_menu);
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

typedef struct {
    int index;
    char *text;
} StatsDisplay;
typedef struct {
    int value, min, max;
    int pad[4];
    int width;
    int tail[2];
} StatsOption;
extern StatsDisplay disp_statsplayer[], disp_statstype[], disp_statscat[];
extern StatsOption gv_statsplayer, gv_statstype, gv_statscat;

#ifdef VERSION_US_1_1
extern char favouriteLabel[], noFavourite[];
__asm__(".set favouriteLabel, playerDialogTitleFormat + 0xe28\n"
        ".set noFavourite, goodieContinueText + 0x90");
#endif
void textPrint(int *x, int *y, char *s, u32 colour);
void StatsGetOverallLifestats(LifeStats *all, LifeStats *a, LifeStats *b, LifeStats *c);
void statistics_pageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player);

/**
 * Draws the statistics page with its categories and the favorites of a player.
 *
 * @param page Page being drawn.
 */
void statistics_pageDraw(PageInfo *page) {
    LifeStats all;
#ifdef VERSION_US_1_1
    int i;
    struct {
        int x, y, category, favourite;
    } draw;
    register int type __asm__("$20");
    register int player __asm__("$18");
    register LifeStats *stats __asm__("$23");
    register u32 count __asm__("$19");
    register u32 colour __asm__("$21");
    char *name;
    pagebackgroundGfx(page);
    {
        register int value __asm__("$2");
        register int base __asm__("$3");
        /* Keep the original load order for the US statistics options. */
        __asm__("lui %0,%%hi(gv_statstype)\n\t"
                "lui %1,%%hi(gv_statsplayer)\n\t"
                "lw %2,%%lo(gv_statstype)(%0)\n\t"
                "lui %0,%%hi(gv_statscat)\n\t"
                "lw %3,%%gp_rel(menuitem_fgcol)($28)\n\t"
                "lw %0,%%lo(gv_statscat)(%0)\n\t"
                "lw %4,%%lo(gv_statsplayer)(%1)"
                : "=r"(value), "=r"(base), "=r"(type), "=r"(colour), "=r"(player)
                :
                : "memory");
        draw.category = value;
        value = -1;
        __asm__("sw %1,%0" : "=m"(draw.favourite) : "r"(value));
    }
    stats = 0;
#else
    int x, y, type, category, player, i;
    register int favourite __asm__("$23");
    LifeStats *stats;
    u32 count;
    u32 colour;
    char *name;

    pagebackgroundGfx(page);
    colour = menuitem_fgcol;
    type = gv_statstype.value;
    player = gv_statsplayer.value;
    category = gv_statscat.value;
    stats = 0;
    favourite = -1;
#endif

    /* Preserve the compiler's dispatch order and comparison register. */
    {
        register int solo __asm__("$2") = 1;
        __asm__("" : "+r"(solo));
        if (type == solo) goto soloStats;
        if (type < 2) {
            if (type == 0) goto overallStats;
        } else {
            if (type == 2) goto coopStats;
            if (type == 3) goto otherStats;
        }
    }
    goto selected;
overallStats:
    StatsGetOverallLifestats(&all, &statsGetPlayer(player)->life[0],
        &statsGetPlayer(player)->life[1], &statsGetPlayer(player)->life[2]);
    stats = &all;
    goto selected;
soloStats:
    stats = &statsGetPlayer(player)->life[0];
    goto selected;
coopStats:
    stats = &statsGetPlayer(player)->life[1];
    goto selected;
otherStats:
    stats = &statsGetPlayer(player)->life[2];
selected:
    textSelect(1);
    /* The last character tied for the highest nonzero usage wins. */
#ifdef VERSION_US_1_1
    {
        int *xp, *yp;
        register char *title __asm__("$6");
        register int start __asm__("$2"), row __asm__("$2");
        count = 1;
        row = 49;
        draw.y = row;
        start = 65;
        draw.x = start;
        xp = &draw.x;
        yp = &draw.y;
        title = favouriteLabel;
        __asm__("" : "+r"(xp), "+r"(yp), "+r"(colour) : "m"(draw.x), "r"(title));
        textPrint(xp, yp, title, colour);
    }
    for (i = 0; i < 80; i++) {
        if (statsGetPlayer(player)->usage[i] >= count) {
            register int arg __asm__("$4") = player;
            draw.favourite = i;
            count = statsGetPlayer(arg)->usage[i];
        }
    }
    if (draw.favourite < 0)
        name = noFavourite;
    else
        name = chrs[draw.favourite].name;
    draw.x = 570 - textWidth(name);
    textPrint(&draw.x, &draw.y, name, colour);
    statistics_pageDrawInfo(65, 570, colour, stats, type, draw.category, player);
#else
    {
        int *xp;
        int *yp;
        register int lang __asm__("$3");
        count = 1;
        xp = &x;
        yp = &y;
        lang = cur_language;
        x = 65;
#ifdef VERSION_EU
        y = 59;
#else
        y = 49;
#endif
        textPrint(xp, yp, languages[lang][266], colour);
    }

    for (i = 0; i < 80; i++) {
        if (statsGetPlayer(player)->usage[i] >= count) {
            favourite = i;
            count = statsGetPlayer(player)->usage[i];
        }
    }
    if (favourite < 0) {
        name = languages[cur_language][267];
    } else {
        register int offset __asm__("$4") = favourite * sizeof(ChrDef);
        char **language = languages[cur_language];
        name = language[((ChrDef *)((char *)chrs + offset))->name_idx];
    }
    __asm__("" : : "r"(favourite));
    x = 570 - textWidth(name);
    textPrint(&x, &y, name, colour);
    statistics_pageDrawInfo(65, 570, colour, stats, type, category, player);
#endif
}
#ifdef VERSION_EU
#define STATS_FRAME (1.0f / 50.0f)
#else
#define STATS_FRAME (1.0f / 60.0f)
#endif
#ifdef VERSION_US_1_1
extern char *fixedgunname;
extern char timeLabel[] __asm__("playerDialogTitleFormat+3648");
extern char daysFmt[] __asm__("playerDialogTitleFormat+3664");
extern char hoursFmt[] __asm__("playerDialogTitleFormat+3680");
extern char minutesFmt[] __asm__("playerDialogTitleFormat+3696");
extern char secondsFmt[] __asm__("playerDialogTitleFormat+3712");
extern char gamesLabel[] __asm__("playerDialogTitleFormat+3728");
extern char killsLabel[] __asm__("playerDialogTitleFormat+3744");
extern char lossesLabel[] __asm__("playerDialogTitleFormat+3760");
extern char survivalLabel[] __asm__("playerDialogTitleFormat+3776");
extern char rapidKillsLabel[] __asm__("playerDialogTitleFormat+3808");
extern char streakLabel[] __asm__("playerDialogTitleFormat+3840");
extern char winsLabel[] __asm__("playerDialogTitleFormat+3864");
extern char noData[] __asm__("playerDialogTitleFormat+3880");
extern char notApplicable[] __asm__("playerDialogTitleFormat+3896");
extern char splittersLabel[] __asm__("playerDialogTitleFormat+3912");
extern char levelLabel[] __asm__("playerDialogTitleFormat+3944");
extern char gunLabel[] __asm__("playerDialogTitleFormat+3960");
extern char shotsLabel[] __asm__("playerDialogTitleFormat+3984");
extern char accuracyLabel[] __asm__("playerDialogTitleFormat+4008");
extern char headshotsLabel[] __asm__("playerDialogTitleFormat+4024");
extern char shotOffLabel[] __asm__("playerDialogTitleFormat+4040");
extern char punchedOffLabel[] __asm__("playerDialogTitleFormat+4056");
extern char glassLabel[] __asm__("playerDialogTitleFormat+4080");
extern char distanceLabel[] __asm__("playerDialogTitleFormat+4104");
extern char milesFmt[] __asm__("playerDialogTitleFormat+4128");
extern char speedLabel[] __asm__("playerDialogTitleFormat+4144");
extern char speedFmt[] __asm__("playerDialogTitleFormat+4160");
extern char awardsLabel[] __asm__("playerDialogTitleFormat+4176");
extern char noLevel[] __asm__("firstmap__003a2c30+80");
extern char noTime[] __asm__("firstmap__003a2c30+88");
extern char noGun[] __asm__("firstmap__003a2c30+112");
#define STAT_TEXT(id, text) text
#define TIME_PART(value, fmt, id) strcat(buffer, vafmt(fmt, value))
#define STAT_BASE "firstmap__003a2c30+96"
#else
extern s16 fixedgunname;
#define STAT_TEXT(id, text) languages[cur_language][id]
#define TIME_PART(value, fmt, id) strcat(buffer, vafmt(timeFmt, value, languages[cur_language][id]))
#ifdef VERSION_EU
#define STAT_BASE "firstmap__003c8aa8+24"
#else
#define STAT_BASE "firstmap__003ae840+24"
#endif
extern char timeFmt[] __asm__(STAT_BASE "-8");
extern char milesFmt[] __asm__(STAT_BASE "+24");
extern char speedFmt[] __asm__(STAT_BASE "+32");
#endif
extern char countFmt[] __asm__(STAT_BASE);
extern char percentFmt[] __asm__(STAT_BASE "+8");
#ifdef VERSION_US_1_1
extern char fractionFmt[] __asm__(STAT_BASE "+24");
#else
extern char fractionFmt[] __asm__(STAT_BASE "+16");
#endif

#define STAT_LABEL(id, label) x = left; textPrint(&x, &y, STAT_TEXT(id, label), colour)
#define STAT_VALUE(value) text = (value); x = right - textWidth(text); textPrint(&x, &y, text, colour)
#define STAT_ROW(id, label) y += step; STAT_LABEL(id, label)
#define STAT_COUNT(id, label, field) STAT_ROW(id, label); STAT_VALUE(vafmt(countFmt, stats->field))

/**
 * Draws one statistics panel with the figures of a player.
 *
 * @param left Left edge in pixels.
 * @param right Right edge in pixels.
 * @param colour Packed color of the panel.
 * @param stats Lifetime stats to show.
 * @param type Kind of panel to draw.
 * @param category Category of figures to list.
 * @param player Player whose stats are shown.
 * @note The row step is 11 pixels in eu and a different value elsewhere.
 */
void statistics_pageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player) {
    char buffer[256];
    int x, y, i;
    char *text;
#ifdef VERSION_EU
    enum { step = 11 };
    y = 112;
#else
    enum { step = 10 };
    y = 93;
#endif
    if (!category) {
        int seconds, minutes, hours, days, best, most;
        float longest;
        STAT_LABEL(268, timeLabel);
        seconds = (int)(stats->frames * STATS_FRAME);
        minutes = seconds / 60;
        hours = minutes / 60;
        days = hours / 24;
        buffer[0] = 0;
        if (seconds <= 0) text = STAT_TEXT(269, noTime);
        else {
            if (days > 0) TIME_PART(days, daysFmt, 270);
            if (hours > 0) TIME_PART(hours % 24, hoursFmt, 271);
            if (minutes > 0) TIME_PART(minutes % 60, minutesFmt, 272);
            TIME_PART(seconds % 60, secondsFmt, 273);
            text = buffer;
        }
        STAT_VALUE(text);
        STAT_COUNT(274, gamesLabel, games);
        STAT_COUNT(275, killsLabel, kills);
        STAT_COUNT(276, lossesLabel, losses);
        STAT_COUNT(277, survivalLabel, killsWithoutDying);
        STAT_COUNT(278, rapidKillsLabel, rapidKills);
        STAT_COUNT(279, streakLabel, longestStreak);
        STAT_ROW(280, winsLabel);
        if (type == 1) {
            if (stats->games > 0)
                text = vafmt(percentFmt, (int)((float)stats->wins / stats->games * 100.0f));
            else text = STAT_TEXT(281, noData);
        } else text = STAT_TEXT(282, notApplicable);
        STAT_VALUE(text);
        STAT_ROW(283, splittersLabel);
        if (type == 1) text = vafmt(countFmt, stats->splitters);
        else text = STAT_TEXT(284, notApplicable);
        STAT_VALUE(text);
        STAT_ROW(356, levelLabel);
        if (type != 3) {
            best = -1;
            most = 0;
            for (i = 0; i < 30; i++) {
                int count = 0;
                if (type == 0 || type == 1) count += statsGetPlayer(player)->levels[i].arcade;
                if (type == 0 || type == 2) count += statsGetPlayer(player)->levels[i].story;
                if (count > most) {
                    most = count;
                    best = i;
                }
            }
            if (best < 0) text = STAT_TEXT(357, noLevel);
            else text = lvGetNameFromNum(best);
        } else text = STAT_TEXT(359, notApplicable);
        STAT_VALUE(text);
        STAT_ROW(285, gunLabel);
        {
            int gun = 0, j;
            longest = 0.0f;
            for (j = 0; j < 34; j++) {
                if (stats->gunTime[j] > longest) {
                    longest = stats->gunTime[j];
                    gun = j;
                }
            }
            if (gun <= 0) text = STAT_TEXT(286, noGun);
            else if (gun == 33) text = STAT_TEXT(fixedgunname, fixedgunname);
            else text = comboName(gun);
        }
        STAT_VALUE(text);
    } else {
        float ratio, miles, seconds;
        register float hours __asm__("$f1");
        int percent, count, award;
        STAT_LABEL(289, shotsLabel);
        STAT_VALUE(vafmt(countFmt, stats->shots));
        STAT_ROW(290, accuracyLabel);
        if (stats->shots > 0) {
            ratio = (float)stats->hits / stats->shots;
            percent = (int)(ratio * 100.0f);
            if (!percent) text = vafmt(fractionFmt, ratio);
            else text = vafmt(percentFmt, percent);
        } else text = STAT_TEXT(291, noData);
        STAT_VALUE(text);
        STAT_ROW(292, headshotsLabel);
        if (stats->hits > 0)
            text = vafmt(percentFmt, (int)(stats->headshots / stats->hits * 100.0f));
        else text = STAT_TEXT(293, noData);
        STAT_VALUE(text);
        STAT_COUNT(300, shotOffLabel, headsShotOff);
        STAT_COUNT(301, punchedOffLabel, headsPunchedOff);
        STAT_COUNT(302, glassLabel, glassBroken);
        STAT_ROW(303, distanceLabel);
        miles = stats->distance / 1609.344f;
        if (miles > 0.0f) {
#ifdef VERSION_US_1_1
            text = vafmt(milesFmt, miles);
#else
            text = vafmt(milesFmt, miles, languages[cur_language][304]);
#endif
        } else text = STAT_TEXT(358, noLevel);
        STAT_VALUE(text);
        STAT_ROW(305, speedLabel);
        seconds = stats->frames * STATS_FRAME;
        hours = seconds / 3600.0f;
        /* Keep seconds live while converting to hours before the speed test. */
        __asm__("" : "+f"(hours) : "f"(seconds));
        if (seconds > 0.0f) {
#ifdef VERSION_US_1_1
            text = vafmt(speedFmt, miles / hours);
#else
            text = vafmt(speedFmt, miles / hours, languages[cur_language][306]);
#endif
        } else text = STAT_TEXT(360, noData);
        STAT_VALUE(text);
        STAT_ROW(287, awardsLabel);
        count = 0;
        if (type == 0 || type == 2) {
            for (award = 0; award < 48; award++) if (stats->earned[award] == 1) count++;
            text = vafmt(countFmt, count);
        } else text = STAT_TEXT(361, notApplicable);
        STAT_VALUE(text);
    }
}
#undef STAT_COUNT
#undef STAT_ROW
#undef STAT_LABEL
#undef STAT_VALUE
#undef STAT_BASE
#undef STAT_TEXT
#undef TIME_PART
#undef STATS_FRAME
#undef comboName

extern PageDef40 statistics_page;
extern MenuDef statistics_menu;
extern char statsCat0[], statsCat1[];
#ifdef VERSION_US_1_1
extern char statisticsTitle[], statsType0[], statsType1[], statsType2[], statsType3[];
__asm__(".set statisticsTitle, playerDialogTitleFormat + 0x1060\n"
        ".set statsType0, goodieContinueText + 0xc0\n"
        ".set statsType1, goodieContinueText + 0xc8\n"
        ".set statsType2, goodieContinueText + 0xd0\n"
        ".set statsType3, playerDialogTitleFormat + 0x1070\n"
        ".set statsCat0, goodieContinueText + 0xd8\n"
        ".set statsCat1, goodieContinueText + 0xe0");
#else
__asm__(".set statsCat0, gunzlistrowtop + 0x48\n.set statsCat1, gunzlistrowtop + 0x50");
#define statisticsTitle languages[cur_language][307]
#define statsType0 languages[cur_language][308]
#define statsType1 languages[cur_language][309]
#define statsType2 languages[cur_language][310]
#define statsType3 languages[cur_language][311]
#endif

/**
 * Ticks the statistics page and its player and category choices.
 *
 * @param page Page being ticked.
 */
void statistics_pageTick(PageInfo *page) {
    int i;
    mtree[mtreepos - 1].title = 0;
    pageSet(statisticsTitle, &statistics_page);
    frontfxTick(5);
    gv_statsplayer.max = frontmpg_numplayers - 1;
    for (i = 0; i < frontmpg_numplayers; i++) {
        disp_statsplayer[i].index = i;
        disp_statsplayer[i].text = (char *)signonarray[signonGet(i)].name;
    }
    disp_statsplayer[i].index = 0;
    disp_statsplayer[i].text = 0;
    disp_statstype[0].index = 0;
    disp_statstype[0].text = statsType0;
    disp_statstype[1].index = 1;
    disp_statstype[1].text = statsType1;
    disp_statstype[2].index = 2;
    disp_statstype[2].text = statsType2;
    disp_statstype[3].index = 3;
    disp_statstype[3].text = statsType3;
    disp_statstype[4].index = 4;
    disp_statstype[4].text = 0;
    disp_statscat[0].index = 0;
    disp_statscat[0].text = statsCat0;
    disp_statscat[1].index = 1;
    disp_statscat[1].text = statsCat1;
    disp_statscat[2].index = 2;
    disp_statscat[2].text = 0;
    if (gv_statsplayer.value >= frontmpg_numplayers) gv_statsplayer.value = 0;
    gv_statsplayer.width = 570;
    gv_statstype.width = 570;
    gv_statscat.width = 570;
    menutick(page, &statistics_menu);
    page->numboxes = std_menumake(page->boxes, &statistics_menu);
}
/**
 * Draws the game type page.
 *
 * @param page Page being drawn.
 */
void gametype_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
}
extern MenuDef gamemode_menu;
extern MenuItem i0300[];
void frontmpgStoreGoodies(void);
void menusToSettings(void);
void gameDeferedReset(void *start);
#ifdef VERSION_US_1_1
extern char gameTypeTitle[], gameTypeHint[], gameTypeExtra[];
__asm__(".set gameTypeTitle, playerDialogTitleFormat + 0x10a0\n"
        ".set gameTypeHint, playerDialogTitleFormat + 0xb90\n"
        ".set gameTypeExtra, playerDialogTitleFormat + 0x10b8");
#endif

/**
 * Ticks the game type page and shows the hint of the focused item.
 *
 * @param page Page being ticked.
 */
void gametype_pageTick(PageInfo *page) {
    char *hint = 0;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(gameTypeTitle, &gametype_page);
#else
    pageSet(languages[cur_language][119], &gametype_page);
#endif
    frontfxTick(3);
    i0300[0].itemflags &= ~0x40;
    i0300[1].itemflags &= ~0x40;
    i0300[2].itemflags &= ~0x40;
    if (frontmpg_numplayers > 1) i0300[2].itemflags |= 0x40;
    if (frontmpg_numplayers > 2) i0300[0].itemflags |= 0x40;
    switch (page->cur) {
    case 1: case 2: case 3: case 5: case 6:
#ifdef VERSION_US_1_1
        hint = gameTypeHint;
#else
        hint = languages[cur_language][128];
#endif
        break;
    }
    if (challengeModeAvail()) {
        i0300[0].flags = 40;
        i0300[2].itemflags &= ~0x4200;
        i0300[1].flags = 60;
        i0300[2].flags = 80;
    } else {
        if (page->cur == 3) page->cur = 2;
        i0300[0].flags = 50;
        i0300[2].itemflags |= 0x4200;
        i0300[1].flags = 70;
    }
    if (levelAvail(105)) {
        i0300[2].dir[1] = 4;
        i0300[4].dir[0] = 4;
#ifdef VERSION_US_1_1
        i0300[3].text = gameTypeExtra;
#else
        i0300[3].text = languages[cur_language][322];
#endif
    } else {
        if (page->cur == 4) page->cur = 2;
        i0300[3].text = 0;
        i0300[2].dir[1] = 5;
        i0300[4].dir[0] = 3;
    }
    i0300[7].text = hint;
    switch (page->cur) {
    case 1: mpg.gamemode = 2; break;
    case 2: mpg.gamemode = 3; break;
    case 3: mpg.gamemode = 4; break;
    case 4:
        if (joyNewBut(0) & 0x40) {
            int start[28];
            frontmpgStoreGoodies();
            memset(start, 0, sizeof(start));
            start[0] = 1;
            start[16] = 105;
            start[1] = 1;
            start[18] = 0;
            gameDeferedReset(start);
            mpg.unk0 = 6;
            return;
        }
        break;
    }
    if (joyNewBut(0) & 0x10) {
        menusToSettings();
        setStates(1);
        pageOut();
        joyClearAll(0);
    }
    menutick(page, &gamemode_menu);
    page->numboxes = std_menumake(page->boxes, &gamemode_menu);
}
extern MenuItem somi[], mi_signon, mi_signonnew, mi_signonload;
extern CheatList signonplr_list;
extern u8 signonids[], signontobedeleted[4], signonload, signonsave;

/**
 * Builds the profile list menu from the profiles in the main list.
 */
void makesignonmenu(void) {
    int count = signonCount();
    MenuItem *item = somi;
    int i, j, slot, id, n;
    *item = mi_signonnew;
    item->dir[0] = count;
    item->dir[1] = mi_signonload.id;
    item->itemflags |= count >= 144 ? 0x40 : 0;
    if (signondelete || signonload || signonsave || signonmessage) item->itemflags |= 0x40;
    item++;
    *item = mi_signonload;
    item->dir[0] = mi_signonnew.id;
    item->dir[1] = count > 0;
    if (signondelete || signonload || signonsave || signonmessage) item->itemflags |= 0x40;
    item++;
    n = 0;
    for (slot = 0; slot < 9; slot++) {
        for (i = 0; i < count; i++) {
            if (signoninfo[i].slot == slot) {
                *item = mi_signon;
                item->id = n + 1;
                item->text = signonarray[i].name;
                item->itemflags = n > 0 ? 32 : 0;
                item->dir[0] = n > 0 ? item->id - 1 : mi_signonload.id;
                item->dir[1] = n < count - 1 ? item->id + 1 : mi_signonnew.id;
                if (signondelete || signonload || signonsave || signonmessage) item->itemflags |= 0x40;
                signonids[n++] = i;
                item++;
            }
        }
    }
    item = somi;
    for (i = 0; i < frontmpg_numplayers; i++) {
        id = signonGet(i);
        if (id >= 0) {
            for (j = 0; j < count; j++) {
                if (signonids[j] == id) item[j + 2].itemflags |= 0x40;
            }
        }
        if (signontobedeleted[i]) {
            id = signontobedeleted[i] - 1;
            if ((u32)id < (u32)count) {
                for (j = 0; j < count; j++) {
                    if (signonids[j] == id) item[j + 2].itemflags |= 0x40;
                }
            }
        }
    }
    signonplr_list.count = count + 2;
}
extern CheatList signon_ready_waiting;
extern u32 mcseq_slotcolours[];
void stringeditDraw(int idx, PageInfo *page, int active);
extern char signonPlayerFormat[];
#ifdef VERSION_US_1_1
extern char signonPlayerHint[];
__asm__(".set signonPlayerFormat, playerDialogTitleFormat + 0x10f0\n"
        ".set signonPlayerHint, playerDialogTitleFormat + 0x1100");
#else
__asm__(".set signonPlayerFormat, gunzlistrowtop + 0x58");
#define signonPlayerHint languages[cur_language][327]
#endif
/**
 * Draws the sign on page of one player with the profile list and the delete confirmation.
 *
 * @param input Page being drawn.
 */
void signonplr_pageDraw(PageInfo *input) {
    PageInfo *page = input;
    int x, y, active, old, i, height, id;
    int top, left;
    int right;
    register u32 fg __asm__("$16");
    u32 colour;
    MenuItem *items;
    u32 bg;
    char *name;
    Box *b;
    active = 0;
    if (!signondelete && !signonsave && !signonload && !signonmessage) active = !splitmsgs[0].unk0;
    if (front->unk0 > 0) menuitemHighlight(page);
    old = textSelect(2);
    if (mpg_state[front->unk0] != 1) {
        if (!active) {
            fg = 0x28282880;
            bg = 128;
        } else {
            fg = 0x40787880;
            bg = 20608;
        }
        if (mpg_state[front->unk0] == 5) {
            name = (char *)signonarray[signonGet(front->unk0)].name;
            if (textWidth(name) > 300) textSelect(1);
            textOutline(window.centerX - textWidth(name) / 2,
                        window.y + (signon_ready_waiting.y >> window.ywide) - 15, name, fg, bg);
        } else {
#ifdef VERSION_US_1_1
            name = vafmt(signonPlayerFormat, front->unk0 + 1);
#else
            name = vafmt(signonPlayerFormat, languages[cur_language][326], front->unk0 + 1);
#endif
            textOutline(window.x + (signonplr_list.x >> window.xwide),
                        window.y + (signonplr_list.y >> window.ywide) - 15, name, fg, bg);
        }
    }
    /* Address each player flag relative to the start of mpg. */
    if (active) {
        register MpgState *ptr __asm__("$3");
        register int index __asm__("$4") = front->unk0;
        ptr = &mpg;
        index *= 4;
        __asm__("addu %0,%0,%1" : "+r"(ptr) : "r"(index));
        if (ptr->playerFlags[0] & 8) {
            /* Place the hint five pixels below the rows, each eleven pixels tall. */
            register CheatList *list __asm__("$2") = &signonplr_list;
            register WindowInfo *w __asm__("$5") = &window;
            register int rows __asm__("$7");
            register int dy __asm__("$8");
            register int sx __asm__("$9");
            register int wy __asm__("$2");
            register int sy __asm__("$3");
            register int dx __asm__("$6");
            register int wx __asm__("$3");
            register int style __asm__("$4");
            __asm__("lhu %0,%3\n\tli %1,11\n\tlh %2,%4"
                    : "=r"(rows), "=r"(dx), "=r"(dy)
                    : "m"(list->rows), "m"(list->y));
            style = 1;
            __asm__("lw %0,%2" : "=r"(sy), "+r"(dx) : "m"(w->ywide), "r"(style));
            rows *= dx;
            dx = list->x;
            __asm__("" : "+r"(dx) : "r"(rows));
            __asm__("lw %0,%3\n\tsrav %1,%1,%4\n\tlw %2,%5"
                    : "=r"(sx), "+r"(dy), "=r"(wy)
                    : "m"(w->xwide), "r"(sy), "m"(w->y)
                    : "memory");
            wx = w->x;
            x = wx + (dx >> sx);
            wy += 5;
            y = wy + (rows + dy);
            colour = menuitem_fgcol;
            textSelect(style);
            textPrint(&x, &y, signonPlayerHint, colour);
        }
    }
    if (mpg_state[front->unk0] == 2) {
        /* The list header immediately precedes its menu items. */
        items = somi;
        textSelect(1);
        {
            CheatList *menu = ((CheatList *)items - 1);
            left = window.x + (menu->x >> window.xwide);
            top = window.y + (menu->y >> window.ywide);
        }
        height = ((fontflags & 1) ? curfont->width >> 1 : curfont->width) - 1;
        for (i = 0; i < signonplr_list.rows; i++) {
            register u32 shade __asm__("$8");
            __asm__("addiu %0,%1,174" : "=r"(right) : "r"(left));
            id = items[signonplr_list.scroll[front->unk0] + i].id - 1;
            if (id < signonCount()) {
#ifdef VERSION_US_1_1
                dlSetBlend(3);
#else
                dlSetBlend(2);
#endif
                shade = mcseq_slotcolours[signoninfo[signonids[id]].slot];
            } else {
                shade = 0;
            }
            {
                int sy = top + i * height + 1;
                dlFillRectangle(left, sy, right - 1, sy + height - 2, shade);
            }

#ifdef VERSION_US_1_1
            dlSetBlend(2);
#else
            dlSetBlend(1);
#endif
        }
        if (active) {
            b = frontGetBox(page, page->cur);
            if (b) {
                /* Pack the half and full flash intensities into the arrow colour. */
                register u32 high __asm__("$5");
                register u32 low __asm__("$2");
                register int ax __asm__("$3");
                register int ay __asm__("$6");
                register float fy __asm__("$f13");
                register WindowInfo *win __asm__("$5") = &window;
                register int bx __asm__("$3");
                register int wx __asm__("$7");
                top = win->y + b->y;
                __asm__("lhu %0,%2\n\tlbu %1,%%gp_rel(flashalpha)($28)"
                        : "=r"(bx), "=r"(high)
                        : "m"(b->x)
                        : "memory");
                wx = window.x;
                ay = top + 2;
                low = high;
                fy = ay;
                __asm__("" : "+r"(wx) : "f"(fy));
                left = wx + bx;
                __asm__("" : "+r"(high) : "f"(fy));
                high >>= 1;
                ax = left - 24;
                __asm__("sll %0,%0,8\n\tsll %1,%1,16" : "+r"(low), "+r"(high) : "r"(ax), "f"(fy));
                high |= low;
                guiDrawImage(21, high | 0x80, ax, fy);
            }
        }
    }
    textSelect(old);
    if (mpg_state[front->unk0] == 4) stringeditDraw(front->unk0, page, active);
}
extern MenuDef signonplr_menu;
extern u16 lastfocus[4];
extern unsigned char plrnewname[4][30];
extern int *textbox;
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int width, int x, int y);
void stringeditTick(int idx, PageInfo *page);
void signonSet(int idx, int val);
int signonNew(const char *name);

/**
 * Ticks the sign on page of one player, handling profile choice, creation and delete.
 *
 * @param page Page being ticked.
 */
void signonplr_pageTick(PageInfo *page) {
    MenuDef *menu = 0;
    MenuItem *item;
    int i;

    mpg.playerFlags[front->unk0] = 0;
    if (signonsave || signonload || signondelete || signonmessage) {
        front->flags &= ~60;
        joyClearAll(front->unk0);
    }
    switch (mpg_state[front->unk0]) {
    case 1:
        signonSet(front->unk0, -1);
        page->cur = lastfocus[front->unk0];
        mpg_state[front->unk0] = 2;
        return;
    case 2:
        /* Keep the state base in the same register across menu calls. */
        __asm__("" : : "r"(mpg_state));
        if (tofocus[front->unk0]) {
            page->cur = tofocus[front->unk0];
            tofocus[front->unk0] = 0;
        }
        if (page->cur < 2000 && page->cur > signonCount()) page->cur = 2000;
        lastfocus[front->unk0] = page->cur;
        item = menuitem(&signonplr_menu, page->cur);
        if (item && !(item->itemflags & 64)) {
            mpg.playerFlags[front->unk0] |= 2;
            if ((u32)(page->cur - 1) < (u32)signonCount()) mpg.playerFlags[front->unk0] |= 8;
        }
        if (signonsave || signonload || signondelete || signonmessage) {
            menu = &signonplr_menu;
            break;
        }
        {
            register int sound __asm__("$4");
            if (joyNewBut(front->unk0) & 16) {
                joyClearButs(front->unk0, 0xffff);
                if (!front->unk0) {
                    int i;
                    for (i = 0; i < frontmpg_numplayers; i++) {
                        if (splitmsgs[i].unk0 || (mpg_state[i] != 2 && mpg_state[i] != 5)) break;
                    }
                    if (i == frontmpg_numplayers) {
                        pageOut();
                        break;
                    }
                }
                soundStart(142, 0);
                break;
            } else if ((joyNewBut(front->unk0) & 128) && (mpg.playerFlags[front->unk0] & 8) && !signondelete) {
                register u8 *ids __asm__("$3");
                register u8 *chosen __asm__("$4");
                register int id __asm__("$5");
                register int flags __asm__("$6");
                register u8 *deleted __asm__("$7");
                register int player __asm__("$2");
                register int who __asm__("$3");
                ids = signonids;
                player = (u8)front->unk0;
                flags = mpg.unk4;
                chosen = page->cur + ids;
                signondelete = player + 1;
                deleted = signontobedeleted;
                id = chosen[-1];
                flags &= ~2;
                who = front->unk0;
                sound = 140;
                __asm__("" : "+r"(flags) : "r"(id), "r"(who));
                mpg.unk4 = flags;
                deleted[who] = (u8)(id + 1);
                goto play;
            } else if (joyNewBut(front->unk0) & 64) {
                if (!(mpg.playerFlags[front->unk0] & 2)) {
                    sound = 142;
                    goto play;
                } else if ((u32)(page->cur - 1) < (u32)signonCount()) {
                    item->itemflags |= 64;
                    soundStart(140, 0);
                    signonSet(front->unk0, signonids[page->cur - 1]);
                    mpg_state[front->unk0] = 5;
                    menu = (MenuDef *)&signon_ready_waiting;
                    break;
                } else if (page->cur == 2000) {
                    if (signonCount() < 144) {
                        soundStart(141, 0);
                        plrnewname[front->unk0][0] = 0;
                        mpg_state[front->unk0] = 3;
                        return;
                    }
                    sound = 142;
play:
                    soundStart(sound, 0);
                } else if (page->cur == 2001 && !signonload) {
                    signonload = front->unk0 + 1;
                    mpg.unk4 &= ~2;
                    soundStart(141, 0);
                    break;
                }
            }
            menu = &signonplr_menu;
            break;
        }
    case 3:
        stringeditStart(front->unk0, plrnewname[front->unk0], 30, 1, 174, 0, 0);
        mpg_state[front->unk0] = 4;
        break;
    case 4:
        menu = 0;
        if (signondelete || signonsave || signonload || signonmessage) break;
        stringeditTick(front->unk0, page);
        if (textbox[8]) {
            int id = signonNew((const char *)plrnewname[front->unk0]);
            signonSet(front->unk0, id);
            signonsave = front->unk0 + 1;
            mpg_state[front->unk0] = 2;
        } else if (textbox[9]) {
            mpg_state[front->unk0] = 2;
            page->cur = 2000;
        }
        menu = 0;
        break;
    case 5:
        __asm__("" : : "r"(mpg_state));
        page->cur = 0;
        for (i = 0; i < signonCount(); i++) {
            if (signonids[i] == signonGet(front->unk0)) lastfocus[front->unk0] = i + 1;
        }
        if (joyNewBut(front->unk0) & 16) {
            page->cur = lastfocus[front->unk0];
            signonSet(front->unk0, -1);
            mpg_state[front->unk0] = 2;
            joyClearButs(front->unk0, 16);
            soundStart(142, 0);
        }
        menu = (MenuDef *)&signon_ready_waiting;
        break;
    }
    if (menu) {
        if (mpg_state[front->unk0] == 2) {
            signonplr_list.rows = window.ywide > 0 ? 5 : 8;
            if (signonplr_list.count < signonplr_list.rows) signonplr_list.rows = signonplr_list.count;
        }
        signon_ready_waiting.y = frontmpg_numplayers == 2 ? 140 : 80;
        signonplr_list.y = frontmpg_numplayers == 2 ? 130 : 40;
        menutick(page, menu);
        page->numboxes += std_menumake((Box *)page->boxes + page->numboxes, menu);
    }
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.1164_13b8.s\"");
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.04c4_0510.s\"");
#endif
/**
 * Draws the background and the secondary players of the sign on page.
 *
 * @param page Page being drawn.
 */
void signon_pageDrawBefore(PageInfo *page) {
    pagebackgroundGfx(page);
    if (!(mpg.unk4 & 0x200)) {
        splitpageDraw(page, &signonplr_page);
    }
}
/**
 * Starts the zoom of the sign on page into the split screen layout.
 *
 * @param player Player index.
 * @note The layout constants differ for eu.
 */
void soZoomStart(int player) {
#ifdef VERSION_EU
    enum { TOP = 104, BOTTOM = 151, TOP_MARGIN = 16, BOTTOM_MARGIN = 112, LOWER_SHIFT = 38 };
#else
    enum { TOP = 88, BOTTOM = 135, TOP_MARGIN = 14, BOTTOM_MARGIN = 98, LOWER_SHIFT = 32 };
#endif
    if (frontmpg_numplayers == 1) {
        sozoomfrom[0] = 256;
        sozoomfrom[1] = TOP;
        sozoomfrom[2] = 383;
        sozoomfrom[3] = BOTTOM;
    } else {
        int x, y;
        SetWindow(player, frontmpg_numplayers, 0);
        x = window.x;
        y = window.y;
        sozoomfrom[0] = x + 40;
        sozoomfrom[1] = y + TOP_MARGIN;
        sozoomfrom[2] = x + 280;
        sozoomfrom[3] = y + BOTTOM_MARGIN;
        SetWindow(0, 1, 0);
        if (frontmpg_numplayers >= 3 && player >= 2) {
            sozoomfrom[1] -= LOWER_SHIFT;
            sozoomfrom[3] -= LOWER_SHIFT;
        }
    }
    sozoomframes = 10;
    sozoomstarted = 1;
}
/**
 * Draws the zoom frame of the sign on page.
 *
 * @note The frame edges differ for eu.
 */
void soZoomGfx(void) {
#ifdef VERSION_EU
    enum { TOP = 72, BOTTOM = 183 };
#else
    enum { TOP = 56, BOTTOM = 167 };
#endif
    int rect[4];
    int dx = (80 - sozoomfrom[0]) / 10;
    int dy = (TOP - sozoomfrom[1]) / 10;
    int dw = (559 - sozoomfrom[2]) / 10;
    int dh = (BOTTOM - sozoomfrom[3]) / 10;
    int step = 9 - sozoomframes;
    rect[0] = sozoomfrom[0] + dx * step;
    rect[1] = sozoomfrom[1] + dy * step;
    rect[2] = sozoomfrom[2] + dw * step;
    rect[3] = sozoomfrom[3] + dh * step;
    zoomboxDraw(rect[0], rect[1], rect[2], rect[3], 10368, 0x7f7f7f80);
    if (sozoomframes == -1) sozoomframes = -2;
}
/**
 * Draws the zoom frame or the delete message of the sign on page.
 */
void signon_pageDrawAfter(void) {
    SetWindow(0, 1, 1);
    if (sozoomframes >= -1) {
        soZoomGfx();
    } else if (signondelete != 0 && splitmsgs[signondelete - 1].unk0 != 0) {
        splitMessageDraw(signondelete - 1);
    } else if (signonmessage != 0 && splitmsgs[signonmessage - 1].unk0 != 0) {
        splitMessageDraw(signonmessage - 1);
    }
}
int signonUpdateTick(int player);
int signonMemCount(void);
int strcmp(const char *, const char *);
char *mcseqSlotMakeName(int slot);
void settingsToMenus(void);
void statsCombine(int players);
FrontState *frontGet(int player);
extern char fullFormat[], duplicateNameFormat[], deleteSlotFormat[], deleteLocalFormat[];
#ifdef VERSION_US_1_1
extern char signonTitle[];
__asm__(".set signonTitle, signonLoadingText + 0x138\n"
        ".set fullFormat, playerDialogTitleFormat + 0x1138\n"
        ".set duplicateNameFormat, playerDialogTitleFormat + 0x1190\n"
        ".set deleteSlotFormat, playerDialogTitleFormat + 0x11c0\n"
        ".set deleteLocalFormat, playerDialogTitleFormat + 0x1218");
#else
__asm__(".set fullFormat, playerDialogTitleFormat + 0x4c8\n"
        ".set duplicateNameFormat, playerDialogTitleFormat + 0x4d8\n"
        ".set deleteSlotFormat, playerDialogTitleFormat + 0x4e8\n"
        ".set deleteLocalFormat, playerDialogTitleFormat + 0x500");
#endif

/**
 * Ticks the main sign on page, which steps through load, update and delete for each player.
 *
 * @param page Page being ticked.
 */
void signon_pageTick(PageInfo *page) {
    int i;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(signonTitle, &signon_page);
#else
    pageSet(languages[cur_language][118], &signon_page);
#endif
    frontfxTick(0);
    if (mpg_state[front->unk0] == 1) {
        splitpageInit(&signonplr_page);
        signonload = 0;
        sozoomframes = -2;
        signondelete = 0;
        signonsave = 0;
        signonmessage = 0;
        sozoomstarted = 0;
        memset(signontobedeleted, 0, sizeof(signontobedeleted));
    } else if (sozoomframes > 0) {
        sozoomframes--;
    } else if (signonmessage) {
        int player = signonmessage - 1;
        int answer = splitMessageTick(player);
        if (answer == 2 || answer == 3) {
            /* Keep the sound argument out of the branch delay slot. */
            
            signonmessage = 0;
            sozoomstarted = 0;
            soundStart(140, 0);
            splitMessageClear(player);
            mpg_state[player] = 3;
        }
        joyClearAll(player);
    } else if (signonload) {
        int player = signonload - 1;
        if (!sozoomstarted) {
            soZoomStart(player);
        } else if (!(mpg.unk4 & 1)) {
            signonLoadStart((void *)player);
            sozoomframes = -1;
        } else if (signonLoadTick(player)) {
            if (signonloadfileid) {
                for (i = 0; i < frontmpg_numplayers; i++) {
                    if (signonGet(i) == -1 && mpg_state[i] == 5) {
                        mpg_state[i] = 2;
                        tofocus[i] = 2000;
                    }
                }
                for (i = 0; i < signonCount(); i++) {
                    if (signoninfo[i].fileid == signonloadfileid) {
                        soundStart(140, 0);
                        tofocus[player] = i + 1;
                        break;
                    }
                }
            } else soundStart(142, 0);
            signonload = 0;
            sozoomstarted = 0;
        }
    } else if (signonsave) {
        int player = signonsave - 1;
        if (!sozoomstarted) {
            soZoomStart(player);
        } else if (!(mpg.unk4 & 1)) {
            signonUpdateStart(player);
        } else {
            int result = signonUpdateTick(player);
            if (result) {
                int id = signonGet(player);
                if (result == 2) {
                    signonDelete(id);
                    signonSet(player, -1);
                    tofocus[player] = 2000;
                    soundStart(142, 0);
                    mpg_state[player] = 3;
                } else if (signoninfo[id].slot != -1) {
                    if (signoninfo[id].slot == 8) {
                        char *msg = 0;
                        if (signonMemCount() >= 16) {
#ifdef VERSION_US_1_1
                            msg = vafmt(fullFormat, plrnewname[player]);
#else
                            char **lang = languages[cur_language];
                            msg = vafmt(fullFormat, lang[328], lang[329], plrnewname[player], lang[330], lang[331]);
#endif
                        } else {
                            int n = signonCount();
                            for (i = 0; i < n; i++) {
                                if (i != id && !strcmp((char *)signonarray[i].name, (char *)plrnewname[player])
                                    && signoninfo[i].slot == 8) break;
                            }
                            if (i < n) {
#ifdef VERSION_US_1_1
                                msg = vafmt(duplicateNameFormat, plrnewname[player]);
#else
                                char **lang = languages[cur_language];
                                msg = vafmt(duplicateNameFormat, lang[332], plrnewname[player], lang[333], lang[334]);
#endif
                            }
                        }
                        if (msg) {
                            signonDelete(id);
                            signonSet(player, -1);
                            tofocus[player] = 2000;
                            soundStart(142, 0);
                            mpg_state[player] = 2;
                            splitMessageStart(player, 2, msg);
                            signonmessage = player + 1;
                            mpg.unk4 |= 2;
                        }
                    }
                    if (signonGet(player) >= 0) {
                        mpg_state[player] = 5;
                        soundStart(140, 0);
                    }
                } else {
                    signonDelete(id);
                    signonSet(player, -1);
                    tofocus[player] = 2000;
                    soundStart(142, 0);
                    mpg_state[player] = 2;
                }
                signonsave = 0;
                sozoomstarted = 0;
            } else if (!sozoomframes) sozoomframes = -1;
        }
    } else if (signondelete) {
        int player = signondelete - 1;
        int id;
        u8 *slot;
        register int zoom;

        slot = &signontobedeleted[player];
        zoom = sozoomstarted;
        /* Compute the slot address before loading the selection. */
        
        id = *slot - 1;
        if (!zoom) {
            soZoomStart(player);
        } else if (!(mpg.unk4 & 2)) {
            char *msg;
            if ((unsigned)signoninfo[id].slot < 8) {
#ifdef VERSION_US_1_1
                msg = vafmt(deleteSlotFormat, signonarray[id].name, mcseqSlotMakeName(signoninfo[id].slot));
#else
                char **lang = languages[cur_language];
                msg = vafmt(deleteSlotFormat, lang[336], signonarray[id].name, lang[337],
                            mcseqSlotMakeName(signoninfo[id].slot), languages[cur_language][338], languages[cur_language][339]);
#endif
                msg = GetPlayerSignOnMessage(player, msg);
            } else {
#ifdef VERSION_US_1_1
                msg = vafmt(deleteLocalFormat, signonarray[id].name);
#else
                char **lang = languages[cur_language];
                msg = vafmt(deleteLocalFormat, lang[341], signonarray[id].name, lang[342], lang[343]);
#endif
                msg = GetPlayerSignOnMessage(player, msg);
            }
            splitMessageStart(player, 1, msg);
            sozoomframes = -1;
            mpg.unk4 |= 2;
        } else if (!(mpg.unk4 & 1)) {
            int answer = splitMessageTick(player);
            if (answer == 2) {
                tofocus[player] = 2000;
                if ((unsigned)signoninfo[id].slot < 8) {
                    signontodelete = id;
                    signonDeleteStart(player);
                } else {
                    signonDelete(id);
                    *slot = 0;
                    signondelete = 0;
                    sozoomstarted = 0;
                }
                soundStart(140, 0);
            } else if (answer == 3) {
                *slot = 0;
                signondelete = 0;
                sozoomstarted = 0;
                soundStart(142, 0);
            }
            if (answer) splitMessageClear(player);
            joyClearAll(player);
        } else if (signonDeleteTick(player)) {
            *slot = 0;
            signondelete = 0;
            sozoomstarted = 0;
        }
    }
    makesignonmenu();
    splitpageTick(page, &signonplr_page);
    {
        int ready;
        for (ready = 0; ready < frontmpg_numplayers; ready++) {
            if (mpg_state[ready] != 5) break;
        }
        if (ready == frontmpg_numplayers) {
            int i;
            settingsToMenus();
            statsCombine(frontmpg_numplayers);
            mpg.story_lvl = 0;
            mpg.pad24[0] = 0;
            mpg.challenge = 0;
            for (i = 0; i < frontmpg_numplayers; i++) {
                int *prefs = signonarray[signonGet(i)].prefs;
                if (!chrPlayable(prefs[21])) prefs[21] = 0;
            }
            mpg.unk4 |= 512;
            for (i = 0; i < 4; i++) frontGet(i)->pages->numboxes = 0;
            checkUnavailableThings();
            frontPageSet(0, &gametype_page);
            pageIn(page);
        } else mpg.unk4 &= ~512;
    }
}
/**
 * Draws the player count page.
 *
 * @param page Page being drawn.
 */
void nplayers_pageGfx(PageInfo *page) {
    pagebackgroundGfx(page);
}
extern MenuItem i0100[];
extern MenuDef nplayers_menu;
int joyUpdatePorts(void);
void emPrintStats(void);
void demoplaybackTick(void);

/**
 * Ticks the player count page, which follows the number of connected controllers.
 *
 * @param page Page being ticked.
 */
void nplayers_pageTick(PageInfo *page) {
    int ports = joyUpdatePorts();
    int i;
    frontfxTick(1);
    pageRoot();
    pageSet(0, &nplayers_page);
    demoplaybackTick();
    for (i = 0; i < 4; i++) {
        i0100[i].itemflags &= ~0x40;
    }
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            i0100[i].dir[3] = i + 1 < ports ? i + 2 : 0;
        }
        if (i >= ports) i0100[i].itemflags |= 0x40;
    }
    if (page->cur > ports) page->cur = ports;
    if (!page->cur) page->cur = 1;
    if (frontfxFinished(1)) {
        if (joyNewBut(currentplayer->player) & 0x800) emPrintStats();
        if ((joyNewBut(front->unk0) & 0x840) && (unsigned)(page->cur - 1) < (unsigned)ports) {
            frontmpg_numplayers = page->cur;
            nplayers_page.firstbox = frontmpg_numplayers;
            frontPageSet(0, &signon_page);
            pageIn(page);
            setStates(1);
            return;
        }
        menutick(page, &nplayers_menu);
        page->numboxes = std_menumake(page->boxes, &nplayers_menu);
    }
}
/**
 * Restores the menu tree position of the last game mode played.
 */
void setlastgamemodepage(void) {
    int mode = mpg.unk0;
    mpg.unk4 &= ~0x10000;
    switch (mode) {
    case 2:
        mtreepos = 3;
        frontPageSet(0, &story_page);
        break;
    case 3:
        mtreepos = 4;
        frontPageSet(0, &arcadeoptions_page);
        break;
    case 4:
        mtreepos = 3;
        frontPageSet(0, &challenge_page);
        break;
    case 6:
        mtreepos = 2;
        frontPageSet(0, &gametype_page);
        break;
    }
}
/**
 * Starts the stats update page when a profile needs saving.
 *
 * @return 1 when the page was started, else 0.
 */
int setStatsUpdatePage(void) {
    int i;
    for (i = 0; i < frontmpg_numplayers; i++) {
        if (signoninfo[signonGet(i)].slot != 8) {
            break;
        }
    }
    if (i == frontmpg_numplayers) {
        return 0;
    }
    so_player = i;
    splitMessageClear(i);
    mpg.unk4 &= ~3;
    frontPageSet(0, &statsupdate_page);
    return 1;
}
/**
 * Draws the stats update page and its message.
 *
 * @param page Page being drawn.
 */
void statsupdate_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (splitmsgs[so_player].unk0 != 0) {
        splitMessageDraw(so_player);
    }
}
#ifdef VERSION_US_1_1
extern char statsTitle[], statsPrompt[];
__asm__(".pushsection .rodata,\"a\",@progbits\n.set statsTitle, playerDialogTitleFormat + 0x1260\n.set statsPrompt, statsTitle + 24\n.popsection");
#endif
int signonUpdateTick(int player);

/**
 * Ticks the stats update page, which saves the profiles and then moves on.
 *
 * @param page Page being ticked.
 */
void statsupdate_pageTick(PageInfo *page) {
    int result;
    pageRoot();
#ifdef VERSION_US_1_1
    pageSet(statsTitle, &nplayers_page);
#else
    pageSet(languages[cur_language][117], &nplayers_page);
#endif
    frontfxTick(0);
    if (!(mpg.unk4 & 2)) {
prompt:
#ifdef VERSION_US_1_1
        splitMessageStart(so_player, 1, signOnMessageCall(so_player, statsPrompt));
#else
        splitMessageStart(so_player, 1, signOnMessageCall(so_player, languages[cur_language][481]));
#endif
        mpg.unk4 |= 2;
        return;
    }
    if (!(mpg.unk4 & 1)) {
        result = splitMessageTick(so_player);
        if (result) splitMessageClear(so_player);
        if (result == 2) {
            signonUpdateStart(so_player);
            return;
        }
        if (result == 3) goto next;
        return;
    } else if (!signonUpdateTick(so_player)) {
        return;
    }
next:
    do {
        so_player++;
    } while (so_player < frontmpg_numplayers && signoninfo[signonGet(so_player)].slot == 8);
    if (so_player < frontmpg_numplayers) {
        mpg.unk4 &= ~1;
        goto prompt;
    }
    pageSet(0, &nplayers_page);
    setlastgamemodepage();
}
/**
 * Collects the miscellaneous unlock flags, such as the last weapon set and challenge mode.
 *
 * @return Bit mask of the unlocked items.
 */
int goodiesGetMisc(void) {
    u8 mask = 0;
    if (weaponsetAvail(8)) {
        mask = 2;
    }
    if (challengeModeAvail()) {
        mask |= 1;
    }
    return mask;
}
/**
 * Collects the unlocked levels.
 *
 * @return Bit mask with one bit per level number.
 */
int goodiesGetLevels(void) {
    int mask = 0;
    int i;
    for (i = 2; i < 31; i++) {
        if (levelAvail(i)) {
            mask |= 1 << i;
        }
    }
    return mask;
}
/**
 * Collects the available characters into a bit set.
 *
 * @param buf Receives the bit set of three words.
 */
void goodiesGetAvailableChrs(u8 *buf) {
    u32 *bits = (u32 *)buf;
    int i;
    bits[0] = 0;
    bits[1] = 0;
    bits[2] = 0;
    for (i = 0; i < sizeof(characterorder); i++) {
        if (chrAvail(characterorder[i])) {
            bits[i >> 5] |= 1 << (i & 31);
        }
    }
}
/**
 * Collects the playable characters into a bit set.
 *
 * @param buf Receives the bit set of three words.
 */
void goodiesGetPlayableChrs(u8 *buf) {
    u32 *bits = (u32 *)buf;
    int i;
    bits[0] = 0;
    bits[1] = 0;
    bits[2] = 0;
    for (i = 0; i < sizeof(characterorder); i++) {
        if (chrPlayable(characterorder[i])) {
            bits[i >> 5] |= 1 << (i & 31);
        }
    }
}
/**
 * Collects the unlocked bot sets.
 *
 * @return Bit mask with the bot sets at bits 9 to 16.
 */
int goodiesGetBotSets(void) {
    int mask = 0;
    int i;
    for (i = 9; i < 17; i++) {
        if (botsetAvail(i - 9)) {
            mask |= 1 << i;
        }
    }
    return mask;
}
/**
 * Saves the current set of unlocks so a later call can detect new ones.
 */
void frontmpgStoreGoodies(void) {
    goodies_cheats = unlockedcheats;
    goodies_levels = goodiesGetLevels();
    goodies_botsets = goodiesGetBotSets();
    goodies_misc = goodiesGetMisc();
    goodiesGetAvailableChrs((u8 *)goodies_availablechrs);
    goodiesGetPlayableChrs((u8 *)goodies_playablechrs);
}
/**
 * Tells whether anything was unlocked since the last store.
 *
 * @return 1 when there is a new unlock, else 0.
 */
int frontmpgNewGoodies(void) {
    unsigned int avail[3];
    unsigned int playable[3];
    int v;
    if (goodies_cheats != unlockedcheats) {
        return 1;
    }
    v = goodiesGetLevels();
    if (goodies_levels != v) {
        return 1;
    }
    v = goodiesGetBotSets();
    if (goodies_botsets != v) {
        return 1;
    }
    v = goodiesGetMisc();
    if (goodies_misc != v) {
        return 1;
    }
    goodiesGetAvailableChrs((u8 *)avail);
    if (avail[0] != goodies_availablechrs[0] ||
        avail[1] != goodies_availablechrs[1] ||
        avail[2] != goodies_availablechrs[2]) {
        return 1;
    }
    goodiesGetPlayableChrs((u8 *)playable);
    if (playable[0] != goodies_playablechrs[0] ||
        playable[1] != goodies_playablechrs[1] ||
        playable[2] != goodies_playablechrs[2]) {
        return 1;
    }
    return 0;
}
#ifdef VERSION_US_1_1
extern char unlockMessages[];
__asm__(".set unlockMessages, playerDialogTitleFormat + 0x12a8");
#define UNLOCK_TEXT(offset, index) (unlockMessages + (offset))
#else
#define UNLOCK_TEXT(offset, index) languages[cur_language][index]
#endif
void *memcpy(void *dst, const void *src, unsigned int size);

/**
 * Gets the announcement text for the next new unlock and records it as seen.
 *
 * @return Text of the announcement, or null when none is new.
 */
char *getNextGoodieString(void) {
    u32 cheats = unlockedcheats;
    int levels = goodiesGetLevels();
    int misc = goodiesGetMisc();
    int botsets = goodiesGetBotSets();
    u32 avail[3], playable[3];
    goodiesGetAvailableChrs((u8 *)avail);
    goodiesGetPlayableChrs((u8 *)playable);
    if ((misc & 1) != (goodies_misc & 1)) {
        goodies_misc = (goodies_misc & ~1) | (misc & 1);
        return UNLOCK_TEXT(0, 438);
    }
    if ((misc & 2) != (goodies_misc & 2)) {
        goodies_misc = (goodies_misc & ~2) | (misc & 2);
        return UNLOCK_TEXT(32, 437);
    }
    if (cheats != goodies_cheats) {
        goodies_cheats = cheats;
        return UNLOCK_TEXT(64, 433);
    }
    if (levels != goodies_levels) {
        goodies_levels = levels;
        return UNLOCK_TEXT(88, 434);
    }
    if (botsets != goodies_botsets) {
        goodies_botsets = botsets;
        return UNLOCK_TEXT(120, 439);
    }
    if (avail[0] != goodies_availablechrs[0] ||
        ((avail[1] ^ goodies_availablechrs[1]) |
         (avail[2] ^ goodies_availablechrs[2]))) {
        memcpy(goodies_availablechrs, avail, sizeof(avail));
        return UNLOCK_TEXT(152, 435);
    }
    if (playable[0] != goodies_playablechrs[0] ||
        ((playable[1] ^ goodies_playablechrs[1]) |
         (playable[2] ^ goodies_playablechrs[2]))) {
        memcpy(goodies_playablechrs, playable, sizeof(playable));
        return UNLOCK_TEXT(184, 436);
    }
    return 0;
}
#undef UNLOCK_TEXT
/**
 * Starts or cancels the unlock announcement.
 *
 * @param msg Text to show, or null to cancel.
 */
void goodieMessage(char *msg) {
    if (msg == 0) {
        goodiemsgtimer = 0;
    } else {
        soundStart(145, 0);
        goodiemsg = msg;
        goodiemsgtimer = 1;
    }
}

extern char *strchr(const char *, int);
extern float g_SinTable[];

/**
 * Draws the unlock announcement with a fade.
 *
 * @param frame Frame count since it began.
 * @param color Packed color.
 * @note Timing assumes 50 frames per second in eu and 60 in the other versions.
 */
void goodieMessageGfx(int frame, u32 color) {
#ifdef VERSION_EU
    enum { FPS = 50 };
#else
    enum { FPS = 60 };
#endif
    int x, y, old, dither;
    u8 *text = (u8 *)goodiemsg;
    int shift, row;
    unsigned int i;
    if (!frame) return;
    dither = dlSetDitherMatrix(2);
    old = textSelect(4);
    /* The original scans the whole message before positioning the lines. */
    for (i = 0; ((u8 *)goodiemsg)[i]; i++) {}
    row = 160;
    if (frame < FPS) {
        shift = (1.0f - g_SinTable[(int)((float)frame / FPS *
            3.141592653589793 * 0.5 * 325.94931f + 0.5f) & 2047]) * window.padc[0];
    } else if ((unsigned int)(frame - FPS * 3) < FPS) {
        shift = -((1.0f - g_SinTable[((int)((float)(frame - FPS * 3) / FPS *
            3.141592653589793 * 0.5 * 325.94931f + 0.5f) + 512) & 2047]) * window.padc[0]);
    } else {
        shift = 0;
    }
    i = 0;
    do {
        u8 *s = text + i;
        u32 c = color;
        char *nl = strchr((char *)s, '\n');
        if (nl) *nl = 0;
        if (*s == '~') {
            c = 0x40787880;
            i++;
        } else if (*s == '`') {
            row += ((fontflags & 1) ? (curfont->width >> 1) : curfont->width) / 2;
            i++;
        }
        s = text + i;
        if (*s) {
            x = window.centerX - textWidth((char *)s) / 2 + shift;
            y = row;
            textPrint(&x, &y, (char *)s, c);
        }
        i += strlen((char *)s) + 1;
        row += (fontflags & 1) ? (curfont->width >> 1) : curfont->width;
        if (nl) *nl = '\n';
    } while (i < strlen((char *)text));
    textSelect(old);
    dlSetDitherMatrix(dither);
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.13d8_13f0.s\"");
#endif

/**
 * Draws the unlock announcement page.
 *
 * @note Timing constants differ for eu.
 */
void goodies_pageGfx(void) {
    int i;
#ifdef VERSION_EU
    enum { PROMPT_START = 50, PROMPT_LENGTH = 100 };
#else
    enum { PROMPT_START = 60, PROMPT_LENGTH = 120 };
#endif
    frontfxGfx(4);
#ifdef VERSION_US_1_1
    dlSetBlend(3);
#else
    dlSetBlend(2);
#endif
    for (i = 0; i < 8; i++) {
        int frame = goodiemsgtimer - i;
        goodieMessageGfx(frame < 0 ? 0 : frame, 0x10102040);
    }
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    if ((unsigned int)(goodiemsgtimer - PROMPT_START) < PROMPT_LENGTH) {
#ifdef VERSION_US_1_1
        char *text = goodieContinueText;
#else
        char *text = languages[cur_language][351];
#endif
        textOutline(window.centerX - textWidth(text) / 2, 180, text, menuitem_fgcol, menuitem_bgcol);
    }
}
/**
 * Ticks the unlock announcement page and steps to the next one.
 *
 * @note Timing constants differ for eu.
 */
void goodies_pageTick(void) {
#ifdef VERSION_EU
    enum { FIRST = 50, HOLD_START = 58, HOLD_LENGTH = 100, FAST_START = 151, HOLD_END = 158, NEXT = 200 };
#else
    enum { FIRST = 60, HOLD_START = 68, HOLD_LENGTH = 120, FAST_START = 181, HOLD_END = 188, NEXT = 240 };
#endif
    pageRoot();
    pageSet(0, &nplayers_page);
    frontfxTick(4);
    if (!frontfxFinished(4)) {
        return;
    }
    if ((unsigned int)(goodiemsgtimer - HOLD_START) < HOLD_LENGTH) {
        if (joyNewBut(0) & 0x40) {
            goodiemsgtimer = HOLD_END;
        }
    } else if (goodiemsgtimer < NEXT) {
        if (goodiemsgtimer < FIRST && (joyNewBut(0) & 0x40)) {
            goodiemsgtimer = FIRST;
        } else if (goodiemsgtimer >= FAST_START && (joyNewBut(0) & 0x40)) {
            goodiemsgtimer = NEXT + 1;
        } else {
            goodiemsgtimer += 2;
        }
    }
    if (goodiemsgtimer < NEXT) {
        return;
    }
    goodieMessage(getNextGoodieString());
    if (goodiemsgtimer) {
        return;
    }
    if ((mpg.unk4 & 0x10000) && setStatsUpdatePage()) {
        return;
    }
    setlastgamemodepage();
}
/**
 * Shows the unlock announcement page with the next announcement.
 */
void frontmpgSetGoodiesPage(void) {
    splitMessageClear(0);
    mpg.unk4 &= ~3;
    frontPageSet(0, &goodies_page);
    goodieMessage(getNextGoodieString());
}
/**
 * Counts idle time in the menu and starts a demo when it runs out.
 *
 * @note The idle time is 4500 frames in eu and 5400 elsewhere, and any button press resets it.
 */
void demoplaybackTick(void) {
    if (joyBut(0)) {
#ifdef VERSION_EU
        mpg.demotimer = 4500;
#else
        mpg.demotimer = 5400;
#endif
    }
    {
#ifdef VERSION_EU
        int sec = mpg.demotimer / 50;
#else
        int sec = mpg.demotimer / 60;
#endif
        (void)sec;
    }
    if (--mpg.demotimer == -1) {
        demoStart(curdemo);
        mpg.unk0 = 1;
#ifdef VERSION_EU
        mpg.demotimer = 4500;
#else
        mpg.demotimer = 5400;
#endif
        curdemo++;
        if (curdemo >= 8) {
            curdemo = 1;
        }
    }
}
extern int arcadelevels[];
extern u16 lastfocus[4];
#ifdef VERSION_US_1_1
extern int chrselflags;
extern char *arcadechrsetnames[], *arcadegunsetnames[];
extern char customSetNames[3][9] __asm__("txt.531");
extern StatsDisplay disp_chrset[], disp_wpsets[];
extern char customSetFormat[], customWeaponLabel[];
__asm__(".set customSetFormat, playerDialogTitleFormat + 0x13a8\n"
        ".set customWeaponLabel, goodieContinueText + 0x110");
#endif
/**
 * Sets the multiplayer front end up at boot.
 */
void frontmpgMake(void) {
    int i;
    frontmpg_numplayers = 1;
    memset(&mpg, 0, sizeof(mpg));
    mpg.unk0 = 0;
    mpg.story_lvl = 0;
    mpg.challenge = 0;
    for (i = 0; i < 18; i++) {
        if (arcadelevels[i] == 14) break;
    }
    mpg.pad24[0] = i;
    mpg.pad24[1] = arcadelevels[i];
#ifdef VERSION_US_1_1
    chrselflags = 0;
    for (i = 0; i < 8; i++) {
        disp_chrset[i].index = i;
        disp_chrset[i].text = arcadechrsetnames[i];
    }
    for (i = 0; i < 3; i++) {
        disp_chrset[i + 8].index = i + 8;
        disp_chrset[i + 8].text = customSetNames[i];
        strcpy(customSetNames[i], vafmt(customSetFormat, i + 1));
    }
    disp_chrset[i + 8].text = 0;
#endif
    for (i = 0; i < 10; i++) {
        chrsel[i].team = i < 6 ? i / 3 : (i - 6) / 2 + 2;
        chrsel[i].pad8 = 1;
        chrsel[i].active = i < 6;
    }
    memset(custombotsets, 255, sizeof(custombotsets));
#ifdef VERSION_US_1_1
    disp_wpsets[0].index = 0;
    disp_wpsets[0].text = customWeaponLabel;
    for (i = 1; i < 10; i++) {
        disp_wpsets[i].index = i;
        disp_wpsets[i].text = arcadegunsetnames[i - 1];
    }
    disp_wpsets[10].text = 0;
#endif
    for (i = 0; i < 4; i++) lastfocus[i] = signon_page.firstbox;
    gameoptionsMake();
}
/**
 * Queues the assets of the front end and its stage props.
 */
void frontmpgPreload(void) {
    frontfxPreload();
    guiPreload();
    zoomboxPreload();
    propAddPreLoad(361);
    propAddPreLoad(366);
    propAddPreLoad(367);
    propAddPreLoad(379);
    propAddPreLoad(370);
    propAddPreLoad(360);
    propAddPreLoad(381);
    propAddPreLoad(159);
    propAddPreLoad(160);
    propAddPreLoad(161);
    propAddPreLoad(162);
    propAddPreLoad(163);
    propAddPreLoad(164);
    propAddPreLoad(165);
    propAddPreLoad(166);
    propAddPreLoad(167);
    propAddPreLoad(168);
    propAddPreLoad(497);
    mmfilePreloadBuiltinMaps();
}
extern int menuitem_normalfont, menuitem_bigfont;
extern PageDef40 arcade_page;
void frontfxReset(void);
void guiReset(void);
void zoomboxReset(void);
void mmfileReset(void);
void *memcardFileAlloc(int size, int flags);
#ifndef VERSION_US_1_1
extern int chrselflags;
extern s16 arcadechrsetnames[], arcadegunsetnames[];
extern char customSetNames[3][32] __asm__("txt.537");
extern StatsDisplay disp_chrset[], disp_wpsets[];
extern char customSetFormat[];
__asm__(".set customSetFormat, curdemo - 6");
#endif
/**
 * Sets up the front end state for a new visit, including colors and the starting page.
 */
void frontmpgReset(void) {
    int i;
    frontfxReset();
    guiReset();
    zoomboxReset();
    menuitem_fgcol = 0x64646480;
    menuitem_bgcol = 0x14141480;
    menuitem_normalfont = 1;
    menuitem_bigfont = 2;
    textSelect(1);
#ifndef VERSION_US_1_1
    chrselflags = 0;
    for (i = 0; i < 8; i++) {
        disp_chrset[i].index = i;
        disp_chrset[i].text = languages[cur_language][arcadechrsetnames[i]];
    }
    for (i = 0; i < 3; i++) {
        disp_chrset[i + 8].index = i + 8;
        disp_chrset[i + 8].text = customSetNames[i];
        strcpy(customSetNames[i], vafmt(customSetFormat, languages[cur_language][352], i + 1));
    }
    disp_chrset[i + 8].text = 0;
    disp_wpsets[0].index = 0;
    disp_wpsets[0].text = languages[cur_language][353];
    for (i = 1; i < 10; i++) {
        disp_wpsets[i].index = i;
        disp_wpsets[i].text = languages[cur_language][arcadegunsetnames[i - 1]];
    }
    disp_wpsets[10].text = 0;
#endif
    memset(chrprops, 0, sizeof(chrprops));
    mpg.unk4 &= 0xffff0000;
    signon_buf = memcardFileAlloc(0xb790, 0);
    mpg.unk4 &= ~1;
    switch (mpg.unk0) {
    case 0: case 1:
        frontPageSet(0, &nplayers_page);
        break;
    case 2: case 3: case 4: case 6:
        if (frontmpgNewGoodies()) {
            frontmpgSetGoodiesPage();
            break;
        }
        if ((mpg.unk4 & 0x10000) && setStatsUpdatePage()) break;
        setlastgamemodepage();
        break;
    case 5:
        mpg.unk4 |= 0x80;
    default:
        mtreepos = 3;
        frontPageSet(0, &arcade_page);
        break;
    }
    front->unk28 = 0;
    front->flags &= ~3;
    mmfileReset();
    for (i = 3; i >= 0; i--) {
        ((int *)stage)[3-i] = 0;
        gun[3-i] = 0;
        gun2[3-i] = 0;
        stageprop[3-i] = 0;
        gundrawflag[3-i] = 0;
        gundrawflag2[3-i] = 0;
        propdrawflag[3-i] = 0;
    }
    {
        int none = -1;
#ifdef VERSION_US_1_1
        for (i = 3; i >= 0; i--) actingsound[i] = none;
#else
        int *sounds = actingsound;
        for (i = 3; i >= 0; i--) sounds[i] = none;
#endif
    }
#ifdef VERSION_EU
    mpg.demotimer = 4500;
#else
    mpg.demotimer = 5400;
#endif
    memset(&gameparms, 0, sizeof(gameparms));
}

/**
 * Deletes the stage props at the end of the front end.
 */
void frontmpgEnd(void) {
    resetchrprops();
}

/**
 * Sets flag bits of the multiplayer front end.
 *
 * @param flags Flag bits to set.
 */
void frontmpgSetFlags(int flags) {
    mpg.unk4 |= flags;
}
/**
 * Copies the saved display setting into the menu variable.
 */
void settingsToMenus(void) {
    int *p = settingsGet();
    gvSetValue(&gv_dispx, *p);
}

/**
 * Copies the menu variable into the saved display setting.
 */
void menusToSettings(void) {
    *settingsGet() = gv_dispx.step;
}

#ifdef VERSION_EU
#define TICKS_PER_MINUTE 3000
#else
#define TICKS_PER_MINUTE 3600
#endif

/**
 * Builds the game parameters from the front end choices and starts the match.
 */
void frontmpgStartGame(void) {
    GameParams *p = &gameparms;
    u8 *teamsPtr = p->teams;
    u8 *chrPtr = p->chr;
    u8 *teamPtr = p->team;
    frontmpgStoreGoodies();
    p->localPlayers = p->players = frontmpg_numplayers;
    p->bots = 0;
    p->teamCount = 0;
    memset(teamsPtr, 0, sizeof(p->teams));
    memset(teamPtr, 0, sizeof(p->team));
    memset(chrPtr, 0, sizeof(p->chr));

    switch (gametype_page.firstbox) {
    case 1:
        mpg.unk0 = 2;
        p->level = storydata[mpg.story_lvl].unk2;
        p->mode = 7;
        p->flags = 8;
        p->time = 0;
        p->kills = 0;
        p->score = 0;
        break;
    case 3: {
        ChallengeSetup *setup = challengeGetSetupNum(mpg.challenge);
        int teams[6], i;
        p->players = 1;
        p->localPlayers = 1;
        p->level = setup->level;
        p->challenge = mpg.challenge;
        p->mode = setup->mode;
        p->difficulty = 1;
        p->flags = setup->flags | 32;
        p->time = 0;
        p->kills = 0;
        p->score = 0;
        memset(teams, 0, sizeof(teams));
        for (i = 0; i < 11 && setup->chrs[i * 4] >= 0; i++) {
            p->chr[i] = setup->chrs[i * 4];
            p->team[i] = setup->chrs[i * 4 + 3];
            p->skill[i] = 2;
            if (setup->flags & 1) teams[setup->chrs[i * 4 + 3]] = 1;
        }
        p->bots = i - 1;
        p->teamCount = 0;
        if (setup->flags & 1) {
            for (i = 1; i < 6; i++) {
                if (teams[i]) p->teams[p->teamCount++] = i;
            }
        }
        mpg.unk0 = 4;
        break;
    }
    case 2: {
        int teams[5], i;
        int j;
        p->level = mpg.pad24[1];
        p->mode = mpg.unk30;
        p->difficulty = 1;
        p->flags = gv_dispradar.value ? 2 : 0;
        p->flags |= gv_spawngun.value ? 0x200 : 0;
        p->flags |= gv_handicaps.value ? 0x10000 : 0;
        p->time = 0;
        p->kills = 0;
        p->score = 0;
        switch (p->mode) {
        case 1:
            p->flags |= gv_teamplay.value ? 1 : 0;
            if (gv_teamplay.value) p->flags |= gv_useteamstarts.value ? 0 : 0x20000;
            if (!gv_bagshoot.value) p->flags |= 0x800;
            p->time = gv_timelimit.value * TICKS_PER_MINUTE;
            break;
        case 3:
            p->flags |= gv_teamplay.value ? 1 : 0;
            if (gv_teamplay.value) p->flags |= gv_useteamstarts.value ? 0 : 0x20000;
            p->time = gv_timelimit.value * TICKS_PER_MINUTE;
            p->kills = gv_killlimit.value;
            p->flags |= gv_oneshotkill.value ? 4 : 0;
            if (!gv_scoremethod.value) p->flags |= 16;
            break;
        case 2:
        case 5:
            p->flags |= 1;
            p->time = gv_timelimit.value * TICKS_PER_MINUTE;
            p->score = gv_scorelimit.value;
            break;
        case 6:
            p->flags |= 1;
            p->flags &= ~0x200u;
            break;
        case 4:
            p->flags |= 1;
            p->score = 1;
            break;
        }
        if (p->flags & 1) {
            p->flags |= gv_friendfire.value ? 8 : 0;
        }
        memset(teams, 0, sizeof(teams));
        if (p->flags & 1) {
            for (i = 0; i < frontmpg_numplayers; i++) teams[playerteams[i]] = 1;
            for (i = 0; i < 4; i++) {
                if (countBots(i + 1)) teams[i] = 1;
            }
            for (i = 0; i < 5; i++) {
                if (teams[i]) p->teams[p->teamCount++] = i + 1;
            }
        }
        for (i = 0; i < frontmpg_numplayers; i++) {
            p->team[i] = (p->flags & 1) ? playerteams[i] + 1 : 0;
            p->chr[i] = signonarray[signonGet(i)].prefs[21];
            p->skill[i] = 0;
        }
        i = frontmpg_numplayers;
        for (j = 0; j < 10; j++) {
            if (chrsel[j].chr < 0 || !chrsel[j].active) continue;
            if ((p->flags & 1) && !mpg.allowedteams[chrsel[j].team]) continue;
            p->team[i] = (p->flags & 1) ? chrsel[j].team + 1 : 0;
            p->chr[i] = chrsel[j].chr;
            p->skill[i] = chrsel[j].pad8;
            i++;
        }
        p->bots = i - frontmpg_numplayers;
        mpg.unk0 = 3;
        break;
    }
    }
    gameDeferedReset(p);
}
#undef TICKS_PER_MINUTE
__asm__(".pushsection .rodata,\"a\",@progbits\n.p2align 4\n.popsection");

void calPropMatrices(FrontAnimOb *ob, float frame);

/**
 * Stops the character animations of all players and returns them to a rest pose.
 */
void animStopImmediately(void) {
    int count = frontmpg_numplayers;
    int player = 0;
    for (; player < count; player++) {
        FrontAnimOb *ob = chrprops[player]->ob;
        CharProp *stage = stageprop[player];
        ob->speed = 0;
        if (stage) {
            FrontAnimOb *stageOb = stage->ob;
            int mode = ob->state->mode;
            float frame = 1.0919894f;
            stageOb->speed = 0;
            if (!mode) {
                frame = 1.05f;
            }
            calPropMatrices(stageOb, frame);
            count = frontmpg_numplayers;
        }
    }
}
#ifdef VERSION_US_1_1
#define FRAME0 9.1666669846f
#define FRAME1 9.6166667938f
#define FRAME2 10.1166667938f
#define FRAME3 10.7833337784f
#define FRAME4 11.1333341599f
#define FRAME5 11.4500007629f
#define FRAME6 11.7666673660f
#define FRAME7 12.0833339691f
#define FRAME8 12.4000005722f
#define FRAME9 13.0333337784f
#define SOUND_OFFSET 4
#else
#define FRAME0 9.1668491364f
#define FRAME1 9.6168584824f
#define FRAME2 10.1168680191f
#define FRAME3 10.7835483551f
#define FRAME4 11.1335554123f
#define FRAME5 11.4502286911f
#define FRAME6 11.7669010162f
#define FRAME7 12.0835742950f
#define FRAME8 12.4002475739f
#define FRAME9 13.0335931778f
#define SOUND_OFFSET 0
#endif
extern int animplayed[][80], fe_propanim[][4], animRightTag[];
int curAnim(CharProp *, int);
int curAnimComplete(FrontAnimOb *);
void setAnim(CharProp *, int, float, float);
void propSetAttached(CharProp *, FrontAnimOb *, int, int);
int soundDelayStartEx(int, int, int, int);
float sqrtf(float);
#define SLOT front->unk0
#define ANIM(n) fe_animation_list[id][n]
#define PROP(n) fe_propanim[ANIM(4) - 1][n]
#define NEWPROP(n) ((CharProp *)propNew(n, 0, 0, 0, 0))
#define POSITION()                                                                                      \
    {                                                                                                   \
        p->x = stage[SLOT]->pos[0];                                                                     \
        p->y = stage[SLOT]->pos[1];                                                                     \
        p->z = stage[SLOT]->pos[2];                                                                     \
        tlhAdjustChrPosition(p);                                                                        \
    }
#define ATTACH(g, n)                                                                                    \
    {                                                                                                   \
        g[SLOT]->player = SLOT;                                                                         \
        obInstSetAnim(g[SLOT]->ob, 1, 0.0f);                                                            \
        g[SLOT]->owner = p->owner;                                                                      \
        propSetAttached(g[SLOT], p->ob, p->ob->parts[8 - n], n);                                        \
        g[SLOT]->owner = p->owner;                                                                      \
    }
/**
 * Advances the stage character animation and its sound for the current player.
 *
 * @param page Page being ticked.
 */
void animTick(PageInfo *page) {
    register CharProp *p __asm__("$17") = chrprops[SLOT];
    int id = p->chr->id;
    int a, b;
    p->unk158 = 0;
    p->x -= fxStageOffset[SLOT];
    stage[SLOT]->pos[0] -= fxStageOffset[SLOT];
    if (stageprop[SLOT])
        stageprop[SLOT]->x -= fxStageOffset[SLOT];
    if (id == 29 && gun[SLOT])
        gun[SLOT]->x = stage[SLOT]->pos[0];
    p->unk158 = 0;
    if (page->def != &characterselect_page && page->def != &chrplayer_page &&
        page->def != &storychrsel_page && page->def != &storychr_page && page->def != &challengechr_page)
        return;
    switch (mpg_state[SLOT]) {
    case 6:
        if (stageprop[SLOT]) {
            stageprop[SLOT]->ob->speed = 0;
            if (!chrprops[SLOT]->ob->state->mode)
                calPropMatrices(stageprop[SLOT]->ob, 1.05f);
            else
                calPropMatrices(stageprop[SLOT]->ob, 1.0919894f);
        }
        break;
    case 2: {
        float x = p->x - stage[SLOT]->pos[0];
        float y = p->y - stage[SLOT]->pos[1];
        float z = p->z - stage[SLOT]->pos[2];
        float distance = sqrtf(x * x + y * y + z * z);
        if (!curAnim(p, ANIM(0)) || (ANIM(0) == 524 && p->ob->speed > 0) ||
            (ANIM(0) == 525 && p->ob->speed > 0) || (ANIM(0) == ANIM(2) && distance > 0.5f)) {
            if (ANIM(0) == 524 || ANIM(0) == 525)
                setAnim(p, ANIM(0), 0, 0);
            else if (id == 29)
                setAnim(p, ANIM(0), 0, 0.55f);
            else
                setAnim(p, ANIM(0), 0, 1);
            {
                int slot = SLOT;
                p->flags |= 0x1000000;
                p->x = stage[slot]->pos[0];
                p->y = stage[slot]->pos[1];
                p->z = stage[slot]->pos[2];
                tlhAdjustChrPosition(p);
            }
        }
        if (!gun[SLOT] && ANIM(3) == 1) {
            if (id == 13)
                gun[SLOT] = NEWPROP(379);
            else if (id == 1)
                gun[SLOT] = NEWPROP(360);
            else if (id == 31 || id == 40)
                gun[SLOT] = NEWPROP(370);
            else if (ANIM(1) == 473)
                gun[SLOT] = NEWPROP(367);
            else if (id == 29)
                gun[SLOT] = (CharProp *)propNew(165, stage[SLOT]->pos[0], -1, 1.9f, 180);
            else if (id == 6)
                gun[SLOT] = NEWPROP(366);
            else
                gun[SLOT] = NEWPROP(361);
            gun[SLOT]->player = SLOT;
            gun[SLOT]->owner = p->owner;
            if (id != 29)
                propSetAttached(gun[SLOT], p->ob, p->ob->parts[7], 1);
            gun[SLOT]->owner = p->owner;
            gundrawflag[SLOT] = 0;
        }
        animplayed[SLOT][id] = 0;
        if (gun[SLOT] && ANIM(3) == 2) {
            propDelete(gun[SLOT]);
            gun[SLOT] = 0;
            gundrawflag[SLOT] = 0;
            if (gun2[SLOT]) {
                propDelete(gun2[SLOT]);
                gun2[SLOT] = 0;
                gundrawflag2[SLOT] = 0;
            }
        }
        if (stageprop[SLOT] && stageprop[SLOT]->ob->anim != PROP(1)) {
            propDelete(stageprop[SLOT]);
            stageprop[SLOT] = 0;
            propdrawflag[SLOT] = 0;
        }
        if (!stageprop[SLOT] && ANIM(3) == 4 && PROP(1) != -1) {
            stageprop[SLOT] = (CharProp *)propNew(PROP(0), p->x, p->y, p->z, 180);
            stageprop[SLOT]->player = SLOT;
            obInstSetAnim(stageprop[SLOT]->ob, PROP(1), 1);
            stageprop[SLOT]->flags |= 0x1000000;
            propdrawflag[SLOT] = 0;
        } else if (stageprop[SLOT] && propdrawflag[SLOT]) {
            if (!p->ob->state->mode)
                calPropMatrices(stageprop[SLOT]->ob, 1.05f);
            else
                calPropMatrices(stageprop[SLOT]->ob, 1.0919894f);
        }
        break;
    }
    case 3:
    case 4:
    case 5:
        if (ANIM(4) && !stageprop[SLOT]) {
            stageprop[SLOT] = (CharProp *)propNew(PROP(0), p->x, p->y, p->z, 180);
            stageprop[SLOT]->player = SLOT;
            obInstSetAnim(stageprop[SLOT]->ob, PROP(2), 1);
            stageprop[SLOT]->flags |= 0x1000000;
            propdrawflag[SLOT] = 0;
        } else if (ANIM(4) && stageprop[SLOT]) {
            if (p->ob->anim != PROP(2) && !animplayed[SLOT][id] && PROP(2) != -1) {
                obInstSetAnim(stageprop[SLOT]->ob, PROP(2), 1);
                propdrawflag[SLOT] = 0;
            }
            if (!p->ob->state->mode)
                calPropMatrices(stageprop[SLOT]->ob, 1.05f);
            else
                calPropMatrices(stageprop[SLOT]->ob, 1.0919894f);
        }
        if (curAnim(p, ANIM(0)) && (!curAnim(p, ANIM(1)) || p->ob->speed == 0) &&
            !animplayed[SLOT][id]) {
            int sound;
            ChrDef *table = chrs;
            register int offset __asm__("$4") = id * sizeof(ChrDef);
            ChrDef *def;
            s16 *sounds;
            /* Keep the table base and entry address separate for EE GCC. */
            __asm__("" : "+r"(table));
            def = (ChrDef *)((int)table + offset);
            __asm__("" : "+r"(def));
            sounds = *(s16 **)(def->pad + SOUND_OFFSET);
            sound = sounds[24];
            animplayed[SLOT][id] = 1;
            if (id == 29)
                setAnim(p, ANIM(1), 0, 0.55f);
            else
                setAnim(p, ANIM(1), 0, 1);
            POSITION();
            if (stageprop[SLOT]) {
                stageprop[SLOT]->x = p->x;
                stageprop[SLOT]->y = p->y;
                stageprop[SLOT]->z = p->z;
                stageprop[SLOT]->ob->frame = 0;
            }
            if (sound && actingsound[SLOT] < 0)
                actingsound[SLOT] = soundDelayStartEx(sound, 0, 0, 1);
        }
        if (!gun[SLOT] && ANIM(3) == 2) {
            if (ANIM(0) == 675) {
                gun[SLOT] = NEWPROP(381);
                ATTACH(gun, 1);
                gun2[SLOT] = NEWPROP(381);
                ATTACH(gun2, 2);
            } else {
                gun[SLOT] = NEWPROP(370);
                ATTACH(gun, 1);
            }
        }
        break;
    }
    if (gun[SLOT] || stageprop[SLOT]) {
        a = 0;
        b = 0;
        if (mpg_state[SLOT] >= 3 && mpg_state[SLOT] <= 5 && curAnim(p, ANIM(1))) {
            if (ANIM(1) == 695) {
                if (p->ob->frame >= 0.7f && p->ob->frame < 1.7f)
                    a = (int)tickframenum % 6 == 0;
            } else if (ANIM(1) == 674) {
                if (p->ob->frame >= FRAME0 && p->ob->frame < FRAME1)
                    a = !(tickframenum % 4);
                if (p->ob->frame >= FRAME2 && p->ob->frame < FRAME3)
                    a = !(tickframenum % 4);
                if (p->ob->frame >= FRAME4 && p->ob->frame < FRAME5)
                    a = !(tickframenum % 4);
                if (p->ob->frame >= FRAME6 && p->ob->frame < FRAME7)
                    a = !(tickframenum % 4);
                if (p->ob->frame >= FRAME8 && p->ob->frame < FRAME9)
                    a = !(tickframenum % 4);
            } else if (ANIM(1) == 667 && p->ob->frame >= 3.5f && p->ob->frame < 5.4f) {
                a = (int)tickframenum % 10 == 0;
                b = (int)tickframenum % 10 == 5;
            }
        }
        if (gun[SLOT]) {
            if (a)
                gun[SLOT]->ob->bits |= 1;
            else
                gun[SLOT]->ob->bits &= ~1;
        }
        if (gun2[SLOT]) {
            if (b)
                gun2[SLOT]->ob->bits |= 1;
            else
                gun2[SLOT]->ob->bits &= ~1;
        }
        if (ANIM(3) == 2 || ANIM(3) == 3) {
            if (curAnim(p, ANIM(1))) {
                if (p->ob->frame >= animRightTag[p->ob->anim] / 60.0f) {
                    if (ANIM(0) == 649 && p->ob->frame >= 5.983333f) {
                        propDelete(stageprop[SLOT]);
                        stageprop[SLOT] = 0;
                        propdrawflag[SLOT] = 0;
                    } else if (ANIM(3) == 2) {
                        gun[SLOT]->flags |= 0x1000000;
                        gundrawflag[SLOT] = 1;
                        if (gun2[SLOT] && p->ob->frame >= 2) {
                            gun2[SLOT]->flags |= 0x1000000;
                            gundrawflag2[SLOT] = 1;
                        }
                    } else if (!(stageprop[SLOT]->flags & 0x1000000)) {
                        if (!(stageprop[SLOT]->flags & 256)) {
                            stageprop[SLOT]->flags |= 0x1000000;
                            propdrawflag[SLOT] = 0;
                        }
                    } else {
                        stageprop[SLOT]->flags |= 0x1000000;
                        propdrawflag[SLOT] = 1;
                    }
                } else {
                    gundrawflag[SLOT] = 0;
                    gundrawflag2[SLOT] = 0;
                    propdrawflag[SLOT] = 0;
                }
            }
        } else if (ANIM(3) == 1) {
            gundrawflag[SLOT] = 1;
            gundrawflag2[SLOT] = 1;
        } else {
            gundrawflag[SLOT] = 0;
            gundrawflag2[SLOT] = 0;
            propdrawflag[SLOT] = 0;
        }
    }
    if (curAnim(p, ANIM(1)) && curAnimComplete(p->ob)) {
        if (ANIM(2) != -1) {
            setAnim(p, ANIM(2), 0, 1);
            if (stageprop[SLOT] && ANIM(0) == ANIM(2) && PROP(1) != -1)
                obInstSetAnim(stageprop[SLOT]->ob, PROP(1), 1);
        } else
            propdrawflag[SLOT] = 0;
        if (p->ob->anim != PROP(3) && (ANIM(3) == 3 || ANIM(3) == 4) && PROP(3) != -1) {
            obInstSetAnim(stageprop[SLOT]->ob, PROP(3), 1);
            propdrawflag[SLOT] = 0;
        }
    }
    if (ANIM(3) == 4 && stageprop[SLOT]) {
        stageprop[SLOT]->flags |= 0x1000000;
        propdrawflag[SLOT] = 1;
    }
}
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.nop\n\t.popsection\n");
