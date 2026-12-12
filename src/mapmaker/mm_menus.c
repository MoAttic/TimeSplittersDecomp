/* TimeSplitters (USA) v2.00, mapmaker/mm_menus.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[20];
    int x, y, w, h, closing;
} ZoomBox;

int joyNewBut(int player);
void mmBackupMap(void);
void *memset(void *s, int c, unsigned int n);
void gameDeferedReset(void *parms);
void stringeditDraw(int a0, void *page, int a2);

typedef struct {
    u16 x, y, w, h;
} FrontBox;

typedef struct {
    u16 text;
    u16 unk2;
    u16 flags;
    u16 pad6;
    u16 id;
    u16 itemflags;
    void *data;
    u16 dir[4];
    u32 unk18;
    u32 unk1c;
} MenuItem;

typedef struct {
    u16 w;
    u16 h;
    u16 id;
    u16 flags;
    u32 unk8;
    u8 cur[4];
} MenuBox;

typedef struct {
    int step;
    int min;
    int max;
    u32 flags;
} GvVal;

typedef struct {
    u16 *pageptr;
    u16 cur;
    u16 unk6;
    int unk8;
    int unkc;
} PageInfo;

typedef struct {
    int curpage_idx;
    PageInfo *pages;
    int unk8;
    u32 flags;
    int joyhold;
    int numpages;
    int pad18[4];
    void (*cursor_fn)(void);
} FrontState;

typedef struct {
    int x;
    int pad4[4];
    int y_or_pad;
} WindowInfo;

#define window_w (*(int *)((u8 *)&window + 20))

extern ZoomBox zoomboxes[];
#ifdef VERSION_EU
extern char msgbox_msg[] __asm__("msgbox_msg__01fc0480");
extern int msgbox_state;
extern int msgbox_colour __asm__("msgbox_colour__003ca234");
extern int (*msgbox_func)(void) __asm__("msgbox_func__003ca230");
extern int msgbox_saveflags;
#elif defined(VERSION_US_1_1)
extern char msgbox_msg[] __asm__("msgbox_msg__01fbc038");
extern int msgbox_state;
extern int msgbox_colour __asm__("msgbox_colour__003a4724");
extern int (*msgbox_func)(void) __asm__("msgbox_func__003a4720");
extern int msgbox_saveflags;
#else
extern char msgbox_msg[] __asm__("msgbox_msg__01fc3a00");
extern int msgbox_state;
extern int msgbox_colour __asm__("msgbox_colour__003b002c");
extern int (*msgbox_func)(void) __asm__("msgbox_func__003b0028");
extern int msgbox_saveflags;
#endif
typedef struct {
    u8 pad0[32];
    int unk20;
    int unk24;
} MmTextBox;

extern u32 editflags;
#ifdef VERSION_EU
extern unsigned char mfstate__003ca240;
#define mm_mfstate mfstate__003ca240
extern FrontState *front;
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003ca254");
#elif defined(VERSION_US_1_1)
extern unsigned char mfstate__003a4730;
#define mm_mfstate mfstate__003a4730
extern FrontState *front;
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003a4744");
#else
extern unsigned char mfstate__003b0038;
#define mm_mfstate mfstate__003b0038
extern FrontState *front;
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003b004c");
#endif
void mmClearMap(void);
void mmInitView(void);
void stringeditTick(int mode, void *page);
extern int menusize[];
extern int pagemargins[];
extern u8 flashalpha;
extern u8 mmmain_page[];
extern u8 settings_menu[];
extern u8 mapsettings_menu[];
int menumake(void *boxes, void *m);
extern WindowInfo window;

void zoomboxGfx(int idx);
void guiDrawFormattedText(char *s, int x, int y, int align, int col, int maxw);
int joyNewBut(int pad);
void mmClampMouse(int *rect);
int soundStart(int id, int a1);
void zoomboxTick(int idx);
FrontBox *frontGetBox(PageInfo *page, u16 id);
void frontGetPageSize(PageInfo *page, int *sz);
void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, int col);
void dlFillRectangle(int x1, int y1, int x2, int y2, int col);
void menuitemHighlight(PageInfo *page);
void guiDrawImage(int img, float x, float y, int col);
MenuItem *menuitem(void *m, u16 id);
MenuBox *isinlist(void *m, u16 id);
void gvSetValue(GvVal *gv, int val);
void mmDrawCursor(void);
void mmExitMenu(PageInfo *page);
extern GvVal gv_tune;
extern u8 disptunenums[];

void frontPageSet(int idx, void *pd);

__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".globl mmDeletingText\n"
    ".set mmDeletingText, . + 0x160\n"
    ".globl mmMapsPath\n"
    ".set mmMapsPath, . + 0x170\n"
    ".globl mmEnterDescText\n"
    ".set mmEnterDescText, . + 0xc0\n"
    ".globl mmUnnamedMap\n"
    ".set mmUnnamedMap, . + 0xd8\n"
    ".popsection\n"
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".globl mmSavingText\n"
    ".set mmSavingText, . + 0xa0\n"
    ".globl mmTestmapHelpText\n"
    ".set mmTestmapHelpText, . + 0x88\n"
    ".popsection"
);
#else
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".globl mmMapsPath\n"
    ".set mmMapsPath, . + 0x10\n"
    ".globl mmUnnamedMap\n"
    ".set mmUnnamedMap, .\n"
    ".popsection"
);
#endif
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/sdata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/sbss.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/bss.s\"");

void mmExitMenu(PageInfo *page) {
    FrontState *f = front;
    page->pageptr[4] = page->cur;
    if (--f->numpages == 0) {
        editflags &= ~8;
        f->flags |= 3;
        f->cursor_fn = mmDrawCursor;
    }
    if (editflags & 8) {
        f->flags = (int)f->flags & ~3;
    }
}
__asm__(".include \"asm/fn/drawmenuitemtext.s\"");
__asm__(".include \"asm/fn/draw_mi.s\"");

typedef struct { short x, y, w, h; unsigned short id, flags; void (*gfx)(void *); void *unk10; char *unk14; } IBx;
typedef struct { char *text; u16 ox, oy; u16 id, fl; void *data; int pad[4]; } IIt;
typedef struct { short x, y; } IPt;
extern int menuitem_bigfont;
extern int cur_language;
extern char **languages[];
int textSelect(int f);
void textSize(int *w, int *h, char *s);
void makebox(IBx *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
void draw_mi(void *);
void menuitemmake(IBx *b, IPt *p, IIt *it) {
    int x = p->x;
    int y = p->y;
    int sz[2];
    sz[0] = 0;
    sz[1] = 0;
    if (it->text) {
        int sel = (it->fl & 0x100) ? textSelect(menuitem_bigfont) : -1;
#ifdef VERSION_US_1_1
        textSize(&sz[0], &sz[1], it->text);
#else
        if ((int)it->text < 1246) {
            textSize(&sz[0], &sz[1], languages[cur_language][(int)it->text]);
        } else {
            textSize(&sz[0], &sz[1], it->text);
        }
#endif
        if (sel != -1) {
            textSelect(sel);
        }
    }
    if (it->fl & 4) {
        sz[0] = (it->fl & 0x8000) ? 252 : 332;
    }
    makebox(b, x, y, sz[0], sz[1], it->id, 0, draw_mi);
    b->unk10 = it;
#ifdef VERSION_US_1_1
    b->unk14 = it->text;
#else
    if ((int)it->text < 1246) {
        b->unk14 = languages[cur_language][(int)it->text];
    } else {
        b->unk14 = it->text;
    }
#endif
}
__asm__(".include \"asm/fn/menulistmake.s\"");
__asm__(".include \"asm/fn/menumake.s\"");
#ifdef VERSION_EU
static void menutick(PageInfo *page, void *m) __asm__("menutick__0024c6e8");
#elif defined(VERSION_US_1_1)
static void menutick(PageInfo *page, void *m) __asm__("menutick__00249d80");
#else
static void menutick(PageInfo *page, void *m) __asm__("menutick__0024c3a8");
#endif
static void menutick(PageInfo *page, void *m) {
    MenuItem *mi;
    MenuBox *box;
    int dir;
    if (!page->cur) return;
    mi = menuitem(m, page->cur);
    if (!mi) return;
    for (dir = 0; dir < 4; dir++) {
        if (front->flags & (4 << dir)) {
            if (mi->dir[dir]) {
                soundStart(140, 0);
                page->cur = mi->dir[dir];
                break;
            }
        }
    }
    box = isinlist(m, page->cur);
    if (box) {
        u8 *curs = box->cur;
        MenuItem *items = (MenuItem *)(box + 1);
        int idx = mi - items;
        int diff = idx - curs[front->curpage_idx];
        if (diff < 2) {
            int nv = idx - 2;
            curs[front->curpage_idx] = (nv >= 0) ? nv : 0;
        } else if (diff >= box->h - 2) {
            curs[front->curpage_idx] = (idx - (u8)box->h) + 3;
        }
        if (idx >= box->w - 2) {
            curs[front->curpage_idx] = (u8)box->w - (u8)box->h;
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
    if (!(mi->itemflags & 0x40) && (joyNewBut(0) & 0x40)) {
        if (mi->id == 0x8000) {
            soundStart(142, 0);
            mmExitMenu(page);
            return;
        }
        if (mi->itemflags & 1) {
            soundStart(140, 0);
            frontPageSet(front->numpages, mi->data);
            page->pageptr[4] = page->cur;
        }
        return;
    }
    if (!(joyNewBut(0) & 0x10)) {
        return;
    }
    if (!menuitem(m, 0x8000)) {
        return;
    }
    soundStart(142, 0);
    mmExitMenu(page);
}

#ifdef VERSION_EU
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0024c9b0");
#elif defined(VERSION_US_1_1)
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0024a048");
#else
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0024c670");
#endif
static void pagebackgroundGfx(PageInfo *page) {
    FrontBox *b = frontGetBox(page, page->cur);
    if (page->unkc > 0) {
        int col;
        frontGetPageSize(page, menusize);
        menusize[3] += 2;
        if (front->flags & 2) {
            int h = menusize[3];
            pagemargins[0] = menusize[1] << 16;
            pagemargins[1] = h << 16;
            pagemargins[2] = menusize[0] << 16;
            pagemargins[3] = menusize[2] << 16;
        }
        menusize[0] -= 36;
        menusize[2] += 10;
        col = ((page - front->pages) == (front->numpages - 1)) ? 0x7f7f7f7f : 0x3f3f3f7f;
        zoomboxDraw(menusize[0], menusize[1], menusize[2], menusize[3], 10368, col);
    }
    if ((page - front->pages) == (front->numpages - 1)) {
        if (b != 0) {
            int r[4];
            r[0] = menusize[0] + 2;
            r[1] = window.y_or_pad + b->y + 1;
            r[2] = menusize[2] - 2;
            r[3] = window.y_or_pad + b->y + b->h - 1;
            dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
            if (0) { *(volatile int *)r; }
        }
        menuitemHighlight(page);
        if (b != 0 && page->cur != 0x8000) {
            guiDrawImage(3, (float)(window.x + b->x - 30), (float)(window.y_or_pad + b->y + 2), flashalpha | 0x7f7f7f00);
        }
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

int mmGetTuneNum(void) {
    return disptunenums[gv_tune.step];
}

void mmSetTuneNum(int tune) {
    unsigned int i;
    for (i = 0; i < 24; i++) {
        if (disptunenums[i] == tune) {
            gvSetValue(&gv_tune, i);
        }
    }
}
#ifdef VERSION_EU
int messageGetState(void) __asm__("messageGetState__0024cc48");
#elif defined(VERSION_US_1_1)
int messageGetState(void) __asm__("messageGetState__0024a2e0");
#else
int messageGetState(void) __asm__("messageGetState__0024c908");
#endif
int messageGetState(void) { return msgbox_state; }

#ifdef VERSION_EU
void message_pageDraw(void) __asm__("message_pageDraw__0024cc50");
#elif defined(VERSION_US_1_1)
void message_pageDraw(void) __asm__("message_pageDraw__0024a2e8");
#else
void message_pageDraw(void) __asm__("message_pageDraw__0024c910");
#endif
void message_pageDraw(void) {
    zoomboxGfx(0);
    if (zoomboxes[0].closing == 0) {
        guiDrawFormattedText(msgbox_msg, zoomboxes[0].x + 16, zoomboxes[0].y + 3, 1, msgbox_colour, 80);
    }
}

#ifdef VERSION_EU
int defaultmessagetick(void) __asm__("defaultmessagetick__0024cca8");
#elif defined(VERSION_US_1_1)
int defaultmessagetick(void) __asm__("defaultmessagetick__0024a340");
#else
int defaultmessagetick(void) __asm__("defaultmessagetick__0024c968");
#endif
int defaultmessagetick(void) {
    return ((unsigned int)(joyNewBut(0) & 0x50)) > 0;
}

#ifdef VERSION_EU
void message_pageTick(void) __asm__("message_pageTick__0024ccd0");
#elif defined(VERSION_US_1_1)
void message_pageTick(void) __asm__("message_pageTick__0024a368");
#else
void message_pageTick(void) __asm__("message_pageTick__0024c990");
#endif
void message_pageTick(void) {
    int rect[4];
    int res;
    ZoomBox *zb = &zoomboxes[0];
    rect[0] = zb->y << 16;
    rect[1] = (zb->y + zb->h) << 16;
    rect[2] = zb->x << 16;
    rect[3] = (zb->x + zb->w) << 16;
    mmClampMouse(rect);
    if (msgbox_func != 0) {
        res = msgbox_func();
    } else {
        res = defaultmessagetick();
    }
    msgbox_state = res;
    if (res != 0) {
        if (res == 1) {
            soundStart(140, 0);
        } else {
            soundStart(142, 0);
        }
        front->numpages--;
        editflags &= ~0x4000;
        front->flags = msgbox_saveflags;
    } else {
        zoomboxTick(0);
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

__asm__(".include \"asm/fn/mmStartMessage.s\"");
void settings_pageTick(PageInfo *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    menutick(page, settings_menu);
    page->unkc = menumake((void *)page->unk8, settings_menu);
}
void mmenterdesc_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (mm_mfstate == 1) {
        stringeditDraw(0, page, 1);
    }
}

typedef struct { char c[12]; } MmStr12;
extern u8 mapname[];
extern char mapdesc[];
extern char tempmapdesc[];
extern char mmUnnamedMap[];
#ifdef VERSION_US_1_1
extern char mmEnterDescText[];
#endif
char *strcpy(char *d, const char *s);
void stringeditStart(int mode, char *buf, int max, int a3, int w, int x, int y);
void stringeditSet(int mode);
void mmenterdesc_pageTick(PageInfo *page) {
    switch (mm_mfstate) {
    case 0:
        strcpy(tempmapdesc, mapdesc);
        stringeditStart(0, tempmapdesc, 127, 3, 320, window.x + 160, window_w + 40);
        stringeditSet(0);
#ifdef VERSION_US_1_1
        *(char **)((u8 *)textbox + 56) = mmEnterDescText;
#else
        *(char **)((u8 *)textbox + 56) = languages[cur_language][467];
#endif
        mm_mfstate = 1;
    case 1:
        stringeditTick(0, page);
        stringeditSet(0);
        if (!textbox->unk20) {
            if (textbox->unk24) {
                front->numpages--;
            }
        } else {
            strcpy(mapdesc, tempmapdesc);
            if (mapname[0] == 0) {
                *(MmStr12 *)mapname = *(MmStr12 *)mmUnnamedMap;
            }
            front->numpages--;
        }
        break;
    }
}
void mapsettings_pageTick(PageInfo *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    if ((joyNewBut(0) & 0x40) && page->cur == 3) {
        mm_mfstate = 0;
    }
    menutick(page, mapsettings_menu);
    page->unkc = menumake((void *)page->unk8, mapsettings_menu);
}

extern u8 gamemodeenable[4];
extern int menuitem_fgcol;
extern int menuitem_bgcol;
void textOutline(int x, int y, char *s, int col, int col2);
#ifdef VERSION_US_1_1
extern char mmTestmapHelpText[];
#endif
void testmap_pageDraw(PageInfo *page) {
    u32 i;
    pagebackgroundGfx(page);
    for (i = 0; i < 4; i++) {
        FrontBox *b = frontGetBox(page, i + 7);
        guiDrawImage(gamemodeenable[i] ? 18 : 19, b->x - 20, b->y + 2, gamemodeenable[i] ? 0x800080 : 0x80000080);
    }
    if ((u32)(page->cur - 2) < 4 && !gamemodeenable[page->cur - 2]) {
        FrontBox *b = frontGetBox(page, page->cur);
#ifdef VERSION_US_1_1
        textOutline(b->x + 184, b->y, mmTestmapHelpText, menuitem_fgcol, menuitem_bgcol);
#else
        textOutline(b->x + 184, b->y, languages[cur_language][958], menuitem_fgcol, menuitem_bgcol);
#endif
    }
}
__asm__(".include \"asm/fn/testmap_pageTick.s\"");
void mapnameedit_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    stringeditDraw(0, page, 1);
}
void mapnameedit_pageTick(PageInfo *page) {
    stringeditTick(0, page);
    if (textbox->unk20 || textbox->unk24) {
        front->numpages--;
    }
}
int confirmyesno(void) {
    if (joyNewBut(0) & 0x40) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}

int CircleYesTriangleNo(void) {
    if (joyNewBut(0) & 0x20) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}

extern int *mapdir1;
extern int cur_language;
extern char **languages[];
extern char mmMapsPath[];
#ifdef VERSION_US_1_1
extern char mmDeletingText[];
extern char mmSavingText[];
#endif
int mmfileDirSize(void);
int crcCalc(void *p, int n);
void mcseqSave(int a, char *name, int b, char *path, void *dir, int size, int c);
void updateDir(int a) {
    char *p = (char *)mapdir1 + 4;
    char *name;
    mapdir1[1] = mapdir1[1] + 1;
    mapdir1[0] = crcCalc(p, mmfileDirSize() - 4);
#ifdef VERSION_US_1_1
    if (a) {
        name = mmDeletingText;
    } else {
        name = mmSavingText;
    }
#else
    if (a) {
        name = languages[cur_language][474];
    } else {
        name = languages[cur_language][473];
    }
#endif
    mcseqSave(3, name, 0, mmMapsPath, mapdir1, mmfileDirSize(), 0);
    editflags &= 0xfffdffff;
    mm_mfstate = 14;
    if (a) {
        editflags |= 0x20000;
    }
}
__asm__(".include \"asm/fn/mapfile_pageDraw.s\"");
__asm__(".include \"asm/fn/mapfile_pageTick.s\"");
void mmStartMainMenu(void) {
    frontPageSet(0, mmmain_page);
    front->flags = (int)front->flags & ~3;
    editflags |= 8;
    soundStart(140, 0);
}
void exitmapmaker(void) {
    struct {
        int pad0[16];
        int level;
        int pad44[11];
    } parms;
    mmBackupMap();
    memset(&parms, 0, sizeof(parms));
    parms.level = 102;
    gameDeferedReset(&parms);
}
int quitconfirmfunc(void) {
    if (joyNewBut(0) & 0x40) {
        editflags |= 0x8000;
        return 1;
    }
    return (joyNewBut(0) & 0x10) ? 2 : 0;
}
int clearmapconfirmfunc(void) {
    if (joyNewBut(0) & 0x40) {
        mmBackupMap();
        mmClearMap();
        mmInitView();
        curmapentry = 0;
        return 1;
    }
    return (joyNewBut(0) & 0x10) ? 2 : 0;
}
void menu_pageDrawAfter(PageInfo *page) {
    if ((page - front->pages) != front->numpages - 1) {
        dlFillRectangle(menusize[0], menusize[1], menusize[2], menusize[3], 10304);
    }
}
__asm__(".include \"asm/fn/mmmain_pageTick.s\"");
__asm__(".include \"asm/fn/rollmenumake.s\"");
__asm__(".include \"asm/fn/padact_pageDraw.s\"");
__asm__(".include \"asm/fn/padact_pageTick.s\"");
