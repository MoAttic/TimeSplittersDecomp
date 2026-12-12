/* TimeSplitters (USA) v2.00, mapmaker/mm_dialogs.c. */

typedef struct {
    int pad0;
    int pages;
    int pad8;
    int joyflags;
    int pad10;
    int numpages;
    int pad18[2];
    int mouse_x;
    int mouse_y;
} DialogFrontState;

typedef struct {
    int type;
    int x;
    int y;
} CursorPos;

typedef struct {
    int w, h, d;
    unsigned char *rows[4];
    int numdoors;
    unsigned char doors[80];
    void *rot;
} Tile;

extern Tile *tiles[];
extern int w_w;
extern int w_h;
extern CursorPos cursorstack[10];

extern unsigned int editflags;
extern DialogFrontState *front;
extern int zoomtilewcx;
extern int zoomtilewcy;
extern int zoomtileww;
extern int zoomtilewh;
extern unsigned int zoomdestframes;
extern int firsttile;
extern int curlightcol;
extern int cursorstackpos;
extern unsigned char lighttype;
extern unsigned char lightphase;
typedef struct {
    int c[16];
} MmPalette;

extern MmPalette lightpalette;
extern int custompalette[];
extern int zoomtiledest[];

void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, int c2);
void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int col);
void mmSetLightFromRGB(int col);
void mmPopCursorPos(void);

__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/data.s\"");
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".globl zoomtileObFmt\n"
    ".set zoomtileObFmt, . + 0x48\n"
    ".globl zoomtilePadFmt\n"
    ".set zoomtilePadFmt, . + 0x68\n"
    ".popsection"
);
/* The jump table at 0x90 is the one mm_setpadicon's switch emits; the compiler places it there. */
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/rodata.0000_0090.s\"");
/* The last two words, 570.0f and 0.3f, are the constants mapmakermain_pageDrawAfter and mmStartMainDialog load; the compiler emits them there. */
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/lit4.0000_0044.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sdata.s\"");
#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sbss.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/bss.s\"");

void mmDialogsSetCurLightCol(int col) {
    custompalette[curlightcol & 0xf] = col;
}

int mmDialogsGetCurLightColRGB(void) {
    return custompalette[curlightcol & 0xf];
}

typedef struct { int flags; int col; int bgcol; } NtInfo;
typedef struct { unsigned short x, y, w, h; int unk8, unkc; char *text; NtInfo *info; } NtBox;
typedef struct { int unk0[3]; int h; } NtFont;
typedef struct { int x0, x1, xc, w, hw, y0; } NtWindow;
extern NtWindow window;
extern NtFont *curfont;
extern unsigned char fontflags;
extern int menuitem_bigfont, menuitem_normalfont;
int textSelect(int f);
int textWidth(char *s);
void textOutline(int x, int y, char *s, int col, int col2);
int dlSetDitherMatrix(int m);
void draw_neattext(NtBox *b) {
    NtInfo *info = b->info;
    int old = textSelect((info->flags & 2) ? menuitem_bigfont : menuitem_normalfont);
    int c = info->bgcol;
    int x = window.x0 + b->x;
    int y = window.y0 + b->y;
    char *text = b->text;
    int col, dith;
    if (c) {
        dlFillRectangle(x, y, x + b->w, y + b->h, c);
    }
    if (text) {
        if (info->flags & 1) {
            x = x + b->w / 2 - textWidth(b->text) / 2;
        }
        y += (b->h - ((fontflags & 1) ? curfont->h >> 1 : curfont->h)) / 2;
        col = (info->flags & 4) ? 0x40787880 : info->col;
        c = (info->flags & 4) ? 0x5080 : 64;
        dith = dlSetDitherMatrix(2);
        textOutline(x, y, text, col, c);
        dlSetDitherMatrix(dith);
        textSelect(old);
    }
}
void exitDialogs(void) {
    front->joyflags = 0;
    front->numpages = 0;
    editflags &= ~0x80;
    front->joyflags = 3;
    mmPopCursorPos();
}
void mmResetCursorPos(void) {
    int i;
    front->mouse_x = (w_w << 16) >> 1;
    front->mouse_y = (w_h << 16) >> 1;
    for (i = 0; i < 10; i++) {
        cursorstack[i].x = front->mouse_x;
        cursorstack[i].type = 16;
        cursorstack[i].y = front->mouse_y;
    }
}
__asm__(".include \"asm/fn/mmPushCursorPos.s\"");
__asm__(".include \"asm/fn/mmPopCursorPos.s\"");
__asm__(".include \"asm/fn/mmDrawCursor.s\"");

