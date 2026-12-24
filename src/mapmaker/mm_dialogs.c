#include "../../include/mm_dialogs_layout.h"
#include "../../include/mm_dialogs.h"
#include "../../include/mm_dialogs_globals.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_dialogs.c. */
#include "../../include/bg.h"
#include "../../include/boss.h"















void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, int c2);
void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int col);
void mmSetLightFromRGB(int col);
void mmPopCursorPos(void);

void mapmakercolourPageTick(ColourPage *page);
void mapmakercolourPageDraw(void);
void mapmakermainPageTick(ColourPage *page);
void mapmakermainPageDraw(void *page);
void mapmakermainPageDrawAfter(void *page);
void zoomtilePageTick(ZPage *page);
void zoomtilePageDraw(void *page);

MmPalette lightpalette __attribute__((section(".data"))) = { {
    0x3f3f3f80, 0x7f000080, 0x7f7f0080, 0x007f0080,
    0x7f7f7f80, 0x7f5f5f80, 0x7f7f5f80, 0x5f7f5f80,
    0x007f7f80, 0x00007f80, 0x7f007f80, 0x5f2f1f80,
    0x5f7f7f80, 0x5f5f7f80, 0x7f5f7f80, 0x7f4f3f80
} };
NtInfo nt_center __attribute__((section(".data"))) = { 1, 0x64646480, 0 };
NtInfo nt_liston __attribute__((section(".data"))) = { 4, 0x7f7f7f80, 0x3c3c5080 };
NtInfo nt_listoff __attribute__((section(".data"))) = { 0, 0x50505080, 0 };
NtInfo nt_listbg __attribute__((section(".data"))) = { 0, 0x50505080, 0x1e1e2880 };
NtInfo nt_editmodeon __attribute__((section(".data"))) = { 3, 0x7f7f7f80, 0x3c3c5080 };
NtInfo nt_editmodeoff __attribute__((section(".data"))) = { 3, 0x30303080, 0x1e1e2880 };
NtInfo nt_nextpage __attribute__((section(".data"))) = { 1, 0x64646480, 0x1e1e2880 };
PageDef mapmakercolour_page __attribute__((section(".data"))) = {
    (void (*)(void *))mapmakercolourPageTick, (void (*)(void *))mapmakercolourPageDraw, 0, 0, 0
};
PageDef mapmakermain_page __attribute__((section(".data"))) = {
    (void (*)(void *))mapmakermainPageTick, mapmakermainPageDraw, 0, 0, mapmakermainPageDrawAfter
};
PageDef zoomtile_page __attribute__((section(".data"))) = {
    (void (*)(void *))zoomtilePageTick, zoomtilePageDraw, 1, 0, 0
};
int pagemargins[4] __attribute__((section(".data"))) = { 0 };
void *tileprops[21] __attribute__((section(".data"))) = { 0 };
void *iconobs[12] __attribute__((section(".data"))) = { 0 };
/* The cursor and pad icon switches emit jump tables at 0 and 0x90. */
int firsttile __attribute__((section(".sbss"))) = 0;
int cursorstackpos __attribute__((section(".sbss"))) = 0;
int zoomtilewcx __attribute__((section(".sbss"))) = 0;
int zoomtilewcy __attribute__((section(".sbss"))) = 0;
int zoomtileww __attribute__((section(".sbss"))) = 0;
int zoomtilewh __attribute__((section(".sbss"))) = 0;
unsigned int zoomdestframes __attribute__((section(".sbss"))) = 0;
int numpadinfo __attribute__((section(".sbss"))) = 0;
float tilerotyinc __attribute__((section(".sbss"))) = 0;
float lastrotydir __attribute__((section(".sbss"))) = 0;

int custompalette[16] __attribute__((section(".bss"))) = {0};
CursorPos cursorstack[10] __attribute__((section(".bss"))) = {0};
int zoomtiledest[4] __attribute__((section(".bss"))) = {0};
PadInfo padinfo[64] __attribute__((section(".bss"))) = {0};

/**
 * Puts a colour, such as one picked up from a tile, into the selected palette slot.
 * @behavior Overwrites the custompalette entry chosen by the low four bits of curlightcol.
 * @param col packed colour
 */
void mmDialogsSetCurLightCol(int col) {
    custompalette[curlightcol & 0xf] = col;
}

/**
 * Gets the colour that painting a light should apply.
 * @behavior Reads the custompalette entry chosen by the low four bits of curlightcol.
 * @return packed colour of the selected slot
 */
int mmDialogsGetCurLightColRGB(void) {
    return custompalette[curlightcol & 0xf];
}

int textSelect(int f);
int textWidth(char *s);
void textOutline(int x, int y, char *s, int col, int col2);
int dlSetDitherMatrix(int m);
/**
 * Draws one text box of an editor dialog in its style.
 * @behavior Fills the background when the style has one, then draws the outlined text. Style flag
 *     1 centres, 2 uses the big font and 4 greys out.
 * @param b box with position, size, text and style; text may be null, the style MUST NOT be
 * @note The previous font is restored only when the box has text.
 */
