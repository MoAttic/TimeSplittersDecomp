#include "../../include/mm_draw_layout.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_draw.c. */

typedef unsigned int u32;
typedef long long s64;

typedef struct {
    int x0, x1, xc, w, hw;
    int y0, y1, yc, h, hh;
} MmWindow;

extern MmWindow window;
#ifdef VERSION_US_1_1
extern char *editmode_desc[];
#else
extern s16 editmode_desc[];
#endif
extern u8 mapname[32];
extern u8 mapdesc[128];
extern char *button_text[5];

extern int w_x, w_y, w_w, w_h;
extern int m_x, m_y, m_x2, m_y2, m_w, m_h;
extern int scale_mtowx, scale_mtowy, scale_wtomx, scale_wtomy;
extern int panning;
extern int min_x, min_y, max_x, max_y, min_w, min_h, max_w, max_h;

extern MmDrawFront *front;
extern unsigned int editflags;
extern int editlevel;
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
#ifdef VERSION_US_1_1
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".set lightFormat, . + 24\n"
    ".popsection\n"
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".set phaseText, . + 48\n"
    ".popsection"
);
#else
__asm__(
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".set lightFormat, . + 16\n"
    ".popsection"
);
#endif
#ifdef VERSION_US_1_1
__asm__(
    ".pushsection .sdata,\"aw\",@progbits\n"
    ".globl mmMemFreeText\n"
    ".set mmMemFreeText, . + 0x28\n"
    ".popsection"
);
#endif
__asm__(
    ".pushsection .sdata,\"aw\",@progbits\n"
#ifdef VERSION_US_1_1
    ".set padOpen, . + 24\n"
    ".set padClose, . + 32\n"
#else
    ".set padOpen, .\n"
    ".set padClose, . + 8\n"
#endif
    ".popsection"
);
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/sdata.s\"");
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/sdata.p1.s\"");
#endif

/**
 * Fills a rectangle given in map coordinates by converting it to window coordinates.
 *
 * @param x1 Left edge in map units.
 * @param y1 Top edge in map units.
 * @param x2 Right edge in map units.
 * @param y2 Bottom edge in map units.
 * @param col Fill colour.
 */
void mmDrawRect(int x1, int y1, int x2, int y2, int col) {
    dlFillRectangleFloat(col, (float)w_x + (float)FMUL(x1 - m_x, scale_mtowx) * (1.0f / 65536.0f),
                         (float)w_y + (float)FMUL(y1 - m_y, scale_mtowy) * (1.0f / 65536.0f),
                         (float)w_x + (float)FMUL(x2 - m_x, scale_mtowx) * (1.0f / 65536.0f),
                         (float)w_y + (float)FMUL(y2 - m_y, scale_mtowy) * (1.0f / 65536.0f));
}

/**
 * Draws a line given in map coordinates by converting it to window coordinates.
 *
 * @param x1 Start X in map units.
 * @param y1 Start Y in map units.
 * @param x2 End X in map units.
 * @param y2 End Y in map units.
 * @param col Line colour.
 * @note The window X origin is pinned to register $11 to keep the original code.
 */
void mmDrawLine(int x1, int y1, int x2, int y2, int col) {
    register int x __asm__("$11") = w_x;
    dlDrawLine(x + (FMUL(x1 - m_x, scale_mtowx) >> 16),
               w_y + (FMUL(y1 - m_y, scale_mtowy) >> 16),
               x + (FMUL(x2 - m_x, scale_mtowx) >> 16),
               w_y + (FMUL(y2 - m_y, scale_mtowy) >> 16), col);
}

extern FbObj *mapobjects;
/**
 * Computes the bounding box of every placed object, counting the full size of tiles. Also sets the
 * minimum view size to 128.
 */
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
/**
 * Inline 16.16 fixed point divide that saturates to the int limits when the result would overflow.
 *
 * @param a Dividend.
 * @param b Divisor.
 * @return Quotient in 16.16 fixed point.
 */
static __inline__ int fdiv_inline(int a, int b) {
    int aa = (a < 0) ? -a : a;
    int bb = (b < 0) ? -b : b;
    if ((aa >> 14) >= bb) {
        return ((a ^ b) < 0) ? (int)0x80000000U : 0x7fffffff;
    }
    return (int)(((s64)a << 16) / (s64)b);
}

/**
 * Centres the view on the map bounds at the standard zoom and recomputes the map to window scale
 * factors.
 */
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

