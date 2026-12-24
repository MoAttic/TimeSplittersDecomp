#include "../../include/mm_draw_layout.h"
#include "../../include/mm_draw.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_draw.c. */
#include "../../include/bg.h"
#include "../../include/boss.h"
#include "../../include/mm_dialogs.h"
#include "../../include/mm_main.h"
#include "../../include/mm_menus.h"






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

#ifdef VERSION_US_1_1
char *editmode_desc[3] __attribute__((section(".data"))) = {"Tile", "Item", "Light"};
#else
s16 editmode_desc[3] __attribute__((section(".data"))) = {892, 893, 894};
#endif
u8 mapname[32] __attribute__((section(".data"))) = {0};
char mapdesc[128] __attribute__((section(".data"))) = {0};
char *button_text[5] __attribute__((section(".data"))) = {0};

char padOpen[] __attribute__((section(".sdata"))) = " (";
char padClose[8] __attribute__((section(".sdata"))) = ")";
#ifdef VERSION_US_1_1
char mmMemFreeText[] __attribute__((section(".sdata"))) = "FREE";
char phaseText[] __attribute__((section(".sdata"))) = "Phase:";
#else
char lightFormat[] __attribute__((section(".sdata"))) = "%s %s";
#endif

#ifdef VERSION_US_2_0
#define VIEW_SECTION __attribute__((section(".sdata.p1")))
#else
#define VIEW_SECTION __attribute__((section(".sdata")))
#endif

int w_x VIEW_SECTION = 0;
int w_y VIEW_SECTION = 0;
int w_w VIEW_SECTION = 0;
int w_h VIEW_SECTION = 0;
int m_x VIEW_SECTION = 0;
int m_y VIEW_SECTION = 0;
int m_x2 VIEW_SECTION = 0;
int m_y2 VIEW_SECTION = 0;
int m_w VIEW_SECTION = 0;
int m_h VIEW_SECTION = 0;
int scale_mtowx VIEW_SECTION = 0;
int scale_mtowy VIEW_SECTION = 0;
int scale_wtomx VIEW_SECTION = 0;
int scale_wtomy VIEW_SECTION = 0;
u8 panning VIEW_SECTION = 0;
int min_x VIEW_SECTION = 0;
int min_y VIEW_SECTION = 0;
int max_x VIEW_SECTION = 0;
int max_y VIEW_SECTION = 0;
int min_w VIEW_SECTION = 0;
int min_h VIEW_SECTION = 0;
int max_w VIEW_SECTION = 0;
int max_h VIEW_SECTION = 0;
int cursor_savepos[2] VIEW_SECTION = {0};
#ifdef VERSION_US_2_0
char mmArrow[] VIEW_SECTION = "^3";
char mmValueFormat[] VIEW_SECTION = "%d";
#endif

/**
 * Fills an area given in map coordinates so callers need not convert to the screen themselves.
 * @behavior Converts both corners through the view origin, scale and window offset and queues a
 *     float rectangle in the display list.
 * @param x1 left edge in map units (fixed point, 0x200000 per cell)
 * @param y1 top edge in map units
 * @param x2 right edge in map units
 * @param y2 bottom edge in map units
 * @param col packed RGBA fill colour
 */
void mmDrawRect(int x1, int y1, int x2, int y2, int col) {
    dlFillRectangleFloat(col, (float)w_x + (float)FMUL(x1 - m_x, scale_mtowx) * (1.0f / 65536.0f),
                         (float)w_y + (float)FMUL(y1 - m_y, scale_mtowy) * (1.0f / 65536.0f),
                         (float)w_x + (float)FMUL(x2 - m_x, scale_mtowx) * (1.0f / 65536.0f),
                         (float)w_y + (float)FMUL(y2 - m_y, scale_mtowy) * (1.0f / 65536.0f));
}

/**
 * Draws a line between two map positions.
 * @behavior Converts both ends to whole screen pixels through the view origin, scale and window
 *     offset and queues the line in the display list.
 * @param x1 start X in map units
 * @param y1 start Y in map units
 * @param x2 end X in map units
 * @param y2 end Y in map units
 * @param col packed line colour
 * @note The window X origin is pinned to register $11 to keep the original code.
 */
void mmDrawLine(int x1, int y1, int x2, int y2, int col) {
    register int x __asm__("$11") = w_x;
    dlDrawLine(x + (FMUL(x1 - m_x, scale_mtowx) >> 16),
               w_y + (FMUL(y1 - m_y, scale_mtowy) >> 16),
               x + (FMUL(x2 - m_x, scale_mtowx) >> 16),
               w_y + (FMUL(y2 - m_y, scale_mtowy) >> 16), col);
}

