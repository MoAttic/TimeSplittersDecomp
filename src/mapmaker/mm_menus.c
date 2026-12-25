/* TimeSplitters (USA) v2.00, mapmaker/mm_menus.c. */
#include "../../include/boss.h"
/* mm_files.h declares the name page as bytes; this file defines it as a page record under the same name. */
#define mapnameedit_page mapnameedit_page_bytes
#include "../../include/mm_files.h"
#undef mapnameedit_page
#include "../../include/mm_menus_layout.h"

#include "../../include/mm_menus.h"
#include "../../include/mm_menus_globals.h"
int joyNewBut(int player);
int mmBackupMap(void);
void *memset(void *s, int c, unsigned int n);
void gameDeferedReset(void *parms);
void stringeditDraw(int, void *page, int);



void mmClearMap(void);
void mmInitView(void);
void stringeditTick(int mode, void *page);




int menumake(void *boxes, void *m);

void zoomboxGfx(int idx);
void guiDrawFormattedText(char *s, int x, int y, int align, int col, int maxw);
int joyNewBut(int pad);
void mmClampMouse(int *rect);
int soundStart(int id, int);
void zoomboxTick(int idx);
FrontBox *frontGetBox(EditorPage *page, u16 id);
void frontGetPageSize(EditorPage *page, int *sz);
void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, int col);
void dlFillRectangle(int x1, int y1, int x2, int y2, int col);
void menuitemHighlight(EditorPage *page);
void guiDrawImage(int img, float x, float y, int col);
EditorMenuEntry *menuitem(void *m, u16 id);
MenuBox *isinlist(void *m, u16 id);
void gvSetValue(MenuValue *gv, int val);
void mmDrawCursor(void);
void mmExitMenu(EditorPage *page);



void frontPageSet(int idx, void *pd);
/* Other units export many of these names, so the copies of this file are static. Their definitions are with the other
   data. */
static MenuPageDef message_page;
static int (*msgbox_func)(void);
static int msgbox_colour;
static char msgbox_msg[1024];
static unsigned char mfstate;
static int curmapentry;
static int numdispfiles;
static MapFileMenu mapfile_menu;

#ifdef VERSION_US_2_0
/* mm_draw.c defines mmArrow and mmValueFormat in this version, so this unit's small data starts 4 bytes off an 8 byte
   boundary and the compiler cannot place slotFmt right after firstmap. It stays in assembly. */
__asm__(".set slotFmt, firstmap + 4\n"
        ".set emptyName, slotFmt + 8\n"
        ".include \"asm/data/mapmaker/mm_menus.c.0/sdata.s\"");
#endif
#ifdef VERSION_US_1_1
/* front_mpg.c and libpad.c export a sampleMaps and a versionError, so the copies of this file take other names. */
#define sampleMaps mmSampleMaps
#define versionError mmVersionError
/* Tileset, tune and file page strings, addressed by the menu tables and by name. */
char spaceportName[16] __attribute__((section(".rodata"))) = "Spaceport";
char industrialName[16] __attribute__((section(".rodata"))) = "Industrial";
char chemicalPlantName[16] __attribute__((section(".rodata"))) = "Chemical Plant";
char compoundName[16] __attribute__((section(".rodata"))) = "Compound";
char spaceshipName[16] __attribute__((section(".rodata"))) = "Spaceship";
char spacewaysName[16] __attribute__((section(".rodata"))) = "Spaceways";
char buildingSiteName[16] __attribute__((section(".rodata"))) = "Building Site";
char planetXName[16] __attribute__((section(".rodata"))) = "Planet-X";
char cyberdenName[16] __attribute__((section(".rodata"))) = "Cyberden";
char graveyardName[16] __attribute__((section(".rodata"))) = "Graveyard";
char theBankName[16] __attribute__((section(".rodata"))) = "The Bank";
char gridIntensityName[16] __attribute__((section(".rodata"))) = "Grid Intensity";
char mmEnterDescText[24] __attribute__((section(".rodata"))) = "Enter Map Description:";
char mmUnnamedMap[16] __attribute__((section(".rodata"))) = "Unnamed map";
char editDescText[24] __attribute__((section(".rodata"))) = "Edit Map description...";
char tileSetName[16] __attribute__((section(".rodata"))) = "Tile Set";
char gameModesText[16] __attribute__((section(".rodata"))) = "Game modes:";
char newFileText[16] __attribute__((section(".rodata"))) = "[ New File ]";
char noMapsText[24] __attribute__((section(".rodata"))) = "No TimeSplitters Maps.";
char deleteHintText[24] __attribute__((section(".rodata"))) = "^3 Back   ^4 Delete Map";
char mmDeletingText[16] __attribute__((section(".rodata"))) = "Deleting";
char mmMapsPath[48] __attribute__((section(".rodata"))) = "/BASLUS-20090-TS1-MAP/BASLUS-20090-TS1-MAP";
char loadTitle[24] __attribute__((section(".rodata"))) = "Load MapMaker Map";
char saveTitle[24] __attribute__((section(".rodata"))) = "Save MapMaker Map";
char sampleMaps[16] __attribute__((section(".rodata"))) = "SAMPLE MAPS";
char dirError[32] __attribute__((section(".rodata"))) = "Directory is corrupt.\n`^2 OK";
char cardError[32] __attribute__((section(".rodata"))) = "There is no MEMORY CARD\n`^2 OK";
char retryFmt[48] __attribute__((section(".rodata"))) = "MEMORY CARD (PS2) in\n%s\nis unformatted.\n`^2 OK";
char slotFmt[16] __attribute__((section(".rodata"))) = "Maps on %s";
char deleteFmt[88] __attribute__((section(".rodata"))) = "Are you sure you want to delete\n~%s\nfrom MEMORY CARD (PS2) in\n%s ?\n`^2 YES   ^3 NO";
char versionError[40] __attribute__((section(".rodata"))) = "DEV.MSG : Map file version outdated\n";
char overwriteFmt[88] __attribute__((section(".rodata"))) = "Do you want to overwrite the map\n~%s\non MEMORY CARD (PS2) in\n%s ?\n`^1 YES   ^3 NO";
char savedText[24] __attribute__((section(".rodata"))) = "Save completed.\n`^2 OK";
char crcFmt[64] __attribute__((section(".rodata"))) = "TimeSplitters Map\n~%s\nmay be corrupted.\nLoad failed.\n`^2 OK";
char loadedText[24] __attribute__((section(".rodata"))) = "Load completed.\n`^2 OK";
char outdatedText[40] __attribute__((section(".rodata"))) = "Map file version outdated.\n`^2 OK";
#else
char mmUnnamedMap[16] __attribute__((section(".rodata"))) = "Unnamed map";
#ifdef VERSION_EU
char mmMapsPath[48] __attribute__((section(".rodata"))) = "/BESLES-50078-TS1-MAP/BESLES-50078-TS1-MAP";
#else
char mmMapsPath[48] __attribute__((section(".rodata"))) = "/BASLUS-20090-TS1-MAP/BASLUS-20090-TS1-MAP";
#endif
/* mm_files.h reads the four formats below at offsets from mmMapsPath, so they MUST stay right after it. */
char mmRetryText[16] __attribute__((section(".rodata"))) = "%s\n%s\n%s\n`%s";
char mmDeleteText[24] __attribute__((section(".rodata"))) = "%s\n~%s\n%s\n%s ?\n`%s";
char mmVersionText[40] __attribute__((section(".rodata"))) = "DEV.MSG : Map file version outdated\n";
char mmCrcText[32] __attribute__((section(".rodata"))) = "%s\n~%s\n%s\n%s\n`%s";
#endif

