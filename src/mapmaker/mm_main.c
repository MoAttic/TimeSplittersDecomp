#include "../../include/mm_main_layout.h"
#include "../../include/mm_main.h"
#include "../../include/mm_main_globals.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_main.c. */
#include "../../include/boss.h"
void *mmtempbuffer __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_1_1
char mmHelp898[8] __attribute__((section(".sdata"))) = "Clear";
char mmHelp902[8] __attribute__((section(".sdata"))) = "Phase";
char mmHelp903[8] __attribute__((section(".sdata"))) = "Copy";
char mmHelp906[8] __attribute__((section(".sdata"))) = "Delete";
char mmHelp907[8] __attribute__((section(".sdata"))) = "Rotate";
char mmHelp908[8] __attribute__((section(".sdata"))) = "Place";
char mmHelp911[8] __attribute__((section(".sdata"))) = "Mark";
char mmHelp912[8] __attribute__((section(".sdata"))) = "Grab";
/* "Copy" and "Delete" are each shared by two help entries. */
#define mmHelp913 mmHelp903
#define mmHelp910 mmHelp906
#endif
int editmode = 0;
unsigned int editflags = 0;
int editlevel = 0;
int otherlevel = 0;
int warnlevel = 0;
int select_box = 0;
int mapcost = 0;
int flyingobjcost = 0;
MmObj *highlightobj = 0;
MmObj *usedobj = 0;
MmObj *mmcellobject = 0;
int lasso_x = 0;
int lasso_y = 0;
int lassocount = 0;
int savemouse_x = 0;
int savemouse_y = 0;
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
/* Nothing in this build reads the two names below. */
char mmBrickName[8] __attribute__((section(".sdata"))) = "Brick";
char mmErrorName[8] __attribute__((section(".sdata"))) = "ERROR";
#endif

int joyNewBut(int player);
void mmFreeItem(MmObj *obj, void *item);
MmObj *mmAllocObject(void);
int mmPlaceObject(MmObj *obj);
void mmFreeObject(MmObj *obj);
int mmMapCost(void);
int mmItemListCount(void *list, int type);

void mmClearObjects(void);
void *memAlloc(int size, int align);
void *memset(void *dst, int c, unsigned int n);
void mmDialogsMake(void);
void zoomtilePreload(void);
void zoomboxPreload(void);
void guiPreload(void);
void mmfilePreloadBuiltinMaps(void);
int mmSaveMapFile(void *buf, int flag);
int mmLoadMapFile(void *buf, int flag);
int mmBackupMap(void);
void mmFreeSingleObject(MmObj *obj);
int mmObjCount(int flag);
int mmItemCount(int flag);

#ifdef VERSION_US_1_1
char mmHelp899[16] __attribute__((section(".rodata"))) = "Place Items";
char mmHelp900[16] __attribute__((section(".rodata"))) = "Review Items";
char mmHelp901[16] __attribute__((section(".rodata"))) = "Reset Light";
char mmHelp904[16] __attribute__((section(".rodata"))) = "Set Light";
char mmHelp905[16] __attribute__((section(".rodata"))) = "Select Light";
char mmHelp909[16] __attribute__((section(".rodata"))) = "Delete Marked";
char mmHelp914[16] __attribute__((section(".rodata"))) = "Select Tile";
char groupWarning[88] __attribute__((section(".rodata"))) =
    "Can not place more than %d\n~%s.\nPlace tiles without the items ?\n`^2 OK   ^3 Cancel";
unsigned char pasteError[32] __attribute__((section(".rodata"))) = "No more free memory.\n`^2 Ok";
char mmGmStr916[48] __attribute__((section(".rodata"))) = "Place a 'Bag (BagTag)' to enable BAGTAG.\n`^2 OK";
char mmGmStr918[64] __attribute__((section(".rodata"))) = "Place at least 2 Bag Bases\nto enable CAPTURE THE BAG.\n`^2 OK";
char mmGmStr917[96] __attribute__((section(".rodata"))) =
    "Place at least 2 Bag Bases, plus one or more\n'Bag (KnockOut)' to enable KNOCKOUT.\n`^2 OK";
char mmUndefinedName[16] __attribute__((section(".rodata"))) = "Undefined";
/* Four group names at offsets 0, 16, 40 and 56, read by mmItemGroupName. */
char mmItemGroupStrings[80] __attribute__((section(".rodata"))) =
    "Start Items\0\0\0\0\0"
    "Pickup Gun Items\0\0\0\0\0\0\0\0"
    "Health Items\0\0\0\0"
    "Armor Items";
#endif

/**
 * Finds which tile of the edit level occupies a map position.
 * @behavior Returns the first tile in mapobjects that reaches editlevel and has a set cell at the
 *     position; occupancy is read from the lowest level of the rotated tile. Writes nothing.
 * @param x map X in fixed point, 0x200000 per cell
 * @param z map Z in fixed point
 * @return the tile object, or null
 */
MmObj *mmCheckObject(int x, int z) {
    MmObj *o;
    for (o = mapobjects; o; o = o->next) {
        MmTileDef *d;
        u32 wl, hl, dx, dz;
        if (o->kind != 1) continue;
        d = o->defs[o->dir];
        if ((u32)(editlevel - o->level) >= (u32)d->numlevels) continue;
        wl = d->w << 21;
        hl = d->h << 21;
        dx = x - o->x;
        if (dx < wl) {
            dz = z - o->z;
            if (dz < hl) {
                if (d->cells[0][((int)dz >> 21) * d->w + ((int)dx >> 21)]) break;
            }
        }
    }
    return o;
}
int floatMul(int a, int b);

/**
 * Reads the wall bits of whatever occupies a map position, counting the held tiles while the view
 * is drawn.
 * @behavior Stores the object found, or null, in mmcellobject. A placed tile clears editflags bit
 *     0x10; a held tile, searched only while bit 0x800000 is set, sets it.
 * @param x map X in fixed point, 0x200000 per cell
 * @param z map Z in fixed point
 * @return cell bits of the edit level, or 0 if nothing is there
 */
int mmCellBits(int x, int z) {
    MmObj *o = mmCheckObject(x, z);
    register MmTileDef *def __asm__("$6");
    int dx, dz, level;
    int w, h, x0, z0;
    register int col;
    register int index __asm__("$5");
    if (o) {
        int level, dx;
        def = o->defs[o->dir];
        dx = x - o->x;
        dz = z - o->z;
        level = editlevel - o->level;
        col = dz >> 21;
        index = col * def->w;
        col = dx >> 21;
        index += col;
        editflags &= ~0x10;
        mmcellobject = o;
        return def->cells[level][index];
    }
    if ((editflags & 0x800000) && usedobj) {
        int cx = m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx) + 0x100000;
        int cz = m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy) + 0x100000;
        for (o = usedobj; o; o = o->next) {
            if (o->kind != 1) continue;
            def = o->defs[o->dir];
            level = -o->level;
            if ((u32)level >= (u32)def->numlevels) continue;
            x0 = (cx + o->x) & ~0x1fffff;
            z0 = (cz + o->z) & ~0x1fffff;
            w = def->w << 21;
            h = def->h << 21;
            dx = x - x0;
            if ((u32)dx >= (u32)w) continue;
            dz = z - z0;
            if ((u32)dz < (u32)h) {
                /* The cell array starts three words into the tile definition. */
                register int offset __asm__("$4") = level * (int)sizeof(u8 *);
                register u8 **cells = (u8 **)((int)def + offset);
                col = dz >> 21;
                index = col * def->w;
                col = dx >> 21;
                index += col;
                editflags |= 0x10;
                mmcellobject = o;
                return cells[3][index];
            }
        }
    }
    mmcellobject = 0;
    return 0;
}

