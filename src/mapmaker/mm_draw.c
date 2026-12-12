/* TimeSplitters (USA) v2.00, mapmaker/mm_draw.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef long long s64;

typedef struct {
    int x0, x1, xc, w, hw;
    int y0, y1, yc, h, hh;
} MmWindow;

extern MmWindow window;
extern u16 editmode_desc[];
extern u8 mapname[32];
extern u8 mapdesc[128];
extern u8 button_text[24];

extern int w_x, w_y, w_w, w_h;
extern int m_x, m_y, m_x2, m_y2, m_w, m_h;
extern int scale_mtowx, scale_mtowy, scale_wtomx, scale_wtomy;
extern int panning;
extern int min_x, min_y, max_x, max_y, min_w, min_h, max_w, max_h;
typedef struct {
    int unk00[5];
    int numpages;
    int unk18[2];
    s16 unk20;
    s16 cursorx;
    s16 unk24;
    s16 cursory;
} MmDrawFront;

extern MmDrawFront *front;
extern unsigned int editflags;
extern int cursor_savepos[2];
extern int lasso_x, lasso_y;
extern u8 flashalpha;

void dlDrawLine(int x1, int y1, int x2, int y2, int col);
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2);
void dlSetBlend(int blend);
void mmDrawGrid(void);
void mmDrawRooms(void);
void mmDrawLasso(void);
void mmDrawLine(int x1, int y1, int x2, int y2, int col);
void mmDrawUsedObject(void);

#define FMUL(a, b) ((int)(((s64)(a) * (b)) >> 16))
#define FDIV(a, b) (((( (a) < 0 ? -(a) : (a) ) >> 14) >= ( (b) < 0 ? -(b) : (b) )) ? (((a) ^ (b)) < 0 ? (int)0x80000000U : 0x7fffffff) : (int)(((s64)(a) << 16) / (s64)(b)))

void mmFindBoundaries(void);

__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/data.s\"");
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/lit4.s\"");
#ifdef VERSION_US_1_1
__asm__(
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".globl mmMemFreeText\n"
    ".set mmMemFreeText, . + 0x28\n"
    ".popsection"
);
#endif
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/sdata.s\"");
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/sdata.p1.s\"");
#endif


void mmDrawRect(int x1, int y1, int x2, int y2, int col) {
    dlFillRectangleFloat(col, (float)w_x + (float)FMUL(x1 - m_x, scale_mtowx) * (1.0f / 65536.0f),
                         (float)w_y + (float)FMUL(y1 - m_y, scale_mtowy) * (1.0f / 65536.0f),
                         (float)w_x + (float)FMUL(x2 - m_x, scale_mtowx) * (1.0f / 65536.0f),
                         (float)w_y + (float)FMUL(y2 - m_y, scale_mtowy) * (1.0f / 65536.0f));
}

__asm__(".include \"asm/fn/mmDrawLine.s\"");


typedef struct { int w, h, nlevels; } FbTile;
typedef struct FbObj {
    int type;
    int flags, unk8;
    int x, z;
    int level;
    int rot;
    int unk1c[2];
    FbTile *tiles[5];
    struct FbObj *next;
} FbObj;
extern FbObj *mapobjects;
void mmFindBoundaries(void) {
    FbObj *o;
    min_x = min_y = 0x7fffffff;
    max_x = max_y = 0x80000000;
    for (o = mapobjects; o; o = o->next) {
        int x = o->x;
        int x2 = x;
        int z2 = o->z;
        if (o->type == 1) {
            FbTile *t = o->tiles[o->rot];
            x2 += t->w << 21;
            z2 += t->h << 21;
        }
        if (x < min_x) min_x = x;
        if (x2 > max_x) max_x = x2;
        if (o->z < min_y) min_y = o->z;
        if (z2 > max_y) max_y = z2;
    }
    max_w = max_x - min_x;
    max_h = max_y - min_y;
    min_w = 128;
    min_h = 128;
}
static __inline__ int fdiv_inline(int a, int b) {
    int aa = (a < 0) ? -a : a;
    int bb = (b < 0) ? -b : b;
    if ((aa >> 14) >= bb) {
        return ((a ^ b) < 0) ? (int)0x80000000U : 0x7fffffff;
    }
    return (int)(((s64)a << 16) / (s64)b);
}

void mmCenterMap(void) {
    mmFindBoundaries();
    m_w = 0x2000000;
    m_h = FMUL(m_w, fdiv_inline(w_h << 17, w_w << 16));
    m_x = ((min_x + max_x) / 2) - (m_w / 2);
    m_y = ((min_y + max_y) / 2) - (m_h / 2);
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
    scale_mtowx = fdiv_inline(w_w << 16, m_w);
    scale_mtowy = fdiv_inline(w_h << 16, m_h);
    scale_wtomx = fdiv_inline(0x10000, scale_mtowx);
    scale_wtomy = fdiv_inline(0x10000, scale_mtowy);
}

void mmInitView(void) {
    w_x = window.x0;
    w_w = window.w;
    w_y = window.y0;
    w_h = window.h;
    mmFindBoundaries();
    m_w = 0x2000000;
    m_h = FMUL(m_w, fdiv_inline(w_h << 17, w_w << 16));
    m_x = -(m_w / 2);
    m_y = -(m_h / 2);
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
    scale_mtowx = fdiv_inline(w_w << 16, m_w);
    scale_mtowy = fdiv_inline(w_h << 16, m_h);
    scale_wtomx = fdiv_inline(0x10000, scale_mtowx);
    scale_wtomy = fdiv_inline(0x10000, scale_mtowy);
}

void mmPanWindow(int dx, int dy) {
    m_x += dx;
    m_y += dy;
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
}

__asm__(".include \"asm/fn/mmDrawItems.s\"");
__asm__(".include \"asm/fn/mmFindPlug.s\"");
__asm__(".include \"asm/fn/mmDrawTile.s\"");
__asm__(".include \"asm/fn/mmDrawGrid.s\"");

extern int otherlevel, editlevel;
extern FbObj *highlightobj;
void mmDrawTile(int x, int z, FbTile *t, int col, FbObj *o);
void mmDrawRooms(void) {
    FbObj *o;
    for (o = mapobjects; o; o = o->next) {
        if (o->type == 1 && (u32)(otherlevel - o->level) < o->tiles[0]->nlevels) {
            FbTile *t = o->tiles[o->rot];
            int x2 = o->x + (t->w << 21);
            int z2 = o->z + (t->h << 21);
            if (o->x < m_x + m_w && o->z < m_y + m_h && x2 >= m_x && z2 >= m_y) {
                mmDrawTile(o->x, o->z, t, 6, o);
            }
        }
    }
    editflags |= 0x800000;
    for (o = mapobjects; o; o = o->next) {
        if (o->type == 1 && (u32)(editlevel - o->level) < o->tiles[0]->nlevels) {
            FbTile *t = o->tiles[o->rot];
            int x2 = o->x + (t->w << 21);
            int z2 = o->z + (t->h << 21);
            if (o->x < m_x + m_w && o->z < m_y + m_h && x2 >= m_x && z2 >= m_y) {
                int col = 1;
                if (o != highlightobj) {
                    col = 0;
                }
                if (o->flags & 1) {
                    col |= 4;
                }
                mmDrawTile(o->x, o->z, t, col, o);
            }
        }
    }
    editflags &= ~0x800000;
}
__asm__(".include \"asm/fn/mmDrawUsedObject.s\"");
__asm__(".include \"asm/fn/mmDrawPad.s\"");
void mmDrawLasso(void) {
    u32 col = 0x7f7f0000 | flashalpha;
    int x2 = m_x + FMUL((front->cursorx - w_x) << 16, scale_wtomx);
    int y2 = m_y + FMUL((front->cursory - w_y) << 16, scale_wtomy);
    mmDrawLine(lasso_x, lasso_y, x2, lasso_y, col);
    mmDrawLine(lasso_x, lasso_y, lasso_x, y2, col);
    mmDrawLine(x2, lasso_y, x2, y2, col);
    mmDrawLine(lasso_x, y2, x2, y2, col);
}
void mmDraw2DView(void) {
#ifdef VERSION_US_1_1
    dlSetBlend(1);
    mmDrawGrid();
    dlSetBlend(2);
#else
    dlSetBlend(0);
    mmDrawGrid();
    dlSetBlend(1);
#endif
    mmDrawRooms();
    if (front->numpages == 0) {
        if (editflags & 0x40) {
            mmDrawLasso();
        } else {
            mmDrawUsedObject();
        }
    }
}

extern int warnlevel;
extern u8 quickflash;
void guiDrawImage(int img, int col, float x, float y);
void mmDrawLevelBox(void) {
    float x = window.x0 + w_x + 32;
    int base = window.y0 + w_y;
    int y = base + 51;
    int i;
    for (i = 0; i < 7; i++) {
        int img = 11;
        int col;
        if ((editflags & 0x400) && i - 3 == warnlevel) {
            col = quickflash | 0x7f3f3f00;
        } else if (i - 3 == editlevel) {
            col = flashalpha | 0x3f7f3f00;
        } else {
            col = 0x3f3f50;
            if (i - 3 != otherlevel) {
                img = 10;
                col = 0x3f3f3f7f;
            }
        }
        guiDrawImage(img, col, x, y);
        y -= 5;
    }
    guiDrawImage(12, 0x7f7f7f7f, x, base + 9);
    guiDrawImage(13, 0x7f7f7f7f, x, base + 66);
}
__asm__(".include \"asm/fn/mmDrawPopup.s\"");

extern int mapcost, flyingobjcost;
extern int tickframenum;
extern u8 fontflags;
extern int cur_language;
extern char **languages[];
#ifdef VERSION_US_1_1
extern char mmMemFreeText[];
#endif
void dlFillRectangle(int x1, int y1, int x2, int y2, int col);
int textSelect(int f);
int textWidth(char *s);
void textOutline(int x, int y, char *s, int col, int col2);
void mmDrawMemFree(int x, int y) {
    int pos;
    int bg = 128;
    int fill = 0x5080;
    int used = 0x646480;
    int old;
    char *s;
    {
        int t = mapcost / 50 - 99;
        pos = x - t;
    }
    if (editflags & 0x400000) {
        fill = 0x80800080;
        used = 0x80000080;
        if (tickframenum & 0x20) {
            bg = 0x7f7f7f80;
        }
    }
    dlFillRectangle(x - 2, y, x + 101, y + 9, bg);
    if (x < pos) {
        dlFillRectangle(x, y + 1, pos - 1, y + 8, used);
    }
    if (pos < x + 100) {
        dlFillRectangle(pos, y + 1, x + 99, y + 8, fill);
    }
    old = textSelect(1);
    fontflags |= 1;
#ifdef VERSION_US_1_1
    s = mmMemFreeText;
#else
    s = languages[cur_language][895];
#endif
    textOutline(x - textWidth(s) - 8, y + 2, s, (mapcost + flyingobjcost > 5000) ? used : 0x40787880, 128);
    fontflags &= 0xfe;
    textSelect(old);
}
__asm__(".include \"asm/fn/mapmakerGfx.s\"");

__asm__(".include \"asm/fn/FMul.s\"");

int FDiv(int a, int b) {
    int aa = (a < 0) ? -a : a;
    int bb = (b < 0) ? -b : b;
    if ((aa >> 14) >= bb) {
        return ((a ^ b) < 0) ? (int)0x80000000U : 0x7fffffff;
    }
    return (int)(((s64)a << 16) / (s64)b);
}