/**
 * Measures the area the placed objects cover so the view can be framed on them.
 * @behavior Sets min_x, max_x, min_y, max_y from every object in mapobjects, including the size of
 *     tiles, then max_w and max_h to the spans and min_w and min_h to 128.
 * @note With an empty map the minima stay at INT_MAX, the maxima at INT_MIN and the spans are
 *     meaningless.
 */
void mmFindBoundaries(void) {
    FbObj *o;
    min_x = min_y = 0x7fffffff;
    max_x = max_y = 0x80000000;
    for (o = ((FbObj *)mapobjects); o; o = o->next) {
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
 * Divides two fixed point values without letting the quotient overflow.
 * @behavior Pure; returns the saturated limit, signed by the operands, when the magnitude of a
 *     divided by 16384 reaches that of b.
 * @param a dividend, 16.16 fixed point
 * @param b divisor, 16.16 fixed point; 0 saturates
 * @return quotient in 16.16 fixed point, or the int limit
 */
static __inline__ int fdivInline(int a, int b) {
    int aa = (a < 0) ? -a : a;
    int bb = (b < 0) ? -b : b;
    if ((aa >> 14) >= bb) {
        return ((a ^ b) < 0) ? (int)0x80000000U : 0x7fffffff;
    }
    return (int)(((s64)a << 16) / (s64)b);
}

/**
 * Frames the view on the middle of the map at the standard zoom.
 * @behavior Refreshes the map bounds, sets a view 0x2000000 wide with a height taken from the
 *     window shape, centres it on the bounds and recomputes both conversion scales.
 */
void mmCenterMap(void) {
    mmFindBoundaries();
    m_w = 0x2000000;
    m_h = FMUL(m_w, fdivInline(w_h << 17, w_w << 16));
    m_x = ((min_x + max_x) / 2) - (m_w / 2);
    m_y = ((min_y + max_y) / 2) - (m_h / 2);
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
    scale_mtowx = fdivInline(w_w << 16, m_w);
    scale_mtowy = fdivInline(w_h << 16, m_h);
    scale_wtomx = fdivInline(0x10000, scale_mtowx);
    scale_wtomy = fdivInline(0x10000, scale_mtowy);
}

/**
 * Gives the map view its window and a default position on the map origin.
 * @behavior Copies the window rectangle into w_x, w_y, w_w and w_h, refreshes the map bounds, sets
 *     a view 0x2000000 wide centred on the origin and recomputes both conversion scales.
 */
void mmInitView(void) {
    w_x = ((MmWindow *)&window)->x0;
    w_w = ((MmWindow *)&window)->w;
    w_y = ((MmWindow *)&window)->y0;
    w_h = ((MmWindow *)&window)->h;
    mmFindBoundaries();
    m_w = 0x2000000;
    m_h = FMUL(m_w, fdivInline(w_h << 17, w_w << 16));
    m_x = -(m_w / 2);
    m_y = -(m_h / 2);
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
    scale_mtowx = fdivInline(w_w << 16, m_w);
    scale_mtowy = fdivInline(w_h << 16, m_h);
    scale_wtomx = fdivInline(0x10000, scale_mtowx);
    scale_wtomy = fdivInline(0x10000, scale_mtowy);
}

/**
 * Scrolls the map view.
 * @behavior Adds the offset to m_x and m_y and updates m_x2 and m_y2. It does not limit the
 *     result.
 * @param dx X offset in map units
 * @param dy Y offset in map units
 */
void mmPanWindow(int dx, int dy) {
    m_x += dx;
    m_y += dy;
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
}

void matrixVecMulAligned(float m[4][4], float v[4]);
void guiDrawImage(int img, int col, float x, float y);

/**
 * Marks on the 2D view where the items of a tile sit, so they can be seen while editing.
 * @behavior Draws image 14 in the item colour at each item's pad, rotated with the tile. Pads
 *     outside the height band of the edit level are skipped.
 * @param o tile object whose items are drawn, MUST NOT be null
 * @hazard An item whose pad slot is not in the tile pad block reads past that block.
 * @note The code pins several values to fixed registers to match the original.
 */
void mmDrawItems(FbObj *o) {
    int dx = 0, dz = 0;
    FbTile *t = o->tiles[0];
    PadBlock *block = tilepaddata[t - ((FbTile *)tileset1)];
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
        register int x, y;
        for (i = 0; pads[i].type != item->type && i < n; i++);
        v[0] = pads[i].xyz[0];
        v[1] = pads[i].xyz[1];
        v[2] = pads[i].xyz[2];
        if (v[1] < low || low + 4.0f < v[1]) continue;
        {
            register int *defs = &((int (*)[4])itemdefs)[0][2];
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
            guiDrawImage(14, colour, ((MmWindow *)&window)->x0 + sx - 2, ((MmWindow *)&window)->y0 + sy - 1);
        }
    }
}

/**
 * Finds the door of a tile that joins onto a given door, which tells whether a doorway is
 * connected.
 * @behavior Matches doors on the same axis (direction parity), cell, level and width. While
 *     editflags bit 16 is set, o is treated as held and placed at the cursor. Writes nothing.
 * @param o tile object to search, MUST NOT be null
 * @param src door to match
 * @param x map cell X of the door
 * @param z map cell Z of the door
 * @param level absolute level of the door
 * @return the matching door in the tile of o, or null
 */
TileDoor *mmFindPlug(FbObj *o, TileDoor *src, int x, int z, int level) {
    FbTile *tile = o->tiles[o->rot];
    TileDoor *door = tile->doors;
    int count = tile->count;
    int ox, oz, ol;
    if (editflags & 16) {
        register int xscale = scale_wtomx;
        register int zscale __asm__("$7") = scale_wtomy;
        int sx = ((MmDrawFront *)front)->cursorx - w_x;
        int sz = ((MmDrawFront *)front)->cursory - w_y;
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

int mmCellBits(int x, int z);

/**
 * Draws one tile on the 2D view in the colours that show its editing state.
 * @behavior Fills the occupied cells, outlines the outer walls of the edit level and marks
 *     unconnected doors. With no menu page open it also draws item markers in item mode, or the
 *     light swatch in light mode.
 * @param x map X of the tile origin
 * @param z map Z of the tile origin
 * @param t tile shape to draw, already rotated
 * @param col colour scheme: 0 normal, 1 highlighted, 2 placement allowed, 3 placement refused, 4
 *     lassoed, 5 lassoed and highlighted, 6 other level
 * @param o object the tile belongs to, supplying its level, items and light
 * @note Door checks call mmCellBits, which updates mmcellobject and editflags.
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
                !mmFindPlug(((FbObj *)mmcellobject), door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx + step / 4, cz, cx + (door->width << 21) - step / 4, cz + step / 12, colour);
            break;
        case 2:
            if (!(mmCellBits(cx, cz) & 8) ||
                !mmFindPlug(((FbObj *)mmcellobject), door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx - step / 12, cz + step / 4, cx, cz + (door->width << 21) - step / 4, colour);
            break;
        case 3:
            if (!(mmCellBits(cx, cz) & 1) ||
                !mmFindPlug(((FbObj *)mmcellobject), door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx + step / 4, cz - step / 12, cx + (door->width << 21) - step / 4, cz, colour);
            break;
        case 4:
            if (!(mmCellBits(cx - step, cz) & 2) ||
                !mmFindPlug(((FbObj *)mmcellobject), door, cx >> 21, cz >> 21, o->level + door->level))
                mmDrawRect(cx, cz + step / 4, cx + step / 12, cz + (door->width << 21) - step / 4, colour);
            break;
        }
    }
    if (!((MmDrawFront *)front)->numpages) {
        if (editmode == 1 && o->items)
            mmDrawItems(o);
        else if (editmode == 2 && col != 6) {
            int cx, cz;
            cx = x + ((t->w << 21) >> 1) - step / 4;
            cz = z + ((t->h << 21) >> 1) - step / 4;
            mmDrawRect(cx, cz, cx + step / 2, cz + step / 2, 128);
            mmDrawRect(cx + step / 16, cz + step / 16,
                       cx + 7 * step / 16, cz + 7 * step / 16, o->payload[1]);
        }
    }
}
#ifdef VERSION_US_1_1
#endif

void dlFillRectangle(int x1, int y1, int x2, int y2, int col);

/**
 * Draws the cell grid behind the tiles and dims the ground outside the buildable area.
 * @behavior Draws a line every cell (0x200000) across the view, fainter as more cells are visible,
 *     and shades everything beyond 0x2800000 from the origin on each axis.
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



/**
 * Draws the placed tiles so the edit level stands out above the reference level.
 * @behavior Draws on screen tiles that reach otherlevel dimmed, then those that reach editlevel
 *     with highlight and lasso colours. editflags bit 0x800000 is set for the second pass and
 *     cleared after it.
 */
void mmDrawRooms(void) {
    FbObj *o;
    for (o = ((FbObj *)mapobjects); o; o = o->next) {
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
    for (o = ((FbObj *)mapobjects); o; o = o->next) {
        if (o->type == 1 && (u32)(editlevel - o->level) < o->tiles[0]->nlevels) {
            FbTile *t = o->tiles[o->rot];
            int x2 = o->x + (t->w << 21);
            int z2 = o->z + (t->h << 21);
            if (o->x < m_x + m_w && o->z < m_y + m_h && x2 >= m_x && z2 >= m_y) {
                int col = 1;
                if (o != ((FbObj *)highlightobj)) {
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
/**
 * Previews the held objects under the cursor before they are placed.
 * @behavior Draws every held tile snapped to the grid, coloured by whether placement is allowed
 *     and the map is within budget. Changes no object.
 */
void mmDrawUsedObject(void) {
    int col = (editflags & 0x400004) == 4 ? 2 : 3;
    if (((FbObj *)usedobj)) {
        register int xs __asm__("$8") = scale_wtomx;
        register int wx __asm__("$6") = w_x;
        FbObj *o;
        int cx = m_x + FMUL((((MmDrawFront *)front)->cursorx - wx) << 16, xs) + 0x100000;
        int cz = m_y + FMUL((((MmDrawFront *)front)->cursory - w_y) << 16, scale_wtomy) + 0x100000;
        for (o = ((FbObj *)usedobj); o; o = o->next) {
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


int textSelect(int f);
int textWidth(char *s);
void textOutline(int x, int y, char *s, int col, int col2);
void guiDrawButton(int x, int y, int idx, int lit);
void guiDrawImage(int img, int col, float x, float y);
unsigned int hsv2col(float h, float s, float v);

/**
 * Shows what each of the four face buttons does in the current context.
 * @behavior Draws the four button icons and any non null button_text prompt. While editflags bit
 *     0x100000 is set the bottom prompt also shows the light colour swatch and, for light type 2
 *     and up, its phase icon.
 * @param x screen X of the pad centre
 * @param y screen Y of the pad centre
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
 * Outlines the area being lasso selected.
 * @behavior Draws a flashing rectangle from lasso_x, lasso_y to the map position under the cursor.
 */
void mmDrawLasso(void) {
    u32 col = 0x7f7f0000 | flashalpha;
    int x2 = m_x + FMUL((((MmDrawFront *)front)->cursorx - w_x) << 16, scale_wtomx);
    int y2 = m_y + FMUL((((MmDrawFront *)front)->cursory - w_y) << 16, scale_wtomy);
    mmDrawLine(lasso_x, lasso_y, x2, lasso_y, col);
    mmDrawLine(lasso_x, lasso_y, lasso_x, y2, col);
    mmDrawLine(x2, lasso_y, x2, y2, col);
    mmDrawLine(lasso_x, y2, x2, y2, col);
}
/**
 * Renders the top down map with whatever is being dragged over it.
 * @behavior Draws the grid and tiles, then, with no menu page open, the lasso while editflags bit
 *     0x40 is set or else the held objects. Changes the display list blend mode.
 * @note The blend mode numbers differ between the US 1.1 build and the others.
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
    if (((MmDrawFront *)front)->numpages == 0) {
        if (editflags & 0x40) {
            mmDrawLasso();
        } else {
            mmDrawUsedObject();
        }
    }
}


/**
 * Shows which of the seven levels is being edited.
 * @behavior Draws a stack of boxes for levels -3 to 3 with the edit and other levels highlighted,
 *     the overlap warning level flashing while editflags bit 0x400 is set, and an image above and
 *     below.
 */
void mmDrawLevelBox(void) {
    float x = ((MmWindow *)&window)->x0 + w_x + 32;
    int base = ((MmWindow *)&window)->y0 + w_y;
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



void zoomboxDraw(int x1, int y1, int x2, int y2, int fill, int border);

/**
 * Shows a framed one line panel about the highlighted object.
 * @behavior Draws the frame and the label; when value is given it also right aligns the value and
 *     draws the icon after it.
 * @param label text at the left
 * @param x1 left edge in screen pixels
 * @param y1 top edge
 * @param x2 right edge
 * @param y2 bottom edge
 * @param col frame fill colour
 * @param value right side text, may be null
 * @param icon image index, used only when value is given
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
 * Shows how much of the map budget is left.
 * @behavior Draws a bar for mapcost against the 5000 limit and its label. Over budget the bar
 *     changes colour and flashes; the label turns the warning colour when placed plus held cost
 *     exceeds 5000.
 * @param x left edge of the bar in screen pixels
 * @param y top edge of the bar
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



#ifdef VERSION_US_1_1


#define PHASE_TEXT phaseText
#define MODE_TEXT editmode_desc[editmode]
#else

#define PHASE_TEXT languages[cur_language][897]
#define MODE_TEXT languages[cur_language][editmode_desc[editmode]]
#endif

char *vafmt(char *, ...);
int dlSetZB(int);
void zoomtileGfx(void);

/**
 * Draws the whole map editor screen for one frame.
 * @behavior Draws the 2D view and, with no menu page open, the level box, highlight popup and
 *     zoomed tile, mode title, budget bar and button pad. Stops after the 2D view while editflags
 *     has 0x4000 or 0x8 set.
 * @note The zoomed tile box sits at different rows in the EU build.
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
    if (((MmDrawFront *)front)->numpages) goto end;
    mmDrawLevelBox();
    if (((FbObj *)highlightobj)) {
        phase = -1;
        label = 0;
        if (((FbObj *)highlightobj)->type == 1 && editmode == 2) {
            int i;
            for (i = 0; i < 11; i++)
                if (lighttypes[i].type == ((MmLightInfo *)((FbObj *)highlightobj)->payload)->type) break;
            if (i >= 2) phase = ((MmLightInfo *)((FbObj *)highlightobj)->payload)->phase;
#ifdef VERSION_US_1_1
            label = vafmt("Light: %s", lighttypes[i].name);
#else
            label = vafmt(lightFormat, languages[cur_language][896],
                          languages[cur_language][lighttypes[i].name]);
#endif
        }
        if (label)
            mmDrawPopup(label, w_x + 40, w_y + w_h - 28, w_x + w_w - 220, ZoomBottom,
                        10320, phase >= 0 ? PHASE_TEXT : 0, phase + 24);
        if (((FbObj *)highlightobj) && ((FbObj *)highlightobj)->type == 1) {
            zoomboxDraw(458, ZoomTop, 629, ZoomBottom, 7780, 0x7f7f7f7f);
            zoomtileGfx();
        }
    }
    {
        int x = 80;
        if (!((FbObj *)usedobj)) {
            __asm__("" : : "r"(x));
            guiDrawImage(20, 0x800080, x, 10);
        }
    }
    textOutline(112, 8, MODE_TEXT, menuitem_fgcol, 128);
    {
        int x = 172;
        if (!((FbObj *)usedobj)) {
            __asm__("" : : "r"(x));
            guiDrawImage(21, 0x800080, x, 10);
        }
    }
    mmDrawMemFree(272, 10);
    if (!((MmDrawFront *)front)->numpages) mmDrawPad(w_x + w_w - 128, 38);
end:
    return;
}

#undef MODE_TEXT
#undef PHASE_TEXT

/**
 * Multiplies two 16.16 fixed point values through the 64 bit product.
 * @behavior Pure apart from using the hi and lo registers.
 * @param a first factor
 * @param b second factor
 * @return the product shifted right by 16, cut to 32 bits
 * @note Despite the name no floating point is involved.
 */
int floatMul(int a, int b) {
    register unsigned lo __asm__("$6");
    int hi;
    __asm__("mult %2,%3" : "=l"(lo), "=h"(hi) : "r"(a), "r"(b));
    return (int)((((unsigned long long)(unsigned)hi << 32) | lo) >> 16);
}

/**
 * Divides two 16.16 fixed point values without letting the quotient overflow.
 * @behavior Pure; saturates, signed by the operands, when the magnitude of a divided by 16384
 *     reaches that of b.
 * @param a dividend
 * @param b divisor; 0 saturates
 * @return quotient in 16.16 fixed point, or the int limit
 * @note Despite the name no floating point is involved.
 */
int floatDiv(int a, int b) {
    int aa = (a < 0) ? -a : a;
    int bb = (b < 0) ? -b : b;
    if ((aa >> 14) >= bb) {
        return ((a ^ b) < 0) ? (int)0x80000000U : 0x7fffffff;
    }
    return (int)(((s64)a << 16) / (s64)b);
}