/**
 * Finds what the cursor is pointing at.
 * @behavior Searches mapobjects for the held object's kind, or for kinds 1 and 2 when nothing is
 *     held. Only tiles have an extent, so only tiles on the edit level with a set cell can match.
 *     Writes nothing.
 * @return the object under the cursor, or null
 */
MmObj *mmObjectUnderCursor(void) {
    register MmObj *held __asm__("$12");
    int x = m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx);
    int y = m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy);
    unsigned type = 1;
    MmObj *o;
    held = usedobj;
    if (held) type = held->kind;
    for (;;) {
        for (o = mapobjects; o; o = o->next) {
            MmTileDef *def = 0;
            int x0, y0, x1, y1;
            if (o->kind != type) continue;
            x1 = x0 = o->x;
            y1 = y0 = o->z;
            if (type == 1) {
                def = o->defs[o->dir];
                if ((u32)(editlevel - o->level) >= (u32)def->numlevels) continue;
                x1 += def->w << 21;
                y1 += def->h << 21;
            }
            if (x >= x0 && x < x1 && y >= y0 && y < y1) {
                if (type != 1 || def->cells[0][((y - y0) >> 21) * def->w + ((x - x0) >> 21)])
                    break;
            }
        }
        if (o || held) goto done;
        __asm__("" : "+r"(type));
        if (type < 2) {
            type++;
            continue;
        }
        break;
    }
done:
    return o;
}
/**
 * Decides whether the held tiles may be dropped at the cursor.
 * @behavior Fails if a held tile leaves the area within 0x2800000 of the origin or covers an
 *     occupied cell. An overlap also sets warnlevel and editflags bit 0x400. editlevel is restored
 *     before returning.
 * @return 1 if every held tile fits, otherwise 0
 */
int mmCheckPlacement(void) {
    int level = editlevel;
    int cx = m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx) + 0x100000;
    int cz = m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy) + 0x100000;
    MmObj *o;
    for (o = usedobj; o; o = o->next) {
        if (o->kind == 1) {
            int x = (cx + o->x) & ~0x1fffff;
            int z = (cz + o->z) & ~0x1fffff;
            MmTileDef *def = o->defs[o->dir];
            int i;
            if (x < -0x2800000 || x + (def->w << 21) > 0x2800000 ||
                z < -0x2800000 || z + (def->h << 21) > 0x2800000) {
                goto fail;
            }
            for (i = 0; i < def->numlevels; i++) {
                u8 *cell = def->cells[i];
                int n;
                int dx = 0, dz = 0;
                editlevel = level + o->level + i;
                n = def->w * def->h;
                while (n--) {
                    if (*cell && mmCellBits(x + (dx << 21), z + (dz << 21))) {
                        warnlevel = editlevel;
                        editflags |= 0x400;
                    fail:
                        editlevel = level;
                        return 0;
                    }
                    if (++dx == def->w) {
                        dx = 0;
                        dz++;
                    }
                    cell++;
                }
            }
        }
    }
    editlevel = level;
    return 1;
}

/**
 * Selects the tiles that the lasso rectangle touches.
 * @behavior Once the box reaches 0x40000 units on either axis, sets editflags bit 0x20, rewrites
 *     flags bit 0 of every object for tiles on the edit level with an occupied cell in the box,
 *     and sets lassocount.
 */
void mmFindLassoed(void) {
    int x1 = m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx);
    int y1 = m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy);
    int x0, y0, dx, dy;
    MmObj *o;
    if (x1 < lasso_x) {
        x0 = x1;
        x1 = lasso_x;
    } else {
        x0 = lasso_x;
    }
    dx = x1 - x0;
    if (y1 < lasso_y) {
        y0 = y1;
        y1 = lasso_y;
    } else {
        y0 = lasso_y;
    }
    dy = y1 - y0;
    if (dx > 0x3ffff || dy > 0x3ffff) {
        editflags |= 0x20;
        lassocount = 0;
        for (o = mapobjects; o; o = o->next) {
            MmTileDef *d;
            int ox, oz, w, h, wl, hl, cx0, cx1, cz0, cz1, i, j;
            o->flags &= ~1;
            if (o->kind != 1) continue;
            d = o->defs[o->dir];
            if ((u32)(editlevel - o->level) >= (u32)d->numlevels) continue;
            ox = o->x;
            if (ox >= x1) continue;
            oz = o->z;
            if (oz >= y1) continue;
            w = d->w;
            h = d->h;
            wl = w << 21;
            hl = h << 21;
            if (ox + wl < x0) continue;
            if (oz + hl < y0) continue;
            if (o->x >= x0 && ox + wl < x1 && oz >= y0 && oz + hl < y1) goto found;
            cx0 = (o->x < x0) ? (x0 - o->x) >> 21 : 0;
            cx1 = (x1 < o->x + wl) ? (x1 - o->x) >> 21 : w - 1;
            cz0 = (o->z < y0) ? (y0 - o->z) >> 21 : 0;
            cz1 = (y1 < o->z + hl) ? (y1 - o->z) >> 21 : h - 1;
            for (j = cz0; j <= cz1; j++) {
                for (i = cx0; i <= cx1; i++) {
                    if (d->cells[0][j * w + i]) goto found;
                }
            }
            continue;
        found:
            o->flags |= 1;
            lassocount++;
        }
    }
}

/**
 * Drops the lasso selection.
 * @behavior Clears flags bit 0 on every placed object and zeroes lassocount.
 */
void mmClearLassoed(void) {
    MmObj *obj = mapobjects;
    while (obj != 0) {
        obj->flags &= ~1;
        obj = obj->next;
    }
    lassocount = 0;
}

/**
 * Re-anchors the held tiles so they hang centred on the cursor.
 * @behavior Subtracts the middle of their bounding box, rounded down to a whole cell, from every
 *     held position. Does nothing unless the head of usedobj is a tile.
 */