/**
 * Closes the top menu page and hands control back to whatever lies under it.
 * @behavior Stores the cursor item in the page definition and lowers numpages. When no page
 *     remains it clears editflags bit 8 and restores the map cursor; while bit 8 stays set it
 *     clears front flags 1 and 2.
 * @param page top page, the one being closed
 */
void mmExitMenu(EditorPage *page) {
    EditorFrontCtl *f = front;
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


void textPrint(int *x, int *y, char *s, int col);
int textSelect(int f);
void textOutline(int x, int y, char *s, int col, int col2);

/**
 * Draws the label of a menu item so its state shows in its colour.
 * @behavior Picks flagged, disabled, highlighted or normal colours from the item flags, uses the
 *     big font for flag 0x100 and draws an arrow left of the back item (id 0x8000).
 * @param box text box holding the item and a non null label
 */
void drawmenuitemtext(TextBox *box) {
    EditorMenuEntry *item = box->item;
    int pos[2];
    int fg, bg;
    int prev = textSelect((item->itemflags & 0x100) ? menuitem_bigfont : menuitem_normalfont);
    pos[0] = window.x0 + box->x;
    pos[1] = window.y0 + box->y;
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
        int offset = (36 >> window.xwide) - 6;
        int col = (item->itemflags & 0x4000) ? 0x3f3f3f80 : 0x7f7f7f80;
        pos[0] = pos[0] - offset;
        textPrint(&pos[0], &pos[1], mmArrow, col);
    }
    if (item->itemflags & 0x100)
        textSelect(prev);
}

void drawSlider(int x, int y, int value, int max, int enabled);
char *gvGetStringValue(MenuValue *value);
char *vafmt(char *format, ...);
int textWidth(char *str);


/**
 * Draws a menu item together with the control for its value.
 * @behavior Draws the label if any. Items with flag 4 then get a slider (flag 8) or the value
 *     text, with left and right arrows unless disabled.
 * @param ptr TextBox of the item
 * @note The code pins many values to fixed registers to match the original.
 */
void drawMenuItem(void *ptr) {
    TextBox *box = ptr;
    EditorMenuEntry *item = box->item;
    MenuValue *gv;
    register int x, left __asm__("$18");
    int fg, bg, old, y, right;
    char *label;
    if (box->label) drawmenuitemtext(box);
    if (item->itemflags & 4) {
        gv = item->data;
        if (item->itemflags & 8) {
            drawSlider(box->x, box->y + 14, gv->value - gv->min, gv->max - gv->min,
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
                    int origin = window.x0;
                    x = box->x;
                    if (item->itemflags & 0x8000) {
                        int xx = x + 252;
                        x = xx + origin;
                    } else {
                        int xx = x + 300;
                        x = xx + origin;
                    }
                } else
                    x = fixed;
            }
            left = x;
            y = window.y0 + box->y;
            textOutline(left - textWidth(label), y, label, fg, bg);
            if (!(item->itemflags & 0x40)) {
                int found = 0;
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
                    int delta = gv->rightOffset;
                    int xx = x + delta;
                    int yy = box->y + 3;
                    int alt = right;
                    if (!delta) xx = alt;
                    guiDrawImage(21, xx, yy, fg);
                }
            }
            if (item->itemflags & 0x100) textSelect(old);
        }
    }
}