/**
 * Takes the window rectangle, then sets the view to the standard zoom centred on the origin and
 * recomputes the scale factors.
 */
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

/**
 * Moves the view by a map space offset.
 *
 * @param dx X offset in map units.
 * @param dy Y offset in map units.
 */
void mmPanWindow(int dx, int dy) {
    m_x += dx;
    m_y += dy;
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
}

typedef struct { int type, pad[2]; float xyz[3]; int other; } TilePad;
typedef struct { int unused, count, extra; TilePad pads[0]; } PadBlock;
extern PadBlock *tilepaddata[];
extern FbTile tileset1[];
extern float tilerotmtx[][4][4];
extern int itemdefs[][4];
void matrixVecMulAligned(float m[4][4], float v[4]);
void guiDrawImage(int img, int col, float x, float y);

/**
 * Draws a marker for each pad item of a tile on the 2D view. Only pads on the edited level are
 * shown, and the pad position is rotated by the tile rotation.
 *
 * @param o Tile object whose items are drawn.
 * @note The code pins several values to fixed registers to match the original.
 */
void mmDrawItems(FbObj *o) {
    int dx = 0, dz = 0;
    FbTile *t = o->tiles[0];
    PadBlock *block = tilepaddata[t - tileset1];
    float low = (editlevel - o->level) * 4.0f - 0.5f;
    int n = block->count;
    TilePad *pads = block->pads;
    Item *item;
    float v[4];
    switch (o->rot) {
    case 0: break;
    case 1: dx = t->h; break;
    case 2: dx = t->w; dz = t->h; break;
    case 3: dz = t->w; break;
    }
    dx <<= 21;
    dz <<= 21;
    for (item = o->items; item; item = item->next) {
        int i, colour;
        register int x __asm__("$3"), y __asm__("$2");
        for (i = 0; pads[i].type != item->type && i < n; i++);
        v[0] = pads[i].xyz[0];
        v[1] = pads[i].xyz[1];
        v[2] = pads[i].xyz[2];
        if (v[1] < low || low + 4.0f < v[1]) continue;
        {
            register int *defs __asm__("$6") = &itemdefs[0][2];
            colour = defs[item->id * 4];
        }
        if (o->rot) {
            register float (*mtx)[4][4] __asm__("$7") = tilerotmtx;
            matrixVecMulAligned(mtx[o->rot], v);
        }
        x = o->x + (int)(v[0] * 419430.0f) + dx;
        y = o->z + (int)(v[2] * 419430.0f) + dz;
        {
            int sx, sy;
            sx = w_x + (FMUL(x - m_x, scale_mtowx) >> 16);
            sy = w_y + (FMUL(y - m_y, scale_mtowy) >> 16);
            guiDrawImage(14, colour, window.x0 + sx - 2, window.y0 + sy - 1);
        }
    }
}

/**
 * Looks in a tile for a door that meets a given door. The doors must run the same way, sit on the
 * same cell and level, and have the same width. In drag mode the tile position follows the cursor.
 *
 * @param o Tile object to search.
 * @param src Door to match.
 * @param x Cell X to match.
 * @param z Cell Z to match.
 * @param level Level to match.
 * @return The matching door, or null.
 */
TileDoor *mmFindPlug(FbObj *o, TileDoor *src, int x, int z, int level) {
    FbTile *tile = o->tiles[o->rot];
    TileDoor *door = tile->doors;
    int count = tile->count;
    int ox, oz, ol;
    if (editflags & 16) {
        register int xscale __asm__("$4") = scale_wtomx;
        register int zscale __asm__("$7") = scale_wtomy;
        int sx = front->cursorx - w_x;
        int sz = front->cursory - w_y;
        int dx = sx << 16;
        int dz = sz << 16;
        int ax = FMUL(dx, xscale);
        int az = FMUL(dz, zscale);
        int cx = m_x + ax + 0x100000;
        int cz = m_y + az + 0x100000;
        ox = (o->x + cx) >> 21;
        oz = (o->z + cz) >> 21;
        ol = editlevel + o->level;
    } else {
        ox = o->x >> 21;
        oz = o->z >> 21;
        ol = o->level;
    }
    while (count--) {
        if (!((door->dir ^ src->dir) & 1) && ox + door->x == x && oz + door->z == z &&
            ol + door->level == level && door->width == src->width)
            return door;
        door++;
    }
    return 0;
}
extern int editmode;
extern u8 quickflash;
extern FbObj *mmcellobject;
int mmCellBits(int x, int z);