void mmCenterFlyingObj(void) {
    MmObj *head = usedobj;
    if (head != 0 && head->kind == 1) {
        int minz = 0x7fffffff;
        int minx = 0x7fffffff;
        int maxz = 0x80000000;
        int maxx = 0x80000000;
        MmObj *obj = head;
        int cx, cz;
        while (obj != 0) {
            MmTileDef *def = obj->defs[obj->dir];
            if (obj->x < minx) {
                minx = obj->x;
            }
            if (obj->z < minz) {
                minz = obj->z;
            }
            if (obj->x + (def->w << 21) > maxx) {
                maxx = obj->x + (def->w << 21);
            }
            if (obj->z + (def->h << 21) > maxz) {
                maxz = obj->z + (def->h << 21);
            }
            obj = obj->next;
        }
        cx = ((maxx + minx) >> 1) & 0xffe00000;
        cz = ((maxz + minz) >> 1) & 0xffe00000;
        for (obj = head; obj != 0; obj = obj->next) {
            obj->x -= cx;
            obj->z -= cz;
        }
    }
}

/**
 * Removes the whole selection from the map in one undoable step.
 * @behavior Saves an undo copy, frees every placed object whose flags are not 0 and zeroes
 *     lassocount.
 */
void mmDeleteAllMarked(void) {
    MmObj *obj;
    mmBackupMap();
    obj = mapobjects;
    while (obj != 0) {
        MmObj *next = obj->next;
        if (obj->flags != 0) {
            mmFreeSingleObject(obj);
        }
        obj = next;
    }
    lassocount = 0;
}

void mmDuplicateItems(MmObj *src, MmObj *dst);

/**
 * Picks up the object under the cursor, or the whole selection if that object is lassoed, for
 * pasting elsewhere.
 * @behavior Saves an undo copy, replaces the held chain with copies positioned relative to the
 *     cursor and edit level, and on cut moves the items into the copies and frees the sources.
 *     Does nothing with nothing under the cursor.
 * @param cut nonzero to move the objects, 0 to duplicate them
 * @bug Cutting a selection saves a second undo copy after its items were moved out, so undo
 *     restores those tiles without items.
 * @hazard Running out of objects while copying a selection writes through a null pointer.
 */
void mmDoCopy(int cut) {
    MmObj *obj = mmObjectUnderCursor();
    MmObj *tail, *next;
    MmObj *copy;
    int x, z;
    if (!obj) return;
    mmBackupMap();
    if (usedobj) mmFreeObject(usedobj);
    usedobj = 0;
    if (!(obj->flags & 1)) {
        usedobj = mmAllocObject();
        if (!usedobj) return;
        *usedobj = *obj;
        usedobj->next = 0;
        usedobj->x = obj->x - (m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx));
        usedobj->z = obj->z - (m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy));
        usedobj->level = obj->level - editlevel;
        usedobj->flags &= ~1;
        if (cut) {
            usedobj->items = obj->items;
            obj->items = 0;
            mmFreeSingleObject(obj);
        } else {
            usedobj->items = 0;
            mmDuplicateItems(obj, usedobj);
        }
        return;
    }
    for (obj = mapobjects; obj && !(obj->flags & 1); obj = obj->next) {}
    if (!obj) return;
    tail = usedobj = mmAllocObject();
    *tail = *obj;
    usedobj->next = 0;
    if (cut) {
        obj->items = 0;
    } else {
        usedobj->items = 0;
        mmDuplicateItems(obj, usedobj);
    }
    do {
        next = obj->next;
        if (next) {
            while (next && !(next->flags & 1)) next = next->next;
            if (next) {
                copy = mmAllocObject();
                if (copy) {
                    *copy = *next;
                    if (cut) {
                        next->items = 0;
                    } else {
                        copy->items = 0;
                        mmDuplicateItems(next, copy);
                    }
                }
            } else copy = 0;
        } else copy = 0;
        tail->next = copy;
        tail->flags &= ~1;
        obj = next;
        tail = copy;
    } while (obj);
    x = m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx);
    z = m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy);
    for (next = usedobj; next; next = next->next) {
        next->x -= x;
        next->z -= z;
        next->level -= editlevel;
    }
    if (cut) mmDeleteAllMarked();
}
/**
 * Drops the held objects onto the map at the cursor on the edit level.
 * @behavior Saves an undo copy, places a copy of each held object one at a time, moving its items,
 *     then frees the held chain.
 * @return 1 on success, including when the object pool runs out part way, or 0 if a placement
 *     exceeds a map limit
 * @note On failure the objects already placed stay on the map and the rest of the selection is
 *     discarded.
 */
int mmDoPaste(void) {
    int x, y;
    MmObj *o;
    mmBackupMap();
    x = m_x + floatMul((((MmLassoFront *)front)->cursorx - w_x) << 16, scale_wtomx) + 0x100000;
    y = m_y + floatMul((((MmLassoFront *)front)->cursory - w_y) << 16, scale_wtomy) + 0x100000;
    for (o = usedobj; o; o = o->next) {
        int type;
        MmObj *p = mmAllocObject();
        if (!p) goto done;
        *p = *o;
        type = o->kind;
        o->items = 0;
        p->x = o->x + x;
        p->z = o->z + y;
        if (type == 1) {
            p->x &= ~0x1fffff;
            p->z &= ~0x1fffff;
        }
        p->level = o->level + editlevel;
        p->next = 0;
        if (!mmPlaceObject(p)) {
            mmFreeObject(p);
            mmFreeObject(usedobj);
            usedobj = 0;
            return 0;
        }
    }
done:
    mmFreeObject(usedobj);
    usedobj = 0;
    return 1;
}

/**
 * Gives a tile its lighting.
 * @behavior Stores the light type, phase and colour in the object record.
 * @param t tile object viewed as a light record, MUST NOT be null
 * @param r light type
 * @param g light phase
 * @param light packed light colour
 */
void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light) {
    t->type = r;
    t->light = light;
    t->phase = g;
}

/**
 * Loads an existing light colour into the colour picker.
 * @behavior Converts the three upper bytes of col (red highest) and writes lighthue in degrees 0
 *     to 360, lightsaturation and lightvolume.
 * @param col packed colour with channels of 0 to 0x7f above the low byte
 * @note Bit 7 of each channel is ignored.
 */
void mmSetLightFromRGB(u32 col) {
    float r = ((col >> 23) & 0xfe) * 0.00390625f;
    float g = ((col >> 15) & 0xfe) * 0.00390625f;
    float b = ((col >> 7) & 0xfe) * 0.00390625f;
    float max, min, delta;
    max = r < g ? g : r;
    max = max < b ? b : max;
    min = g < r ? g : r;
    min = b < min ? b : min;
    lightvolume = max;
    if (max == 0.0f) {
        lightsaturation = 0.0f;
    } else {
        lightsaturation = (max - min) / max;
    }
    if (lightsaturation == 0.0f) {
        lighthue = 0.0f;
        return;
    }
    delta = max - min;
    if (max == r) {
        lighthue = (g - b) / delta;
    } else if (max == g) {
        lighthue = (b - r) / delta + 2.0f;
    } else if (max == b) {
        lighthue = (r - g) / delta + 4.0f;
    }
    lighthue *= 60.0f;
    if (lighthue < 0.0f) {
        lighthue += 360.0f;
    }
}
/**
 * Starts an empty, unnamed map.
 * @behavior Refills the object and item pools, empties mapname, mapdesc and mapobjects and clears
 *     highlightobj and nummapobjects.
 */