void drawNeattext(NtBox *b) {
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
/**
 * Closes every editor dialog and returns to the map.
 * @behavior Sets numpages to 0 and the joy flags to 3, clears editflags bit 0x80 and pops the
 *     saved cursor position.
 */
void exitDialogs(void) {
    front->joyflags = 0;
    front->numpages = 0;
    editflags &= ~0x80;
    front->joyflags = 3;
    mmPopCursorPos();
}
/**
 * Puts the editor cursor in the middle of the window with no history.
 * @behavior Centres the mouse and fills all ten cursorstack entries with that position and the
 *     default cursor.
 */
void mmResetCursorPos(void) {
    int i;
    front->mouse_x = (w_w << 16) >> 1;
    front->mouse_y = (w_h << 16) >> 1;
    for (i = 0; i < 10; i++) {
        cursorstack[i].x = front->mouse_x;
        cursorstack[i].type = CursorDefault;
        cursorstack[i].y = front->mouse_y;
    }
}

/**
 * Remembers the cursor of the current screen before entering another.
 * @behavior Stores mouse position and cursor type at the stack position, steps up and loads the
 *     entry there. Does nothing when the position is already 10.
 */
void mmPushCursorPos(void) {
    if (cursorstackpos < 10) {
        cursorstack[cursorstackpos].x = front->mouse_x;
        cursorstack[cursorstackpos].type = mmcursor;
        cursorstack[cursorstackpos].y = front->mouse_y;
        cursorstackpos++;
        if (cursorstackpos < 10) {
            front->mouse_x = cursorstack[cursorstackpos].x;
            front->mouse_y = cursorstack[cursorstackpos].y;
            mmcursor = cursorstack[cursorstackpos].type;
        }
    }
}

/**
 * Brings back the cursor of the previous screen.
 * @behavior Stores the current cursor at the stack position, steps down and loads that entry. Does
 *     nothing at position 0.
 * @hazard After a push that reached position 10, this writes one entry past cursorstack.
 */
void mmPopCursorPos(void) {
    if (cursorstackpos > 0) {
        cursorstack[cursorstackpos].x = front->mouse_x;
        cursorstack[cursorstackpos].y = front->mouse_y;
        cursorstack[cursorstackpos].type = mmcursor;
        cursorstackpos--;
        front->mouse_x = cursorstack[cursorstackpos].x;
        front->mouse_y = cursorstack[cursorstackpos].y;
        mmcursor = cursorstack[cursorstackpos].type;
    }
}

void guiDrawImage(int img, float x, float y, int col);
void dlSetBlend(int blend);
void dlDrawLine(int x1, int y1, int x2, int y2, int col);
void drawColourwheel(NtBox *box);
void drawColourslide(NtBox *box);

/**
 * Draws the editor cursor and shows which dialog box it is over.
 * @behavior While joy flag 2 is set, frames the hovered box with a flashing border and draws the
 *     image of mmcursor at the mouse, offset by its hotspot.
 * @param box box under the cursor, or null
 * @note Boxes with flag 1, the colour wheel and the slider get no frame. The blend mode number
 *     differs in the US 1.1 build.
 */
void mmDrawCursor(CursorBox *box) {
    int x, y;
    int col = flashalpha | 0x7f7f7f00;
    if (front->joyflags & 2) {
#ifdef VERSION_US_1_1
        dlSetBlend(2);
#else
        dlSetBlend(1);
#endif
        if (box && !(box->flags & 1) && box->draw != drawColourwheel && box->draw != drawColourslide) {
            int x1 = box->x;
            int y1 = box->y;
            int x2 = x1 + box->w;
            int border = (flashalpha << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
            int y2 = y1 + box->h;
            int bottom = y2 + 1;
            dlDrawLine(x1 - 2, y1 - 1, x2 + 2, y1 - 1, border);
            dlDrawLine(x1 - 2, bottom, x2 + 2, bottom, border);
            dlFillRectangle(x1 - 2, y1, x1 - 1, y2, border);
            dlFillRectangle(x2, y1, x2 + 1, y2, border);
        }
        x = front->mouse_x >> 16;
        y = front->mouse_y >> 16;
        switch (mmcursor) {
        case 0: case 2: x -= 8; y -= 6; break;
        case 1: y -= 3; x -= 6; col = flashalpha | 0x7f3f0000; break;
        case 3: case 4: case 5: case 6: y -= 4; x -= 8; break;
        case 7: x -= 5; y -= 3; break;
        case 8: x -= 6; y -= 3; col = flashalpha | 0x7f7f00; break;
        case 9: col = flashalpha | 0x7f7f00; break;
        case 16: x -= 2; break;
        }
        guiDrawImage(mmcursor, window.x0 + x, window.y0 + y, col);
    }
}
char zoomtileObFmt[32] __attribute__((section(".rodata"))) = "host0:ob/tile1_%d/mini1_%d.raw";
char zoomtilePadFmt[40] __attribute__((section(".rodata"))) = "host0:pad/data/tile%d_%d.raw";




void mmSetpadicon(int **z);


void *memset(void *p, int c, unsigned int n);
int sprintf(char *s, const char *fmt, ...);
void preloadAddOb(char *name, int flag);
void preloadAddFile(char *name, int flag);
void propAddPreLoad(int n);
/**
 * Gets the assets of the zoomed tile view loaded ahead of time.
 * @behavior Clears padinfo, queues the model and pad file of each of the 21 tiles and queues 12
 *     icon props.
 */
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




void *obLoad(char *name);
void propSetOb(int n, void *ob);
void *propNew(int n, float x, float y, float z, float r);
ZtPreload *preloadGetFile(char *name);
/**
 * Creates the objects the zoomed tile view draws with.
 * @behavior Loads the 21 tile models into new props, caches each tile's pad block, loads 12 icon
 *     models and creates the aim circle prop. MUST follow zoomtilePreload once loading is done.
 */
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
/**
 * Prepares a marker for every pad of a tile that can hold an item.
 * @behavior Fills padinfo with up to 64 pads whose flags have bit 0x10, creating marker props as
 *     needed, sets their icons and numpadinfo and clears the aimed pad.
 * @param n tile index, 0 to 20
 * @note zoomtileobj MUST already be the tile object, since the icons come from its items.
 */
void mmMakepadinfo(int n) {
    int *data = tilepaddata[n];
    int count = data[1];
    int *p = data + 3;
    int i;
    numpadinfo = 0;
    for (i = 0; i < count && numpadinfo < 64; i++, p += 7) {
        if (p[1] & 0x10) {
            padinfo[numpadinfo].padrec = p;
            padinfo[numpadinfo].state = 0;
            if (!padinfo[numpadinfo].prop)
                padinfo[numpadinfo].prop = propNew(235, 0, 0, 0, 0);
            mmSetpadicon((int **)&padinfo[numpadinfo]);
            numpadinfo++;
        }
    }
    aimpadinfo = 0;
}

SpiItem *objFindItem(void *obj, int slot, int type);

/**
 * Shows on a pad marker what kind of item the pad holds.
 * @behavior Looks up the item of zoomtileobj on the pad and gives the marker prop the matching
 *     icon model.
 * @param z padinfo entry: the pad record, then the marker prop
 * @note An empty pad uses icon 1.
 */
void mmSetpadicon(int **z) {
    int icon = 1;
    SpiItem *it = objFindItem(zoomtileobj, *z[0], -1);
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
    *((MmPadIcon *)z[1])->slot = iconobs[icon];
}

/**
 * Places the tile preview window at once.
 * @behavior Sets centre and width, derives the height from the width and cancels any running
 *     animation.
 * @param x centre X in screen pixels
 * @param y centre Y
 * @param w width
 * @note The height is 256/640 of the width in the EU build and 224/640 otherwise.
 */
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

/**
 * Starts gliding the tile preview window to a new place.
 * @behavior Records the target and frame count for zoomtileWindowTick.
 * @param x target centre X
 * @param y target centre Y
 * @param w target width
 * @param frames frames to take
 */
void zoomtileWindowDest(int x, int y, int w, int frames) {
    zoomdestframes = frames;
    zoomtiledest[0] = x;
    zoomtiledest[1] = y;
    zoomtiledest[2] = w;
}
/**
 * Advances the preview window animation.
 * @behavior While frames remain, moves centre and width by their share of the remaining distance,
 *     updates the height and counts one frame down.
 */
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

/**
 * Tells whether the preview window has arrived.
 * @behavior Reads zoomdestframes with no side effects.
 * @return nonzero when no animation frames remain
 */
int zoomtileZoomed(void) {
    return zoomdestframes < 1;
}

/**
 * Picks a camera distance that keeps a tile of a given size in the preview.
 * @behavior Reads the tile footprint with no side effects.
 * @param type tile index, 0 to 20
 * @return 10, 15, 19 or 50 as both sides stay under 2, 3 or 4 cells, or not
 */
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

void matrixRotY(float *, float);
void matrixVecMul(float *, float *);

/**
 * Poses the tile preview for the next draw.
 * @behavior Positions the tile prop and, in placement view (zoomtileflags 1 or 2), the pad markers
 *     and aim circle, spinning the aimed marker, then sets flexcam from tilt and distance. Does
 *     nothing for a tile number outside 0 to 20.
 * @note The volatile stores into the camera vector keep the original code.
 */
void zoomtileTick(void) {
    float origin[4], delta[4], m[16];
    ZoomProp *p;
    int flags;
    int i, angle;
    if ((unsigned)zoomtilenum >= 21) return;
    p = tileprops[zoomtilenum];
    origin[0] = 0.0f;
    origin[1] = -(float)tiles[zoomtilenum]->d;
    origin[2] = 0.0f;
    {
        int active = 1;
        p->active = active;
    }
    p->flags |= 0x1000001;
    p->pos[0] = 0.0f;
    p->pos[1] = 0.0f;
    p->pos[2] = 0.0f;
    p->pos[0] += origin[0];
    p->pos[1] += origin[1];
    p->pos[2] += origin[2];
    p->rot = zoomtileroty;
    flags = zoomtileflags;
    if (flags & 3) {
        matrixRotY(m, zoomtileroty * 3.1415927f / 180.0f);
        delta[0] = -(float)tiles[zoomtilenum]->w * 2.5f;
        delta[1] = 0.0f;
        delta[2] = -(float)tiles[zoomtilenum]->h * 2.5f;
        origin[0] += delta[0];
        origin[1] += delta[1];
        origin[2] += delta[2];
        for (i = 0; i < numpadinfo; i++) {
            int *pad = padinfo[i].padrec;
            ZoomProp *obj = padinfo[i].prop;
            if (pad[1] & 16) {
                float *pos = obj->pos;
                {
                    float val = ((float *)pad)[3];
                    pos[0] = val;
                }
                pos[1] = ((float *)pad)[4];
                pos[2] = ((float *)pad)[5];
                pos[0] += origin[0];
                pos[1] += origin[1];
                pos[2] += origin[2];
                matrixVecMul(m, pos);
                obj->flags |= 0x1000001;
                obj->rot = zoomtileroty;
                {
                    float ang;
                    if ((int **)&padinfo[i] == aimpadinfo)
                        ang = zoomtileroty + tickframenum % 360;
                    else
                        ang = zoomtileroty + 45.0f;
                    while ((obj->rot = ang) >= 360.0f) {
                        ang = obj->rot - 360.0f;
                    }
                }
                padinfo[i].pos[0] = pos[0];
                padinfo[i].pos[1] = pos[1];
                padinfo[i].pos[2] = pos[2];
            } else
                obj->flags &= ~1u;
        }

        if (aimpadinfo) {
            PadInfo *aim = (PadInfo *)aimpadinfo;
            ((ZoomProp *)circleprop)->flags |= 0x1000001;
            ((ZoomProp *)circleprop)->rot = zoomtileroty;
            while (((ZoomProp *)circleprop)->rot >= 360.0f) ((ZoomProp *)circleprop)->rot -= 360.0f;
            ((ZoomProp *)circleprop)->pos[0] = aim->pos[0];
            ((ZoomProp *)circleprop)->pos[1] = aim->pos[1];
            ((ZoomProp *)circleprop)->pos[2] = aim->pos[2];
        } else {
            unsigned hide = ~1u;
            ((ZoomProp *)circleprop)->flags &= hide;
        }
    }
    {
        float tilt = zoomtiletilt;
        angle = (int)(tilt * 3.1415927f / 180.0f * 325.9493f + 0.5f);
    }
    {
        float *cam = flexcam;
        float *v = cam + 3;
        cam[0] = 0.0f;
        ((volatile float *)v)[0] = 0.0f;
        v[1] = 0.0f;
        ((volatile float *)v)[2] = 0.0f;
        cam[1] = g_SinTable[angle & 2047] * zoomtiledist;
        cam[2] = g_SinTable[(angle + 512) & 2047] * zoomtiledist;
    }
}

void matrixVecMulAligned(float m[4][4], float v[4]);
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);

/**
 * Picks the pad the cursor is aiming at in the tile preview.
 * @behavior Projects each marker to the screen and stores the nearest visible one in aimpadinfo,
 *     or null. Only acts in placement view.
 * @note Vertical distance counts double; a later nearer marker wins only by over 125 squared
 *     pixels or with a greater depth.
 */
void findHighlightPad(void) {
    int mx, my, i;
    int best;
    float depth;
    aimpadinfo = 0;
    if (!(zoomtileflags & 3)) return;
    mx = (front->mouse_x >> 16) + window.x0;
    my = (front->mouse_y >> 16) + window.y0;
    best = 0x7fffffff;
    depth = 1.1920928955078125e-7f;
    for (i = 0; i < numpadinfo; i++) {
        float v[4], out[4];
        int x, y, z, dist;
        v[0] = padinfo[i].pos[0];
        v[1] = padinfo[i].pos[1];
        v[2] = padinfo[i].pos[2];
        matrixVecMulAligned(currentplayer->view, v);
        matrixVec3Mul4Aligned(currentplayer->projection, v, out);
        x = window.xc + window.hw * (out[0] / out[3]);
        y = window.yc - window.hh * (out[1] / out[3]);
        z = out[2] / out[3];
        if (x > window.x0 && x < window.x1 && y > window.y0 && y < window.y1 && z < 1.0f) {
            x -= mx;
            y = (y - my) * 2;
            dist = x * x + y * y;
            if (dist < best && (best - dist > 125 || z > depth)) {
                best = dist;
                depth = z;
                aimpadinfo = (int **)&padinfo[i];
            }
        }
    }
}

void windowSave(void);
void windowSet(int, int, int, int);
void windowGfx(void);
void windowSwitch(void);
int dlSetZB(int);
void dlSetFixedRGBA(int);
void dlSetFBMSK(unsigned int);
void obInstGfx(void *, int);

#define ZINST(p) (((ZoomProp *)(p))->inst)

/**
 * Renders the 3D preview of a tile in its own window.
 * @behavior Draws every level, highlighting the edited one when zoomtileflags bit 8 is set, then
 *     the pad markers and aim circle in placement view. Restores the screen window after.
 * @note Blend mode numbers differ in the US 1.1 build, and register pins keep the argument order.
 */
void zoomtileGfx(void) {
#ifdef VERSION_US_1_1
    enum { BlendDefault = 2, BlendTile = 3, BlendHighlight = 5 };
#else
    enum { BlendDefault = 1, BlendTile = 2, BlendHighlight = 4 };
#endif
    int i, level, old;
    Tile *tile;
    if ((unsigned)zoomtilenum >= 21) return;
    windowSave();
    windowSet(zoomtilewcx - zoomtileww / 2 + 1, zoomtilewcy - zoomtilewh / 2 + 1,
              zoomtilewcx + zoomtileww / 2, zoomtilewcy + zoomtilewh / 2);
    windowGfx();
    old = dlSetDitherMatrix(2);
    dlSetZB(0);
    level = (zoomtileflags & 8) ? editlevel - ((int *)zoomtileobj)[5] : -1;
    tile = &tileset1[zoomtilenum];
    for (i = 0; i < tile->d; i++) {
        ZINST(tileprops[zoomtilenum])[146] = 1 << i;
        if (i != level) {
            if (zoomtileflags & 8) {
                if (i < level) dlSetFixedRGBA(64);
                else dlSetFixedRGBA(48);
                dlSetBlend(BlendHighlight);
                {
                    register void **props __asm__("$4") = tileprops;
                    register int n = zoomtilenum;
                    register void *p = props[n];
                    obInstGfx(ZINST(p), 0);
                }
            } else {
                dlSetBlend(BlendTile);
                {
                    register int n __asm__("$3") = zoomtilenum;
                    obInstGfx(ZINST(tileprops[n]), 0);
                }
            }
        } else {
            dlSetFixedRGBA(quickflash);
            dlSetBlend(BlendHighlight);
            {
                register int n __asm__("$3") = zoomtilenum;
                obInstGfx(ZINST(tileprops[n]), 0);
            }
            dlSetBlend(BlendTile);
            dlSetFBMSK(0xffff00ff);
            obInstGfx(ZINST(tileprops[zoomtilenum]), 0);
            dlSetFBMSK(0);
        }
    }
    dlSetBlend(BlendTile);
    dlSetDitherMatrix(old);
    if (zoomtileflags & 3) {
        dlSetZB(3);
        for (i = 0; i < numpadinfo; i++) {
            ZoomProp *p = padinfo[i].prop;
            if (p->flags & 1) obInstGfx(p->inst, 0);
        }
        if (aimpadinfo) obInstGfx(ZINST(circleprop), 0);
    }
    dlSetBlend(BlendDefault);
    windowSwitch();
    windowGfx();
}

#undef ZINST
float joyGetAxis(int player, int axis);
int joyBut(int player);


/**
 * Lets the player turn, tilt and zoom the tile preview.
 * @behavior Applies the second stick to yaw and tilt and buttons 2 and 8 to distance. Tilt stays
 *     within 45 degrees, yaw within 0 to 360 and distance within 1 to 50.
 * @note With zoomtileflags bit 4 set the tile keeps spinning on its own after the stick is
 *     released.
 */
void rotateMiniTile(void) {
    float rot = -joyGetAxis(0, 2) * 4.0f;
    float speed = rot >= 0.0f ? rot : -rot;
    if (zoomtileflags & 4) {
        if (speed < 0.3f) {
            tilerotyinc -= 0.01f;
            if (tilerotyinc < 0.31f) tilerotyinc = 0.3f;
        } else {
            tilerotyinc = speed;
            if (tilerotyinc > 4.0f) tilerotyinc = 4.0f;
            if (tilerotyinc < 0.0f) tilerotyinc = 0.0f;
            lastrotydir = rot < 0.0f ? -1.0f : 1.0f;
        }
        zoomtileroty += tilerotyinc * lastrotydir;
    } else {
        zoomtileroty += rot;
    }
    zoomtiletilt += joyGetAxis(0, 3);
    if (zoomtiletilt > 45.0f) zoomtiletilt = 45.0f;
    if (zoomtiletilt < -45.0f) zoomtiletilt = -45.0f;
    while (zoomtileroty >= 360.0f) zoomtileroty -= 360.0f;
    while (zoomtileroty < 0.0f) zoomtileroty += 360.0f;
    if (joyBut(0) & 2)
        zoomtiledist -= 0.1f;
    else if (joyBut(0) & 8)
        zoomtiledist += 0.1f;
    if (zoomtiledist < 1.0f) zoomtiledist = 1.0f;
    if (zoomtiledist > 50.0f) zoomtiledist = 50.0f;
}


unsigned int hsv2col(float h, float s, float v);
void dlDrawTriangleStrip(int *v, int count, int textured);
void dlFillRectangleFloat(int col, float x1, float y1, float x2, float y2);

/**
 * Draws the hue and saturation wheel with the current choice marked.
 * @behavior Draws 24 hue wedges as one triangle strip and a marker at lighthue and
 *     lightsaturation.
 * @param b box giving the wheel area
 * @note Register pins fix the float register use.
 */
void drawColourwheel(NtBox *b) {
    int v[150], *p = v;
    int i;
    register int a __asm__("$2");
    float pi = 3.1415927f;
    float w = b->w / 2;
    float halfTurn = 180.0f;
    register float one __asm__("$f25") = 1.0f;
    float x = b->x + w;
    register float h __asm__("$f3") = b->h / 2;
    register float top __asm__("$f0") = b->y;
    float rx = w - 4.0f;
    register float y __asm__("$f24") = top + h;
    float ry = h - 2.0f;
    float hue = 0.0f;
    float co;
    float si;
    float scale = 325.9493f;
    float bias = 0.5f;

    for (i = 0; i <= 24; i++) {
        a = (int)(hue * pi / halfTurn * scale + bias);
        si = g_SinTable[a & 2047];
        co = g_SinTable[(a + 512) & 2047];
        if (i == 24) {
            /* Close the strip with the first centre and rim pair. */
            __builtin_memcpy(p, v, 24);
        } else {
            *p++ = 0x7f7f7f80;
            *p++ = x;
            *p++ = y;
            *p++ = hsv2col(hue, one, one);
            {
                float dx = co * rx;
                register float dy __asm__("$f1") = si * ry;
                *p++ = x + dx;
                *p++ = y - dy;
            }
        }
        {
            register float delta __asm__("$f0") = 15.0f;
            hue += delta;
        }
    }
    {
        float markerCos;
        float markerSin;
        float markerX;
        float markerY;

        dlDrawTriangleStrip(v, 50, 0);
        a = (int)(lighthue * 3.1415927f / 180.0f * 325.9493f + 0.5f);
        markerSin = g_SinTable[a & 2047];
        markerCos = g_SinTable[(a + 512) & 2047];
        markerX = window.x0 + x + markerCos * lightsaturation * rx - 2.0;
        markerY = window.y0 + y - markerSin * lightsaturation * ry - 1.0;
        guiDrawImage(14, markerX, markerY, 0x7f7f7f80);
    }
}

/**
 * Draws the brightness slider in the chosen colour.
 * @behavior Draws a strip shading from the current hue and saturation to black and a marker at
 *     lightvolume.
 * @param b box giving the slider area
 */
void drawColourslide(NtBox *b) {
    GuiVtx v[4];
    unsigned col = hsv2col(lighthue, lightsaturation, 1.0f);
    float x1, y1, x2, y2;
    register int w __asm__("$3") = b->w;
    register int right __asm__("$9") = b->x;
    register int bottom = b->y;
    register int left __asm__("$7");
    register int top __asm__("$3");
    right += w;
    left = ((volatile NtBox *)b)->x;
    top = bottom;
    bottom += b->h;
    right -= 2;
    left += 2;
    bottom -= 1;
    top += 1;
    v[0].col = col;
    v[0].x = left;
    v[0].y = top;
    v[1].col = col;
    v[1].x = right;
    v[1].y = top;
    v[2].col = 128;
    v[2].x = left;
    v[2].y = bottom;
    v[3].col = 128;
    v[3].x = right;
    v[3].y = bottom;
    dlDrawTriangleStrip((int *)v, 4, 0);
    y1 = b->y + (1.0f - lightvolume) * b->h - 1.0f;
    x1 = b->x;
    x2 = b->x + b->w;
    y2 = y1 + 2.5f;
    dlFillRectangleFloat(128, x1, y1, x2, y2);
    dlFillRectangleFloat(0x7f7f7f80, x1 + 1.0f, y1 + 0.5f, x2 - 1.0f, y2 - 0.5f);
}

void makebox(NtBox *box, short x, short y, short w, short h, unsigned short id,
             unsigned char flags, void (*draw)(NtBox *));
#ifdef VERSION_US_1_1

#else
#include "../../include/challenge.h"

#endif

/**
 * Lays out the colour picker page.
 * @behavior Writes boxes for the hint label, the wheel (id 1) and the slider (id 2).
 * @param b output array with room for 3 boxes
 * @return number of boxes written
 */
int makecolourdialog(NtBox *b) {
    NtBox *start = b;
    int x = w_x;
    int y = w_y;
#ifdef VERSION_EU
    enum { labelY = 206, wheelY = 71 };
#else
    enum { labelY = 158, wheelY = 55 };
#endif
    makebox(b, 54, labelY, 260, 10, 0, 1, drawNeattext);
#ifdef VERSION_US_1_1
    b->text = "^3 Back";
#else
    b->text = (char *)languages[cur_language][873];
#endif
    b->info = &nt_center;
    b++;
    makebox(b++, x + 64, y + wheelY, 192, 96, 1, 0, drawColourwheel);
    makebox(b++, x + 266, y + wheelY, 30, 96, 2, 0, drawColourslide);
    return b - start;
}

/**
 * Draws the frame of the colour picker.
 * @behavior Queues one framed box, placed lower in the EU build.
 */
void mapmakercolourPageDraw(void) {
#ifdef VERSION_EU
    zoomboxDraw(54, 66, 313, 219, 10368, 0x7f7f7f7f);
#else
    zoomboxDraw(54, 50, 313, 171, 10368, 0x7f7f7f7f);
#endif
}

int joyNewBut(int);
float sqrtf(float x);
float atan2f(float y, float x);
void mmClampMouse(int *rect);

/**
 * Lets the player mix a light colour.
 * @behavior Button 0x10 saves the colour to the selected palette slot and closes the page. Holding
 *     0x40 after pressing it on the wheel or slider drags hue and saturation or volume. Rebuilds
 *     the boxes.
 * @param page colour page, whose id is the box under the cursor
 * @note The mouse is pulled back onto the wheel rim when a drag leaves the circle.
 */
void mapmakercolourPageTick(ColourPage *page) {
#ifdef VERSION_EU
    enum { wheelY = 71 };
#else
    enum { wheelY = 55 };
#endif
    if (joyNewBut(0) & 0x10) {
        editflags &= ~0xc0000;
        custompalette[curlightcol & 15] = hsv2col(lighthue, lightsaturation, lightvolume);
        front->numpages--;
        return;
    }
    if (joyNewBut(0) & 0x40) {
        editflags &= ~0xc0000;
        if (page->id == 1) editflags |= 0x40000;
        else if (page->id == 2) editflags |= 0x80000;
    }
    if (joyBut(0) & 0x40) {
        if (editflags & 0x40000) {
            float x = front->mouse_x * (1.0f / 65536.0f) - 160.0f;
            float y = (front->mouse_y * (1.0f / 65536.0f) - (wheelY + 48.0f)) * 2.0f;
            float sat = sqrtf(x * x + y * y) / 92.0f;
            if (sat > 1.0f) {
                int angle;
                sat = 1.0f;
                angle = (int)((lighthue * 3.1415927f / 180.0f) * 325.9493f + 0.5f);
                front->mouse_x = (int)(g_SinTable[(angle + 512) & 2047] * 0.99f * 92.0f + 160.0f) << 16;
                front->mouse_y = (int)((wheelY + 48.0f) - g_SinTable[angle & 2047] * 0.99f * 46.0f) << 16;
            }
            lighthue = (atan2f(y, -x) + 3.1415927f) * 180.0f / 3.1415927f;
            lightsaturation = sat;
        } else if (editflags & 0x80000) {
            int bounds[4];
            bounds[0] = wheelY << 16;
            bounds[1] = (wheelY + 96) << 16;
            bounds[2] = 266 << 16;
            bounds[3] = 296 << 16;
            mmClampMouse(bounds);
            lightvolume = 1.0f - ((front->mouse_y >> 16) - (wheelY + 1)) / 96.0f;
            if (lightvolume < 0.0f) lightvolume = 0.0f;
            if (lightvolume > 1.0f) lightvolume = 1.0f;
        }
    }
    page->count = makecolourdialog(page->boxes);
}

void mmDrawLine(int, int, int, int, int);
void mmDrawTile(int, int, Tile *, int, Brick *);
int floatMul(int, int);
int floatDiv(int, int);

/**
 * Draws one tile choice as a small plan on a grid.
 * @behavior Temporarily replaces the map scale and empties mapobjects, draws the background, grid
 *     and tile, then restores them. The hovered choice is drawn in the placement colour.
 * @param b box whose id is 200 plus the tile index
 * @note Register pins keep the original allocation.
 */
void drawSelectbrick(ColourBox *b) {
    int scale[4];
    Brick obj;
    Brick *saved;
    register int bid = b->id;
    int selected[1];
    int flag = *(unsigned short *)(front->pages + front->numpages * 16 - 12) == bid;
    register int id = bid - 200;
    register int x, y;
    int w, h, i;
    register int old = scale_mtowx;
    scale[0] = old;
    selected[0] = flag;
    scale[1] = scale_mtowy;
    scale[2] = scale_wtomx;
    scale[3] = scale_wtomy;
    scale_mtowx = 32768;
    scale_mtowy = 16384;
    scale_wtomx = floatDiv(65536, scale_mtowx);
    scale_wtomy = floatDiv(65536, scale_mtowy);
    saved = mapobjects;
    mapobjects = 0;
    dlFillRectangle(b->x, b->y, b->x + b->w, b->y + b->h, 0x0a0a1480);
    {
        int off = floatMul((b->x - w_x) << 16, scale_wtomx);
        register int mx = m_x;
        x = mx + off;
    }
    {
        int off = floatMul((b->y - w_y) << 16, scale_wtomy);
        register int my = m_y;
        y = my + off;
    }
    {
        register int sel = selected[0];
        if (sel) {
            x -= 10;
            y -= 4;
        }
    }
    {
        register Tile *t __asm__("$5") = tiles[id];
        w = t->w;
        h = t->h;
    }
    {
        register int limit __asm__("$6") = 2, min __asm__("$7") = 3;
        if (w <= limit)
            w = min;
        if (h <= limit)
            h = min;
    }
    w <<= 21;
    h <<= 21;
    {
        register int bound __asm__("$22") = x + w;
        i = x;
        if (x <= x + w)
            do {
                mmDrawLine(i, y, i, y + h, 0x64003f);
                i += 0x200000;
            } while (i <= bound);
        i = y;
        if (y <= y + h)
            do {
                mmDrawLine(x, i, x + w, i, 0x64003f);
                i += 0x200000;
            } while (i <= y + h);
    }
    obj.level = editlevel;
    {
        register int sel __asm__("$2") = selected[0];
        mmDrawTile(x, y, tiles[id], sel * 2, &obj);
    }
    mapobjects = saved;
    scale_mtowx = scale[0];
    scale_mtowy = scale[1];
    scale_wtomx = scale[2];
    scale_wtomy = scale[3];
}

/**
 * Draws one palette swatch.
 * @behavior Fills the box with its palette colour, with a bright surround for the selected slot.
 * @param b box whose id is 64 plus the palette slot
 */
void drawColourbox(ColourBox *b) {
    if (curlightcol == b->id - 64) {
        dlFillRectangle(b->x - 2, b->y - 1, b->x + b->w + 2, b->y + b->h + 1, 0x7f7f7f80);
    }
    dlFillRectangle(b->x, b->y, b->x + b->w, b->y + b->h, custompalette[b->id - 64]);
}


#ifdef VERSION_US_1_1


#define DIALOG_TEXT(id, text) (text)
#define DIALOG_NAME(name) (name)
#else

#define DIALOG_TEXT(id, text) ((char *)languages[cur_language][id])
#define DIALOG_NAME(name) DIALOG_TEXT(name, 0)
#endif


/* Keep the minimum tile width in a3 while s0 receives the scaled width. */
#define DIALOG_PIN(op, args) ".macro " #op " " #args "\n.purgem " #op "\n"
__asm__(".macro dialogWidth\n"
        DIALOG_PIN(li, dst imm)
        ".ifc \\dst-\\imm,$16-48\nli $7,\\imm\n"
        ".else\nli \\dst,\\imm\ndialogWidth\n.endif\n.endm\n.endm\ndialogWidth\n"
        ".macro dialogScale\n"
        DIALOG_PIN(slt, dst lhs rhs)
        "slt \\dst,\\lhs,\\rhs\n.ifc \\dst-\\lhs-\\rhs,$5-$5-$2\n"
        DIALOG_PIN(sll, tmp width shift)
        DIALOG_PIN(movn, result scaled test)
        "sll \\result,\\width,\\shift\nmovz \\result,$7,\\test\n.endm\n.endm\n"
        ".else\ndialogScale\n.endif\n.endm\n.endm\ndialogScale\n");

/* The next page button uses a0 for the callback base before passing the box. */
__asm__(DIALOG_PIN(mult, args:vararg) "mult \\args\n"
        DIALOG_PIN(lui, base hi)
        DIALOG_PIN(li, x left)
        DIALOG_PIN(daddu, box:vararg)
        DIALOG_PIN(srl, arg src shift)
        DIALOG_PIN(addiu, draw reg lo)
        "lui $4,\\hi\nli $3,\\left\naddiu \\draw,$4,\\lo\n"
        "daddu \\box\nsrl \\arg,$3,\\shift\n"
        "dialogNext\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n");
/* Schedule the colour callback base in the branch slot. Keep the row
   shifted until makebox needs its signed coordinate in a2. */
__asm__(".macro dialogRow\n"
        DIALOG_PIN(lui, base hi)
        ".ifc \\hi,%hi(drawColourbox)\n"
        DIALOG_PIN(sll, row y bits)
        DIALOG_PIN(li, column:vararg)
        "li \\column\nsll \\row,\\y,\\bits\n"
        DIALOG_PIN(sra, dst src shift)
        "lui \\base,\\hi\n"
        DIALOG_PIN(sra, xpos:vararg)
        "sra \\xpos\n"
        DIALOG_PIN(daddu, arg saved zero)
        "sra \\arg,\\saved,\\shift\n"
#ifdef VERSION_US_1_1
        "dialogAddress $7\n"
#endif
        "dialogLights\n.endm\n.endm\n.endm\n.endm\n.endm\n"
        ".else\nlui \\base,\\hi\ndialogRow\n.endif\n.endm\n.endm\n");
/* In the early build the direct strings and callbacks each use the
   next argument register for their address pair. */
#ifdef VERSION_US_1_1
__asm__(".macro dialogNext\n"
        DIALOG_PIN(lui, text highText)
        DIALOG_PIN(lui, style highStyle)
        DIALOG_PIN(addiu, label t lowText)
        DIALOG_PIN(addiu, info s lowStyle)
        "lui $5,\\highText\nlui $6,\\highStyle\n"
        "addiu \\label,$5,\\lowText\naddiu \\info,$6,\\lowStyle\n"
        "dialogRow\n.endm\n.endm\n.endm\n.endm\n.endm\n"
        ".macro dialogAddress reg\n"
        DIALOG_PIN(lui, base hi)
        "lui \\reg,\\hi\n"
        DIALOG_PIN(addiu, dest old lo)
        "addiu \\dest,\\reg,\\lo\n.endm\n.endm\n.endm\n");
#else
__asm__(".macro dialogNext\ndialogRow\n.endm\n");
#endif

/* Rotate the light list initializers through the makebox delay slot. */
__asm__(".macro dialogLights\n"
        DIALOG_PIN(daddu, dst lhs rhs)
        ".ifc \\dst-\\lhs,$21-$0\n"
        "li $22,306<<16\n"
#ifdef VERSION_US_1_1
        "dialogAddress $8\n"
#else
        DIALOG_PIN(daddu, box:vararg)
        "daddu \\box\n.endm\n"
#endif
        "dialogLightY\n.else\ndaddu \\dst,\\lhs,\\rhs\ndialogLights\n.endif\n.endm\n.endm\n"
        ".macro dialogLightY\n"
        DIALOG_PIN(li, reg value)
#ifdef VERSION_US_1_1
        ".ifc \\reg,$18\n"
#else
        ".ifc \\reg,$17\n"
#endif
        "daddu $21,$0,$0\n"
        DIALOG_PIN(li, x pos)
        "li \\reg,\\value\n.endm\n"
        ".else\nli \\reg,\\value\ndialogLightY\n.endif\n.endm\n.endm\n");
#undef DIALOG_PIN

/**
 * Lays out the main editor dialog for the current edit mode.
 * @behavior Writes the three mode tabs and two button hints, then up to 16 tile choices and a next
 *     page button (mode 0), or the palette, reset button and light types (mode 2).
 * @param page dialog page, whose id is the box under the cursor
 * @param b output box array
 * @return number of boxes written
 * @note The assembler macros above keep the original instruction schedule.
 */
int makedialog(ColourPage *page, NtBox *b) {
    NtBox *start = b;
    int i, x, n;
    NtBox *next;
    int tabs = 3;
#ifdef VERSION_EU
    enum { top = 66 };
#else
    enum { top = 50 };
#endif
    int tabY = top - 23;
    int step = 550 / tabs;
    int tabW = step - 10;
    int tabH = 15;
    for (i = 0, x = 50; i < 3; i++, x += step) {
        makebox(b, x, tabY, tabW, tabH, i + 10, 0, drawNeattext);
        b->text = DIALOG_NAME(editmode_desc[i]);
        b->info = editmode == i ? &nt_editmodeon : &nt_editmodeoff;
        b++;
    }
    makebox(b, (unsigned short)window.xc - 80, top + 132, 0, 12, 0, 1, drawNeattext);
    b->text = page->id - 64 == curlightcol ? DIALOG_TEXT(874, "^2 Edit Color") : DIALOG_TEXT(875, "^2 Select");
    b->info = &nt_center;
    b++;
    makebox(b, (unsigned short)window.xc + 80, top + 132, 0, 12, 0, 1, drawNeattext);
    b->text = DIALOG_TEXT(891, "^3 Exit");
    b->info = &nt_center;
    b++;
    switch (editmode) {
    case 0: {
        int order[] = {2, 0, 4, 1, 7, 3, 20, 9, 15, 5, 18, 17, 12, 11, 13, 19, 10, 14, 8, 6, 16};
        int x = 50;
        int y = top;
        int dx = 10, dy = 5;
        int left = 50;
        int tileRows = 4, rowHeight = 29;
        n = 4;
        for (i = firsttile; i < numtiles && i - firsttile < 16; i++) {
            int id = order[i];
            int width = tiles[id]->w;
            int min = 3, w;
#ifdef VERSION_US_1_1
            register int h __asm__("$20");
#else
            int h;
#endif
            if (width > min) w = width * 16;
            else w = 48;
            h = w >> 1;
            makebox(b, x, y, w, h, id < numtiles ? id + 200 : 0, id >= numtiles,
                    id < numtiles ? (void (*)(NtBox *))drawSelectbrick : 0);
            next = b + 1;
            b = next;
            if (i % n == 3) {
#ifdef VERSION_US_1_1
                register int advance __asm__("$2") = h + dy;
                x = 50;
                y += advance;
#else
                x = 50;
                y += h + dy;
#endif
            } else {
                x += w + dx;
            }
        }
        makebox(b, left, top + tileRows * rowHeight, 222, 12, 5, 0, drawNeattext);
        b->text = DIALOG_TEXT(876, "^1 NEXT PAGE");
        b->info = &nt_nextpage;
        b++;
        break;
    }
    case 1:
        break;
    case 2: {
        int listX, listY = top;
#ifdef VERSION_US_1_1
        register int i __asm__("$18");
#endif
        n = 0;
        i = top;
        next = b + 1;
        do {
#ifdef VERSION_US_1_1
            register int row __asm__("$20") = i << 16;
#else
            register int row __asm__("$19") = i << 16;
#endif
            x = 50;
            goto drawCell;
            do {
                next = b + 1;
            drawCell:
                makebox(b, x, row >> 16, 40, 20, 64 + n, 0, (void (*)(NtBox *))drawColourbox);
                x += 48;
                b = next;
                n++;
            } while (x < 242);
            i += 24;
            next = b + 1;
        } while (i < top + 96);
        listX = 306;
        makebox(b, 50, top + 100, 192, 12, 2, 0, drawNeattext);
        b->text = DIALOG_TEXT(877, "RESET PALETTE");
        b->info = &nt_nextpage;
        b = next;
        makebox(b, 306, listY, 280, 110, 0, 1, drawNeattext);
        b->text = 0;
        b->info = &nt_listbg;
        b++;
        for (n = 0, i = top; n < 11; n++, i += 10) {
            makebox(b, listX, i, 280, 10, n + 100, 0, drawNeattext);
            b->text = DIALOG_NAME(lighttypes[n].name);
            b->info = lighttype == lighttypes[n].type ? &nt_liston : &nt_listoff;
            b++;
        }
        break;
    }
    }
    return b - start;
}
#undef DIALOG_NAME
#undef DIALOG_TEXT
#ifdef VERSION_US_1_1
char mainSpecial[16] __attribute__((section(".rodata"))) = "BagTag Bag";
char mainOther[16] __attribute__((section(".rodata"))) = "KnockOut Bags";
#endif

#ifdef VERSION_US_1_1


#define ZT_MSG(n, s) ((int)(s))
#define ZT_ITEMNAME(d) ((int)(d).name)
#else

#define ZT_MSG(n, s) (languages[cur_language][n])
#define ZT_ITEMNAME(d) (languages[cur_language][(d).name_id])
#endif



void guiHGradient(int, int, int, int, int, int, int);
int mmItemCount(int type);
char *vafmt(char *, ...);
#ifdef VERSION_EU
#define MAIN_Y(y) ((y) + 16)
#else
#define MAIN_Y(y) (y)
#endif
#define COUNT_LABEL(n) ((n) ? vafmt("%d", (n)) : "-")
#define SUMMARY_TEXT(x,y,s) textOutline(x, y, (char *)(s), menuitem_fgcol, menuitem_bgcol)

/* Keep the EE compiler's argument order for the two offset counts. */
#define SUMMARY_OFFSET_COUNT(s, y)                                                                           \
    {                                                                                                        \
        register int w = textWidth(s) - 48;                                                    \
        register int edge __asm__("$3") = 198;                                                               \
        __asm__("" : "+r"(w), "+r"(edge));                                                                   \
        {                                                                                                    \
            register int fc = menuitem_fgcol;                                                  \
            __asm__("" : "+r"(fc), "+r"(edge), "+r"(w));                                                     \
            {                                                                                                \
                register char *str = s;                                                        \
                __asm__("" : "+r"(str), "+r"(w) : : "memory");                                               \
                {                                                                                            \
                    register int bc = menuitem_bgcol;                                          \
                    __asm__("" : "+r"(bc));                                                                  \
                    {                                                                                        \
                        register int x = edge - w;                                             \
                        __asm__("" : "+r"(x) : "r"(bc) : "$5");                                              \
                        textOutline(x, (y), str, fc, bc);                                                    \
                    }                                                                                        \
                }                                                                                            \
            }                                                                                                \
        }                                                                                                    \
    }

/**
 * Draws the dialog frame and, in item mode, a summary of the items on the map.
 * @behavior Draws the frame, dimmed when not on top, and in mode 1 the counts of starts, drops,
 *     weapons, health, armour and special items.
 * @param page page being drawn
 * @note Layout offsets differ in the EU build.
 */
void mapmakermainPageDraw(void *page) {
    int top = (((int)page - front->pages) >> 4) == front->numpages - 1;
    zoomboxDraw(46, MAIN_Y(25), 593, MAIN_Y(198), 10340, top ? 0x7f7f7f7f : 0x1f1f1f7f);
    if (editmode == 1) {
        int fg = menuitem_fgcol, bg = menuitem_bgcol;
        int old = textSelect(menuitem_bigfont);
        int y, i, n;
        char *s;
#ifdef VERSION_US_1_1
        int *team;
        char **row;
#endif
        textOutline(66, MAIN_Y(50), (char *)ZT_MSG(879, "Starts"), fg, bg);
        textOutline(198, MAIN_Y(50), (char *)ZT_MSG(880, "Bases"), fg, bg);
        textOutline(320, MAIN_Y(50), (char *)ZT_MSG(881, "Weapons"), fg, bg);
        textSelect(menuitem_normalfont);
#ifdef VERSION_US_1_1
        {
            int (*teams)[2] = teamRows;
            StartLabel *start = disp_padactstart;
            row = &start->text;
            team = &teams[0][1];
        }
#endif
        for (i = 0, y = MAIN_Y(71); i < 5;) {
#ifdef VERSION_US_1_1
            if (i > 0) guiHGradient(66, y + 1, 262, y + 11, *team, 128, 0);
#else
            if (i > 0) guiHGradient(66, y + 1, 262, y + 11, teamRows[i][1], 128, 0);
#endif
            n = mmItemCount(i);
            s = COUNT_LABEL(n);
#ifdef VERSION_US_1_1
            SUMMARY_TEXT(66, y, *row);
#else
            if ((int)disp_padactstart[i].text < 1246)
                SUMMARY_TEXT(66, y, languages[cur_language][(int)disp_padactstart[i].text]);
            else
                SUMMARY_TEXT(66, y, disp_padactstart[i].text);
#endif
            {
                int w = textWidth(s);
#ifdef VERSION_US_1_1
                int edge = 198;
                {
                    int left = edge - w;
                    SUMMARY_TEXT(left, y, s);
                }
#else
                register int edge __asm__("$5") = 198;
                SUMMARY_TEXT(edge - w, y, s);
#endif
            }
            n = mmItemCount(i + 9);
            s = COUNT_LABEL(n);
            SUMMARY_TEXT(336, y, ZT_ITEMNAME(itemdefs[i + 9]));
            {
                int w = textWidth(s);
                register int edge __asm__("$3") = 570;
                SUMMARY_TEXT(edge - w, y, s);
            }
            if (i > 0) {
                n = mmItemCount(i + 4) ? 18 : 19;
                guiDrawImage(n, 230.0f, y + 2, n == 18 ? 0x800080 : 0x80000080);
            }
#ifdef VERSION_US_1_1
            row += 2;
            team += 2;
#endif
            ++i;
            y += 1 + ((fontflags & 1) ? curfont->h >> 1 : curfont->h);
        }
        n = mmItemCount(16) + mmItemCount(17);
        SUMMARY_TEXT(66, MAIN_Y(145), ZT_MSG(882, "Health"));
        s = COUNT_LABEL(n);
        SUMMARY_OFFSET_COUNT(s, MAIN_Y(145));
        n = mmItemCount(18) + mmItemCount(19);
        SUMMARY_TEXT(66, MAIN_Y(159), ZT_MSG(883, "Armor"));
        s = COUNT_LABEL(n);
        SUMMARY_OFFSET_COUNT(s, MAIN_Y(159));
        n = mmItemCount(14);
        SUMMARY_TEXT(320, MAIN_Y(145), ZT_MSG(884, mainSpecial));
        n = n > 0 ? 18 : 19;
        guiDrawImage(n, 554.0f, MAIN_Y(147), n == 18 ? 0x800080 : 0x80000080);
        n = mmItemCount(15);
        SUMMARY_TEXT(320, MAIN_Y(159), ZT_MSG(885, mainOther));
        s = COUNT_LABEL(n);
        {
            int w = textWidth(s);
#ifdef VERSION_US_1_1
            register int edge __asm__("$3") = 570;
#else
            register int edge __asm__("$5") = 570;
#endif
            SUMMARY_TEXT(edge - w, MAIN_Y(159), s);
        }
        textSelect(old);
    }
}

int dlSetZB(int zb);
void zoomtileGfx(void);
/**
 * Finishes drawing the main dialog over its boxes.
 * @behavior Draws the two arrows, the tile preview in mode 0 and a shade over the frame when the
 *     page is not on top.
 * @param page page being drawn
 */
void mapmakermainPageDrawAfter(void *page) {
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

/**
 * Flips between the two pages of tile choices.
 * @behavior Toggles firsttile between 0 and 16.
 */
void cycleTilePage(void) {
    if (firsttile < 16) {
        firsttile = 16;
    } else if (firsttile == 16) {
        firsttile = 0;
    }
}


void zoomtileTick(void);
void *mmNewTile(int, int, int, int, int);
void frontPageSet(int, void *);
void joyClearAll(int);

/**
 * Runs the main editor dialog.
 * @behavior 0x10 closes it, 0x2000 and 0x8000 change mode and 0x20 the tile page. Confirm picks a
 *     tab, a tile to hold, a palette slot or a light type, or resets the palette, then the boxes
 *     are rebuilt.
 * @param page dialog page, whose id is the box under the cursor
 * @note Confirming the already selected palette slot opens the colour picker.
 */
void mapmakermainPageTick(ColourPage *page) {
    if (joyNewBut(0) & 0x10) {
out:
        exitDialogs();
        return;
    }
#ifdef VERSION_EU
    pagemargins[0] = 43 << 16;
    pagemargins[1] = 212 << 16;
#else
    pagemargins[0] = 27 << 16;
    pagemargins[1] = 196 << 16;
#endif
    pagemargins[2] = 50 << 16;
    pagemargins[3] = 589 << 16;
    if (joyNewBut(0) & 0x2000) {
        register int m __asm__("$3");
        m = editmode + 1;
        m %= 3;
        editmode = m;
    } else if (joyNewBut(0) & 0x8000) {
        register int m;
        m = --editmode;
        if (m < 0) {
            m = 2;
            editmode = m;
        }
    } else if (joyNewBut(0) & 0x20) cycleTilePage();
    if (!editmode) {
        int tile = *(unsigned short *)(front->pages + front->numpages * 16 - 12) - 200;
        if ((unsigned)tile < 21) {
            zoomtiledist = zoomtileSizeToDist(tile);
            zoomtileflags = 4;
            rotateMiniTile();
        }
        if (tile != zoomtilenum) {
            zoomtilenum = tile;
#ifdef VERSION_EU
            zoomtileWindow(449, 119, 282);
            zoomtileWindowDest(449, 119, 387, 6);
#else
            zoomtileWindow(449, 103, 282);
            zoomtileWindowDest(449, 103, 387, 7);
#endif
        }
        zoomtileobj = 0;
        zoomtileWindowTick();
        zoomtileTick();
    } else zoomtilenum = -1;
    if (joyNewBut(0) & 0x40) {
        int id = page->id;
        switch (id) {
        case 2: *(MmPalette *)custompalette = lightpalette; break;
        case 5: cycleTilePage(); break;
        default:
            if ((unsigned)(id - 10) < 3) editmode = id - 10;
            else if ((unsigned)(id - 200) < numtiles) {
                int n = id - 200;
                usedobj = mmNewTile(n, -(tiles[n]->w << 20), -(tiles[n]->h << 20), 0, 0);
                goto out;
            } else if ((unsigned)(id - 64) < 16) {
                if (curlightcol == id - 64) {
                    frontPageSet(1, &mapmakercolour_page);
                    joyClearAll(0);
                    return;
                }
                mmSetLightFromRGB(custompalette[id - 64]);
                curlightcol = page->id - 64;
            } else if ((unsigned)(id - 100) < 11) lighttype = lighttypes[id - 100].type;
        }
    }
    page->count = makedialog(page, page->boxes);
}




void frontPageSet(int idx, void *pd);
void mmPushCursorPos(void);
/**
 * Opens the main editor dialog.
 * @behavior Sets editflags bit 0x80, shows the page, saves the map cursor and resets the preview
 *     spin and angles.
 */
void mmStartMainDialog(void) {
    editflags |= 0x80;
    frontPageSet(0, &mapmakermain_page);
    front->joyflags |= 3;
    cursorstackpos = 0;
    mmPushCursorPos();
    tilerotyinc = 0.3f;
    lastrotydir = 1.0f;
    zoomtilenum = -1;
    zoomtiletilt = 25.0f;
    zoomtileroty = 0.0f;
}

void mmDrawPad(int x, int y);
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon);
void padactPageDraw(void *page);
int dlSetZB(int zb);
void zoomtileGfx(void);
/**
 * Draws the zoomed tile view where items are put on pads.
 * @behavior Draws the frame and preview, the button help while no sub page is open, the name of
 *     the aimed item and the pad item wheel.
 * @param page page being drawn
 */
void zoomtilePageDraw(void *page) {
    SpiItem *it;
    dlSetZB(0);
    zoomboxDraw(zoomtilewcx - zoomtileww / 2, zoomtilewcy - zoomtilewh / 2, zoomtilewcx + zoomtileww / 2,
                zoomtilewcy + zoomtilewh / 2, 10368, 0x7f7f7f7f);
    zoomtileGfx();
    if (front->numpages < 2) {
        button_text[0] = 0;
        if (padactcuritem == 1) {
            button_text[1] = ZT_MSG(886, "Clear");
        } else {
            button_text[1] = ZT_MSG(887, "Place");
        }
        button_text[2] = ZT_MSG(888, "Exit");
        if (aimpadinfo && objFindItem(zoomtileobj, *aimpadinfo[0], -1)) {
            button_text[3] = ZT_MSG(889, "Copy");
        } else {
            button_text[3] = 0;
        }
        mmDrawPad(w_x + w_w - 128, 40);
    }
    if (aimpadinfo) {
        it = objFindItem(zoomtileobj, *aimpadinfo[0], -1);
        if (it && it->type < 20) {
#ifdef VERSION_EU
            mmDrawPopup((char *)ZT_ITEMNAME(itemdefs[it->type]), 40, 228, 430, 248, 10303, 0, 0);
#else
            mmDrawPopup((char *)ZT_ITEMNAME(itemdefs[it->type]), 40, 196, 430, 216, 10303, 0, 0);
#endif
        }
    }
    padactPageDraw(page);
}

void exitDialogs(void);
void zoomtileWindowTick(void);
void zoomtileTick(void);
void padactPageTick(ZPage *);
/**
 * Runs the zoomed tile view.
 * @behavior 0x10 remembers the wheel item and leaves. Otherwise animates the preview and, once it
 *     has arrived and the page is on top, handles rotation, pad aiming and the item wheel.
 * @param page page of the view
 */
void zoomtilePageTick(ZPage *page) {
    int top = (page - (ZPage *)front->pages) == front->numpages - 1;
    if (top) {
        front->joyflags |= 2;
    }
    if (joyNewBut(0) & 0x10) {
        page->pageptr[4] = padactcuritem;
        exitDialogs();
        return;
    }
    if (zoomdestframes == 0 && top) {
        pagemargins[0] = (zoomtilewcy - zoomtilewh / 2) << 16;
        pagemargins[1] = (zoomtilewcy + zoomtilewh / 2) << 16;
        pagemargins[2] = (zoomtilewcx - zoomtileww / 2) << 16;
        pagemargins[3] = (zoomtilewcx + zoomtileww / 2) << 16;
        rotateMiniTile();
    }
    zoomtileWindowTick();
    zoomtileTick();
    if (zoomdestframes != 0 || !top) {
        return;
    }
    findHighlightPad();
    padactPageTick(page);
}


void zoomtileWindow(int x, int y, int w);
float zoomtileSizeToDist(int n);
void zoomtileWindowDest(int x, int y, int w, int frames);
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
/**
 * Zooms in on a placed tile so items can be put on its pads.
 * @behavior Opens the view, saves the cursor, prepares the pad markers, starts the window
 *     animation from the tile's map orientation and clears editflags bit 0x2000.
 * @param o tile object to show, MUST NOT be null
 * @note The window positions and frame count differ in the EU build.
 */
void mmStartZoomTileView(ZtObj *o) {
    float rot;
    zoomtileobj = (void *)o;
    zoomtilenum = o->tile - tileset1;
    frontPageSet(0, &zoomtile_page);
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
    mmMakepadinfo(zoomtilenum);
    editflags &= ~0x2000;
}
/**
 * Gives the player the default light palette.
 * @behavior Copies lightpalette over custompalette.
 */
void mmDialogsMake(void) {
    *(MmPalette *)custompalette = lightpalette;
}
/**
 * Puts the dialogs in their starting state for a new editor session.
 * @behavior Selects palette slot 4, the first tile page and light type and phase 0, loads that
 *     colour into the picker and empties the cursor stack.
 */
void mmDialogsReset(void) {
    curlightcol = 4;
    firsttile = 0;
    lighttype = 0;
    lightphase = 0;
    mmSetLightFromRGB(custompalette[4]);
    cursorstackpos = 0;
}

/* Editor state in .sdata. These follow the functions so that the string literals come first. */
CursorType mmcursor = 0;
u8 lighttype = 0;
u8 lightphase = 0;
float lighthue = 0;
float lightsaturation = 0;
float lightvolume = 0;
int zoomtileflags = 0;
void *zoomtileobj = 0;
int zoomtilenum = 0;
float zoomtiledist = 0;
float zoomtileroty = 0;
float zoomtiletilt = 0;
int **aimpadinfo = 0;
int curlightcol = 0;
void *circleprop = 0;
