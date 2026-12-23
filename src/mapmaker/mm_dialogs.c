#include "../../include/mm_dialogs_layout.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_dialogs.c. */

typedef enum { CursorDefault = 16 } CursorType;
extern CursorType mmcursor;

typedef struct {
    CursorType type;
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
/* The cursor and pad icon switches emit jump tables at 0 and 0x90. */
/* The last two words, 570.0f and 0.3f, are the constants mapmakermain_pageDrawAfter and mmStartMainDialog load; the compiler emits them there. */
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sdata.s\"");
#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sbss.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/bss.s\"");

/**
 * Stores a colour in the custom palette slot of the selected light colour.
 *
 * @param col Packed RGBA colour to store.
 */
void mmDialogsSetCurLightCol(int col) {
    custompalette[curlightcol & 0xf] = col;
}

/**
 * Reads the colour in the custom palette slot of the selected light colour.
 *
 * @return Packed RGBA colour of the selected slot.
 */
int mmDialogsGetCurLightColRGB(void) {
    return custompalette[curlightcol & 0xf];
}

typedef struct { int flags; int col; int bgcol; } NtInfo;
typedef struct { unsigned short x, y, w, h; int unk8, unkc; char *text; NtInfo *info; } NtBox;
typedef struct { int unk0[3]; int h; } NtFont;
typedef struct { int x0, x1, xc, w, hw, y0, y1, yc, h, hh; } NtWindow;
extern NtWindow window;
extern NtFont *curfont;
extern unsigned char fontflags;
extern int menuitem_bigfont, menuitem_normalfont;
int textSelect(int f);
int textWidth(char *s);
void textOutline(int x, int y, char *s, int col, int col2);
int dlSetDitherMatrix(int m);
/**
 * Draws one text box of a mapmaker dialog. Fills the background if the style has one, then draws
 * the outlined text, centred when the style asks for it.
 *
 * @param b Text box with position, size, text and style.
 * @note Quirk: the style flags are 1 centre, 2 big font and 4 greyed out. The previous font is
 *     restored after drawing.
 */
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
/**
 * Closes the mapmaker dialog stack. Clears the pages, drops the dialog edit flag and restores the
 * saved cursor position.
 */
void exitDialogs(void) {
    front->joyflags = 0;
    front->numpages = 0;
    editflags &= ~0x80;
    front->joyflags = 3;
    mmPopCursorPos();
}
/**
 * Centres the dialog mouse in the window and fills the whole cursor stack with that position and
 * the default cursor.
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
 * Saves the current mouse position and cursor type on the cursor stack and loads the entry above
 * it. Does nothing when the stack is full.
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
 * Saves the current mouse position into the top slot, steps down the stack and restores the
 * position and cursor type found there. Does nothing on an empty stack.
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

typedef struct {
    unsigned short x, y, w, h, id, flags;
    void (*draw)(NtBox *);
} CursorBox;
extern unsigned char flashalpha;
void guiDrawImage(int img, float x, float y, int col);
void dlSetBlend(int blend);
void dlDrawLine(int x1, int y1, int x2, int y2, int col);
void draw_colourwheel(NtBox *box);
void draw_colourslide(NtBox *box);

/**
 * Draws the dialog cursor and a flashing frame around the hovered box. The cursor image is offset
 * by a hotspot that depends on the cursor type.
 *
 * @param box Box under the cursor, or null for none.
 * @note Quirk: the frame is skipped for the colour wheel and slider boxes. The blend mode number
 *     differs in the early US build.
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
        if (box && !(box->flags & 1) && box->draw != draw_colourwheel && box->draw != draw_colourslide) {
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
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/rodata.0044_0090.s\"");

extern char tilefilenames[][64];
extern char tilepadfilenames[][64];
typedef struct {
    int *pad;
    void *prop;
    int state;
    float pos[3];
} PadInfo;

extern PadInfo padinfo[64];
extern int numpadinfo;
extern int **aimpadinfo;
void mm_setpadicon(int **z);
extern char zoomtileObFmt[];
extern char zoomtilePadFmt[];
void *memset(void *p, int c, unsigned int n);
int sprintf(char *s, const char *fmt, ...);
void preloadAddOb(char *name, int flag);
void preloadAddFile(char *name, int flag);
void propAddPreLoad(int n);
/**
 * Clears the pad info table and queues the tile models, tile pad files and icon props for loading.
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
/**
 * Builds the props for the 21 tile models, caches each tile pad block and loads the 12 icon
 * models. Also creates the aim circle prop.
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
 * Collects the item pads of one tile into the pad info table, up to 64 entries. Creates a marker
 * prop per entry and picks its icon. Clears the aim pad.
 *
 * @param n Tile index.
 */