void mmClearMap(void) {
    mmClearObjects();
    mapname[0] = 0;
    mapdesc[0] = 0;
    highlightobj = 0;
    nummapobjects = 0;
    mapobjects = 0;
}
void mmPanWindow(int dx, int dy);
/**
 * Keeps the view from scrolling away from the buildable area.
 * @behavior Pans so that the view centre lies within 0x2800000 of the origin on each axis.
 */
void mmClampView(void) {
    int cx = m_x + m_w / 2;
    int cy = m_y + m_h / 2;
    if (cx < -0x2800000) {
        mmPanWindow(-0x2800000 - cx, 0);
    } else if (cx > 0x2800000) {
        mmPanWindow(0x2800000 - cx, 0);
    }
    if (cy < -0x2800000) {
        mmPanWindow(0, -0x2800000 - cy);
    } else if (cy > 0x2800000) {
        mmPanWindow(0, 0x2800000 - cy);
    }
}

#ifdef VERSION_US_1_1




#define HELP_TEXT(n) mmHelp##n
#else

#define HELP_TEXT(n) ((char *)languages[cur_language][n])
#endif

/**
 * Tells the player what the buttons do right now on the map view.
 * @behavior Fills button_text and mmcursor from the edit mode, lasso, held objects and object
 *     under the cursor, and sets editflags bit 0x100000 only over an object in light mode. Prompts
 *     not chosen keep their old value.
 * @note The caller MUST clear button_text first. The texts are fixed strings in the US 1.1 build
 *     and language entries otherwise.
 */
void mmMapViewHelp(void) {
    int cursor = 16;
    MmObj *o = mmObjectUnderCursor();
    editflags &= ~0x100000;
    if (editflags & 0x20) {
        cursor = 8;
        button_text[0] = button_text[3] = button_text[2] = 0;
    } else if (editflags & 2) {
        cursor = panning + 2;
    } else if (editflags & 1) {
        cursor = 7;
    } else if (!o && lassocount) {
        button_text[2] = HELP_TEXT(898);
    } else if (editmode == 1) {
        if (o) button_text[1] = HELP_TEXT(899);
        else button_text[1] = HELP_TEXT(900);
    } else if (editmode == 2) {
        if (o) {
            HelpText *buttons = button_text;
            int kind = o->kind;
            buttons[2] = HELP_TEXT(901);
            if (kind == 1 && o->type >= 2) button_text[0] = HELP_TEXT(902);
#ifdef VERSION_US_1_1
            {
                HelpText left = HELP_TEXT(903);
                HelpText down = HELP_TEXT(904);
                unsigned int flags = editflags | 0x100000;
                button_text[3] = left;
                button_text[1] = down;
                editflags = flags;
                cursor = 15;
            }
#else
            editflags |= 0x100000;
            {
                HelpText left = HELP_TEXT(903), down = HELP_TEXT(904);
                button_text[1] = down;
                button_text[3] = left;
            }
            cursor = 15;
#endif
        } else button_text[1] = HELP_TEXT(905);
    } else if (usedobj) {
        HelpText top = HELP_TEXT(906), right = HELP_TEXT(907);
        button_text[0] = right;
        button_text[2] = top;
        if ((editflags & 0x400004) != 4) cursor = 1;
        else {
            button_text[1] = HELP_TEXT(908);
            cursor = 0;
        }
    } else {
        if (lassocount && !(editflags & 0x20) && o && (o->flags & 1))
            button_text[2] = HELP_TEXT(909);
        else if (o) button_text[2] = HELP_TEXT(910);
        if (o) {
            HelpText right = HELP_TEXT(911), down = HELP_TEXT(912), left = HELP_TEXT(913);
            button_text[0] = right;
            button_text[1] = down;
            button_text[3] = left;
            cursor = 2;
        } else button_text[1] = HELP_TEXT(914);
    }
    mmcursor = cursor;
}
/**
 * Holds the cursor inside an allowed screen area.
 * @behavior Limits front->mouse_x and front->mouse_y to the rectangle.
 * @param rect min Y, max Y, min X and max X in 16.16 screen units
 */
void mmClampMouse(int *rect) {
    if (front->mouse_x < rect[2]) {
        front->mouse_x = rect[2];
    } else if (front->mouse_x > rect[3]) {
        front->mouse_x = rect[3];
    }
    if (front->mouse_y < rect[0]) {
        front->mouse_y = rect[0];
    } else if (front->mouse_y > rect[1]) {
        front->mouse_y = rect[1];
    }
}
/**
 * Keeps the budget figures and the over budget flag current.
 * @behavior Sets mapcost and flyingobjcost and sets editflags bit 0x400000 when their sum exceeds
 *     5000, clearing it otherwise.
 */
void mmUpdateMapCost(void) {
    MmObj *obj;
    mapcost = mmMapCost();
    flyingobjcost = 0;
    if (usedobj != 0) {
        obj = usedobj;
        do {
            flyingobjcost += obj->cost;
            if (obj->kind == 1 && obj->items != 0) {
                flyingobjcost += mmItemListCount(obj->items, -1);
            }
            obj = obj->next;
        } while (obj != 0);
    }
    if (mapcost + flyingobjcost > 5000) {
        editflags |= 0x400000;
    } else {
        editflags &= ~0x400000;
    }
}
/**
 * Handles the answer to the warning that a paste would break an item group limit.
 * @behavior Button 0x40 strips the items of the held objects, restores the saved cursor position
 *     and pastes; button 0x10 frees the held objects.
 * @return 1 when confirmed, 2 when cancelled, 0 while waiting
 * @note A failure of the paste itself is not reported.
 */
int confirmPasteTileNoItems(void) {
    if (joyNewBut(0) & 0x40) {
        MmObj *obj = usedobj;
        while (obj != 0) {
            while (obj->items != 0) {
                mmFreeItem(obj, obj->items);
            }
            obj = obj->next;
        }
        front->mouse_x = savemouse_x;
        front->mouse_y = savemouse_y;
        mmDoPaste();
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        mmFreeObject(usedobj);
        usedobj = 0;
        return 2;
    }
    return 0;
}

int joyBut(int player);
float joyGetAxis(int player, int axis);
void joySetCentreZone(int player, float zone);
void mmStartMainMenu(void);
void mmStartMainDialog(void);
void mmStartZoomTileView(MmObj *);
int mmDialogsGetCurLightColRGB(void);
void mmDialogsSetCurLightCol(int);
void mmItemGroupCount(void *, int *);
char *mmItemGroupName(int);
char *vafmt(char *, ...);
void mmStartMessage(unsigned char *, int, int (*)(void));
int soundStart(int, int);
int floatDiv(int, int);
void zoomtileWindow(int, int, int);
float zoomtileSizeToDist(int);
void zoomtileTick(void);
#ifndef VERSION_US_1_1
static const char groupWarning[16] = "%s %d\n~%s.%s\n";
#endif

