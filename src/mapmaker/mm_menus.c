/* TimeSplitters (USA) v2.00, mapmaker/mm_menus.c. */

#include "../../include/mm_files.h"
#include "../../include/mm_menus_layout.h"

int joyNewBut(int player);
void mmBackupMap(void);
void *memset(void *s, int c, unsigned int n);
void gameDeferedReset(void *parms);
void stringeditDraw(int, void *page, int);

typedef struct {
    u16 x, y, w, h;
} FrontBox;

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
int soundStart(int id, int);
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
/* The splitter qualifies both tileset symbols. The menu value immediately precedes gv_tune. */
__asm__(".globl gv_tileset\n.set gv_tileset, gv_tune - 0x28");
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
    ".set loadTitle, mmMapsPath + 48\n"
    ".set saveTitle, mmMapsPath + 72\n"
    ".set sampleMaps, mmMapsPath + 96\n"
    ".set dirError, mmMapsPath + 112\n"
    ".set cardError, mmMapsPath + 144\n"
    ".set retryFmt, mmMapsPath + 176\n"
    ".set slotFmt, mmMapsPath + 224\n"
    ".set deleteFmt, mmMapsPath + 240\n"
    ".set versionError, mmMapsPath + 328\n"
    ".set overwriteFmt, mmMapsPath + 368\n"
    ".set savedText, mmMapsPath + 456\n"
    ".set crcFmt, mmMapsPath + 480\n"
    ".set loadedText, mmMapsPath + 544\n"
    ".set outdatedText, mmMapsPath + 568\n"
    ".set loadingText, mmSavingText + 8\n"
    ".set emptyName, mmSavingText + 16\n"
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
#ifdef VERSION_US_1_1
__asm__(
    ".pushsection .rodata,\"a\",@progbits\n"
    ".set mmClearText, . + 0x4e0\n"
    ".set mmInfoText, . + 0x520\n"
    ".set mmQuitText, . + 0x630\n"
    ".popsection"
);
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.0000_03d0.s\"");
#else
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.0000_00b0.s\"");
#endif
#ifdef VERSION_US_2_0
__asm__(".set mmArrow, cursor_savepos + 8");
#else
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set mmArrow, .\n.popsection");
#endif
__asm__(
#ifndef VERSION_US_1_1
#ifdef VERSION_EU
    ".set slotFmt, firstmap__003c8c24 + 4\n"
#else
    ".set slotFmt, firstmap__003ae9bc + 4\n"
#endif
    ".set emptyName, slotFmt + 8\n"
#endif
    ".include \"asm/data/mapmaker/mm_menus.c.0/sdata.s\"\n"
    ".include \"asm/data/mapmaker/mm_menus.c.0/sbss.s\"\n"
    ".include \"asm/data/mapmaker/mm_menus.c.0/bss.s\""
);

/**
 * Closes the top menu page and remembers its cursor. When the last page closes it clears the menu
 * flag and restores the map cursor.
 *
 * @param page Page being closed.
 */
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

extern MenuItem *highlightitem[4];
extern int menuitem_normalfont;
extern u8 menuitemflash;
extern char mmArrow[];
void textPrint(int *x, int *y, char *s, int col);
extern int menuitem_bigfont;
int textSelect(int f);
extern int menuitem_fgcol;
extern int menuitem_bgcol;
void textOutline(int x, int y, char *s, int col, int col2);

/**
 * Draws the label of a menu item with colours for disabled, highlighted and normal states. The
 * back item also gets an arrow.
 *
 * @param box Text box that holds the item and its label.
 */
void drawmenuitemtext(TextBox *box) {
    MenuItem *item = box->item;
    int pos[2];
    int fg, bg;
    int prev = textSelect((item->itemflags & 0x100) ? menuitem_bigfont : menuitem_normalfont);
    pos[0] = window.x + box->x;
    pos[1] = window.y_or_pad + box->y;
    if (item->itemflags & 0x80) {
        fg = 0x80802880;
        bg = 0x20200a80;
    } else if (item->itemflags & 0x4040) {
        fg = 0x1e1e1e80;
        bg = 128;
    } else if (item == highlightitem[front->curpage_idx]) {
        fg = 0x80808080;
        bg = ((menuitemflash >> 1) << 16) | 0x5080;
    } else {
        fg = menuitem_fgcol;
        bg = menuitem_bgcol;
    }
    textOutline(pos[0], pos[1], box->label, fg, bg);
    if (item->id == 0x8000) {
        int offset = (36 >> window.shift) - 6;
        int col = (item->itemflags & 0x4000) ? 0x3f3f3f80 : 0x7f7f7f80;
        pos[0] = pos[0] - offset;
        textPrint(&pos[0], &pos[1], mmArrow, col);
    }
    if (item->itemflags & 0x100)
        textSelect(prev);
}

void draw_slider(int x, int y, int value, int max, int enabled);
char *gvGetStringValue(MenuValue *value);
char *vafmt(char *format, ...);
int textWidth(char *str);
extern char mmValueFormat[];
__asm__(".set mmValueFormat, mmArrow + 8");

/**
 * Draws a menu item. After its label it draws a slider, or a value text with left and right arrows
 * for items that hold a value.
 *
 * @param ptr Text box that holds the item.
 * @note The code pins many values to fixed registers to match the original.
 */