void mm_makepadinfo(int n) {
    int *data = tilepaddata[n];
    int count = data[1];
    int *p = data + 3;
    int i;
    numpadinfo = 0;
    for (i = 0; i < count && numpadinfo < 64; i++, p += 7) {
        if (p[1] & 0x10) {
            padinfo[numpadinfo].pad = p;
            padinfo[numpadinfo].state = 0;
            if (!padinfo[numpadinfo].prop)
                padinfo[numpadinfo].prop = propNew(235, 0, 0, 0, 0);
            mm_setpadicon((int **)&padinfo[numpadinfo]);
            numpadinfo++;
        }
    }
    aimpadinfo = 0;
}

typedef struct { unsigned short unk0; unsigned short type; } SpiItem;
SpiItem *objFindItem(void *obj, int unk00, int type);
extern void *zoomtileobj_v __asm__("zoomtileobj");

/**
 * Chooses the marker icon for a pad from the type of the item placed on it and assigns that model
 * to the pad prop slot.
 *
 * @param z Pair of pointers, the pad data and the icon slot record.
 * @note Quirk: an empty pad uses icon 1.
 */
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
    *((MmPadIcon *)z[1])->slot = iconobs[icon];
}

/**
 * Sets the zoom tile window directly. The height keeps a fixed aspect ratio and any pending
 * animation is cancelled.
 *
 * @param x Centre x.
 * @param y Centre y.
 * @param w Width.
 * @note Quirk: the aspect ratio differs in the EU build, 256 over 640 against 224 over 640.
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
 * Starts an animation of the zoom tile window towards a target centre and width.
 *
 * @param x Target centre x.
 * @param y Target centre y.
 * @param w Target width.
 * @param frames Number of frames to take.
 */
void zoomtileWindowDest(int x, int y, int w, int frames) {
    zoomdestframes = frames;
    zoomtiledest[0] = x;
    zoomtiledest[1] = y;
    zoomtiledest[2] = w;
}
/**
 * Advances the window animation one frame by moving a fraction of the remaining distance and
 * updating the height.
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
 * Tells whether the window animation has finished.
 *
 * @return Nonzero when no animation frames remain.
 */
int zoomtileZoomed(void) {
    return zoomdestframes < 1;
}

/**
 * Picks a camera distance that frames a tile of the given footprint.
 *
 * @param type Tile index.
 * @return Camera distance, larger for bigger tiles.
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

extern int zoomtileflags, zoomtilenum, tickframenum;
extern float zoomtileroty, zoomtiletilt, zoomtiledist;
extern float flexcam[], g_SinTable[];
void matrixRotY(float *, float);
void matrixVecMul(float *, float *);

/**
 * Updates the rotating tile preview. Positions the tile prop and pad markers, spins the aimed
 * marker, places the aim circle and computes the preview camera from tilt and distance.
 *
 * @note Quirk: the volatile stores into the camera vector are needed to match the original code.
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
            int *pad = padinfo[i].pad;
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

extern ZoomPlayer *currentplayer;
void matrixVecMulAligned(float m[4][4], float v[4]);
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);

/**
 * Finds the pad marker nearest the mouse in screen space and stores it as the aimed pad. Projects
 * every marker with the current player matrices.
 *
 * @note Quirk: the vertical distance is doubled and a deeper marker only wins on a clear margin.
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
extern Tile tileset1[];
extern int editlevel;
extern unsigned char quickflash;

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
 * Draws the tile preview in its window. Draws each level of the tile, highlights the level being
 * edited, then draws the pad markers and aim circle in the placement view.
 *
 * @note Quirk: the blend mode numbers differ in the early US build. Register pins fix the compiler
 *     argument order.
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
    level = (zoomtileflags & 8) ? editlevel - ((int *)zoomtileobj_v)[5] : -1;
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
                    register int n __asm__("$3") = zoomtilenum;
                    register void *p __asm__("$2") = props[n];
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
extern float tilerotyinc, lastrotydir;

/**
 * Reads the sticks and buttons to rotate, tilt and zoom the preview tile. Clamps tilt to 45
 * degrees each way, wraps the yaw and keeps the distance between 1 and 50.
 *
 * @note Quirk: in spin mode a slow stick leaves a decaying automatic spin.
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
typedef struct { unsigned int col; int x, y; } GuiVtx;
extern float lighthue, lightsaturation, lightvolume;
unsigned int hsv2col(float h, float s, float v);
void dlDrawTriangleStrip(int *v, int count, int textured);
void dlFillRectangleFloat(int col, float x1, float y1, float x2, float y2);

/**
 * Draws the hue and saturation wheel as a triangle strip of 24 hue wedges and then the marker for
 * the current colour.
 *
 * @param b Box giving the wheel area.
 * @note Quirk: register pins fix the float register use and the strip is closed by copying the
 *     first vertices.
 */