/**
 * Advances the map editor by one frame of player input.
 * @behavior Handles the menus, mode and level changes, lasso, placing, rotating, deleting,
 *     copying, item and light editing, scrolling, zooming, the zoomed tile preview and button
 *     help. Does nothing while editflags has 0x4000 or 0x8 set.
 */
void mapmakerTick(void) {
    int zoom = 0;
    MmMargins bounds;
    MmObj *o;
    int held = joyBut(0);
    int pressed = joyNewBut(0);
    editflags &= ~0x400;
    if (editflags & 0x4008) return;
    if (pressed & 0x900) {
        front->openPages = 0;
        front->flags = 0;
        mmStartMainMenu();
        return;
    }
    if (!front->openPages) {
        if (!usedobj) {
            if (pressed & 0x2000) editmode = (editmode + 1) % 3;
            else if (pressed & 0x8000) {
                if (--editmode < 0) editmode = 2;
            }
        }
        if (!front->openPages) {
            mmUpdateMapCost();
            if (editflags & 0x40) {
                mmFindLassoed();
                highlightobj = 0;
            }
            if (!(editflags & 0x40)) {
                if (!usedobj) highlightobj = mmObjectUnderCursor();
                else highlightobj = 0;
                if (usedobj && mmCheckPlacement()) editflags |= 4;
                else editflags &= ~4;
            }
            if (pressed & 4) {
                editlevel = editlevel > 2 ? 3 : editlevel + 1;
                otherlevel = editlevel - 1;
            } else if (pressed & 1) {
                editlevel = editlevel < -2 ? -3 : editlevel - 1;
                otherlevel = editlevel < -2 ? -3 : editlevel - 1;
            }
            if (pressed & 0x10) {
                if (usedobj) {
                    mmFreeObject(usedobj);
                    usedobj = 0;
                } else if (!highlightobj && lassocount) mmClearLassoed();
                else if (editmode != 1) {
                    if (editmode == 2) {
                        if (highlightobj) {
                            if (!(highlightobj->flags & 1)) {
                                highlightobj->light = 0x7f7f7f80;
                                highlightobj->type = 0;
                                highlightobj->phase = 0;
                            } else {
                                MmObj *o;
                                for (o = mapobjects; o; o = o->next) {
                                    if (o->flags & 1) {
                                        o->light = 0x7f7f7f80;
                                        o->type = 0;
                                        o->phase = 0;
                                    }
                                }
                            }
                        }
                    } else if (highlightobj) {
                        if (highlightobj->flags & 1) mmDeleteAllMarked();
                        else {
                            mmBackupMap();
                            mmFreeSingleObject(highlightobj);
                        }
                    }
                }
                return;
            }
            if (pressed & 0x20) {
                if (!usedobj) {
                    if (highlightobj && editmode != 1) {
                        if (editmode == 2) {
                            if (!(highlightobj->flags & 1)) {
                                if (++highlightobj->phase >= 12) highlightobj->phase = 0;
                            } else {
                                MmObj *o;
                                for (o = mapobjects; o; o = o->next) {
                                    if ((o->flags & 1) && ++o->phase >= 12) o->phase = 0;
                                }
                            }
                        } else {
                            highlightobj->flags ^= 1;
                            if (highlightobj->flags & 1) lassocount++;
                            else lassocount--;
                        }
                    }
                } else if (usedobj->kind == 1) {
                    MmObj *o;
                    for (o = usedobj; o; o = o->next) {
                        int x = o->x;
                        o->dir = (o->dir + 1) & 3;
                        o->x = -o->z - (o->defs[o->dir]->w << 21);
                        o->z = x;
                    }
                }
                return;
            }
            if (!(held & 0x40) && (editflags & 0x40)) {
                editflags &= ~0x40;
                if (editflags & 0x20) editflags &= ~0x20;
                else {
                    if (editmode == 2) {
                        int rgb = mmDialogsGetCurLightColRGB();
                        highlightobj = mmObjectUnderCursor();
                        if (highlightobj) {
                            mmBackupMap();
                            if (!(highlightobj->flags & 1))
                                mmSetTileLight((MmTileLight *)highlightobj, lighttype, lightphase, rgb);
                            else {
                                for (o = mapobjects; o; o = o->next) {
                                    if (o->flags & 1) mmSetTileLight((MmTileLight *)o, lighttype, lightphase, rgb);
                                }
                            }
                        } else mmStartMainDialog();
                    } else {
                        mmDoCopy(1);
                        if (!usedobj) mmStartMainDialog();
                    }
                    mmClearLassoed();
                }
                return;
            }
            if (pressed & 0x40) {
                if (editmode == 1 && highlightobj && highlightobj->kind == 1) {
                    mmStartZoomTileView(highlightobj);
                    return;
                }
                if (usedobj) {
                    if ((editflags & 0x400004) == 4) {
                        int counts[10], i;
                        memset(counts, 0, sizeof(counts));
                        for (o = mapobjects; o; o = o->next) mmItemGroupCount(o->items, counts);
                        for (o = usedobj; o; o = o->next) mmItemGroupCount(o->items, counts);
                        for (i = 0; i < 10; i++) {
                            if (counts[i] > itemgrouplimits[i]) {
#ifdef VERSION_US_1_1
                                char *msg = vafmt(groupWarning, itemgrouplimits[i], mmItemGroupName(i));
#else
                                char *msg = vafmt((char *)groupWarning, HELP_TEXT(872), itemgrouplimits[i],
                                                  mmItemGroupName(i), HELP_TEXT(915));
#endif
                                savemouse_x = front->mouse_x;
                                savemouse_y = front->mouse_y;
                                mmStartMessage((u8 *)msg, 0x6464647f, confirmPasteTileNoItems);
                                break;
                            }
                        }
                        if (i == 10 && !mmDoPaste()) {
#ifdef VERSION_US_1_1
                            mmStartMessage(pasteError, 0x7f7f3c7f, 0);
#else
                            mmStartMessage((u8 *)HELP_TEXT(871), 0x7f7f3c7f, 0);
#endif
                        }
                    } else soundStart(142, 0);
                } else {
                    editflags |= 0x40;
                    lasso_x = m_x + floatMul(((front->mouse_x >> 16) - w_x) << 16, scale_wtomx);
                    lasso_y = m_y + floatMul(((front->mouse_y >> 16) - w_y) << 16, scale_wtomy);
                }
            } else if ((pressed & 0x80) && editmode != 1) {
                if (editmode == 2) {
                    if (highlightobj && highlightobj->kind == 1) {
                        lighttype = highlightobj->type;
                        lightphase = highlightobj->phase;
                        mmSetLightFromRGB(highlightobj->light);
                        mmDialogsSetCurLightCol(highlightobj->light);
                        return;
                    }
                } else if (!usedobj) {
                    mmDoCopy(0);
                    mmClearLassoed();
                }
            }
        }
    }
    if (front->openPages) bounds = pagemargins;
    else {
        bounds.edge[0] = (w_y << 16) + (32 << 16);
        bounds.edge[1] = bounds.edge[0] + (w_h << 16) - (64 << 16);
        bounds.edge[2] = (w_x << 16) + (64 << 16);
        bounds.edge[3] = bounds.edge[2] + (w_w << 16) - (128 << 16);
    }
    editflags &= ~3;
    if (!front->openPages) {
        float x, y;
        int dx, dy;
        if (front->mouse_x >= bounds.edge[2] && front->mouse_x <= bounds.edge[3] &&
            front->mouse_y >= bounds.edge[0] && front->mouse_y <= bounds.edge[1]) {
            joySetCentreZone(0, 0.5f);
            x = joyGetAxis(0, 2) * 2;
            y = joyGetAxis(0, 3) * 2;
            joySetCentreZone(0, 0.25f);
        } else {
            x = joyGetAxis(0, 0) * 1.5f;
            y = joyGetAxis(0, 1) * 1.5f;
        }
        dx = x * 209715.0f;
        dy = y * 209715.0f;
        if (dx || dy) {
            mmPanWindow(dx, -dy);
            editflags |= 2;
            if (dx < 0) panning = 2;
            else if (dx > 0) panning = 1;
            else if (dy < 0) panning = 3;
            else if (dy > 0) panning = 4;
        }
    }
    if (!front->openPages) {
        if (held & 2) zoom = 0x1051e;
        else if (held & 8) zoom = 0xfae1;
    }
    mmClampMouse(bounds.edge);
    if (zoom) {
        int x, y, min, max, aspect;
        editflags |= 1;
        x = m_x + floatMul(front->mouse_x - (w_x << 16), scale_wtomx);
        y = m_y + floatMul(front->mouse_y - (w_y << 16), scale_wtomy);
        m_x += m_w >> 1;
        m_y += m_h >> 1;
        m_x += (x - m_x) >> 4;
        m_y += (y - m_y) >> 4;
        min = floatDiv(w_w << 16, 1920 << 16);
        max = floatDiv(w_w << 16, 256 << 16);
        scale_mtowx = floatMul(scale_mtowx, zoom);
        scale_mtowy = floatMul(scale_mtowy, zoom);
        aspect = floatDiv(w_h << 17, w_w << 16);
        if (scale_mtowx < min) {
            scale_mtowx = min;
            scale_mtowy = floatDiv(w_h << 16, floatMul(1920 << 16, aspect));
        } else if (scale_mtowx > max) {
            scale_mtowx = max;
            scale_mtowy = floatDiv(w_h << 16, floatMul(256 << 16, aspect));
        }
        scale_wtomx = floatDiv(65536, scale_mtowx);
        scale_wtomy = floatDiv(65536, scale_mtowy);
        m_w = floatMul(w_w << 16, scale_wtomx);
        m_h = floatMul(w_h << 16, scale_wtomy);
        m_x -= m_w / 2;
        m_y -= m_h / 2;
        m_x2 = m_x + m_w;
        m_y2 = m_y + m_h;
        front->mouse_x = (w_x << 16) + floatMul(x - m_x, scale_mtowx);
        front->mouse_y = (w_y << 16) + floatMul(y - m_y, scale_mtowy);
    }
    mmClampView();
    if (!front->openPages && highlightobj && highlightobj->kind == 1) {
        float angle = 0.0f - tilerotang[highlightobj->dir];
        if (angle < 0) angle += 360;
#ifdef VERSION_EU
        zoomtileWindow(544, 218, 172);
#else
        zoomtileWindow(544, 190, 172);
#endif
        zoomtilenum = highlightobj->defs[0] - tileset1;
        zoomtiledist = zoomtileSizeToDist(zoomtilenum) + 0.0f;
        zoomtileroty = angle;
        zoomtiletilt = 47;
        zoomtileflags = 8;
        zoomtileobj = highlightobj;
        zoomtileTick();
    }
    button_text[0] = 0;
    button_text[3] = 0;
    button_text[2] = 0;
    button_text[1] = 0;
    mmcursor = 16;
    if (!front->openPages) mmMapViewHelp();
}
#ifndef VERSION_US_1_1
char mmUndefinedName[24] __attribute__((section(".rodata"))) = "Undefined";
#endif