extern char tilefilenames[][64];
extern char tilepadfilenames[][64];
extern char padinfo[];
extern char zoomtileObFmt[];
extern char zoomtilePadFmt[];
void *memset(void *p, int c, unsigned int n);
int sprintf(char *s, const char *fmt, ...);
void preloadAddOb(char *name, int flag);
void preloadAddFile(char *name, int flag);
void propAddPreLoad(int n);
void zoomtilePreload(void) {
    int i;
    memset(padinfo, 0, 1536);
    for (i = 0; i < 21; i++) {
        sprintf(tilefilenames[i], zoomtileObFmt, i + 1, i + 1);
        preloadAddOb(tilefilenames[i], 0);
        sprintf(tilepadfilenames[i], zoomtilePadFmt, 1, i + 1);
        preloadAddFile(tilepadfilenames[i], 0);
    }
    for (i = 0; i < 12; i++) {
        propAddPreLoad(i + 234);
    }
}

typedef struct { int unk0; void *ob; int unk8; char *name; int pad[3]; } ZtPropDef;
typedef struct { int unk0[4]; void *data; } ZtPreload;
extern ZtPropDef proptable[];
extern void *iconobs[];
extern void *tileprops[];
extern void *tilepaddata[];
extern void *circleprop;
void *obLoad(char *name);
void propSetOb(int n, void *ob);
void *propNew(int n, float x, float y, float z, float r);
ZtPreload *preloadGetFile(char *name);
void zoomtileReset(void) {
    int i;
    for (i = 0; i < 21; i++) {
        propSetOb(i + 498, obLoad(tilefilenames[i]));
        tileprops[i] = propNew(i + 498, 0.0f, 0.0f, 0.0f, 0.0f);
        tilepaddata[i] = preloadGetFile(tilepadfilenames[i])->data;
    }
    for (i = 0; i < 12; i++) {
        if (!proptable[i + 234].ob) {
            proptable[i + 234].ob = obLoad(proptable[i + 234].name);
        }
        iconobs[i] = proptable[i + 234].ob;
    }
    circleprop = propNew(234, 0.0f, 0.0f, 0.0f, 0.0f);
}
__asm__(".include \"asm/fn/mm_makepadinfo.s\"");

typedef struct { unsigned short unk0; unsigned short type; } SpiItem;
SpiItem *objFindItem(void *obj, int unk00, int type);
extern void *zoomtileobj_v __asm__("zoomtileobj");
void mm_setpadicon(int **z) {
    int icon = 1;
    SpiItem *it = objFindItem(zoomtileobj_v, *z[0], -1);
    if (it) {
        switch (it->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            icon = 4;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            icon = it->type + 3;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            icon = 2;
            break;
        case 14:
        case 15:
            icon = 3;
            break;
        case 16:
        case 17:
            icon = 5;
            break;
        case 18:
            icon = 6;
            break;
        case 19:
            icon = 7;
            break;
        }
    }
    **(void ***)((char *)z[1] + 32) = iconobs[icon];
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/rodata.00e0_0198.s\"");
#else
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/rodata.00e0_0138.s\"");
#endif

void zoomtileWindow(int x, int y, int w) {
    zoomtilewcx = x;
    zoomtilewcy = y;
    zoomtileww = w;
#ifdef VERSION_EU
    zoomtilewh = (w * 256) / 640;
#else
    zoomtilewh = (w * 224) / 640;
#endif
    zoomdestframes = 0;
}

void zoomtileWindowDest(int x, int y, int w, int frames) {
    zoomdestframes = frames;
    zoomtiledest[0] = x;
    zoomtiledest[1] = y;
    zoomtiledest[2] = w;
}
void zoomtileWindowTick(void) {
    int n = zoomdestframes;
    if (n > 0) {
        zoomtilewcx += (zoomtiledest[0] - zoomtilewcx) / n;
        zoomtilewcy += (zoomtiledest[1] - zoomtilewcy) / n;
        zoomtileww += (zoomtiledest[2] - zoomtileww) / n;
#ifdef VERSION_EU
        zoomtilewh = (zoomtileww * 256) / 640;
#else
        zoomtilewh = (zoomtileww * 224) / 640;
#endif
        zoomdestframes = n - 1;
    }
}

int zoomtileZoomed(void) {
    return zoomdestframes < 1;
}

float zoomtileSizeToDist(int type) {
    float d;
    if (tiles[type]->w < 2 && tiles[type]->h < 2) {
        return 10.0f;
    }
    if (tiles[type]->w < 3 && tiles[type]->h < 3) {
        return 15.0f;
    }
    d = 50.0f;
    if (tiles[type]->w < 4 && tiles[type]->h < 4) {
        d = 19.0f;
    }
    return d;
}
__asm__(".include \"asm/fn/zoomtileTick.s\"");
__asm__(".include \"asm/fn/findHighlightPad.s\"");
__asm__(".include \"asm/fn/zoomtileGfx.s\"");
__asm__(".include \"asm/fn/rotateMiniTile.s\"");
__asm__(".include \"asm/fn/draw_colourwheel.s\"");
__asm__(".include \"asm/fn/draw_colourslide.s\"");
__asm__(".include \"asm/fn/makecolourdialog.s\"");

void mapmakercolour_pageDraw(void) {
#ifdef VERSION_EU
    zoomboxDraw(54, 66, 313, 219, 10368, 0x7f7f7f7f);
#else
    zoomboxDraw(54, 50, 313, 171, 10368, 0x7f7f7f7f);
#endif
}