void draw_colourwheel(NtBox *b) {
    int v[150], *p = v;
    int i;
    register int a __asm__("$2");
    register float pi __asm__("$f31") = 3.1415927f;
    float w = b->w / 2;
    register float halfTurn __asm__("$f30") = 180.0f;
    register float one __asm__("$f25") = 1.0f;
    float x = b->x + w;
    register float h __asm__("$f3") = b->h / 2;
    register float top __asm__("$f0") = b->y;
    float rx = w - 4.0f;
    register float y __asm__("$f24") = top + h;
    float ry = h - 2.0f;
    float hue = 0.0f;
    float co;
    register float si __asm__("$f21");
    register float scale __asm__("$f29") = 325.9493f;
    register float bias __asm__("$f28") = 0.5f;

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
        register float markerCos __asm__("$f12");
        register float markerSin __asm__("$f20");
        register float markerX __asm__("$f21");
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
 * Draws the brightness slider as a shaded strip in the current hue and a marker at the current
 * volume.
 *
 * @param b Box giving the slider area.
 */
void draw_colourslide(NtBox *b) {
    GuiVtx v[4];
    unsigned col = hsv2col(lighthue, lightsaturation, 1.0f);
    float x1, y1, x2, y2;
    register int w __asm__("$3") = b->w;
    register int right __asm__("$9") = b->x;
    register int bottom __asm__("$8") = b->y;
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
extern int w_x, w_y;
extern NtInfo nt_center;
void makebox(NtBox *box, short x, short y, short w, short h, unsigned short id,
             unsigned char flags, void (*draw)(NtBox *));
#ifdef VERSION_US_1_1
extern char colourBackText[];
__asm__(".globl colourBackText\n.set colourBackText, mmcursor - 0x68");
#else
extern int *languages[];
extern int cur_language;
#endif

/**
 * Builds the boxes of the colour picker page, a label, the wheel and the slider.
 *
 * @param b Output array of boxes.
 * @return Number of boxes written.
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
    makebox(b, 54, labelY, 260, 10, 0, 1, draw_neattext);
#ifdef VERSION_US_1_1
    b->text = colourBackText;
#else
    b->text = (char *)languages[cur_language][873];
#endif
    b->info = &nt_center;
    b++;
    makebox(b++, x + 64, y + wheelY, 192, 96, 1, 0, draw_colourwheel);
    makebox(b++, x + 266, y + wheelY, 30, 96, 2, 0, draw_colourslide);
    return b - start;
}

/**
 * Draws the frame of the colour picker page. The frame position differs in the EU build.
 */
void mapmakercolour_pageDraw(void) {
#ifdef VERSION_EU
    zoomboxDraw(54, 66, 313, 219, 10368, 0x7f7f7f7f);
#else
    zoomboxDraw(54, 50, 313, 171, 10368, 0x7f7f7f7f);
#endif
}

typedef struct {
    int unk;
    unsigned short id, pad;
    NtBox *boxes;
    int count;
} ColourPage;
int joyNewBut(int);
float sqrtf(float x);
float atan2f(float y, float x);
void mmClampMouse(int *rect);

/**
 * Runs the colour picker. A confirm press stores the colour and closes the page. Dragging picks
 * hue and saturation on the wheel or volume on the slider, then the boxes are rebuilt.
 *
 * @param page Page record holding the box array.
 * @note Quirk: the mouse is pulled back onto the wheel rim when it leaves the circle.
 */
void mapmakercolour_pageTick(ColourPage *page) {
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

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned short id;
} ColourBox;

typedef struct {
    int prefix[5];
    int level;
    int tail[10];
} Brick;
extern Brick *mapobjects;
extern int w_x, w_y, m_x, m_y;
extern int scale_mtowx, scale_mtowy, scale_wtomx, scale_wtomy;
void mmDrawLine(int, int, int, int, int);
void mmDrawTile(int, int, Tile *, int, Brick *);
int FMul(int, int);
int FDiv(int, int);

/**
 * Draws a tile choice in the tile list with its grid and preview. Temporarily swaps the map scale
 * and object list so the tile draws small and restores them after.
 *
 * @param b Box carrying the tile choice id, 200 plus the tile index.
 * @note Quirk: register pins fix the compiler allocation.
 */
void draw_selectbrick(ColourBox *b) {
    int scale[4];
    Brick obj;
    Brick *saved;
    register int bid __asm__("$8") = b->id;
    int selected[1];
    int flag = *(unsigned short *)(front->pages + front->numpages * 16 - 12) == bid;
    register int id __asm__("$17") = bid - 200;
    register int x __asm__("$19"), y __asm__("$18");
    int w, h, i;
    register int old __asm__("$9") = scale_mtowx;
    scale[0] = old;
    selected[0] = flag;
    scale[1] = scale_mtowy;
    scale[2] = scale_wtomx;
    scale[3] = scale_wtomy;
    scale_mtowx = 32768;
    scale_mtowy = 16384;
    scale_wtomx = FDiv(65536, scale_mtowx);
    scale_wtomy = FDiv(65536, scale_mtowy);
    saved = mapobjects;
    mapobjects = 0;
    dlFillRectangle(b->x, b->y, b->x + b->w, b->y + b->h, 0x0a0a1480);
    {
        int off = FMul((b->x - w_x) << 16, scale_wtomx);
        register int mx __asm__("$6") = m_x;
        x = mx + off;
    }
    {
        int off = FMul((b->y - w_y) << 16, scale_wtomy);
        register int my __asm__("$3") = m_y;
        y = my + off;
    }
    {
        register int sel __asm__("$6") = selected[0];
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
 * Draws one palette swatch and a bright frame if it is the selected slot.
 *
 * @param b Box whose id is 64 plus the palette slot.
 */
void draw_colourbox(ColourBox *b) {
    if (curlightcol == b->id - 64) {
        dlFillRectangle(b->x - 2, b->y - 1, b->x + b->w + 2, b->y + b->h + 1, 0x7f7f7f80);
    }
    dlFillRectangle(b->x, b->y, b->x + b->w, b->y + b->h, custompalette[b->id - 64]);
}

extern int editmode, numtiles;
extern NtInfo nt_liston, nt_listoff, nt_listbg, nt_editmodeon, nt_editmodeoff, nt_nextpage;
#ifdef VERSION_US_1_1
typedef struct { char *name; unsigned char type, pad[3]; } LightType;
extern char *editmode_desc[];
extern char dialogExit[];
__asm__(".set dialogExit, mmcursor - 0x60");
#define DIALOG_TEXT(id, text) (text)
#define DIALOG_NAME(name) (name)
#else
typedef struct { short name; unsigned char type, pad; } LightType;
extern short editmode_desc[];
#define DIALOG_TEXT(id, text) ((char *)languages[cur_language][id])
#define DIALOG_NAME(name) DIALOG_TEXT(name, 0)
#endif
extern LightType lighttypes[];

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
        ".ifc \\hi,%hi(draw_colourbox)\n"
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
 * Builds the boxes of the main mapmaker dialog for the current edit mode. Adds the mode tabs and
 * the buttons, then the tile choices, the palette and light type list.
 *
 * @param page Page record for the dialog.
 * @param b Output array of boxes.
 * @return Number of boxes written.
 * @note Quirk: the asm macros above pin registers so the compiler matches the original schedule.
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
        makebox(b, x, tabY, tabW, tabH, i + 10, 0, draw_neattext);
        b->text = DIALOG_NAME(editmode_desc[i]);
        b->info = editmode == i ? &nt_editmodeon : &nt_editmodeoff;
        b++;
    }
    makebox(b, (unsigned short)window.xc - 80, top + 132, 0, 12, 0, 1, draw_neattext);
    b->text = page->id - 64 == curlightcol ? DIALOG_TEXT(874, "^2 Edit Color") : DIALOG_TEXT(875, "^2 Select");
    b->info = &nt_center;
    b++;
    makebox(b, (unsigned short)window.xc + 80, top + 132, 0, 12, 0, 1, draw_neattext);
    b->text = DIALOG_TEXT(891, dialogExit);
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
                    id < numtiles ? (void (*)(NtBox *))draw_selectbrick : 0);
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
        makebox(b, left, top + tileRows * rowHeight, 222, 12, 5, 0, draw_neattext);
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
                makebox(b, x, row >> 16, 40, 20, 64 + n, 0, (void (*)(NtBox *))draw_colourbox);
                x += 48;
                b = next;
                n++;
            } while (x < 242);
            i += 24;
            next = b + 1;
        } while (i < top + 96);
        listX = 306;
        makebox(b, 50, top + 100, 192, 12, 2, 0, draw_neattext);
        b->text = DIALOG_TEXT(877, "RESET PALETTE");
        b->info = &nt_nextpage;
        b = next;
        makebox(b, 306, listY, 280, 110, 0, 1, draw_neattext);
        b->text = 0;
        b->info = &nt_listbg;
        b++;
        for (n = 0, i = top; n < 11; n++, i += 10) {
            makebox(b, listX, i, 280, 10, n + 100, 0, draw_neattext);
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
__asm__(".pushsection .rodata,\"a\",@progbits\n.balign 8\n.popsection");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/rodata.0178_0198.s\"");
#endif