/**
 * Appends a chunk header to a map file being built.
 * @behavior Stores the tag and size as two words at base plus off.
 * @param base start of the file buffer
 * @param off byte offset, a multiple of 4
 * @param a chunk tag
 * @param b chunk data size in bytes
 * @return offset just past the header
 * @hazard The buffer size is not checked.
 */
int mmWriteChunk(u8 *base, int off, int a, int b) {
    u8 *p = base + off;
    *(int *)(p + 0) = a;
    *(int *)(p + 4) = b;
    return off + 8;
}

TileDoor *mmFindPlug(MmObj *obj, TileDoor *door, int x, int z, int level);

/**
 * Works out which doors of a tile lead nowhere and so must be sealed in the built level.
 * @behavior Sets a bit for every door with no matching plug on the far side. Each check calls
 *     mmCellBits, which updates mmcellobject and editflags.
 * @param o placed tile object
 * @return mask with bit n set when door n needs a seal
 * @note editlevel is left at the level of the last door, so the caller MUST save and restore it.
 */
int mmMakeSeals(MmObj *o) {
    int pos[2];
    MmTileDef *t;
    int count;
    int i = 0;
    register unsigned int bit __asm__("$21") = 1;
    register int seals __asm__("$19") = 0;
    {
        int tmp = o->x;
        pos[0] = tmp;
        tmp = o->z;
        pos[1] = tmp;
        tmp = o->dir;
        t = o->defs[tmp];
        count = t->count;
    }
    if (count > 0) {
        int bound;
        int step = -0x200000;
        TileDoor *door;
        door = t->doors;
        do {
            register int x __asm__("$16");
            int z, open;
            register int ox __asm__("$3") = door->x, oz = door->z;
            int lev = door->level;
            editlevel = o->level + lev;
            __asm__("" : "+r"(ox), "+r"(oz) : "m"(editlevel));
            ox <<= 21;
            __asm__("" : "+r"(oz) : "r"(ox) : "$2");
            {
                register int px __asm__("$2") = pos[0];
                x = px + ox;
            }
            oz <<= 21;
            {
                register int pz __asm__("$2") = pos[1];
                z = pz + oz;
            }
            ox = door->dir;
            switch (ox) {
            case 1: open = mmCellBits(x, z + step) & 4; break;
            case 2: open = mmCellBits(x, z) & 8; break;
            case 3: open = mmCellBits(x, z) & 1; break;
            case 4: open = mmCellBits(x + step, z) & 2; break;
            default: goto skip;
            }
            if (!open || !mmFindPlug(mmcellobject, door, x >> 21, z >> 21, o->level + door->level))
                seals |= bit;
skip:
            bound = t->count;
            ox = bit << 1;
            bit = ox & 0xfffe;
            i++;
            door++;
        } while (i < bound);
    }
    return seals;
}