void draw_mi(void *ptr) {
    TextBox *box = ptr;
    MenuItem *item = box->item;
    register MenuValue *gv __asm__("$20");
    register int x __asm__("$21"), left __asm__("$18");
    int fg, bg, old, y, right;
    char *label;
    if (box->label) drawmenuitemtext(box);
    if (item->itemflags & 4) {
        gv = item->data;
        if (item->itemflags & 8) {
            draw_slider(box->x, box->y + 14, gv->value - gv->min, gv->max - gv->min,
                        !(item->itemflags & 0x40));
        } else {
            fg = (item->itemflags & 0x40) ? 0x1e1e1e80 : menuitem_fgcol;
            bg = (item->itemflags & 0x40) ? 128 : menuitem_bgcol;
            old = 0;
            label = gvGetStringValue(gv);
            if (item->itemflags & 0x100) old = textSelect(menuitem_bigfont);
            {
                register int fixed __asm__("$2") = gv->right;
                if (!fixed) {
                    int origin = window.x;
                    x = box->x;
                    if (item->itemflags & 0x8000) {
                        register int xx __asm__("$2") = x + 252;
                        __asm__("" : "+r"(xx));
                        x = xx + origin;
                    } else {
                        register int xx __asm__("$2") = x + 300;
                        __asm__("" : "+r"(xx));
                        x = xx + origin;
                    }
                } else
                    x = fixed;
            }
            left = x;
            y = window.y_or_pad + box->y;
            textOutline(left - textWidth(label), y, label, fg, bg);
            if (!(item->itemflags & 0x40)) {
                register int found __asm__("$23") = 0;
                if (!gv->leftOffset) {
                    register int width __asm__("$17") = 8, i __asm__("$19");
                    if (gv->choices && gv->choices[0].label) {
                        left += 16;
                        __asm__("" : "+r"(left));
                        right = left;
                        for (i = 0; gv->choices[i].label; ++i) {
                            int w = textWidth(gv->choices[i].label);
                            if (w > width) width = w;
                            found |= gv->choices[i].value == gv->value;
                        }
                    } else {
                        left += 16;
                        __asm__("" : "+r"(left));
                        right = left;
                    }
                    if (!found) {
                        width = textWidth(vafmt(mmValueFormat, gv->value)) < width
                                    ? width
                                    : textWidth(vafmt(mmValueFormat, gv->value));
                    }
                    {
                        register int xx __asm__("$2") = x - width;
                        left = xx - 32;
                    }
                } else {
                    left += gv->leftOffset;
                    right = x + 16;
                }
                if (item == highlightitem[front->curpage_idx])
                    fg = (front->flags & 0x100) ? 0x7f7f7f80 : 0x800000 | (64 + (flashalpha >> 1));
                else
                    fg = 0x400030;
                guiDrawImage(20, left, box->y + 3, fg);
                if (item == highlightitem[front->curpage_idx])
                    fg = (front->flags & 0x200) ? 0x7f7f7f80 : 0x800000 | (64 + (flashalpha >> 1));
                else
                    fg = 0x400030;
                {
                    register int delta __asm__("$6") = gv->rightOffset;
                    register int xx __asm__("$2") = x + delta;
                    register int yy __asm__("$3") = box->y + 3;
                    int alt = right;
                    if (!delta) xx = alt;
                    guiDrawImage(21, xx, yy, fg);
                }
            }
            if (item->itemflags & 0x100) textSelect(old);
        }
    }
}