/**
 * Draws one tile on the 2D view. It fills the cells, outlines the walls of the edited level, draws
 * unmatched doors, and in item or light mode adds the pad markers or the light box.
 *
 * @param x Map X of the tile origin.
 * @param z Map Z of the tile origin.
 * @param t Tile shape to draw, already rotated.
 * @param col Colour scheme, 0 to 6.
 * @param o Owning object.
 */
void mmDrawTile(int x, int z, FbTile *t, int col, FbObj *o)
{
    const int step = 1 << 21;
    int border, fill, cells, cols, rows;
    int cx, cz;
    int index;
    u8 *p;
    TileDoor *door;

    switch (col) {
    case 1:
        border = quickflash | 0x507f5000;
        fill = quickflash | 0x1e321e00;
        break;
    case 2:
        border = flashalpha | 0x3c7f3c00;
        fill = flashalpha | 0x143c1400;
        break;
    case 3:
        border = quickflash | 0x7f3c3c00;
        fill = quickflash | 0x3c141400;
        break;
    case 4:
        border = quickflash | 0x007f7f00;
        fill = quickflash | 0x003f3f00;
        break;
    case 5:
        border = flashalpha | 0x647f7f00;
        fill = flashalpha | 0x003f3f00;
        break;
    case 6:
        border = 0x283c3c5a;
        fill = 0x003c3c3c;
        break;
    default:
        border = 0x64646464;
        fill = 0x2828285a;
        break;
    }

    cells = t->w * t->h;
    cols = t->w;
    cx = x;
    cz = z;
    p = t->rows[0];
    for (index = 0; index < cells; index++, p++, cols--, cx += step) {
        if (!cols) {
            cols = t->w;
            cx = x;
            cz += step;
        }
        if (*p)
            mmDrawRect(cx, cz, cx + step, cz + step, fill);
    }

    index = editlevel - o->level;
    if ((u32)index >= t->nlevels)
        index = t->nlevels - 1;
    cols = t->w;
    rows = t->h;
    cells = cols * rows;
    cx = x;
    cz = z;
    p = t->rows[index];
    for (index = 0; index < cells; index++, p++, cols--, cx += step) {
        int bits = *p;
        if (!cols) {
            cols = t->w;
            rows--;
            cx = x;
            cz += step;
        }
        if (!bits) continue;
        if (!(bits & 1) && (cz == z || !p[-t->w]))
            mmDrawRect(cx, cz, cx + step, cz + step / 6, border);
        if (!(bits & 2) && (cols == 1 || !p[1]))
            mmDrawRect(cx + (step - step / 6), cz, cx + step, cz + step, border);
        if (!(bits & 4) && (rows == 1 || !p[t->w]))
            mmDrawRect(cx, cz + (step - step / 6), cx + step, cz + step, border);
        if (!(bits & 8) && (cols == t->w || !p[-1]))
            mmDrawRect(cx, cz, cx + step / 6, cz + step, border);
    }

    for (index = 0; index < t->count; index++) {
        int colour, cx, cz;
        door = &t->doors[index];
        cx = x + (door->x << 21);
        cz = z + (door->z << 21);
        if (editlevel - o->level != door->level) continue;
        colour = door->width == 1 ? 0x781e1e64 : 0x00b07864;
        switch (door->dir) {
        case 1:
            if (!(mmCellBits(cx, cz - step) & 4) ||
                !mmFindPlug(mmcellobject, door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx + step / 4, cz, cx + (door->width << 21) - step / 4, cz + step / 12, colour);
            break;
        case 2:
            if (!(mmCellBits(cx, cz) & 8) ||
                !mmFindPlug(mmcellobject, door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx - step / 12, cz + step / 4, cx, cz + (door->width << 21) - step / 4, colour);
            break;
        case 3:
            if (!(mmCellBits(cx, cz) & 1) ||
                !mmFindPlug(mmcellobject, door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx + step / 4, cz - step / 12, cx + (door->width << 21) - step / 4, cz, colour);
            break;
        case 4:
            if (!(mmCellBits(cx - step, cz) & 2) ||
                !mmFindPlug(mmcellobject, door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx, cz + step / 4, cx + step / 12, cz + (door->width << 21) - step / 4, colour);
            break;
        }
    }
    if (!front->numpages) {
        if (editmode == 1 && o->items)
            mmDrawItems(o);
        else if (editmode == 2 && col != 6) {
            int cx, cz;
            cx = x + ((t->w << 21) >> 1) - step / 4;
            cz = z + ((t->h << 21) >> 1) - step / 4;
            mmDrawRect(cx, cz, cx + step / 2, cz + step / 2, 128);
            mmDrawRect(cx + step / 16, cz + step / 16,
                       cx + 7 * step / 16, cz + 7 * step / 16, o->unk1c[1]);
        }
    }
}
#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata,\"a\",@progbits\n.asciz \"Light: %s\"\n.p2align 4\n.popsection");
#else
__asm__(".pushsection .rodata,\"a\",@progbits\n.p2align 4\n.popsection");
#endif
extern u8 gv_gridintensity[];
void dlFillRectangle(int x1, int y1, int x2, int y2, int col);

/**
 * Draws the grid lines at 0x200000 intervals and shades the area beyond the allowed map limit. The
 * line brightness fades as more cells fit in view.
 */
void mmDrawGrid(void) {
    int x = m_x, y;
    int right, bottom;
    int nx, ny, col, i;
    int intensity;
    if (x & 0x1fffff) x += 0x200000 - (x & 0x1fffff);
    right = m_x + m_w;
    y = m_y;
    if (y & 0x1fffff) y += 0x200000 - (y & 0x1fffff);
    bottom = m_y + m_h;
    nx = (right - x) >> 21;
    ny = (bottom - y) >> 21;
    intensity = (((~(((nx * w_h + ny * w_w - ny * nx) << 8) / (w_w * w_h))) & 255U) >> 1) << 16;
    col = intensity | gv_gridintensity[0];
    for (i = x; i < right; i += 0x200000) {
        register int wx __asm__("$6") = w_x;
        int sx = wx + (FMUL(i - m_x, scale_mtowx) >> 16);
        dlFillRectangle(sx, w_y, sx + 1, w_y + (FMUL(m_y + m_h - m_y, scale_mtowy) >> 16), col);
    }
    for (i = y; i < bottom; i += 0x200000)
        mmDrawLine(m_x, i, m_x + m_w, i, col);
    if (m_x < -0x2800000 && m_x + m_w > -0x2800000)
        mmDrawRect(m_x, m_y, -0x2800000, m_y + m_h, 128);
    if (m_x < 0x2800000 && m_x + m_w > 0x2800000)
        mmDrawRect(0x2800000, m_y, m_x + m_w, m_y + m_h, 128);
    if (m_y < -0x2800000 && m_y + m_h > -0x2800000)
        mmDrawRect(m_x, m_y, m_x + m_w, -0x2800000, 128);
    if (m_y < 0x2800000 && m_y + m_h > 0x2800000)
        mmDrawRect(m_x, 0x2800000, m_x + m_w, m_y + m_h, 128);
}

extern int otherlevel;

extern FbObj *highlightobj;
/**
 * Draws tiles on the other level dimmed, then the edited level with highlight and flag colours.
 * The edit flag 0x800000 is set while the edited level is drawn.
 */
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
extern FbObj *usedobj;
/**
 * Draws the held object chain under the cursor, snapped to the grid. The colour shows whether the
 * placement is allowed.
 */
void mmDrawUsedObject(void) {
    int col = (editflags & 0x400004) == 4 ? 2 : 3;
    if (usedobj) {
        register int xs __asm__("$8") = scale_wtomx;
        register int wx __asm__("$6") = w_x;
        FbObj *o;
        int cx = m_x + FMUL((front->cursorx - wx) << 16, xs) + 0x100000;
        int cz = m_y + FMUL((front->cursory - w_y) << 16, scale_wtomy) + 0x100000;
        for (o = usedobj; o; o = o->next) {
            FbObj copy = *o;
            int type = o->type;
            copy.x = (o->x + cx) & ~0x1fffff;
            copy.z = (o->z + cz) & ~0x1fffff;
            copy.level = editlevel + o->level;
            if (type == 1)
                mmDrawTile(copy.x, copy.z, o->tiles[o->rot], col, &copy);
        }
    }
}
extern char padOpen[], padClose[];
extern int menuitem_fgcol;
extern u8 lighttype, lightphase;
extern float lighthue, lightsaturation, lightvolume;
int textSelect(int f);
int textWidth(char *s);
void textOutline(int x, int y, char *s, int col, int col2);
void guiDrawButton(int x, int y, int idx, int lit);
void guiDrawImage(int img, int col, float x, float y);
unsigned int hsv2col(float h, float s, float v);

/**
 * Draws the four button prompts of the pad and their text. The bottom prompt also shows the light
 * colour and phase when light editing is on.
 *
 * @param x Centre X of the pad.
 * @param y Base Y of the pad.
 */
void mmDrawPad(int x, int y) {
    int old = textSelect(1);
    guiDrawButton(x - 12, y - 20, 2, button_text[2] != 0);
    if (button_text[2])
        textOutline(x - (textWidth(button_text[2]) >> 1), y - 30, button_text[2], menuitem_fgcol, 128);
    guiDrawButton(x + 12, y - 12, 0, button_text[0] != 0);
    if (button_text[0])
        textOutline(x + 46, y - 12, button_text[0], menuitem_fgcol, 128);
    guiDrawButton(x - 36, y - 12, 3, button_text[3] != 0);
    if (button_text[3]) {
        int w = textWidth(button_text[3]) + 46;
        textOutline(x - w, y - 12, button_text[3], menuitem_fgcol, 128);
    }
    guiDrawButton(x - 12, y - 4, 1, button_text[1] != 0);
    if (button_text[1]) {
        int width = textWidth(button_text[1]);
        char *left = padOpen, *right = padClose;
        int tx;
        if (editflags & 0x100000) {
            width += textWidth(left);
            width += textWidth(right);
            width += lighttype < 2 ? 28 : 50;
        }
        tx = x - width / 2;
        textOutline(tx, y + 6, button_text[1], menuitem_fgcol, 128);
        if (editflags & 0x100000) {
            tx += textWidth(button_text[1]);
            textOutline(tx, y + 6, left, menuitem_fgcol, 128);
            tx += textWidth(left) + 4;
            dlFillRectangle(tx, y + 6, tx + 24, y + 18, 128);
            dlFillRectangle(tx + 4, y + 8, tx + 20, y + 16, hsv2col(lighthue, lightsaturation, lightvolume));
            tx += 28;
            if (lighttype >= 2) {
                guiDrawImage(lightphase + 24, 0x80808080, tx, y + 6);
                tx += 24;
            }
            textOutline(tx, y + 6, right, menuitem_fgcol, 128);
        }
    }
    textSelect(old);
}
/**
 * Draws the selection rectangle between the lasso start and the cursor.
 */
void mmDrawLasso(void) {
    u32 col = 0x7f7f0000 | flashalpha;
    int x2 = m_x + FMUL((front->cursorx - w_x) << 16, scale_wtomx);
    int y2 = m_y + FMUL((front->cursory - w_y) << 16, scale_wtomy);
    mmDrawLine(lasso_x, lasso_y, x2, lasso_y, col);
    mmDrawLine(lasso_x, lasso_y, lasso_x, y2, col);
    mmDrawLine(x2, lasso_y, x2, y2, col);
    mmDrawLine(lasso_x, y2, x2, y2, col);
}
/**
 * Draws the grid, the tiles, and then the lasso or the held object when no menu page is open. The
 * blend mode numbers differ between the US 1.1 build and the others.
 */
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
/**
 * Draws the seven level indicator boxes with the edited, other and warning levels highlighted.
 */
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

extern int mapcost, flyingobjcost;
extern int tickframenum;
extern u8 fontflags;
extern int cur_language;
extern char **languages[];
#ifdef VERSION_US_1_1
extern char mmMemFreeText[];
#endif
extern int *curfont;
void zoomboxDraw(int x1, int y1, int x2, int y2, int fill, int border);

/**
 * Draws a framed popup with a label and an optional value and icon at the right.
 *
 * @param label Text at the left.
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param col Fill colour.
 * @param value Right side text, may be null.
 * @param icon Image index drawn after the value.
 * @note An empty asm statement pins the value X to keep the original code.
 */
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon) {
    int old = textSelect(1);
    int y;
    int left;
    zoomboxDraw(x1, y1, x2, y2, col, 0x7f7f7f7f);
    left = x1 + 10;
    y = y1 + (y2 - y1 - 5 - ((fontflags & 1) ? curfont[3] >> 1 : curfont[3])) / 2 + 2;
    textOutline(left, y, label, 0x7f7f7f80, 10368);
    if (value) {
        int width;
        int x = x2 - textWidth(value);
        textOutline(x - 44, y, value, 0x7f7f7f80, 10368);
        width = textWidth(value);
        __asm__ volatile ("" : "+r"(x));
        x -= 28;
        left = x + width;
        guiDrawImage(icon, 0x80808080, left, y);
    }
    textSelect(old);
}

/**
 * Draws the map memory bar and its label. The bar turns to the warning colours and flashes when
 * the map is over budget.
 *
 * @param x Left edge of the bar.
 * @param y Top edge of the bar.
 */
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

extern int editmode;
extern char lightFormat[];
#ifdef VERSION_US_1_1
typedef struct { char *name; u8 type, pad[3]; } LightType;
extern char phaseText[];
#define PHASE_TEXT phaseText
#define MODE_TEXT editmode_desc[editmode]
#else
typedef struct { s16 name; u8 type, pad; } LightType;
#define PHASE_TEXT languages[cur_language][897]
#define MODE_TEXT languages[cur_language][editmode_desc[editmode]]
#endif
extern LightType lighttypes[];
char *vafmt(char *, ...);
int dlSetZB(int);
void zoomtileGfx(void);

/**
 * Main map maker draw. It renders the 2D view, and when no menu is open adds the level box, the
 * light info popup, the tile zoom box, the mode text, the memory bar and the pad. Returns early
 * while a message or menu flag is set. The zoom box rows differ in the EU build.
 */
void mapmakerGfx(void) {
#ifdef VERSION_EU
    enum { ZoomTop = 184, ZoomBottom = 251 };
#else
    enum { ZoomTop = 160, ZoomBottom = 219 };
#endif
    int phase;
    char *label;
    dlSetZB(2);
    mmDraw2DView();
    {
        int flags = editflags;
        if (flags & 0x4008) return;
    }
    if (front->numpages) goto end;
    mmDrawLevelBox();
    if (highlightobj) {
        phase = -1;
        label = 0;
        if (highlightobj->type == 1 && editmode == 2) {
            int i;
            for (i = 0; i < 11; i++)
                if (lighttypes[i].type == ((MmLightInfo *)highlightobj->unk1c)->type) break;
            if (i >= 2) phase = ((MmLightInfo *)highlightobj->unk1c)->phase;
#ifdef VERSION_US_1_1
            label = vafmt(lightFormat, lighttypes[i].name);
#else
            label = vafmt(lightFormat, languages[cur_language][896],
                          languages[cur_language][lighttypes[i].name]);
#endif
        }
        if (label)
            mmDrawPopup(label, w_x + 40, w_y + w_h - 28, w_x + w_w - 220, ZoomBottom,
                        10320, phase >= 0 ? PHASE_TEXT : 0, phase + 24);
        if (highlightobj && highlightobj->type == 1) {
            zoomboxDraw(458, ZoomTop, 629, ZoomBottom, 7780, 0x7f7f7f7f);
            zoomtileGfx();
        }
    }
    {
        int x = 80;
        if (!usedobj) {
            __asm__("" : : "r"(x));
            guiDrawImage(20, 0x800080, x, 10);
        }
    }
    textOutline(112, 8, MODE_TEXT, menuitem_fgcol, 128);
    {
        int x = 172;
        if (!usedobj) {
            __asm__("" : : "r"(x));
            guiDrawImage(21, 0x800080, x, 10);
        }
    }
    mmDrawMemFree(272, 10);
    if (!front->numpages) mmDrawPad(w_x + w_w - 128, 38);
end:
    return;
}

#undef MODE_TEXT
#undef PHASE_TEXT

/**
 * 16.16 fixed point multiply using the MIPS multiply with the hi and lo registers.
 *
 * @param a First factor.
 * @param b Second factor.
 * @return The product shifted right by 16.
 */
int FMul(int a, int b) {
    register unsigned lo __asm__("$6");
    int hi;
    __asm__("mult %2,%3" : "=l"(lo), "=h"(hi) : "r"(a), "r"(b));
    return (int)((((unsigned long long)(unsigned)hi << 32) | lo) >> 16);
}

/**
 * 16.16 fixed point divide that saturates to the int limits on overflow.
 *
 * @param a Dividend.
 * @param b Divisor.
 * @return Quotient in 16.16 fixed point.
 */
int FDiv(int a, int b) {
    int aa = (a < 0) ? -a : a;
    int bb = (b < 0) ? -b : b;
    if ((aa >> 14) >= bb) {
        return ((a ^ b) < 0) ? (int)0x80000000U : 0x7fffffff;
    }
    return (int)(((s64)a << 16) / (s64)b);
}