void textSize(int *w, int *h, char *s);
void makebox(IBx *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
void drawMenuItem(void *);
/**
 * Sizes and fills the draw box of one menu item.
 * @behavior Measures the text, gives value items a fixed width of 252 or 332, and creates a box
 *     drawn by drawMenuItem.
 * @param b box to fill
 * @param p position of the item
 * @param it item definition
 * @note Outside the US 1.1 build a text value below 1246 is a language table index rather than a
 *     string.
 */
void menuitemmake(IBx *b, IPt *p, IIt *it) {
    int x = p->x;
    int y = p->y;
    int sz[2];
    sz[0] = 0;
    sz[1] = 0;
    if (it->text) {
        int sel = (it->itemflags & 0x100) ? textSelect(menuitem_bigfont) : -1;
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
    if (it->itemflags & 4) {
        sz[0] = (it->itemflags & 0x8000) ? 252 : 332;
    }
    makebox(b, x, y, sz[0], sz[1], it->id, 0, drawMenuItem);
    b->item = it;
#ifdef VERSION_US_1_1
    b->text = it->text;
#else
    if ((int)it->text < 1246) {
        b->text = languages[cur_language][(int)it->text];
    } else {
        b->text = it->text;
    }
#endif
}


/**
 * Builds boxes for the visible rows of a scrolling list.
 * @behavior Makes one box per row from the scroll position of the current page depth, 10 pixels
 *     apart, up to the visible row count or the end of the list.
 * @param boxes output box array with room for the visible rows
 * @param m list header followed by its items
 * @return number of boxes made
 */
int menulistmake(IBx *boxes, EditorMenuBlock *m) {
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
 * Lays out a whole menu into draw boxes.
 * @behavior Expands list entries (flag 2) with menulistmake and places every other item from its
 *     offsets; flag 0x20 spaces an item from the previous one by the font height.
 * @param boxes output IBx array, large enough for every visible item
 * @param m menu layout header followed by its items
 * @return number of boxes made
 */
int menumake(void *boxes, void *m) {
    IBx *b = boxes;
    IBx *start = b;
    MenuLayout *menu = m;
    IPt p;
    int i;
    IIt *it = (IIt *)(menu + 1);
    for (i = 0; i < menu->count; i++, it++) {
        if (it->itemflags & 2) {
            b += menulistmake(b, it->data);
        } else {
            p.x = menu->x + it->ox;
            if (it->itemflags & 0x20)
                p.y += (short)it->oy + ((fontflags & 1) ? curfont[3] >> 1 : curfont[3]) - 2;
            else
                p.y = menu->y + it->oy;
            menuitemmake(b++, &p, it);
        }
    }
    return b - start;
}
static void menutick(EditorPage *page, void *m);
/**
 * Turns one frame of pad input into cursor moves, value changes and menu actions.
 * @behavior Follows the item links on directions, scrolls lists, changes values left and right,
 *     opens a sub page or leaves on confirm (0x40) and leaves on back (0x10) when the menu has a
 *     back item. Plays the matching sounds.
 * @param page page that owns the cursor; nothing happens while its cursor is 0
 * @param m menu layout that holds the items
 */
static void menutick(EditorPage *page, void *m) {
    EditorMenuEntry *mi;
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
        EditorMenuEntry *items = (EditorMenuEntry *)(box + 1);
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
            if (((MenuValue *)mi->data)->flags & 2) {
                step *= 655;
            }
            step >>= 5;
            if (step) {
                soundStart(141, 0);
                gvSetValue((MenuValue *)mi->data, ((MenuValue *)mi->data)->value + step);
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

static void pagebackgroundGfx(EditorPage *page);
/**
 * Frames a menu page and marks the selected row on the top page.
 * @behavior Writes the page extent to menusize, and to pagemargins while front flag 2 is set,
 *     draws the frame, and on the top page draws the highlight bar and pointer.
 * @param page page to draw
 */
static void pagebackgroundGfx(EditorPage *page) {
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
            r[1] = window.y0 + b->y + 1;
            r[2] = menusize[2] - 2;
            r[3] = window.y0 + b->y + b->h - 1;
            dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
            if (0) { *(volatile int *)r; }
        }
        menuitemHighlight(page);
        if (b != 0 && page->cur != 0x8000) {
            guiDrawImage(3, (float)(window.x0 + b->x - 30), (float)(window.y0 + b->y + 2), flashalpha | 0x7f7f7f00);
        }
    }
}


/**
 * Gets the music tune chosen in the settings menu, for storing with the map.
 * @behavior Reads disptunenums at the index held by gv_tune.
 * @return tune number
 */
int mmGetTuneNum(void) {
    return disptunenums[gv_tune.value];
}

/**
 * Makes the settings menu show a given tune, as when a map is loaded.
 * @behavior Sets gv_tune to the entry among the 24 in disptunenums that holds the number; leaves
 *     it unchanged when none does.
 * @param tune tune number to select
 */
void mmSetTuneNum(int tune) {
    unsigned int i;
    for (i = 0; i < 24; i++) {
        if (disptunenums[i] == tune) {
            gvSetValue(&gv_tune, i);
        }
    }
}
static int messageGetState(void);
/**
 * Lets a waiting page learn how the last message box was answered.
 * @behavior Reads msgbox_state with no side effects.
 * @return 0 while open, 1 when accepted, 2 when cancelled
 */
static int messageGetState(void) { return msgbox_state; }

static void messagePageDraw(void);
/**
 * Draws the message box and its text.
 * @behavior Draws zoom box 0 and, once it has finished opening, the copied message.
 */
static void messagePageDraw(void) {
    zoomboxGfx(0);
    if (zoomboxes[0].timer == 0) {
        guiDrawFormattedText(msgbox_msg, zoomboxes[0].x + 16, zoomboxes[0].y + 3, 1, msgbox_colour, 80);
    }
}

static int defaultmessagetick(void);
/**
 * Dismisses a plain message box from the pad.
 * @behavior Reads new button presses; 0x40 or 0x10 accepts.
 * @return 1 when one of them was pressed, otherwise 0
 */
static int defaultmessagetick(void) {
    return ((unsigned int)(joyNewBut(0) & 0x50)) > 0;
}

static void messagePageTick(void);
/**
 * Runs an open message box until it is answered.
 * @behavior Keeps the mouse in the box and polls the check function or the default. A nonzero
 *     result plays a sound, closes the page, clears editflags bit 0x4000 and restores the saved
 *     front flags.
 */
static void messagePageTick(void) {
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



void zoomboxInit(int idx, int *rect, int colour);

/**
 * Opens a modal message box in the middle of the window.
 * @behavior Copies the text, sizes a box around it, pushes the message page, saves the front flags
 *     and sets editflags bit 0x4000.
 * @param msg terminated text; at most 1023 bytes are shown
 * @param colour text colour
 * @param func check function polled each frame, returning 0 to stay open, 1 to accept or 2 to
 *     cancel; null uses the default
 * @hazard Only one message can be tracked, so a second call replaces the pending check function.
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
    r[0] = window.xc - r[4] / 2;
    r[1] = window.yc - r[5] / 2;
    r[2] = r[0] + r[4];
    r[3] = r[1] + r[5];
    zoomboxInit(0, r, 10368);
    frontPageSet(front->numpages, &message_page);
    front->flags |= 2;
    mmcursor = CursorDefault;
    editflags |= 0x4000;
}
/**
 * Runs the settings page.
 * @behavior Buttons 0x900 close it; otherwise handles menu input and rebuilds its boxes.
 * @param page settings page
 */
void settingsPageTick(EditorPage *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    menutick(page, &settings_menu);
    page->boxCount = menumake((void *)page->boxes, &settings_menu);
}
/**
 * Draws the map description entry page.
 * @behavior Draws the page frame and, once the editor has started, the string editor.
 * @param page page to draw
 */
void mmenterdescPageDraw(EditorPage *page) {
    pagebackgroundGfx(page);
    if (mfstate == 1) {
        stringeditDraw(0, page, 1);
    }
}



char *strcpy(char *d, const char *s);
void stringeditStart(int mode, char *buf, int max, int, int w, int x, int y);
void stringeditSet(int mode);
/**
 * Lets the player type the map description.
 * @behavior Starts the string editor on the first tick. Accept copies the text to mapdesc and
 *     gives an unnamed map the default name; accept or cancel closes the page.
 * @param page page being ticked
 */
void mmenterdescPageTick(EditorPage *page) {
    switch (mfstate) {
    case 0:
        strcpy(tempmapdesc, mapdesc);
        stringeditStart(0, tempmapdesc, 127, 3, 320, window.x0 + 160, window.y0 + 40);
        stringeditSet(0);
#ifdef VERSION_US_1_1
        textbox->text = mmEnterDescText;
#else
        textbox->text = languages[cur_language][467];
#endif
        mfstate = 1;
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
 * Runs the map settings page.
 * @behavior Buttons 0x900 close it. Confirming item 3 resets mfstate so the description editor
 *     starts afresh; then handles menu input and rebuilds the boxes.
 * @param page map settings page
 */
void mapsettingsPageTick(EditorPage *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    if ((joyNewBut(0) & 0x40) && page->cur == 3) {
        mfstate = 0;
    }
    menutick(page, &mapsettings_menu);
    page->boxCount = menumake((void *)page->boxes, &mapsettings_menu);
}


/**
 * Shows which game modes the map can be tried in.
 * @behavior Draws the frame, an available or unavailable icon by each of four modes and a help
 *     note while an unavailable one is selected.
 * @param page page to draw
 */
void testmapPageDraw(EditorPage *page) {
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



int mmCheckGameModes(int flags);

/**
 * Lets the player try the map in a game mode it supports.
 * @behavior Refreshes the mode names and availability. Confirming an available mode saves the map
 *     to mmtempbuffer and starts a game reset, with four players for modes 2 and 5; an unavailable
 *     one shows why. Buttons 0x900 close the page.
 * @param page page being ticked
 */
void testmapPageTick(EditorPage *page) {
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
                /** Game setup block handed to the test run, addressed by word and by byte. */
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
    menutick(page, &testmap_menu);
    page->boxCount = menumake((void *)page->boxes, &testmap_menu);
}
/**
 * Draws the map name entry page.
 * @behavior Draws the page frame and the string editor.
 * @param page page to draw
 */
void mapnameeditPageDraw(EditorPage *page) {
    pagebackgroundGfx(page);
    stringeditDraw(0, page, 1);
}
/**
 * Runs the map name entry page.
 * @behavior Ticks the string editor and closes the page once it is accepted or cancelled.
 * @param page page being ticked
 */
void mapnameeditPageTick(EditorPage *page) {
    stringeditTick(0, page);
    if (textbox->accepted || textbox->cancelled) {
        front->numpages--;
    }
}
/**
 * Message check for a yes or no question.
 * @behavior Reads new button presses on pad 0.
 * @return 1 for 0x40, 2 for 0x10, otherwise 0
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
 * Message check for questions that need the circle button, so an overwrite is not confirmed by
 * habit.
 * @behavior Reads new button presses on pad 0.
 * @return 1 for circle (0x20), 2 for triangle (0x10), otherwise 0
 */
int circleYesTriangleNo(void) {
    if (joyNewBut(0) & 0x20) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}



int crcCalc(void *p, int n);
void mcseqSave(int a, char *name, int b, char *path, void *dir, int size, int c);
/**
 * Writes the changed map directory back to the memory card.
 * @behavior Raises the revision, refreshes the checksum, starts the save, moves the file page to
 *     state 14 and records in editflags bit 0x20000 whether this follows a delete.
 * @param a nonzero after a delete, which shows the deleting text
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
    mfstate = 14;
    if (a) {
        editflags |= 0x20000;
    }
}


int mcseqPollCount(void);
char *rtcFormatTime(int time);
int textWidth(char *str);

/**
 * Draws the load and save list of the map files.
 * @behavior Draws the frame and, while the list is usable, the highlight, scroll arrows and, for
 *     card files, the date and time of each entry.
 * @param page page to draw
 * @note The frame is taller in the EU build.
 */
void mapfilePageDraw(EditorPage *page) {
#ifdef VERSION_EU
    const int fileHeight = 180;
#else
    const int fileHeight = 160;
#endif
    int r[4];
    int col;
    FileBox *b;
    int i;
    r[0] = (short)mapfile_menu.x - 20;
    r[2] = (short)mapfile_menu.x + 510;
    r[1] = (short)mapfile_menu.y - 5;
    r[3] = (short)mapfile_menu.y + fileHeight;
    col = page - front->pages == front->numpages - 1 ? 0x7f7f7f7f : 0x3f3f3f7f;
    zoomboxDraw(r[0], r[1], r[2], r[3], 10368, col);
    if ((u32)(mfstate - 3) < 2 && ((editflags & 0x10000) || mcseqPollCount() > 0)) {
        int col = ((flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
        if (page - front->pages == front->numpages - 1) {
            b = (FileBox *)frontGetBox(page, page->cur);
            if (b) {
                int y = window.y0 + b->y;
                dlFillRectangle(r[0] + 20, y + 1, r[2], y + b->h - 1, flashalpha | 0x8000);
            }
            menuitemHighlight(page);
        }
        if (firstmap > 0)
            guiDrawImage(6, window.xc, (short)mapfile_menu.y + 16, col);
        if (firstmap < numlistentries - numdispfiles)
            guiDrawImage(5, window.xc, (short)mapfile_menu.y + (fileHeight - 33), col);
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
 * Drives loading, saving and deleting maps on the memory card, one asynchronous step per frame.
 * @behavior Runs the mfstate machine: reads the directory (or offers built in maps), handles the
 *     list, naming and confirmations, then saves, deletes or loads and verifies the map, replacing
 *     the current one on load.
 * @param page file page being ticked
 * @note editflags bit 0x800 selects load rather than save, and bit 0x10000 the built in map list.
 */
void mapfilePageTick(EditorPage *page) {
    FileItem *item;
    int i, y, len, state, offset, crc;
    char *title;

    /* Opening the directory starts a card request. Later ticks handle its result. */
    switch (mfstate) {
    case 0:
        if (mapdir1->revision) {
            mfstate = 2;
            return;
        }
        mcseqUnvalidateCards();
        title = editflags & 0x800 ? FILE_TEXT(486, loadTitle) : FILE_TEXT(487, saveTitle);
        mcseqLoad(1, title, 0, mmMapsPath, mapdir1, mmfileDirSize(), 0);
        if (editflags & 0x800) mcseqAddOption((int)FILE_TEXT(488, sampleMaps));
        if (!(editflags & 0x800)) mcseq_flags |= 32;
        mfstate = 1;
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
                mfstate = 2;
                return;
            }
            mfstate = 2;
            return;
        case 9:
            mmfileDirBuiltinMaps();
            mfstate = 2;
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
            mfstate = 2;
            return;
        case 6:
#ifdef VERSION_US_1_1
            mmStartMessage((u8 *)vafmt(retryFmt, mcseqSlotGetLongName()),
#else
            mmStartMessage((u8 *)vafmt(retryFmt, languages[cur_language][969], mcseqSlotGetLongName(),
                languages[cur_language][970], languages[cur_language][971]),
#endif
                0x6464647f, confirmyesno);
            mfstate = 16;
            return;
        default:
            mmfileDirReset();
            mapdir1->revision = 1;
            mfstate = 2;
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
        mfstate = 4;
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
            mfstate = 3;
            break;
        } else if (page->cur == numdispfiles && (front->flags & 8)) {
            soundStart(140, 0);
            if (++firstmap > numlistentries - 10) {
                firstmap = 0;
                page->cur = 1;
            }
            front->flags = (int)front->flags & ~60;
            mfstate = 3;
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
            mfstate = 5;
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
                    mfstate = 17;
                    return;
                }
            } else {
                if (newfileentry && entrynum == -1) {
                    editflags &= ~0x200000;
                    if (mapdir1->numentries < 100) {
                        entryinfo.name[0] = emptyName[0];
                        entryinfo.block = mmfileGetFreeBlock();
                        entryinfo.size = 0;
                        mfstate = 8;
                    } else soundStart(142, 0);
                    return;
                }
                mfstate = 6;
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
            mfstate = 2;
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
            0x6464647f, circleYesTriangleNo);
        __builtin_memcpy(&entryinfo, &mapdir1->entries[entrynum], sizeof(entryinfo));
        mfstate = 7;
        newmap = 0;
    case 7:
        switch (messageGetState()) {
        case 0:
            break;
        case 1:
            mfstate = 10;
            break;
        case 2:
            if (editflags & 0x200000) mfstate = 8;
            else mfstate = 2;
            break;
        }
        break;
    case 8:
        newmap = 1;
        stringeditStart(0, entryinfo.name, 31, 1, 264, 0, 0);
        frontPageSet(front->numpages, &mapnameedit_page);
        front->flags = (int)front->flags & ~3;
        mfstate = 9;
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
                        mfstate = 6;
                        break;
                    }
                }
                if (i >= mapdir1->numentries) mfstate = 10;
            } else mfstate = 2;
        } else if (textbox->cancelled) mfstate = 2;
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
                mfstate = 12;
                break;
            }
        } else {
            mmExitMenu(page);
            return;
        }
    case 11:
        mcseqSave(2, FILE_TEXT(473, mmSavingText), 0, mmMapsPath, mmtempbuffer,
            entryinfo.size, mmfileOffset(entryinfo.block));
        mfstate = 13;
        break;
    case 12:
        if (mcseqGetState() != 3) return;
        switch (mcseqGetResult()) {
        case 1:
            mapdir1->revision++;
            mfstate = 11;
            return;
        case 7:
            mcseqWindowClose();
            mmStartMessage((u8 *)mcseqGetMsg(12), 0x6464647f, 0);
            mfstate = 2;
            return;
        case 8:
            mcseqWindowClose();
            mfstate = 2;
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
            mfstate = 2;
            return;
        case 8:
            mcseqWindowClose();
            mfstate = 2;
            return;
        default:
saveError:
            mcseqWindowClose();
            mmStartMessage((u8 *)mcseqGetMsg(6), 0x6464647f, confirmyesno);
            mfstate = 15;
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
            mfstate = 2;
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
            mfstate = 0;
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
        mfstate = 2;
        break;
    }
    page->boxCount = menumake((void *)page->boxes, &mapfile_menu);
}
#undef FILE_TEXT
#ifdef VERSION_US_1_1
/* Main menu item labels and the texts of its confirmation boxes. */
char quitItemText[16] __attribute__((section(".rodata"))) = "Quit MapMaker";
char saveItemText[16] __attribute__((section(".rodata"))) = "Save Map...";
char loadItemText[16] __attribute__((section(".rodata"))) = "Load Map...";
char optionsItemText[16] __attribute__((section(".rodata"))) = "Options...";
char clearItemText[16] __attribute__((section(".rodata"))) = "Clear Map";
char centerItemText[16] __attribute__((section(".rodata"))) = "Center Map";
char undoItemText[24] __attribute__((section(".rodata"))) = "Undo last change";
char previewItemText[16] __attribute__((section(".rodata"))) = "Preview Map...";
char settingsItemText[16] __attribute__((section(".rodata"))) = "Map Settings...";
u8 mmClearText[64] __attribute__((section(".rodata"))) = "Are you sure you want to clear the map ?\n`^2 YES   ^3 NO";
u8 mmInfoText[272] __attribute__((section(".rodata"))) = "Left analog stick - Move cursor\nRight analog stick - Pan map\nR1 / R2 - Zoom Out / In\nL1 / L2 - Move to Upper / Lower Floor\n^2 - Insert Tile / Item / Light\n^2 (HOLD DOWN) - Lasso Selection\n^1 - Rotate / Mark / Unmark\n^3 - Delete / Cancel Selection\n^4 - Copy Object\n";
u8 mmQuitText[112] __attribute__((section(".rodata"))) = "You have made changes that have not been saved.\nAre you sure you want to quit the MapMaker ?\n^2 YES   ^3 NO";
#endif
/**
 * Opens the editor's main menu.
 * @behavior Sets the first menu page, sets editflags bit 8, clears front flags 1 and 2 and plays
 *     the open sound.
 */
void mmStartMainMenu(void) {
    frontPageSet(0, &mmmain_page);
    front->flags = (int)front->flags & ~3;
    editflags |= 8;
    soundStart(140, 0);
}
/**
 * Leaves the editor while keeping the map for the next visit.
 * @behavior Saves the map into the undo buffer and starts a game reset to level 102.
 */
void exitmapmaker(void) {
    MapResetParms parms;
    mmBackupMap();
    memset(&parms, 0, sizeof(parms));
    parms.levelnum = 102;
    gameDeferedReset(&parms);
}
/**
 * Message check for the quit question.
 * @behavior Accepting sets editflags bit 0x8000, which the main menu acts on.
 * @return 1 for 0x40, 2 for 0x10, otherwise 0
 */
int quitconfirmfunc(void) {
    if (joyNewBut(0) & 0x40) {
        editflags |= 0x8000;
        return 1;
    }
    return (joyNewBut(0) & 0x10) ? 2 : 0;
}
/**
 * Message check for the clear map question.
 * @behavior Accepting saves an undo copy, clears the map, resets the view and sets curmapentry to
 *     0.
 * @return 1 for 0x40, 2 for 0x10, otherwise 0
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
 * Dims a menu page that another page covers.
 * @behavior Fills the menusize rectangle with a shade when the page is not on top.
 * @param page page just drawn
 */
void menuPageDrawAfter(EditorPage *page) {
    if ((page - front->pages) != front->numpages - 1) {
        dlFillRectangle(menusize[0], menusize[1], menusize[2], menusize[3], 10304);
    }
}


void mmUndoMap(void);
#ifdef VERSION_US_1_1

#else
#define mmClearText ((u8 *)languages[cur_language][997])
#define mmInfoText ((u8 *)languages[cur_language][998])
#define mmQuitText ((u8 *)languages[cur_language][999])
#endif

/**
 * Runs the main menu and carries out its commands.
 * @behavior Enables items to suit the map, then on confirm runs undo, centre, clear, information,
 *     load, save or quit. Buttons 0x910 close the menu, and once quit is set it leaves the editor.
 * @param page main menu page
 */
void mmmainPageTick(EditorPage *page) {
    EditorMenuEntry *mi = menuitem(&mmmain_menu, page->cur);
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
            mfstate = 0;
            editflags |= 0x800;
            break;
        case 8:
            mmfileDirReset();
            mfstate = 0;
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
    menutick(page, &mmmain_menu);
    page->boxCount = menumake((void *)page->boxes, &mmmain_menu);
}
#ifdef VERSION_US_1_1
/* Item names and messages of the pad item wheel. */
char bagKnockOutName[16] __attribute__((section(".rodata"))) = "Bag (KnockOut)";
char bagTagName[16] __attribute__((section(".rodata"))) = "Bag (BagTag)";
char bagBaseName[16] __attribute__((section(".rodata"))) = "Bag Base";
char mmLimitFormat[40] __attribute__((section(".rodata"))) = "Can not place more than %d\n~%s.\n`^2 OK";
u8 mmFullText[40] __attribute__((section(".rodata"))) = "No more free memory.\n`^2 Ok";
#else
char mmLimitFormat[32] __attribute__((section(".rodata"))) = "%s %d\n~%s\n`^2 OK";
#endif


/**
 * Builds a wheel style menu that shows the current item between its neighbours.
 * @behavior Steps rolloffset toward 0, makes boxes for the visible items, adding the one scrolling
 *     out, and disables every entry but the current one.
 * @param b output box array
 * @param menu menu layout header followed by its items
 * @param id id of the current item
 * @param single nonzero to show only the current item
 * @return number of boxes made, 0 when id is not in the menu
 * @hazard While scrolling, the neighbour links of the current item MUST be valid.
 */
int rollmenumake(IBx *b, MenuLayout *menu, u16 id, int single) {
    IBx *start = b;
    IPt p;
    int i;
    EditorMenuEntry *it, *up, *down, *cur = menuitem(menu, id);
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
    it = (EditorMenuEntry *)(menu + 1);
    for (i = 0; i < menu->count; i++, it++) {
        if (it != cur) it->itemflags |= 0x40;
        else it->itemflags &= ~0x40;
    }
    return b - start;
}

/**
 * Draws the selection marks of the pad item wheel.
 * @behavior Draws the highlight bar, item highlight and pointer, shifted by the scroll offset.
 * @param page page to draw
 */
void padactPageDraw(EditorPage *page) {
    FrontBox *b = frontGetBox(page, page->cur);
    if (b) {
        int r[4];
        r[0] = b->x + 2;
        r[1] = window.y0 + b->y + 1 - rolloffset;
        r[2] = r[0] + 250;
        r[3] = r[1] + b->h - 2;
        dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
    }
    menuitemHighlight(page);
    if (b && page->cur != 0x8000) {
        guiDrawImage(3, (float)(window.x0 + b->x - 30), (float)(window.y0 + b->y + 2 - rolloffset), flashalpha | 0x7f7f7f00);
    }
}




#ifdef VERSION_US_1_1

#define PAD_FULL_TEXT mmFullText
#else
#define PAD_FULL_TEXT ((u8 *)languages[cur_language][871])
#endif
PadItem *objFindItem(PadObject *, int, int);
void mmFreeItem(PadObject *, PadItem *);
PadItem *mmNewItem(PadObject *, u16, int);
void mmItemGroupCount(void *, int *);
char *mmItemGroupName(int);
void mmSetpadicon(EditorPadSlot *);
int mmMapCost(void);
unsigned int mmCalcFileSize(void);

/**
 * Lets the player choose what a pad of the zoomed tile holds.
 * @behavior 0x80 turns the wheel to the pad's current item. Confirm removes it or places the
 *     chosen one, refusing past a group limit or the map budget. The first change saves an undo
 *     copy.
 * @param page page being ticked
 * @hazard Confirm requires aimpadinfo to be non null.
 * @bug The old item is discounted from its group when its type is not 0: an empty pad reads
 *     itemdefs[-1], and a type 0 item stays counted.
 */
void padactPageTick(EditorPage *page) {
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
                    mmBackupMap();
                    editflags |= 0x2000;
                }
                mmFreeItem(zoomtileobj, item);
                mmSetpadicon(aimpadinfo);
            }
        } else {
            int type = -1;
            switch (page->cur) {
            case 2: type = gv_padactstart.value; break;
            case 3: type = gv_padactdrop.value + 5; break;
            case 4: type = gv_padacthealth.value + 15; break;
            case 5: type = 14; break;
            case 6: type = 15; break;
            case 7: type = gv_padactarmour.value + 17; break;
            case 8: type = gv_padactgun.value + 8; break;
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
                        mmBackupMap();
                        editflags |= 0x2000;
                    }
                    if (mmMapCost() + 1 > 5000 || mmCalcFileSize() + 4 > 8188) {
                        mmStartMessage(PAD_FULL_TEXT, 0x7f7f3c7f, 0);
                    } else {
                        item = objFindItem(zoomtileobj, *aimpadinfo->id, -1);
                        if (item) mmFreeItem(zoomtileobj, item);
                        if (mmNewItem(zoomtileobj, *aimpadinfo->id, type))
                            mmSetpadicon(aimpadinfo);
                        else
                            mmStartMessage(PAD_FULL_TEXT, 0x7f7f3c7f, 0);
                    }
                }
            }
        }
    }
    menutick(page, &padact_menu);
    if (page->cur != padactcuritem) {
        EditorMenuEntry *prev = menuitem(&padact_menu, padactcuritem);
        if (page->cur == prev->dir[0]) rolloffset = -10;
        else if (page->cur == prev->dir[1]) rolloffset = 10;
    }
    page->boxCount += rollmenumake((IBx *)page->boxes + page->boxCount, &padact_menu, page->cur, 0);
}