typedef struct { short x, y, w, h; unsigned short id, flags; void (*gfx)(void *); void *unk10; char *unk14; } IBx;
typedef struct { char *text; u16 ox, oy; u16 id, fl; void *data; int pad[4]; } IIt;
typedef struct { short x, y; } IPt;
extern int cur_language;
extern char **languages[];
void textSize(int *w, int *h, char *s);
void makebox(IBx *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
void draw_mi(void *);
/**
 * Fills a draw box for one menu item from its text size. Value items get a fixed width. The label
 * is a language table index below 1246 or a literal string.
 *
 * @param b Box to fill.
 * @param p Position of the item.
 * @param it Item definition.
 */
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
typedef struct {
    u16 count, visible;
    u16 x, y;
    int unk8;
    u8 cur[4];
} MenuList;

typedef struct {
    int count;
    u16 x, y;
    int unk8, unkc;
} MenuLayout;

extern u8 fontflags;
extern int *curfont;

/**
 * Builds boxes for the visible window of a scrolling list, ten pixels apart.
 *
 * @param boxes Output box array.
 * @param m List definition.
 * @return Number of boxes made.
 */
int menulistmake(IBx *boxes, MenuList *m) {
    IBx *start = boxes;
    IPt p;
    int i;
    IIt *it = (IIt *)(m + 1);
    p.x = m->x;
    p.y = m->y;
    it += m->cur[front->curpage_idx];
    for (i = m->cur[front->curpage_idx]; i < m->cur[front->curpage_idx] + m->visible && i < m->count; i++) {
        menuitemmake(boxes, &p, it);
        boxes++;
        it++;
        p.y += 10;
    }
    return boxes - start;
}

/**
 * Builds the boxes of a whole menu, expanding list entries and placing each item from its offsets.
 *
 * @param boxes Output box array.
 * @param m Menu layout.
 * @return Number of boxes made.
 */
int menumake(void *boxes, void *m) {
    IBx *b = boxes;
    IBx *start = b;
    MenuLayout *menu = m;
    IPt p;
    int i;
    IIt *it = (IIt *)(menu + 1);
    for (i = 0; i < menu->count; i++, it++) {
        if (it->fl & 2) {
            b += menulistmake(b, it->data);
        } else {
            p.x = menu->x + it->ox;
            if (it->fl & 0x20)
                p.y += (short)it->oy + ((fontflags & 1) ? curfont[3] >> 1 : curfont[3]) - 2;
            else
                p.y = menu->y + it->oy;
            menuitemmake(b++, &p, it);
        }
    }
    return b - start;
}
#ifdef VERSION_EU
static void menutick(PageInfo *page, void *m) __asm__("menutick__0024c6e8");
#elif defined(VERSION_US_1_1)
static void menutick(PageInfo *page, void *m) __asm__("menutick__00249d80");
#else
static void menutick(PageInfo *page, void *m) __asm__("menutick__0024c3a8");
#endif
/**
 * Handles menu input. It moves the cursor, scrolls lists, changes values with left and right, and
 * runs confirm and back actions.
 *
 * @param page Page that owns the cursor.
 * @param m Menu layout.
 */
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
/**
 * Draws the framed background and the highlight bar of a menu page. Only the top page gets the
 * highlight and the pointer.
 *
 * @param page Page to draw.
 */
static void pagebackgroundGfx(PageInfo *page) {
    FrontBox *b = frontGetBox(page, page->cur);
    if (page->boxCount > 0) {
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

/**
 * Gets the music tune number selected in the settings.
 *
 * @return Tune number.
 */
int mmGetTuneNum(void) {
    return disptunenums[gv_tune.step];
}

/**
 * Selects the settings entry that holds a given tune number.
 *
 * @param tune Tune number to select.
 */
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
/**
 * Gets the result of the last message box.
 *
 * @return 0 while open, 1 for accept, 2 for cancel.
 */
int messageGetState(void) { return msgbox_state; }

#ifdef VERSION_EU
void message_pageDraw(void) __asm__("message_pageDraw__0024cc50");
#elif defined(VERSION_US_1_1)
void message_pageDraw(void) __asm__("message_pageDraw__0024a2e8");
#else
void message_pageDraw(void) __asm__("message_pageDraw__0024c910");
#endif
/**
 * Draws the message box frame and its text once the box has finished opening.
 */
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
/**
 * Default message box input. Any of the confirm or cancel buttons accepts.
 *
 * @return 1 when a button was pressed, otherwise 0.
 */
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
/**
 * Keeps the mouse inside the message box and runs its check function. When it returns a result the
 * page closes, a sound plays and the saved flags are restored.
 */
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

extern int mmcursor;
#ifdef VERSION_EU
extern u8 message_page[] __asm__("message_page__00356bc0");
#elif defined(VERSION_US_1_1)
extern u8 message_page[] __asm__("message_page__0034b640");
#else
extern u8 message_page[] __asm__("message_page__00356828");
#endif

void zoomboxInit(int idx, int *rect, int colour);

/**
 * Opens a message box centred in the window with a copy of the text, a colour and an optional
 * check function.
 *
 * @param msg Text, at most 1023 bytes are copied.
 * @param colour Box colour.
 * @param func Check function that returns 0, 1 or 2, or null for the default.
 */
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void)) {
    int r[6];
    int i;
    for (i = 0; msg[i] && i < 1023; i++)
        msgbox_msg[i] = msg[i];
    msgbox_msg[i] = 0;
    msgbox_func = func;
    msgbox_colour = colour;
    msgbox_state = 0;
    msgbox_saveflags = front->flags;
    textSize(&r[4], &r[5], (char *)msg);
    r[4] += 32;
    r[5] += 16;
    r[0] = window.center_x - r[4] / 2;
    r[1] = window.center_y - r[5] / 2;
    r[2] = r[0] + r[4];
    r[3] = r[1] + r[5];
    zoomboxInit(0, r, 10368);
    frontPageSet(front->numpages, message_page);
    {
        register FrontState *f __asm__("$5") = front;
        f->flags |= 2;
    }
    mmcursor = 16;
    editflags |= 0x4000;
}
/**
 * Ticks the settings page. A cancel button closes it.
 *
 * @param page Settings page.
 */
void settings_pageTick(PageInfo *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    menutick(page, settings_menu);
    page->boxCount = menumake((void *)page->boxes, settings_menu);
}
/**
 * Draws the description entry page and its text editor.
 *
 * @param page Page to draw.
 */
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
void stringeditStart(int mode, char *buf, int max, int, int w, int x, int y);
void stringeditSet(int mode);
/**
 * Runs the description text entry. It starts the editor on the first tick, then copies the text to
 * the map description on accept and fills in a default map name if it is empty.
 *
 * @param page Page being ticked.
 */
void mmenterdesc_pageTick(PageInfo *page) {
    switch (mm_mfstate) {
    case 0:
        strcpy(tempmapdesc, mapdesc);
        stringeditStart(0, tempmapdesc, 127, 3, 320, window.x + 160, window_w + 40);
        stringeditSet(0);
#ifdef VERSION_US_1_1
        textbox->text = mmEnterDescText;
#else
        textbox->text = languages[cur_language][467];
#endif
        mm_mfstate = 1;
    case 1:
        stringeditTick(0, page);
        stringeditSet(0);
        if (!textbox->accepted) {
            if (textbox->cancelled) {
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
/**
 * Ticks the map settings page. Choosing item 3 restarts the description entry state.
 *
 * @param page Page being ticked.
 */
void mapsettings_pageTick(PageInfo *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    if ((joyNewBut(0) & 0x40) && page->cur == 3) {
        mm_mfstate = 0;
    }
    menutick(page, mapsettings_menu);
    page->boxCount = menumake((void *)page->boxes, mapsettings_menu);
}

extern u8 gamemodeenable[4];
#ifdef VERSION_US_1_1
extern char mmTestmapHelpText[];
#endif
/**
 * Draws the test map page with an icon showing which game modes can run, and a help note for a
 * disabled mode.
 *
 * @param page Page to draw.
 */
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
extern u8 gamemodelist[];
extern IIt m0400[];
extern u8 testmap_menu[];
#ifdef VERSION_US_1_1
extern char *gamemodedata[][3];
#else
extern short gamemodedata[][6];
#endif
int mmCheckGameModes(int flags);

/**
 * Updates the game mode names and which modes can run. Choosing a mode saves the map and starts a
 * game reset with it, with four players for modes 2 and 5.
 *
 * @param page Page being ticked.
 */
void testmap_pageTick(PageInfo *page) {
    u32 i;
    int modes = mmCheckGameModes(0);
    IIt *it = m0400 + 1;
    for (i = 0; i < 4; i++, it++) {
#ifdef VERSION_US_1_1
        it->text = gamemodedata[gamemodelist[i]][0];
#else
        it->text = languages[cur_language][gamemodedata[gamemodelist[i]][0]];
#endif
        gamemodeenable[i] = (modes & (int)it->data) != 0;
    }
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    if (joyNewBut(0) & 0x40) {
        if ((u32)(page->cur - 2) < 4) {
            if (gamemodeenable[page->cur - 2]) {
                union {
                    int w[28];
                    u8 b[112];
                } parms;
                memset(&parms, 0, sizeof(parms));
                editflags |= 0x200;
                mmSaveMapFile(mmtempbuffer, 1);
                parms.w[0] = 1;
                parms.w[2] = 0;
                parms.w[16] = 100;
                parms.w[18] = gamemodelist[page->cur - 2];
                parms.w[19] = 1;
                parms.w[20] = 0x40002;
                parms.w[22] = 0;
                parms.w[23] = 0;
                if (parms.w[18] == 2 || parms.w[18] == 5) {
                    parms.w[20] |= 1;
                    parms.w[3] = 4;
                    parms.b[16] = 1;
                    parms.b[17] = 2;
                    parms.b[18] = 3;
                    parms.b[19] = 4;
                    parms.b[35] = 1;
                }
                gameDeferedReset(parms.w);
            } else {
                mmCheckGameModes((int)m0400[page->cur - 1].data);
            }
        }
    }
    menutick(page, testmap_menu);
    page->boxCount = menumake((void *)page->boxes, testmap_menu);
}
/**
 * Draws the map name entry page.
 *
 * @param page Page to draw.
 */
void mapnameedit_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    stringeditDraw(0, page, 1);
}
/**
 * Runs the map name editor and closes the page when it is accepted or cancelled.
 *
 * @param page Page being ticked.
 */
void mapnameedit_pageTick(PageInfo *page) {
    stringeditTick(0, page);
    if (textbox->accepted || textbox->cancelled) {
        front->numpages--;
    }
}
/**
 * Message box check function that accepts on the confirm button and cancels on the back button.
 *
 * @return 1 for accept, 2 for cancel, 0 for neither.
 */
int confirmyesno(void) {
    if (joyNewBut(0) & 0x40) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}

/**
 * Message box check function that accepts on the circle button and cancels on the triangle button.
 *
 * @return 1 for accept, 2 for cancel, 0 for neither.
 */
int CircleYesTriangleNo(void) {
    if (joyNewBut(0) & 0x20) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}

extern int cur_language;
extern char **languages[];
extern char mmMapsPath[];
#ifdef VERSION_US_1_1
extern char mmDeletingText[];
extern char mmSavingText[];
#endif
int crcCalc(void *p, int n);
void mcseqSave(int a, char *name, int b, char *path, void *dir, int size, int c);
/**
 * Bumps the directory revision, refreshes its checksum and starts a memory card save of the
 * directory.
 *
 * @param a Non zero when the save follows a delete, which picks the deleting text and sets a flag.
 */
void updateDir(int a) {
    char *p = (char *)&mapdir1->revision;
    char *name;
    mapdir1->revision++;
    mapdir1->crc = crcCalc(p, mmfileDirSize() - 4);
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

typedef struct { int count; short x, y; int pad[2]; } MapFileMenu;
typedef struct { u16 x, y, w, h; int pad[4]; } FileBox;
#ifdef VERSION_EU
extern MapFileMenu mapfile_menu __asm__("mapfile_menu__00356f40");
extern int firstmap __asm__("firstmap__003c8c24");
extern int numdispfiles __asm__("numdispfiles__003ca258");
#elif defined(VERSION_US_1_1)
extern MapFileMenu mapfile_menu __asm__("mapfile_menu__0034b9c0");
extern int firstmap __asm__("firstmap__003a2f08");
extern int numdispfiles __asm__("numdispfiles__003a4748");
#else
extern MapFileMenu mapfile_menu __asm__("mapfile_menu__00356ba8");
extern int firstmap __asm__("firstmap__003ae9bc");
extern int numdispfiles __asm__("numdispfiles__003b0050");
#endif
extern int numlistentries, newfileentry;
int mcseqPollCount(void);
char *rtcFormatTime(int time);
int textWidth(char *str);

/**
 * Draws the load and save file list with its frame, scroll arrows and the time stamp of each file.
 *
 * @param page Page to draw.
 * @note The frame is taller in the EU build.
 */
void mapfile_pageDraw(PageInfo *page) {
#ifdef VERSION_EU
    const int fileHeight = 180;
#else
    const int fileHeight = 160;
#endif
    int r[4];
    int col;
    FileBox *b;
    int i;
    r[0] = mapfile_menu.x - 20;
    r[2] = mapfile_menu.x + 510;
    r[1] = mapfile_menu.y - 5;
    r[3] = mapfile_menu.y + fileHeight;
    col = page - front->pages == front->numpages - 1 ? 0x7f7f7f7f : 0x3f3f3f7f;
    zoomboxDraw(r[0], r[1], r[2], r[3], 10368, col);
    if ((u32)(mm_mfstate - 3) < 2 && ((editflags & 0x10000) || mcseqPollCount() > 0)) {
        int col = ((flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
        if (page - front->pages == front->numpages - 1) {
            b = (FileBox *)frontGetBox(page, page->cur);
            if (b) {
                int y = window.y_or_pad + b->y;
                dlFillRectangle(r[0] + 20, y + 1, r[2], y + b->h - 1, flashalpha | 0x8000);
            }
            menuitemHighlight(page);
        }
        if (firstmap > 0)
            guiDrawImage(6, window.center_x, mapfile_menu.y + 16, col);
        if (firstmap < numlistentries - numdispfiles)
            guiDrawImage(5, window.center_x, mapfile_menu.y + (fileHeight - 33), col);
        if (numdispfiles > 0 && !(editflags & 0x10000)) {
            b = (FileBox *)frontGetBox(page, 1);
            if (b) {
                for (i = 0; i < numdispfiles; i++, b++) {
                    int index = firstmap + i - newfileentry;
                    if (index >= 0) {
                        char *str = rtcFormatTime(mapdir1->entries[index].time);
                        int y, w;
                        str[8] = 0;
                        y = b->y;
                        fontflags |= 2;
                        w = textWidth(str + 9) + 10;
                        textOutline(r[2] - w, y, str + 9, menuitem_fgcol, menuitem_bgcol);
                        w = textWidth(str) + 110;
                        textOutline(r[2] - w, y, str, menuitem_fgcol, menuitem_bgcol);
                        fontflags &= ~2;
                    }
                }
            }
        }
    }
}

/**
 * Runs the file page state machine. It reads the directory from the card, then handles the list,
 * new file, load, save and delete steps.
 *
 * @param page Page being ticked.
 */
void mapfile_pageTick(PageInfo *page) {
    FileItem *item;
    int i, y, len, state, offset, crc;
    char *title;

    /* Opening the directory starts a card request. Later ticks handle its result. */
    switch (mm_mfstate) {
    case 0:
        if (mapdir1->revision) {
            mm_mfstate = 2;
            return;
        }
        mcseqUnvalidateCards();
        title = editflags & 0x800 ? FILE_TEXT(486, loadTitle) : FILE_TEXT(487, saveTitle);
        mcseqLoad(1, title, 0, mmMapsPath, mapdir1, mmfileDirSize(), 0);
        if (editflags & 0x800) mcseqAddOption((int)FILE_TEXT(488, sampleMaps));
        if (!(editflags & 0x800)) mcseq_flags |= 32;
        mm_mfstate = 1;
        curmapentry = -1;
        editflags &= ~0x10000;
        firstmap = 0;
        return;
    case 1:
        if (mcseqGetState() != 1) return;
        mcseqWindowClose();
        switch (mcseqGetResult()) {
        case 1:
            if (!crcCheck(&mapdir1->revision, mmfileDirSize() - 4, mapdir1->crc)) {
                mmStartMessage((u8 *)FILE_TEXT(967, dirError), 0x6464647f, 0);
                mmfileDirReset();
                mapdir1->revision = 1;
                mm_mfstate = 2;
                return;
            }
            mm_mfstate = 2;
            return;
        case 9:
            mmfileDirBuiltinMaps();
            mm_mfstate = 2;
            editflags |= 0x10000;
            return;
        case 8:
            mmExitMenu(page);
            return;
        case 4:
            mmExitMenu(page);
            mmStartMessage((u8 *)FILE_TEXT(968, cardError), 0x6464647f, 0);
            return;
        case 5:
            mmfileDirReset();
            mapdir1->revision = 1;
            mm_mfstate = 2;
            return;
        case 6:
#ifdef VERSION_US_1_1
            mmStartMessage((u8 *)vafmt(retryFmt, mcseqSlotGetLongName()),
#else
            mmStartMessage((u8 *)vafmt(retryFmt, languages[cur_language][969], mcseqSlotGetLongName(),
                languages[cur_language][970], languages[cur_language][971]),
#endif
                0x6464647f, confirmyesno);
            mm_mfstate = 16;
            return;
        default:
            mmfileDirReset();
            mapdir1->revision = 1;
            mm_mfstate = 2;
            return;
        }
    case 2:
        /* Save mode reserves the first row for a new file. */
        if (!(editflags & 0x10000)) mcseqPollLoop();
        newfileentry = !(editflags & 0x800) && mapdir1->revision != -666;
        if (mapdir1->numentries > 0)
            page->cur = curmapentry >= 0 ? newfileentry + curmapentry - firstmap + 1 : 1;
        else if (newfileentry) page->cur = 1;
        else page->cur = 666;
    case 3:
        item = (FileItem *)(&mapfile_menu + 1);
        y = 25;
        mapfile_menu.count = 0;
#ifdef VERSION_US_1_1
        if (editflags & 0x10000) __builtin_memcpy(titletop, sampleMaps, 12);
        else if (mcseqSlotGetLongName())
            strcpy(titletop, vafmt(slotFmt, mcseqSlotGetLongName()));
#else
        if (editflags & 0x10000) strcpy(titletop, languages[cur_language][488]);
        else if (mcseqSlotGetLongName())
            strcpy(titletop, vafmt(slotFmt, languages[cur_language][972], mcseqSlotGetShortName()));
#endif
        if ((editflags & 0x10000) || mcseqSlotGetLongName()) {
            *item++ = mi_dirtop;
            mapfile_menu.count++;
        }
        numlistentries = mapdir1->numentries + newfileentry;
        numdispfiles = numlistentries - firstmap;
        if (numdispfiles > 10) numdispfiles = 10;
        for (i = 0; i < numdispfiles; i++) {
            if (firstmap + i < newfileentry) {
                *item = mi_dirnew;
                item->flags |= mapdir1->numentries >= 100 ? 64 : 0;
            } else {
                *item = mi_dirfile;
                len = 0;
                strcpy(dispfiles[i], mapdir1->entries[firstmap + i - newfileentry].name);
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
            }
            item->id = i + 1;
            item->dir[0] = i > 0 ? item->id - 1 : 0;
            item->dir[1] = i < numdispfiles - 1 ? item->id + 1 : 0;
            item->y = y;
            item++;
            mapfile_menu.count++;
#ifdef VERSION_EU
            y += 12;
#else
            y += 10;
#endif
        }
        if (mapdir1->revision == -666 || ((editflags & 0x800) && !mapdir1->numentries)) {
            *item++ = mi_dirempty;
            mapfile_menu.count++;
            *item++ = mi_dirback;
            mapfile_menu.count++;
        } else {
            *item++ = *(editflags & 0x10000 ? &mi_dirback : &mi_dirdelback);
            mapfile_menu.count++;
        }
        mm_mfstate = 4;
    case 4:
        if (!(editflags & 0x10000)) {
            state = mcseqGetState();
            switch (state) {
            case 6:
            case 7:
                goto reload;
            case 8:
                if (mapdir1->numentries) goto reload;
                break;
            }
            if (!mcseqPollCount()) break;
        }
        entrynum = firstmap + page->cur - 1 - newfileentry;
        if (page->cur == 1 && (front->flags & 4)) {
            soundStart(140, 0);
            if (--firstmap < 0) {
                firstmap = numlistentries < 10 ? 0 : numlistentries - 10;
                page->cur = numlistentries > 10 ? 10 : numlistentries;
            }
            front->flags = (int)front->flags & ~60;
            mm_mfstate = 3;
            break;
        } else if (page->cur == numdispfiles && (front->flags & 8)) {
            soundStart(140, 0);
            if (++firstmap > numlistentries - 10) {
                firstmap = 0;
                page->cur = 1;
            }
            front->flags = (int)front->flags & ~60;
            mm_mfstate = 3;
            break;
        } else if (joyNewBut(0) & 0x10) {
            if (editflags & 0x800) goto reload;
            mmExitMenu(page);
            return;
        } else if (!(editflags & 0x10000) && (joyNewBut(0) & 0x80) &&
                   (u32)entrynum < mapdir1->numentries) {
#ifdef VERSION_US_1_1
            mmStartMessage((u8 *)vafmt(deleteFmt, mapdir1->entries[entrynum].name, mcseqSlotGetLongName()),
#else
            mmStartMessage((u8 *)vafmt(deleteFmt, languages[cur_language][973], mapdir1->entries[entrynum].name,
                languages[cur_language][974], mcseqSlotGetLongName(), languages[cur_language][975]),
#endif
                0x6464647f, confirmyesno);
            mm_mfstate = 5;
            return;
        } else if (joyNewBut(0) & 0x40) {
            if (editflags & 0x800) {
                if ((u32)entrynum < mapdir1->numentries) {
                    if (editflags & 0x10000) {
                        if (mmfileLoadBuiltinMap(entrynum)) goto load;
                        mmExitMenu(page);
                        mmStartMessage((u8 *)versionError, 0x7f7f3c7f, 0);
                        return;
                    }
                    offset = mmfileOffset(mapdir1->entries[entrynum].block);
                    __builtin_memcpy(&entryinfo, &mapdir1->entries[entrynum], sizeof(entryinfo));
                    mcseqLoad(1, FILE_TEXT(472, loadingText), 0, mmMapsPath, mmtempbuffer, entryinfo.size, offset);
                    mm_mfstate = 17;
                    return;
                }
            } else {
                if (newfileentry && entrynum == -1) {
                    editflags &= ~0x200000;
                    if (mapdir1->numentries < 100) {
                        entryinfo.name[0] = emptyName[0];
                        entryinfo.block = mmfileGetFreeBlock();
                        entryinfo.size = 0;
                        mm_mfstate = 8;
                    } else soundStart(142, 0);
                    return;
                }
                mm_mfstate = 6;
                return;
            }
        }
        menutick(page, &mapfile_menu);
        break;
    case 5:
        switch (messageGetState()) {
        case 0:
            break;
        case 1:
            mmfileEntryDelete(entrynum);
            updateDir(1);
            newmap = 0;
            entrynum = 0;
            return;
        case 2:
            mm_mfstate = 2;
            break;
        }
        break;
    case 6:
#ifdef VERSION_US_1_1
        mmStartMessage((u8 *)vafmt(overwriteFmt, mapdir1->entries[entrynum].name, mcseqSlotGetLongName()),
#else
        mmStartMessage((u8 *)vafmt(deleteFmt, languages[cur_language][976], mapdir1->entries[entrynum].name,
            languages[cur_language][977], mcseqSlotGetLongName(), languages[cur_language][978]),
#endif
            0x6464647f, CircleYesTriangleNo);
        __builtin_memcpy(&entryinfo, &mapdir1->entries[entrynum], sizeof(entryinfo));
        mm_mfstate = 7;
        newmap = 0;
    case 7:
        switch (messageGetState()) {
        case 0:
            break;
        case 1:
            mm_mfstate = 10;
            break;
        case 2:
            if (editflags & 0x200000) mm_mfstate = 8;
            else mm_mfstate = 2;
            break;
        }
        break;
    case 8:
        newmap = 1;
        stringeditStart(0, entryinfo.name, 31, 1, 264, 0, 0);
        frontPageSet(front->numpages, mapnameedit_page);
        front->flags = (int)front->flags & ~3;
        mm_mfstate = 9;
        return;
    case 9:
        stringeditSet(0);
        if (textbox->accepted) {
            if (entryinfo.name[0]) {
                int i;
                for (i = 0; i < mapdir1->numentries; i++) {
                    if (!strcmp(mapdir1->entries[i].name, entryinfo.name)) {
                        entrynum = i;
                        editflags |= 0x200000;
                        mm_mfstate = 6;
                        break;
                    }
                }
                if (i >= mapdir1->numentries) mm_mfstate = 10;
            } else mm_mfstate = 2;
        } else if (textbox->cancelled) mm_mfstate = 2;
        break;
    case 10:
        /* Write the map and its checksum before publishing the directory entry. */
        entryinfo.time = rtcGetTime();
        strcpy((char *)mapname, entryinfo.name);
        entryinfo.size = mmSaveMapFile(mmtempbuffer, 0);
        if (entryinfo.size) {
            crc = crcCalc(mmtempbuffer, entryinfo.size);
            *(int *)&((char *)mmtempbuffer)[entryinfo.size] = crc;
            entryinfo.size += 4;
            if (mapdir1->revision == 1) {
                mcseqSave(3, FILE_TEXT(473, mmSavingText), 0, mmMapsPath, mapdir1, mmfileMaxSize(), 0);
                mm_mfstate = 12;
                break;
            }
        } else {
            mmExitMenu(page);
            return;
        }
    case 11:
        mcseqSave(2, FILE_TEXT(473, mmSavingText), 0, mmMapsPath, mmtempbuffer,
            entryinfo.size, mmfileOffset(entryinfo.block));
        mm_mfstate = 13;
        break;
    case 12:
        if (mcseqGetState() != 3) return;
        switch (mcseqGetResult()) {
        case 1:
            mapdir1->revision++;
            mm_mfstate = 11;
            return;
        case 7:
            mcseqWindowClose();
            mmStartMessage((u8 *)mcseqGetMsg(12), 0x6464647f, 0);
            mm_mfstate = 2;
            return;
        case 8:
            mcseqWindowClose();
            mm_mfstate = 2;
            return;
        default:
            goto saveError;
        }
    case 13:
        if (mcseqGetState() != 2) return;
        switch (mcseqGetResult()) {
        case 1:
            if (newmap) entrynum = mmfileEntryNew(&entryinfo);
            else __builtin_memcpy(&mapdir1->entries[entrynum], &entryinfo, sizeof(entryinfo));
            updateDir(0);
            return;
        case 7:
            mcseqWindowClose();
            mmStartMessage((u8 *)mcseqGetMsg(12), 0x6464647f, 0);
            mm_mfstate = 2;
            return;
        case 8:
            mcseqWindowClose();
            mm_mfstate = 2;
            return;
        default:
saveError:
            mcseqWindowClose();
            mmStartMessage((u8 *)mcseqGetMsg(6), 0x6464647f, confirmyesno);
            mm_mfstate = 15;
            return;
        }
    case 14:
        if (mcseqGetState() != 3) return;
        if (mcseqGetResult() == 1) {
            mcseqWindowClose();
            if (!(editflags & 0x20000)) {
                editflags &= ~0x100;
                curmapentry = entrynum - newfileentry;
                mmExitMenu(page);
                mmStartMessage((u8 *)FILE_TEXT(979, savedText), 0x6464647f, 0);
                return;
            }
            firstmap = 0;
            mm_mfstate = 2;
            return;
        }
        if (newmap) mmfileEntryDelete(entrynum);
        goto saveError;
    case 15:
        switch (messageGetState()) {
        case 0:
            break;
        case 1:
            mmExitMenu(page);
            return;
        case 2:
            goto reload;
        }
        return;
    case 16:
        switch (messageGetState()) {
        case 0:
            break;
        case 1:
        case 2:
reload:
            mmfileDirReset();
            mm_mfstate = 0;
            return;
        }
        return;
    case 17:
        if (mcseqGetState() != 1) break;
        mcseqWindowClose();
        if (mcseqGetResult() == 1) {
            if (!crcCheck(mmtempbuffer, entryinfo.size - 4, ((int *)&((char *)mmtempbuffer)[entryinfo.size])[-1])) {
                mmExitMenu(page);
#ifdef VERSION_US_1_1
                mmStartMessage((u8 *)vafmt(crcFmt, entryinfo.name), 0x6464647f, 0);
#else
                mmStartMessage((u8 *)vafmt(crcFmt, languages[cur_language][980], entryinfo.name,
                    languages[cur_language][981], languages[cur_language][982], languages[cur_language][983]),
                    0x6464647f, 0);
#endif
                return;
            }
load:
            mmExitMenu(page);
            if (mmLoadMapFile(mmtempbuffer, 0)) {
                mmInitView();
                mmCenterMap();
                mmStartMessage((u8 *)FILE_TEXT(984, loadedText), 0x6464647f, 0);
                curmapentry = entrynum - newfileentry;
            } else mmStartMessage((u8 *)FILE_TEXT(985, outdatedText), 0x6464647f, 0);
            return;
        }
        mmExitMenu(page);
        mmStartMessage((u8 *)mcseqGetMsg(3), 0x6464647f, 0);
        mm_mfstate = 2;
        break;
    }
    page->boxCount = menumake((void *)page->boxes, &mapfile_menu);
}
#undef FILE_TEXT
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.0444_06a0.s\"");
#else
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.0124_0130.s\"");
#endif
/**
 * Opens the main menu page and plays the open sound.
 */
void mmStartMainMenu(void) {
    frontPageSet(0, mmmain_page);
    front->flags = (int)front->flags & ~3;
    editflags |= 8;
    soundStart(140, 0);
}
/**
 * Backs up the map and starts a game reset back to the front end level.
 */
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
/**
 * Message box check function for quit. Accepting sets the quit flag.
 *
 * @return 1 for accept, 2 for cancel, 0 for neither.
 */
int quitconfirmfunc(void) {
    if (joyNewBut(0) & 0x40) {
        editflags |= 0x8000;
        return 1;
    }
    return (joyNewBut(0) & 0x10) ? 2 : 0;
}
/**
 * Message box check function for clear map. Accepting backs up the map, clears it and resets the
 * view.
 *
 * @return 1 for accept, 2 for cancel, 0 for neither.
 */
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
/**
 * Dims a menu page that is not on top.
 *
 * @param page Page to draw.
 */
void menu_pageDrawAfter(PageInfo *page) {
    if ((page - front->pages) != front->numpages - 1) {
        dlFillRectangle(menusize[0], menusize[1], menusize[2], menusize[3], 10304);
    }
}
extern u8 mmmain_menu[];
extern MenuItem m0100[];
extern int nummapobjects;
void mmUndoMap(void);
#ifdef VERSION_US_1_1
extern u8 mmClearText[], mmInfoText[], mmQuitText[];
#else
#define mmClearText ((u8 *)languages[cur_language][997])
#define mmInfoText ((u8 *)languages[cur_language][998])
#define mmQuitText ((u8 *)languages[cur_language][999])
#endif

/**
 * Ticks the main menu. It enables items by map state and runs undo, centre, clear, info, load,
 * save and quit.
 *
 * @param page Main menu page.
 */
void mmmain_pageTick(PageInfo *page) {
    MenuItem *mi = menuitem(mmmain_menu, page->cur);
    if (editflags & 0x8000) {
        front->numpages = 0;
        front->flags = 0;
        exitmapmaker();
        return;
    }
    if (nummapobjects > 0) {
        m0100[1].itemflags &= ~0x40;
        m0100[7].itemflags &= ~0x40;
    } else {
        m0100[1].itemflags |= 0x40;
        m0100[7].itemflags |= 0x40;
    }
    if (editflags & 0x100) m0100[2].itemflags &= ~0x40;
    else m0100[2].itemflags |= 0x40;
    if ((editflags & 8) && (joyNewBut(0) & 0x910)) {
        mmExitMenu(page);
        return;
    }
    if ((joyNewBut(0) & 0x40) && !(mi->itemflags & 0x40)) {
        switch (page->cur) {
        case 3:
            mmUndoMap();
            mmExitMenu(page);
            return;
        case 4:
            mmCenterMap();
            mmExitMenu(page);
            return;
        case 5:
            mmStartMessage(mmClearText, 0x647f7f7f, clearmapconfirmfunc);
            break;
        case 9:
            mmStartMessage(mmInfoText, 0x6464647f, 0);
            break;
        case 7:
            mmfileDirReset();
            mm_mfstate = 0;
            editflags |= 0x800;
            break;
        case 8:
            mmfileDirReset();
            mm_mfstate = 0;
            editflags &= ~0x800;
            break;
        case 10:
            if (nummapobjects > 0 && (editflags & 0x1000))
                mmStartMessage(mmQuitText, 0x647f7f7f, quitconfirmfunc);
            else
                editflags |= 0x8000;
            break;
        }
    }
    menutick(page, mmmain_menu);
    page->boxCount = menumake((void *)page->boxes, mmmain_menu);
}
#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata,\"a\",@progbits\n.set mmLimitFormat, . + 0x30\n.set mmFullText, . + 0x58\n.popsection");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.06c0_0740.s\"");
#else
__asm__(".pushsection .rodata,\"a\",@progbits\n.set mmLimitFormat, .\n.popsection");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.0150_0170.s\"");
#endif
extern int rolloffset;

/**
 * Builds boxes for a rolling menu that shows the current item with its neighbours and animates the
 * scroll. All other items are disabled.
 *
 * @param b Output box array.
 * @param menu Menu layout.
 * @param id Id of the current item.
 * @param single Non zero to show only the current item.
 * @return Number of boxes made, or 0 when the id is not found.
 */
int rollmenumake(IBx *b, MenuLayout *menu, u16 id, int single) {
    IBx *start = b;
    IPt p;
    int i;
    MenuItem *it, *up, *down, *cur = menuitem(menu, id);
    if (!cur) return 0;
    up = menuitem(menu, cur->dir[0]);
    down = menuitem(menu, cur->dir[1]);
    if (rolloffset > 0) rolloffset--;
    else if (rolloffset < 0) rolloffset++;
    p.x = menu->x;
    p.y = menu->y + rolloffset;
    if (rolloffset > 0) {
        it = menuitem(menu, up->dir[0]);
        p.y -= 10;
        if (it) menuitemmake(b++, &p, (IIt *)it);
        p.y += 10;
    }
    if (!single && up) menuitemmake(b++, &p, (IIt *)up);
    p.y += 10;
    menuitemmake(b++, &p, (IIt *)cur);
    p.y += 10;
    if (!single && down) menuitemmake(b++, &p, (IIt *)down);
    if (rolloffset < 0) {
        it = menuitem(menu, down->dir[1]);
        p.y += 10;
        if (it) menuitemmake(b++, &p, (IIt *)it);
    }
    it = (MenuItem *)(menu + 1);
    for (i = 0; i < menu->count; i++, it++) {
        if (it != cur) it->itemflags |= 0x40;
        else it->itemflags &= ~0x40;
    }
    return b - start;
}

/**
 * Draws the highlight bar, the item highlight and the pointer for the pad action page, shifted by
 * the roll offset.
 *
 * @param page Page to draw.
 */
void padact_pageDraw(PageInfo *page) {
    FrontBox *b = frontGetBox(page, page->cur);
    if (b) {
        int r[4];
        r[0] = b->x + 2;
        r[1] = window.y_or_pad + b->y + 1 - rolloffset;
        r[2] = r[0] + 250;
        r[3] = r[1] + b->h - 2;
        dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
    }
    menuitemHighlight(page);
    if (b && page->cur != 0x8000) {
        guiDrawImage(3, (float)(window.x + b->x - 30), (float)(window.y_or_pad + b->y + 2 - rolloffset), flashalpha | 0x7f7f7f00);
    }
}
typedef struct PadObject {
    int fields[13];
    void *items;
    struct PadObject *next;
} PadObject;
typedef struct {
    u16 pad, type;
} PadItem;
typedef struct {
    int *id;
} PadInfo;
typedef struct {
    int id, group, flags, cost;
} ItemDef;

extern PadObject *zoomtileobj, *mapobjects;
extern PadInfo *aimpadinfo;
extern ItemDef itemdefs[];
extern int itemgrouplimits[];
extern MenuLayout padact_menu;
extern u16 padactcuritem;
extern GvVal gv_padactstart, gv_padactdrop, gv_padacthealth, gv_padactgun, gv_padactarmour;
extern char mmLimitFormat[];
#ifdef VERSION_US_1_1
extern u8 mmFullText[];
#define PAD_FULL_TEXT mmFullText
#else
#define PAD_FULL_TEXT ((u8 *)languages[cur_language][871])
#endif
PadItem *objFindItem(PadObject *, int, int);
void mmFreeItem(PadObject *, PadItem *);
PadItem *mmNewItem(PadObject *, u16, int);
void mmItemGroupCount(void *, int *);
char *mmItemGroupName(int);
void mm_setpadicon(PadInfo *);
int mmMapCost(void);
unsigned int mmCalcFileSize(void);

/**
 * Ticks the pad action page. It can load the current pad item into the menu, remove it, or set it,
 * and it refuses an item whose group limit would be passed.
 *
 * @param page Page being ticked.
 */
void padact_pageTick(PageInfo *page) {
    PadItem *item;
    padactcuritem = page->cur;
    if (joyNewBut(0) & 0x10) return;
    if (joyNewBut(0) & 0x80) {
        if (aimpadinfo) {
            PadItem *selected = objFindItem(zoomtileobj, *aimpadinfo->id, -1);
            if (selected) {
                switch (selected->type) {
                case 0: case 1: case 2: case 3: case 4:
                    page->cur = 2;
                    gvSetValue(&gv_padactstart, selected->type);
                    break;
                case 5: case 6: case 7: case 8:
                    page->cur = 3;
                    gvSetValue(&gv_padactdrop, selected->type - 5);
                    break;
                case 9: case 10: case 11: case 12: case 13:
                    page->cur = 8;
                    gvSetValue(&gv_padactgun, selected->type - 8);
                    break;
                case 14: page->cur = 5; break;
                case 15: page->cur = 6; break;
                case 16: case 17:
                    page->cur = 4;
                    gvSetValue(&gv_padacthealth, selected->type - 15);
                    break;
                case 18: case 19:
                    page->cur = 7;
                    gvSetValue(&gv_padactarmour, selected->type - 17);
                    break;
                }
            }
        }
    } else if (joyNewBut(0) & 0x40) {
        if (page->cur == 1) {
            item = objFindItem(zoomtileobj, *aimpadinfo->id, -1);
            if (item) {
                if (!(editflags & 0x2000)) {
                    register u32 flags __asm__("$3");
                    mmBackupMap();
                    flags = editflags;
                    editflags = flags | 0x2000;
                }
                mmFreeItem(zoomtileobj, item);
                mm_setpadicon(aimpadinfo);
            }
        } else {
            int type = -1;
            switch (page->cur) {
            case 2: type = gv_padactstart.step; break;
            case 3: type = gv_padactdrop.step + 5; break;
            case 4: type = gv_padacthealth.step + 15; break;
            case 5: type = 14; break;
            case 6: type = 15; break;
            case 7: type = gv_padactarmour.step + 17; break;
            case 8: type = gv_padactgun.step + 8; break;
            }
            if (type != -1) {
                int old = -1, counts[10], i;
                PadObject *obj;
                item = objFindItem(zoomtileobj, *aimpadinfo->id, -1);
                if (item) old = item->type;
                memset(counts, 0, sizeof(counts));
                for (obj = mapobjects; obj; obj = obj->next)
                    mmItemGroupCount(obj->items, counts);
                counts[itemdefs[type].group]++;
                if (old) counts[itemdefs[old].group]--;
                for (i = 0; i < 10; ++i) {
                    if (counts[i] > itemgrouplimits[i]) {
                        type = -1;
#ifdef VERSION_US_1_1
                        mmStartMessage((u8 *)vafmt(mmLimitFormat, itemgrouplimits[i], mmItemGroupName(i)), 0x6464647f, 0);
#else
                        mmStartMessage((u8 *)vafmt(mmLimitFormat, languages[cur_language][872], itemgrouplimits[i], mmItemGroupName(i)), 0x6464647f, 0);
#endif
                        break;
                    }
                }
                if (type != -1) {
                    if (!(editflags & 0x2000)) {
                        register u32 flags __asm__("$3");
                        mmBackupMap();
                        flags = editflags;
                        editflags = flags | 0x2000;
                    }
                    if (mmMapCost() + 1 > 5000 || mmCalcFileSize() + 4 > 8188) {
                        mmStartMessage(PAD_FULL_TEXT, 0x7f7f3c7f, 0);
                    } else {
                        item = objFindItem(zoomtileobj, *aimpadinfo->id, -1);
                        if (item) mmFreeItem(zoomtileobj, item);
                        if (mmNewItem(zoomtileobj, *aimpadinfo->id, type))
                            mm_setpadicon(aimpadinfo);
                        else
                            mmStartMessage(PAD_FULL_TEXT, 0x7f7f3c7f, 0);
                    }
                }
            }
        }
    }
    menutick(page, &padact_menu);
    if (page->cur != padactcuritem) {
        MenuItem *prev = menuitem(&padact_menu, padactcuritem);
        if (page->cur == prev->dir[0]) rolloffset = -10;
        else if (page->cur == prev->dir[1]) rolloffset = 10;
    }
    page->boxCount += rollmenumake((IBx *)page->boxes + page->boxCount, &padact_menu, page->cur, 0);
}