#ifdef VERSION_US_1_1
typedef struct { char *name; int group; int pad2[2]; } ZtItemDef;
extern char zoomtileStrClear[], zoomtileStrPlace[], zoomtileStrExit[], zoomtileStrCopy[];
__asm__(
    ".globl zoomtileStrClear\n"
    ".set zoomtileStrClear, mmcursor - 0x20\n"
    ".globl zoomtileStrPlace\n"
    ".set zoomtileStrPlace, mmcursor - 0x18\n"
    ".globl zoomtileStrExit\n"
    ".set zoomtileStrExit, mmcursor - 0x10\n"
    ".globl zoomtileStrCopy\n"
    ".set zoomtileStrCopy, mmcursor - 0x8\n"
);
#define ZT_MSG(n, s) ((int)(s))
#define ZT_ITEMNAME(d) ((int)(d).name)
#else
typedef struct { short name_id; short pad; int group; int pad2[2]; } ZtItemDef;
#define ZT_MSG(n, s) (languages[cur_language][n])
#define ZT_ITEMNAME(d) (languages[cur_language][(d).name_id])
#endif
extern ZtItemDef itemdefs[];

extern int menuitem_fgcol, menuitem_bgcol;
extern int teamRows[][2];
__asm__(".set teamRows, teamdata - 8");
typedef struct { int value; char *text; } StartLabel;
extern StartLabel disp_padactstart[];
void guiHGradient(int, int, int, int, int, int, int);
int mmItemCount(int type);
char *vafmt(char *, ...);
extern char countFmt[], noCount[];
#ifdef VERSION_EU
#define MAIN_Y(y) ((y) + 16)
#else
#define MAIN_Y(y) (y)
#endif
#ifdef VERSION_US_1_1
extern char mainStarts[], mainDrops[], mainItems[], mainHealth[], mainArmour[], mainSpecial[], mainOther[];
__asm__(".set mainStarts, mmcursor - 88\n.set mainDrops, mmcursor - 80\n.set mainItems, mmcursor - 72\n"
        ".set countFmt, mmcursor - 64\n.set noCount, mmcursor - 56\n"
        ".set mainHealth, mmcursor - 48\n.set mainArmour, mmcursor - 40");