__asm__(".include \"asm/fn/mapmakercolour_pageTick.s\"");
__asm__(".include \"asm/fn/draw_selectbrick.s\"");
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned short id;
} ColourBox;

void draw_colourbox(ColourBox *b) {
    if (curlightcol == b->id - 64) {
        dlFillRectangle(b->x - 2, b->y - 1, b->x + b->w + 2, b->y + b->h + 1, 0x7f7f7f80);
    }
    dlFillRectangle(b->x, b->y, b->x + b->w, b->y + b->h, custompalette[b->id - 64]);
}
__asm__(".include \"asm/fn/makedialog.s\"");
__asm__(".include \"asm/fn/mapmakermain_pageDraw.s\"");

extern int editmode;
int dlSetZB(int zb);
void zoomtileGfx(void);
void guiDrawImage(int img, float x, float y, int col);
void mapmakermain_pageDrawAfter(void *page) {
#ifdef VERSION_EU
    guiDrawImage(20, 50.0f, 47.0f, 0x800080);
    guiDrawImage(21, 570.0f, 47.0f, 0x800080);
#else
    guiDrawImage(20, 50.0f, 31.0f, 0x800080);
    guiDrawImage(21, 570.0f, 31.0f, 0x800080);
#endif
    if (editmode == 0) {
        dlSetZB(0);
        zoomtileGfx();
    }
    if (((int)page - front->pages) >> 4 != front->numpages - 1) {
#ifdef VERSION_EU
        dlFillRectangle(50, 43, 589, 212, 0x2840);
#else
        dlFillRectangle(50, 27, 589, 196, 0x2840);
#endif
    }
}

void cycleTilePage(void) {
    if (firsttile < 16) {
        firsttile = 16;
    } else if (firsttile == 16) {
        firsttile = 0;
    }
}

__asm__(".include \"asm/fn/mapmakermain_pageTick.s\"");
extern char mapmakermain_page[];
extern float tilerotyinc;
extern float lastrotydir;
extern int zoomtilenum;
extern float zoomtiletilt;
extern float zoomtileroty;
void frontPageSet(int idx, void *pd);
void mmPushCursorPos(void);
void mmStartMainDialog(void) {
    editflags |= 0x80;
    frontPageSet(0, mapmakermain_page);
    front->joyflags |= 3;
    cursorstackpos = 0;
    mmPushCursorPos();
    tilerotyinc = 0.3f;
    lastrotydir = 1.0f;
    zoomtilenum = -1;
    zoomtiletilt = 25.0f;
    zoomtileroty = 0.0f;
}
__asm__(".include \"asm/fn/zoomtile_pageDraw.s\"");
__asm__(".include \"asm/fn/zoomtile_pageTick.s\"");

typedef struct { int type; int pad4[5]; int rot; int pad1c[2]; Tile *tile; } ZtObj;
extern Tile tileset1[];
extern char zoomtile_page[];
extern ZtObj *zoomtileobj;
extern float tilerotang[];
extern float zoomtiledist;
extern int zoomtileflags;
void zoomtileWindow(int x, int y, int w);
float zoomtileSizeToDist(int n);
void zoomtileWindowDest(int x, int y, int w, int frames);
void mm_makepadinfo(int n);
#ifdef VERSION_EU
#define ZT_MOUSE_Y 0x800000
#define ZT_WIN_Y 218
#define ZT_DEST_Y 132
#define ZT_FRAMES 12
#else
#define ZT_MOUSE_Y 0x700000
#define ZT_WIN_Y 190
#define ZT_DEST_Y 115
#define ZT_FRAMES 15
#endif
void mmStartZoomTileView(ZtObj *o) {
    float rot;
    zoomtileobj = o;
    zoomtilenum = o->tile - tileset1;
    frontPageSet(0, zoomtile_page);
    front->joyflags = (front->joyflags & ~1) | 2;
    cursorstackpos = 5;
    mmPushCursorPos();
    front->mouse_x = 0x1400000;
    front->mouse_y = ZT_MOUSE_Y;
    rot = 0.0f - tilerotang[o->rot];
    if (rot < 0.0f) {
        rot += 360.0f;
    }
    zoomtileWindow(544, ZT_WIN_Y, 172);
    zoomtiledist = zoomtileSizeToDist(zoomtilenum);
    zoomtileroty = rot;
    zoomtiletilt = 45.0f;
    zoomtileflags = 3;
    zoomtileWindowDest(330, ZT_DEST_Y, 600, ZT_FRAMES);
    mm_makepadinfo(zoomtilenum);
    editflags &= ~0x2000;
}
void mmDialogsMake(void) {
    *(MmPalette *)custompalette = lightpalette;
}
void mmDialogsReset(void) {
    curlightcol = 4;
    firsttile = 0;
    lighttype = 0;
    lightphase = 0;
    mmSetLightFromRGB(custompalette[4]);
    cursorstackpos = 0;
}