/* Small data, in the order of the original. */
#ifndef VERSION_US_2_0
/** Arrow drawn left of the back item; mm_draw.c defines it in US 2.0. */
char mmArrow[] = "^3";
/** Number format of slider values; mm_draw.c defines it in US 2.0. */
char mmValueFormat[] = "%d";
#endif
#ifdef VERSION_US_1_1
/* Short names of the menu tables; the longer ones are in .rodata. */
char alienName[8] = "Alien";
char gothicName[8] = "Gothic";
char virtualName[8] = "Virtual";
char mallName[8] = "Mall";
char docksName[8] = "Docks";
char warzoneName[8] = "Warzone";
char tombName[8] = "Tomb";
char villageName[8] = "Village";
char castleName[8] = "Castle";
char mansionName[8] = "Mansion";
char chineseName[8] = "Chinese";
char streetsName[8] = "Streets";
char defaultName[8] = "Default";
char backText[8] = "Back";
char musicText[8] = "Music";
char mmTestmapHelpText[8] = "^2 Help";
char backHintText[8] = "^3 Back";
/** Index of the first file row shown on the load and save page. */
static int firstmap = 0;
char mmSavingText[8] = "Saving";
char loadingText[8] = "Loading";
char emptyName[8] = "";
char helpText[8] = "Help";
/** Vertical scroll left to run on the pad item wheel, in pixels. */
int rolloffset = 0;
char greenName[8] = "GREEN";
char yellowName[8] = "YELLOW";
char blueName[8] = "BLUE";
char redName[8] = "RED";
char allName[8] = "All";
char hiName[8] = "Hi";
char lowName[8] = "Low";
char gunText[8] = "Gun";
char armorText[8] = "Armor";
char healthText[8] = "Health";
char startText[8] = "Start";
char clearText[] = "Clear";
/** Item of the pad item wheel that was current before this tick's input. */
u16 padactcuritem = 2;
#elif defined(VERSION_EU)
/** Index of the first file row shown on the load and save page. */
static int firstmap = 0;
/** Title of the file list: the card slot name. */
char slotFmt[] = "%s %s";
/** Empty string, the name of a map not yet named. */
char emptyName[] = "";
/** Vertical scroll left to run on the pad item wheel, in pixels. */
int rolloffset = 0;
/** Item of the pad item wheel that was current before this tick's input. */
u16 padactcuritem = 2;
#endif