#ifdef VERSION_US_1_1

#define GMMSG(n) ((int)mmGmStr##n)
#else
#define GMMSG(n) languages[cur_language][n]
#endif
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
/**
 * Finds which game modes the map can host from the items placed on its tiles.
 * @behavior Counts item types 1 to 8, 14 and 15. When flags names an unmet requirement it opens a
 *     message; only the last one found is shown.
 * @param flags requirements to report: 1 exactly one item of type 14, 2 two or more of the type
 *     pairs (n, n + 4), 0x10 those pairs and an item of type 15
 * @return mode mask: always 4, plus 1, 2 and 0x10 for the requirements met
 */
int mmCheckGameModes(int flags) {
    int A[4];
    int B[4];
    int res = 4;
    int a = 0, b = 0;
    int msg = 0;
    int i, count;
    MmObj *o;
    for (o = mapobjects; o; o = o->next) {
        if (o->kind == 1) {
            MmItemN *it;
            for (it = o->items; it; it = it->next) {
                switch (it->type) {
                case 14: a++; break;
                case 15: b++; break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        A[i] = mmItemCount(i + 1);
        B[i] = mmItemCount(i + 5);
    }
    if (a == 1) res = 5;
    else if (flags & 1) msg = GMMSG(916);
    count = 0;
    for (i = 0; i < 4; i++) {
        if (A[i] && B[i]) count++;
    }
    if (count >= 2) res |= 2;
    else if (flags & 2) msg = GMMSG(918);
    if (count >= 2 && b > 0) res |= 0x10;
    else if (flags & 0x10) msg = GMMSG(917);
    if (msg) mmStartMessage((unsigned char *)msg, 0x6464647f, 0);
    return res;
}

/**
 * Predicts how large the map will be when saved.
 * @behavior Adds 36 bytes per tile and 4 per item to 204 bytes of headers; writes nothing.
 * @return file size in bytes
 */
int mmCalcFileSize(void) {
    int n = mmObjCount(1) * 36 + 204;
    return n + (mmItemCount(-1) << 2);
}


void matrixVecMulAligned(float m[4][4], float v[4]);
int mmGetTuneNum(void);
void gvSetValue(void *, int);
void mmSetTuneNum(int);
void mmClearMap(void);
char *strcpy(char *, const char *);
MmObj *mmNewTile(int, int, int, int, int);
void *mmNewItem(MmObj *, u16, int);

/**
 * Serialises the map for saving to a card or keeping as the undo copy.
 * @behavior Writes the file header, map information, one record per tile followed by its items,
 *     and an end chunk. Without flag it also drops the held objects and clears the unsaved bit
 *     0x1000.
 * @param buf output buffer of at least mmCalcFileSize() bytes
 * @param flag nonzero for an undo backup
 * @return bytes written, or 0 when the map is empty
 * @note Each item pad position is rotated but the result is not written.
 * @hazard Neither the buffer size nor the pad slot search is bounds checked.
 */
int mmSaveMapFile(void *buf, int flag) {
    u8 *base = buf;
    int count = mmObjCount(1);
    int old = editlevel;
    int modes;
    register int off __asm__("$18");
    MapHeader *h;
    float v[4];
    if (nummapobjects <= 0) return 0;
    if (!flag && usedobj) {
        mmFreeObject(usedobj);
        usedobj = 0;
    }
    modes = mmCheckGameModes(0);
    off = mmWriteChunk(base, 0, 0x1324626, 114);
    off = mmWriteChunk(base, off, 0x1324627, sizeof(MapHeader));
    h = (MapHeader *)(base + off);
    off += sizeof(MapHeader);
    ((volatile MapHeader *)h)->modes = modes;
    {
        int ts = *(volatile u16 *)gv_tileset;
        ((volatile MapHeader *)h)->count = count;
        h->tileset = ts;
    }
    h->tune = mmGetTuneNum();
    strcpy(h->name, mapname);
    strcpy(h->desc, mapdesc);
    if (count) {
        MmObj *o;
        off = mmWriteChunk(base, off, 0x1324628, count * sizeof(MapTile) + mmItemCount(-1) * sizeof(MapItem));
        for (o = mapobjects; o; o = o->next) {
            register int kind __asm__("$2") = o->kind;
            MapTile *t = (MapTile *)(base + off);
            register int dx __asm__("$9"), dz __asm__("$5");
            dx = 0;
            dz = 0;
            if (kind == 1) {
                MmTileDef *def = o->defs[0];
                int x, z, w, h;
                t->type = def - tileset1;
                x = o->x >> 21;
                z = o->z >> 21;
                w = def->w;
                h = def->h;
                __asm__("" : "+r"(dx));
                switch (o->dir) {
                case 0: dz = 0; break;
                case 1: dx = h; break;
                case 2: dx = w; dz = h; break;
                case 3: dz = w; dx = 0; break;
                }
                {
                    register int outX __asm__("$2") = x + dx;
                    ((u8 *)&t->packed)[0] = outX;
                }
                ((u8 *)&t->packed)[1] = o->level;
                {
                    int outZ = z + dz;
                    ((u8 *)&t->packed)[2] = outZ;
                }
                ((u8 *)&t->packed)[3] = o->dir;
                off += sizeof(MapTile);
                t->seals = mmMakeSeals(o);
                t->light = (((u32)((MmTileLight *)o)->light << 1) & 0xfefefe00) + 255;
                t->r = ((MmTileLight *)o)->type;
                t->g = ((MmTileLight *)o)->phase;
                t->x = o->x >> 21;
                t->level = o->level;
                t->z = o->z >> 21;
                t->dir = o->dir;
                t->count = mmItemListCount(o->items, -1);
                if (t->count) {
                    register PadBlock *block __asm__("$3") = tilepaddata[t->type];
                    TilePad *pads = block->pads;
                    int n;
                    int dir = o->dir;
                    MmItemN *item;
                    item = o->items;
                    __asm__("" : "+r"(block) : "r"(pads));
                    n = block->count;
                    if (item) {
                        for (;;) {
                            MapItem *dst = (MapItem *)(base + off);
                            int i;
                            dst->id = item->type;
                            dst->type = item->typeId;
                            for (i = 0; pads[i].type != item->typeId && i < n; i++);
                            off += sizeof(MapItem);
                            v[0] = pads[i].xyz[0];
                            v[1] = pads[i].xyz[1];
                            v[2] = pads[i].xyz[2];
                            if (dir) matrixVecMulAligned(tilerotmtx[dir], v);
                            item = item->next;
                            if (!item) break;
                            dir = o->dir;
                        }
                    }
                }
            }
        }
    }
    off = mmWriteChunk(base, off, 0x1324629, off);
    if (!flag) editflags &= ~0x1000;
    editlevel = old;
    __asm__("" : "+r"(off));
    return off;
}

/**
 * Replaces the current map with one read from a file image.
 * @behavior Clears the map, then restores tileset, tune, name, description, tiles, lights and
 *     items, terminating the two strings in buf. Without flag it also picks the lowest level to
 *     edit and clears editflags 0x1100.
 * @param buf map file image
 * @param flag nonzero for an undo restore, which keeps the edit levels
 * @return 1 on success, 0 if the header is not valid, leaving the map empty
 * @hazard Chunk sizes and tile types are trusted, so buf MUST be well formed.
 * @bug A tile rejected by the map limits is never returned to the pool.
 */
int mmLoadMapFile(void *buf, int flag) {
    register MapChunk *head __asm__("$21") = buf;
    u8 *p;
    MapChunk *chunk;
    int count = -1;
    int i, j;
    MmObj *o;
    __asm__("" : : "r"(head));
    mmClearMap();
    __asm__ volatile("" : "+r"(head) : "r"(buf));
    if (head->tag != 0x1324626) return 0;
    if (head->size != 114) return 0;
    p = (u8 *)(head + 1);
    __asm__ volatile("" : "+r"(p));
    for (;;) {
        chunk = (MapChunk *)p;
        p += 8;
        if (chunk->tag == 0x1324629) break;
        switch (chunk->tag) {
        case 0x1324627: {
            MapHeader *h = (MapHeader *)p;
            gvSetValue(gv_tileset, h->tileset);
            mmSetTuneNum(h->tune);
            h->name[31] = 0;
            h->desc[127] = 0;
            strcpy(mapname, h->name);
            strcpy(mapdesc, h->desc);
            count = h->count;
            break;
        }
        case 0x1324628: {
            u8 *cursor = p;
            for (i = 0; i < count; i++) {
                MapTile *tile = (MapTile *)cursor;
                cursor += sizeof(MapTile);
                o = mmNewTile(tile->type, tile->x << 21, tile->z << 21, tile->level, tile->dir);
                ((MmTileLight *)o)->light = ((tile->light >> 1) & 0x7f7f7f00) + 128;
                ((MmTileLight *)o)->type = tile->r;
                ((MmTileLight *)o)->phase = tile->g;
                mmPlaceObject(o);
                if (tile->count) {
                    for (j = 0; j < tile->count; j++) {
                        MapItem *item = (MapItem *)cursor;
                        mmNewItem(o, item->type, item->id);
                        cursor += sizeof(MapItem);
                    }
                }
            }
            break;
        }
        }
        p += chunk->size;
    }
    if (!flag) {
        MmObj *obj;
        editlevel = 4;
        for (obj = mapobjects; obj; obj = obj->next) {
            if (obj->kind == 1 && obj->level < editlevel) editlevel = obj->level;
        }
        otherlevel = editlevel < -2 ? -3 : editlevel - 1;
        editflags &= ~0x1100;
    }
    return 1;
}
/**
 * Takes the snapshot that undo returns to.
 * @behavior Saves the map into mmtempbuffer, or zeroes the buffer for an empty map, and updates
 *     the undo bit 0x100 and unsaved bit 0x1000 of editflags.
 * @return 0 if the saved size reaches 8189 bytes, otherwise 1
 * @hazard The size is checked only after the map has been written.
 */
int mmBackupMap(void) {
    int size = mmSaveMapFile(mmtempbuffer, 1);
    if (size >= 8189) {
        editflags &= ~0x100;
        return 0;
    }
    if (size > 0) {
        editflags |= 0x1100;
    } else {
        memset(mmtempbuffer, 0, 8188);
        editflags &= ~0x100;
    }
    return 1;
}

/**
 * Puts the map back as it was at the last snapshot.
 * @behavior Loads mmtempbuffer over the map, clears the undo bit 0x100 and sets the unsaved bit
 *     0x1000.
 */
void mmUndoMap(void) {
    mmLoadMapFile(mmtempbuffer, 1);
    editflags = (editflags & ~0x100) | 0x1000;
}

/**
 * Prepares the map editor's long lived storage.
 * @behavior Allocates and zeroes the 8192 byte mmtempbuffer from pool 2, clears editflags and
 *     builds the dialogs.
 */
void mapmakerMake(void) {
    mmtempbuffer = memAlloc(8192, 2);
    memset(mmtempbuffer, 0, 8192);
    editflags = 0;
    mmDialogsMake();
}

/**
 * Gets the editor's assets loaded before it starts.
 * @behavior Queues the zoomed tile, zoom box, GUI and built in map files.
 */
void mapmakerPreload(void) {
    zoomtilePreload();
    zoomboxPreload();
    guiPreload();
    mmfilePreloadBuiltinMaps();
}

void mmfileReset(void);
void zoomboxReset(void);
void guiReset(void);
void zoomtileReset(void);
void mmResetTiles(void);
void mmClearTiles(void);
void mmLoadTiles(void);
void mmInitView(void);
void mmCenterMap(void);
void mmResetCursorPos(void);
void mmDrawCursor(void);
void mmDialogsReset(void);
void mmDebugObjects(void);
int textSelect(int font);
void camSetMode(int mode);

/**
 * Enters the map editor, resuming the map held in the undo buffer if there is one.
 * @behavior Sets up the directory, menus, tiles, object pools, view, cursor and camera mode, and
 *     reloads mmtempbuffer when it holds a map, keeping the unsaved bit.
 */
void mapmakerReset(void) {
    unsigned keep;
    mmfileReset();
    zoomboxReset();
    guiReset();
    {
        int fg = 0x64646480;
        menuitem_fgcol = fg;
        menuitem_bgcol = 0x14141480;
        menuitem_normalfont = 1;
        menuitem_bigfont = 2;
    }
    zoomtileReset();
    memset(button_text, 0, sizeof(button_text));
    mmResetTiles();
    mmClearTiles();
    mmLoadTiles();
    objects = memAlloc(0xf000, 1);
    itemspool = memAlloc(2064, 1);
    mmClearMap();
    mmInitView();
    keep = editflags;
    editflags = keep & 0x1200;
    if (*(int *)mmtempbuffer == 0x1324626) {
        keep &= 0x1000;
        mmLoadMapFile(mmtempbuffer, 0);
        mmInitView();
        mmCenterMap();
        editflags &= ~0x200;
        editflags |= keep;
    }
    mmResetCursorPos();
    front->onDraw = mmDrawCursor;
    front->flags |= 3;
    usedobj = 0;
    otherlevel = -1;
    editmode = 0;
    editlevel = 0;
    mmDialogsReset();
    mmDebugObjects();
    textSelect(1);
    camSetMode(8);
}

/**
 * Exit hook for the map editor; it has nothing to release.
 * @behavior Does nothing.
 */
void mapmakerEnd(void) {
}
