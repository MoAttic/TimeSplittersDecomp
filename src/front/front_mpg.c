/* TimeSplitters (USA) v2.00, front/front_mpg.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

typedef struct {
    void *tick;
    void *draw;
    int unk8;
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
    int flags;
    int padc[4];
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
    u8 pad4[256];
} SplitMsg;

typedef struct {
    u8 pad0[2972];
    float angle;
} CharData;

typedef struct {
    u8 pad0[80];
    int unk50;
    float angle;
    u8 pad58[264];
    CharData *chr;
} CharProp;

typedef struct {
    int x;
    int w;
    int centerX;
    int padc[2];
    int y;
    int h;
    int pad1c[15];
    int xwide;
} WindowInfo;

typedef struct {
    char pad0[8];
    int cur;
    int width;
} FontInfo;

typedef struct {
    u8 pad0[48];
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
    u8 pad[44];
#else
    s16 name_idx;
    u8 pad[42];
#endif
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
extern short tofocus[4];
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
    u8 pad[36];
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
extern u32 gameparms[];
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
int soundStart(int id, int a1);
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
extern int fxCameraFlashScalar[];
extern int goodies_cheats;
extern int goodies_levels;
extern int goodies_botsets;
extern u8 goodies_misc;
extern int goodiemsgtimer;
extern char *goodiemsg;
extern u8 goodies_availablechrs[];
extern u8 goodies_playablechrs[];
extern FrontState *front;
extern u8 characterorder[64];
extern u8 curdemo;
extern int chrpresets[];
extern signed char custombotsets[][10];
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
void dlSetDitherMatrix(int m);
Box *frontGetBox(PageInfo *page, u16 id);
void guiHGradient(int x1, int y1, int x2, int y2, u32 col, int a1, int a2);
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
	".include \"asm/data/front/front_mpg.c.0/rodata.0030_0bc0.s\"\n"
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"s_select:\n"
	"\t.asciz \"^2 Select\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.0bd0_0dd8.s\"\n"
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
	".include \"asm/data/front/front_mpg.c.0/rodata.0e48_1430.s\"\n"
	".include \"asm/data/front/front_mpg.c.0/rodata.p1.s\"\n"
);
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/rodata.s\"");
#endif
__asm__(".include \"asm/data/front/front_mpg.c.0/lit4.0000_0040.s\"");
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

void setStates(int s) {
    memset(mpg_state, (unsigned char)s, 4);
}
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
void pageRoot(void) {
    mtreepos = 0;
}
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
void pageIn(PageInfo *page) {
    mtreepos++;
    mtree[mtreepos].title = 0;
    *(u16 *)&page->def->unk8 = page->cur;
    soundStart(143, 0);
}
void pageSetTitle(void *title) {
    mtree[mtreepos].title = title;
    makemtreeTitle();
}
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

void splitMessageStart(int idx, int val, const char *str) {
    SplitMsg *m = &splitmsgs[idx];
    strncpy(((char *)m) + 4, str, 256);
    m->unk0 = val;
    (((char *)m) + 4)[255] = 0;
}
void splitMessageClear(int idx) {
    splitmsgs[idx].unk0 = 0;
}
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
            char *s = (char *)m + 4;
            guiDrawFormattedText((MsgBox *)s, 0, (h - textHeight(s)) / 2, 1, menuitem_fgcol, menuitem_bgcol);
        }
    }
}
extern int split_joybutton[4] __asm__("joybutton.147");
int splitMessageTick(int idx) {
    SplitMsg *m = &splitmsgs[idx];
    int i;
    if (m->unk0 != 0) {
        for (i = 0; m->pad4[i] != 0; i++) {
            if (m->pad4[i] == '^') {
                int c = m->pad4[i + 1];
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
__asm__(".include \"asm/fn/SetWindow.s\"");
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
void displayoffsetx_onchange(int *val) {
    db.disp[0].display.DX = (*val * 4 + 676) & 0xffc;
    db.disp[1].display.DX = db.disp[0].display.DX;
}
void musicvolume_onchange(void) {
    musicSetFrontEndVolume();
}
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

__asm__(".include \"asm/fn/frontStartMessage.s\"");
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
void signonLoadStart(void *p) {
    mcseqUnvalidateCards();
    signonLoadRetry(p);
}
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
__asm__(".include \"asm/fn/signonLoadTick.s\"");
void signonUpdateStart(void) {
    soupstate = 0;
    mpg.unk4 |= 1;
    mpg.unk4 &= ~4;
    mpg.unk4 &= ~8;
    mpg.unk4 &= ~0x20;
}
__asm__(".include \"asm/fn/signonUpdateTick.s\"");
void signonDeleteStart(void) {
    soupstate = 0;
    mpg.unk4 |= 1;
    mpg.unk4 &= ~8;
}
__asm__(".include \"asm/fn/signonDeleteTick.s\"");
int frontmpgGetGunComboNum(int idx) {
    int *table = (gv_weaponset.value != 0) ? gunpresets[gv_weaponset.value + 8] : gunzpack;
    int val = table[idx];
    return (val == -1) ? 0 : val;
}
int weaponsetAvail(int set) {
    WeaponSetUnlock unlock = weaponSetUnlock;
    if (set + 9 == 17) {
        return unlockedEx(&unlock, 0);
    }
    return 1;
}
void weaponSetDec(void) {
    soundStart(141, 0);
    do {
        gv_weaponset.value--;
        if (gv_weaponset.value < 0) {
            gv_weaponset.value = 9;
        }
    } while (gv_weaponset.value != 0 && !weaponsetAvail(gv_weaponset.value - 1));
}

void weaponSetInc(void) {
    soundStart(141, 0);
    do {
        gv_weaponset.value++;
        if (gv_weaponset.value >= 10) {
            gv_weaponset.value = 0;
        }
    } while (gv_weaponset.value != 0 && !weaponsetAvail(gv_weaponset.value - 1));
}
__asm__(".include \"asm/fn/weapons_pageDraw.s\"");
int checkNoGuns(void) {
    return 0;
}
__asm__(".include \"asm/fn/weapons_pageTick.s\"");
__asm__(".include \"asm/fn/chrsets_pageDraw.s\"");
void botsetInit(int set) {
    int i;
    if (set < 8) {
        int *bots = (int *)((char *)chrpresets + 0x18c + set * 44);
        for (i = 0; i < 10; i++) {
            chrsel[i].chr = bots[i];
        }
    } else {
        for (i = 0; i < 10; i++) {
            chrsel[i].chr = custombotsets[set - 8][i];
        }
    }
}
void chrsetDec(void) {
    soundStart(141, 0);
    do {
        gv_chrset.value--;
        if (gv_chrset.value < 0) {
            gv_chrset.value = 10;
        }
    } while (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value));
}
void chrsetInc(void) {
    soundStart(141, 0);
    do {
        gv_chrset.value++;
        if (gv_chrset.value >= 11) {
            gv_chrset.value = 0;
        }
    } while (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value));
}
__asm__(".include \"asm/fn/chrsets_pageTick.s\"");
extern int chrlistrow;
extern int chrlistrowtop;
extern int gunzlistrow;
extern int gunzlistrowtop;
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
__asm__(".include \"asm/fn/checkAllowedTeams.s\"");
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
__asm__(".include \"asm/fn/checkOkToGo.s\"");
__asm__(".include \"asm/fn/drawTeamPlayers.s\"");
__asm__(".include \"asm/fn/drawTeamBots.s\"");
void drawTeamBots(int team, int *x, int y, int flag);
#ifdef VERSION_US_1_1
extern char s_bots[];
extern char s_nobots[];
#endif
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
__asm__(".include \"asm/fn/drawLittleGuys.s\"");
void drawWarning(int x, int y, char *msg) {
    u32 col = ((u32)flashalpha << 24) | ((u32)flashalpha << 16) | 0x80;
    int old = textSelect(1);
    guiDrawImage(36, col, (float)x, (float)(y + 2));
    textOutline(x + 16, y, msg, col, 128);
    textSelect(old);
}
__asm__(".include \"asm/fn/audiovideo_pageDraw.s\"");
extern PageDef40 audiovideo_page;
extern MenuDef audiovideo_menu;
extern MenuItem i04b00[];
extern FrontGameVar gv_playmusic;
extern FrontGameVar gv_playsound;
#ifdef VERSION_US_1_1
extern char s_audiovideo[];
#endif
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
__asm__(".include \"asm/fn/tlhAdjustChrPosition.s\"");
__asm__(".include \"asm/fn/selectChar.s\"");
void rotateChar(CharProp *p, float angle) {
    p->angle = angle;
    p->chr->angle = angle;
    p->unk50 = 0;
}
__asm__(".include \"asm/fn/drawChar.s\"");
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
__asm__(".include \"asm/fn/chrplayer_pageDraw.s\"");
typedef struct {
    int id;
} RcObj;
typedef struct {
    unsigned char pad0[32];
    RcObj *ob;
} RcProp;
extern RcProp *rcprops[4] __asm__("chrprops");
void obFreeTextures(int id);
void propDelete(RcProp *p);
void obResetTextures(void);
void resetchrprops(void)
{
    int i, j, n;
    for (i = 0; i < 4; i++) {
        n = 0;
        if (rcprops[i]) {
            for (j = 0; j < 4; j++) {
                if (rcprops[j] && rcprops[j]->ob->id == rcprops[i]->ob->id) {
                    n++;
                }
            }
            if (n == 1) {
                obFreeTextures(rcprops[i]->ob->id);
            }
            propDelete(rcprops[i]);
            rcprops[i] = 0;
        }
    }
    obResetTextures();
}
__asm__(".include \"asm/fn/chrplayer_pageTick.s\"");
void characterselect_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    splitpageDraw(page, &chrplayer_page);
}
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
typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[28];
    float pos[3];
#ifdef VERSION_US_1_1
    unsigned char pad3c[500];
#else
    unsigned char pad3c[516];
#endif
    int player;
} FrontStage;

typedef struct {
    unsigned char pad0[152];
    float pos[3];
    unsigned char pada4[12];
    float forward[3];
} FrontStageCamera;

extern FrontStage *stage[4];
extern FrontStageCamera *currentplayer;
FrontStage *propNew(int type, float x, float y, float z, float angle);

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
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/lit4.0044_006c.s\"");
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/lit4.0044_0064.s\"");
#endif
__asm__(".include \"asm/fn/fxSelectCharReset.s\"");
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
void actingsoundStop(int idx) {
    if (actingsound[idx] >= 0) {
        soundDelayStop(actingsound[idx]);
        actingsound[idx] = -1;
    }
}
extern int fxCurChr[4], fxNewChr[4], fxStageDirection[4], fxStageSkip[4];
extern float fxStageAlt[4];
void selectChar(int player, int chr);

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
__asm__(".include \"asm/fn/fxSelectCharTick.s\"");
extern void *fxchrprops[] __asm__("chrprops");
extern int gamestate;
void drawChar(void *c);
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
#ifdef VERSION_US_1_1
#define FXSEL_BLEND_ADD 2
#define FXSEL_BLEND_NORMAL 1
#else
#define FXSEL_BLEND_ADD 1
#define FXSEL_BLEND_NORMAL 0
#endif
void fxSelectCharGfx(void) {
    int n;
    drawChar(fxchrprops[front->unk0]);
    n = front->unk0;
    if (fxCameraFlash[n] && gamestate != 5 && gamestate != 6) {
        float f = ((float *)fxCameraFlashScalar)[n] + ((float *)fxCameraFlashScalar)[n];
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
void fxSelectCharFlashInit(int idx) {
    fxCameraFlash[idx] = 1;
    fxCameraFlashScalar[idx] = 0;
    soundStart(146, 0);
}
__asm__(".include \"asm/fn/gameoptionsMake.s\"");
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
void arcadeoptions_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
#ifdef VERSION_EU
    drawBotSet(364, 240);
#else
    drawBotSet(364, 206);
#endif
}
__asm__(".include \"asm/fn/arcadeoptions_pageTick.s\"");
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
__asm__(".include \"asm/fn/cheats_pageDraw.s\"");
__asm__(".include \"asm/fn/cheats_pageTick.s\"");
__asm__(".include \"asm/fn/arcade_mmload_pageDraw.s\"");
__asm__(".include \"asm/fn/arcade_mmload_pageTick.s\"");
void tileset_onchange(u16 *val) {
    if (mmtempbuffer[0] == 0x1324626) {
        ((u16 *)mmfileGetInfo(mmtempbuffer))[4] = *val;
    }
}
__asm__(".include \"asm/fn/arcade_pageDraw.s\"");
__asm__(".include \"asm/fn/arcade_pageTick.s\"");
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
__asm__(".include \"asm/fn/storychrsel_pageTick.s\"");
void storychr_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    splitpageDraw(page, &storychrsel_page);
}
extern PageDef40 storychrsel_page;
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
__asm__(".include \"asm/fn/story_pageDraw.s\"");
extern const WeaponSetUnlock storyDiffUnlock;
extern signed char pcarray[];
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
    mpg.flags &= ~0x30;
    if (levelAvailSTORY(storydata[prev].unk2, frontmpg_numplayers >= 2)) {
        mpg.flags |= 0x10;
    }
    if (levelAvailSTORY(storydata[next].unk2, frontmpg_numplayers >= 2)) {
        mpg.flags |= 0x20;
    }
    if (page->cur != 0) {
        if (front->flags & 0x10) {
            if (mpg.flags & 0x10) {
                mpg.story_lvl = prev;
                soundStart(140, 0);
            } else {
                soundStart(142, 0);
            }
        } else if (front->flags & 0x20) {
            if (mpg.flags & 0x20) {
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
                gameparms[19] = page->cur - 2;
            }
        }
    }
    menutick(page, &story_menu);
    page->numboxes = std_menumake(page->boxes, &story_menu);
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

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
extern MenuDef chrselect_ready_go;
extern MenuDef chrselect_main_menu;
void fxSelectCharTick(int a);
void animTick(PageInfo *page);
void joyClearButs(int player, int mask);
void frontmpgStartGame(void);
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
__asm__(".include \"asm/fn/challenge_pageDraw.s\"");
#ifdef VERSION_EU
static void challenge_pageTick(PageInfo *page) __asm__("challenge_pageTick__0023cb48");
#elif defined(VERSION_US_1_1)
static void challenge_pageTick(PageInfo *page) __asm__("challenge_pageTick__0023ae48");
#else
static void challenge_pageTick(PageInfo *page) __asm__("challenge_pageTick__0023c808");
#endif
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
    mpg.flags |= 0x30;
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

__asm__(".include \"asm/fn/statistics_pageDraw.s\"");
__asm__(".include \"asm/fn/statistics_pageDrawInfo.s\"");
__asm__(".include \"asm/fn/statistics_pageTick.s\"");
void gametype_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
}
__asm__(".include \"asm/fn/gametype_pageTick.s\"");
__asm__(".include \"asm/fn/makesignonmenu.s\"");
__asm__(".include \"asm/fn/signonplr_pageDraw.s\"");
__asm__(".include \"asm/fn/signonplr_pageTick.s\"");
void signon_pageDrawBefore(PageInfo *page) {
    pagebackgroundGfx(page);
    if (!(mpg.unk4 & 0x200)) {
        splitpageDraw(page, &signonplr_page);
    }
}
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
__asm__(".include \"asm/fn/soZoomGfx.s\"");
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
__asm__(".include \"asm/fn/signon_pageTick.s\"");
void nplayers_pageGfx(PageInfo *page) {
    pagebackgroundGfx(page);
}
__asm__(".include \"asm/fn/nplayers_pageTick.s\"");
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
void statsupdate_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (splitmsgs[so_player].unk0 != 0) {
        splitMessageDraw(so_player);
    }
}
__asm__(".include \"asm/fn/statsupdate_pageTick.s\"");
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
void frontmpgStoreGoodies(void) {
    goodies_cheats = unlockedcheats;
    goodies_levels = goodiesGetLevels();
    goodies_botsets = goodiesGetBotSets();
    goodies_misc = goodiesGetMisc();
    goodiesGetAvailableChrs(goodies_availablechrs);
    goodiesGetPlayableChrs(goodies_playablechrs);
}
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
    if (avail[0] != ((unsigned int *)goodies_availablechrs)[0] ||
        avail[1] != ((unsigned int *)goodies_availablechrs)[1] ||
        avail[2] != ((unsigned int *)goodies_availablechrs)[2]) {
        return 1;
    }
    goodiesGetPlayableChrs((u8 *)playable);
    if (playable[0] != ((unsigned int *)goodies_playablechrs)[0] ||
        playable[1] != ((unsigned int *)goodies_playablechrs)[1] ||
        playable[2] != ((unsigned int *)goodies_playablechrs)[2]) {
        return 1;
    }
    return 0;
}
__asm__(".include \"asm/fn/getNextGoodieString.s\"");
void goodieMessage(char *msg) {
    if (msg == 0) {
        goodiemsgtimer = 0;
    } else {
        soundStart(145, 0);
        goodiemsg = msg;
        goodiemsgtimer = 1;
    }
}
__asm__(".include \"asm/fn/goodieMessageGfx.s\"");
void goodieMessageGfx(int frame, u32 color);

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
void frontmpgSetGoodiesPage(void) {
    splitMessageClear(0);
    mpg.unk4 &= ~3;
    frontPageSet(0, &goodies_page);
    goodieMessage(getNextGoodieString());
}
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
__asm__(".include \"asm/fn/frontmpgMake.s\"");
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
__asm__(".include \"asm/fn/frontmpgReset.s\"");
void frontmpgEnd(void) {
    resetchrprops();
}

void frontmpgSetFlags(int flags) {
    mpg.unk4 |= flags;
}
void settingsToMenus(void) {
    int *p = settingsGet();
    gvSetValue(&gv_dispx, *p);
}

void menusToSettings(void) {
    *settingsGet() = gv_dispx.step;
}
__asm__(".include \"asm/fn/frontmpgStartGame.s\"");
typedef struct {
    int pad[3];
    int mode;
} FrontAnimState;

typedef struct {
    unsigned char pad0[88];
    FrontAnimState *state;
    unsigned char pad5c[48];
    int mode;
} FrontAnimOb;

typedef struct {
    unsigned char pad0[32];
    FrontAnimOb *ob;
} FrontAnimProp;

extern FrontAnimProp *chrprops[4], *stageprop[4];
void calPropMatrices(FrontAnimOb *ob, float frame);

void animStopImmediately(void) {
    int count = frontmpg_numplayers;
    int player = 0;
    for (; player < count; player++) {
        FrontAnimOb *ob = chrprops[player]->ob;
        FrontAnimProp *stage = stageprop[player];
        ob->mode = 0;
        if (stage) {
            FrontAnimOb *stageOb = stage->ob;
            int mode = ob->state->mode;
            float frame = 1.0919894f;
            stageOb->mode = 0;
            if (!mode) {
                frame = 1.05f;
            }
            calPropMatrices(stageOb, frame);
            count = frontmpg_numplayers;
        }
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front_mpg.c.0/lit4.0074_00d0.s\"");
#else
__asm__(".include \"asm/data/front/front_mpg.c.0/lit4.006c_00c8.s\"");
#endif
__asm__(".include \"asm/fn/animTick.s\"");
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.nop\n\t.popsection\n");