/* The menu tables label their entries by string table index, or by string address in US 1.1. */
#ifdef VERSION_US_1_1
#define TEXT(index, string) string
#else
#define TEXT(index, string) ((char *)index)
#endif
/* The EU screen is taller, so some rows sit lower. */
#ifdef VERSION_EU
#define EU_ROW_NUDGE 1
#define SETTINGS_BACK_Y 12
#define DIR_BACK_Y 160
#define PADACT_MENU_Y 16
#else
#define EU_ROW_NUDGE 0
#define SETTINGS_BACK_Y 10
#define DIR_BACK_Y 140
#define PADACT_MENU_Y 14
#endif

/** Grid line intensity of the options menu, 0 to 127 and clamped. mmDrawGrid uses the low byte as the line alpha. */
MenuValue gv_gridintensity = { 48, 0, 127, 1 };
/** Names of the five tile sets. */
MenuChoice disp_tilesets[6] = {
    { 0, TEXT(921, virtualName) },
    { 1, TEXT(922, industrialName) },
    { 2, TEXT(923, gothicName) },
    { 3, TEXT(924, alienName) },
    { 4, TEXT(925, spaceportName) },
    { 0, 0 },
};
/** Music tune number of each entry of the tune menu. */
u8 disptunenums[24] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 22, 23, 24, 26,
};
/** Names of the tunes in disptunenums order. */
MenuChoice disp_tunes[25] = {
    { 0, TEXT(926, defaultName) },
    { 1, TEXT(927, gothicName) },
    { 2, TEXT(928, industrialName) },
    { 3, TEXT(929, virtualName) },
    { 4, TEXT(930, spaceportName) },
    { 5, TEXT(931, alienName) },
    { 6, TEXT(932, streetsName) },
    { 7, TEXT(933, theBankName) },
    { 8, TEXT(934, chineseName) },
    { 9, TEXT(935, graveyardName) },
    { 10, TEXT(936, cyberdenName) },
    { 11, TEXT(937, mansionName) },
    { 12, TEXT(938, planetXName) },
    { 13, TEXT(939, castleName) },
    { 14, TEXT(940, villageName) },
    { 15, TEXT(941, tombName) },
    { 16, TEXT(942, warzoneName) },
    { 17, TEXT(943, buildingSiteName) },
    { 18, TEXT(944, docksName) },
    { 19, TEXT(945, spacewaysName) },
    { 20, TEXT(946, spaceshipName) },
    { 21, TEXT(947, compoundName) },
    { 22, TEXT(948, chemicalPlantName) },
    { 23, TEXT(949, mallName) },
    { 0, 0 },
};
/** The tile set choice of the map settings page. */
MenuValue gv_tileset = { 1, 0, 4, 0, disp_tilesets, 0, 0, 0, -176, 0 };
/** The music tune choice of the map settings page, an index into disptunenums. */
MenuValue gv_tune = { 0, 0, 23, 0, disp_tunes, 0, 0, 0, -176, 0 };
/** Page of the modal message box. */
static MenuPageDef message_page = { (void (*)(EditorPage *))messagePageTick, (void (*)(EditorPage *))messagePageDraw, 0, 0 };
/** Header of the options menu. */
MenuLayout settings_menu = { 2, 140, 70 };
/** Rows of the options menu: grid intensity and back. */
EditorMenuEntry m0200[2] = {
    { TEXT(950, gridIntensityName), 0, 0, 1, 0xc, &gv_gridintensity, { 0, 0x8000, 0, 0 } },
    { TEXT(951, backText), 0, SETTINGS_BACK_Y, 0x8000, 0x21, &mmmain_page, { 1, 0, 0, 0 } },
};
/** Page of the options menu. */
MenuPageDef settings_page = { settingsPageTick, pagebackgroundGfx, 1, menuPageDrawAfter };
/** Page that edits the map description. */
MenuPageDef mmenterdesc_page = { mmenterdescPageTick, mmenterdescPageDraw, 0, 0 };
/** Header of the map settings menu. */
MenuLayout mapsettings_menu = { 4, 140, 70 };
/** Rows of the map settings menu: tile set, music, description and back. */
EditorMenuEntry m0300[4] = {
    { TEXT(952, tileSetName), 0, 0, 1, 4, &gv_tileset, { 0, 2, 0, 0 } },
    { TEXT(953, musicText), 0, EU_ROW_NUDGE, 2, 0x24, &gv_tune, { 1, 3, 0, 0 } },
    { TEXT(954, editDescText), 0, EU_ROW_NUDGE, 3, 0x21, &mmenterdesc_page, { 2, 0x8000, 0, 0 } },
    { TEXT(955, backText), 0, EU_ROW_NUDGE, 0x8000, 0x21, &mmmain_page, { 3, 0, 0, 0 } },
};
/** Page of the map settings menu. */
MenuPageDef mapsettings_page = { mapsettingsPageTick, pagebackgroundGfx, 1, menuPageDrawAfter };
/** Bot count variable with no value names; no menu item of this file points at it. */
MenuValue gv_numbots = { 0, 0, 8, 0, disp_none, 0, 0, 0, 0, 0 };
/** Game mode number behind each of the four modes of the test map page. */
u8 gamemodelist[8] __attribute__((section(".data"))) = { 3, 1, 2, 5 };
/** Header of the test map menu. */
MenuLayout testmap_menu = { 10, 140, 70 };
/** Rows of the test map menu: title, the four game modes (data holds each mode bit), back and four help slots. */
EditorMenuEntry m0400[10] = {
    { TEXT(956, gameModesText), 0, 0, 1, 0x100, 0, { 0, 0, 0, 0 } },
    { 0, 0, 14, 2, 0, (void *)4, { 0, 3, 0, 0 } },
    { 0, 0, 0, 3, 0x20, (void *)1, { 2, 4, 0, 0 } },
    { 0, 0, 0, 4, 0x20, (void *)2, { 3, 5, 0, 0 } },
    { 0, 0, 0, 5, 0x20, (void *)16, { 4, 0x8000, 0, 0 } },
    { TEXT(957, backText), 0, 0, 0x8000, 0x21, &mmmain_page, { 5, 0, 0, 0 } },
    { 0, 300, 14, 7, 0, 0, { 0, 0, 0, 0 } },
    { 0, 300, 0, 8, 0x20, 0, { 0, 0, 0, 0 } },
    { 0, 300, 0, 9, 0x20, 0, { 0, 0, 0, 0 } },
    { 0, 300, 0, 0xa, 0x20, 0, { 0, 0, 0, 0 } },
};
/** Page of the test map menu. */
MenuPageDef testmap_page = { testmapPageTick, testmapPageDraw, 2, menuPageDrawAfter };
/** Page that edits a map name. */
MenuPageDef mapnameedit_page = { mapnameeditPageTick, mapnameeditPageDraw, 0x7d00, 0 };
/** Template of the file list title row. */
static FileItem mi_dirtop = { titletop, 0, 0, 0, 0x100, 0, { 0, 0, 0, 0 } };
/** Template of a saved map row. */
static FileItem mi_dirfile = { 0, 26, 0, 0, 0, 0, { 0, 0, 0, 0 } };
/** Template of the new file row. */
FileItem mi_dirnew = { TEXT(961, newFileText), 26, 0, 0, 0, 0, { 0, 0, 0, 0 } };
/** Row shown when there is no map to list. */
static FileItem mi_dirempty = { TEXT(962, noMapsText), 0, 40, 0, 0x10, 0, { 0, 0, 0, 0 } };
/** Back row of the lists with nothing to delete. */
static FileItem mi_dirback = { TEXT(963, backHintText), 0, DIR_BACK_Y, 0, 0, 0, { 0, 0, 0, 0 } };
/** Back row that also offers deleting. */
FileItem mi_dirdelback = { TEXT(964, deleteHintText), 0, DIR_BACK_Y, 0, 0, 0, { 0, 0, 0, 0 } };
/** Header of the load and save list; mapfilePageTick fills the count and the rows after it. */
static MenuLayout mapfile_menu = { -666, 80, 40 };
/** Room for the rows of the load and save list, right after mapfile_menu. */
static FileItem mfmi[14] = { { 0 } };
/** Page of the load and save list. */
MenuPageDef mapfile_page = { mapfilePageTick, mapfilePageDraw, 1, 0 };
/** Header of the main menu. */
MenuLayout mmmain_menu = { 11, 120, 50 };
/** Rows of the main menu. */
EditorMenuEntry m0100[11] = {
    { TEXT(986, settingsItemText), 0, 0, 1, 1, &mapsettings_page, { 0x8000, 2, 0, 0 } },
    { TEXT(987, previewItemText), 0, EU_ROW_NUDGE, 2, 0x21, &testmap_page, { 1, 3, 0, 0 } },
    { TEXT(988, undoItemText), 0, EU_ROW_NUDGE, 3, 0x20, 0, { 2, 4, 0, 0 } },
    { TEXT(989, centerItemText), 0, EU_ROW_NUDGE, 4, 0x20, 0, { 3, 5, 0, 0 } },
    { TEXT(990, clearItemText), 0, EU_ROW_NUDGE, 5, 0x20, 0, { 4, 6, 0, 0 } },
    { TEXT(991, optionsItemText), 0, EU_ROW_NUDGE, 6, 0x21, &settings_page, { 5, 7, 0, 0 } },
    { TEXT(992, loadItemText), 0, EU_ROW_NUDGE, 7, 0x21, &mapfile_page, { 6, 8, 0, 0 } },
    { TEXT(993, saveItemText), 0, EU_ROW_NUDGE, 8, 0x21, &mapfile_page, { 7, 9, 0, 0 } },
    { TEXT(994, helpText), 0, EU_ROW_NUDGE, 9, 0x20, 0, { 8, 0xa, 0, 0 } },
    { TEXT(995, quitItemText), 0, EU_ROW_NUDGE, 0xa, 0x20, 0, { 9, 0x8000, 0, 0 } },
    { TEXT(996, backText), 0, EU_ROW_NUDGE, 0x8000, 0x20, 0, { 0xa, 1, 0, 0 } },
};
/** Page of the main menu. */
MenuPageDef mmmain_page = { mmmainPageTick, pagebackgroundGfx, 1, menuPageDrawAfter };
/** Player start choices of the pad item wheel. */
StartLabel disp_padactstart[6] = {
    { 0, TEXT(1000, allName) },
    { 1, TEXT(1001, redName) },
    { 2, TEXT(1002, blueName) },
    { 3, TEXT(1003, yellowName) },
    { 4, TEXT(1004, greenName) },
    { 0, 0 },
};
/** Player start choice of the pad item wheel. */
MenuValue gv_padactstart = { 0, 0, 4, 0, (MenuChoice *)disp_padactstart, 0, 0, 294, -110, 0 };
/** Weapon drop choices of the pad item wheel. */
MenuChoice disp_padactdrop[5] = {
    { 0, TEXT(1005, redName) },
    { 1, TEXT(1006, blueName) },
    { 2, TEXT(1007, yellowName) },
    { 3, TEXT(1008, greenName) },
    { 0, 0 },
};
/** Weapon drop choice of the pad item wheel. */
MenuValue gv_padactdrop = { 0, 0, 3, 0, disp_padactdrop, 0, 0, 294, -110, 0 };
/** Health choices of the pad item wheel. */
MenuChoice disp_padacthealth[3] = {
    { 1, TEXT(1009, lowName) },
    { 2, TEXT(1010, hiName) },
    { 0, 0 },
};
/** Health choice of the pad item wheel. */
MenuValue gv_padacthealth = { 1, 1, 2, 0, disp_padacthealth, 0, 0, 294, -110, 0 };
/** Gun choice of the pad item wheel. */
MenuValue gv_padactgun = { 1, 1, 5, 0, 0, 0, 0, 294, -110, 0 };
/** Armour choice of the pad item wheel. */
MenuValue gv_padactarmour = { 1, 1, 2, 0, disp_padacthealth, 0, 0, 294, -110, 0 };
/** Header of the pad item wheel. */
MenuLayout padact_menu = { 8, 74, PADACT_MENU_Y };
/** Rows of the pad item wheel. */
EditorMenuEntry m0500[8] = {
    { TEXT(1011, clearText), 0, 0, 1, 0, 0, { 8, 2, 0, 0 } },
    { TEXT(1012, startText), 0, 0, 2, 0x8024, &gv_padactstart, { 1, 3, 0, 0 } },
    { TEXT(1013, bagBaseName), 0, 0, 3, 0x8024, &gv_padactdrop, { 2, 4, 0, 0 } },
    { TEXT(1014, healthText), 0, 0, 4, 0x8024, &gv_padacthealth, { 3, 5, 0, 0 } },
    { TEXT(1015, bagTagName), 0, 0, 5, 0x20, 0, { 4, 6, 0, 0 } },
    { TEXT(1016, bagKnockOutName), 0, 0, 6, 0x20, 0, { 5, 7, 0, 0 } },
    { TEXT(1017, armorText), 0, 0, 7, 0x8024, &gv_padactarmour, { 6, 8, 0, 0 } },
    { TEXT(1018, gunText), 0, 0, 8, 0x8024, &gv_padactgun, { 7, 1, 0, 0 } },
};
/** Overlay page definition of the pad item wheel. */
MenuPageDef padact_page = { padactPageTick, padactPageDraw, 1, 0 };