__asm__(".set mainSpecial, zoomtileObFmt + 0x130\n.set mainOther, zoomtileObFmt + 0x140");
#else
__asm__(".set countFmt, mmcursor - 12\n.set noCount, mmcursor - 4");

#endif
#define COUNT_LABEL(n) ((n) ? vafmt(countFmt, (n)) : noCount)
#define SUMMARY_TEXT(x,y,s) textOutline(x, y, (char *)(s), menuitem_fgcol, menuitem_bgcol)

/* Keep the EE compiler's argument order for the two offset counts. */
#define SUMMARY_OFFSET_COUNT(s, y)                                                                           \
    {                                                                                                        \
        register int w __asm__("$2") = textWidth(s) - 48;                                                    \
        register int edge __asm__("$3") = 198;                                                               \
        __asm__("" : "+r"(w), "+r"(edge));                                                                   \
        {                                                                                                    \
            register int fc __asm__("$7") = menuitem_fgcol;                                                  \
            __asm__("" : "+r"(fc), "+r"(edge), "+r"(w));                                                     \
            {                                                                                                \
                register char *str __asm__("$6") = s;                                                        \
                __asm__("" : "+r"(str), "+r"(w) : : "memory");                                               \
                {                                                                                            \
                    register int bc __asm__("$8") = menuitem_bgcol;                                          \
                    __asm__("" : "+r"(bc));                                                                  \
                    {                                                                                        \
                        register int x __asm__("$4") = edge - w;                                             \
                        __asm__("" : "+r"(x) : "r"(bc) : "$5");                                              \
                        textOutline(x, (y), str, fc, bc);                                                    \
                    }                                                                                        \
                }                                                                                            \
            }                                                                                                \
        }                                                                                                    \
    }