/* Zero filled state, in the order of the original. */
/** Check function of the open message box, or null for the default. */
static int (*msgbox_func)(void) __attribute__((section(".sbss"))) = 0;
/** Text colour of the open message box. */
static int msgbox_colour __attribute__((section(".sbss"))) = 0;
/** Answer of the last message box: 0 open, 1 accepted, 2 cancelled. */
int msgbox_state __attribute__((section(".sbss"))) = 0;
/** Front flags to restore when the message box closes. */
int msgbox_saveflags __attribute__((section(".sbss"))) = 0;
/** State of the file page and description page machines. */
static unsigned char mfstate __attribute__((section(".sbss"))) = 0;
/** Whether the map supports each of the four test modes. */
u8 gamemodeenable[4] __attribute__((section(".sbss"))) = { 0 };
/** Nonzero while the save adds a directory entry. */
unsigned char newmap __attribute__((section(".sbss"))) = 0;
/** Directory entry the file page is working on. */
static int entrynum __attribute__((section(".sbss"))) = 0;
/** Directory entry of the map last loaded or saved, negative for none. */
static int curmapentry __attribute__((section(".sbss"))) = 0;
/** Number of file rows shown. */
static int numdispfiles __attribute__((section(".sbss"))) = 0;
/** 1 when the list starts with the new file row, otherwise 0. */
int newfileentry __attribute__((section(".sbss"))) = 0;
/** Number of rows in the whole list. */
int numlistentries __attribute__((section(".sbss"))) = 0;
/** Rectangle of the menu page last framed: left, top, right, bottom. */
int menusize[4] __attribute__((section(".bss"))) = { 0 };
/** Text of the open message box. */
static char msgbox_msg[1024] __attribute__((section(".bss"))) = { 0 };
/** Map description being edited. */
char tempmapdesc[128] __attribute__((section(".bss"))) = { 0 };
#ifdef VERSION_US_1_1
#define TITLE_SIZE 32
#else
#define TITLE_SIZE 64
#endif
/** Title row of the file list. */
static char titletop[TITLE_SIZE] __attribute__((section(".bss"))) = { 0 };
/** Map names of the shown rows, cut to fit. */
static char dispfiles[10][34] __attribute__((section(".bss"))) = { { 0 } };
/** Directory entry being loaded or saved. */
static MapDirEntry entryinfo __attribute__((section(".bss"))) = { { 0 } };