/**
 * Draws the main dialog frame and in the item mode the table of start and drop counts, item counts
 * and group states.
 *
 * @param page Page being drawn.
 * @note Quirk: layout offsets differ in the EU build and register pins keep the early US schedule.
 */
void mapmakermain_pageDraw(void *page) {
    int top = (((int)page - front->pages) >> 4) == front->numpages - 1;
    zoomboxDraw(46, MAIN_Y(25), 593, MAIN_Y(198), 10340, top ? 0x7f7f7f7f : 0x1f1f1f7f);
    if (editmode == 1) {
        int fg = menuitem_fgcol, bg = menuitem_bgcol;
        int old = textSelect(menuitem_bigfont);
        int y, i, n;
        char *s;
#ifdef VERSION_US_1_1
        register int *team __asm__("$21");
        register char **row __asm__("$22");
#endif
        textOutline(66, MAIN_Y(50), (char *)ZT_MSG(879, mainStarts), fg, bg);
        textOutline(198, MAIN_Y(50), (char *)ZT_MSG(880, mainDrops), fg, bg);
        textOutline(320, MAIN_Y(50), (char *)ZT_MSG(881, mainItems), fg, bg);
        textSelect(menuitem_normalfont);
#ifdef VERSION_US_1_1
        {
            register int (*teams)[2] __asm__("$3") = teamRows;
            register StartLabel *start __asm__("$2") = disp_padactstart;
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
                    register int left __asm__("$4") = edge - w;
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
        SUMMARY_TEXT(66, MAIN_Y(145), ZT_MSG(882, mainHealth));
        s = COUNT_LABEL(n);
        SUMMARY_OFFSET_COUNT(s, MAIN_Y(145));
        n = mmItemCount(18) + mmItemCount(19);
        SUMMARY_TEXT(66, MAIN_Y(159), ZT_MSG(883, mainArmour));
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
 * Draws the page arrows after the page body. In tile mode it also draws the tile preview, and dims
 * the frame area for pages that are not on top.
 *
 * @param page Page being drawn.
 */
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

/**
 * Switches between the first and second page of tile choices.
 */
void cycleTilePage(void) {
    if (firsttile < 16) {
        firsttile = 16;
    } else if (firsttile == 16) {
        firsttile = 0;
    }
}

extern int pagemargins[];
extern void *usedobj;
extern char mapmakercolour_page[];
void zoomtileTick(void);
void *mmNewTile(int, int, int, int, int);
void frontPageSet(int, void *);
void joyClearAll(int);

/**
 * Handles input for the main dialog. Switches edit modes, drives the tile preview, and acts on a
 * confirm press on a tab, tile, palette slot or light type.
 *
 * @param page Page record holding the box array.
 * @note Quirk: confirming the selected palette slot opens the colour picker.
 */
void mapmakermain_pageTick(ColourPage *page) {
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
        register int m __asm__("$3");
        m = --editmode;
        if (m < 0) {
            m = 2;
            __asm__("" : "+r"(m));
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
        zoomtileobj_v = 0;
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
                    frontPageSet(1, mapmakercolour_page);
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
extern char mapmakermain_page[];
extern float tilerotyinc;
extern float lastrotydir;
extern int zoomtilenum;
void frontPageSet(int idx, void *pd);
void mmPushCursorPos(void);
/**
 * Opens the main mapmaker dialog and resets the cursor stack and preview state.
 */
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

extern int button_text[];
extern unsigned short padactcuritem;
void mmDrawPad(int x, int y);
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon);
void padact_pageDraw(void *page);
int dlSetZB(int zb);
void zoomtileGfx(void);
/**
 * Draws the zoomed tile view with the button help and a popup naming the aimed item.
 *
 * @param page Page being drawn.
 */
void zoomtile_pageDraw(void *page) {
    SpiItem *it;
    dlSetZB(0);
    zoomboxDraw(zoomtilewcx - zoomtileww / 2, zoomtilewcy - zoomtilewh / 2, zoomtilewcx + zoomtileww / 2,
                zoomtilewcy + zoomtilewh / 2, 10368, 0x7f7f7f7f);
    zoomtileGfx();
    if (front->numpages < 2) {
        button_text[0] = 0;
        if (padactcuritem == 1) {
            button_text[1] = ZT_MSG(886, zoomtileStrClear);
        } else {
            button_text[1] = ZT_MSG(887, zoomtileStrPlace);
        }
        button_text[2] = ZT_MSG(888, zoomtileStrExit);
        if (aimpadinfo && objFindItem(zoomtileobj_v, *aimpadinfo[0], -1)) {
            button_text[3] = ZT_MSG(889, zoomtileStrCopy);
        } else {
            button_text[3] = 0;
        }
        mmDrawPad(w_x + w_w - 128, 40);
    }
    if (aimpadinfo) {
        it = objFindItem(zoomtileobj_v, *aimpadinfo[0], -1);
        if (it && it->type < 20) {
#ifdef VERSION_EU
            mmDrawPopup((char *)ZT_ITEMNAME(itemdefs[it->type]), 40, 228, 430, 248, 10303, 0, 0);
#else
            mmDrawPopup((char *)ZT_ITEMNAME(itemdefs[it->type]), 40, 196, 430, 216, 10303, 0, 0);
#endif
        }
    }
    padact_pageDraw(page);
}

typedef struct ZPI {
    unsigned short *pageptr;
    unsigned short cur;
    unsigned short unk6;
    int unk8;
    int unkc;
} ZPage;
extern int pagemargins[];
extern unsigned short padactcuritem;
void exitDialogs(void);
void zoomtileWindowTick(void);
void zoomtileTick(void);
void padact_pageTick(ZPage *);
/**
 * Updates the zoomed tile view. Exit stores the chosen item, otherwise it rotates the tile, ticks
 * the animation, finds the aimed pad and lets the pad action page run.
 *
 * @param page Page record of the view.
 */
void zoomtile_pageTick(ZPage *page) {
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
    padact_pageTick(page);
}

typedef struct { int type; int pad4[5]; int rot; int pad1c[2]; Tile *tile; } ZtObj;
extern Tile tileset1[];
extern char zoomtile_page[];
extern ZtObj *zoomtileobj;
extern float tilerotang[];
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
 * Opens the zoomed tile view for a placed tile. Sets the starting angle from the tile rotation and
 * starts the zoom in animation.
 *
 * @param o Tile object to show.
 * @note Quirk: animation numbers differ in the EU build.
 */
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
/**
 * Seeds the custom palette from the default light palette.
 */
void mmDialogsMake(void) {
    *(MmPalette *)custompalette = lightpalette;
}
/**
 * Resets the dialog state, selecting palette slot 4 and the first tile page, and clears the cursor
 * stack.
 */
void mmDialogsReset(void) {
    curlightcol = 4;
    firsttile = 0;
    lighttype = 0;
    lightphase = 0;
    mmSetLightFromRGB(custompalette[4]);
    cursorstackpos = 0;
}
