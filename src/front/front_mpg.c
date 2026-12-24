/* TimeSplitters (USA) v2.00, frontMpgFront/front_mpg.c. */
#include "../../include/types.h"
#include "../../include/boss.h"
#include "../../include/libm_math.h"
#include "../../include/mcseq.h"
#include "../../include/timer.h"
#include "../../include/front_layout.h"
#include "../../include/front_mpg_layout.h"
#include "../../include/front_mpg.h"
#include "../../include/front_mpg_globals.h"
#include "../../include/game_libc.h"
#ifndef VERSION_US_1_1
/* One "%s %d" string serves the custom set name and the sign on player label. */
#define signonPlayerFormat customSetFormat
#endif


/**
 * Header of a scrolling list inside a menu, with its items following it in memory.
 *
 * @behavior `isinlist` returns it for the list that holds an item. `menutick` scrolls each
 *     player so that the focused item stays visible and records the selected row.
 * @invariant The `FrontMpgMenuItem` array of the list MUST start right after the header.
 */
typedef struct {
    /** Number of items in the list. */
    u16 w;
    /** Number of rows visible at once. */
    u16 h;
    /** Horizontal position of the list. This unit does not read it through this type. */
    u16 x;
    /** Vertical position of the list. This unit does not read it through this type. */
    u16 y;
    /** List flags. Flag 1 lets Cross mark a row as selected. */
    u16 flags;
    /** Id of the item last selected with Cross. */
    u16 cur_sel;
    /** Index of the first visible item, one per player. */
    u8 cur[4];
} MenuBox;















void windowSet(int x, int y, int w, int h);
void windowGfx(void);
void drawLittleGuys(void);
void splitMessageDraw(int idx);



void soZoomGfx(void);

void zoomboxGfx(int idx);
void zoomboxTick(int idx);
void guiDrawFormattedText(MsgBox *mb, int x, int y, int align, int col, int maxw);
int joyNewBut(int pad);
int soundStart(int id, int);
void joyClearAll(int arg);
FrontMpgMenuItem *menuitem(MenuDef *m, u16 id);
MenuBox *isinlist(MenuDef *m, u16 id);
void gvSetValue(FrontMpgGvVal *gv, int val);
void menuitemSelect(MenuDef *m, u16 id);
void pageOut(void);
void actingsoundStop(int idx);
void frontfxPreload(void);
void guiPreload(void);
void zoomboxPreload(void);
void propAddPreLoad(int prop);
void mmfilePreloadBuiltinMaps(void);
char *strcat(char *dst, const char *src);
char *strcpy(char *dst, const char *src);
char *vafmt(char *fmt, ...);
char *mcseqSlotGetLongName(void);
void mcseqMessage(int flags, const char *message, const char *prompt);
int unlockedEx(WeaponSetUnlock *def, int mode);

void frontSet(int plr);
int joyBut(int pad);
void demoStart(int n);
int chrAvail(int chr);
int chrPlayable(int chr);

void *mmfileGetInfo(void *buf);
void soundDelayStop(int id);
int weaponsetAvail(int set);
int challengeModeAvail(void);
int levelAvail(int lvl);
int botsetAvail(int set);
int selectableTeam(int team);
int goodiesGetLevels(void);
int goodiesGetBotSets(void);
void goodiesGetAvailableChrs(u8 *buf);
void goodiesGetPlayableChrs(u8 *buf);
char *getNextGoodieString(void);
void splitMessageClear(int idx);
void frontPageSet(int idx, void *def);
void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, u32 col);
int textHeight(char *s);
void setWindow(int a, int b, int c);
void frontGfx(void);
void frontTick(void);
int signonGet(int idx);


void fxSelectCharGfx(void);
void pageIn(PageInfo *page);
int textSelect(int idx);
int dlSetBlend(int mode);
void dlSetClip(int x, int y, int w, int h);
void frontfxGfx(int mode);
int frontfxFinished(int a);
int dlSetDitherMatrix(int m);
Box *frontGetBox(PageInfo *page, u16 id);
void guiHGradient(int x1, int y1, int x2, int y2, u32 col, int, int);
void textOutline(int x, int y, char *s, u32 col, int flags);
u32 cheatsStory(void);
u32 cheatsArcade(void);
int textWidth(char *s);
void menuitemHighlight(PageInfo *page);
void pageSet(void *title, void *def);
void pageSetTitle(void *title);
void makemtreeTitle(void);
void musicSetFrontEndVolume(void);
void resetchrprops(void);
void *memset(void *dst, int c, unsigned int n);
void frontfxTick(int a);
int storyDifficultyAvail(int lvl, int diff);
int levelAvailSTORY(int id, int coop);
void setStates(int s);
int stdMenumake(void *boxes, MenuDef *m);
ChallengeSetup *challengeGetSetupNum(int num);
int challengeAvail(int num);
int *settingsGet(void);
void mcseqUnvalidateCards(void);
void signonLoadRetry(void *p);
void drawBotSet(int x, int y);
void guiDrawImage(int img, u32 col, float x, float y);
void splitpageDraw(PageInfo *page, FrontMpgPageDef *def);
static FrontMpgPageDef message_page __attribute__((section(".data")));
static GameVarUnits gv_tileset __attribute__((section(".data")));
#ifdef VERSION_US_1_1
char s_cheats_on[16] __attribute__((section(".rodata"))) = "CHEATS ON";
char s_kills_losses[16] __attribute__((section(".rodata"))) = "Kills - Losses";
char s_cheats_menu[16] __attribute__((section(".rodata"))) = "^1 Cheats Menu";
char playerDialogTitleFormat[16] __attribute__((section(".rodata"))) = " (Player %d)";
char playerSignOnFormat[16] __attribute__((section(".rodata"))) = "~PLAYER %d\n`";
char signonLoadTitle[16] __attribute__((section(".rodata"))) = "Load Sign Ons";
char signonPath[48] __attribute__((section(".rodata"))) = "/BASLUS-20090-TS1-OPT/BASLUS-20090-TS1-OPT";
char badLoadFormat[72] __attribute__((section(".rodata"))) = "TimeSplitters Sign Ons on\nMEMORY CARD (PS2) in\n%s\nmay be corrupted.";
char badLoadPrompt[24] __attribute__((section(".rodata"))) = "^2 Retry   ^3 Cancel";
char emptyFormat[56] __attribute__((section(".rodata"))) = "No TimeSplitters Sign Ons on\nMEMORY CARD (PS2) in\n%s.";
char duplicateFormat[56] __attribute__((section(".rodata"))) = "TimeSplitters Sign Ons in\n%s have\nalready been loaded.";
#else
char playerDialogTitleFormat[16] __attribute__((section(".rodata"))) = " (%s %d)";
char playerSignOnFormat[16] __attribute__((section(".rodata"))) = "~%s %d\n`";
#ifdef VERSION_EU
char signonPath[48] __attribute__((section(".rodata"))) = "/BESLES-50078-TS1-OPT/BESLES-50078-TS1-OPT";
#else
char signonPath[48] __attribute__((section(".rodata"))) = "/BASLUS-20090-TS1-OPT/BASLUS-20090-TS1-OPT";
#endif
char badLoadFormat[16] __attribute__((section(".rodata"))) = "%s\n%s\n%s\n%s";
char emptyFormat[16] __attribute__((section(".rodata"))) = "%s\n%s\n%s.";
char duplicateFormat[16] __attribute__((section(".rodata"))) = "%s\n%s %s\n%s";
/* The same message serves a duplicate profile and an unavailable delete. */
#define deleteUnavailable duplicateFormat
#endif

/**
 * Moves all four players to the same menu step at once.
 *
 * @behavior Sets every entry of `state`.
 * @param s Step: 1 initialise, 2 choose, 3 handicap or new name, 4 team or typing, 5 ready, 6
 *     started. Only the low byte is kept.
 */
void setStates(int s) {
    memset(state, (unsigned char)s, 4);
}
/**
 * Refreshes the heading shown at the top of the current menu.
 *
 * @behavior Rebuilds `mtreetitle` from the title of the current depth only. A null title leaves it
 *     empty.
 */
void makemtreeTitle(void) {
    char *t = mtreetitle;
    int i;
    t[0] = '\0';
    i = mtreepos;
    do {
        if (mtree[i].title != 0) {
            strcat(t, mtree[i].title);
        }
        i++;
    } while (i <= mtreepos);
}
/**
 * Forgets the menu history so that a new branch starts at the top.
 *
 * @behavior Sets the depth `mtreepos` to 0. No page is changed.
 */
void pageRoot(void) {
    mtreepos = 0;
}
/**
 * Takes the player back one menu level.
 *
 * @behavior Stops the acting sounds, lowers the depth, requests the page recorded there and plays
 *     sound 142. At the root no page is requested and the depth becomes -1.
 */
void pageOut(void) {
    int i;
    for (i = 0; i < 4; i++) {
        actingsoundStop(i);
    }
    mtreepos--;
    if (mtreepos >= 0) {
        frontPageSet(0, mtree[mtreepos].def);
    } else {
        mtreepos = -1;
    }
    soundStart(142, 0);
}
/**
 * Records that the player went one menu level deeper, so Back returns to the same row.
 *
 * @behavior Raises the depth, clears the title there, stores the focused id as the first focus of
 *     the page being left and plays sound 143. It does not change the page.
 * @param page Page being left.
 * @invariant The caller requests the new page itself with `frontPageSet`.
 */
void pageIn(PageInfo *page) {
    mtreepos++;
    mtree[mtreepos].title = 0;
    page->def->firstbox = page->cur;
    soundStart(143, 0);
}
/**
 * Gives the current menu level its heading.
 *
 * @behavior Stores the title at the current depth and rebuilds `mtreetitle`.
 * @param title Title string, or null for none. It MUST stay valid while the level is on the stack.
 */
void pageSetTitle(void *title) {
    mtree[mtreepos].title = title;
    makemtreeTitle();
}
/**
 * Registers the running page as the current menu level, so that Back can return to it.
 *
 * @behavior Stores the page definition and title at the current depth.
 * @param title Title string, or null for none. It MUST stay valid while the level is on the stack.
 * @param def Page definition of the running page.
 */
void pageSet(void *title, void *def) {
    mtree[mtreepos].def = def;
    pageSetTitle(title);
}
static void menutick(PageInfo *page, MenuDef *m);
/**
 * Gives the front end menus their controls: focus movement, value changes, choosing and going
 * back.
 *
 * @behavior Follows item links on direction pulses, skipping items with flag 0x4000, scrolls
 *     lists, and changes values with Left and Right. Cross marks a selectable list row, or enters
 *     a link item through `pageIn`, where id 0x8000 goes back. Triangle calls `pageOut`. Sounds
 *     give feedback.
 * @param page Page being ticked. Nothing happens while nothing is focused.
 * @param m Menu shown on the page.
 */
static void menutick(PageInfo *page, MenuDef *m) {
    FrontMpgMenuItem *mi;
    MenuBox *box;
    int dir;
    if (!page->cur) return;
    mi = menuitem(m, page->cur);
    if (mi) {
        for (dir = 0; dir < 4; dir++) {
            if (front->flags & (4 << dir)) {
                if (mi->dir[dir]) {
                    do {
                        page->cur = mi->dir[dir];
                        mi = menuitem(m, page->cur);
                    } while ((mi->itemflags & 0x4000) && mi->dir[dir]);
                    soundStart(140, 0);
                    front->flags &= ~0x3c;
                    break;
                }
            }
        }
        box = isinlist(m, page->cur);
        if (box) {
            u8 *curs = box->cur;
            FrontMpgMenuItem *items = (FrontMpgMenuItem *)(box + 1);
            int idx = mi - items;
            int diff = idx - curs[front->activePlayer];
            if (diff <= 0) {
                int nv = idx - 1;
                curs[front->activePlayer] = (nv >= 0) ? nv : 0;
            } else if (diff >= box->h - 1) {
                curs[front->activePlayer] = (idx - (u8)box->h) + 2;
            }
            if (idx >= box->w - 1) {
                curs[front->activePlayer] = (u8)box->w - (u8)box->h;
            }
        }
        if ((front->flags & 0x30) && (mi->itemflags & 4)) {
            if (!(mi->itemflags & 0x40)) {
                int step = front->joyhold;
                if (((FrontMpgGvVal *)mi->data)->flags & 2) {
                    step *= 655;
                }
                step >>= 5;
                if (step) {
                    soundStart(141, 0);
                    gvSetValue((FrontMpgGvVal *)mi->data, ((FrontMpgGvVal *)mi->data)->step + step);
                    return;
                }
            } else {
                soundStart(142, 0);
            }
        }
        if (joyNewBut(front->activePlayer) & 0x40) {
            box = isinlist(m, page->cur);
            if (box && (box->flags & 1)) {
                if (!(mi->itemflags & 0x40)) {
                    menuitemSelect(m, page->cur);
                    box->cur_sel = page->cur;
                    soundStart(142, 0);
                    return;
                }
                front->flags &= ~0x3c;
            }
        }
        if (joyNewBut(front->activePlayer) & 0x40) {
            box = isinlist(m, page->cur);
            if (box && (box->flags & 1)) {
                if (!(mi->itemflags & 0x40)) {
                    menuitemSelect(m, page->cur);
                    box->cur_sel = page->cur;
                    soundStart(142, 0);
                    return;
                } else {
                    soundStart(142, 0);
                }
            } else if (mi->itemflags & 1) {
                if (!(mi->itemflags & 0x40)) {
                    if (mi->id != 0x8000) {
                        frontPageSet(0, mi->data);
                        pageIn(page);
                    } else {
                        pageOut();
                    }
                    return;
                }
                soundStart(142, 0);
            }
        }
    }
    if (!(joyNewBut(front->activePlayer) & 0x10)) {
        return;
    }
    pageOut();
}


static void pagebackgroundGfx(PageInfo *page);
/**
 * Draws everything a menu page shares behind its own content.
 *
 * @behavior Draws the effects backdrop for the page kind, a highlight bar behind the focused row,
 *     the heading and, three levels deep with an active cheat, a blinking cheats warning. It
 *     records the focused item for highlighting and restores the font.
 * @param page Page being drawn.
 */
static void pagebackgroundGfx(PageInfo *page) {
    int oldtext = textSelect(4);
    int rect[4];
    void *def;
    int mode;
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    dlSetClip(window.x0, window.y0, window.x1, window.y1);
    if (rect[2] - rect[0] < 240) {
        rect[2] = rect[0] + 240;
    }
    def = page->def;
    mode = (def == &nplayers_page);
    if (def == &gametype_page) {
        mode = 3;
    }
    if (def == &characterselect_page || def == &storychr_page || def == &challengechr_page) {
        mode = 2;
    }
    frontfxGfx(((void *)page->def == &goodies_page) ? 4 : mode);
    if (!frontfxFinished(0)) return;
    dlSetDitherMatrix(2);
    if ((void *)page->def != &characterselect_page && (void *)page->def != &storychr_page && (void *)page->def != &signon_page && (void *)page->def != &nplayers_page) {
        Box *b = frontGetBox(page, page->cur);
        if (b && b->item && !(((FrontMpgMenuItem *)b->item)->itemflags & 0x8000)) {
            int extra = (((FrontMpgMenuItem *)b->item)->itemflags & 0x100) ? 15 : 11;
            rect[0] = window.x0 + b->x;
            rect[1] = window.y0 + b->y + 1;
            rect[2] = window.x0 + b->x + b->w;
            rect[3] = window.y0 + b->y + extra - 1;
#ifdef VERSION_US_1_1
            dlSetBlend(3);
            guiHGradient(window.x0, rect[1], rect[0] + (b->w >> 1), rect[3], 0x28285040, 0, 128);
            guiHGradient(rect[0] + (b->w >> 1), rect[1], window.x1, rect[3], 0x28285040, 128, 0);
            dlSetBlend(2);
#else
            dlSetBlend(2);
            guiHGradient(window.x0, rect[1], rect[0] + (b->w >> 1), rect[3], 0x28285040, 0, 128);
            guiHGradient(rect[0] + (b->w >> 1), rect[1], window.x1, rect[3], 0x28285040, 128, 0);
            dlSetBlend(1);
#endif
        }
    }
    if ((void *)page->def != &characterselect_page && (void *)page->def != &storychr_page && (void *)page->def != &nplayers_page) {
        if (mtreetitle[0]) {
            int x;
            if (fontflags & 1) {
                x = (curfont->h >> 1) + 12;
            } else {
                x = curfont->h + 12;
            }
            guiHGradient(0, 8, 192, x, 0x000a1480, 128, 0);
            textOutline(32, 10, mtreetitle, 0x40787880, 20608);
        }
        if (mtreepos >= 3) {
            int avail = 0;
            if (mpg.gamemode == 2 && (cheatsStory() & selectedcheats)) {
                avail = 1;
            } else if (mpg.gamemode == 3 && (cheatsArcade() & selectedcheats)) {
                avail = 1;
            }
            if (avail) {
                u32 col = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
                int x;
                char *s;
                fontflags |= 1;
                textSelect(1);
#ifdef VERSION_US_1_1
                s = s_cheats_on;
#else
                s = languages[cur_language][407];
#endif
                x = window.x1 - 111;
                textOutline(x - (textWidth(s) / 2), 26, s, col, 20608);
                fontflags &= ~1;
            }
        }
    }
    menuitemHighlight(page);
    textSelect(oldtext);
}


/**
 * Puts a dialog into one player's message slot.
 *
 * @behavior Copies the text and stores the kind. Nothing is drawn until `splitMessageDraw`.
 * @param idx Player slot, 0 to 3.
 * @param val Kind of the dialog. 0 means no dialog.
 * @param str Text with `^1` to `^4` button prompts. At most 255 characters are kept.
 */
void splitMessageStart(int idx, int val, const char *str) {
    SplitMsg *m = &splitmsgs[idx];
    strncpy(((char *)m) + 4, str, 256);
    m->kind = val;
    (((char *)m) + 4)[255] = 0;
}
/**
 * Dismisses the dialog of a player.
 *
 * @behavior Sets the kind of the slot to 0.
 * @param idx Player slot, 0 to 3.
 */
void splitMessageClear(int idx) {
    splitmsgs[idx].kind = 0;
}
/**
 * Shows a player's dialog in a framed box across the middle of the screen.
 *
 * @behavior Draws nothing for an empty slot. Otherwise draws the zoom box frame and the text
 *     centered in it.
 * @param idx Player slot, 0 to 3.
 */
void splitMessageDraw(int idx) {
    SplitMsg *m = &splitmsgs[idx];
    if (m->kind != 0) {
#ifdef VERSION_EU
        const int y1 = 72;
        const int y2 = 183;
        const int h = 256;
#else
        const int y1 = 56;
        const int y2 = 167;
        const int h = 224;
#endif
        int b[4];
        b[0] = 80;
        b[1] = y1;
        b[2] = 559;
        b[3] = y2;
        zoomboxDraw(b[0], b[1], b[2], b[3], 10368, 0x7f7f7f80);
        {
            char *s = (char *)m->text;
            guiDrawFormattedText((MsgBox *)s, 0, (h - textHeight(s)) / 2, 1, menuitem_fgcol, menuitem_bgcol);
        }
    }
}
/**
 * Reads the answer to a dialog from the buttons its text offers.
 *
 * @behavior Scans the text for `^1` to `^4` and checks the matching new press: Circle, Cross,
 *     Triangle, Square. It does not clear the dialog.
 * @param idx Player slot, 0 to 3, also the pad read.
 * @return The prompt number pressed, 1 to 4, or 0 when none or there is no dialog.
 */
int splitMessageTick(int idx) {
    SplitMsg *m = &splitmsgs[idx];
    int i;
    if (m->kind != 0) {
        for (i = 0; m->text[i] != 0; i++) {
            if (m->text[i] == '^') {
                int c = m->text[i + 1];
                if ((unsigned int)(c - '1') < 4) {
                    if (joyNewBut(idx) & joybutton[c - '1']) {
                        return c - '0';
                    }
                }
            }
        }
    }
    return 0;
}
void *memdbAlloc(int size);
void matrixPerspective(void *m, float aspect, float fovy, float near, float far);
void sceVu0MulMatrix(void *dst, void *a, void *b);
/**
 * Sets the screen area that belongs to one player in split screen menus.
 *
 * @behavior Sets the window to the full screen, a half or a quadrant and marks `window` narrow for
 *     two or more players. With a title shown the top strip is left out. For two players with
 *     drawing on, it also draws the window and loads a matching projection matrix into the display
 *     list.
 * @param player Player index, 0 to 3.
 * @param players Number of players, 1 to 4.
 * @param draw Non zero to draw the window and set the clip, zero to only set the bounds.
 */
void setWindow(int player, int players, int draw) {
#ifdef VERSION_EU
    const int height = 256;
    const float aspect = 1.33333325f;
    int top = (mpg.stateFlags & 0x100) ? 38 : 0;
#else
    const int height = 224;
    const float aspect = 1.33333333f;
    int top = (mpg.stateFlags & 0x100) ? 32 : 0;
#endif
    /* The original frame reserves two rectangles. */
    int bounds[8];
    switch (players) {
    case 1:
        {
            /* Keep the bounds in registers across the stores. */
            register int bottom __asm__("$3") = height - 1;
            __asm__("" : "+r"(bottom));
            __asm__("" : : "r"(bottom), "r"(top), "r"(639));
            bounds[0] = 0;
            bounds[1] = top;
            bounds[2] = 639;
            bounds[3] = bottom;
            windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
        }
        if (draw) windowGfx();
        break;
    case 2:
        if (draw) {
            u32 *p, *matrix;
            bounds[0] = !player ? -240 : 80;
            bounds[1] = -height / 8;
            bounds[2] = bounds[0] + 800;
            bounds[3] = height + height / 8;
            windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
            windowGfx();
            matrixPerspective(currentplayer->projection, aspect, 1.388584f, 0.15f, 1000.0f);
            sceVu0MulMatrix(currentplayer->combined, currentplayer->projection, currentplayer->view);
            p = memdbAlloc(80);
            gfxtag->id = 48;
            *p = 0x6c048000;
            matrix = (u32 *)currentplayer->projection;
            gfxtag->next = p++;
            gfxtag->qwc = 5;
            gfxtag++;
            *p++ = matrix[0];
            *p++ = matrix[1];
            *p++ = matrix[2];
            *p++ = matrix[3];
            *p++ = matrix[4];
            *p++ = matrix[5];
            *p++ = matrix[6];
            *p++ = matrix[7];
            *p++ = matrix[8];
            *p++ = matrix[9];
            *p++ = matrix[10];
            *p++ = matrix[11];
            *p++ = matrix[12];
            *p++ = matrix[13];
            *p++ = matrix[14];
            *p++ = matrix[15];
            *p++ = 0x1400079d;
            *p++ = 0x11000000;
            *p = 0;
        }
        bounds[0] = player & 1 ? 322 : 0;
        bounds[1] = top;
        bounds[2] = bounds[0] + 320;
        bounds[3] = height - 1;
        windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
        break;
    case 3: case 4: {
        int half;
        int space = height - top;
        register int left __asm__("$3") = player & 1 ? 322 : 0;
        half = space >> 1;
        bounds[0] = left;
        bounds[1] = top + (player & 2 ? 1 + half : 0);
        bounds[2] = bounds[0] + (player & 1 ? 319 : 317);
        bounds[3] = bounds[1] + half - (player & 2 ? 0 : 1);
        windowSet(bounds[0], bounds[1], bounds[2], bounds[3]);
        if (draw) windowGfx();
        break;
    }
    }
    window.ywide = window.xwide = frontmpg_numplayers >= 2;
    if (draw) {
        if (players != 2) dlSetClip(window.x0, window.y0, window.x1, window.y1);
        else dlSetClip(bounds[0], top, bounds[2], height - 1);
    }
}

/**
 * Draws every player's pane of a split screen page.
 *
 * @behavior Draws the menus of players 1 upward in their panes, then selects player 0 with its
 *     window and calls the `draw` hook of `def`.
 * @param page Outer page being drawn.
 * @param def Definition of the per player page.
 */
void splitpageDraw(PageInfo *page, FrontMpgPageDef *def) {
    int i;
    for (i = 1; i < frontmpg_numplayers; i++) {
        frontSet(i);
        setWindow(i, frontmpg_numplayers, 1);
        frontGfx();
    }
    frontSet(0);
    setWindow(0, frontmpg_numplayers, 1);
    if (def->draw != 0) {
        def->draw(page);
    }
}
/**
 * Runs every player's pane of a split screen page for one frame.
 *
 * @behavior Calls the tick of `def` for player 0 in its pane, then `frontTick` for the other
 *     players, and leaves player 0 selected. It flags in `mpg.stateFlags` whether a title takes up
 *     the top strip.
 * @param page Outer page being ticked.
 * @param def Definition of the per player page.
 */
void splitpageTick(PageInfo *page, FrontMpgPageDef *def) {
    int i;
    mpg.stateFlags &= ~0x100;
    if (mtree[mtreepos].title != 0) {
        mpg.stateFlags |= 0x100;
    }
    frontSet(0);
    setWindow(0, frontmpg_numplayers, 0);
    def->tick(page);
    for (i = 1; i < frontmpg_numplayers; i++) {
        frontSet(i);
        setWindow(i, frontmpg_numplayers, 0);
        frontTick();
    }
    frontSet(0);
}
/**
 * Opens the per player page for every additional player.
 *
 * @behavior For players 1 upward it clears their dialog and pending focus, requests the page and
 *     turns off the pointer flags. Player 0 is left selected.
 * @param def Page definition to open.
 */
void splitpageInit(void *def) {
    int i;
    for (i = 1; i < frontmpg_numplayers; i++) {
        splitMessageClear(i);
        tofocus[i] = 0;
        frontSet(i);
        frontPageSet(0, def);
        front->flags &= ~3;
    }
    frontSet(0);
}
/**
 * Applies the horizontal screen position setting as soon as it changes.
 *
 * @behavior Writes the new DX value into the display registers of both frame buffers.
 * @param val Setting value. Each step moves the picture by 4 units from 676.
 */
void displayOffsetXOnChange(int *val) {
    ((DispDB *)db)->disp[0].display.DX = (*val * 4 + 676) & 0xffc;
    ((DispDB *)db)->disp[1].display.DX = ((DispDB *)db)->disp[0].display.DX;
}
/**
 * Applies the music volume setting as soon as it changes.
 *
 * @behavior Calls `musicSetFrontEndVolume`.
 */
void musicVolumeOnChange(void) {
    musicSetFrontEndVolume();
}
/**
 * Decides whether a menu shows the cheats prompt.
 *
 * @behavior Picks the localized prompt text, fixed on US 1.1. It has no side effects.
 * @param idx Non zero when any cheat is available.
 * @return The prompt text, or null when `idx` is 0.
 */
char *cheatOption(int idx) {
    if (idx != 0) {
#ifdef VERSION_US_1_1
        return s_cheats_menu;
#else
        return languages[cur_language][134];
#endif
    }
    return 0;
}
static int messageGetState(int idx);
/**
 * Reads whether a player's message box has been answered.
 *
 * @behavior Returns the stored result. It has no side effects.
 * @param idx Player index, 0 to 3.
 * @return 0 while the message is up, else the answer.
 */
static int messageGetState(int idx) {
    return msgboxes[idx].state;
}


static void messagePageDraw(void);
/**
 * Draws the message box of the current player.
 *
 * @behavior Draws the zoom box and, once it has finished opening, the message text.
 */
static void messagePageDraw(void) {
    MsgBox *mb = &msgboxes[front->activePlayer];
    zoomboxGfx(front->activePlayer);
    if (zoomboxes[front->activePlayer].closing == 0) {
        guiDrawFormattedText(mb, zoomboxes[front->activePlayer].x + (zoomboxes[front->activePlayer].w / 2), zoomboxes[front->activePlayer].y + 3, 1, mb->colour, menuitem_bgcol);
    }
}


static int defaultmessagetick(int pad);
/**
 * Provides the plain OK or Back dismissal for a message without its own handler.
 *
 * @behavior Reads the new presses of the pad. It has no side effects.
 * @param pad Player whose pad is read.
 * @return 1 on Cross or Triangle, else 0.
 */
static int defaultmessagetick(int pad) {
    return (unsigned int)(joyNewBut(pad) & 0x50) > 0;
}


static void messagePageTick(void);
/**
 * Keeps a message box open until its handler reports an answer.
 *
 * @behavior Stores the handler result. When non zero it plays sound 140, drops the top page and
 *     clears that pad. Otherwise it keeps the box animating.
 */
static void messagePageTick(void) {
    MsgBox *mb = &msgboxes[front->activePlayer];
    if (mb->func) {
        mb->state = mb->func(mb->arg);
    } else {
        mb->state = defaultmessagetick(mb->arg);
    }
    if (messageGetState(front->activePlayer)) {
        soundStart(140, 0);
        front->numpages--;
        joyClearAll(mb->arg);
    } else {
        zoomboxTick(front->activePlayer);
    }
}


void textSize(int *w, int *h, char *s);
void zoomboxInit(int index, int *rect, int fill);

/**
 * Pops a message box over the current menu.
 *
 * @behavior Copies the text into the current player's box, sizes a centered zoom box to it and
 *     pushes the message page on top of the open pages.
 * @param arg Player whose pad answers, passed to `func`.
 * @param text Message text. At most 1023 bytes are copied.
 * @param colour RGBA text color.
 * @param func Handler that returns non zero to close, or null for Cross or Triangle.
 */
void frontStartMessage(int arg, unsigned char *text, int colour, int (*func)(int)) {
    int rect[4];
    int w, h;
    int i = 0;
    MsgBox *mb = &msgboxes[front->activePlayer];
    while (text[i] && i < 1023) {
        mb->text[i] = text[i];
        ++i;
    }
    mb->text[i] = 0;
    mb->func = func;
    mb->colour = colour;
    mb->arg = arg;
    textSize(&w, &h, (char *)text);
    w += 32;
    h += 16;
    rect[0] = window.xc - w / 2;
    rect[1] = window.yc - h / 2;
    rect[2] = rect[0] + w;
    rect[3] = rect[1] + h;
    zoomboxInit(front->activePlayer, rect, 10368);
    frontPageSet(front->numpages, &message_page);
}
/**
 * Labels a dialog title with the player it concerns when several play.
 *
 * @behavior Copies the title into `sDialogTitle` and appends the player number with two or more
 *     players.
 * @param player Player index from 0.
 * @param title Base title.
 * @return The shared `sDialogTitle` buffer.
 * @hazard The copy is not length checked.
 */
char *getPlayerDialogTitle(int player, const char *title) {
    strcpy(sDialogTitle, title);
    if (frontmpg_numplayers >= 2) {
#ifdef VERSION_US_1_1
        strcat(sDialogTitle, vafmt(playerDialogTitleFormat, player + 1));
#else
        strcat(sDialogTitle, vafmt(playerDialogTitleFormat, languages[cur_language][354], player + 1));
#endif
    }
    return sDialogTitle;
}
/**
 * Prefixes a sign on message with the player it concerns when several play.
 *
 * @behavior Builds the text in `sDialogMessage`, adding the player prefix with two or more
 *     players.
 * @param player Player index from 0.
 * @param message Message body, which MAY be `sDialogMessage` itself. It MUST be shorter than 256
 *     bytes.
 * @return The shared `sDialogMessage` buffer.
 * @hazard Neither buffer is length checked.
 */
char *getPlayerSignOnMessage(int player, const char *message) {
    char local[256];
    strcpy(local, message);
    sDialogMessage[0] = 0;
    if (frontmpg_numplayers >= 2) {
#ifdef VERSION_US_1_1
        strcpy(sDialogMessage, vafmt(playerSignOnFormat, player + 1));
#else
        strcpy(sDialogMessage, vafmt(playerSignOnFormat, languages[cur_language][355], player + 1));
#endif
    }
    strcat(sDialogMessage, local);
    return sDialogMessage;
}
int mcseqGetCurCard(void);
void mcseqSetCurCard(int card);
void mcseqLoad(int user, char *title, char *activeTitle, const char *filename, void *buffer, int length, int seek);
void mcseqController(int c);
int signonFileSize(void);
/**
 * Begins reading the sign on file from a memory card, keeping the current card if one is chosen.
 *
 * @behavior Starts `mcseqLoad` into `signon_buf` with tag 10, hands the player's pad to the card
 *     prompts, clears the loaded file id and marks a card operation as running.
 * @param p Player index passed as a pointer value.
 */
void signonLoadRetry(void *p)
{
    char *title;
#ifdef VERSION_US_1_1
    title = getPlayerDialogTitle((int)p, signonLoadTitle);
#else
    title = getPlayerDialogTitle((int)p, languages[cur_language][479]);
#endif
    if (mcseqGetCurCard() >= 0) {
        mcseqSetCurCard(mcseqGetCurCard());
    }
#ifdef VERSION_US_1_1
    mcseqLoad(10, title, signonLoadingText, signonPath, signon_buf, signonFileSize(), 0);
#else
    mcseqLoad(10, title, languages[cur_language][472], signonPath, signon_buf, signonFileSize(), 0);
#endif
    mcseqController((int)p);
    signonloadfileid = 0;
    mpg.stateFlags |= 1;
    mpg.stateFlags &= ~4;
    mpg.stateFlags &= ~8;
}
/**
 * Loads a sign on after letting the player choose the card afresh.
 *
 * @behavior Forgets the known cards and calls `signonLoadRetry`.
 * @param p Player index passed as a pointer value.
 */
void signonLoadStart(void *p) {
    mcseqUnvalidateCards();
    signonLoadRetry(p);
}
/**
 * Warns that the sign on file on the card is damaged.
 *
 * @behavior Shows a card message that accepts Cross or Triangle and sets retry flag 8 in
 *     `mpg.stateFlags`.
 * @param player Player index.
 */
void corruptLoadMessage(int player) {
#ifdef VERSION_US_1_1
    char *message = vafmt(badLoadFormat, mcseqSlotGetLongName());
    mcseqMessage(6, getPlayerSignOnMessage(player, message), badLoadPrompt);
#else
    char *format = badLoadFormat;
    char **lang = languages[cur_language];
    int who = player;
    char *slot = mcseqSlotGetLongName();
    char *message = vafmt(format, lang[136], lang[137], slot, languages[cur_language][138]);
    message = getPlayerSignOnMessage(who, message);
    mcseqMessage(6, message, languages[cur_language][404]);
#endif
    mpg.stateFlags |= 8;
}
int mcseqGetState(void);
int mcseqGetResult(void);
char *mcseqGetMsg(int message);
void mcseqWindowClose(void);
void mcseqSave(int user, char *title, char *activeTitle, const char *filename, void *buffer, int length, int seek);
int memcardFileCheck(void *buf, int version, int size);
void memcardFileMakeCRC(void *buf, int version, int size);
int signonFileGetName(void *file, const char *name);
void signonFileDelete(void *file, int index);
void signonDelete(int index);
#ifdef VERSION_US_1_1
#else
#define deleteLoad languages[cur_language][475]
#define deleteSave languages[cur_language][474]
#define deletePrompt languages[cur_language][403]
#endif

int mcseqGetNumCards(void);
int signonCount(void);
int signonFileCount(void *data);
void signonAddFile(void *file, int slot);
#ifdef VERSION_US_1_1
#define retryPrompt badLoadPrompt
/* Distinct names for one function and one string keep the compiler from merging the two message calls. */
__asm__(".set emptySignOnMessage, getPlayerSignOnMessage\n.set loadedPrompt, deletePrompt");
#else
#define retryPrompt languages[cur_language][404]
#define loadedPrompt deletePrompt
#define emptySignOnMessage getPlayerSignOnMessage
#endif
/**
 * Carries a sign on load to its end, showing what went wrong and offering retries.
 *
 * @behavior Polls the card sequencer. A valid file, by version and CRC, is added to the sign on
 *     list and `signonloadfileid` is set. Errors, empty or duplicate files raise card messages,
 *     and the answers retry or give up. When finished it closes the card window and clears the
 *     busy flag.
 * @param player Player index.
 * @return 0 while running, 1 when finished, 2 when the player gave up with fewer than two cards.
 */
int signonLoadTick(int player) {
    int done = 0;
    switch (mcseqGetState()) {
    case 10:
        switch (mcseqGetResult()) {
        case 1:
            if (memcardFileCheck(signon_buf, 0x21315354, 0xb790)) {
                SignonFile *file = signon_buf;
                int *header = (int *)signon_buf + 1;
                int duplicate = 0;
                int i;
                char *msg;
                if (!signonFileCount(file->data)) {
        case 5:
                    soundStart(142, 0);
#ifdef VERSION_US_1_1
                    msg = vafmt(emptyFormat, mcseqSlotGetLongName());
#else
                    msg = vafmt(emptyFormat, languages[cur_language][139], languages[cur_language][140], mcseqSlotGetLongName());
#endif
                    mcseqMessage(2, emptySignOnMessage(player, msg), deletePrompt);
                    break;
                }
                for (i = 0; i < signonCount(); i++) {
                    if (signoninfo[i].fileid == header[1]) {
                        duplicate = 1;
                        break;
                    }
                }
                signonloadfileid = header[1];
                signonAddFile(header, mcseqGetCurCard());
                if (duplicate) {
#ifdef VERSION_US_1_1
                    msg = vafmt(duplicateFormat, mcseqSlotGetLongName());
#else
                    msg = vafmt(duplicateFormat, languages[cur_language][141], mcseqSlotGetLongName(),
                                languages[cur_language][142], languages[cur_language][143]);
#endif
                } else {
                    msg = mcseqGetMsg(4);
                }
                mcseqMessage(2, getPlayerSignOnMessage(player, msg), loadedPrompt);
                break;
            }
        case 2:
            corruptLoadMessage(player);
            break;
        case 3:
            soundStart(142, 0);
            mcseqMessage(6, getPlayerSignOnMessage(player, mcseqGetMsg(3)), retryPrompt);
            mpg.stateFlags |= 4;
            break;
        case 6:
            soundStart(142, 0);
            mcseqMessage(6, getPlayerSignOnMessage(player, mcseqGetMsg(2)), retryPrompt);
            mpg.stateFlags |= 4;
            break;
        case 4:
            soundStart(142, 0);
            mcseqMessage(6, getPlayerSignOnMessage(player, mcseqGetCurCard() == -1 ? mcseqGetMsg(0) : mcseqGetMsg(1)), deletePrompt);
            mpg.stateFlags |= 4;
            break;
        case 8:
            soundStart(142, 0);
            done = 1;
            break;
        default:
            soundStart(142, 0);
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(3)), deletePrompt);
            break;
        }
        break;
    case 1: case 4:
        done = 1;
        break;
    case 2:
        if (mpg.stateFlags & 12) signonLoadRetry((void *)player);
        else done = 1;
        break;
    case 3:
        if (mcseqGetResult() == 4) signonLoadStart((void *)player);
        else if (mpg.stateFlags & 12) {
            if (mcseqGetNumCards() >= 2) signonLoadStart((void *)player);
            else done = 2;
        } else done = 1;
        break;
    case 0:
        if (!(mcseq_msgflags & 15)) done = --mpg.messageTimer == 0;
        break;
    default:
#ifdef VERSION_EU
        mpg.messageTimer = 150;
#else
        mpg.messageTimer = 180;
#endif
        break;
    }
    if (done) {
        mcseqWindowClose();
        mpg.stateFlags &= ~1;
    }
    return done;
}
#ifdef VERSION_US_1_1
char updateTitle[16] __attribute__((section(".rodata"))) = "Save Sign On";
char skipOption[16] __attribute__((section(".rodata"))) = "DON'T SAVE";
char replacePrompt[16] __attribute__((section(".rodata"))) = "^1 YES   ^3 NO";
char signonFullFormat[96] __attribute__((section(".rodata"))) = "Can not save Sign On.\nAll 16 Sign On slots are used\non %s.\n(Delete a Sign On and try again)\n";
char nameFormat[64] __attribute__((section(".rodata"))) = "A Sign On named\n~%s\nalready exists on MEMORY CARD (PS2)\nin %s\n";
char changedFormat[104] __attribute__((section(".rodata"))) = "MEMORY CARD (PS2) in\n%s has been changed.\nPlease insert MEMORY CARD (PS2) containing\n~%s\ninto %s";
char removedFormat[104] __attribute__((section(".rodata"))) = "MEMORY CARD (PS2) in\n%s has been removed.\nPlease insert MEMORY CARD (PS2) containing\n~%s\ninto %s";
#else
char signonFullFormat[24] __attribute__((section(".rodata"))) = "%s\n%s\n%s %s.\n%s\n";
char nameFormat[24] __attribute__((section(".rodata"))) = "%s\n~%s\n%s\n%s %s\n";
char changedFormat[32] __attribute__((section(".rodata"))) = "%s\n%s %s\n%s\n~%s\n%s %s";
#endif

/**
 * Restarts the profile save sequence of a player from its first step.
 *
 * @behavior Resets `soupstate` and the retry flags and marks a card operation as running.
 * @param player Player index, not read.
 */
void signonUpdateStart(int player) {
    soupstate = 0;
    mpg.stateFlags |= 1;
    mpg.stateFlags &= ~4;
    mpg.stateFlags &= ~8;
    mpg.stateFlags &= ~0x20;
}

void mcseqAddOption(int option);
int signonMakeFileId(void);
void signonCheckSlot(int *header, int slot);
int signonFileGetFree(MpgSignon *data);
#ifdef VERSION_US_1_1
#else
#define updateTitle languages[cur_language][480]
#define skipOption languages[cur_language][482]
#define replacePrompt languages[cur_language][406]
#define savingTitle languages[cur_language][473]
#endif

/**
 * Writes a player's profile and statistics back to its memory card, or to a newly chosen one.
 *
 * @behavior Loads the sign on file, creates it if missing, checks that the profile still fits or
 *     is still there, updates the entry, recomputes the CRC and saves. Problems raise card
 *     messages that offer retry or cancel. It updates `signoninfo` and closes the card window when
 *     done.
 * @param player Player index.
 * @return 0 while running, 1 when finished, 2 when abandoned.
 * @note Card slot 8 in `signoninfo` marks a profile that is not saved, and it finishes at once.
 */
int signonUpdateTick(int player) {
    int done = 0;
    int index = signonGet(player);
    char *title = getPlayerDialogTitle(player, updateTitle);
    switch (soupstate) {
    case 0:
        if (signoninfo[index].slot == 8) {
            done = 1;
            goto finish;
        }
        if (signoninfo[index].slot == -1) {
            mcseqUnvalidateCards();
            mcseqLoad(10, title, 0, signonPath, signon_buf, signonFileSize(), 0);
            mcseqController(player);
            mcseqAddOption((int)skipOption);
            soupstate = 1;
            mcseq_flags |= 32;
        } else {
            mcseqSetCurCard(signoninfo[index].slot);
            mcseqLoad(10, title, 0, signonPath, signon_buf, signonFileSize(), 0);
            mcseqController(player);
            soupstate = 6;
            mcseq_flags |= 32;
        }
        break;
    case 1:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1:
            if (memcardFileCheck(signon_buf, 0x21315354, 0xb790)) {
                soupstate = 3;
                break;
            }
        case 2:
corrupt:
            mcseqMessage(5, getPlayerSignOnMessage(player, mcseqGetMsg(10)), replacePrompt);
            soupstate = 9;
            mpg.stateFlags |= 8;
            break;
        case 9:
            done = 1;
            signoninfo[index].slot = 8;
            break;
        case 5: case 6:
            soupstate = 2;
            break;
        case 4:
            soundStart(142, 0);
            mcseqMessage(6, getPlayerSignOnMessage(player, mcseqGetCurCard() == -1 ? mcseqGetMsg(0) : mcseqGetMsg(1)), deletePrompt);
            soupstate = 9;
            mpg.stateFlags |= 4;
            break;
        case 7:
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(11)), deletePrompt);
            soupstate = 9;
            break;
        case 8:
            done = 2;
            break;
        default:
            goto failed;
        }
        break;
    case 2: {
        SignonFile *file = signon_buf;
        int *header = &file->selected;
        header[1] = signonMakeFileId();
        memset(file->data, 0, 0xb780);
    }
    case 3: {
        SignonFile *file = signon_buf;
        int *header = &file->selected;
        MpgSignon *data;
        int slot;
        char *msg;
        signonCheckSlot(header, mcseqGetCurCard());
        data = (MpgSignon *)file->data;
#ifndef VERSION_US_1_1
        index = signonGet(player);
#endif
        slot = signonFileGetFree(data);
        if (slot < 0) {
#ifdef VERSION_US_1_1
            msg = vafmt(signonFullFormat, mcseqSlotGetLongName());
#else
            msg = vafmt(signonFullFormat, languages[cur_language][145], languages[cur_language][146],
                        languages[cur_language][147], mcseqSlotGetLongName(), languages[cur_language][148]);
#endif
            mcseqMessage(6, getPlayerSignOnMessage(player, msg), deletePrompt);
            soupstate = 9;
            mpg.stateFlags |= 4;
            break;
        }
        if (signonFileGetName(data, (char *)signonarray[index].name) >= 0) {
#ifdef VERSION_US_1_1
            msg = vafmt(nameFormat, signonarray[index].name, mcseqSlotGetLongName());
#else
            msg = vafmt(nameFormat, languages[cur_language][149], signonarray[index].name,
                        languages[cur_language][150], languages[cur_language][151], mcseqSlotGetLongName());
#endif
            mcseqMessage(6, getPlayerSignOnMessage(player, msg), deletePrompt);
            soupstate = 9;
            mpg.stateFlags |= 4;
            break;
        }
        ((MpgSignon *)(header + 4))[slot] = signonarray[index];
        *header = slot;
        memcardFileMakeCRC(signon_buf, 0x21315354, 0xb790);
        mcseqSave(10, title, savingTitle, signonPath, signon_buf, signonFileSize(), 0);
        mcseqController(player);
        soupstate = 4;
        break;
    }
    case 4:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1:
            soupstate = 5;
            break;
        case 7:
saveError:
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(11)), deletePrompt);
            soupstate = 9;
            mpg.stateFlags |= 4;
            break;
        case 8:
            done = 2;
            break;
        case 2: case 3: case 4: case 5: case 6: default:
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(5)), deletePrompt);
            soupstate = 9;
            mpg.stateFlags |= 4;
            break;
        }
        break;
    case 5: {
        int *header = (int *)signon_buf + 1;
        signoninfo[index].slot = mcseqGetCurCard();
        signoninfo[index].fileid = header[1];
        soupstate = 8;
        break;
    }
    case 6:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1: {
            SignonFile *file;
            int *header;
            int slot;
            if (!memcardFileCheck(signon_buf, 0x21315354, 0xb790)) goto corrupt;
            file = signon_buf;
            header = &file->selected;
            if (header[1] != signoninfo[index].fileid)
changed:
            {
#ifdef VERSION_US_1_1
                char *msg = vafmt(changedFormat, mcseqSlotGetLongName(), signonarray[index].name, mcseqSlotGetLongName());
#else
                char *msg = vafmt(changedFormat, languages[cur_language][152], mcseqSlotGetLongName(),
                                  languages[cur_language][153], languages[cur_language][154], signonarray[index].name,
                                  languages[cur_language][155], mcseqSlotGetLongName());
#endif
                mcseqMessage(6, getPlayerSignOnMessage(player, msg), retryPrompt);
                soupstate = 9;
                mpg.stateFlags |= 32;
                break;
            }
            slot = signonFileGetName(file->data, (char *)signonarray[index].name);
            if (slot < 0) goto changed;
            ((MpgSignon *)(header + 4))[slot] = signonarray[index];
            *header = slot;
            memcardFileMakeCRC(signon_buf, 0x21315354, 0xb790);
            mcseqSave(11, title, savingTitle, signonPath, signon_buf, signonFileSize(), 0);
            mcseqController(player);
            soupstate = 7;
            break;
        }
        case 2: goto corrupt;
        case 4: case 5: case 6: case 7: {
#ifdef VERSION_US_1_1
            char *msg = vafmt(removedFormat, mcseqSlotGetLongName(), signonarray[index].name, mcseqSlotGetLongName());
#else
            char *msg = vafmt(changedFormat, languages[cur_language][156], mcseqSlotGetLongName(),
                              languages[cur_language][157], languages[cur_language][158], signonarray[index].name,
                              languages[cur_language][159], mcseqSlotGetLongName());
#endif
            mcseqMessage(6, getPlayerSignOnMessage(player, msg), retryPrompt);
            soupstate = 9;
            mpg.stateFlags |= 32;
            break;
        }
        case 3: case 8: default: goto failed;
        }
        break;
    case 7:
        if (mcseqGetState() != 11) break;
        switch (mcseqGetResult()) {
        case 1: soupstate = 8; break;
        case 7: goto saveError;
        case 2: case 3: case 4: case 5: case 6:
        case 8: default:
failed:
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(5)), deletePrompt);
            soupstate = 9;
            break;
        }
        break;
    case 8:
        mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(7)), deletePrompt);
        soupstate = 10;
        break;
    case 9:
        soundStart(142, 0);
        soupstate = 10;
        break;
    case 10:
        if (mcseqGetState() == 1 && (mpg.stateFlags & 8)) {
            soupstate = 2;
            mpg.stateFlags &= ~8;
        }
        if (mcseqGetState() == 2) {
            if (mpg.stateFlags & 36) signonUpdateStart(player);
            else done = 1;
        } else if (mcseqGetState() == 3) {
            if (mpg.stateFlags & 12) signonUpdateStart(player);
            else {
                done = 1;
                if (mpg.stateFlags & 32) done = 2;
            }
        }
        break;
    }
    if (done) {
        mcseqWindowClose();
finish:
        mpg.stateFlags &= ~1;
    }
    return done;
}
#ifdef VERSION_US_1_1
char deleteLoad[16] __attribute__((section(".rodata"))) = "Checking";
char deleteMismatch[64] __attribute__((section(".rodata"))) = "MEMORY CARD (PS2)\nin %s\nhas been changed.\nDelete failed.";
char deleteSave[16] __attribute__((section(".rodata"))) = "Deleting";
char deleteUnavailable[64] __attribute__((section(".rodata"))) = "MEMORY CARD (PS2) in\n%s has been removed.\nDelete failed.";
#else
#undef updateTitle
#undef skipOption
#undef replacePrompt
#undef savingTitle
char deleteMismatch[16] __attribute__((section(".rodata"))) = "%s\n%s %s\n%s\n%s";
#endif

/**
 * Arms the sequence that removes a profile from a card.
 *
 * @behavior Resets `soupstate`, clears retry flag 8 and marks a card operation as running.
 * @param player Player index, not read.
 */
void signonDeleteStart(int player) {
    soupstate = 0;
    mpg.stateFlags |= 1;
    mpg.stateFlags &= ~8;
}
/**
 * Removes the profile `signontodelete` from its memory card.
 *
 * @behavior Loads the sign on file, confirms the id and name match, deletes the entry and saves
 *     with a new CRC. Only after a good save does it call `signonDelete`. Messages report
 *     mismatches and failures.
 * @param player Player whose pad answers.
 * @return 0 while running, 1 when finished, 2 when abandoned.
 */
int signonDeleteTick(int player) {
    int done = 0;
    switch (soupstate) {
    case 0:
        mcseqSetCurCard(signoninfo[signontodelete].slot);
        mcseqLoad(10, deleteLoad, 0, signonPath, signon_buf, signonFileSize(), 0);
        mcseqController(player);
        soupstate = 1;
        break;
    case 1:
        if (mcseqGetState() != 10) break;
        switch (mcseqGetResult()) {
        case 1:
            if (memcardFileCheck(signon_buf, 0x21315354, 0xb790)) {
                SignonFile *file = signon_buf;
                int idx;
                if (file->id != signoninfo[signontodelete].fileid) {
mismatch:
                    {
#ifdef VERSION_US_1_1
                        char *msg = vafmt(deleteMismatch, mcseqSlotGetLongName(), signonarray[signontodelete].name);
#else
                        char *msg = vafmt(deleteMismatch, languages[cur_language][161], languages[cur_language][162],
                            mcseqSlotGetLongName(), languages[cur_language][163], languages[cur_language][164]);
#endif
                        mcseqMessage(2, getPlayerSignOnMessage(player, msg), deletePrompt);
                        soupstate = 3;
                    }
                    break;
                }
                idx = signonFileGetName(file->data, (char *)signonarray[signontodelete].name);
                if (idx < 0) goto mismatch;
                signonFileDelete(file->data, idx);
                if (file->selected == idx) file->selected = -1;
                memcardFileMakeCRC(signon_buf, 0x21315354, 0xb790);
                mcseqSave(11, deleteSave, 0, signonPath, signon_buf, signonFileSize(), 0);
                mcseqController(player);
                soupstate = 2;
            } else {
                corruptLoadMessage(player);
                soupstate = 3;
            }
            break;
        case 2:
            corruptLoadMessage(player);
            soupstate = 3;
            break;
        case 4: case 5: case 6: case 7: {
#ifdef VERSION_US_1_1
            char *msg = vafmt(deleteUnavailable, mcseqSlotGetLongName());
#else
            char *msg = vafmt(deleteUnavailable, languages[cur_language][165], mcseqSlotGetLongName(),
                languages[cur_language][166], languages[cur_language][167]);
#endif
            mcseqMessage(2, getPlayerSignOnMessage(player, msg), deletePrompt);
            soupstate = 3;
            break;
        }
        case 8:
        default:
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(8)), deletePrompt);
            soupstate = 3;
            break;
        }
        break;
    case 2:
        if (mcseqGetState() != 11) break;
        if (mcseqGetResult() == 1) {
            signonDelete(signontodelete);
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(9)), deletePrompt);
            soupstate = 4;
        } else {
            mcseqMessage(2, getPlayerSignOnMessage(player, mcseqGetMsg(8)), deletePrompt);
            soupstate = 3;
        }
        break;
    case 3:
        soundStart(142, 0);
        soupstate = 4;
        break;
    case 4:
        if (mcseqGetState() == 2) done = 1;
        else if (mcseqGetState() == 3) {
            if (mpg.stateFlags & 8) signonDeleteStart(player);
            else done = 2;
        }
        break;
    }
    if (done) {
        mcseqWindowClose();
        mpg.stateFlags &= ~1;
    }
    return done;
}
#ifdef VERSION_US_1_1
char s_current_weapon_set[24] __attribute__((section(".rodata"))) = "Current Weapon Set";
const WeaponSetUnlock weaponSetUnlock = {{6, 11, 2, 0}};
const WeaponColours weaponColours = {{0x00640080, 0x32640080, 0x64640080, 0x64320080, 0x64000080}};
char presetLabel[16] __attribute__((section(".rodata"))) = "Preset Weapons";
char customLabel[24] __attribute__((section(".rodata"))) = "Selected Weapons";
char listLabel[24] __attribute__((section(".rodata"))) = "Available Weapons";
char weaponsTitle[16] __attribute__((section(".rodata"))) = "Setup Weapons";
char weaponsEdit[16] __attribute__((section(".rodata"))) = "^2 Edit Weapons";
char weaponsBack[32] __attribute__((section(".rodata"))) = "^2 Add Weapon  ^4 Remove Weapon";
char s_current_bot_set[16] __attribute__((section(".rodata"))) = "Current Bot Set";
char botsPreset[16] __attribute__((section(".rodata"))) = "Preset Bots";
char botsCustom[16] __attribute__((section(".rodata"))) = "Selected Bots";
char botsList[16] __attribute__((section(".rodata"))) = "Available Bots";
char botsLeft[16] __attribute__((section(".rodata"))) = "DEFENDERS Team";
char botsRight[16] __attribute__((section(".rodata"))) = "ATTACKERS Team";
char botsModeWarn[24] __attribute__((section(".rodata"))) = "Not an ESCORT team";
char botsWarn[24] __attribute__((section(".rodata"))) = "Team not set in map";
#else
#undef deleteLoad
#undef deleteSave
#undef deletePrompt
#undef loadedPrompt
#undef retryPrompt
#undef emptySignOnMessage
const WeaponSetUnlock weaponSetUnlock = {{6, 11, 2, 0}};
const WeaponColours weaponColours = {{0x00640080, 0x32640080, 0x64640080, 0x64320080, 0x64000080}};
#endif
/**
 * Looks up which weapon fills a slot of the chosen weapon set.
 *
 * @behavior Reads the custom pack when the set is 0 and the preset otherwise. It has no side
 *     effects.
 * @param idx Slot in the set, 0 to 4.
 * @return Weapon combo number, or 0 for an empty slot.
 */
int frontmpgGetGunComboNum(int idx) {
    int *table = (gv_weaponset.value != 0) ? gunpresets[gv_weaponset.value + 8] : gunzpack;
    int val = table[idx];
    return (val == -1) ? 0 : val;
}
/**
 * Tells whether a preset weapon set may be picked yet.
 *
 * @behavior Only set index 8 depends on an unlock. It has no side effects.
 * @param set Preset index from 0, one less than the menu value.
 * @return Non zero when available.
 */
int weaponsetAvail(int set) {
    WeaponSetUnlock unlock = weaponSetUnlock;
    if (set + 9 == 17) {
        return unlockedEx(&unlock, 0);
    }
    return 1;
}
/**
 * Steps the weapon set setting backward.
 *
 * @behavior Plays sound 141 and moves `gv_weaponset` to the previous available value, wrapping
 *     from 0, the custom set, to 9.
 */
void weaponSetDec(void) {
    soundStart(141, 0);
    do {
        gv_weaponset.value--;
        if (gv_weaponset.value < 0) {
            gv_weaponset.value = 9;
        }
    } while (gv_weaponset.value != 0 && !weaponsetAvail(gv_weaponset.value - 1));
}

/**
 * Steps the weapon set setting forward.
 *
 * @behavior Plays sound 141 and moves `gv_weaponset` to the next available value, wrapping from 9
 *     to 0, the custom set.
 */
void weaponSetInc(void) {
    soundStart(141, 0);
    do {
        gv_weaponset.value++;
        if (gv_weaponset.value >= 10) {
            gv_weaponset.value = 0;
        }
    } while (gv_weaponset.value != 0 && !weaponsetAvail(gv_weaponset.value - 1));
}
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
void dlDrawLine(int x0, int y0, int x1, int y1, u32 col);
void textPrint(int *x, int *y, char *s, u32 colour);
#ifdef VERSION_US_1_1
#define comboName(n) guncombos[n].name
#else
#define comboName(n) languages[cur_language][guncombos[n].name]
#define presetLabel languages[cur_language][412]
#define customLabel languages[cur_language][413]
#define listLabel languages[cur_language][411]
#endif
/**
 * Draws the weapon set screen: the five slots of the set and the list to choose from.
 *
 * @behavior Draws the shared background, the slots of the current set and the scrolling weapon
 *     list, with cursor and scroll arrows when editing the custom set.
 * @param page Page being drawn. Focus 1 is the list.
 */
void weaponsPageDraw(PageInfo *page) {
#ifdef VERSION_EU
    /**
     * Vertical layout of the weapon set screen on PAL builds, in pixels.
     *
     * @behavior `TOP` and `BOTTOM` bound both panels. `FIRST` is the y of the first row, `STEP` the
     *     row pitch, `OFFSET` the text nudge within a row and `DOWN` the y of the scroll down
     *     arrow.
     */
    enum { TOP = 58, FIRST = 73, STEP = 14, OFFSET = 1, BOTTOM = 212, DOWN = 200 };
#else
    /**
     * Vertical layout of the weapon set screen on NTSC builds, in pixels.
     *
     * @behavior `TOP` and `BOTTOM` bound both panels. `FIRST` is the y of the first row, `STEP` the
     *     row pitch, `OFFSET` the text nudge within a row and `DOWN` the y of the scroll down
     *     arrow.
     */
    enum { TOP = 52, FIRST = 64, STEP = 11, OFFSET = 0, BOTTOM = 173, DOWN = 164 };
#endif
    int i, y, x, ty, old, gun;
    int *set;
    char *label;
    u32 fg, bg;
    old = textSelect(1);
    pagebackgroundGfx(page);
    {
        WeaponColours colours = weaponColours;
        char number[2];
        set = gv_weaponset.value ? gunpresets[gv_weaponset.value + 8] : gunzpack;
        zoomboxDraw(312, TOP, 575, FIRST + STEP * 5, 8256, 0x6e6e6e80);
        label = gv_weaponset.value ? presetLabel : customLabel;
        textOutline(312 + (264 - textWidth(label)) / 2, TOP, label, 0x6e6e6e80, 8256);
        for (i = 0; i < 5; i++) {
            gun = set[i];
            y = FIRST + i * STEP;
            number[0] = '1' + i;
            number[1] = 0;
            guiHGradient(312, y + 1, 575, y + STEP, colours.row[i], 128, 0);
            textOutline(302 - textWidth(number), y + OFFSET, number, 0x6e6e6e80, 8256);
            if (gun >= 0) textOutline(314, y + OFFSET, comboName(gun), 0x6e6e6e80, 80);
            dlDrawLine(312, y, 575, y, 0x6e6e6e80);
        }
    }
    if (page->cur == 1) {
        u32 highlight;
        int row = gunzlistrow - gunzlistrowtop;
        dlFillRectangle(64, TOP, 263, BOTTOM, 8256);
        y = FIRST + STEP * row;
        highlight = 0x8000 | flashalpha;
        __asm__("" : "+r"(highlight));
        dlFillRectangle(64, y, 263, y + STEP - 1, highlight);
    }
    fg = page->cur == 1 ? 0x6e6e6e80 : gv_weaponset.value ? 0x20202040 : 0x40404080;
    bg = page->cur == 1 ? 8256 : 128;
    zoomboxDraw(64, TOP, 263, BOTTOM, bg, fg);
    label = listLabel;
    textOutline(64 + (200 - textWidth(label)) / 2, TOP, label, fg, bg);
    for (i = 0; i < 10; i++) {
        y = FIRST + i * STEP;
        dlDrawLine(64, y, 263, y, fg);
        if (gunzlistrowtop + i < gunzlistnum) {
            x = 66;
            ty = y + OFFSET;
            textPrint(&x, &ty, comboName(gunzlist[gunzlistrowtop + i]), fg);
        }
    }
    if (page->cur == 1) {
        int row = gunzlistrow - gunzlistrowtop;
        fg = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 0x80;
        zoomboxDraw(65, FIRST + 1 + STEP * row, 264, FIRST + STEP - 1 + STEP * row, 0, fg);
    }
    if (!gv_weaponset.value) {
        fg = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 0x80;
        if (gunzlistnum - gunzlistrowtop > 10) guiDrawImage(5, fg, 40.0f, DOWN);
        if (gunzlistrowtop > 0) guiDrawImage(6, fg, 40.0f, FIRST + 2);
    }
    textSelect(old);
}
/**
 * Stands where a check for an empty custom weapon set would go.
 *
 * @behavior Does nothing.
 * @return Always 0.
 */
int checkNoGuns(void) {
    return 0;
}
#ifdef VERSION_US_1_1
#else
#define weaponsTitle languages[cur_language][125]
#define weaponsEdit languages[cur_language][414]
#define weaponsBack languages[cur_language][415]
#endif
/**
 * Lets the player pick a weapon set or build the custom one.
 *
 * @behavior Rebuilds the weapon list. Left and Right change the set. In the list, Cross adds the
 *     weapon to the first free of five slots, Square removes the last one and Triangle leaves. It
 *     lays out the page menu.
 * @param page Weapon set page.
 */
void weaponsPageTick(PageInfo *page) {
    int i;
    pageSet(weaponsTitle, &weapons_page);
    frontfxTick(0);
    gunzlistnum = 0;
    for (i = 1; i <= 32; i++) {
        if (i != 32 || weaponsetAvail(8)) {
            gunzlist[gunzlistnum++] = i;
        }
    }
    if (front->flags & 8) {
        if (page->cur == 1) {
            if (++gunzlistrow >= gunzlistnum) {
                gunzlistrow = 0;
                gunzlistrowtop = 0;
            }
            if (gunzlistrow >= gunzlistrowtop + 10) gunzlistrowtop = gunzlistrow - 9;
        }
    } else if (front->flags & 4) {
        if (page->cur == 1) {
            if (--gunzlistrow < 0) {
                gunzlistrow = gunzlistnum - 1;
                gunzlistrowtop = gunzlistnum - 10;
            }
            if (gunzlistrow < gunzlistrowtop) gunzlistrowtop = gunzlistrow;
        }
    } else if (front->flags & 0x10) {
        if (page->cur == 2) {
            weaponSetDec();
#ifdef VERSION_US_1_1
            front->flags &= ~0x10;
#endif
        }
    } else if (front->flags & 0x20) {
        if (page->cur == 2) {
            weaponSetInc();
#ifdef VERSION_US_1_1
            front->flags &= ~0x20;
#endif
        }
    } else if (joyNewBut(front->activePlayer) & 0x40) {
        if (page->cur == 2) {
            if (!gv_weaponset.value) {
                soundStart(140, 0);
                page->cur = 1;
            }
        } else if (page->cur == 1) {
            for (i = 0; i < 5 && gunzpack[i] >= 0; i++) {}
            if (i < 5) {
                gunzpack[i] = gunzlist[gunzlistrow];
                soundStart(143, 0);
            } else {
                soundStart(142, 0);
            }
        }
    } else if (joyNewBut(front->activePlayer) & 0x80) {
        if (page->cur == 1) {
            for (i = 0; i < 5 && gunzpack[i] >= 0; i++) {}
            if (i > 0) {
                gunzpack[i - 1] = -1;
                soundStart(142, 0);
            }
        }
    } else if (joyNewBut(front->activePlayer) & 0x10) {
        if (page->cur == 1) {
            soundStart(140, 0);
            page->cur = 2;
            joyClearAll(0);
        }
    }
    if (page->cur == 2) {
        i0600[2].text = gv_weaponset.value == 0 ? weaponsEdit : 0;
#ifndef VERSION_US_1_1
        front->flags &= ~0x30;
#endif
    } else {
        i0600[2].text = weaponsBack;
    }
    menutick(page, &weapons_menu);
    page->numboxes = stdMenumake(page->boxes, &weapons_menu);
}
/* The EE passes image coordinates separately from the integer arguments. */
void guiTriGradient(int x, int y, int right, int bottom, u32 colour, int, int);
void drawWarning(int x, int y, char *msg);
#ifdef VERSION_US_1_1
/**
 * Team table entry on US 1.1, where the team name is a plain string.
 *
 * @behavior Indexed by team number to label and tint team cells. `name` points to the team
 *     name and `colour` is its packed RGBA color.
 */
extern struct { char *name; u32 colour; } teamdata[];
#define shortName(c) chrs[c].name
#define longName(c) chrs[c].longName
#else
/**
 * Team table entry where the team name is an index into the language strings.
 *
 * @behavior Indexed by team number to label and tint team cells. `name` indexes
 *     `languages[cur_language]` and `colour` is the packed RGBA color of the team.
 */
extern struct { s16 name; u32 colour; } teamdata[];
#define botsPreset languages[cur_language][418]
#define botsCustom languages[cur_language][419]
#define botsList languages[cur_language][417]
#define botsLeft languages[cur_language][425]
#define botsRight languages[cur_language][426]
#define botsModeWarn languages[cur_language][427]
#define botsWarn languages[cur_language][428]
#define shortName(c) languages[cur_language][chrs[c].name_idx]
#define longName(c) languages[cur_language][chrs[c].long_idx]
#endif
/**
 * Draws the bot setup screen with its character list and ten bot rows.
 *
 * @behavior Draws the set name, each bot with team, skill and active columns, the selectable
 *     characters, the cursors, legends and a warning when bots sit on a team the map does not
 *     allow.
 * @param page Page being drawn. Focus 2 is the list and 3 the bot grid.
 */
void chrsetsPageDraw(PageInfo *page) {
#ifdef VERSION_EU
    /**
     * Layout of the bot setup screen on PAL builds, in pixels.
     *
     * @behavior `TOP` and `BOTTOM` bound both panels, `FIRST` is the y of the first row and `STEP`
     *     the row pitch. `COL` is the x of the first of the narrow grid columns and `WIDTH` their
     *     width. `LEGEND` is the y of the legend and warning, `DOWN` of the scroll down arrow.
     *     `TEAM` is the x of the disallowed team marker, `LEFT`, `MID` and `RIGHT` of the skill
     *     icons and `ACTIVE` of the active marker. `SHIFT` is 1 to nudge text and icons on PAL,
     *     else 0.
     */
    enum { TOP=53, FIRST=68, STEP=14, BOTTOM=207, COL=491, WIDTH=28, LEGEND=209, DOWN=195,
           TEAM=499, LEFT=523, MID=528, RIGHT=534, ACTIVE=549, SHIFT=1 };
#else
    /**
     * Layout of the bot setup screen on NTSC builds, in pixels.
     *
     * @behavior `TOP` and `BOTTOM` bound both panels, `FIRST` is the y of the first row and `STEP`
     *     the row pitch. `COL` is the x of the first of the narrow grid columns and `WIDTH` their
     *     width. `LEGEND` is the y of the legend and warning, `DOWN` of the scroll down arrow.
     *     `TEAM` is the x of the disallowed team marker, `LEFT`, `MID` and `RIGHT` of the skill
     *     icons and `ACTIVE` of the active marker. `SHIFT` is 1 to nudge text and icons on PAL,
     *     else 0.
     */
    enum { TOP=47, FIRST=59, STEP=11, BOTTOM=168, COL=509, WIDTH=22, LEGEND=170, DOWN=159,
           TEAM=517, LEFT=533, MID=538, RIGHT=544, ACTIVE=555, SHIFT=0 };
#endif
    int i, j, old, x, y, w, h;
    u32 fg, bg;
    u32 selected = 0x6e6e6e80;
    char *label;
    pagebackgroundGfx(page);
    x = y = h = w = 0;
    if (page->cur == 2) dlFillRectangle(64, TOP, 263, BOTTOM, 8256);
    else if (page->cur == 3) dlFillRectangle(288, TOP, 575, BOTTOM, 8256);
    if (page->cur == 3) {
        int width;
        x = chrgridcol > 0 ? COL + (chrgridcol - 1) * WIDTH : 288;
        y = FIRST + chrgridrow * STEP;
        width = chrgridcol > 0 ? WIDTH : COL - 288 + (chrgridfirstcol - 1) * WIDTH;
        dlFillRectangle(x, y, (x - 1) + width, y + STEP - 1, 0x8000 | flashalpha);
    } else if (page->cur == 2) {
        dlFillRectangle(64, FIRST + chrlistrow * STEP, 263, FIRST + chrlistrow * STEP + STEP - 1, 0x8000 | flashalpha);
    }
    old = textSelect(1);
    fg = page->cur == 3 ? selected : 0x40404080;
    bg = page->cur == 3 ? 8256 : 128;
    zoomboxDraw(288, TOP, 575, BOTTOM, bg, fg);
    label = gv_chrset.value < 8 ? botsPreset : botsCustom;
    textOutline(288 + (288 - textWidth(label)) / 2, TOP, label, fg, bg);
    for (i = 0; i < 10; i++) {
        int tx, ty;
        y = FIRST + i * STEP;
        dlDrawLine(288, y, 575, y, fg);
        if (chrsel[i].chr >= 0) {
            tx = 290 + SHIFT * 2;
            ty = y + SHIFT * 2;
            textPrint(&tx, &ty, shortName(chrsel[i].chr), chrsel[i].active ? fg : 0x20202040);
        }
        if (chrsel[i].chr < 0) continue;
        if (gv_teamplay.value) {
            guiTriGradient(COL + 1, y + 1, COL + WIDTH - 1, y + STEP - 1, (teamdata + chrsel[i].team)->colour, 128, 64);
            if (!mpg.allowedteams[chrsel[i].team])
                guiDrawImage(36, (flashalpha << 24) | (flashalpha << 16) | 128, TEAM, y + 2);
        }
        switch (chrsel[i].skill) {
        case 0:
            drawBotImage(MID, 17, y + 3 + SHIFT, 0x80502880);
            break;
        case 1:
            drawBotImage(LEFT + 1, 17, y + 3 + SHIFT, 0x60504080);
            drawBotImage(RIGHT, 17, y + 3 + SHIFT, 0x60504080);
            break;
        case 2:
            drawBotImage(LEFT, 17, y + 1 + SHIFT, 0x60606080);
            drawBotImage(MID, 17, y + 3 + SHIFT, 0x60606080);
            drawBotImage(RIGHT + 1, 17, y + 6 + SHIFT, 0x60606080);
            break;
        case 3:
            drawBotImage(LEFT, 17, y + 1 + SHIFT, 0x80804080);
            drawBotImage(LEFT, 17, y + 6 + SHIFT, 0x80804080);
            drawBotImage(RIGHT, 17, y + 1 + SHIFT, 0x80804080);
            drawBotImage(RIGHT, 17, y + 6 + SHIFT, 0x80804080);
            break;
        case 4:
            drawBotImage(LEFT, 17, y + 1 + SHIFT, 0x80802080);
            drawBotImage(LEFT, 17, y + 6 + SHIFT, 0x80802080);
            drawBotImage(RIGHT, 17, y + 1 + SHIFT, 0x80802080);
            drawBotImage(RIGHT, 17, y + 6 + SHIFT, 0x80802080);
            drawBotImage(MID, 17, y + 3 + SHIFT, 0x80802080);
            break;
        }
        x = ACTIVE;
        guiDrawImage(chrsel[i].active ? 18 : 19, chrsel[i].active ? 0x800080 : 0x80000080, x + SHIFT * 2, y + 2 + SHIFT);
    }
    for (i = !gv_teamplay.value; i < 3; i++) {
        x = COL + i * WIDTH;
        dlDrawLine(x, FIRST, x, BOTTOM, fg);
    }
    fg = page->cur == 2 ? 0x6e6e6e80 : gv_chrset.value < 8 ? 0x20202040 : 0x40404080;
    bg = page->cur == 2 ? 8256 : 128;
    zoomboxDraw(64, TOP, 263, BOTTOM, bg, fg);
    label = botsList;
    textOutline(64 + (200 - textWidth(label)) / 2, TOP, label, fg, bg);
    for (i = 0; i < 10; i++) {
        int tx = 66, ty = FIRST + i * STEP;
        dlDrawLine(64, ty, 263, ty, fg);
        if (chrlistrowtop + i < chrlistnum) {
#ifdef VERSION_US_1_1
            int id = chrlist[chrlistrowtop + i];
            label = longName(id);
#else
            label = longName(chrlist[chrlistrowtop + i]);
#endif
#ifdef VERSION_EU
            ty += 2;
#endif
            textPrint(&tx, &ty, label, fg);
        }
    }
    y = LEGEND;
    if (mpg.selectedMode == 4) {
        fontflags |= 1;
        guiTriGradient(293, LEGEND + 1, 313 + SHIFT * 6, LEGEND + STEP - 1, teamdata[0].colour, 128, 64);
        textOutline(324, LEGEND + 3, botsLeft, 0x40787880, 20608);
        /* Keep the second legend column in the cursor register. */
        x = 436;
        
        guiTriGradient(437, LEGEND + 1, 457 + SHIFT * 6, LEGEND + STEP - 1, teamdata[1].colour, 128, 64);
        textOutline(468, LEGEND + 3, botsRight, 0x40787880, 20608);
        fontflags &= ~1;
        y += curfont->h;
    }
    for (i = 0; i < 4; i++) {
        if (mpg.allowedteams[i]) continue;
        for (j = 0; j < 10; j++)
            if (chrsel[j].team == i && chrsel[j].chr >= 0) break;
        if (j < 10) {
            label = mpg.selectedMode == 4 ? botsModeWarn : botsWarn;
            drawWarning(292, y, label);
            break;
        }
    }
    fg = chrselflags & 1 ? ((64 + (flashalpha >> 1)) << 16) | 128 :
        ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
    if (page->cur == 3) {
        x = chrgridcol > 0 ? COL + (chrgridcol - 1) * WIDTH : 288;
        y = FIRST + chrgridrow * STEP;
        w = chrgridcol > 0 ? WIDTH : COL - 288 + (chrgridfirstcol - 1) * WIDTH;
        h = STEP;
    } else if (page->cur == 2) {
        x = 64;
        y = FIRST + chrlistrow * STEP;
        w = 200;
        h = STEP;
    }
    if (page->cur == 2 || page->cur == 3)
        zoomboxDraw(x + 1, y + 1, x + w, y + h - 1, 0, fg);
    if (chrselflags & 1) {
        if (!chrmovefromcol) {
            x = 64;
            y = FIRST + chrmovefromrow * STEP;
            w = 200;
            h = STEP;
        } else if (chrmovefromcol == 1) {
            x = 288;
            y = FIRST + chrmovefromrow * STEP;
            w = COL - 288 + (chrgridfirstcol - 1) * WIDTH;
            h = STEP;
        }
        zoomboxDraw(x, y + 1, x + w - 1, y + h - 1, 0, ((64 + (flashalpha >> 1)) << 16) | 128);
        y = FIRST + 2 + chrgridrow * STEP;
        guiDrawImage(3, ((64 + (flashalpha >> 1)) << 16) | 128, 264, y);
    } else if (gv_chrset.value >= 8) {
        fg = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 128;
        if (chrlistnum - chrlistrowtop > 10) guiDrawImage(5, fg, 32, DOWN);
        if (chrlistrowtop > 0) guiDrawImage(6, fg, 32, FIRST + 2);
    }
    textSelect(old);
}
#undef shortName
#undef longName
#ifdef VERSION_US_1_1
char chrSetText126[16] __attribute__((section(".rodata"))) = "Setup Bots";
char chrSetText420[16] __attribute__((section(".rodata"))) = "^2 Edit Bots";
char chrSetText169[16] __attribute__((section(".rodata"))) = "^2 Select Bot";
char chrSetText170[24] __attribute__((section(".rodata"))) = "^2 Ok   ^3 Cancel";
char chrSetText171[40] __attribute__((section(".rodata"))) = "^2 Move   ^1 Copy to all   ^4 Clear";
char chrSetText172[32] __attribute__((section(".rodata"))) = "^2 Change   ^1 Copy to all";
char chrSetText173[40] __attribute__((section(".rodata"))) = "^2 Change   ^1 Copy to all   ^4 Clear";
u8 needOpponents[96] __attribute__((section(".rodata"))) = "There are no bots in the Attackers team.\nPlace at least one bot in the BLUE team.\n`^2 OK";
u8 needTeamMates[112] __attribute__((section(".rodata"))) = "There are no bots in the Defenders team.\nPlace at least one bot in the RED team\nto be the Escortee.\n`^2 OK";
u8 needPlayers[88] __attribute__((section(".rodata"))) = "There are no bots activated.\nYou need at least 2 players for a team game.\n`^2 OK";
u8 needStarts[176] __attribute__((section(".rodata"))) = "The MapMaker Map should have Team Starts\nfor at least two different teams. Turn the\n'Use team starts' option off or add Team\nStarts for other teams with the MapMaker.\n`^2 OK";
char defendersLabel[16] __attribute__((section(".rodata"))) = "DEFENDERS";
char attackersLabel[16] __attribute__((section(".rodata"))) = "ATTACKERS";
char s_screen_adjust[16] __attribute__((section(".rodata"))) = "Screen Adjust";
char s_sound_volume[16] __attribute__((section(".rodata"))) = "Sound volume";
char s_music_volume[16] __attribute__((section(".rodata"))) = "Music volume";
char s_audiovideo[24] __attribute__((section(".rodata"))) = "Audio / Video Options";
char s_awaiting_other_players[24] __attribute__((section(".rodata"))) = "Awaiting other players";
char s_2_start_game[16] __attribute__((section(".rodata"))) = "^2 Start Game";
char s_2_ok_3_back[16] __attribute__((section(".rodata"))) = "^2 Ok   ^3 Back";
char s_blank[8] __attribute__((section(".rodata"))) = "";
#else
#undef botsPreset
#undef botsCustom
#undef botsList
#undef botsLeft
#undef botsRight
#undef botsModeWarn
#undef botsWarn
#endif

/**
 * Fills the bot roster from the chosen preset or custom set.
 *
 * @behavior Copies ten character ids into `chrsel`. Team, skill and active are kept.
 * @param set Set index: 0 to 7 presets, 8 to 10 custom.
 */
void botsetInit(int set) {
    int i;
    if (set < 8) {
        int *bots = ((int (*)[11])(chrpresets + 99))[set];
        for (i = 0; i < 10; i++) {
            chrsel[i].chr = bots[i];
        }
    } else {
        for (i = 0; i < 10; i++) {
            chrsel[i].chr = custombotsets[set - 8][i];
        }
    }
}
/**
 * Steps the bot set setting backward.
 *
 * @behavior Plays sound 141 and moves `gv_chrset` to the previous value, wrapping from 0 to 10 and
 *     skipping locked presets.
 */
void chrsetDec(void) {
    soundStart(141, 0);
    do {
        gv_chrset.value--;
        if (gv_chrset.value < 0) {
            gv_chrset.value = 10;
        }
    } while (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value));
}
/**
 * Steps the bot set setting forward.
 *
 * @behavior Plays sound 141 and moves `gv_chrset` to the next value, wrapping from 10 to 0 and
 *     skipping locked presets.
 */
void chrsetInc(void) {
    soundStart(141, 0);
    do {
        gv_chrset.value++;
        if (gv_chrset.value >= 11) {
            gv_chrset.value = 0;
        }
    } while (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value));
}
void *memcpy(void *dst, const void *src, unsigned int size);

#ifdef VERSION_US_1_1
#define CHRSET_TEXT(i) chrSetText##i
#else
#define CHRSET_TEXT(i) languages[cur_language][i]
#endif
/**
 * Lets the player choose a bot set and edit its members, teams and skills.
 *
 * @behavior Rebuilds the character list and roster. Cross places, moves or cycles the focused
 *     cell, Square removes a bot, Circle copies the column value to all rows and Triangle backs
 *     out. Character changes are kept only for custom sets, which it writes back to
 *     `custombotsets`.
 * @param page Bot setup page.
 */
void chrsetsPageTick(PageInfo *page) {
    int set = gv_chrset.value;
    int preset = set < 8;
    int i, j;
    char *hint;
    pageSet(CHRSET_TEXT(126), &chrsets_page);
    frontfxTick(0);
    chrgridfirstcol = gv_teamplay.value ? 1 : 2;
    chrlistnum = 0;
    for (i = 0; (u32)i < sizeof(characterorder); i++) {
        int c = characterorder[i];
        if (chrAvail(c)) {
            for (j = 0; j < chrlistnum; j++) if (chrlist[j] == c) break;
            if (j == chrlistnum) chrlist[chrlistnum++] = c;
        }
    }
    botsetInit(set);
    if (front->flags & 8) {
        if (page->cur == 3) {
            if (++chrgridrow >= 10) chrgridrow = 0;
            soundStart(140, 0);
        } else if (page->cur == 2) {
            if (++chrlistrow >= 10) {
                if (chrlistnum - chrlistrowtop > 10) {
                    chrlistrow = 9;
                    chrlistrowtop++;
                } else {
                    chrlistrow = 0;
                    chrlistrowtop = 0;
                }
            }
            soundStart(140, 0);
        }
    } else if (front->flags & 4) {
        if (page->cur == 3) {
            if (--chrgridrow < 0) chrgridrow = 9;
            soundStart(140, 0);
        } else if (page->cur == 2) {
            if (--chrlistrow < 0) {
                if (chrlistrowtop > 0) {
                    chrlistrow = 0;
                    chrlistrowtop--;
                } else {
                    chrlistrow = 9;
                    chrlistrowtop = chrlistnum >= 10 ? chrlistnum - 10 : 0;
                }
            }
            soundStart(140, 0);
        }
    } else if (front->flags & 16) {
        if (page->cur == 1) {
            chrsetDec();
#ifdef VERSION_US_1_1
            front->flags &= ~60;
#endif
        } else if (page->cur == 3) {
            if (chrgridcol > 0) {
                chrgridcol--;
                if (chrgridcol < chrgridfirstcol) chrgridcol = 0;
                if (chrgridcol < chrgridfirstcol && preset) {
                    soundStart(142, 0);
                    chrgridcol = chrgridfirstcol;
                } else soundStart(141, 0);
            } else if (preset) soundStart(142, 0);
            else {
                soundStart(141, 0);
                page->cur = 2;
                chrlistrow = chrgridrow;
            }
        }
    } else if (front->flags & 32) {
        if (page->cur == 1) {
            chrsetInc();
#ifdef VERSION_US_1_1
            front->flags &= ~60;
#endif
        } else if (page->cur == 3 && chrgridcol < 3 && !(chrselflags & 1)) {
            soundStart(141, 0);
            chrgridcol++;
            if (chrgridcol < chrgridfirstcol) chrgridcol = chrgridfirstcol;
        } else if (page->cur == 2) {
            soundStart(141, 0);
            page->cur = 3;
            chrgridrow = chrlistrow;
        } else soundStart(142, 0);
    } else if (joyNewBut(0) & 64) {
        if (page->cur == 1) {
            if (preset) {
                soundStart(140, 0);
                page->cur = 3;
                chrgridcol = chrgridfirstcol;
                chrgridrow = 0;
            } else {
                soundStart(140, 0);
                for (i = 0; i < 10; i++) if (chrsel[i].chr >= 0) break;
                if (i < 10) page->cur = 3;
                else {
                    chrlistrow = 0;
                    page->cur = 2;
                    chrlistrowtop = 0;
                }
                chrgridrow = 0;
                chrgridcol = 0;
            }
        } else if (page->cur == 3) {
            if (!chrgridcol) {
                if (chrselflags & 1) {
                    if (chrmovefromcol == 1 && chrmovefromrow != chrgridrow) {
                        ChrSelSlot tmp = chrsel[chrgridrow];
                        chrsel[chrgridrow] = chrsel[chrmovefromrow];
                        chrsel[chrmovefromrow] = tmp;
                        chrselflags &= ~1;
                        soundStart(141, 0);
                    } else if (!chrmovefromcol) {
assign:
                        for (i = chrgridrow - 1; i >= 0; i--) if (chrsel[i].chr >= 0) break;
                        if (i >= 0) chrsel[chrgridrow] = chrsel[i];
                        else chrsel[chrgridrow].skill = 2;
                        chrsel[chrgridrow].chr = chrlist[chrlistrowtop + chrlistrow];
                        chrselflags &= ~1;
                        chrsel[chrgridrow].active = 1;
                        page->cur = !chrmovefromcol ? 2 : 3;
                        soundStart(143, 0);
                    } else chrselflags &= ~1;
                } else if (!preset) {
                    chrselflags |= 1;
                    chrmovefromrow = chrgridrow;
                    chrmovefromcol = 1;
                    soundStart(141, 0);
                }
            } else if (chrgridcol == 1) {
                chrsel[chrgridrow].team = (chrsel[chrgridrow].team + 1) % 4;
                soundStart(140, 0);
            } else if (chrgridcol == 2) {
                chrsel[chrgridrow].skill = (chrsel[chrgridrow].skill + 1) % 5;
                soundStart(140, 0);
            } else if (chrgridcol == 3) {
                chrsel[chrgridrow].active ^= 1;
                soundStart(140, 0);
            }
        } else if (page->cur == 2) {
            if (chrselflags & 1) {
                if (chrlistrow + chrlistrowtop < chrlistnum) {
                    page->cur = 3;
                    chrgridrow = chrmovefromrow;
                    chrgridcol = 0;
                    goto assign;
                }
                soundStart(142, 0);
            } else if (chrlistrowtop + chrlistrow < chrlistnum && !preset) {
                soundStart(143, 0);
                chrselflags |= 1;
                page->cur = 3;
                chrmovefromrow = chrlistrow;
                chrmovefromcol = 0;
                for (chrgridrow = 0; chrgridrow < 10; chrgridrow++)
                    if (chrsel[chrgridrow].chr < 0) break;
                if (chrgridrow == 10) chrgridrow = chrlistrow;
            }
        }
    } else if (joyNewBut(front->activePlayer) & 16) {
        if (chrselflags & 1) {
            if (!chrmovefromcol) {
                page->cur = 2;
                chrlistrow = chrmovefromrow;
            } else {
                page->cur = 3;
                chrgridrow = chrmovefromrow;
            }
            chrselflags &= ~1;
            soundStart(142, 0);
            joyClearAll(0);
        } else if (page->cur != 1) {
            page->cur = 1;
            joyClearAll(0);
        }
    } else if (joyNewBut(0) & 128) {
        if (!(chrselflags & 1) && page->cur == 3 && !preset) {
            soundStart(142, 0);
            if (chrgridrow < 9) memcpy(&chrsel[chrgridrow], &chrsel[chrgridrow + 1], (9 - chrgridrow) * sizeof(ChrSelSlot));
            chrsel[9].chr = -1;
        }
    } else if (joyNewBut(0) & 32) {
        if (!(chrselflags & 1) && page->cur == 3 && (chrgridcol || !preset) && chrsel[chrgridrow].chr >= 0) {
            soundStart(144, 0);
            for (i = 0; i < 10; i++) {
                if (i == chrgridrow) continue;
                switch (chrgridcol) {
                case 0: chrsel[i].chr = chrsel[chrgridrow].chr; break;
                case 1: chrsel[i].team = chrsel[chrgridrow].team; break;
                case 2: chrsel[i].skill = chrsel[chrgridrow].skill; break;
                case 3: chrsel[i].active = chrsel[chrgridrow].active; break;
                }
            }
        }
    }
    if (!preset) for (i = 0; i < 10; i++) custombotsets[set - 8][i] = chrsel[i].chr;
    hint = 0;
    i0500[4].text = CHRSET_TEXT(168);
    if (page->cur == 1) hint = CHRSET_TEXT(420);
    else if (page->cur == 2) hint = CHRSET_TEXT(169);
    else if (page->cur == 3) {
        if (chrselflags & 1) {
            hint = CHRSET_TEXT(170);
            i0500[4].text = 0;
        } else if (!chrgridcol) {
            if (!preset) hint = CHRSET_TEXT(171);
        } else if (chrgridcol > 0) {
            if (preset) hint = CHRSET_TEXT(172);
            else hint = CHRSET_TEXT(173);
        }
    }
    i0500[3].text = hint;
#ifndef VERSION_US_1_1
    if (page->cur == 1) front->flags &= ~48;
#endif
    menutick(page, &chrsets_menu);
    page->numboxes = stdMenumake(page->boxes, &chrsets_menu);
}

#undef CHRSET_TEXT
/**
 * Drops any stored choice that the signed on players have not unlocked.
 *
 * @behavior Resets the list cursors, removes a locked weapon and weapon set, falls back from a
 *     locked bot set and blanks locked characters in the custom sets.
 */
void checkUnavailableThings(void) {
    int i, j;
    chrlistrow = 0;
    chrlistrowtop = 0;
    gunzlistrow = 0;
    gunzlistrowtop = 0;
    if (!weaponsetAvail(8)) {
        if (gv_weaponset.value - 1 == 8) {
            gv_weaponset.value = 3;
        }
        for (i = 0; i < 5; i++) {
            if (gunzpack[i] == 32) {
                for (j = i; j < 4; j++) {
                    gunzpack[j] = gunzpack[j + 1];
                }
                gunzpack[j] = -1;
            }
        }
    }
    if (gv_chrset.value < 8 && !botsetAvail(gv_chrset.value)) {
        gv_chrset.value = 0;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 10; j++) {
            if (custombotsets[i][j] >= 0 && !chrAvail(custombotsets[i][j])) {
                custombotsets[i][j] = -1;
            }
        }
    }
}
/**
 * Counts the teams that the chosen map and mode permit.
 *
 * @behavior Reads `mpg.allowedteams`. It has no side effects.
 * @return 0 to 4.
 */
int numAllowedTeams(void) {
    int i;
    int count = 0;
    for (i = 0; i < 4; i++) {
        if (mpg.allowedteams[i]) {
            count++;
        }
    }
    return count;
}
int mmfileGetItemCount(int *map, int item);

/**
 * Works out which of the four teams the chosen mode and custom map can support.
 *
 * @behavior Allows all teams, then on a custom map removes teams lacking the start points or bases
 *     the mode requires. Mode 4 allows only the first two. It writes `mpg.allowedteams`.
 */
void checkAllowedTeams(void) {
    int i;
    memset(mpg.allowedteams, 1, 4);
    if (mpg.arcadeIdx == 18 && mmtempbuffer[0] == 0x1324626) {
        if (((mpg.selectedMode == 3 || mpg.selectedMode == 1) && gv_teamplay.value && gv_useteamstarts.value)
            || (gamemodedata + mpg.selectedMode)->requiresStarts) {
            for (i = 0; i < 4; i++) {
                if (!mmfileGetItemCount(mmtempbuffer, i + 1)) mpg.allowedteams[i] = 0;
            }
        }
        if ((gamemodedata + mpg.selectedMode)->requiresBases) {
            for (i = 0; i < 4; i++) {
                if (!mmfileGetItemCount(mmtempbuffer, i + 5)) mpg.allowedteams[i] = 0;
            }
        }
    }
    if (mpg.selectedMode == 4) {
        memset(mpg.allowedteams, 0, 4);
        mpg.allowedteams[1] = mpg.allowedteams[0] = 1;
    }
}
/**
 * Counts the active bots that will take part.
 *
 * @behavior Counts filled, active rows of `chrsel` on allowed teams. It has no side effects.
 * @param team 0 for all, else team 1 to 4.
 * @return Number of bots.
 */
int countBots(int team) {
    int i;
    int count = 0;
    for (i = 0; i < 10; i++) {
        if (chrsel[i].active && chrsel[i].chr >= 0 && mpg.allowedteams[chrsel[i].team]) {
            if (team == 0) {
                count++;
            } else if (chrsel[i].team + 1 == team) {
                count++;
            }
        }
    }
    return count;
}
/**
 * Keeps players from all landing on one side with nobody to fight.
 *
 * @behavior Allows a team when another team has a bot or player, or some player has not chosen
 *     yet. Modes 4 and 6 allow only team 1. It has no side effects.
 * @param team Team 1 to 4.
 * @return Non zero when a player may join it.
 */
int selectableTeam(int team) {
    int i;
    int count;
    int unavail;
    if (mpg.selectedMode == 4) {
        return team == 1;
    }
    if (mpg.selectedMode == 6) {
        return team == 1;
    }
    if (!mpg.allowedteams[team - 1]) {
        return 0;
    }
    count = 0;
    unavail = 0;
    {
    register int t __asm__("$10") = team;
    for (i = 0; i < 10; i++) {
        if (chrsel[i].active && chrsel[i].chr >= 0 && mpg.allowedteams[chrsel[i].team]) {
            if (chrsel[i].team + 1 != t) {
                count++;
            }
        }
    }
    }
    for (i = 0; i < frontmpg_numplayers; i++) {
        if (playerteams[i] >= 0) {
            if (playerteams[i] + 1 != team) {
                count++;
            }
        } else {
            unavail++;
        }
    }
    if (!unavail) {
        return count != 0;
    }
    return 1;
}
/**
 * Detects that the team choice is forced, so the menu can skip it.
 *
 * @behavior Tests all four teams with `selectableTeam`. It has no side effects.
 * @return The single selectable team 1 to 4, or 0 when there are several or none.
 */
int onlyoneselectableteam(void) {
    int last = 0;
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (selectableTeam(i + 1)) {
            last = i;
            count++;
        }
    }
    return (count == 1) ? last + 1 : 0;
}
#ifdef VERSION_US_1_1
#else
#define needOpponents ((u8 *)languages[cur_language][429])
#define needTeamMates ((u8 *)languages[cur_language][430])
#define needPlayers ((u8 *)languages[cur_language][431])
#define needStarts ((u8 *)languages[cur_language][432])
#endif

/**
 * Blocks the start of a match whose teams cannot work.
 *
 * @behavior Checks that opponents and team mates exist for the mode and that a custom map has
 *     starts for two teams. On failure it opens a message box.
 * @return 1 when the match may start, else 0.
 */
int checkOkToGo(void) {
    int i, count;
    switch (mpg.selectedMode) {
    case 4:
        if (!countBots(2)) {
            frontStartMessage(0, needOpponents, 0x6464647f, 0);
            return 0;
        }
        if (!countBots(1)) {
            frontStartMessage(0, needTeamMates, 0x6464647f, 0);
            return 0;
        }
        break;
    case 6:
        break;
    default:
        if (!gv_teamplay.value) break;
        if (!countBots(0) && frontmpg_numplayers < 2) {
            frontStartMessage(0, needPlayers, 0x6464647f, 0);
            return 0;
        }
        if (mpg.arcadeIdx == 18 && mmtempbuffer[0] == 0x1324626) {
            if (((mpg.selectedMode == 3 || mpg.selectedMode == 1) && gv_teamplay.value && gv_useteamstarts.value)
                || (gamemodedata + mpg.selectedMode)->requiresStarts) {
                count = 0;
                for (i = 0; i < 4; i++) {
                    if (mmfileGetItemCount(mmtempbuffer, i + 1)) count++;
                }
                if (count < 2) {
                    frontStartMessage(0, needStarts, 0x6464647f, 0);
                    return 0;
                }
            }
        }
    }
    return 1;
}
/**
 * Draws or counts the icons of the human players on a team.
 *
 * @behavior Considers players who have reached team choice, all of them without team play.
 * @param team Team 1 to 4, ignored without team play.
 * @param x Cursor, advanced 16 pixels per icon drawn, or by 1 per player when counting.
 * @param y Top edge in pixels, or negative to only count.
 */
void drawTeamPlayers(int team, int *x, int y) {
    int i;
    for (i = 0; i < frontmpg_numplayers; i++) {
        if ((!gv_teamplay.value || playerteams[i] + 1 == team) && state[i] >= 4) {
            if (y >= 0) {
                int image = chrs[signonarray[signonGet(i)].prefs[21]].gender == 1 ? 23 : 22;
                guiDrawImage(image, 64, *x + 3, y + 1);
                guiDrawImage(image, 0x80800080, *x, y);
                *x += 16;
            } else {
                (*x)++;
            }
        }
    }
}

/**
 * Draws or counts the icons of the bots on a team.
 *
 * @behavior Considers active bots, all of them without team play.
 * @param team Team 1 to 4, ignored without team play.
 * @param x Cursor, advanced 16 pixels per icon drawn, or by 1 per bot when counting.
 * @param y Top edge in pixels, or negative to only count.
 * @param flag Non zero to tint icons in the team color under team play.
 */
void drawTeamBots(int team, int *x, int y, int flag) {
    int i;
    for (i = 0; i < 10; i++) {
        if ((!gv_teamplay.value || (chrsel[i].team + 1 == team && mpg.allowedteams[chrsel[i].team]))
            && chrsel[i].active && chrsel[i].chr >= 0) {
            if (y >= 0) {
                u32 color;
                int image;
                if (gv_teamplay.value && flag)
                    color = (teamdata + team - 1)->colour;
                else
                    color = 0x80808080;
                image = chrs[chrsel[i].chr].gender == 1 ? 23 : 22;
                guiDrawImage(image, 64, *x + 3, y + 1);
                guiDrawImage(image, color, *x, y);
                *x += 16;
            } else {
                (*x)++;
            }
        }
    }
}

/**
 * Summarizes on the options page which bots will join.
 *
 * @behavior Prints whether there are bots and then one icon per bot. Draws nothing in mode 6.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 */
void drawBotSet(int x, int y)
{
    char *label;
    int i;
#ifdef VERSION_US_1_1
    label = countBots(0) ? s_bots : s_nobots;
#else
    label = countBots(0) ? languages[cur_language][362] : languages[cur_language][363];
#endif
    if (mpg.selectedMode != 6) {
        textOutline(x, y, label, menuitem_fgcol, menuitem_bgcol);
        if (countBots(0)) {
            y += 2;
            x += 32 + textWidth(label);
            if (!gv_teamplay.value) {
                drawTeamBots(0, &x, y, 0);
            } else {
                for (i = 0; i < 4; i++) {
                    drawTeamBots(i + 1, &x, y, 1);
                }
            }
        }
    }
}

void guiVGradient(int, int, int, int, u32, int, int);

/**
 * Shows along the bottom of character select who is on which side.
 *
 * @behavior Draws player and bot icons on one bar, or one bar per allowed team, widening an
 *     overfull one. Draws nothing in mode 6.
 */
void drawLittleGuys(void)
{
    int i, left, width;
    register int y __asm__("$19");
    int right;
    int extra, shrink, large, largeWidth;
    register int available __asm__("$19");
    int count, x;

    if (mpg.selectedMode == 6)
        return;
    if (!gv_teamplay.value) {
        int start = 20;
        int bottom = window.h;
        y = bottom - 10;
        guiVGradient(16, bottom - 9, window.w - 17, bottom - 1, 0x50505080, 0, 128);
        drawTeamPlayers(0, &start, y);
        drawTeamBots(0, &start, y, 0);
        return;
    }
    if (!numAllowedTeams())
        return;
    width = (window.w - 32) / numAllowedTeams();
    available = width - 8;
    
    extra = shrink = 0;
    large = -1;
    for (i = 0; i < 4; i++) {
        if (mpg.allowedteams[i]) {
            count = 0;
            drawTeamPlayers(i + 1, &count, -1);
            drawTeamBots(i + 1, &count, -1, 0);
            if (count * 16 + 8 > width) {
                large = i;
                extra = count * 16 - available;
                if (numAllowedTeams() > 1)
                    shrink = extra / (numAllowedTeams() - 1);
                break;
            }
        }
    }
    largeWidth = width + extra;
    {
        register int bottom __asm__("$4") = window.h;
        y = bottom - 10;
    }
    left = 16;
    for (i = 0; i < 4; i++) {
        if (!mpg.allowedteams[i])
            continue;
        {
            int span = width - shrink;
            if (i == large)
                span = largeWidth;
            right = left + span;
        }
        {
            register int edge = window.w;
            register int test __asm__("$3") = edge - 16;
            /* Keep the clamp in the taken branch delay slot. */
            __asm__ volatile(".set push\n\t.set noreorder\n\tslt %1,%1,%0\n\tbnezl %1,1f\n\taddiu %0,%2,-16\n1:\n\t.set pop"
                : "+r"(right), "+&r"(test) : "r"(edge) : "memory");
        }
        guiVGradient(left, y + 1, right - 1, y + 9, (teamdata + i)->colour, 0, 128);
        x = left + 4;
        if (mpg.selectedMode == 4) {
            fontflags |= 1;
#ifdef VERSION_US_1_1
            textOutline(left + 4, y + 2, i + 1 == 1 ? defendersLabel : attackersLabel, 0x40787880, 20608);
#else
            textOutline(left + 4, y + 2, i + 1 == 1 ? languages[cur_language][423] :
                        languages[cur_language][424], 0x40787880, 20608);
#endif
            fontflags &= ~1;
            x += (window.w - 32) / 5;
            count = 0;
            drawTeamPlayers(i + 1, &count, -1);
            drawTeamBots(i + 1, &count, -1, 0);
            if (x + count * 16 + 4 > right)
                x = right - (count * 16 + 4);
        }
        drawTeamPlayers(i + 1, &x, y);
        drawTeamBots(i + 1, &x, y, 0);
        left = right;
    }
}

/**
 * Draws a flashing warning line with its symbol.
 *
 * @behavior Draws image 36 and the text pulsing with `flashalpha`, then restores the font.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param msg Warning text.
 */
void drawWarning(int x, int y, char *msg) {
    u32 col = ((u32)flashalpha << 24) | ((u32)flashalpha << 16) | 0x80;
    int old = textSelect(1);
    guiDrawImage(36, col, (float)x, (float)(y + 2));
    textOutline(x + 16, y, msg, col, 128);
    textSelect(old);
}
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
void dlDrawLine(int x0, int y0, int x1, int y1, u32 col);

/**
 * Shows screen edge markers while the player adjusts the picture position.
 *
 * @behavior Draws the shared background and, with the position row focused, flashing corner
 *     brackets and a border.
 * @param page Audio and video page.
 */
void audiovideoPageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (page->cur == 5) {
        int left = window.x0 + 2;
        int y = window.y0;
        int right = window.x1 - 2;
        int bottom = window.y1;
        u32 corner = 0x800000 | quickflash;
        u32 edge = 0x7f7f7f00 | flashalpha;
        dlFillRectangle(left, y + 2, left + 200, y + 11, corner);
        dlFillRectangle(left, y + 12, left + 20, y + 52, corner);
        dlFillRectangle(right - 200, y + 2, right, y + 11, corner);
        dlFillRectangle(right - 19, y + 12, right, y + 52, corner);
        dlFillRectangle(right - 19, bottom - 52, right, bottom - 2, corner);
        dlFillRectangle(right - 200, bottom - 12, right - 20, bottom - 2, corner);
        dlFillRectangle(left, bottom - 52, left + 19, bottom - 2, corner);
        dlFillRectangle(left + 20, bottom - 12, left + 200, bottom - 2, corner);
        dlDrawLine(left, y + 2, right, y + 2, edge);
        dlDrawLine(left, bottom - 2, right, bottom - 2, edge);
        dlDrawLine(left, y + 2, left, bottom - 3, edge);
        dlDrawLine(right, y + 2, right, bottom - 3, edge);
    }
}
/**
 * Runs the audio and video settings page.
 *
 * @behavior Sets the heading, hides the volume rows of disabled music or sound and runs the menu.
 * @param page Audio and video page.
 */
void audiovideoPageTick(PageInfo *page)
{
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(s_audiovideo, &audiovideo_page);
#else
    pageSet(languages[cur_language][120], &audiovideo_page);
#endif
    frontfxTick(0);
    if (gv_playmusic.value) {
        i04b00[1].itemflags &= ~0x4040;
    } else {
        i04b00[1].itemflags |= 0x4040;
    }
    if (gv_playsound.value) {
        i04b00[3].itemflags &= ~0x4040;
    } else {
        i04b00[3].itemflags |= 0x4040;
    }
    menutick(page, &audiovideo_menu);
    page->numboxes = stdMenumake(page->boxes, &audiovideo_menu);
}
/**
 * Nudges certain preview characters so that they stand well in the picture.
 *
 * @behavior Offsets x and z for character ids 2, 27, 28, 62, 40, 46 and 60 and leaves others
 *     alone.
 * @param p Preview character.
 */
void tlhAdjustChrPosition(CharProp *p) {
    switch (((CnChr *)p->door)->type) {
    case 2:
    case 27:
    case 28:
    case 62:
        p->pos[0] += -0.95;
        p->pos[1] += 0.0f;
        p->pos[2] += 0.3;
        break;
    case 40:
    case 46:
    case 60:
        p->pos[0] += 0.0;
        p->pos[1] += 0.0f;
        p->pos[2] += 0.29;
        break;
    }
}
#ifdef VERSION_US_1_1
char handicapTitle[16] __attribute__((section(".rodata"))) = "Select Handicap";
#endif
void obFreeTextures(int id);
void propDelete(CharProp *p);
/* The animation words of a preview prop's object instance. */
#define ANIM_OB(p) ((FrontAnimOb *)(p)->ob)
/* The EE passes the preview coordinates in a separate floating point register bank. */
CharProp *previewChrNew(int type, int head, int alt, int chrnum,
                       float x, float y, float z, float angle, int pad, int bbox) __asm__("chrNew");
void obInstSetAnim(ObInstance *ob, int anim, float frame);
void animStopImmediately(void);

/**
 * Swaps the 3D preview model of a player for another character.
 *
 * @behavior Deletes the old character, weapons and stage prop, freeing textures no other preview
 *     uses, then creates the new one with its idle animation in front of the camera.
 * @param player Player index, 0 to 3.
 * @param chr Character id.
 */
void selectChar(int player, int chr) {
    int i, n;
    CharProp *p;
    if (stageprop[player]) {
        propDelete(stageprop[player]);
        stageprop[player] = 0;
        propdrawflag[player] = 0;
    }
    if (gun[player]) {
        propDelete(gun[player]);
        gun[player] = 0;
        gundrawflag[player] = 0;
    }
    if (gun2[player]) {
        propDelete(gun2[player]);
        gun2[player] = 0;
        gundrawflag2[player] = 0;
    }
    if (chrprops[player]) {
        n = 0;
        for (i = 0; i < 4; i++) {
            if (chrprops[i] && (int)chrprops[i]->ob->model == (int)chrprops[player]->ob->model) n++;
        }
        if (n == 1) obFreeTextures((int)chrprops[player]->ob->model);
        propDelete(chrprops[player]);
        chrprops[player] = 0;
    }
    p = previewChrNew(chr, chr, 1, player, 0.0f, 0.0f, 0.0f, 0.0f, -1, 1);
    p->poolIndex = player;
    p->flags10 |= 0x01000000;
    p->flags10 &= ~0x0e000000;
    p->timer = 0;
    if (chr >= 41 && chr <= 43) {
        obInstSetAnim(p->ob, fe_animation_list[chr][0], 0.0f);
    } else if (chr == 29) {
        obInstSetAnim(p->ob, fe_animation_list[chr][0], 0.55f);
    } else {
        obInstSetAnim(p->ob, fe_animation_list[chr][0], 1.0f);
    }
    p->timer = 0;
    p->pos[0] = currentplayer->eye.x + currentplayer->look.x * 2.3f;
    p->pos[1] = currentplayer->eye.y + currentplayer->look.y * 2.3f - 1.0f;
    p->pos[2] = currentplayer->eye.z + currentplayer->look.z * 2.3f;
    tlhAdjustChrPosition(p);
    chrprops[player] = p;
}
/**
 * Turns a preview character to a fixed facing.
 *
 * @behavior Sets the angle of the prop and its character data and stops any spin.
 * @param p Preview character.
 * @param angle Heading in degrees.
 */
void rotateChar(CharProp *p, float angle) {
    p->yawMax = angle;
    ((CnChr *)p->door)->facing = angle;
    p->yawMin = 0;
}

void matrixRotY(float *matrix, float radians);
void matrixVecRotAligned(float *matrix, float *v);
int dlSetZB(int mode);
void obInstGfx(ObInstance *ob, int pass);

#define DRAW_PREVIEW(prop, enabled, pass) \
    if (prop[front->activePlayer] && enabled[front->activePlayer] && !(prop[front->activePlayer]->flags10 & 0x100)) \
        obInstGfx(prop[front->activePlayer]->ob, pass)

/**
 * Renders a player's preview character with its weapons, prop and stage.
 *
 * @behavior Applies the model offset and facing, draws the opaque and then the translucent parts
 *     when visible, and adds the slide offset of the current player.
 * @param p Preview character of the current player.
 * @note It changes the positions of the preview objects, which `animTick` undoes on the next
 *     frame.
 */
void drawChar(CharProp *p) {
    float matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int zb;
    offset[0] = ANIM_OB(p)->offset[0];
    offset[1] = ANIM_OB(p)->offset[1];
    offset[2] = ANIM_OB(p)->offset[2];
    matrixRotY(matrix, p->yaw * 3.1415927f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    p->pos[0] += offset[0];
    switch (((CnChr *)p->door)->type) {
    case 40:
    case 46:
    case 60:
        rotateChar(p, 198.0f);
        break;
    default:
        rotateChar(p, 180.0f);
        break;
    }
    p->pos[2] += offset[2];
    if (stageprop[front->activePlayer] && propdrawflag[front->activePlayer]) {
        offset[0] = ANIM_OB(stageprop[front->activePlayer])->offset[0];
        offset[1] = ANIM_OB(stageprop[front->activePlayer])->offset[1];
        offset[2] = ANIM_OB(stageprop[front->activePlayer])->offset[2];
        matrixRotY(matrix, stageprop[front->activePlayer]->yaw * 3.1415927f / 180.0f);
        matrixVecRotAligned(matrix, offset);
        stageprop[front->activePlayer]->pos[0] += offset[0];
        stageprop[front->activePlayer]->pos[2] += offset[2];
        stageprop[front->activePlayer]->yawMax = 180.0f;
        stageprop[front->activePlayer]->yaw = 180.0f;
    }
    if (p->flags10 & 1) {
#ifdef VERSION_US_1_1
        dlSetBlend(1);
#else
        dlSetBlend(0);
#endif
        zb = dlSetZB(3);
        obInstGfx(p->ob, 0);
        DRAW_PREVIEW(gun, gundrawflag, 0);
        DRAW_PREVIEW(gun2, gundrawflag2, 0);
        if (stage[front->activePlayer]) obInstGfx(stage[front->activePlayer]->ob, 0);
        DRAW_PREVIEW(stageprop, propdrawflag, 0);
#ifdef VERSION_US_1_1
        dlSetBlend(2);
#else
        dlSetBlend(1);
#endif
        dlSetZB(2);
        obInstGfx(p->ob, 1);
        DRAW_PREVIEW(gun, gundrawflag, 1);
        DRAW_PREVIEW(gun2, gundrawflag2, 1);
        DRAW_PREVIEW(stageprop, propdrawflag, 1);
        dlSetZB(zb);
    }
    p->pos[0] += fxStageOffset[front->activePlayer];
    stage[front->activePlayer]->pos[0] += fxStageOffset[front->activePlayer];
    if (stageprop[front->activePlayer]) stageprop[front->activePlayer]->pos[0] += fxStageOffset[front->activePlayer];
}
#undef DRAW_PREVIEW
/**
 * Draws the left and right arrows around a choice.
 *
 * @behavior Places the arrows around the screen center, wide enough for the text.
 * @param y Top of the row in pixels.
 * @param text Label between the arrows, or null for the default width.
 */
void drawSelectCharArrows(int y, char *text) {
    int width = 400 >> window.xwide;
    float arrowY;
    if (text && width < textWidth(text)) {
        width = textWidth(text);
    }
    arrowY = y + 3;
    guiDrawImage(20, 0x00800080, (float)(window.xc - width / 2 - 18), arrowY);
    guiDrawImage(21, 0x00800080, (float)(window.xc + width / 2), arrowY);
}

/**
 * Prints a character name on a menu row.
 *
 * @behavior Centers the name at the box with `id`, flashing with arrows when selected. Draws
 *     nothing without such a box.
 * @param page Page that holds the box.
 * @param id Box id of the row.
 * @param name Name to print.
 * @param selected Non zero when the player can change it.
 */
void drawCharName(PageInfo *page, u16 id, char *name, int selected) {
    Box *box = frontGetBox(page, id);
    if (box) {
        int y = window.y0 + box->y;
        u32 color;
        int flags;
        if (selected) {
            drawSelectCharArrows(y, name);
            {
                register u32 rgb __asm__("$16");
                register u32 selectedColor;
                register u32 phase __asm__("$3");
                /* Match the EE compiler's ordering of the color immediates. */
                __asm__ volatile("lui %0,0x7f7f\n\t"
                                 "lw %2,%3\n\t"
                                 "lui %1,0x4078\n\t"
                                 "ori %0,%0,0x7f80\n\t"
                                 "ori %1,%1,0x7880\n\t"
                                 "andi %2,%2,0x20\n\t"
                                 "movn %0,%1,%2"
                                 : "=&r"(rgb), "=&r"(selectedColor), "=&r"(phase)
                                 : "m"(tickframenum));
                color = rgb;
            }
            flags = 20608;
        } else {
            color = menuitem_fgcol;
            flags = menuitem_bgcol;
        }
        textOutline(window.xc - textWidth(name) / 2, y, name, color, flags);
    }
}

#ifdef VERSION_US_1_1
#else
#define handicapTitle languages[cur_language][421]
#endif
/**
 * Draws one player's pane of character select.
 *
 * @behavior Draws the preview model, the focus bar and the name, handicap or team row that matches
 *     the player's step.
 * @param page Pane page.
 */
void chrplayerPageDraw(PageInfo *page) {
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    int chr = prefs[21];
    Box *box;
    int rect[4];
    int x, y, old;
    u32 fg, bg, selected;
    char *s;
    if (front->activePlayer > 0) menuitemHighlight(page);
    fxSelectCharGfx();
    box = frontGetBox(page, page->cur);
    if (box && box->text) {
        rect[0] = window.xc - window.w / 4;
        rect[1] = window.y0 + box->y + 1;
        rect[2] = window.xc + window.w / 4;
        rect[3] = window.y0 + box->y + box->h - 1;
        dlFillRectangle(rect[0], rect[1], rect[2], rect[3], flashalpha | 0x8000);
    }
    switch (state[front->activePlayer]) {
    case 2:
#ifdef VERSION_US_1_1
        drawCharName(page, 1, chrs[chr].name, 1);
#else
        drawCharName(page, 1, languages[cur_language][chrs[chr].name_idx], 1);
#endif
        break;
    case 3:
#ifdef VERSION_US_1_1
        s = handicapstrings[prefs[23]];
#else
        s = languages[cur_language][handicapstrings[prefs[23]]];
#endif
        x = window.xc - textWidth(s) / 2;
        y = window.y0 + frontGetBox(page, 1)->y;
        textOutline(x, y, s, (framenum & 32) ? 0x7f7f7f80 : 0x40787880, 20608);
        drawSelectCharArrows(y, s);
        s = handicapTitle;
        textOutline(window.xc - textWidth(s) / 2, y - 12, s, menuitem_fgcol, menuitem_bgcol);
        break;
    case 4:
        if (page->numboxes) {
            int x, y;
            char *s;
            register int ty __asm__("$5");
#ifdef VERSION_US_1_1
            register int phase __asm__("$5");
            s = (teamdata + playerteams[front->activePlayer])->name;
            phase = tickframenum;
            selected = (phase & 32) ? 0x7f7f7f80 : 0x40787880;
#else
            s = languages[cur_language][teamdata[playerteams[front->activePlayer]].name];
            selected = (tickframenum & 32) ? 0x7f7f7f80 : 0x40787880;
#endif
            old = textSelect(2);
            box = frontGetBox(page, 1);
            ty = window.y0;
            y = ty + box->y;
            x = window.xc - (180 >> window.xwide);
            guiHGradient(x, y - 1, x + (360 >> window.xwide),
                         y + ((fontflags & 1) ? curfont->h >> 1 : curfont->h),
                         (teamdata + playerteams[front->activePlayer])->colour, 128, 0);
            fg = page->cur == 1 ? selected : menuitem_fgcol;
            bg = page->cur == 1 ? 20608 : menuitem_bgcol;
            textOutline(window.xc - textWidth(s) / 2, y, s, fg, bg);
            textSelect(old);
            if (page->cur == 1) {
                register int center __asm__("$3");
                register int ax __asm__("$6");
                center = window.xc;
                ax = center - (200 >> window.xwide) - 18;
                {
                    register float ay __asm__("$f13") = y + 3;
                    guiDrawImage(20, 0x800080, ax, ay);
                }
                center = window.xc;
                ax = center + (200 >> window.xwide);
                guiDrawImage(21, 0x800080, ax, y + 3);
            }
        }
        break;
    }
}
void obResetTextures(void);
/**
 * Removes all preview characters when the front end is left.
 *
 * @behavior Frees their textures and props and resets the object textures.
 */
void resetchrprops(void)
{
    int i, j, n;
    for (i = 0; i < 4; i++) {
        n = 0;
        if (chrprops[i]) {
            for (j = 0; j < 4; j++) {
                if (chrprops[j] && (int)chrprops[j]->ob->model == (int)chrprops[i]->ob->model) {
                    n++;
                }
            }
            if (n == 1) {
                obFreeTextures((int)chrprops[i]->ob->model);
            }
            propDelete(chrprops[i]);
            chrprops[i] = 0;
        }
    }
    obResetTextures();
}
void fxSelectCharTick(int story);
void fxSelectCharLeft(int story);
void fxSelectCharRight(int story);
void fxSelectCharInit(int player, int chr);
void fxSelectCharFlashInit(int player);
void animTick(PageInfo *page);
void joyClearButs(int player, int mask);
void frontmpgStartGame(void);

/**
 * Takes one player through character, handicap and team choice to ready.
 *
 * @behavior Steps `state` for the current player, saving character, handicap and team into the
 *     profile. Triangle steps back, and for player 0 at the first step leaves the page. When all
 *     are ready, player 0 starts the match with Cross or Start.
 * @param page Pane page.
 */
void chrplayerPageTick(PageInfo *page) {
    MenuDef *m = 0;
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    int i, team;
    fxSelectCharTick(0);
    animTick(page);
    switch (state[front->activePlayer]) {
    case 2:
        playerteams[front->activePlayer] = -1;
        if (!front->activePlayer && (joyNewBut(0) & 16)) {
            pageOut();
            return;
        }
        joyClearButs(front->activePlayer, 16);
        if (((joyNewBut(front->activePlayer) & 0x840) || fxSelect[front->activePlayer]) && page->cur == 1) {
            if (fxCurChr[front->activePlayer] == fxNewChr[front->activePlayer]) fxSelect[front->activePlayer] = 1;
            if (!fxStageDirection[front->activePlayer]) {
                fxSelectCharFlashInit(front->activePlayer);
                fxSelect[front->activePlayer] = 0;
                if (!gv_handicaps.value) goto chooseTeam;
                state[front->activePlayer] = 3;
                m = &chrselect_handicap_menu;
                joyClearAll(0);
                break;
            }
        }
        if (page->cur == 1) {
            for (i = 0; (u32)i < sizeof(characterorder); i++)
                if (characterorder[i] == prefs[21]) break;
            if ((front->flags & 16) && fxStageDirection[front->activePlayer] != -1) {
                soundStart(140, 0);
                fxSelectCharLeft(0);
                fxSelectCharInit(front->activePlayer, prefs[21]);
            } else if ((front->flags & 32) && fxStageDirection[front->activePlayer] != 1) {
                soundStart(140, 0);
                fxSelectCharRight(0);
                fxSelectCharInit(front->activePlayer, prefs[21]);
            }
        }
        m = front->activePlayer > 0 ? &chrselect_main_menu_p234 : &chrselect_main_menu;
        break;
    case 3:
        m = &chrselect_handicap_menu;
        if (front->flags & 48) {
            int handicap = prefs[23];
            soundStart(140, 0);
            if (front->flags & 16) {
                if (--handicap < 0) handicap = 6;
            } else if (front->flags & 32) {
                soundStart(140, 0);
                if (++handicap > 6) handicap = 0;
            }
            if (prefs[23] != handicap) prefs[23] = handicap;
        } else if (joyNewBut(front->activePlayer) & 0x840) {
            soundStart(140, 0);
chooseTeam:
            if (gv_teamplay.value) {
                team = onlyoneselectableteam();
                if (!team) {
                    state[front->activePlayer] = 4;
                    page->cur = 1;
                    playerteams[front->activePlayer] = prefs[20];
                    m = &chrselect_team_menu;
                    joyClearAll(front->activePlayer);
                    break;
                }
                playerteams[front->activePlayer] = team - 1;
            }
            state[front->activePlayer] = 5;
            joyClearAll(front->activePlayer);
            goto waiting;
        } else if (joyNewBut(front->activePlayer) & 16) {
backToCharacter:
            state[front->activePlayer] = 2;
            page->cur = 1;
            fxSelectCharFlashInit(front->activePlayer);
            actingsoundStop(front->activePlayer);
            return;
        }
        break;
    case 4:
        while (!selectableTeam(playerteams[front->activePlayer] + 1)) {
            if (++playerteams[front->activePlayer] >= 4) playerteams[front->activePlayer] = 0;
        }
        if (page->cur == 1) {
            if (front->flags & 16) {
                soundStart(140, 0);
                do {
                    if (--playerteams[front->activePlayer] < 0) playerteams[front->activePlayer] = 3;
                } while (!selectableTeam(playerteams[front->activePlayer] + 1));
            } else if (front->flags & 32) {
                soundStart(140, 0);
                do {
                    if (++playerteams[front->activePlayer] >= 4) playerteams[front->activePlayer] = 0;
                } while (!selectableTeam(playerteams[front->activePlayer] + 1));
            }
        }
        if (joyNewBut(front->activePlayer) & 0x840) {
            soundStart(140, 0);
            prefs[20] = playerteams[front->activePlayer];
            state[front->activePlayer] = 5;
            joyClearAll(front->activePlayer);
            goto waiting;
        }
        if (joyNewBut(front->activePlayer) & 16) {
backToHandicap:
            if (!gv_handicaps.value) goto backToCharacter;
            soundStart(142, 0);
            state[front->activePlayer] = 3;
            m = &chrselect_handicap_menu;
            joyClearAll(front->activePlayer);
        } else m = &chrselect_team_menu;
        break;
    case 5:
waiting:
        page->cur = 0;
        if (joyNewBut(front->activePlayer) & 16) {
            if (!gv_teamplay.value) goto backToHandicap;
            if (onlyoneselectableteam()) goto backToCharacter;
            soundStart(142, 0);
            state[front->activePlayer] = 4;
            page->cur = 1;
            joyClearButs(front->activePlayer, 16);
            return;
        }
        m = &chrselect_ready_waiting;
        if (!front->activePlayer) {
            for (i = 0; i < frontmpg_numplayers; i++) {
                if (state[i] != 5) break;
            }
            if (i == frontmpg_numplayers) {
                if (joyNewBut(0) & 0x840) {
                    soundStart(143, 0);
                    animStopImmediately();
                    frontmpgStartGame();
                    setStates(6);
                }
                m = &chrselect_ready_go;
            }
        }
        break;
    case 6:
        break;
    }
    if (m) {
        switch (frontmpg_numplayers) {
        case 1: m->y = 170; break;
        case 2: m->y = 300; break;
        default: m->y = 150; break;
        }
        menutick(page, m);
        page->numboxes = stdMenumake(page->boxes, m);
    }
}

/**
 * Draws the split screen character select page.
 *
 * @behavior Draws the shared background and every player pane.
 * @param page Character select page.
 */
void characterselectPageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    splitpageDraw(page, &chrplayer_page);
}
/**
 * Draws the team line up over the finished panes.
 *
 * @behavior Restores the full screen window and clip and calls `drawLittleGuys`.
 */
void characterselectPageDrawAfter(void) {
#ifdef VERSION_EU
    windowSet(0, 0, 639, 255);
#else
    windowSet(0, 0, 639, 223);
#endif
    dlSetClip(window.x0, window.y0, window.x1, window.y1);
    windowGfx();
    drawLittleGuys();
}
u32 cheatsChrSelect(void);
void fxSelectCharReset(void);
void fxSelectCharInit(int player, int chr);
void fxCreateStage(int player);
/**
 * Runs character select for all players of an arcade or challenge style match.
 *
 * @behavior On first entry it builds the panes and preview models, replacing unplayable profile
 *     characters. Each frame it allows the matching cheats and ticks the panes.
 * @param page Character select page.
 */
void characterselectPageTick(PageInfo *page)
{
    int i;
    pageSet(0, &characterselect_page);
    allowedcheats = cheatsArcade() & cheatsChrSelect();
    frontfxTick(2);
    if (state[front->activePlayer] == 1) {
        fxSelectCharReset();
        splitpageInit(&chrplayer_page);
        setStates(2);
        for (i = 0; i < frontmpg_numplayers; i++) {
            int *prefs = signonarray[signonGet(i)].prefs;
            while (!chrPlayable(prefs[21])) {
                if (++prefs[21] >= 80) {
                    prefs[21] = 0;
                }
            }
            fxCreateStage(i);
            fxSelectCharInit(i, prefs[21]);
        }
    }
    splitpageTick(page, &chrplayer_page);
}
FrontStage *propNew(int type, float x, float y, float z, float angle);

/**
 * Places the pedestal that a player's preview character stands on.
 *
 * @behavior Creates prop 497 once per player and positions it in front of the camera.
 * @param player Player index, 0 to 3.
 */
void fxCreateStage(int player) {
    FrontStage *p = stage[player];
    FrontStageCamera *camera;
    if (!p) {
        stage[player] = propNew(497, 0.0f, 0.0f, 0.0f, 180.0f);
        p = stage[player];
    }
    camera = currentplayer;
    p->poolIndex = player;
    p->pos[0] = camera->eye.x + camera->look.x * 2.3f;
    p->flags10 |= 0x01000000;
    p->pos[1] = camera->eye.y + camera->look.y * 2.3f - 1.0f;
    p->pos[2] = camera->eye.z + camera->look.z * 2.3f;
}

/**
 * Returns the preview presentation of all players to rest.
 *
 * @behavior Resets slides, chosen characters, camera flashes, lights and acting sound handles.
 */
void fxSelectCharReset(void) {
    int i;
    for (i = 0; i < 4; i++) {
        fxStageScalar[i] = 0.0f;
        fxStageOffset[i] = 0.0f;
        fxStageDirection[i] = 0;
        fxCurChr[i] = -1;
        fxNewChr[i] = -1;
        fxSelect[i] = 0;
        fxCameraFlash[i] = 0;
        fxCameraFlashScalar[i] = 0.0f;
#ifdef VERSION_US_1_1
        fxStageSpeed[i] = 0.05f;
#else
        fxStageSpeed[i] = 3.0f;
#endif
        theta[i][0] = 270.0f;
        theta[i][1] = 270.0f;
        theta[i][2] = 270.0f;
        phi[i][0] = 180.0f;
        phi[i][1] = 180.0f;
        phi[i][2] = 180.0f;
        lighty[i][0] = 1.5f;
        lighty[i][1] = 1.5f;
        lighty[i][2] = 1.5f;
        actingsound[i] = -1;
    }
    frontambient = 0;
}
/**
 * Chooses the previous character for the current player.
 *
 * @behavior Writes the profile character: the other story character, or the previous playable one
 *     in `characterorder` with wrapping.
 * @param story Non zero to toggle between the two characters of the story level.
 */
void fxSelectCharLeft(int story) {
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    if (story) {
        StoryEntry *level = &storydata[mpg.story_lvl];
        prefs[21] = prefs[21] != (u16)level->chrA ? (u16)level->chrA : (u16)level->chrB;
    } else {
        int i = 0;
        while ((unsigned int)i < sizeof(characterorder) && characterorder[i] != prefs[21]) {
            i++;
        }
        do {
            if (--i < 0) {
                i = sizeof(characterorder) - 1;
            }
        } while (!chrPlayable(characterorder[i]));
        if (prefs[21] != characterorder[i]) {
            prefs[21] = characterorder[i];
        }
    }
}

/**
 * Chooses the next character for the current player.
 *
 * @behavior Writes the profile character: the other story character, or the next playable one in
 *     `characterorder` with wrapping.
 * @param story Non zero to toggle between the two characters of the story level.
 */
void fxSelectCharRight(int story) {
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    if (story) {
        StoryEntry *level = &storydata[mpg.story_lvl];
        prefs[21] = prefs[21] != (u16)level->chrA ? (u16)level->chrA : (u16)level->chrB;
    } else {
        int i = 0;
        while ((unsigned int)i < sizeof(characterorder) && characterorder[i] != prefs[21]) {
            i++;
        }
        do {
            if ((unsigned int)++i >= sizeof(characterorder)) {
                i = 0;
            }
        } while (!chrPlayable(characterorder[i]));
        if (prefs[21] != characterorder[i]) {
            prefs[21] = characterorder[i];
        }
    }
}
/**
 * Silences the voice of a preview character's performance.
 *
 * @behavior Stops the delayed sound of the player, if any, and clears the handle.
 * @param idx Player index, 0 to 3.
 */
void actingsoundStop(int idx) {
    if (actingsound[idx] >= 0) {
        soundDelayStop(actingsound[idx]);
        actingsound[idx] = -1;
    }
}

/**
 * Asks the preview to change to another character.
 *
 * @behavior Creates the first model at once. Later ones slide in from the side given by the Left
 *     flag of `front`. It stops the acting sound.
 * @param player Player index, 0 to 3.
 * @param chr Character id wanted.
 * @invariant `front` SHOULD be the front end of `player`.
 */
void fxSelectCharInit(int player, int chr) {
    if (fxCurChr[player] != -1) {
        if (front->flags & 0x10) {
            fxStageDirection[player] = -1;
        } else {
            fxStageDirection[player] = 1;
        }
    } else {
        fxCurChr[player] = chr;
        selectChar(player, chr);
    }
    fxNewChr[player] = chr;
    fxStageSkip[player] = 0;
    fxStageAlt[player] = 1.0f;
    actingsoundStop(player);
}


#ifdef VERSION_US_1_1
#define STAGE_FAST 0.075f
#define STAGE_NORMAL 0.05f
#define STAGE_STEP(p) fxStageSpeed[p]
#define FLASH_STEP (updateframesf * 0.08f)
#else
#ifdef VERSION_EU
#define STAGE_FRAME (1.0f / 50.0f)
#else
#define STAGE_FRAME (1.0f / 60.0f)
#endif
#define STAGE_FAST 4.5f
#define STAGE_NORMAL 3.0f
#define STAGE_STEP(p) (fxStageSpeed[p] * updateframesf * STAGE_FRAME)
#define FLASH_STEP (updateframesf * 4.8f * STAGE_FRAME)
#endif

/* The EE uses 32-bit address addition for the two fxNewChr loads. */
__asm__(".macro la reg, symbol\n"
        "lui \\reg, %hi(\\symbol)\n"
        "addiu \\reg, \\reg, %lo(\\symbol)\n"
        ".endm");
/**
 * Animates the sliding change of preview characters and the camera flash.
 *
 * @behavior Moves the current player's slide, swaps the model off screen and, while a direction
 *     stays held, keeps stepping faster through characters. It also advances the flash and tilts
 *     the preview light.
 * @param story Non zero for the two character story choice.
 */
void fxSelectCharTick(int story) {
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    if (fxStageDirection[front->activePlayer] == -1) {
        if (fxStageSkip[front->activePlayer]) fxStageSpeed[front->activePlayer] = STAGE_FAST;
        else fxStageSpeed[front->activePlayer] = STAGE_NORMAL;
        fxStageScalar[front->activePlayer] -= STAGE_STEP(front->activePlayer);
        if (fxNewChr[front->activePlayer] != fxCurChr[front->activePlayer]) {
            if (fxStageScalar[front->activePlayer] <= -1.0f) {
                selectChar(front->activePlayer, fxNewChr[front->activePlayer]);
                fxCurChr[front->activePlayer] = fxNewChr[front->activePlayer];
                fxStageScalar[front->activePlayer] = 1.0f;
                if (front->flags & 0x100) fxStageSkip[front->activePlayer] = 1;
                else fxStageSkip[front->activePlayer] = 0;
            }
        } else {
            if (fxStageSkip[front->activePlayer] && !(front->flags & 0x100)) {
                fxStageSkip[front->activePlayer] = 0;
                fxStageAlt[front->activePlayer] = 1.0f / fxStageScalar[front->activePlayer];
            }
            if (fxStageScalar[front->activePlayer] <= 0.0f) {
                if (fxStageSkip[front->activePlayer] == 1) {
                    fxSelectCharLeft(story);
                    fxNewChr[front->activePlayer] = prefs[21];
                } else {
                    fxNewChr[front->activePlayer] = -1;
                    fxStageDirection[front->activePlayer] = 0;
                    fxStageScalar[front->activePlayer] = 0.0f;
                }
            }
        }
    } else if (fxStageDirection[front->activePlayer] == 1) {
        if (fxStageSkip[front->activePlayer]) fxStageSpeed[front->activePlayer] = STAGE_FAST;
        else fxStageSpeed[front->activePlayer] = STAGE_NORMAL;
        fxStageScalar[front->activePlayer] += STAGE_STEP(front->activePlayer);
        if (fxNewChr[front->activePlayer] != fxCurChr[front->activePlayer]) {
            if (fxStageScalar[front->activePlayer] >= 1.0f) {
                selectChar(front->activePlayer, fxNewChr[front->activePlayer]);
                fxCurChr[front->activePlayer] = fxNewChr[front->activePlayer];
                fxStageScalar[front->activePlayer] = -1.0f;
                if (front->flags & 0x200) fxStageSkip[front->activePlayer] = 1;
                else fxStageSkip[front->activePlayer] = 0;
            }
        } else {
            if (fxStageSkip[front->activePlayer] && !(front->flags & 0x200)) {
                fxStageSkip[front->activePlayer] = 0;
                fxStageAlt[front->activePlayer] = 1.0f / fabs(fxStageScalar[front->activePlayer]);
            }
            if (fxStageScalar[front->activePlayer] >= 0.0f) {
                if (fxStageSkip[front->activePlayer]) {
                    fxSelectCharRight(story);
                    fxNewChr[front->activePlayer] = prefs[21];
                } else {
                    fxNewChr[front->activePlayer] = -1;
                    fxStageDirection[front->activePlayer] = 0;
                    fxStageScalar[front->activePlayer] = 0.0f;
                }
            }
        }
    }
    if (fxStageSkip[front->activePlayer]) {
        fxStageOffset[front->activePlayer] = fxStageScalar[front->activePlayer] * -2.7f;
    } else {
        fxStageOffset[front->activePlayer] = fxStageScalar[front->activePlayer] * fabs(fxStageScalar[front->activePlayer])
            * -2.7f * fxStageAlt[front->activePlayer];
    }
    if (fxCameraFlash[front->activePlayer]) {
        fxCameraFlashScalar[front->activePlayer] += FLASH_STEP;
        if (fxCameraFlashScalar[front->activePlayer] >= 1.0f) {
            fxCameraFlash[front->activePlayer] = 0;
            fxCameraFlashScalar[front->activePlayer] = 0;
        }
    }
    if (frontmpg_numplayers >= 2)
        phi[front->activePlayer][0] = 180.0f - fxStageScalar[front->activePlayer] * 180.0f;
    else
        phi[front->activePlayer][0] = 180.0f - fxStageScalar[front->activePlayer] * 60.0f;
}
__asm__(".purgem la");
#undef STAGE_FAST
#undef STAGE_NORMAL
#undef STAGE_STEP
#undef STAGE_FRAME
#undef FLASH_STEP

void dlFillRectangle(int x0, int y0, int x1, int y1, u32 col);
#ifdef VERSION_US_1_1
#define FXSEL_BLEND_ADD 2
#define FXSEL_BLEND_NORMAL 1
#else
#define FXSEL_BLEND_ADD 1
#define FXSEL_BLEND_NORMAL 0
#endif
/**
 * Draws the current player's preview with its camera flash.
 *
 * @behavior Calls `drawChar` and, while flashing outside level teardown, adds a white burst and
 *     closing black shutter bars.
 */
void fxSelectCharGfx(void) {
    int n;
    drawChar(chrprops[front->activePlayer]);
    n = front->activePlayer;
    if (fxCameraFlash[n] && gamestate != 5 && gamestate != 6) {
        float f = fxCameraFlashScalar[n] + fxCameraFlashScalar[n];
        float h, d, e;
        int alpha;
        if (f > 1.0f) {
            f = 2.0f - f;
        }
        h = (float)window.h;
        d = h * 0.5f * f;
        alpha = (int)(f * 127.0f);
        e = h - d;
        dlSetBlend(FXSEL_BLEND_ADD);
        dlFillRectangle(window.x0, window.y0, window.x1, window.y1, alpha | 0x7f7f7f00);
        dlSetBlend(FXSEL_BLEND_NORMAL);
        dlFillRectangle(window.x0, window.y0, window.x1, (int)((float)window.y0 + d), 0x7f000000);
        dlFillRectangle(window.x0, (int)((float)window.y0 + e), window.x1, window.y1, 0x7f000000);
        dlSetBlend(FXSEL_BLEND_ADD);
    }
}
/**
 * Fires the camera flash that marks a character being confirmed or released.
 *
 * @behavior Arms the flash of the player and plays sound 146.
 * @param idx Player index, 0 to 3.
 */
void fxSelectCharFlashInit(int idx) {
    fxCameraFlash[idx] = 1;
    fxCameraFlashScalar[idx] = 0;
    soundStart(146, 0);
}

/**
 * Sets the default match options of every game mode.
 *
 * @behavior Fills the 8 entries of `gmoptions` and resets the handicap, spawn gun and bag shooting
 *     settings.
 */
void gameoptionsMake(void) {
    int i;
    gv_handicaps.value = 0;
    gv_spawngun.value = 1;
    gv_bagshoot.value = 0;
    for (i = 0; i < 8; i++) {
        GmOptions *o = &gmoptions[i];
        memset(o, 0, sizeof(*o));
        o->opts[0] = 1;
        o->opts[1] = 1;
        o->opts[2] = 1;
        o->opts[7] = 0;
        o->opts[6] = 0;
        switch (i) {
        case 1:
            o->opts[0] = 0;
            o->opts[3] = 5;
            break;
        case 3:
            o->opts[0] = 0;
            o->opts[4] = 20;
            o->opts[3] = 0;
            break;
        case 4:
        case 6:
            o->opts[5] = 0;
            o->opts[3] = 0;
            break;
        case 2:
        case 5:
            o->opts[3] = 0;
            o->opts[5] = 10;
            break;
        }
    }
}
#ifdef VERSION_US_1_1
char s_weapon_set[16] __attribute__((section(".rodata"))) = "Weapon Set";
char s_handicaps[16] __attribute__((section(".rodata"))) = "Handicaps";
char s_display_radar[16] __attribute__((section(".rodata"))) = "Display Radar";
char s_always_start_with_gun[24] __attribute__((section(".rodata"))) = "Always start with gun";
char s_friendly_fire_damage[24] __attribute__((section(".rodata"))) = "Friendly fire damage";
char s_use_team_starts[16] __attribute__((section(".rodata"))) = "Use team starts";
char s_teamplay[16] __attribute__((section(".rodata"))) = "Teamplay";
char s_bag_carrier_can_shoot[24] __attribute__((section(".rodata"))) = "Bag carrier can shoot";
char s_time_limit[16] __attribute__((section(".rodata"))) = "Time limit";
char s_score_limit[16] __attribute__((section(".rodata"))) = "Score limit";
char s_one_shot_kill[16] __attribute__((section(".rodata"))) = "One shot kill";
char s_score_method[16] __attribute__((section(".rodata"))) = "Score method";
char s_select[16] __attribute__((section(".rodata"))) = "^2 Select";
#endif
/**
 * Brings the remembered options of a mode into the menu settings.
 *
 * @behavior Applies the 8 stored values through `gvSetValue`, which runs their change handlers.
 * @param idx Game mode number, 0 to 7.
 */
void getGameModeOptions(int idx) {
    GmOptions *o = &gmoptions[idx];
    gvSetValue((FrontMpgGvVal *)&gv_teamplay, o->opts[0]);
    gvSetValue((FrontMpgGvVal *)&gv_friendfire, o->opts[1]);
    gvSetValue((FrontMpgGvVal *)&gv_dispradar, o->opts[2]);
    gvSetValue((FrontMpgGvVal *)&gv_timelimit, o->opts[3]);
    gvSetValue((FrontMpgGvVal *)&gv_killlimit, o->opts[4]);
    gvSetValue((FrontMpgGvVal *)&gv_scorelimit, o->opts[5]);
    gvSetValue((FrontMpgGvVal *)&gv_scoremethod, o->opts[6]);
    gvSetValue((FrontMpgGvVal *)&gv_oneshotkill, o->opts[7]);
}
/**
 * Remembers the current option settings for a mode.
 *
 * @behavior Copies the 8 menu values into `gmoptions`.
 * @param idx Game mode number, 0 to 7.
 */
void storeGameModeOptions(int idx) {
    GmOptions *o = &gmoptions[idx];
    o->opts[0] = gv_teamplay.value;
    o->opts[1] = gv_friendfire.value;
    o->opts[2] = gv_dispradar.value;
    o->opts[3] = gv_timelimit.value;
    o->opts[4] = gv_killlimit.value;
    o->opts[5] = gv_scorelimit.value;
    o->opts[6] = gv_scoremethod.value;
    o->opts[7] = gv_oneshotkill.value;
}
/**
 * Draws the match options page.
 *
 * @behavior Draws the shared background and the bot summary.
 * @param page Options page.
 */
void arcadeoptionsPageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
#ifdef VERSION_EU
    drawBotSet(364, 240);
#else
    drawBotSet(364, 206);
#endif
}
#ifdef VERSION_US_1_1
#else
#define optionsTitle languages[cur_language][124]
#define optionsEdit languages[cur_language][231]
#define optionsMinutes languages[cur_language][229]
#define optionsPoints languages[cur_language][230]
#endif

/**
 * Lets the player tune the chosen mode, its weapons and bots, and start.
 *
 * @behavior Builds the option rows of the mode, stores them, and cycles weapon and bot sets with
 *     Left and Right. Cross opens those pages or, like Start, goes to character select when
 *     `checkOkToGo` passes.
 * @param page Options page.
 */
void arcadeoptionsPageTick(PageInfo *page) {
    FrontMpgMenuItem *items, *slots;
    int count;
    char *hint;
    int i, j;
    pageSet(optionsTitle, &arcadeoptions_page);
    frontfxTick(0);
    botsetInit(gv_chrset.value);
    checkAllowedTeams();
    slots = i0410 + 1;
    items = 0;
    count = 0;
    hint = 0;
    for (i = 0; i < 10; i++) slots[i] = null_menuitem;
    switch (mpg.selectedMode) {
    case 1: items = bagtag_menuitems; count = 8; break;
    case 2: items = ctf_menuitems; count = 6; break;
    case 3: items = deathmatch_menuitems; count = 10; break;
    case 4: items = escort_menuitems; count = 4; break;
    case 5: items = knockout_menuitems; count = 6; break;
    case 6: items = laststand_menuitems; count = 3; break;
    }
    for (i = 0; i < count; i++) {
        slots[i] = items[i];
        slots[i].id = i + 2;
        slots[i].dir[0] = i > 0 ? i + 1 : 14;
        slots[i].dir[1] = i < count - 1 ? i + 3 : 12;
    }
    i0410[11].dir[0] = count + 1;
#ifdef VERSION_US_1_1
    i0410[0].text = (void *)gamemodedata[mpg.selectedMode].name;
#else
    i0410[0].text = languages[cur_language][(short)gamemodedata[mpg.selectedMode].name];
#endif
    for (i = 1; i <= 10; i++) {
        if (i0410[i].data == &gv_teamplay) {
            for (j = 1; j <= 10; j++) {
                if (i0410[j].data == &gv_useteamstarts || i0410[j].data == &gv_friendfire) {
                    if (gv_teamplay.value) i0410[j].itemflags &= ~0x4040;
                    else i0410[j].itemflags |= 0x4040;
                }
            }
            break;
        }
    }
#ifndef VERSION_US_1_1
    if (cur_language) {
        i0410[11].itemflags &= ~0x100;
        i0410[12].itemflags &= ~0x100;
    }
#endif
#ifdef VERSION_EU
    i0410[11].flags = 133;
    i0410[12].flags = 149;
    i0410[13].flags = 174;
    if (count == 10) {
        i0410[11].flags = 141;
        i0410[12].flags = 157;
        i0410[13].flags = 178;
    }
#else
    i0410[11].flags = 111;
    i0410[12].flags = 125;
    i0410[13].flags = 146;
    if (count == 10) {
        i0410[11].flags = 118;
        i0410[12].flags = 132;
        i0410[13].flags = 150;
    }
#endif
    if (mpg.selectedMode == 6) {
        if (page->cur == 12 || page->cur == 13) page->cur = 14;
        i0410[12].itemflags |= 0x4200;
        i0410[11].itemflags |= 0x4200;
    } else {
        i0410[12].itemflags &= ~0x4200;
        i0410[11].itemflags &= ~0x4200;
    }
    switch (page->cur) {
    case 12: case 13: hint = optionsEdit; break;
    case 14:
#ifdef VERSION_US_1_1
        hint = s_select;
#else
        hint = languages[cur_language][128];
#endif
        break;
    }
    i0410[15].text = hint;
    storeGameModeOptions(mpg.selectedMode);
    if (joyNewBut(front->activePlayer) & 0x40) {
        switch (page->cur) {
        case 14:
start:
            if (checkOkToGo()) {
                checkNoGuns();
                setStates(1);
                frontPageSet(0, &characterselect_page);
                pageIn(page);
            } else soundStart(142, 0);
            break;
        case 12: frontPageSet(0, &weapons_page); pageIn(page); break;
        case 13: frontPageSet(0, &chrsets_page); pageIn(page); break;
        }
    } else if (joyNewBut(front->activePlayer) & 0x800) goto start;
    if (page->cur == 12) {
        if (front->flags & 16) weaponSetDec();
        else if (front->flags & 32) weaponSetInc();
        front->flags &= ~48;
    } else if (page->cur == 13) {
        if (front->flags & 16) chrsetDec();
        else if (front->flags & 32) chrsetInc();
        front->flags &= ~48;
    }
    menutick(page, &arcadeoptions_menu);
    page->numboxes = stdMenumake(page->boxes, &arcadeoptions_menu);
    gv_timelimit.units = gv_timelimit.value > 0 ? optionsMinutes : 0;
    gv_scorelimit.units = gv_scorelimit.value > 0 ? optionsPoints : 0;
    gv_killlimit.units = gv_killlimit.value > 0 ? optionsPoints : 0;
}

#ifdef VERSION_US_1_1
char arcadeCheats[16] __attribute__((section(".rodata"))) = "ARCADE > Cheats";
char storyCheats[16] __attribute__((section(".rodata"))) = "STORY > Cheats";
char s_no_timesplitters_maps[24] __attribute__((section(".rodata"))) = "No TimeSplitters Maps.";
char s_3_exit_4_change_memory_card[40] __attribute__((section(".rodata"))) = "^3 Exit   ^4 Change MEMORY CARD (PS2)";
char mapLoadTitle[24] __attribute__((section(".rodata"))) = "Load MapMaker Map";
char mapPath[48] __attribute__((section(".rodata"))) = "/BASLUS-20090-TS1-MAP/BASLUS-20090-TS1-MAP";
char sampleMaps[16] __attribute__((section(".rodata"))) = "SAMPLE MAPS";
char badDirectory[32] __attribute__((section(".rodata"))) = "Directory is corrupt.\n`^2 OK";
char noCard[40] __attribute__((section(".rodata"))) = "There is no MEMORY CARD (PS2)\n`^2 OK";
char mapSlotFmt[16] __attribute__((section(".rodata"))) = "Maps on %s";
char badMapVersion[48] __attribute__((section(".rodata"))) = "DEV.MSG : Map file version outdated\n`^2 OK";
char badMapData[40] __attribute__((section(".rodata"))) = "Data is corrupt. Load failed.\n`^2 OK";
char mapLoadFailed[24] __attribute__((section(".rodata"))) = "Load failed.\n`^2 OK";
char s_blank_2[8] __attribute__((section(".rodata"))) = "";
#else
#ifdef VERSION_EU
char mapPath[48] __attribute__((section(".rodata"))) = "/BESLES-50078-TS1-MAP/BESLES-50078-TS1-MAP";
#else
char mapPath[48] __attribute__((section(".rodata"))) = "/BASLUS-20090-TS1-MAP/BASLUS-20090-TS1-MAP";
#endif
char badMapVersion[56] __attribute__((section(".rodata"))) = "DEV.MSG : Map file version outdated\n`^2 OK";
#endif
/**
 * Keeps the set of switched on cheats consistent.
 *
 * @behavior Sets or clears the cheat bit in `selectedcheats`. Bits 0 and 1, 6 and 7, and 8 to 12
 *     form groups where choosing one clears the others.
 * @param val Value field of the changed entry in `gv_cheats`.
 */
void cheatOnChange(int *val) {
    int idx = (GameVarUnits *)val - gv_cheats;
    int bit = 1 << idx;
    if (bit & 0x3) {
        selectedcheats &= ~0x3;
    } else if (bit & 0xc0) {
        selectedcheats &= ~0xc0;
    } else if (bit & 0x1f00) {
        selectedcheats &= ~0x1f00;
    }
    if (*val) {
        selectedcheats |= bit;
    } else {
        selectedcheats &= ~bit;
    }
}

/**
 * Draws the cheats list page.
 *
 * @behavior Draws the shared background and, when the list is longer than its rows, pulsing scroll
 *     arrows.
 * @param page Cheats page.
 */
void cheatsPageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (cheats_list.rows < cheats_list.count) {
        int x;
        register u32 col __asm__("$18");
        register u32 alpha __asm__("$2") = flashalpha;
        int left = cheats_list.x;
        register u32 value __asm__("$4") = alpha;
        u32 red = value << 16;
        /* Keep the EE colour packing and coordinate calculations in order. */
        __asm__("" : "+r"(alpha), "+r"(value), "+r"(left), "+r"(red) : : "memory");
        alpha = (alpha >> 1) << 24;
        __asm__("" : "+r"(left), "+r"(alpha));
        x = left - 32;
        __asm__("" : "+r"(value), "+r"(alpha), "+r"(red) : : "memory");
        alpha |= 0x80;
        value = (value << 8) | red;
        col = alpha | value;
        if (cheats_list.scroll[0]) {
            guiDrawImage(6, col, x, cheats_list.y + 2);
        }
        {
            register int rows __asm__("$6") = cheats_list.rows;
            if (cheats_list.scroll[0] < cheats_list.count - rows) {
                register int row __asm__("$3") = cheats_list.y + (rows - 1) * 11;
                register int y __asm__("$2") = row + 2;
                guiDrawImage(5, col, x, y);
            }
        }
    }
}

/**
 * Lets the player switch unlocked cheats on and off.
 *
 * @behavior Builds one toggle for each cheat that is unlocked and allowed in arcade or story,
 *     chosen by flag 0x40, and runs the menu.
 * @param page Cheats page.
 */
void cheatsPageTick(PageInfo *page) {
    int i, j, count;
    FrontMpgMenuItem *item;
    u32 allowed = mpg.stateFlags & 0x40 ? cheatsArcade() : cheatsStory();
#ifdef VERSION_US_1_1
    char *title = mpg.stateFlags & 0x40 ? arcadeCheats : storyCheats;
#else
    char *title = mpg.stateFlags & 0x40 ? languages[cur_language][233] : languages[cur_language][234];
#endif
    mtree[mtreepos - 1].title = 0;
    pageSet(title, &cheats_page);
    frontfxTick(0);
    memset(cheats_mi, 0, sizeof(cheats_mi));
    item = cheats_mi;
    for (j = i = 0; i < 15; i++) {
        if (allowed & (unlockedcheats & (1 << i))) {
            item->id = 1000 + j++;
            item++;
        }
    }
    count = j;
    item = cheats_mi;
    for (j = i = 0; i < 15; i++) {
        if (allowed & (unlockedcheats & (1 << i))) {
            gv_cheats[i] = gv_cheat;
            gv_cheats[i].value = (selectedcheats & unlockedcheats) & (1 << i) ? 1 : 0;
#ifdef VERSION_US_1_1
            item->text = cheatdefs[i].name;
#else
            item->text = languages[cur_language][(s16)cheatdefs[i].name];
#endif
            item->state = 0;
            item->flags = 0;
            item->itemflags = 4;
            item->data = &gv_cheats[i];
            item->dir[0] = j > 0 ? cheats_mi[j - 1].id : cheats_mi[count - 1].id;
            item->dir[1] = j < count - 1 ? cheats_mi[j + 1].id : cheats_mi[0].id;
            j++;
            item++;
        }
    }
    cheats_list.count = count;
    cheats_list.rows = count > 15 ? 15 : count;
    menutick(page, &cheats_menu);
    page->numboxes = stdMenumake(page->boxes, &cheats_menu);
}
void frontGetPageSize(PageInfo *page, int *rect);
int mcseqPollCount(void);
char *rtcFormatTime(u32 time);

/**
 * Draws the custom map file browser.
 *
 * @behavior Draws its frame, dimmed unless on top, and with a list the focus bar, scroll arrows
 *     and the date and time of each card file.
 * @param page Map load page.
 */
void arcadeMmloadPageDraw(PageInfo *page) {
#ifdef VERSION_EU
    /**
     * Frame size of the custom map browser on PAL builds.
     *
     * @behavior `HEIGHT` is the distance in pixels from the top of `mapfile_menu` to the bottom of
     *     the browser frame. The scroll down arrow sits 33 pixels above that edge.
     */
    enum { HEIGHT = 180 };
#else
    /**
     * Frame size of the custom map browser on NTSC builds.
     *
     * @behavior `HEIGHT` is the distance in pixels from the top of `mapfile_menu` to the bottom of
     *     the browser frame. The scroll down arrow sits 33 pixels above that edge.
     */
    enum { HEIGHT = 160 };
#endif
    int rect[4], i;
    u32 colour;
    Box *box;
    frontGetPageSize(page, rect);
    rect[0] = (s16)mapfile_menu.x - 20;
    rect[2] = (s16)mapfile_menu.x + 510;
    rect[1] = (s16)mapfile_menu.y - 5;
    rect[3] = (s16)mapfile_menu.y + HEIGHT;
    zoomboxDraw(rect[0], rect[1], rect[2], rect[3], 10368,
        page - front->pages == front->numpages - 1 ? 0x7f7f7f7f : 0x3f3f3f7f);
    if (mfstate != 3 && mfstate != 4) return;
    if (!(mpg.stateFlags & 16) && mcseqPollCount() <= 0) return;
    colour = ((u32)(flashalpha >> 1) << 24) | (flashalpha << 16) | (flashalpha << 8) | 0x80;
    if (page - front->pages == front->numpages - 1) {
        box = frontGetBox(page, page->cur);
        if (box) {
            int y = window.y0 + box->y;
            dlFillRectangle(rect[0] + 20, y + 1, rect[2], y + box->h - 1, flashalpha | 0x8000);
        }
        menuitemHighlight(page);
    }
    if (firstmap > 0) guiDrawImage(6, colour, window.xc, (s16)mapfile_menu.y + 16);
    if (mapdir1->count - (firstmap + numdispfiles) > 0)
        guiDrawImage(5, colour, window.xc, (s16)mapfile_menu.y + HEIGHT - 33);
    if (numdispfiles > 0 && !(mpg.stateFlags & 16)) {
        box = frontGetBox(page, 1);
        if (box) {
            for (i = 0; i < numdispfiles; i++, box++) {
                char *time = rtcFormatTime(mapdir1->files[firstmap + i].timestamp);
                int y, width;
                time[8] = 0;
                y = box->y;
                fontflags |= 2;
                width = textWidth(time + 9) + 10;
                textOutline(rect[2] - width, y, time + 9, menuitem_fgcol, menuitem_bgcol);
                width = textWidth(time) + 110;
                textOutline(rect[2] - width, y, time, menuitem_fgcol, menuitem_bgcol);
                fontflags &= ~2;
            }
        }
    }
}
void mmfileDirReset(void);
void mmfileDirBuiltinMaps(void);
int mmfileDirSize(void);
int mmfileOffset(int block);
int mmfileLoadBuiltinMap(int n);
int crcCheck(void *data, int size, u32 crc);
void mcseqPollLoop(void);
char *mcseqSlotGetShortName(void);
#ifdef VERSION_US_1_1
#define MAP_TEXT(id, text) text
#else
#define MAP_TEXT(id, text) languages[cur_language][id]
#endif

/**
 * Lets the player load a custom map from a memory card or pick a built in one.
 *
 * @behavior Steps `mfstate`: read the card directory, list up to 10 maps, then load the chosen map
 *     into `mmtempbuffer` and check its CRC, magic and version. Square reloads and Triangle
 *     closes. Success sets flag 0x80, and failures show a message.
 * @param page Map load page.
 */
void arcadeMmloadPageTick(PageInfo *page) {
    FrontMpgMenuItem *item;
    int i, y, len, state, offset;
    switch (mfstate) {
    case 0:
        if (mapdir1->state) {
            mfstate = 2;
            return;
        }
        mcseqUnvalidateCards();
        mcseqLoad(1, MAP_TEXT(486, mapLoadTitle), MAP_TEXT(472, signonLoadingText),
            mapPath, mapdir1, mmfileDirSize(), 0);
        mcseqAddOption((int)MAP_TEXT(488, sampleMaps));
        mfstate = 1;
        mpg.stateFlags &= ~16;
        curmapentry = -1;
        firstmap = 0;
        return;
    case 1:
        if (mcseqGetState() != 1) return;
        mcseqWindowClose();
        switch (mcseqGetResult()) {
        case 1:
            if (!crcCheck(&mapdir1->state, mmfileDirSize() - 4, mapdir1->crc)) {
                frontStartMessage(0, MAP_TEXT(239, badDirectory), 0x7f3c3c7f, 0);
                mmfileDirReset();
                mapdir1->state = 1;
                mfstate = 2;
                return;
            }
            mfstate = 2;
            return;
        case 9:
            mmfileDirBuiltinMaps();
            mfstate = 2;
            mpg.stateFlags |= 16;
            return;
        case 4:
            front->numpages = 1;
            frontStartMessage(0, MAP_TEXT(240, noCard), 0x6464647f, 0);
            return;
        case 8:
            front->numpages = 1;
            return;
        case 5:
            mmfileDirReset();
            mapdir1->state = 1;
            mfstate = 2;
            return;
        default:
            mmfileDirReset();
            mapdir1->state = -666;
            mfstate = 2;
            return;
        }
    case 2:
        if (!(mpg.stateFlags & 16)) mcseqPollLoop();
        if (mapdir1->count > 0)
            page->cur = curmapentry >= 0 ? curmapentry - firstmap + 1 : 1;
        else if (mapdir1->state != -666) page->cur = 1;
        else page->cur = 666;
    case 3:
        numdispfiles = mapdir1->count - firstmap;
        if (numdispfiles > 10) numdispfiles = 10;
        /* The menu header is followed by its fourteen item slots. */
        item = (FrontMpgMenuItem *)(&mapfile_menu + 1);
        mapfile_menu.count = 0;
#ifdef VERSION_US_1_1
        if (mpg.stateFlags & 16) __builtin_memcpy(titletop, sampleMaps, 12);
        else if (mcseqSlotGetLongName())
            strcpy(titletop, vafmt(mapSlotFmt, mcseqSlotGetLongName()));
#else
        if (mpg.stateFlags & 16) strcpy(titletop, languages[cur_language][488]);
        else if (mcseqSlotGetLongName())
            strcpy(titletop, vafmt(mapSlotFmt, languages[cur_language][241], mcseqSlotGetShortName()));
#endif
        if ((mpg.stateFlags & 16) || mcseqSlotGetLongName()) {
            *item++ = mi_dirtop;
            mapfile_menu.count++;
        }
        for (i = 0, y = 25; i < numdispfiles; i++, item++) {
            *item = mi_dirfile;
            item->flags = y;
            len = 0;
            strcpy(dispfiles[i], mapdir1->files[firstmap + i].name);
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
            item->id = i + 1;
            item->dir[0] = i;
            item->dir[1] = i < numdispfiles - 1 ? i + 2 : 0;
            mapfile_menu.count++;
#ifdef VERSION_EU
            y += 12;
#else
            y += 10;
#endif
        }
        /* The empty list places Back one slot after the message. */
        if (mapdir1->state == -666 || !mapdir1->count) {
            *item++ = mi_dirempty;
            mapfile_menu.count++;
            *item = mi_dirback;
            mapfile_menu.count++;
        } else {
            *item = mi_dirback;
            mapfile_menu.count++;
        }
        mfstate = 4;
    case 4:
        if (!(mpg.stateFlags & 16)) {
            state = mcseqGetState();
            switch (state) {
            case 6:
            case 7:
                goto reload;
            case 8:
                if (mapdir1->count) goto reload;
                break;
            }
            if (!mcseqPollCount()) break;
        }
        if (joyNewBut(0) & 0x80) {
reload:
            mmfileDirReset();
            mfstate = 0;
            return;
        }
        entrynum = page->cur - 1 + firstmap;
        if (page->cur == 1 && (front->flags & 4)) {
            soundStart(140, 0);
            if (--firstmap < 0) {
                firstmap = mapdir1->count < 10 ? 0 : mapdir1->count - 10;
                page->cur = mapdir1->count > 10 ? 10 : mapdir1->count;
            }
            front->flags &= ~60;
            mfstate = 3;
        } else if (page->cur == numdispfiles && (front->flags & 8)) {
            soundStart(140, 0);
            if (++firstmap > mapdir1->count - 10) {
                firstmap = 0;
                page->cur = 1;
            }
            front->flags &= ~60;
            mfstate = 3;
        } else if (joyNewBut(0) & 0x10) {
            soundStart(142, 0);
            front->numpages = 1;
            return;
        } else if ((joyNewBut(0) & 0x40) && entrynum < mapdir1->count) {
            if (mpg.stateFlags & 16) {
                if (!mmfileLoadBuiltinMap(entrynum)) {
                    front->numpages = 1;
                    frontStartMessage(0, badMapVersion, 0x7f3c3c7f, 0);
                    return;
                }
                mpg.stateFlags |= 128;
                front->numpages = 1;
                return;
            }
            offset = mmfileOffset(mapdir1->files[entrynum].block);
            __builtin_memcpy(&entryinfo, &mapdir1->files[entrynum], sizeof(MapEntry));
            mcseqLoad(1, MAP_TEXT(472, signonLoadingText), 0, mapPath, mmtempbuffer, entryinfo.length, offset);
            mfstate = 5;
            return;
        } else menutick(page, &mapfile_menu);
        break;
    case 5:
        if (mcseqGetState() != 1) break;
        mcseqWindowClose();
        if (mcseqGetResult() == 1) {
            if (!crcCheck(mmtempbuffer, entryinfo.length - 4,
                    *(u32 *)((char *)mmtempbuffer + entryinfo.length - 4))) {
                mmtempbuffer[0] = 0;
                front->numpages = 1;
                frontStartMessage(0, MAP_TEXT(242, badMapData), 0x6464647f, 0);
                return;
            }
            if (mmtempbuffer[0] != 0x1324626 || mmtempbuffer[1] != 114) {
                mmtempbuffer[0] = 0;
                front->numpages = 1;
                frontStartMessage(0, badMapVersion, 0x7f3c3c7f, 0);
                return;
            }
            front->numpages = 1;
            mpg.stateFlags |= 128;
            return;
        }
        mmtempbuffer[0] = 0;
        front->numpages = 1;
        frontStartMessage(0, MAP_TEXT(243, mapLoadFailed), 0x6464647f, 0);
        mfstate = 2;
    }
    page->numboxes = stdMenumake(page->boxes, &mapfile_menu);
}
#undef MAP_TEXT

#ifdef VERSION_US_1_1
char s_tile_set[16] __attribute__((section(".rodata"))) = "Tile Set";
char mapMakerName[16] __attribute__((section(".rodata"))) = "MapMaker";
char s_select_level[16] __attribute__((section(".rodata"))) = "Select Level";
char s_load_map[16] __attribute__((section(".rodata"))) = "Load Map...";
char s_edit_create_new_map[24] __attribute__((section(".rodata"))) = "Edit/Create New Map...";
char s_2_start[16] __attribute__((section(".rodata"))) = "^2 Start";
const WeaponSetUnlock storyDiffUnlock = {{2, -666, 2, 0}};
char s_select_challenge[24] __attribute__((section(".rodata"))) = "Select Challenge";
char s_game_type[16] __attribute__((section(".rodata"))) = "Game type";
char favouriteLabel[24] __attribute__((section(".rodata"))) = "Favorite character:";
char timeLabel[16] __attribute__((section(".rodata"))) = "Played for:";
char daysFmt[16] __attribute__((section(".rodata"))) = " %d days";
char hoursFmt[16] __attribute__((section(".rodata"))) = " %d hours";
char minutesFmt[16] __attribute__((section(".rodata"))) = " %d mins";
char secondsFmt[16] __attribute__((section(".rodata"))) = " %d secs";
char gamesLabel[16] __attribute__((section(".rodata"))) = "Total games:";
char killsLabel[16] __attribute__((section(".rodata"))) = "Total kills:";
char lossesLabel[16] __attribute__((section(".rodata"))) = "Total losses:";
char survivalLabel[32] __attribute__((section(".rodata"))) = "Most kills without dying:";
char rapidKillsLabel[32] __attribute__((section(".rodata"))) = "Most kills within 3 seconds:";
char streakLabel[24] __attribute__((section(".rodata"))) = "Longest killing spree:";
char winsLabel[16] __attribute__((section(".rodata"))) = "Success rate:";
char noData[16] __attribute__((section(".rodata"))) = "Not available";
char notApplicable[16] __attribute__((section(".rodata"))) = "Not applicable";
char splittersLabel[32] __attribute__((section(".rodata"))) = "TimeSplitters dispatched:";
char levelLabel[16] __attribute__((section(".rodata"))) = "Favorite level:";
char gunLabel[24] __attribute__((section(".rodata"))) = "Favorite weapon:";
char shotsLabel[24] __attribute__((section(".rodata"))) = "Total bullets fired:";
char accuracyLabel[16] __attribute__((section(".rodata"))) = "Accuracy:";
char headshotsLabel[16] __attribute__((section(".rodata"))) = "Head shots:";
char shotOffLabel[16] __attribute__((section(".rodata"))) = "Heads shot off:";
char punchedOffLabel[24] __attribute__((section(".rodata"))) = "Heads punched off:";
char glassLabel[24] __attribute__((section(".rodata"))) = "Glass panes broken:";
char distanceLabel[24] __attribute__((section(".rodata"))) = "Distance travelled:";
char milesFmt[16] __attribute__((section(".rodata"))) = "%.2f miles";
char speedLabel[16] __attribute__((section(".rodata"))) = "Average speed:";
char speedFmt[16] __attribute__((section(".rodata"))) = "%.1f mph";
char awardsLabel[16] __attribute__((section(".rodata"))) = "Awards earned:";
char statisticsTitle[16] __attribute__((section(".rodata"))) = "Statistics";
char statsType3[16] __attribute__((section(".rodata"))) = "Challenge";
char s_view_statistics[16] __attribute__((section(".rodata"))) = "View Statistics";
char s_challenge[16] __attribute__((section(".rodata"))) = "CHALLENGE";
char s_select_game_type[24] __attribute__((section(".rodata"))) = "Select Game Type";
char s_view_credits[16] __attribute__((section(".rodata"))) = "View Credits";
char s_new_player[16] __attribute__((section(".rodata"))) = "New Player...";
char s_load_sign_ons[24] __attribute__((section(".rodata"))) = "Load Sign Ons...";
char signonPlayerFormat[16] __attribute__((section(".rodata"))) = "Player %d";
char signonPlayerHint[24] __attribute__((section(".rodata"))) = "^4 Delete Sign On";
char s_blank_3[8] __attribute__((section(".rodata"))) = "";
/* Five bytes of the second read only section. No code of this unit reads them. */
char frontRodataTail[5] __attribute__((section(".rodata.p1"))) = "d BLK";
#else
const WeaponSetUnlock storyDiffUnlock = {{2, -666, 2, 0}};
#endif
/**
 * Saves a new tile set choice into the loaded custom map.
 *
 * @behavior Writes the value into the map information in `mmtempbuffer`. Does nothing without a
 *     loaded map.
 * @param val Tile set value field.
 */
void tilesetOnChange(u16 *val) {
    if (mmtempbuffer[0] == 0x1324626) {
        ((u16 *)mmfileGetInfo(mmtempbuffer))[4] = *val;
    }
}
char *lvGetNameFromNum(int num);

/**
 * Draws the arcade level choice with details of a custom map.
 *
 * @behavior Draws the shared background, the level name with arrows and, for a loaded custom map,
 *     its name and description. Draws only the background while the map browser is open.
 * @param page Arcade page.
 */
void arcadePageDraw(PageInfo *page) {
    int old, x, y, right;
    Box *box;
    char *name;

    pagebackgroundGfx(page);
    if (front->numpages >= 2 && (void *)front->pages[1].def == &arcade_mmload_page) return;
    old = textSelect(2);
    right = window.x1;
    box = frontGetBox(page, 2);
    x = box->x;
    y = box->y;
    if (front->numpages < 2) {
        if (mpg.playerFlags[0] & 0x10) guiDrawImage(20, 0x800080, x - 32, y + 5);
        if (mpg.playerFlags[0] & 0x20) guiDrawImage(21, 0x800080, right - 64, y + 5);
    }
    if (mpg.arcadeIdx != 18) {
        name = lvGetNameFromNum(mpg.arcadeLevel);
    } else {
#ifdef VERSION_US_1_1
        name = mapMakerName;
#else
        name = languages[cur_language][250];
#endif
    }
    textOutline(x, y, name, 0x40787880, 20608);
    if (mpg.arcadeIdx == 18 && mmtempbuffer[0] == 0x1324626) {
        char *info = mmfileGetInfo(mmtempbuffer);
        x = box->x;
#ifdef VERSION_EU
        y = window.y0 + 38;
#else
        y = window.y0 + 32;
#endif
        textSelect(2);
        textOutline(x, y, info + 12, 0x40787880, 20608);
        info += 44;
        if (info) {
            x += 32;
            y += 18;
            textSelect(1);
            textOutline(x, y, info, menuitem_fgcol, menuitem_bgcol);
        }
    }
    textSelect(old);
}
int *lvGetARCADESetup(int level);
void gameDeferedReset(void *start);
#ifdef VERSION_US_1_1
#define arcadeTitle s_select_level
#define loadMapTitle s_load_map
#define editMapTitle s_edit_create_new_map
/* A player with no favourite character shows the same "None" as a level or gun with no entry. */
#define noFavourite noLevel
#else
#define arcadeTitle languages[cur_language][121]
#define loadMapTitle languages[cur_language][408]
#define editMapTitle languages[cur_language][409]
#define arcadeOptionsTitle languages[cur_language][252]
#endif

/**
 * Lets the player choose an arcade level and game mode, or load or edit a custom map.
 *
 * @behavior Cycles unlocked levels with Left and Right and lists the modes the level supports.
 *     Cross or Start opens the mode options, the map browser or the map editor level 103. Circle
 *     opens cheats.
 * @param page Arcade page.
 */
void arcadePageTick(PageInfo *page) {
    int prev, next, i;
    int count;
    int modes[6];
    int *setup;
    FrontMpgMenuItem *item;
    s16 y;
    char *hint;
    mtree[mtreepos - 1].title = 0;
    pageSet(arcadeTitle, &arcade_page);
    frontfxTick(0);
    if (front->numpages >= 2 && (void *)front->pages[1].def == &arcade_mmload_page) return;
    mpg.playerFlags[0] &= ~48;
    next = mpg.arcadeIdx;
    do {
        if (++next >= 19) next = 0;
    } while (!levelAvail(arcadelevels[next]));
    mpg.playerFlags[0] |= 32;
    prev = mpg.arcadeIdx;
    do {
        if (--prev < 0) prev = 18;
    } while (!levelAvail(arcadelevels[prev]));
    mpg.playerFlags[0] |= 16;
    if (page->cur >= 2) {
        if (front->flags & 16) {
            if (mpg.playerFlags[0] & 16) {
                mpg.arcadeIdx = prev;
                soundStart(140, 0);
            } else soundStart(142, 0);
        } else if (front->flags & 32) {
            if (mpg.playerFlags[0] & 32) {
                mpg.arcadeIdx = next;
                soundStart(140, 0);
            } else soundStart(142, 0);
        }
    }
    mpg.arcadeLevel = arcadelevels[mpg.arcadeIdx];
    if (mpg.arcadeIdx == 18 && mmtempbuffer[0] == 0x1324626) {
        setup_tileset[0] = *(int *)mmfileGetInfo(mmtempbuffer);
        i0400[0].itemflags &= ~0x4200;
    } else i0400[0].itemflags |= 0x4200;
    if ((mpg.stateFlags & 128) && mpg.arcadeIdx == 18 && mmtempbuffer[0] == 0x1324626) {
        gv_tileset.value = ((u16 *)mmfileGetInfo(mmtempbuffer))[4];
        mpg.stateFlags &= ~128;
        page->cur = 3;
    }
    y = i0400[1].flags + 15;
    hint = 0;
    setup = lvGetARCADESetup(mpg.arcadeLevel);
    mpg.modeCount = 0;
    item = &i0400[2];
    for (i = 0; i < 6; i++) item[i].itemflags |= 0x4240;
    if (mpg.arcadeIdx != 18 || mmtempbuffer[0] == 0x1324626) {
        for (i = 0; i < 6; i++) {
            if (gmtab[i][0] == 6 && frontmpg_numplayers >= 3) continue;
            if (setup && (*setup & gmtab[i][1])) {
                item->flags = y;
                item->itemflags &= ~0x4240;
#ifdef VERSION_US_1_1
                item->text = (void *)gamemodedata[gmtab[i][0]].name;
#else
                item->text = languages[cur_language][(s16)gamemodedata[gmtab[i][0]].name];
#endif
                if (*setup & (gmtab[i][1] << 7)) item->itemflags |= 64;
                item++;
                modes[mpg.modeCount++] = i;
                y += ((fontflags & 1) ? curfont->h >> 1 : curfont->h) - 1;
            }
        }
    }
    count = mpg.modeCount;
    if (mpg.arcadeIdx == 18) {
        if (count > 0) y += 9;
        item->flags = y;
        item->itemflags &= ~0x4240;
        item->text = loadMapTitle;
        item++;
        y += ((fontflags & 1) ? curfont->h >> 1 : curfont->h) - 1;
        item->flags = y;
        item->itemflags &= ~0x4240;
        item->text = editMapTitle;
        count += 2;
    }
    if (page->cur >= count + 3) page->cur = count + 2;
    if (page->cur >= 3 && !(i0400[page->cur - 1].itemflags & 64)) {
#ifdef VERSION_US_1_1
        hint = s_select;
#else
        hint = languages[cur_language][128];
#endif
    }
    i0400[9].text = hint;
    i0400[10].text = cheatOption(cheatsArcade());
    if ((joyNewBut(0) & 32) && cheatsArcade()) {
        mpg.stateFlags |= 64;
        frontPageSet(0, &cheats_page);
        pageIn(page);
    } else if (joyNewBut(0) & 0x840) {
        if ((unsigned)(page->cur - 3) < (unsigned)mpg.modeCount) {
            if (!(menuitem(&arcade_menu1, page->cur)->itemflags & 64)) {
                mtree[mtreepos].title = arcadeOptionsTitle;
                frontPageSet(0, &arcadeoptions_page);
                pageIn(page);
                mpg.selectedMode = gmtab[modes[page->cur - 3]][0];
                getGameModeOptions(mpg.selectedMode);
            }
        } else if (page->cur == mpg.modeCount + 3) {
            mmfileDirReset();
            frontPageSet(front->numpages, &arcade_mmload_page);
            mfstate = 0;
            soundStart(140, 0);
        } else if (page->cur == mpg.modeCount + 4) {
            GameParams start;
            memset(&start, 0, sizeof(start));
            start.level = 103;
            start.localPlayers = start.players = 1;
            start.bots = 0;
            start.mode = 0;
            start.difficulty = 0;
            start.flags = 0;
            gameDeferedReset(&start);
            mpg.lastMode = 5;
            soundStart(140, 0);
        }
    }
    menutick(page, &arcade_menu1);
    page->numboxes = stdMenumake(page->boxes, &arcade_menu1);
}

/**
 * Draws one player's pane of the story character choice.
 *
 * @behavior Draws the preview model and, while choosing, its name.
 * @param page Pane page.
 */
void storychrselPageDraw(PageInfo *page) {
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    if (front->activePlayer > 0) {
        menuitemHighlight(page);
    }
    fxSelectCharGfx();
    if (state[front->activePlayer] == 2) {
        int chr = prefs[21];
#ifdef VERSION_US_1_1
        drawCharName(page, 1, chrs[chr].name, 1);
#else
        drawCharName(page, 1, languages[cur_language][chrs[chr].name_idx], 1);
#endif
    }
}
void fxSelectCharTick(int a);
void animTick(PageInfo *page);
void joyClearButs(int player, int mask);
void frontmpgStartGame(void);

/**
 * Takes one player through the story character choice to ready.
 *
 * @behavior Left and Right swap the two characters of the level, Cross or Start confirms and
 *     Triangle backs out. When all are ready, player 0 starts the game.
 * @param page Pane page.
 */
void storychrselPageTick(PageInfo *page) {
    MenuDef *m = 0;
    int *prefs = signonarray[signonGet(front->activePlayer)].prefs;
    int i;
    fxSelectCharTick(1);
    animTick(page);
    switch (state[front->activePlayer]) {
    case 2:
        if (!front->activePlayer && (joyNewBut(0) & 0x10)) {
            pageOut();
            return;
        }
        joyClearButs(front->activePlayer, 16);
        if ((joyNewBut(front->activePlayer) & 0x840) || fxSelect[front->activePlayer]) {
            if (page->cur == 1) {
                if (fxCurChr[front->activePlayer] == fxNewChr[front->activePlayer]) fxSelect[front->activePlayer] = 1;
                if (!fxStageDirection[front->activePlayer]) {
                    fxSelectCharFlashInit(front->activePlayer);
                    fxSelect[front->activePlayer] = 0;
                    state[front->activePlayer] = 5;
                    page->cur = 0;
                    return;
                }
                break;
            }
        } else if (page->cur == 1) {
            if ((front->flags & 16) && fxStageDirection[front->activePlayer] != -1) {
                soundStart(140, 0);
                fxSelectCharLeft(1);
                fxSelectCharInit(front->activePlayer, prefs[21]);
            } else if ((front->flags & 32) && fxStageDirection[front->activePlayer] != 1) {
                soundStart(140, 0);
                fxSelectCharRight(1);
                fxSelectCharInit(front->activePlayer, prefs[21]);
            }
        }
        m = &storychrsel_menu;
        break;
    case 5:
        if (joyNewBut(front->activePlayer) & 0x10) {
            state[front->activePlayer] = 2;
            page->cur = 1;
            fxSelectCharFlashInit(front->activePlayer);
            actingsoundStop(front->activePlayer);
            joyClearButs(front->activePlayer, 16);
        }
        m = &chrselect_ready_waiting;
        if (!front->activePlayer) {
            for (i = 0; i < frontmpg_numplayers; i++) {
                if (state[i] != 5) break;
            }
            if (i == frontmpg_numplayers) {
                if (joyNewBut(0) & 0x840) {
                    soundStart(143, 0);
                    animStopImmediately();
                    frontmpgStartGame();
                    setStates(6);
                }
                m = &chrselect_ready_go;
            }
        }
        break;
    case 6:
        break;
    }
    if (m) {
        switch (frontmpg_numplayers) {
        case 1: m->y = 170; break;
        case 2: m->y = 300; break;
        default: m->y = 150; break;
        }
        menutick(page, m);
        page->numboxes = stdMenumake(page->boxes, m);
    }
}
/**
 * Draws the split screen story character page.
 *
 * @behavior Draws the shared background and every player pane.
 * @param page Story character page.
 */
void storychrPageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    splitpageDraw(page, &storychrsel_page);
}
/**
 * Runs character choice for a story game.
 *
 * @behavior On first entry it gives each player one of the two level characters and builds panes
 *     and previews. Each frame it allows the matching cheats and ticks the panes.
 * @param page Story character page.
 */
void storychrPageTick(PageInfo *page)
{
    int i;
    pageSet(0, &storychr_page);
    allowedcheats = cheatsStory() & cheatsChrSelect();
    frontfxTick(2);
    if (state[front->activePlayer] == 1) {
        fxSelectCharReset();
        splitpageInit(&storychrsel_page);
        setStates(2);
        for (i = 0; i < frontmpg_numplayers; i++) {
            int *prefs = signonarray[signonGet(i)].prefs;
            StoryEntry *level = &storydata[mpg.story_lvl];
            if (prefs[21] != (u16)level->chrA && prefs[21] != (u16)level->chrB) {
                prefs[21] = (front->activePlayer & 1) ? (u16)level->chrB : (u16)level->chrA;
            }
            fxCreateStage(i);
            fxSelectCharInit(i, prefs[21]);
        }
    }
    splitpageTick(page, &storychrsel_page);
}
/**
 * Saved record of one challenge for one player.
 *
 * @behavior The challenge page shows the best score only once `completed` is non-zero.
 */
typedef struct {
    /** Number of successful runs, or 0 while the challenge is unbeaten. */
    int completed;
    /** Best score, in the unit that `challengeFormatScore` prints for this challenge. */
    int score;
} ChallengeScore;


/**
 * Saved statistics of one player, as the front end pages read them.
 *
 * @behavior `statsGetPlayer` and `statsGet` return it. The story page reads best times from it
 *     and the statistics page reads the favorite character, level counts and lifetime totals.
 */
typedef struct {
    /** Number of times each of the 80 characters was played, indexed by character number. */
    u32 usage[80];
    /**
     * Saved record of one level.
     *
     * @behavior Holds the play counts, the play time and the best story times of the level. All
     *     times are in game frames, and a best time of 0 means none is set.
     *
     * @note `arcade` counts story mode plays and `story` counts arcade mode plays.
     */
    struct {
        /**
         * `arcade`: story plays of the level. `pad`: story play time, not read by this unit.
         * `solo`: best one player time per difficulty. `coop`: best co-op time per difficulty.
         * `story`: arcade plays of the level.
         */
        int arcade, pad, solo[3], coop[3], story;
    } levels[30];
    /** Saved record of each of the 27 challenges, indexed by challenge number. */
    ChallengeScore challenges[27];
    /** Lifetime totals: index 0 story, 1 arcade and 2 challenge. */
    LifeStats life[3];
} FrontStats;

FrontStats *statsGetPlayer(int player);
FrontStats *statsGet(void);
char *gameFormatTime(int time);

/**
 * Draws the story level choice with best times.
 *
 * @behavior Draws the level name, arrows and the best time of each of the three difficulties, solo
 *     for one player and co-op otherwise.
 * @param page Story page.
 */
void storyPageDraw(PageInfo *page) {
    int old, x, y, i, level, time;
    char *text;
    u32 colour;
    pagebackgroundGfx(page);
    old = textSelect(2);
    x = frontGetBox(page, 1)->x;
    y = frontGetBox(page, 1)->y;
    colour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
    if (mpg.playerFlags[0] & 0x10) guiDrawImage(20, 0x800080, x - 32, y + 5);
    if (mpg.playerFlags[0] & 0x20) guiDrawImage(21, 0x800080, window.x1 - 64, y + 5);
#ifdef VERSION_US_1_1
    textOutline(x, y, (char *)storydata[mpg.story_lvl].id, colour, 20608);
#else
    textOutline(x, y, languages[cur_language][storydata[mpg.story_lvl].id], colour, 20608);
#endif
    textSelect(1);
    for (i = 0; i < 3; i++) {
        int tx, ty;
        level = storydata[mpg.story_lvl].levelId;
        if (frontmpg_numplayers == 1) {
            time = statsGetPlayer(0)->levels[level].solo[i];
        } else {
            time = statsGet()->levels[level].coop[i];
        }
#ifdef VERSION_US_1_1
        text = time > 0 ? gameFormatTime(time) : noScore;
#else
        text = time > 0 ? gameFormatTime(time) : languages[cur_language][257];
#endif
        tx = window.x1 - 100 - textWidth(text);
        ty = frontGetBox(page, i + 2)->y;
        textOutline(tx, ty, text, 0x407f7f80, 20608);
    }
    textSelect(old);
}
/**
 * Gates higher story difficulties behind completing the earlier group of levels.
 *
 * @behavior Levels 3 to 5 require levels 0 to 2 at that difficulty, and levels 6 to 8 require
 *     levels 3 to 5. It has no side effects.
 * @param lvl Story level index, 0 to 8.
 * @param diff Difficulty to test, 1 or 2 from the menu.
 * @return 1 when the difficulty may be played, else 0.
 * @note The first three levels, and any level while `pcarray[0]` is set, always pass.
 */
int storyDifficultyAvail(int lvl, int diff)
{
    WeaponSetUnlock unlock = storyDiffUnlock;
    int i, end, ok;
    if (pcarray[0] != 0 || lvl < 3) {
        return 1;
    }
    {
        int last = 5;
        int first = 3;
        i = (lvl > last) ? first : 0;
    }
    end = i + 3;
loop:
    ok = i < end;
    if (ok) {
        unlock.values[1] = (storydata[i].levelId << 16) | (diff & 0xffff);
        if (unlockedEx(&unlock, frontmpg_numplayers >= 2)) {
            i++;
            goto loop;
        }
    }
    return !ok;
}
static void storyPageTick(PageInfo *page);
/**
 * Lets the player pick a story level and difficulty.
 *
 * @behavior Greys out locked difficulties, cycles available levels with Left and Right, opens
 *     cheats with Circle and, on Cross or Start on a difficulty, stores it in `gameparms` and goes
 *     to character choice.
 * @param page Story page.
 */
static void storyPageTick(PageInfo *page) {
    FrontMpgMenuItem *mi = menuitem(&story_menu, page->cur);
    int prev, next;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(s_select_level, &story_page);
#else
    pageSet(languages[cur_language][121], &story_page);
#endif
    frontfxTick(0);
    if (!storyDifficultyAvail(mpg.story_lvl, 1)) {
        i0440[2].itemflags |= 0x40;
    } else {
        i0440[2].itemflags &= ~0x40;
    }
    if (!storyDifficultyAvail(mpg.story_lvl, 2)) {
        i0440[3].itemflags |= 0x40;
    } else {
        i0440[3].itemflags &= ~0x40;
    }
    {
        void *txt = 0;
        int cur = page->cur;
        if (cur < 5) {
            if (cur >= 2 && !(i0440[cur - 1].itemflags & 0x40)) {
#ifdef VERSION_US_1_1
                txt = s_select;
#else
                txt = languages[cur_language][128];
#endif
            }
        }
        i0440[5].text = txt;
    }
    i0440[6].text = (void *)(u32)cheatOption(cheatsStory());
    prev = (mpg.story_lvl < 1) ? 8 : (mpg.story_lvl - 1);
    next = (mpg.story_lvl + 1 > 8) ? 0 : (mpg.story_lvl + 1);
    mpg.playerFlags[0] &= ~0x30;
    if (levelAvailSTORY(storydata[prev].levelId, frontmpg_numplayers >= 2)) {
        mpg.playerFlags[0] |= 0x10;
    }
    if (levelAvailSTORY(storydata[next].levelId, frontmpg_numplayers >= 2)) {
        mpg.playerFlags[0] |= 0x20;
    }
    if (page->cur != 0) {
        if (front->flags & 0x10) {
            if (mpg.playerFlags[0] & 0x10) {
                mpg.story_lvl = prev;
                soundStart(140, 0);
            } else {
                soundStart(142, 0);
            }
        } else if (front->flags & 0x20) {
            if (mpg.playerFlags[0] & 0x20) {
                mpg.story_lvl = next;
                soundStart(140, 0);
            } else {
                soundStart(142, 0);
            }
        }
    }
    if (cheatsStory() && (joyNewBut(0) & 0x20)) {
        mpg.stateFlags &= ~0x40;
        frontPageSet(0, &cheats_page);
        pageIn(page);
    } else if (joyNewBut(0) & 0x840) {
        if (page->cur == 1) {
            int cur;
            for (cur = 4; cur >= 2; cur--) {
                if (!(i0440[cur - 1].itemflags & 0x40)) break;
            }
            page->cur = cur;
        } else {
            int cur = page->cur;
            if (cur >= 2 && cur < 5 && !(mi->itemflags & 0x40)) {
#ifdef VERSION_US_1_1
                mtree[mtreepos].title = s_story;
#else
                mtree[mtreepos].title = languages[cur_language][258];
#endif
                frontPageSet(0, &storychr_page);
                setStates(1);
                pageIn(page);
                gameparms.difficulty = page->cur - 2;
            }
        }
    }
    menutick(page, &story_menu);
    page->numboxes = stdMenumake(page->boxes, &story_menu);
}


/**
 * Draws the fixed character a challenge is played as.
 *
 * @behavior Draws the background, the preview and, while choosing, the name without arrows.
 * @param page Challenge character page.
 */
void challengechrPageDraw(PageInfo *page) {
    int chr = challengeGetSetupNum(mpg.challenge)->chrs[0];
    pagebackgroundGfx(page);
    fxSelectCharGfx();
    if (state[front->activePlayer] == 2) {
#ifdef VERSION_US_1_1
        drawCharName(page, 1, chrs[chr].name, 0);
#else
        drawCharName(page, 1, languages[cur_language][chrs[chr].name_idx], 0);
#endif
    }
}
/**
 * Confirms the start of a challenge with its preset character.
 *
 * @behavior Sets up the preview once. Player 0 confirms with Cross or Start twice to begin, and
 *     Triangle steps back or leaves.
 * @param page Challenge character page.
 */
void challengechrPageTick(PageInfo *page) {
    MenuDef *m = 0;
    pageSet(0, &challengechr_page);
    allowedcheats = 0;
    frontfxTick(2);
    if (state[front->activePlayer] == 1) {
        int chr = challengeGetSetupNum(mpg.challenge)->chrs[0];
        fxSelectCharReset();
        setStates(2);
        fxCreateStage(0);
        fxSelectCharInit(0, chr);
    }
    fxSelectCharTick(1);
    animTick(page);
    switch (state[front->activePlayer]) {
    case 2:
        if (joyNewBut(front->activePlayer) & 0x10) {
            pageOut();
            return;
        }
        if (joyNewBut(front->activePlayer) & 0x840) {
            fxSelectCharFlashInit(front->activePlayer);
            state[front->activePlayer] = 5;
        } else {
            m = &chrselect_main_menu;
        }
        break;
    case 5:
        if (joyNewBut(front->activePlayer) & 0x10) {
            state[front->activePlayer] = 2;
            fxSelectCharFlashInit(front->activePlayer);
            actingsoundStop(front->activePlayer);
            joyClearButs(front->activePlayer, 16);
        }
        m = &chrselect_ready_go;
        if (joyNewBut(0) & 0x840) {
            soundStart(143, 0);
            animStopImmediately();
            setStates(6);
            frontmpgStartGame();
        }
        break;
    case 6:
        break;
    }
    if (m) {
        m->y = 170;
        menutick(page, m);
        page->numboxes = stdMenumake(page->boxes, m);
    }
}
char *challengeFormatScore(int challenge, int score);
#ifndef VERSION_US_1_1
#define scoreLabel languages[cur_language][260]
#define noScore languages[cur_language][261]
#endif

/**
 * Draws the challenge choice with the best result so far.
 *
 * @behavior Draws the challenge title, arrows and the recorded score of player 0 or a placeholder.
 * @param page Challenge page.
 */
void challengePageDraw(PageInfo *page) {
    int old, x, y;
    u32 colour;
    char *score;
    ChallengeSetup *setup;
    pagebackgroundGfx(page);
    old = textSelect(2);
    x = (s16)challenge_menu.x;
#ifdef VERSION_EU
    y = frontGetBox(page, 2)->y + 65;
#else
    y = frontGetBox(page, 2)->y + 60;
#endif
    textOutline(x, y, scoreLabel, menuitem_fgcol, menuitem_bgcol);
    if (statsGetPlayer(0)->challenges[mpg.challenge].completed) {
        score = challengeFormatScore(mpg.challenge, statsGetPlayer(0)->challenges[mpg.challenge].score);
    } else {
        score = noScore;
    }
    x = window.x1 - 100 - textWidth(score);
    textOutline(x, y, score, 0x40787880, 20608);
    x = frontGetBox(page, 1)->x;
    y = frontGetBox(page, 1)->y;
    colour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
    if (mpg.playerFlags[0] & 0x10) guiDrawImage(20, 0x800080, x - 32, y + 5);
    if (mpg.playerFlags[0] & 0x20) guiDrawImage(21, 0x800080, window.x1 - 64, y + 5);
    setup = challengeGetSetupNum(mpg.challenge);
#ifdef VERSION_US_1_1
    textOutline(x, y, setup->title, colour, 20608);
#else
    textOutline(x, y, languages[cur_language][(s16)setup->title], colour, 20608);
#endif
    textSelect(old);
}
static void challengePageTick(PageInfo *page);
/**
 * Lets the player pick a challenge.
 *
 * @behavior Cycles the available ones of the 27 challenges with Left and Right, shows the
 *     description and goes to the character page on Cross or Start.
 * @param page Challenge page.
 */
static void challengePageTick(PageInfo *page) {
    ChallengeSetup *cs;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(s_select_challenge, &challenge_page);
#else
    pageSet(languages[cur_language][122], &challenge_page);
#endif
    frontfxTick(0);
    cs = challengeGetSetupNum(mpg.challenge);
#ifdef VERSION_US_1_1
    i0700[1].text = cs->name;
#else
    i0700[1].text = languages[cur_language][(s16)cs->name];
#endif
    mpg.playerFlags[0] |= 0x30;
    if (front->flags & 0x10) {
        soundStart(140, 0);
        do {
            mpg.challenge--;
            if (mpg.challenge < 0) mpg.challenge = 26;
        } while (!challengeAvail(mpg.challenge));
    } else if (front->flags & 0x20) {
        soundStart(140, 0);
        do {
            mpg.challenge++;
            if (mpg.challenge >= 27) mpg.challenge = 0;
        } while (!challengeAvail(mpg.challenge));
    }
    if (joyNewBut(0) & 0x840) {
        frontPageSet(0, &challengechr_page);
        setStates(1);
        pageIn(page);
    }
    menutick(page, &challenge_menu);
    page->numboxes = stdMenumake(page->boxes, &challenge_menu);
}



void textPrint(int *x, int *y, char *s, u32 colour);
void statsGetOverallLifestats(LifeStats *all, LifeStats *a, LifeStats *b, LifeStats *c);
void statisticsPageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player);

/**
 * Shows a player's lifetime statistics and favorite character.
 *
 * @behavior Picks the totals for the selected player and type, finds the most used character and
 *     draws the selected category.
 * @param page Statistics page.
 * @note On equal use the later character wins.
 */
void statisticsPageDraw(PageInfo *page) {
    LifeStats all;
#ifdef VERSION_US_1_1
    int i;
    /**
     * Cursor and selection state of the US 1.1 statistics page, kept on the stack.
     *
     * @behavior `textPrint` advances `x` and `y` in place while the page draws the favorite
     *     character, and `category` is passed on to `statisticsPageDrawInfo`.
     */
    struct {
        /**
         * `x`, `y`: text cursor in pixels. `category`: the statistics category option. `favourite`:
         * index of the most played character, or -1 for none.
         */
        int x, y, category, favourite;
    } draw;
    register int type __asm__("$20");
    int player;
    register LifeStats *stats __asm__("$23");
    register u32 count __asm__("$19");
    u32 colour;
    char *name;
    pagebackgroundGfx(page);
    {
        register int value __asm__("$2");
        int base;
        /* Keep the original load order for the US statistics options. */
        __asm__("lui %0,%%hi(gv_statstype)\n\t"
                "lui %1,%%hi(gv_statsplayer)\n\t"
                "lw %2,%%lo(gv_statstype)(%0)\n\t"
                "lui %0,%%hi(gv_statscat)\n\t"
                "lw %3,%%gp_rel(menuitem_fgcol)($28)\n\t"
                "lw %0,%%lo(gv_statscat)(%0)\n\t"
                "lw %4,%%lo(gv_statsplayer)(%1)"
                : "=r"(value), "=r"(base), "=r"(type), "=r"(colour), "=r"(player)
                :
                : "memory");
        draw.category = value;
        value = -1;
        __asm__("sw %1,%0" : "=m"(draw.favourite) : "r"(value));
    }
    stats = 0;
#else
    int x, y, type, category, player, i;
    register int favourite __asm__("$23");
    LifeStats *stats;
    u32 count;
    u32 colour;
    char *name;

    pagebackgroundGfx(page);
    colour = menuitem_fgcol;
    type = gv_statstype.value;
    player = gv_statsplayer.value;
    category = gv_statscat.value;
    stats = 0;
    favourite = -1;
#endif

    /* Preserve the compiler's dispatch order and comparison register. */
    {
        register int solo __asm__("$2") = 1;
        if (type == solo) goto soloStats;
        if (type < 2) {
            if (type == 0) goto overallStats;
        } else {
            if (type == 2) goto coopStats;
            if (type == 3) goto otherStats;
        }
    }
    goto selected;
overallStats:
    statsGetOverallLifestats(&all, &statsGetPlayer(player)->life[0],
        &statsGetPlayer(player)->life[1], &statsGetPlayer(player)->life[2]);
    stats = &all;
    goto selected;
soloStats:
    stats = &statsGetPlayer(player)->life[0];
    goto selected;
coopStats:
    stats = &statsGetPlayer(player)->life[1];
    goto selected;
otherStats:
    stats = &statsGetPlayer(player)->life[2];
selected:
    textSelect(1);
    /* The last character tied for the highest nonzero usage wins. */
#ifdef VERSION_US_1_1
    {
        int *xp, *yp;
        register char *title __asm__("$6");
        register int start __asm__("$2"), row __asm__("$2");
        count = 1;
        row = 49;
        draw.y = row;
        start = 65;
        draw.x = start;
        xp = &draw.x;
        yp = &draw.y;
        title = favouriteLabel;
        __asm__("" : "+r"(xp), "+r"(yp), "+r"(colour) : "m"(draw.x), "r"(title));
        textPrint(xp, yp, title, colour);
    }
    for (i = 0; i < 80; i++) {
        if (statsGetPlayer(player)->usage[i] >= count) {
            register int arg __asm__("$4") = player;
            draw.favourite = i;
            count = statsGetPlayer(arg)->usage[i];
        }
    }
    if (draw.favourite < 0)
        name = noFavourite;
    else
        name = chrs[draw.favourite].name;
    draw.x = 570 - textWidth(name);
    textPrint(&draw.x, &draw.y, name, colour);
    statisticsPageDrawInfo(65, 570, colour, stats, type, draw.category, player);
#else
    {
        int *xp;
        int *yp;
        register int lang __asm__("$3");
        count = 1;
        xp = &x;
        yp = &y;
        lang = cur_language;
        x = 65;
#ifdef VERSION_EU
        y = 59;
#else
        y = 49;
#endif
        textPrint(xp, yp, languages[lang][266], colour);
    }

    for (i = 0; i < 80; i++) {
        if (statsGetPlayer(player)->usage[i] >= count) {
            favourite = i;
            count = statsGetPlayer(player)->usage[i];
        }
    }
    if (favourite < 0) {
        name = languages[cur_language][267];
    } else {
        register int offset __asm__("$4") = favourite * sizeof(FrontMpgChrDef);
        char **language = languages[cur_language];
        name = language[((FrontMpgChrDef *)((char *)chrs + offset))->name_idx];
    }
    x = 570 - textWidth(name);
    textPrint(&x, &y, name, colour);
    statisticsPageDrawInfo(65, 570, colour, stats, type, category, player);
#endif
}
#ifdef VERSION_EU
#define STATS_FRAME (1.0f / 50.0f)
#else
#define STATS_FRAME (1.0f / 60.0f)
#endif
#ifdef VERSION_US_1_1
#define STAT_TEXT(id, text) text
#define TIME_PART(value, fmt, id) strcat(buffer, vafmt(fmt, value))
#else
#define STAT_TEXT(id, text) languages[cur_language][id]
#define TIME_PART(value, fmt, id) strcat(buffer, vafmt(timeFmt, value, languages[cur_language][id]))
#endif

#define STAT_LABEL(id, label) x = left; textPrint(&x, &y, STAT_TEXT(id, label), colour)
#define STAT_VALUE(value) text = (value); x = right - textWidth(text); textPrint(&x, &y, text, colour)
#define STAT_ROW(id, label) y += step; STAT_LABEL(id, label)
#define STAT_COUNT(id, label, field) STAT_ROW(id, label); STAT_VALUE(vafmt(countFmt, stats->field))

/**
 * Prints one category of statistic rows.
 *
 * @behavior Prints the general rows, such as play time, kills, favorite level and weapon, or the
 *     shooting, distance and award rows. Rows that do not apply to the type say so.
 * @param left X of the labels in pixels.
 * @param right Right edge of the values in pixels.
 * @param colour RGBA text color.
 * @param stats Totals to show.
 * @param type 0 overall, 1 story, 2 arcade, 3 challenge.
 * @param category 0 for the general rows, else the shooting rows.
 * @param player Player index for the per level counts.
 */
void statisticsPageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player) {
    char buffer[256];
    int x, y, i;
    char *text;
#ifdef VERSION_EU
    /**
     * Row pitch of the statistics list on PAL builds.
     *
     * @behavior `step` is the distance in pixels from one statistics row to the next.
     */
    enum { step = 11 };
    y = 112;
#else
    /**
     * Row pitch of the statistics list on NTSC builds.
     *
     * @behavior `step` is the distance in pixels from one statistics row to the next.
     */
    enum { step = 10 };
    y = 93;
#endif
    if (!category) {
        int seconds, minutes, hours, days, best, most;
        float longest;
        STAT_LABEL(268, timeLabel);
        seconds = (int)(stats->frames * STATS_FRAME);
        minutes = seconds / 60;
        hours = minutes / 60;
        days = hours / 24;
        buffer[0] = 0;
        if (seconds <= 0) text = STAT_TEXT(269, noTime);
        else {
            if (days > 0) TIME_PART(days, daysFmt, 270);
            if (hours > 0) TIME_PART(hours % 24, hoursFmt, 271);
            if (minutes > 0) TIME_PART(minutes % 60, minutesFmt, 272);
            TIME_PART(seconds % 60, secondsFmt, 273);
            text = buffer;
        }
        STAT_VALUE(text);
        STAT_COUNT(274, gamesLabel, games);
        STAT_COUNT(275, killsLabel, kills);
        STAT_COUNT(276, lossesLabel, losses);
        STAT_COUNT(277, survivalLabel, killsWithoutDying);
        STAT_COUNT(278, rapidKillsLabel, rapidKills);
        STAT_COUNT(279, streakLabel, longestStreak);
        STAT_ROW(280, winsLabel);
        if (type == 1) {
            if (stats->games > 0)
                text = vafmt(percentFmt, (int)((float)stats->wins / stats->games * 100.0f));
            else text = STAT_TEXT(281, noData);
        } else text = STAT_TEXT(282, notApplicable);
        STAT_VALUE(text);
        STAT_ROW(283, splittersLabel);
        if (type == 1) text = vafmt(countFmt, stats->splitters);
        else text = STAT_TEXT(284, notApplicable);
        STAT_VALUE(text);
        STAT_ROW(356, levelLabel);
        if (type != 3) {
            best = -1;
            most = 0;
            for (i = 0; i < 30; i++) {
                int count = 0;
                if (type == 0 || type == 1) count += statsGetPlayer(player)->levels[i].arcade;
                if (type == 0 || type == 2) count += statsGetPlayer(player)->levels[i].story;
                if (count > most) {
                    most = count;
                    best = i;
                }
            }
            if (best < 0) text = STAT_TEXT(357, noLevel);
            else text = lvGetNameFromNum(best);
        } else text = STAT_TEXT(359, notApplicable);
        STAT_VALUE(text);
        STAT_ROW(285, gunLabel);
        {
            int gun = 0, j;
            longest = 0.0f;
            for (j = 0; j < 34; j++) {
                if (stats->gunTime[j] > longest) {
                    longest = stats->gunTime[j];
                    gun = j;
                }
            }
            if (gun <= 0) text = STAT_TEXT(286, noGun);
            else if (gun == 33) text = STAT_TEXT(fixedgunname, fixedgunname);
            else text = comboName(gun);
        }
        STAT_VALUE(text);
    } else {
        float ratio, miles, seconds;
        register float hours __asm__("$f1");
        int percent, count, award;
        STAT_LABEL(289, shotsLabel);
        STAT_VALUE(vafmt(countFmt, stats->shots));
        STAT_ROW(290, accuracyLabel);
        if (stats->shots > 0) {
            ratio = (float)stats->hits / stats->shots;
            percent = (int)(ratio * 100.0f);
            if (!percent) text = vafmt(fractionFmt, ratio);
            else text = vafmt(percentFmt, percent);
        } else text = STAT_TEXT(291, noData);
        STAT_VALUE(text);
        STAT_ROW(292, headshotsLabel);
        if (stats->hits > 0)
            text = vafmt(percentFmt, (int)(stats->headshots / stats->hits * 100.0f));
        else text = STAT_TEXT(293, noData);
        STAT_VALUE(text);
        STAT_COUNT(300, shotOffLabel, headsShotOff);
        STAT_COUNT(301, punchedOffLabel, headsPunchedOff);
        STAT_COUNT(302, glassLabel, glassBroken);
        STAT_ROW(303, distanceLabel);
        miles = stats->distance / 1609.344f;
        if (miles > 0.0f) {
#ifdef VERSION_US_1_1
            text = vafmt(milesFmt, miles);
#else
            text = vafmt(milesFmt, miles, languages[cur_language][304]);
#endif
        } else text = STAT_TEXT(358, noLevel);
        STAT_VALUE(text);
        STAT_ROW(305, speedLabel);
        seconds = stats->frames * STATS_FRAME;
        hours = seconds / 3600.0f;
        /* Keep seconds live while converting to hours before the speed test. */
        __asm__("" : "+f"(hours) : "f"(seconds));
        if (seconds > 0.0f) {
#ifdef VERSION_US_1_1
            text = vafmt(speedFmt, miles / hours);
#else
            text = vafmt(speedFmt, miles / hours, languages[cur_language][306]);
#endif
        } else text = STAT_TEXT(360, noData);
        STAT_VALUE(text);
        STAT_ROW(287, awardsLabel);
        count = 0;
        if (type == 0 || type == 2) {
            for (award = 0; award < 48; award++) if (stats->earned[award] == 1) count++;
            text = vafmt(countFmt, count);
        } else text = STAT_TEXT(361, notApplicable);
        STAT_VALUE(text);
    }
}
#undef STAT_COUNT
#undef STAT_ROW
#undef STAT_LABEL
#undef STAT_VALUE
#undef STAT_TEXT
#undef TIME_PART
#undef STATS_FRAME
#undef comboName

#ifdef VERSION_US_1_1
#else
#define statisticsTitle languages[cur_language][307]
#define statsType0 languages[cur_language][308]
#define statsType1 languages[cur_language][309]
#define statsType2 languages[cur_language][310]
#define statsType3 languages[cur_language][311]
#endif

/**
 * Runs the statistics page selectors.
 *
 * @behavior Fills the player, type and category choices from the signed on players and runs the
 *     menu.
 * @param page Statistics page.
 */
void statisticsPageTick(PageInfo *page) {
    int i;
    mtree[mtreepos - 1].title = 0;
    pageSet(statisticsTitle, &statistics_page);
    frontfxTick(5);
    gv_statsplayer.max = frontmpg_numplayers - 1;
    for (i = 0; i < frontmpg_numplayers; i++) {
        disp_statsplayer[i].index = i;
        disp_statsplayer[i].text = (char *)signonarray[signonGet(i)].name;
    }
    disp_statsplayer[i].index = 0;
    disp_statsplayer[i].text = 0;
    disp_statstype[0].index = 0;
    disp_statstype[0].text = statsType0;
    disp_statstype[1].index = 1;
    disp_statstype[1].text = statsType1;
    disp_statstype[2].index = 2;
    disp_statstype[2].text = statsType2;
    disp_statstype[3].index = 3;
    disp_statstype[3].text = statsType3;
    disp_statstype[4].index = 4;
    disp_statstype[4].text = 0;
    disp_statscat[0].index = 0;
    disp_statscat[0].text = statsCat0;
    disp_statscat[1].index = 1;
    disp_statscat[1].text = statsCat1;
    disp_statscat[2].index = 2;
    disp_statscat[2].text = 0;
    if (gv_statsplayer.value >= frontmpg_numplayers) gv_statsplayer.value = 0;
    gv_statsplayer.width = 570;
    gv_statstype.width = 570;
    gv_statscat.width = 570;
    menutick(page, &statistics_menu);
    page->numboxes = stdMenumake(page->boxes, &statistics_menu);
}
/**
 * Draws the game type page.
 *
 * @behavior Draws the shared background.
 * @param page Game type page.
 */
void gametypePageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
}
void frontmpgStoreGoodies(void);
void menusToSettings(void);
void gameDeferedReset(void *start);
#ifdef VERSION_US_1_1
#define gameTypeTitle s_select_game_type
#define gameTypeHint s_select
#define gameTypeExtra s_view_credits
#endif

/**
 * Lets the players pick story, arcade, challenge or the extra item.
 *
 * @behavior Greys out modes the player count does not allow and hides locked rows. It records the
 *     mode in `mpg.gamemode`, starts level 105 from the extra item, and on Triangle saves settings
 *     and goes back.
 * @param page Game type page.
 */
void gametypePageTick(PageInfo *page) {
    char *hint = 0;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(gameTypeTitle, &gametype_page);
#else
    pageSet(languages[cur_language][119], &gametype_page);
#endif
    frontfxTick(3);
    i0300[0].itemflags &= ~0x40;
    i0300[1].itemflags &= ~0x40;
    i0300[2].itemflags &= ~0x40;
    if (frontmpg_numplayers > 1) i0300[2].itemflags |= 0x40;
    if (frontmpg_numplayers > 2) i0300[0].itemflags |= 0x40;
    switch (page->cur) {
    case 1: case 2: case 3: case 5: case 6:
#ifdef VERSION_US_1_1
        hint = gameTypeHint;
#else
        hint = languages[cur_language][128];
#endif
        break;
    }
    if (challengeModeAvail()) {
        i0300[0].flags = 40;
        i0300[2].itemflags &= ~0x4200;
        i0300[1].flags = 60;
        i0300[2].flags = 80;
    } else {
        if (page->cur == 3) page->cur = 2;
        i0300[0].flags = 50;
        i0300[2].itemflags |= 0x4200;
        i0300[1].flags = 70;
    }
    if (levelAvail(105)) {
        i0300[2].dir[1] = 4;
        i0300[4].dir[0] = 4;
#ifdef VERSION_US_1_1
        i0300[3].text = gameTypeExtra;
#else
        i0300[3].text = languages[cur_language][322];
#endif
    } else {
        if (page->cur == 4) page->cur = 2;
        i0300[3].text = 0;
        i0300[2].dir[1] = 5;
        i0300[4].dir[0] = 3;
    }
    i0300[7].text = hint;
    switch (page->cur) {
    case 1: mpg.gamemode = 2; break;
    case 2: mpg.gamemode = 3; break;
    case 3: mpg.gamemode = 4; break;
    case 4:
        if (joyNewBut(0) & 0x40) {
            int start[28];
            frontmpgStoreGoodies();
            memset(start, 0, sizeof(start));
            start[0] = 1;
            start[16] = 105;
            start[1] = 1;
            start[18] = 0;
            gameDeferedReset(start);
            mpg.lastMode = 6;
            return;
        }
        break;
    }
    if (joyNewBut(0) & 0x10) {
        menusToSettings();
        setStates(1);
        pageOut();
        joyClearAll(0);
    }
    menutick(page, &gamemode_menu);
    page->numboxes = stdMenumake(page->boxes, &gamemode_menu);
}

/**
 * Rebuilds the list of profiles the players can sign on with.
 *
 * @behavior Fills `somi` with new, load and every profile ordered by card slot, and `signonids` to
 *     match. Entries that are taken, pending deletion or blocked by a card operation are greyed
 *     out, as is new at 144 profiles.
 */
void makesignonmenu(void) {
    int count = signonCount();
    FrontMpgMenuItem *item = somi;
    int i, j, slot, id, n;
    *item = mi_signonnew;
    item->dir[0] = count;
    item->dir[1] = mi_signonload.id;
    item->itemflags |= count >= 144 ? 0x40 : 0;
    if (signondelete || signonload || signonsave || signonmessage) item->itemflags |= 0x40;
    item++;
    *item = mi_signonload;
    item->dir[0] = mi_signonnew.id;
    item->dir[1] = count > 0;
    if (signondelete || signonload || signonsave || signonmessage) item->itemflags |= 0x40;
    item++;
    n = 0;
    for (slot = 0; slot < 9; slot++) {
        for (i = 0; i < count; i++) {
            if (signoninfo[i].slot == slot) {
                *item = mi_signon;
                item->id = n + 1;
                item->text = signonarray[i].name;
                item->itemflags = n > 0 ? 32 : 0;
                item->dir[0] = n > 0 ? item->id - 1 : mi_signonload.id;
                item->dir[1] = n < count - 1 ? item->id + 1 : mi_signonnew.id;
                if (signondelete || signonload || signonsave || signonmessage) item->itemflags |= 0x40;
                signonids[n++] = i;
                item++;
            }
        }
    }
    item = somi;
    for (i = 0; i < frontmpg_numplayers; i++) {
        id = signonGet(i);
        if (id >= 0) {
            for (j = 0; j < count; j++) {
                if (signonids[j] == id) item[j + 2].itemflags |= 0x40;
            }
        }
        if (signontobedeleted[i]) {
            id = signontobedeleted[i] - 1;
            if ((u32)id < (u32)count) {
                for (j = 0; j < count; j++) {
                    if (signonids[j] == id) item[j + 2].itemflags |= 0x40;
                }
            }
        }
    }
    signonplr_list.count = count + 2;
}

void stringeditDraw(int idx, PageInfo *page, int active);
#ifdef VERSION_US_1_1
#else
#define signonPlayerHint languages[cur_language][327]
#endif
/**
 * Draws one player's sign on pane.
 *
 * @behavior Draws the heading or signed on name, the profile rows colored by card slot, the delete
 *     hint and arrow, and the keyboard while a name is typed.
 * @param input Pane page.
 */
void signonplrPageDraw(PageInfo *input) {
    PageInfo *page = input;
    int x, y, active, old, i, height, id;
    int top, left;
    int right;
    u32 fg;
    u32 colour;
    FrontMpgMenuItem *items;
    u32 bg;
    char *name;
    Box *b;
    active = 0;
    if (!signondelete && !signonsave && !signonload && !signonmessage) active = !splitmsgs[0].kind;
    if (front->activePlayer > 0) menuitemHighlight(page);
    old = textSelect(2);
    if (state[front->activePlayer] != 1) {
        if (!active) {
            fg = 0x28282880;
            bg = 128;
        } else {
            fg = 0x40787880;
            bg = 20608;
        }
        if (state[front->activePlayer] == 5) {
            name = (char *)signonarray[signonGet(front->activePlayer)].name;
            if (textWidth(name) > 300) textSelect(1);
            textOutline(window.xc - textWidth(name) / 2,
                        window.y0 + (signon_ready_waiting.y >> window.ywide) - 15, name, fg, bg);
        } else {
#ifdef VERSION_US_1_1
            name = vafmt(signonPlayerFormat, front->activePlayer + 1);
#else
            name = vafmt(signonPlayerFormat, languages[cur_language][326], front->activePlayer + 1);
#endif
            textOutline(window.x0 + (signonplr_list.x >> window.xwide),
                        window.y0 + (signonplr_list.y >> window.ywide) - 15, name, fg, bg);
        }
    }
    /* Address each player flag relative to the start of mpg. */
    if (active) {
        MpgState *ptr;
        int index = front->activePlayer;
        ptr = &mpg;
        index *= 4;
        __asm__("addu %0,%0,%1" : "+r"(ptr) : "r"(index));
        if (ptr->playerFlags[0] & 8) {
            /* Place the hint five pixels below the rows, each eleven pixels tall. */
            CheatList *list = &signonplr_list;
            WindowInfo *w = &window;
            int rows;
            register int dy __asm__("$8");
            int sx;
            register int wy __asm__("$2");
            register int sy __asm__("$3");
            register int dx __asm__("$6");
            register int wx __asm__("$3");
            register int style __asm__("$4");
            __asm__("lhu %0,%3\n\tli %1,11\n\tlh %2,%4"
                    : "=r"(rows), "=r"(dx), "=r"(dy)
                    : "m"(list->rows), "m"(list->y));
            style = 1;
            __asm__("lw %0,%2" : "=r"(sy), "+r"(dx) : "m"(w->ywide), "r"(style));
            rows *= dx;
            dx = list->x;
            __asm__("lw %0,%3\n\tsrav %1,%1,%4\n\tlw %2,%5"
                    : "=r"(sx), "+r"(dy), "=r"(wy)
                    : "m"(w->xwide), "r"(sy), "m"(w->y0)
                    : "memory");
            wx = w->x0;
            x = wx + (dx >> sx);
            wy += 5;
            y = wy + (rows + dy);
            colour = menuitem_fgcol;
            textSelect(style);
            textPrint(&x, &y, signonPlayerHint, colour);
        }
    }
    if (state[front->activePlayer] == 2) {
        /* The list header immediately precedes its menu items. */
        items = somi;
        textSelect(1);
        {
            CheatList *menu = ((CheatList *)items - 1);
            left = window.x0 + (menu->x >> window.xwide);
            top = window.y0 + (menu->y >> window.ywide);
        }
        height = ((fontflags & 1) ? curfont->h >> 1 : curfont->h) - 1;
        for (i = 0; i < signonplr_list.rows; i++) {
            u32 shade;
            right = left + 174;
            id = items[signonplr_list.scroll[front->activePlayer] + i].id - 1;
            if (id < signonCount()) {
#ifdef VERSION_US_1_1
                dlSetBlend(3);
#else
                dlSetBlend(2);
#endif
                shade = mcseq_slotcolours[signoninfo[signonids[id]].slot];
            } else {
                shade = 0;
            }
            {
                int sy = top + i * height + 1;
                dlFillRectangle(left, sy, right - 1, sy + height - 2, shade);
            }

#ifdef VERSION_US_1_1
            dlSetBlend(2);
#else
            dlSetBlend(1);
#endif
        }
        if (active) {
            b = frontGetBox(page, page->cur);
            if (b) {
                /* Pack the half and full flash intensities into the arrow colour. */
                u32 high;
                register u32 low __asm__("$2");
                int ax;
                int ay;
                register float fy __asm__("$f13");
                register WindowInfo *win __asm__("$5") = &window;
                register int bx __asm__("$3");
                register int wx __asm__("$7");
                top = win->y0 + b->y;
                __asm__("lhu %0,%2\n\tlbu %1,%%gp_rel(flashalpha)($28)"
                        : "=r"(bx), "=r"(high)
                        : "m"(b->x)
                        : "memory");
                wx = window.x0;
                ay = top + 2;
                low = high;
                fy = ay;
                __asm__("" : "+r"(wx) : "f"(fy));
                left = wx + bx;
                __asm__("" : "+r"(high) : "f"(fy));
                high >>= 1;
                ax = left - 24;
                __asm__("sll %0,%0,8\n\tsll %1,%1,16" : "+r"(low), "+r"(high) : "r"(ax), "f"(fy));
                high |= low;
                guiDrawImage(21, high | 0x80, ax, fy);
            }
        }
    }
    textSelect(old);
    if (state[front->activePlayer] == 4) stringeditDraw(front->activePlayer, page, active);
}
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int width, int x, int y);
void stringeditTick(int idx, PageInfo *page);
void signonSet(int idx, int val);
int signonNew(const char *name);

/**
 * Takes one player from the profile list to signed on and ready.
 *
 * @behavior Steps `state`: list, typing a new name, ready. Cross signs on, creates or loads,
 *     Square requests deletion and Triangle backs out, leaving the page for player 0 when all are
 *     idle. Card work is only requested here through flags that `signonPageTick` serves.
 * @param page Pane page.
 */
void signonplrPageTick(PageInfo *page) {
    MenuDef *menu = 0;
    FrontMpgMenuItem *item;
    int i;

    mpg.playerFlags[front->activePlayer] = 0;
    if (signonsave || signonload || signondelete || signonmessage) {
        front->flags &= ~60;
        joyClearAll(front->activePlayer);
    }
    switch (state[front->activePlayer]) {
    case 1:
        signonSet(front->activePlayer, -1);
        page->cur = lastfocus[front->activePlayer];
        state[front->activePlayer] = 2;
        return;
    case 2:
        /* Keep the state base in the same register across menu calls. */
        __asm__("" : : "r"(state));
        if (tofocus[front->activePlayer]) {
            page->cur = tofocus[front->activePlayer];
            tofocus[front->activePlayer] = 0;
        }
        if (page->cur < 2000 && page->cur > signonCount()) page->cur = 2000;
        lastfocus[front->activePlayer] = page->cur;
        item = menuitem(&signonplr_menu, page->cur);
        if (item && !(item->itemflags & 64)) {
            mpg.playerFlags[front->activePlayer] |= 2;
            if ((u32)(page->cur - 1) < (u32)signonCount()) mpg.playerFlags[front->activePlayer] |= 8;
        }
        if (signonsave || signonload || signondelete || signonmessage) {
            menu = &signonplr_menu;
            break;
        }
        {
            int sound;
            if (joyNewBut(front->activePlayer) & 16) {
                joyClearButs(front->activePlayer, 0xffff);
                if (!front->activePlayer) {
                    int i;
                    for (i = 0; i < frontmpg_numplayers; i++) {
                        if (splitmsgs[i].kind || (state[i] != 2 && state[i] != 5)) break;
                    }
                    if (i == frontmpg_numplayers) {
                        pageOut();
                        break;
                    }
                }
                soundStart(142, 0);
                break;
            } else if ((joyNewBut(front->activePlayer) & 128) && (mpg.playerFlags[front->activePlayer] & 8) && !signondelete) {
                u8 *ids;
                u8 *chosen;
                int id;
                int flags;
                u8 *deleted;
                int player;
                int who;
                ids = signonids;
                player = (u8)front->activePlayer;
                flags = mpg.stateFlags;
                chosen = page->cur + ids;
                signondelete = player + 1;
                deleted = signontobedeleted;
                id = chosen[-1];
                flags &= ~2;
                who = front->activePlayer;
                sound = 140;
                mpg.stateFlags = flags;
                deleted[who] = (u8)(id + 1);
                goto play;
            } else if (joyNewBut(front->activePlayer) & 64) {
                if (!(mpg.playerFlags[front->activePlayer] & 2)) {
                    sound = 142;
                    goto play;
                } else if ((u32)(page->cur - 1) < (u32)signonCount()) {
                    item->itemflags |= 64;
                    soundStart(140, 0);
                    signonSet(front->activePlayer, signonids[page->cur - 1]);
                    state[front->activePlayer] = 5;
                    menu = (MenuDef *)&signon_ready_waiting;
                    break;
                } else if (page->cur == 2000) {
                    if (signonCount() < 144) {
                        soundStart(141, 0);
                        plrnewname[front->activePlayer][0] = 0;
                        state[front->activePlayer] = 3;
                        return;
                    }
                    sound = 142;
play:
                    soundStart(sound, 0);
                } else if (page->cur == 2001 && !signonload) {
                    signonload = front->activePlayer + 1;
                    mpg.stateFlags &= ~2;
                    soundStart(141, 0);
                    break;
                }
            }
            menu = &signonplr_menu;
            break;
        }
    case 3:
        stringeditStart(front->activePlayer, plrnewname[front->activePlayer], 30, 1, 174, 0, 0);
        state[front->activePlayer] = 4;
        break;
    case 4:
        menu = 0;
        if (signondelete || signonsave || signonload || signonmessage) break;
        stringeditTick(front->activePlayer, page);
        if (textbox[8]) {
            int id = signonNew((const char *)plrnewname[front->activePlayer]);
            signonSet(front->activePlayer, id);
            signonsave = front->activePlayer + 1;
            state[front->activePlayer] = 2;
        } else if (textbox[9]) {
            state[front->activePlayer] = 2;
            page->cur = 2000;
        }
        menu = 0;
        break;
    case 5:
        __asm__("" : : "r"(state));
        page->cur = 0;
        for (i = 0; i < signonCount(); i++) {
            if (signonids[i] == signonGet(front->activePlayer)) lastfocus[front->activePlayer] = i + 1;
        }
        if (joyNewBut(front->activePlayer) & 16) {
            page->cur = lastfocus[front->activePlayer];
            signonSet(front->activePlayer, -1);
            state[front->activePlayer] = 2;
            joyClearButs(front->activePlayer, 16);
            soundStart(142, 0);
        }
        menu = (MenuDef *)&signon_ready_waiting;
        break;
    }
    if (menu) {
        if (state[front->activePlayer] == 2) {
            signonplr_list.rows = window.ywide > 0 ? 5 : 8;
            if (signonplr_list.count < signonplr_list.rows) signonplr_list.rows = signonplr_list.count;
        }
        signon_ready_waiting.y = frontmpg_numplayers == 2 ? 140 : 80;
        signonplr_list.y = frontmpg_numplayers == 2 ? 130 : 40;
        menutick(page, menu);
        page->numboxes += stdMenumake((Box *)page->boxes + page->numboxes, menu);
    }
}

#ifdef VERSION_US_1_1
char fullFormat[88] __attribute__((section(".rodata"))) = "Maximum of 16 unsaved Sign Ons reached.\nSign On\n~%s\ncan not be created.\n`^2^3 OK";
char duplicateNameFormat[48] __attribute__((section(".rodata"))) = "Sign On name\n~%s\nis already used.\n`^2^3 OK";
char deleteSlotFormat[88] __attribute__((section(".rodata"))) = "Are you sure you want to delete\n~%s\nfrom MEMORY CARD (PS2) in\n%s ?\n`^2 YES   ^3 NO";
char deleteLocalFormat[72] __attribute__((section(".rodata"))) = "Are you sure you want to delete\n~%s\nfrom memory ?\n`^2 YES   ^3 NO";
char statsTitle[24] __attribute__((section(".rodata"))) = "Saving Game Status";
char statsPrompt[48] __attribute__((section(".rodata"))) = "Update saved game data ?\n`^2 YES   ^3 NO";
char unlockMessages[32] __attribute__((section(".rodata"))) = "Challenge Mode available!";
char s_the_brick_is_now_available[32] __attribute__((section(".rodata"))) = "The Brick is now available!";
char s_new_cheat_available[24] __attribute__((section(".rodata"))) = "New Cheat available!";
char s_new_arcade_level_available[32] __attribute__((section(".rodata"))) = "New Arcade level available!";
char s_new_arcade_bot_set_available[32] __attribute__((section(".rodata"))) = "New Arcade Bot Set available!";
char s_new_arcade_bot_available[32] __attribute__((section(".rodata"))) = "New Arcade Bot available!";
char s_new_playable_character_avail[40] __attribute__((section(".rodata"))) = "New Playable Character available!";
#else
char fullFormat[16] __attribute__((section(".rodata"))) = "%s\n%s\n~%s\n%s\n%s";
char duplicateNameFormat[16] __attribute__((section(".rodata"))) = "%s\n~%s\n%s\n%s";
char deleteSlotFormat[24] __attribute__((section(".rodata"))) = "%s\n~%s\n%s\n%s %s\n`%s";
char deleteLocalFormat[16] __attribute__((section(".rodata"))) = "%s\n~%s\n%s\n`%s";
#endif
/**
 * Draws the background and player panes of the sign on page.
 *
 * @behavior Skips the panes once everyone is ready.
 * @param page Sign on page.
 */
void signonPageDrawBefore(PageInfo *page) {
    pagebackgroundGfx(page);
    if (!(mpg.stateFlags & 0x200)) {
        splitpageDraw(page, &signonplr_page);
    }
}
/**
 * Begins the box that grows out of a player's pane into a dialog.
 *
 * @behavior Records the starting rectangle for the pane and arms 10 frames.
 * @param player Player whose pane it grows from.
 */
void soZoomStart(int player) {
#ifdef VERSION_EU
    /**
     * Starting rectangle of the dialog zoom on PAL builds, in pixels.
     *
     * @behavior With one player, `TOP` and `BOTTOM` are the start edges. Otherwise `TOP_MARGIN`
     *     and `BOTTOM_MARGIN` offset the edges from the top of the pane window, and `LOWER_SHIFT`
     *     is subtracted for the lower panes of a three or four player screen.
     */
    enum { TOP = 104, BOTTOM = 151, TOP_MARGIN = 16, BOTTOM_MARGIN = 112, LOWER_SHIFT = 38 };
#else
    /**
     * Starting rectangle of the dialog zoom on NTSC builds, in pixels.
     *
     * @behavior With one player, `TOP` and `BOTTOM` are the start edges. Otherwise `TOP_MARGIN`
     *     and `BOTTOM_MARGIN` offset the edges from the top of the pane window, and `LOWER_SHIFT`
     *     is subtracted for the lower panes of a three or four player screen.
     */
    enum { TOP = 88, BOTTOM = 135, TOP_MARGIN = 14, BOTTOM_MARGIN = 98, LOWER_SHIFT = 32 };
#endif
    if (frontmpg_numplayers == 1) {
        sozoomfrom[0] = 256;
        sozoomfrom[1] = TOP;
        sozoomfrom[2] = 383;
        sozoomfrom[3] = BOTTOM;
    } else {
        int x, y;
        setWindow(player, frontmpg_numplayers, 0);
        x = window.x0;
        y = window.y0;
        sozoomfrom[0] = x + 40;
        sozoomfrom[1] = y + TOP_MARGIN;
        sozoomfrom[2] = x + 280;
        sozoomfrom[3] = y + BOTTOM_MARGIN;
        setWindow(0, 1, 0);
        if (frontmpg_numplayers >= 3 && player >= 2) {
            sozoomfrom[1] -= LOWER_SHIFT;
            sozoomfrom[3] -= LOWER_SHIFT;
        }
    }
    sozoomframes = 10;
    sozoomstarted = 1;
}
/**
 * Draws the growing dialog frame.
 *
 * @behavior Interpolates from the pane rectangle toward the dialog rectangle by the frames left
 *     and ends the animation after the last one.
 */
void soZoomGfx(void) {
#ifdef VERSION_EU
    /**
     * Final rectangle of the dialog zoom on PAL builds, in pixels.
     *
     * @behavior `TOP` and `BOTTOM` are the edges that the growing frame moves toward.
     */
    enum { TOP = 72, BOTTOM = 183 };
#else
    /**
     * Final rectangle of the dialog zoom on NTSC builds, in pixels.
     *
     * @behavior `TOP` and `BOTTOM` are the edges that the growing frame moves toward.
     */
    enum { TOP = 56, BOTTOM = 167 };
#endif
    int rect[4];
    int dx = (80 - sozoomfrom[0]) / 10;
    int dy = (TOP - sozoomfrom[1]) / 10;
    int dw = (559 - sozoomfrom[2]) / 10;
    int dh = (BOTTOM - sozoomfrom[3]) / 10;
    int step = 9 - sozoomframes;
    rect[0] = sozoomfrom[0] + dx * step;
    rect[1] = sozoomfrom[1] + dy * step;
    rect[2] = sozoomfrom[2] + dw * step;
    rect[3] = sozoomfrom[3] + dh * step;
    zoomboxDraw(rect[0], rect[1], rect[2], rect[3], 10368, 0x7f7f7f80);
    if (sozoomframes == -1) sozoomframes = -2;
}
/**
 * Draws the sign on dialogs over the panes.
 *
 * @behavior Restores the full window, then draws the zoom animation or the pending delete or
 *     message dialog.
 */
void signonPageDrawAfter(void) {
    setWindow(0, 1, 1);
    if (sozoomframes >= -1) {
        soZoomGfx();
    } else if (signondelete != 0 && splitmsgs[signondelete - 1].kind != 0) {
        splitMessageDraw(signondelete - 1);
    } else if (signonmessage != 0 && splitmsgs[signonmessage - 1].kind != 0) {
        splitMessageDraw(signonmessage - 1);
    }
}
int signonUpdateTick(int player);
int signonMemCount(void);
int strcmp(const char *, const char *);
char *mcseqSlotMakeName(int slot);
void settingsToMenus(void);
void statsCombine(int players);
FrontState *frontGet(int player);

/**
 * Serves the players' sign on requests one at a time and moves on when all are ready.
 *
 * @behavior Handles message, load, save and delete requests through the card sequences, rebuilds
 *     the profile list and ticks the panes. When everyone is ready it applies settings, combines
 *     statistics, drops locked choices and opens the game type page.
 * @param page Sign on page.
 */
void signonPageTick(PageInfo *page) {
    int i;
    mtree[mtreepos - 1].title = 0;
#ifdef VERSION_US_1_1
    pageSet(signonTitle, &signon_page);
#else
    pageSet(languages[cur_language][118], &signon_page);
#endif
    frontfxTick(0);
    if (state[front->activePlayer] == 1) {
        splitpageInit(&signonplr_page);
        signonload = 0;
        sozoomframes = -2;
        signondelete = 0;
        signonsave = 0;
        signonmessage = 0;
        sozoomstarted = 0;
        memset(signontobedeleted, 0, sizeof(signontobedeleted));
    } else if (sozoomframes > 0) {
        sozoomframes--;
    } else if (signonmessage) {
        int player = signonmessage - 1;
        int answer = splitMessageTick(player);
        if (answer == 2 || answer == 3) {
            /* Keep the sound argument out of the branch delay slot. */
            
            signonmessage = 0;
            sozoomstarted = 0;
            soundStart(140, 0);
            splitMessageClear(player);
            state[player] = 3;
        }
        joyClearAll(player);
    } else if (signonload) {
        int player = signonload - 1;
        if (!sozoomstarted) {
            soZoomStart(player);
        } else if (!(mpg.stateFlags & 1)) {
            signonLoadStart((void *)player);
            sozoomframes = -1;
        } else if (signonLoadTick(player)) {
            if (signonloadfileid) {
                for (i = 0; i < frontmpg_numplayers; i++) {
                    if (signonGet(i) == -1 && state[i] == 5) {
                        state[i] = 2;
                        tofocus[i] = 2000;
                    }
                }
                for (i = 0; i < signonCount(); i++) {
                    if (signoninfo[i].fileid == signonloadfileid) {
                        soundStart(140, 0);
                        tofocus[player] = i + 1;
                        break;
                    }
                }
            } else soundStart(142, 0);
            signonload = 0;
            sozoomstarted = 0;
        }
    } else if (signonsave) {
        int player = signonsave - 1;
        if (!sozoomstarted) {
            soZoomStart(player);
        } else if (!(mpg.stateFlags & 1)) {
            signonUpdateStart(player);
        } else {
            int result = signonUpdateTick(player);
            if (result) {
                int id = signonGet(player);
                if (result == 2) {
                    signonDelete(id);
                    signonSet(player, -1);
                    tofocus[player] = 2000;
                    soundStart(142, 0);
                    state[player] = 3;
                } else if (signoninfo[id].slot != -1) {
                    if (signoninfo[id].slot == 8) {
                        char *msg = 0;
                        if (signonMemCount() >= 16) {
#ifdef VERSION_US_1_1
                            msg = vafmt(fullFormat, plrnewname[player]);
#else
                            char **lang = languages[cur_language];
                            msg = vafmt(fullFormat, lang[328], lang[329], plrnewname[player], lang[330], lang[331]);
#endif
                        } else {
                            int n = signonCount();
                            for (i = 0; i < n; i++) {
                                if (i != id && !strcmp((char *)signonarray[i].name, (char *)plrnewname[player])
                                    && signoninfo[i].slot == 8) break;
                            }
                            if (i < n) {
#ifdef VERSION_US_1_1
                                msg = vafmt(duplicateNameFormat, plrnewname[player]);
#else
                                char **lang = languages[cur_language];
                                msg = vafmt(duplicateNameFormat, lang[332], plrnewname[player], lang[333], lang[334]);
#endif
                            }
                        }
                        if (msg) {
                            signonDelete(id);
                            signonSet(player, -1);
                            tofocus[player] = 2000;
                            soundStart(142, 0);
                            state[player] = 2;
                            splitMessageStart(player, 2, msg);
                            signonmessage = player + 1;
                            mpg.stateFlags |= 2;
                        }
                    }
                    if (signonGet(player) >= 0) {
                        state[player] = 5;
                        soundStart(140, 0);
                    }
                } else {
                    signonDelete(id);
                    signonSet(player, -1);
                    tofocus[player] = 2000;
                    soundStart(142, 0);
                    state[player] = 2;
                }
                signonsave = 0;
                sozoomstarted = 0;
            } else if (!sozoomframes) sozoomframes = -1;
        }
    } else if (signondelete) {
        int player = signondelete - 1;
        int id;
        u8 *slot;
        register int zoom;

        slot = &signontobedeleted[player];
        zoom = sozoomstarted;
        /* Compute the slot address before loading the selection. */
        
        id = *slot - 1;
        if (!zoom) {
            soZoomStart(player);
        } else if (!(mpg.stateFlags & 2)) {
            char *msg;
            if ((unsigned)signoninfo[id].slot < 8) {
#ifdef VERSION_US_1_1
                msg = vafmt(deleteSlotFormat, signonarray[id].name, mcseqSlotMakeName(signoninfo[id].slot));
#else
                char **lang = languages[cur_language];
                msg = vafmt(deleteSlotFormat, lang[336], signonarray[id].name, lang[337],
                            mcseqSlotMakeName(signoninfo[id].slot), languages[cur_language][338], languages[cur_language][339]);
#endif
                msg = getPlayerSignOnMessage(player, msg);
            } else {
#ifdef VERSION_US_1_1
                msg = vafmt(deleteLocalFormat, signonarray[id].name);
#else
                char **lang = languages[cur_language];
                msg = vafmt(deleteLocalFormat, lang[341], signonarray[id].name, lang[342], lang[343]);
#endif
                msg = getPlayerSignOnMessage(player, msg);
            }
            splitMessageStart(player, 1, msg);
            sozoomframes = -1;
            mpg.stateFlags |= 2;
        } else if (!(mpg.stateFlags & 1)) {
            int answer = splitMessageTick(player);
            if (answer == 2) {
                tofocus[player] = 2000;
                if ((unsigned)signoninfo[id].slot < 8) {
                    signontodelete = id;
                    signonDeleteStart(player);
                } else {
                    signonDelete(id);
                    *slot = 0;
                    signondelete = 0;
                    sozoomstarted = 0;
                }
                soundStart(140, 0);
            } else if (answer == 3) {
                *slot = 0;
                signondelete = 0;
                sozoomstarted = 0;
                soundStart(142, 0);
            }
            if (answer) splitMessageClear(player);
            joyClearAll(player);
        } else if (signonDeleteTick(player)) {
            *slot = 0;
            signondelete = 0;
            sozoomstarted = 0;
        }
    }
    makesignonmenu();
    splitpageTick(page, &signonplr_page);
    {
        int ready;
        for (ready = 0; ready < frontmpg_numplayers; ready++) {
            if (state[ready] != 5) break;
        }
        if (ready == frontmpg_numplayers) {
            int i;
            settingsToMenus();
            statsCombine(frontmpg_numplayers);
            mpg.story_lvl = 0;
            mpg.arcadeIdx = 0;
            mpg.challenge = 0;
            for (i = 0; i < frontmpg_numplayers; i++) {
                int *prefs = signonarray[signonGet(i)].prefs;
                if (!chrPlayable(prefs[21])) prefs[21] = 0;
            }
            mpg.stateFlags |= 512;
            for (i = 0; i < 4; i++) frontGet(i)->pages->numboxes = 0;
            checkUnavailableThings();
            frontPageSet(0, &gametype_page);
            pageIn(page);
        } else mpg.stateFlags &= ~512;
    }
}
/**
 * Draws the title screen.
 *
 * @behavior Draws the shared background with the logo.
 * @param page Title page.
 */
void nplayersPageGfx(PageInfo *page) {
    pagebackgroundGfx(page);
}
int joyUpdatePorts(void);
void emPrintStats(void);
void demoplaybackTick(void);

/**
 * Runs the title screen where the number of players is chosen.
 *
 * @behavior Greys out counts above the connected pads and waits for the logo intro. Cross or Start
 *     then fixes `frontmpg_numplayers` and opens sign on. It also runs the attract demo timer.
 * @param page Title page.
 * @note Start on the current player's pad also calls `emPrintStats`.
 */
void nplayersPageTick(PageInfo *page) {
    int ports = joyUpdatePorts();
    int i;
    frontfxTick(1);
    pageRoot();
    pageSet(0, &nplayers_page);
    demoplaybackTick();
    for (i = 0; i < 4; i++) {
        i0100[i].itemflags &= ~0x40;
    }
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            i0100[i].dir[3] = i + 1 < ports ? i + 2 : 0;
        }
        if (i >= ports) i0100[i].itemflags |= 0x40;
    }
    if (page->cur > ports) page->cur = ports;
    if (!page->cur) page->cur = 1;
    if (frontfxFinished(1)) {
        if (joyNewBut(currentplayer->index) & 0x800) emPrintStats();
        if ((joyNewBut(front->activePlayer) & 0x840) && (unsigned)(page->cur - 1) < (unsigned)ports) {
            frontmpg_numplayers = page->cur;
            nplayers_page.firstbox = frontmpg_numplayers;
            frontPageSet(0, &signon_page);
            pageIn(page);
            setStates(1);
            return;
        }
        menutick(page, &nplayers_menu);
        page->numboxes = stdMenumake(page->boxes, &nplayers_menu);
    }
}
/**
 * Returns the players to the menu they started their last game from.
 *
 * @behavior From `mpg.lastMode` it requests the story, options, challenge or game type page and
 *     sets the menu depth. It clears the statistics pending flag.
 * @invariant `mpg.lastMode` SHOULD be 2, 3, 4 or 6. Other values request no page.
 */
void setlastgamemodepage(void) {
    int mode = mpg.lastMode;
    mpg.stateFlags &= ~0x10000;
    switch (mode) {
    case 2:
        mtreepos = 3;
        frontPageSet(0, &story_page);
        break;
    case 3:
        mtreepos = 4;
        frontPageSet(0, &arcadeoptions_page);
        break;
    case 4:
        mtreepos = 3;
        frontPageSet(0, &challenge_page);
        break;
    case 6:
        mtreepos = 2;
        frontPageSet(0, &gametype_page);
        break;
    }
}
/**
 * Offers to save statistics when anyone plays with a profile kept on a card.
 *
 * @behavior Finds the first such player and opens the statistics save page for them.
 * @return 1 when the page was opened, 0 when nobody needs saving.
 */
int setStatsUpdatePage(void) {
    int i;
    for (i = 0; i < frontmpg_numplayers; i++) {
        if (signoninfo[signonGet(i)].slot != 8) {
            break;
        }
    }
    if (i == frontmpg_numplayers) {
        return 0;
    }
    so_player = i;
    splitMessageClear(i);
    mpg.stateFlags &= ~3;
    frontPageSet(0, &statsupdate_page);
    return 1;
}
/**
 * Draws the save statistics prompt.
 *
 * @behavior Draws the background and the pending dialog of `so_player`.
 * @param page Save statistics page.
 */
void statsupdatePageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (splitmsgs[so_player].kind != 0) {
        splitMessageDraw(so_player);
    }
}
int signonUpdateTick(int player);

/**
 * Asks each card profile in turn whether to save and does the saving.
 *
 * @behavior Cross runs `signonUpdateTick` for the player and Triangle skips. After the last one it
 *     returns to the previous game menu.
 * @param page Save statistics page.
 */
void statsupdatePageTick(PageInfo *page) {
    int result;
    pageRoot();
#ifdef VERSION_US_1_1
    pageSet(statsTitle, &nplayers_page);
#else
    pageSet(languages[cur_language][117], &nplayers_page);
#endif
    frontfxTick(0);
    if (!(mpg.stateFlags & 2)) {
prompt:
#ifdef VERSION_US_1_1
        splitMessageStart(so_player, 1, getPlayerSignOnMessage(so_player, statsPrompt));
#else
        splitMessageStart(so_player, 1, getPlayerSignOnMessage(so_player, languages[cur_language][481]));
#endif
        mpg.stateFlags |= 2;
        return;
    }
    if (!(mpg.stateFlags & 1)) {
        result = splitMessageTick(so_player);
        if (result) splitMessageClear(so_player);
        if (result == 2) {
            signonUpdateStart(so_player);
            return;
        }
        if (result == 3) goto next;
        return;
    } else if (!signonUpdateTick(so_player)) {
        return;
    }
next:
    do {
        so_player++;
    } while (so_player < frontmpg_numplayers && signoninfo[signonGet(so_player)].slot == 8);
    if (so_player < frontmpg_numplayers) {
        mpg.stateFlags &= ~1;
        goto prompt;
    }
    pageSet(0, &nplayers_page);
    setlastgamemodepage();
}
/**
 * Encodes the miscellaneous unlocks as bits.
 *
 * @behavior Reads the current unlock state. It has no side effects.
 * @return Bit 0 for challenge mode, bit 1 for the extra weapon set.
 */
int goodiesGetMisc(void) {
    u8 mask = 0;
    if (weaponsetAvail(8)) {
        mask = 2;
    }
    if (challengeModeAvail()) {
        mask |= 1;
    }
    return mask;
}
/**
 * Encodes the unlocked levels as bits.
 *
 * @behavior Tests levels 2 to 30. It has no side effects.
 * @return Bit n set when level n is available.
 */
int goodiesGetLevels(void) {
    int mask = 0;
    int i;
    for (i = 2; i < 31; i++) {
        if (levelAvail(i)) {
            mask |= 1 << i;
        }
    }
    return mask;
}
/**
 * Encodes which characters are available.
 *
 * @behavior Writes three words of bits indexed by position in `characterorder`.
 * @param buf Receives 12 bytes, word aligned.
 */
void goodiesGetAvailableChrs(u8 *buf) {
    u32 *bits = (u32 *)buf;
    int i;
    bits[0] = 0;
    bits[1] = 0;
    bits[2] = 0;
    for (i = 0; i < sizeof(characterorder); i++) {
        if (chrAvail(characterorder[i])) {
            bits[i >> 5] |= 1 << (i & 31);
        }
    }
}
/**
 * Encodes which characters are playable.
 *
 * @behavior Writes three words of bits indexed by position in `characterorder`.
 * @param buf Receives 12 bytes, word aligned.
 */
void goodiesGetPlayableChrs(u8 *buf) {
    u32 *bits = (u32 *)buf;
    int i;
    bits[0] = 0;
    bits[1] = 0;
    bits[2] = 0;
    for (i = 0; i < sizeof(characterorder); i++) {
        if (chrPlayable(characterorder[i])) {
            bits[i >> 5] |= 1 << (i & 31);
        }
    }
}
/**
 * Encodes the unlocked preset bot sets as bits.
 *
 * @behavior Tests the 8 presets. It has no side effects.
 * @return Bits 9 to 16 for presets 0 to 7.
 */
int goodiesGetBotSets(void) {
    int mask = 0;
    int i;
    for (i = 9; i < 17; i++) {
        if (botsetAvail(i - 9)) {
            mask |= 1 << i;
        }
    }
    return mask;
}
/**
 * Takes a snapshot of everything unlocked, to spot new unlocks later.
 *
 * @behavior Saves cheats, levels, bot sets, miscellaneous and character bits into the `goodies_`
 *     variables.
 */
void frontmpgStoreGoodies(void) {
    goodies_cheats = unlockedcheats;
    goodies_levels = goodiesGetLevels();
    goodies_botsets = goodiesGetBotSets();
    goodies_misc = goodiesGetMisc();
    goodiesGetAvailableChrs((u8 *)goodies_availablechrs);
    goodiesGetPlayableChrs((u8 *)goodies_playablechrs);
}
/**
 * Tells whether anything was unlocked since the last snapshot.
 *
 * @behavior Compares the current state with the snapshot without changing it.
 * @return 1 when something differs, else 0.
 */
int frontmpgNewGoodies(void) {
    unsigned int avail[3];
    unsigned int playable[3];
    int v;
    if (goodies_cheats != unlockedcheats) {
        return 1;
    }
    v = goodiesGetLevels();
    if (goodies_levels != v) {
        return 1;
    }
    v = goodiesGetBotSets();
    if (goodies_botsets != v) {
        return 1;
    }
    v = goodiesGetMisc();
    if (goodies_misc != v) {
        return 1;
    }
    goodiesGetAvailableChrs((u8 *)avail);
    if (avail[0] != goodies_availablechrs[0] ||
        avail[1] != goodies_availablechrs[1] ||
        avail[2] != goodies_availablechrs[2]) {
        return 1;
    }
    goodiesGetPlayableChrs((u8 *)playable);
    if (playable[0] != goodies_playablechrs[0] ||
        playable[1] != goodies_playablechrs[1] ||
        playable[2] != goodies_playablechrs[2]) {
        return 1;
    }
    return 0;
}
#ifdef VERSION_US_1_1
#define UNLOCK_TEXT(offset, index) (unlockMessages + (offset))
#else
#define UNLOCK_TEXT(offset, index) languages[cur_language][index]
#endif
void *memcpy(void *dst, const void *src, unsigned int size);

/**
 * Announces unlocks one category at a time.
 *
 * @behavior Finds the first category that differs from the snapshot, updates that part of the
 *     snapshot and returns its message.
 * @return The announcement text, or null when nothing is left to report.
 */
char *getNextGoodieString(void) {
    u32 cheats = unlockedcheats;
    int levels = goodiesGetLevels();
    int misc = goodiesGetMisc();
    int botsets = goodiesGetBotSets();
    u32 avail[3], playable[3];
    goodiesGetAvailableChrs((u8 *)avail);
    goodiesGetPlayableChrs((u8 *)playable);
    if ((misc & 1) != (goodies_misc & 1)) {
        goodies_misc = (goodies_misc & ~1) | (misc & 1);
        return UNLOCK_TEXT(0, 438);
    }
    if ((misc & 2) != (goodies_misc & 2)) {
        goodies_misc = (goodies_misc & ~2) | (misc & 2);
        return UNLOCK_TEXT(32, 437);
    }
    if (cheats != goodies_cheats) {
        goodies_cheats = cheats;
        return UNLOCK_TEXT(64, 433);
    }
    if (levels != goodies_levels) {
        goodies_levels = levels;
        return UNLOCK_TEXT(88, 434);
    }
    if (botsets != goodies_botsets) {
        goodies_botsets = botsets;
        return UNLOCK_TEXT(120, 439);
    }
    if (avail[0] != goodies_availablechrs[0] ||
        ((avail[1] ^ goodies_availablechrs[1]) |
         (avail[2] ^ goodies_availablechrs[2]))) {
        memcpy(goodies_availablechrs, avail, sizeof(avail));
        return UNLOCK_TEXT(152, 435);
    }
    if (playable[0] != goodies_playablechrs[0] ||
        ((playable[1] ^ goodies_playablechrs[1]) |
         (playable[2] ^ goodies_playablechrs[2]))) {
        memcpy(goodies_playablechrs, playable, sizeof(playable));
        return UNLOCK_TEXT(184, 436);
    }
    return 0;
}
#undef UNLOCK_TEXT
/**
 * Starts or clears an unlock announcement.
 *
 * @behavior With text it plays sound 145 and starts the timer at 1. With null it sets the timer to
 *     0.
 * @param msg Text that stays valid while shown, or null. Its newlines are edited during drawing.
 */
void goodieMessage(char *msg) {
    if (msg == 0) {
        goodiemsgtimer = 0;
    } else {
        soundStart(145, 0);
        goodiemsg = msg;
        goodiemsgtimer = 1;
    }
}


/**
 * Draws the announcement as it slides in, rests and slides out.
 *
 * @behavior Slides in from the right over the first second, rests, and leaves to the left during
 *     the fourth second. Lines are centered, and `~` or a backquote style them as in menu
 *     messages. Font and dither are restored.
 * @param frame Animation time in frames. 0 draws nothing.
 * @param color RGBA text color.
 */
void goodieMessageGfx(int frame, u32 color) {
#ifdef VERSION_EU
    /**
     * Frame rate of the PAL announcement animation.
     *
     * @behavior `FPS` is the frames per second that scales the slide in, rest and slide out.
     */
    enum { FPS = 50 };
#else
    /**
     * Frame rate of the NTSC announcement animation.
     *
     * @behavior `FPS` is the frames per second that scales the slide in, rest and slide out.
     */
    enum { FPS = 60 };
#endif
    int x, y, old, dither;
    u8 *text = (u8 *)goodiemsg;
    int shift, row;
    unsigned int i;
    if (!frame) return;
    dither = dlSetDitherMatrix(2);
    old = textSelect(4);
    /* The original scans the whole message before positioning the lines. */
    for (i = 0; ((u8 *)goodiemsg)[i]; i++) {}
    row = 160;
    if (frame < FPS) {
        shift = (1.0f - g_SinTable[(int)((float)frame / FPS *
            3.141592653589793 * 0.5 * 325.94931f + 0.5f) & 2047]) * window.w;
    } else if ((unsigned int)(frame - FPS * 3) < FPS) {
        shift = -((1.0f - g_SinTable[((int)((float)(frame - FPS * 3) / FPS *
            3.141592653589793 * 0.5 * 325.94931f + 0.5f) + 512) & 2047]) * window.w);
    } else {
        shift = 0;
    }
    i = 0;
    do {
        u8 *s = text + i;
        u32 c = color;
        char *nl = strchr((char *)s, '\n');
        if (nl) *nl = 0;
        if (*s == '~') {
            c = 0x40787880;
            i++;
        } else if (*s == '`') {
            row += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) / 2;
            i++;
        }
        s = text + i;
        if (*s) {
            x = window.xc - textWidth((char *)s) / 2 + shift;
            y = row;
            textPrint(&x, &y, (char *)s, c);
        }
        i += strlen((char *)s) + 1;
        row += (fontflags & 1) ? (curfont->h >> 1) : curfont->h;
        if (nl) *nl = '\n';
    } while (i < strlen((char *)text));
    textSelect(old);
    dlSetDitherMatrix(dither);
}

#ifdef VERSION_US_1_1
char customSetFormat[16] __attribute__((section(".rodata"))) = "Custom %d";
char s_blank_4[8] __attribute__((section(".rodata"))) = "";
#endif

/**
 * Draws the unlock screen.
 *
 * @behavior Draws the goodies backdrop, the announcement with a trail of 8 delayed copies and, for
 *     part of the timeline, a continue prompt.
 */
void goodiesPageGfx(void) {
    int i;
#ifdef VERSION_EU
    /**
     * Timing of the continue prompt on PAL builds, in timer ticks.
     *
     * @behavior The prompt shows for `PROMPT_LENGTH` ticks starting at `PROMPT_START`.
     */
    enum { PROMPT_START = 50, PROMPT_LENGTH = 100 };
#else
    /**
     * Timing of the continue prompt on NTSC builds, in timer ticks.
     *
     * @behavior The prompt shows for `PROMPT_LENGTH` ticks starting at `PROMPT_START`.
     */
    enum { PROMPT_START = 60, PROMPT_LENGTH = 120 };
#endif
    frontfxGfx(4);
#ifdef VERSION_US_1_1
    dlSetBlend(3);
#else
    dlSetBlend(2);
#endif
    for (i = 0; i < 8; i++) {
        int frame = goodiemsgtimer - i;
        goodieMessageGfx(frame < 0 ? 0 : frame, 0x10102040);
    }
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    if ((unsigned int)(goodiemsgtimer - PROMPT_START) < PROMPT_LENGTH) {
#ifdef VERSION_US_1_1
        char *text = goodieContinueText;
#else
        char *text = languages[cur_language][351];
#endif
        textOutline(window.xc - textWidth(text) / 2, 180, text, menuitem_fgcol, menuitem_bgcol);
    }
}
/**
 * Runs the unlock screen through every new announcement, then returns to the menus.
 *
 * @behavior Advances the timer by 2 per frame, holds at the middle until Cross, lets Cross hurry
 *     the slides, and fetches the next announcement. At the end it opens the statistics save page
 *     or the previous game menu.
 */
void goodiesPageTick(void) {
#ifdef VERSION_EU
    /**
     * Timeline of one unlock announcement on PAL builds, in timer ticks.
     *
     * @behavior Cross before `FIRST` jumps there. The timer holds from `HOLD_START` for
     *     `HOLD_LENGTH` ticks until Cross sets it to `HOLD_END`. Cross from `FAST_START` on skips
     *     past `NEXT`, the point where the next announcement is fetched.
     */
    enum { FIRST = 50, HOLD_START = 58, HOLD_LENGTH = 100, FAST_START = 151, HOLD_END = 158, NEXT = 200 };
#else
    /**
     * Timeline of one unlock announcement on NTSC builds, in timer ticks.
     *
     * @behavior Cross before `FIRST` jumps there. The timer holds from `HOLD_START` for
     *     `HOLD_LENGTH` ticks until Cross sets it to `HOLD_END`. Cross from `FAST_START` on skips
     *     past `NEXT`, the point where the next announcement is fetched.
     */
    enum { FIRST = 60, HOLD_START = 68, HOLD_LENGTH = 120, FAST_START = 181, HOLD_END = 188, NEXT = 240 };
#endif
    pageRoot();
    pageSet(0, &nplayers_page);
    frontfxTick(4);
    if (!frontfxFinished(4)) {
        return;
    }
    if ((unsigned int)(goodiemsgtimer - HOLD_START) < HOLD_LENGTH) {
        if (joyNewBut(0) & 0x40) {
            goodiemsgtimer = HOLD_END;
        }
    } else if (goodiemsgtimer < NEXT) {
        if (goodiemsgtimer < FIRST && (joyNewBut(0) & 0x40)) {
            goodiemsgtimer = FIRST;
        } else if (goodiemsgtimer >= FAST_START && (joyNewBut(0) & 0x40)) {
            goodiemsgtimer = NEXT + 1;
        } else {
            goodiemsgtimer += 2;
        }
    }
    if (goodiemsgtimer < NEXT) {
        return;
    }
    goodieMessage(getNextGoodieString());
    if (goodiemsgtimer) {
        return;
    }
    if ((mpg.stateFlags & 0x10000) && setStatsUpdatePage()) {
        return;
    }
    setlastgamemodepage();
}
/**
 * Opens the unlock screen.
 *
 * @behavior Clears the player 0 dialog and busy flags, requests the page and starts the first
 *     announcement.
 */
void frontmpgSetGoodiesPage(void) {
    splitMessageClear(0);
    mpg.stateFlags &= ~3;
    frontPageSet(0, &goodies_page);
    goodieMessage(getNextGoodieString());
}
/**
 * Starts an attract demo when nobody touches the title screen.
 *
 * @behavior Counts 90 seconds, restarted while any button of pad 0 is held. On expiry it starts
 *     the demo `curdemo`, which cycles 1 to 7.
 */
void demoplaybackTick(void) {
    if (joyBut(0)) {
#ifdef VERSION_EU
        mpg.demotimer = 4500;
#else
        mpg.demotimer = 5400;
#endif
    }
    {
#ifdef VERSION_EU
        int sec = mpg.demotimer / 50;
#else
        int sec = mpg.demotimer / 60;
#endif
        (void)sec;
    }
    if (--mpg.demotimer == -1) {
        demoStart(curdemo);
        mpg.lastMode = 1;
#ifdef VERSION_EU
        mpg.demotimer = 4500;
#else
        mpg.demotimer = 5400;
#endif
        curdemo++;
        if (curdemo >= 8) {
            curdemo = 1;
        }
    }
}
/**
 * Sets the front end choices to their defaults once at program start.
 *
 * @behavior Clears `mpg`, picks the default arcade level and bot roster, empties the custom bot
 *     sets, resets remembered focus and mode options.
 * @note US 1.1 also builds the set name tables here.
 */
void frontmpgMake(void) {
    int i;
    frontmpg_numplayers = 1;
    memset(&mpg, 0, sizeof(mpg));
    mpg.lastMode = 0;
    mpg.story_lvl = 0;
    mpg.challenge = 0;
    for (i = 0; i < 18; i++) {
        if (arcadelevels[i] == 14) break;
    }
    mpg.arcadeIdx = i;
    mpg.arcadeLevel = arcadelevels[i];
#ifdef VERSION_US_1_1
    chrselflags = 0;
    for (i = 0; i < 8; i++) {
        disp_chrset[i].index = i;
        disp_chrset[i].text = arcadechrsetnames[i];
    }
    for (i = 0; i < 3; i++) {
        disp_chrset[i + 8].index = i + 8;
        disp_chrset[i + 8].text = txt[i];
        strcpy(txt[i], vafmt(customSetFormat, i + 1));
    }
    disp_chrset[i + 8].text = 0;
#endif
    for (i = 0; i < 10; i++) {
        chrsel[i].team = i < 6 ? i / 3 : (i - 6) / 2 + 2;
        chrsel[i].skill = 1;
        chrsel[i].active = i < 6;
    }
    memset(custombotsets, 255, sizeof(custombotsets));
#ifdef VERSION_US_1_1
    disp_wpsets[0].index = 0;
    disp_wpsets[0].text = customWeaponLabel;
    for (i = 1; i < 10; i++) {
        disp_wpsets[i].index = i;
        disp_wpsets[i].text = arcadegunsetnames[i - 1];
    }
    disp_wpsets[10].text = 0;
#endif
    for (i = 0; i < 4; i++) lastfocus[i] = signon_page.firstbox;
    gameoptionsMake();
}
/**
 * Queues everything the front end level needs.
 *
 * @behavior Preloads effects, gui and zoom box art, the menu weapon and stage props and the built
 *     in maps.
 */
void frontmpgPreload(void) {
    frontfxPreload();
    guiPreload();
    zoomboxPreload();
    propAddPreLoad(361);
    propAddPreLoad(366);
    propAddPreLoad(367);
    propAddPreLoad(379);
    propAddPreLoad(370);
    propAddPreLoad(360);
    propAddPreLoad(381);
    propAddPreLoad(159);
    propAddPreLoad(160);
    propAddPreLoad(161);
    propAddPreLoad(162);
    propAddPreLoad(163);
    propAddPreLoad(164);
    propAddPreLoad(165);
    propAddPreLoad(166);
    propAddPreLoad(167);
    propAddPreLoad(168);
    propAddPreLoad(497);
    mmfilePreloadBuiltinMaps();
}
void frontfxReset(void);
void guiReset(void);
void zoomboxReset(void);
void mmfileReset(void);
void *memcardFileAlloc(int size, int flags);
/**
 * Brings the front end up and opens the page that fits how the player got here.
 *
 * @behavior Resets menu art, colors, fonts and previews, allocates `signon_buf` and requests the
 *     title, unlock, statistics, game or arcade page according to `mpg.lastMode`.
 */
void frontmpgReset(void) {
    int i;
    frontfxReset();
    guiReset();
    zoomboxReset();
    menuitem_fgcol = 0x64646480;
    menuitem_bgcol = 0x14141480;
    menuitem_normalfont = 1;
    menuitem_bigfont = 2;
    textSelect(1);
#ifndef VERSION_US_1_1
    chrselflags = 0;
    for (i = 0; i < 8; i++) {
        disp_chrset[i].index = i;
        disp_chrset[i].text = languages[cur_language][arcadechrsetnames[i]];
    }
    for (i = 0; i < 3; i++) {
        disp_chrset[i + 8].index = i + 8;
        disp_chrset[i + 8].text = txt[i];
        strcpy(txt[i], vafmt(customSetFormat, languages[cur_language][352], i + 1));
    }
    disp_chrset[i + 8].text = 0;
    disp_wpsets[0].index = 0;
    disp_wpsets[0].text = languages[cur_language][353];
    for (i = 1; i < 10; i++) {
        disp_wpsets[i].index = i;
        disp_wpsets[i].text = languages[cur_language][arcadegunsetnames[i - 1]];
    }
    disp_wpsets[10].text = 0;
#endif
    memset(chrprops, 0, sizeof(chrprops));
    mpg.stateFlags &= 0xffff0000;
    signon_buf = memcardFileAlloc(0xb790, 0);
    mpg.stateFlags &= ~1;
    switch (mpg.lastMode) {
    case 0: case 1:
        frontPageSet(0, &nplayers_page);
        break;
    case 2: case 3: case 4: case 6:
        if (frontmpgNewGoodies()) {
            frontmpgSetGoodiesPage();
            break;
        }
        if ((mpg.stateFlags & 0x10000) && setStatsUpdatePage()) break;
        setlastgamemodepage();
        break;
    case 5:
        mpg.stateFlags |= 0x80;
    default:
        mtreepos = 3;
        frontPageSet(0, &arcade_page);
        break;
    }
    front->pageState = 0;
    front->flags &= ~3;
    mmfileReset();
    for (i = 3; i >= 0; i--) {
        ((int *)stage)[3-i] = 0;
        gun[3-i] = 0;
        gun2[3-i] = 0;
        stageprop[3-i] = 0;
        gundrawflag[3-i] = 0;
        gundrawflag2[3-i] = 0;
        propdrawflag[3-i] = 0;
    }
    {
        int none = -1;
#ifdef VERSION_US_1_1
        for (i = 3; i >= 0; i--) actingsound[i] = none;
#else
        int *sounds = actingsound;
        for (i = 3; i >= 0; i--) sounds[i] = none;
#endif
    }
#ifdef VERSION_EU
    mpg.demotimer = 4500;
#else
    mpg.demotimer = 5400;
#endif
    memset(&gameparms, 0, sizeof(gameparms));
}

/**
 * Releases front end resources when the level ends.
 *
 * @behavior Calls `resetchrprops`.
 */
void frontmpgEnd(void) {
    resetchrprops();
}

/**
 * Lets other code leave a request for the front end.
 *
 * @behavior ORs the bits into `mpg.stateFlags`.
 * @param flags Bits to set. 0x10000 asks to offer saving statistics.
 */
void frontmpgSetFlags(int flags) {
    mpg.stateFlags |= flags;
}
/**
 * Shows the stored screen position in the menu.
 *
 * @behavior Copies the first settings value into `gv_dispx`, which applies it to the display.
 */
void settingsToMenus(void) {
    int *p = settingsGet();
    gvSetValue((FrontMpgGvVal *)&gv_dispx, *p);
}

/**
 * Keeps the screen position chosen in the menu.
 *
 * @behavior Copies the value of `gv_dispx` into the settings.
 */
void menusToSettings(void) {
    *settingsGet() = gv_dispx.value;
}

#ifdef VERSION_EU
#define TICKS_PER_MINUTE 3000
#else
#define TICKS_PER_MINUTE 3600
#endif

/**
 * Turns the menu choices into game parameters and leaves for the match.
 *
 * @behavior Fills `gameparms` for story, challenge or arcade: level, mode, limits, rules, teams,
 *     players and bots. It records `mpg.lastMode`, snapshots the unlocks and calls
 *     `gameDeferedReset`.
 * @invariant The sign on, game type and mode choices MUST be complete.
 */
void frontmpgStartGame(void) {
    GameParams *p = &gameparms;
    u8 *teamsPtr = p->teams;
    u8 *chrPtr = p->chr;
    u8 *teamPtr = p->team;
    frontmpgStoreGoodies();
    p->localPlayers = p->players = frontmpg_numplayers;
    p->bots = 0;
    p->teamCount = 0;
    memset(teamsPtr, 0, sizeof(p->teams));
    memset(teamPtr, 0, sizeof(p->team));
    memset(chrPtr, 0, sizeof(p->chr));

    switch (gametype_page.firstbox) {
    case 1:
        mpg.lastMode = 2;
        p->level = storydata[mpg.story_lvl].levelId;
        p->mode = 7;
        p->flags = 8;
        p->time = 0;
        p->kills = 0;
        p->score = 0;
        break;
    case 3: {
        ChallengeSetup *setup = challengeGetSetupNum(mpg.challenge);
        int teams[6], i;
        p->players = 1;
        p->localPlayers = 1;
        p->level = setup->level;
        p->challenge = mpg.challenge;
        p->mode = setup->mode;
        p->difficulty = 1;
        p->flags = setup->flags | 32;
        p->time = 0;
        p->kills = 0;
        p->score = 0;
        memset(teams, 0, sizeof(teams));
        for (i = 0; i < 11 && setup->chrs[i * 4] >= 0; i++) {
            p->chr[i] = setup->chrs[i * 4];
            p->team[i] = setup->chrs[i * 4 + 3];
            p->skill[i] = 2;
            if (setup->flags & 1) teams[setup->chrs[i * 4 + 3]] = 1;
        }
        p->bots = i - 1;
        p->teamCount = 0;
        if (setup->flags & 1) {
            for (i = 1; i < 6; i++) {
                if (teams[i]) p->teams[p->teamCount++] = i;
            }
        }
        mpg.lastMode = 4;
        break;
    }
    case 2: {
        int teams[5], i;
        int j;
        p->level = mpg.arcadeLevel;
        p->mode = mpg.selectedMode;
        p->difficulty = 1;
        p->flags = gv_dispradar.value ? 2 : 0;
        p->flags |= gv_spawngun.value ? 0x200 : 0;
        p->flags |= gv_handicaps.value ? 0x10000 : 0;
        p->time = 0;
        p->kills = 0;
        p->score = 0;
        switch (p->mode) {
        case 1:
            p->flags |= gv_teamplay.value ? 1 : 0;
            if (gv_teamplay.value) p->flags |= gv_useteamstarts.value ? 0 : 0x20000;
            if (!gv_bagshoot.value) p->flags |= 0x800;
            p->time = gv_timelimit.value * TICKS_PER_MINUTE;
            break;
        case 3:
            p->flags |= gv_teamplay.value ? 1 : 0;
            if (gv_teamplay.value) p->flags |= gv_useteamstarts.value ? 0 : 0x20000;
            p->time = gv_timelimit.value * TICKS_PER_MINUTE;
            p->kills = gv_killlimit.value;
            p->flags |= gv_oneshotkill.value ? 4 : 0;
            if (!gv_scoremethod.value) p->flags |= 16;
            break;
        case 2:
        case 5:
            p->flags |= 1;
            p->time = gv_timelimit.value * TICKS_PER_MINUTE;
            p->score = gv_scorelimit.value;
            break;
        case 6:
            p->flags |= 1;
            p->flags &= ~0x200u;
            break;
        case 4:
            p->flags |= 1;
            p->score = 1;
            break;
        }
        if (p->flags & 1) {
            p->flags |= gv_friendfire.value ? 8 : 0;
        }
        memset(teams, 0, sizeof(teams));
        if (p->flags & 1) {
            for (i = 0; i < frontmpg_numplayers; i++) teams[playerteams[i]] = 1;
            for (i = 0; i < 4; i++) {
                if (countBots(i + 1)) teams[i] = 1;
            }
            for (i = 0; i < 5; i++) {
                if (teams[i]) p->teams[p->teamCount++] = i + 1;
            }
        }
        for (i = 0; i < frontmpg_numplayers; i++) {
            p->team[i] = (p->flags & 1) ? playerteams[i] + 1 : 0;
            p->chr[i] = signonarray[signonGet(i)].prefs[21];
            p->skill[i] = 0;
        }
        i = frontmpg_numplayers;
        for (j = 0; j < 10; j++) {
            if (chrsel[j].chr < 0 || !chrsel[j].active) continue;
            if ((p->flags & 1) && !mpg.allowedteams[chrsel[j].team]) continue;
            p->team[i] = (p->flags & 1) ? chrsel[j].team + 1 : 0;
            p->chr[i] = chrsel[j].chr;
            p->skill[i] = chrsel[j].skill;
            i++;
        }
        p->bots = i - frontmpg_numplayers;
        mpg.lastMode = 3;
        break;
    }
    }
    gameDeferedReset(p);
}
#undef TICKS_PER_MINUTE

void calPropMatrices(ObInstance *ob, float frame);

/**
 * Freezes the preview characters as the match starts.
 *
 * @behavior Zeroes the animation speed of each player's character and stage prop and updates the
 *     prop matrices.
 */
void animStopImmediately(void) {
    int count = frontmpg_numplayers;
    int player = 0;
    for (; player < count; player++) {
        FrontAnimOb *ob = ANIM_OB(chrprops[player]);
        CharProp *stage = stageprop[player];
        ob->speed = 0;
        if (stage) {
            FrontAnimOb *stageOb = ANIM_OB(stage);
            int mode = ob->state->mode;
            float frame = 1.0919894f;
            stageOb->speed = 0;
            if (!mode) {
                frame = 1.05f;
            }
            calPropMatrices((ObInstance *)stageOb, frame);
            count = frontmpg_numplayers;
        }
    }
}
#ifdef VERSION_US_1_1
#define FRAME0 9.1666669846f
#define FRAME1 9.6166667938f
#define FRAME2 10.1166667938f
#define FRAME3 10.7833337784f
#define FRAME4 11.1333341599f
#define FRAME5 11.4500007629f
#define FRAME6 11.7666673660f
#define FRAME7 12.0833339691f
#define FRAME8 12.4000005722f
#define FRAME9 13.0333337784f
#else
#define FRAME0 9.1668491364f
#define FRAME1 9.6168584824f
#define FRAME2 10.1168680191f
#define FRAME3 10.7835483551f
#define FRAME4 11.1335554123f
#define FRAME5 11.4502286911f
#define FRAME6 11.7669010162f
#define FRAME7 12.0835742950f
#define FRAME8 12.4002475739f
#define FRAME9 13.0335931778f
#endif
int curAnim(CharProp *, int);
int curAnimComplete(ObInstance *);
void setAnim(CharProp *, int, float, float);
void propSetAttached(CharProp *, ObInstance *, int, int);
int soundDelayStartEx(int, int, int, int);
float sqrtf(float);
#define SLOT front->activePlayer
#define ANIM(n) fe_animation_list[id][n]
#define PROP(n) fe_propanim[ANIM(4) - 1][n]
#define NEWPROP(n) ((CharProp *)propNew(n, 0, 0, 0, 0))
#define POSITION()                                                                                      \
    {                                                                                                   \
        p->pos[0] = stage[SLOT]->pos[0];                                                                     \
        p->pos[1] = stage[SLOT]->pos[1];                                                                     \
        p->pos[2] = stage[SLOT]->pos[2];                                                                     \
        tlhAdjustChrPosition(p);                                                                        \
    }
#define ATTACH(g, n)                                                                                    \
    {                                                                                                   \
        g[SLOT]->poolIndex = SLOT;                                                                         \
        obInstSetAnim(g[SLOT]->ob, 1, 0.0f);                                                            \
        g[SLOT]->room = p->room;                                                                      \
        propSetAttached(g[SLOT], p->ob, ANIM_OB(p)->parts[8 - n], n);                                        \
        g[SLOT]->room = p->room;                                                                      \
    }
/**
 * Acts out the preview performance of the current player's character.
 *
 * @behavior Undoes the slide offset, then on character pages plays idle or confirmed animations,
 *     spawns and removes weapons and props, flashes muzzles and starts the acting sound.
 * @param page Page being ticked. Other pages only get the offset removed.
 * @invariant The player's preview character and stage MUST exist.
 */
void animTick(PageInfo *page) {
    CharProp *p = chrprops[SLOT];
    int id = ((CnChr *)p->door)->type;
    int a, b;
    p->timer = 0;
    p->pos[0] -= fxStageOffset[SLOT];
    stage[SLOT]->pos[0] -= fxStageOffset[SLOT];
    if (stageprop[SLOT])
        stageprop[SLOT]->pos[0] -= fxStageOffset[SLOT];
    if (id == 29 && gun[SLOT])
        gun[SLOT]->pos[0] = stage[SLOT]->pos[0];
    p->timer = 0;
    if ((void *)page->def != &characterselect_page && (void *)page->def != &chrplayer_page &&
        (void *)page->def != &storychrsel_page && (void *)page->def != &storychr_page && (void *)page->def != &challengechr_page)
        return;
    switch (state[SLOT]) {
    case 6:
        if (stageprop[SLOT]) {
            ANIM_OB(stageprop[SLOT])->speed = 0;
            if (!ANIM_OB(chrprops[SLOT])->state->mode)
                calPropMatrices(stageprop[SLOT]->ob, 1.05f);
            else
                calPropMatrices(stageprop[SLOT]->ob, 1.0919894f);
        }
        break;
    case 2: {
        float x = p->pos[0] - stage[SLOT]->pos[0];
        float y = p->pos[1] - stage[SLOT]->pos[1];
        float z = p->pos[2] - stage[SLOT]->pos[2];
        float distance = sqrtf(x * x + y * y + z * z);
        if (!curAnim(p, ANIM(0)) || (ANIM(0) == 524 && ANIM_OB(p)->speed > 0) ||
            (ANIM(0) == 525 && ANIM_OB(p)->speed > 0) || (ANIM(0) == ANIM(2) && distance > 0.5f)) {
            if (ANIM(0) == 524 || ANIM(0) == 525)
                setAnim(p, ANIM(0), 0, 0);
            else if (id == 29)
                setAnim(p, ANIM(0), 0, 0.55f);
            else
                setAnim(p, ANIM(0), 0, 1);
            {
                int slot = SLOT;
                p->flags10 |= 0x1000000;
                p->pos[0] = stage[slot]->pos[0];
                p->pos[1] = stage[slot]->pos[1];
                p->pos[2] = stage[slot]->pos[2];
                tlhAdjustChrPosition(p);
            }
        }
        if (!gun[SLOT] && ANIM(3) == 1) {
            if (id == 13)
                gun[SLOT] = NEWPROP(379);
            else if (id == 1)
                gun[SLOT] = NEWPROP(360);
            else if (id == 31 || id == 40)
                gun[SLOT] = NEWPROP(370);
            else if (ANIM(1) == 473)
                gun[SLOT] = NEWPROP(367);
            else if (id == 29)
                gun[SLOT] = (CharProp *)propNew(165, stage[SLOT]->pos[0], -1, 1.9f, 180);
            else if (id == 6)
                gun[SLOT] = NEWPROP(366);
            else
                gun[SLOT] = NEWPROP(361);
            gun[SLOT]->poolIndex = SLOT;
            gun[SLOT]->room = p->room;
            if (id != 29)
                propSetAttached(gun[SLOT], p->ob, ANIM_OB(p)->parts[7], 1);
            gun[SLOT]->room = p->room;
            gundrawflag[SLOT] = 0;
        }
        animplayed[SLOT][id] = 0;
        if (gun[SLOT] && ANIM(3) == 2) {
            propDelete(gun[SLOT]);
            gun[SLOT] = 0;
            gundrawflag[SLOT] = 0;
            if (gun2[SLOT]) {
                propDelete(gun2[SLOT]);
                gun2[SLOT] = 0;
                gundrawflag2[SLOT] = 0;
            }
        }
        if (stageprop[SLOT] && ANIM_OB(stageprop[SLOT])->anim != PROP(1)) {
            propDelete(stageprop[SLOT]);
            stageprop[SLOT] = 0;
            propdrawflag[SLOT] = 0;
        }
        if (!stageprop[SLOT] && ANIM(3) == 4 && PROP(1) != -1) {
            stageprop[SLOT] = (CharProp *)propNew(PROP(0), p->pos[0], p->pos[1], p->pos[2], 180);
            stageprop[SLOT]->poolIndex = SLOT;
            obInstSetAnim(stageprop[SLOT]->ob, PROP(1), 1);
            stageprop[SLOT]->flags10 |= 0x1000000;
            propdrawflag[SLOT] = 0;
        } else if (stageprop[SLOT] && propdrawflag[SLOT]) {
            if (!ANIM_OB(p)->state->mode)
                calPropMatrices(stageprop[SLOT]->ob, 1.05f);
            else
                calPropMatrices(stageprop[SLOT]->ob, 1.0919894f);
        }
        break;
    }
    case 3:
    case 4:
    case 5:
        if (ANIM(4) && !stageprop[SLOT]) {
            stageprop[SLOT] = (CharProp *)propNew(PROP(0), p->pos[0], p->pos[1], p->pos[2], 180);
            stageprop[SLOT]->poolIndex = SLOT;
            obInstSetAnim(stageprop[SLOT]->ob, PROP(2), 1);
            stageprop[SLOT]->flags10 |= 0x1000000;
            propdrawflag[SLOT] = 0;
        } else if (ANIM(4) && stageprop[SLOT]) {
            if (ANIM_OB(p)->anim != PROP(2) && !animplayed[SLOT][id] && PROP(2) != -1) {
                obInstSetAnim(stageprop[SLOT]->ob, PROP(2), 1);
                propdrawflag[SLOT] = 0;
            }
            if (!ANIM_OB(p)->state->mode)
                calPropMatrices(stageprop[SLOT]->ob, 1.05f);
            else
                calPropMatrices(stageprop[SLOT]->ob, 1.0919894f);
        }
        if (curAnim(p, ANIM(0)) && (!curAnim(p, ANIM(1)) || ANIM_OB(p)->speed == 0) &&
            !animplayed[SLOT][id]) {
            int sound;
            s16 *sounds = chrs[id].sounds;
            sound = sounds[24];
            animplayed[SLOT][id] = 1;
            if (id == 29)
                setAnim(p, ANIM(1), 0, 0.55f);
            else
                setAnim(p, ANIM(1), 0, 1);
            POSITION();
            if (stageprop[SLOT]) {
                stageprop[SLOT]->pos[0] = p->pos[0];
                stageprop[SLOT]->pos[1] = p->pos[1];
                stageprop[SLOT]->pos[2] = p->pos[2];
                ANIM_OB(stageprop[SLOT])->frame = 0;
            }
            if (sound && actingsound[SLOT] < 0)
                actingsound[SLOT] = soundDelayStartEx(sound, 0, 0, 1);
        }
        if (!gun[SLOT] && ANIM(3) == 2) {
            if (ANIM(0) == 675) {
                gun[SLOT] = NEWPROP(381);
                ATTACH(gun, 1);
                gun2[SLOT] = NEWPROP(381);
                ATTACH(gun2, 2);
            } else {
                gun[SLOT] = NEWPROP(370);
                ATTACH(gun, 1);
            }
        }
        break;
    }
    if (gun[SLOT] || stageprop[SLOT]) {
        a = 0;
        b = 0;
        if (state[SLOT] >= 3 && state[SLOT] <= 5 && curAnim(p, ANIM(1))) {
            if (ANIM(1) == 695) {
                if (ANIM_OB(p)->frame >= 0.7f && ANIM_OB(p)->frame < 1.7f)
                    a = (int)tickframenum % 6 == 0;
            } else if (ANIM(1) == 674) {
                if (ANIM_OB(p)->frame >= FRAME0 && ANIM_OB(p)->frame < FRAME1)
                    a = !(tickframenum % 4);
                if (ANIM_OB(p)->frame >= FRAME2 && ANIM_OB(p)->frame < FRAME3)
                    a = !(tickframenum % 4);
                if (ANIM_OB(p)->frame >= FRAME4 && ANIM_OB(p)->frame < FRAME5)
                    a = !(tickframenum % 4);
                if (ANIM_OB(p)->frame >= FRAME6 && ANIM_OB(p)->frame < FRAME7)
                    a = !(tickframenum % 4);
                if (ANIM_OB(p)->frame >= FRAME8 && ANIM_OB(p)->frame < FRAME9)
                    a = !(tickframenum % 4);
            } else if (ANIM(1) == 667 && ANIM_OB(p)->frame >= 3.5f && ANIM_OB(p)->frame < 5.4f) {
                a = (int)tickframenum % 10 == 0;
                b = (int)tickframenum % 10 == 5;
            }
        }
        if (gun[SLOT]) {
            if (a)
                gun[SLOT]->ob->flags |= 1;
            else
                gun[SLOT]->ob->flags &= ~1;
        }
        if (gun2[SLOT]) {
            if (b)
                gun2[SLOT]->ob->flags |= 1;
            else
                gun2[SLOT]->ob->flags &= ~1;
        }
        if (ANIM(3) == 2 || ANIM(3) == 3) {
            if (curAnim(p, ANIM(1))) {
                if (ANIM_OB(p)->frame >= animRightTag[ANIM_OB(p)->anim] / 60.0f) {
                    if (ANIM(0) == 649 && ANIM_OB(p)->frame >= 5.983333f) {
                        propDelete(stageprop[SLOT]);
                        stageprop[SLOT] = 0;
                        propdrawflag[SLOT] = 0;
                    } else if (ANIM(3) == 2) {
                        gun[SLOT]->flags10 |= 0x1000000;
                        gundrawflag[SLOT] = 1;
                        if (gun2[SLOT] && ANIM_OB(p)->frame >= 2) {
                            gun2[SLOT]->flags10 |= 0x1000000;
                            gundrawflag2[SLOT] = 1;
                        }
                    } else if (!(stageprop[SLOT]->flags10 & 0x1000000)) {
                        if (!(stageprop[SLOT]->flags10 & 256)) {
                            stageprop[SLOT]->flags10 |= 0x1000000;
                            propdrawflag[SLOT] = 0;
                        }
                    } else {
                        stageprop[SLOT]->flags10 |= 0x1000000;
                        propdrawflag[SLOT] = 1;
                    }
                } else {
                    gundrawflag[SLOT] = 0;
                    gundrawflag2[SLOT] = 0;
                    propdrawflag[SLOT] = 0;
                }
            }
        } else if (ANIM(3) == 1) {
            gundrawflag[SLOT] = 1;
            gundrawflag2[SLOT] = 1;
        } else {
            gundrawflag[SLOT] = 0;
            gundrawflag2[SLOT] = 0;
            propdrawflag[SLOT] = 0;
        }
    }
    if (curAnim(p, ANIM(1)) && curAnimComplete(p->ob)) {
        if (ANIM(2) != -1) {
            setAnim(p, ANIM(2), 0, 1);
            if (stageprop[SLOT] && ANIM(0) == ANIM(2) && PROP(1) != -1)
                obInstSetAnim(stageprop[SLOT]->ob, PROP(1), 1);
        } else
            propdrawflag[SLOT] = 0;
        if (ANIM_OB(p)->anim != PROP(3) && (ANIM(3) == 3 || ANIM(3) == 4) && PROP(3) != -1) {
            obInstSetAnim(stageprop[SLOT]->ob, PROP(3), 1);
            propdrawflag[SLOT] = 0;
        }
    }
    if (ANIM(3) == 4 && stageprop[SLOT]) {
        stageprop[SLOT]->flags10 |= 0x1000000;
        propdrawflag[SLOT] = 1;
    }
}
/*
 * Small initialized data: list cursors, the demo counter and the short menu strings, in memory order.
 */
/* US 1.1 keeps most menu strings here by name. The data tables reach some of them only by address. */
#ifdef VERSION_US_1_1
char s_kills[8] __attribute__((section(".sdata"))) = "Kills";
char signonLoadingText[8] __attribute__((section(".sdata"))) = "Loading";
char deletePrompt[8] __attribute__((section(".sdata"))) = "^2 OK";
char savingTitle[8] __attribute__((section(".sdata"))) = "Saving";
int gunzlistrowtop __attribute__((section(".sdata"))) = 0;
int gunzlistrow __attribute__((section(".sdata"))) = 0;
char chrSetText168[8] __attribute__((section(".sdata"))) = "Exit";
char s_bots[8] __attribute__((section(".sdata"))) = "Bots";
char s_nobots[8] __attribute__((section(".sdata"))) = "No Bots";
char s_sound[8] __attribute__((section(".sdata"))) = "Sound";
char s_music[8] __attribute__((section(".sdata"))) = "Music";
char s_back_cancel[8] __attribute__((section(".sdata"))) = "^3 Back";
char goodieContinueText[8] __attribute__((section(".sdata"))) = "^2 Ok";
char s_back[8] __attribute__((section(".sdata"))) = "Back";
char s_go[8] __attribute__((section(".sdata"))) = "GO!";
char s_bot_set[8] __attribute__((section(".sdata"))) = "Bot Set";
char optionsTitle[8] __attribute__((section(".sdata"))) = "Options";
char optionsEdit[8] __attribute__((section(".sdata"))) = "^2 Edit";
char optionsMinutes[8] __attribute__((section(".sdata"))) = "mins";
char optionsPoints[8] __attribute__((section(".sdata"))) = "points";
int firstmap __attribute__((section(".sdata"))) = 0;
char arcadeOptionsTitle[8] __attribute__((section(".sdata"))) = "ARCADE";
char s_hard[8] __attribute__((section(".sdata"))) = "HARD";
char s_normal[8] __attribute__((section(".sdata"))) = "NORMAL";
char s_easy[8] __attribute__((section(".sdata"))) = "EASY";
char noScore[8] __attribute__((section(".sdata"))) = "--";
char s_story[8] __attribute__((section(".sdata"))) = "STORY";
char scoreLabel[8] __attribute__((section(".sdata"))) = "Best:";
char s_page[8] __attribute__((section(".sdata"))) = "Page";
char s_player[8] __attribute__((section(".sdata"))) = "Player";
char noLevel[8] __attribute__((section(".sdata"))) = "None";
char noTime[8] __attribute__((section(".sdata"))) = "No time";
char countFmt[8] __attribute__((section(".sdata"))) = "%d";
char percentFmt[8] __attribute__((section(".sdata"))) = "%d$";
char noGun[8] __attribute__((section(".sdata"))) = "Unarmed";
char fractionFmt[8] __attribute__((section(".sdata"))) = "%.2f$";
char statsType0[8] __attribute__((section(".sdata"))) = "Overall";
char statsType1[8] __attribute__((section(".sdata"))) = "Story";
char statsType2[8] __attribute__((section(".sdata"))) = "Arcade";
char statsCat0[8] __attribute__((section(".sdata"))) = "1";
char statsCat1[8] __attribute__((section(".sdata"))) = "2";
char signonTitle[8] __attribute__((section(".sdata"))) = "Sign On";
char s_4up[8] __attribute__((section(".sdata"))) = "4up";
char s_3up[8] __attribute__((section(".sdata"))) = "3up";
char s_2up[8] __attribute__((section(".sdata"))) = "2up";
char s_1up[4] __attribute__((section(".sdata"))) = "1up";
u8 curdemo __attribute__((section(".sdata"))) = 1;
char customWeaponLabel[8] __attribute__((section(".sdata"))) = "Custom";
#else
int gunzlistrowtop __attribute__((section(".sdata"))) = 0;
int gunzlistrow __attribute__((section(".sdata"))) = 0;
int firstmap __attribute__((section(".sdata"))) = 0;
char mapSlotFmt[8] __attribute__((section(".sdata"))) = "%s %s";
char timeFmt[8] __attribute__((section(".sdata"))) = " %d %s";
char countFmt[8] __attribute__((section(".sdata"))) = "%d";
char percentFmt[8] __attribute__((section(".sdata"))) = "%d$";
char fractionFmt[8] __attribute__((section(".sdata"))) = "%.2f$";
char milesFmt[8] __attribute__((section(".sdata"))) = "%.2f %s";
char speedFmt[8] __attribute__((section(".sdata"))) = "%.1f %s";
char statsCat0[8] __attribute__((section(".sdata"))) = "1";
char statsCat1[8] __attribute__((section(".sdata"))) = "2";
char customSetFormat[6] __attribute__((section(".sdata"))) = "%s %d";
u8 curdemo __attribute__((section(".sdata"))) = 1;
#endif

/*
 * Zero filled state of this unit, in memory order. It stands after the functions so that the code is
 * compiled against the plain declarations of front_mpg.h.
 */

/* Player count, per player menu step and the menu depth. */
int frontmpg_numplayers __attribute__((section(".sbss"))) = 0;
u8 state[4] __attribute__((section(".sbss"))) = {0};
int mtreepos __attribute__((section(".sbss"))) = 0;
u16 tofocus[4] __attribute__((section(".sbss"))) = {0};

/* Sign on screen and memory card sequences. */
int so_player __attribute__((section(".sbss"))) = 0;
void *signon_buf __attribute__((section(".sbss"))) = 0;
u8 signonload __attribute__((section(".sbss"))) = 0;
int signonloadfileid __attribute__((section(".sbss"))) = 0;
u8 signondelete __attribute__((section(".sbss"))) = 0;
u8 signontodelete __attribute__((section(".sbss"))) = 0;
u8 signonsave __attribute__((section(".sbss"))) = 0;
u8 soupstate __attribute__((section(".sbss"))) = 0;

/* Weapon and character list cursors. */
int gunzlistnum __attribute__((section(".sbss"))) = 0;
int chrlistnum __attribute__((section(".sbss"))) = 0;
int chrmovefromrow __attribute__((section(".sbss"))) = 0;
int chrmovefromcol __attribute__((section(".sbss"))) = 0;
int chrgridrow __attribute__((section(".sbss"))) = 0;
int chrgridcol __attribute__((section(".sbss"))) = 0;
int chrlistrowtop __attribute__((section(".sbss"))) = 0;
int chrlistrow __attribute__((section(".sbss"))) = 0;
int chrgridfirstcol __attribute__((section(".sbss"))) = 0;
int chrselflags __attribute__((section(".sbss"))) = 0;

/* Map file browser. */
int numdispfiles __attribute__((section(".sbss"))) = 0;
u8 mfstate __attribute__((section(".sbss"))) = 0;
unsigned int entrynum __attribute__((section(".sbss"))) = 0;
int curmapentry __attribute__((section(".sbss"))) = 0;

/* Remembered focus, sign on messages and zoom progress. */
u16 lastfocus[4] __attribute__((section(".sbss"))) = {0};
u8 signontobedeleted[4] __attribute__((section(".sbss"))) = {0};
u8 signonmessage __attribute__((section(".sbss"))) = 0;
int sozoomframes __attribute__((section(".sbss"))) = 0;
int sozoomstarted __attribute__((section(".sbss"))) = 0;

/* Unlock reward page. */
int goodies_cheats __attribute__((section(".sbss"))) = 0;
int goodies_levels __attribute__((section(".sbss"))) = 0;
int goodies_botsets __attribute__((section(".sbss"))) = 0;
u8 goodies_misc __attribute__((section(".sbss"))) = 0;
int goodiemsgtimer __attribute__((section(".sbss"))) = 0;
char *goodiemsg __attribute__((section(".sbss"))) = 0;

/* Dialog text buffers. */
char sDialogTitle[256] __attribute__((section(".bss"))) = {0};
char sDialogMessage[256] __attribute__((section(".bss"))) = {0};

/* Three short text rows. */
#ifdef VERSION_US_1_1
char txt[3][9] __attribute__((section(".bss"))) = {{0}};
#else
char txt[3][32] __attribute__((section(".bss"))) = {{0}};
#endif

/* Menu state shared by the pages. */
int animplayed[4][80] __attribute__((section(".bss"))) = {0};
MpgState mpg __attribute__((section(".bss"))) = {0};
CharProp *chrprops[4] __attribute__((section(".bss"))) = {0};

/* Character preview effects, one entry per player. */
float fxStageScalar[4] __attribute__((section(".bss"))) = {0};
float fxStageOffset[4] __attribute__((section(".bss"))) = {0};
int fxStageDirection[4] __attribute__((section(".bss"))) = {0};
float fxStageSpeed[4] __attribute__((section(".bss"))) = {0};
int fxCurChr[4] __attribute__((section(".bss"))) = {0};
int fxNewChr[4] __attribute__((section(".bss"))) = {0};
int fxSelect[4] __attribute__((section(".bss"))) = {0};
int fxCameraFlash[4] __attribute__((section(".bss"))) = {0};
float fxCameraFlashScalar[4] __attribute__((section(".bss"))) = {0};
int fxStageSkip[4] __attribute__((section(".bss"))) = {0};
float fxStageAlt[4] __attribute__((section(".bss"))) = {0};
int actingsound[4] __attribute__((section(".bss"))) = {0};

/* Menu history, dialogs, lists and settings. */
MTreeEntry mtree[16] __attribute__((section(".bss"))) = {0};
char mtreetitle[256] __attribute__((section(".bss"))) = {0};
SplitMsg splitmsgs[4] __attribute__((section(".bss"))) = {0};
GameParams gameparms __attribute__((section(".bss"))) = {0};
StatsDisplay disp_wpsets[11] __attribute__((section(".bss"))) = {0};
StatsDisplay disp_chrset[12] __attribute__((section(".bss"))) = {0};
MsgBox msgboxes[4] __attribute__((section(".bss"))) = {0};
int gunzlist[34] __attribute__((section(".bss"))) = {0};
ChrSelSlot chrsel[10] __attribute__((section(".bss"))) = {0};
signed char custombotsets[3][10] __attribute__((section(".bss"))) = {0};
int chrlist[80] __attribute__((section(".bss"))) = {0};
int playerteams[4] __attribute__((section(".bss"))) = {0};
GmOptions gmoptions[8] __attribute__((section(".bss"))) = {0};
GameVarUnits gv_cheats[15] __attribute__((section(".bss"))) = {0};

/* Map file list. */
#ifdef VERSION_US_1_1
char titletop[32] __attribute__((section(".bss"))) = {0};
#else
char titletop[64] __attribute__((section(".bss"))) = {0};
#endif
char dispfiles[10][34] __attribute__((section(".bss"))) = {0};
MapEntry entryinfo __attribute__((section(".bss"))) = {0};

/* Statistics page rows. */
StatsDisplay disp_statsplayer[5] __attribute__((section(".bss"))) = {0};
StatsDisplay disp_statstype[5] __attribute__((section(".bss"))) = {0};
StatsDisplay disp_statscat[3] __attribute__((section(".bss"))) = {0};

/* Sign on names, zoom rectangle and unlock lists. */
u8 buftest[128] __attribute__((section(".bss"))) = {0};
unsigned char plrnewname[4][30] __attribute__((section(".bss"))) = {0};
u8 signonids[144] __attribute__((section(".bss"))) = {0};
int sozoomfrom[4] __attribute__((section(".bss"))) = {0};
u32 goodies_availablechrs[3] __attribute__((section(".bss"))) = {0};
u32 goodies_playablechrs[3] __attribute__((section(".bss"))) = {0};

/*
 * The menu data of this unit, in memory order. A label is a language string id, or the string itself
 * in us-1.1, which has no language table. BY_REGION picks the screen row of the NTSC or PAL layout.
 */
#ifdef VERSION_US_1_1
#define MENU_TEXT(id, text) (text)
#define MENU_VALUE(id, text) ((int)(text))
#else
#define MENU_TEXT(id, text) ((void *)(id))
#define MENU_VALUE(id, text) (id)
#endif
#ifdef VERSION_EU
#define BY_REGION(ntsc, pal) (pal)
#else
#define BY_REGION(ntsc, pal) (ntsc)
#endif

/**
 * Animation numbers of each character select animation set, five per row.
 */
int fe_animation_list[80][5] __attribute__((section(".data"))) = {
    { 649, 627, 649, 3, 5 },
    { 693, 691, 692, 1, 0 },
    { 652, 631, -1, 3, 6 },
    { 681, 674, 687, 2, 0 },
    { 703, 701, 702, 0, 0 },
    { 676, 669, 684, 4, 2 },
    { 653, 633, -1, 1, 0 },
    { 710, 713, -1, 3, 9 },
    { 658, 666, 665, 0, 0 },
    { 679, 672, 685, 4, 4 },
    { 654, 634, 654, 0, 0 },
    { 707, 714, 708, 0, 0 },
    { 651, 629, 663, 3, 1 },
    { 697, 695, 696, 1, 0 },
    { 706, 704, 705, 0, 0 },
    { 700, 698, 699, 0, 0 },
    { 644, 638, -1, 0, 0 },
    { 677, 670, 677, 4, 3 },
    { 650, 625, 650, 0, 0 },
    { 650, 625, 650, 0, 0 },
    { 645, 622, 661, 0, 0 },
    { 690, 688, 689, 0, 0 },
    { 657, 637, -1, 0, 0 },
    { 700, 698, 699, 0, 0 },
    { 657, 637, -1, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 681, 674, 687, 2, 0 },
    { 652, 631, -1, 3, 6 },
    { 652, 631, -1, 3, 6 },
    { 655, 635, 656, 1, 0 },
    { 617, 473, 474, 1, 0 },
    { 476, 475, 617, 0, 0 },
    { 617, 479, 617, 0, 0 },
    { 646, 623, 662, 0, 0 },
    { 646, 623, 662, 0, 0 },
    { 617, 479, 617, 0, 0 },
    { 617, 636, 644, 0, 0 },
    { 617, 479, 617, 0, 0 },
    { 617, 479, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 518, 526, -1, 0, 0 },
    { 524, 524, 518, 0, 0 },
    { 525, 525, 518, 0, 0 },
    { 524, 524, 518, 0, 0 },
    { 518, 642, 644, 0, 0 },
    { 659, 640, -1, 4, 8 },
    { 518, 526, -1, 0, 0 },
    { 648, 626, 648, 0, 0 },
    { 617, 636, 644, 0, 0 },
    { 617, 473, 474, 1, 0 },
    { 703, 701, 702, 0, 0 },
    { 653, 633, -1, 1, 0 },
    { 706, 704, 705, 0, 0 },
    { 697, 695, 696, 1, 0 },
    { 709, 668, 683, 0, 0 },
    { 647, 624, 647, 0, 0 },
    { 644, 638, -1, 0, 0 },
    { 647, 624, 647, 0, 0 },
    { 675, 667, 682, 2, 0 },
    { 617, 617, 617, 0, 0 },
    { 518, 526, -1, 0, 0 },
    { 518, 642, 644, 0, 0 },
    { 652, 631, -1, 3, 6 },
    { 621, 620, -1, 0, 0 },
    { 518, 642, 644, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 556, 554, 556, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 556, 553, 556, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 },
    { 617, 617, 617, 0, 0 }
};
/**
 * Prop number followed by the three animations played while a character holds it.
 */
int fe_propanim[9][4] __attribute__((section(".data"))) = {
    { 159, -1, 630, 664 },
    { 160, -1, 694, 711 },
    { 161, 678, 671, 678 },
    { 162, 680, 673, 686 },
    { 163, -1, 628, -1 },
    { 164, -1, 632, -1 },
    { 166, -1, 639, -1 },
    { 167, 660, 641, -1 },
    { 168, -1, 712, -1 }
};
/**
 * Character numbers in the order the character select grid shows them.
 */
u8 characterorder[64] __attribute__((section(".data"))) = {
    12, 13, 0, 1, 4, 5, 14, 15, 2, 3, 6, 7, 10, 11, 16, 17,
    8, 9, 19, 26, 60, 61, 49, 46, 45, 47, 48, 40, 41, 64, 42, 44,
    43, 63, 28, 18, 50, 53, 51, 52, 62, 29, 55, 58, 56, 57, 27, 38,
    36, 35, 54, 37, 33, 30, 31, 34, 32, 20, 24, 21, 22, 23, 69, 71
};
/**
 * Right hand gun model of each player preview.
 */
CharProp *gun[4] __attribute__((section(".data"))) = { 0 };
/**
 * Left hand gun model of each player preview.
 */
CharProp *gun2[4] __attribute__((section(".data"))) = { 0 };
/**
 * Stage platform prop of each player preview.
 */
CharProp *stageprop[4] __attribute__((section(".data"))) = { 0 };
/**
 * Nonzero while the right hand gun of a player preview is drawn.
 */
int gundrawflag[4] __attribute__((section(".data"))) = { 0 };
/**
 * Nonzero while the left hand gun of a player preview is drawn.
 */
int gundrawflag2[4] __attribute__((section(".data"))) = { 0 };
/**
 * Nonzero while the stage prop of a player preview is drawn.
 */
int propdrawflag[4] __attribute__((section(".data"))) = { 0 };
/**
 * Preview stage of each player.
 */
FrontStage *stage[4] __attribute__((section(".data"))) = { 0 };
/**
 * Controller button mask that each prompt digit 1 to 4 stands for.
 */
int joybutton[4] __attribute__((section(".data"))) = { 0x20, 0x40, 0x10, 0x80 };
/**
 * Music on or off option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_playmusic __attribute__((section(".data"))) = {
    1, 0, 1, 0, disp_onoff, (void (*)(int *))musicVolumeOnChange, 0, 480, -64, 0
};
/**
 * Sound effects on or off option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_playsound __attribute__((section(".data"))) = { 1, 0, 1, 0, disp_onoff, 0, 0, 480, -64, 0 };
/**
 * Music volume option, read by the music code.
 * @note The record is a GameVarUnits; the words after val, its range and change handler, are the pad
 *     words of the MusicGameVar view the music code reads.
 */
MusicGameVar gv_musicvolume __attribute__((section(".data"))) = {
    16, { 0, 16, 1, 0, (int)musicVolumeOnChange, 0, 480, -64, 0 }
};
/**
 * Sound effects volume option.
 * @note The record is a GameVarUnits held as words because the sound code reads only word 0, the
 *     current volume.
 */
int gv_soundvolume[10] __attribute__((section(".data"))) = { 16, 0, 16, 1, 0, 0, 0, 480, -64, 0 };
/**
 * Screen adjust option, the horizontal display offset.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_dispx __attribute__((section(".data"))) = { 0, -64, 64, 1, 0, displayOffsetXOnChange, 0, 480, -64, 0 };
/**
 * Teamplay option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_teamplay __attribute__((section(".data"))) = { 1, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Friendly fire damage option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_friendfire __attribute__((section(".data"))) = { 1, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Use team starts option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_useteamstarts __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Bag carrier can shoot option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_bagshoot __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Display radar option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_dispradar __attribute__((section(".data"))) = { 1, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Time limit option, in minutes.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_timelimit __attribute__((section(".data"))) = { 0, 0, 120, 1, disp_none, 0, 0, 540, -160, 0 };
/**
 * Kill limit option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_killlimit __attribute__((section(".data"))) = { 0, 0, 0xf4240, 1, disp_none, 0, 0, 540, -160, 0 };
/**
 * Captions of the score method option.
 */
static GVDisp disp_scorem[3] __attribute__((section(".data"))) = {
    { 0, MENU_VALUE(132, s_kills_losses) },
    { 1, MENU_VALUE(133, s_kills) },
    { 0, 0 }
};
/**
 * Score method option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_scoremethod __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_scorem, 0, 0, 540, -160, 0 };
/**
 * Score limit option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_scorelimit __attribute__((section(".data"))) = { 0, 0, 0xf4240, 1, disp_none, 0, 0, 540, -160, 0 };
/**
 * One shot kill option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_oneshotkill __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Handicaps option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_handicaps __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Always start with gun option.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_spawngun __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_yesno, 0, 0, 540, -160, 0 };
/**
 * Weapon set choice.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_weaponset __attribute__((section(".data"))) = { 1, 0, 9, 0, disp_wpsets, 0, 0, 540, -256, 0 };
/**
 * Bot set choice.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_chrset __attribute__((section(".data"))) = { 0, 0, 10, 0, disp_chrset, 0, 0, 540, -256, 0 };
/**
 * Page that shows a player message box.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
static FrontMpgPageDef message_page __attribute__((section(".data"))) = {
    (FrontMpgPageFunc)messagePageTick, (FrontMpgPageFunc)messagePageDraw, 0, 0
};
/**
 * Gun numbers of the custom weapon set, up to five, with -1 marking an empty slot.
 */
int gunzpack[6] __attribute__((section(".data"))) = { -1, -1, -1, -1, -1, 0 };
/**
 * Header of the menu of the weapon set page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef weapons_menu __attribute__((section(".data"))) = { 4, 64, BY_REGION(32, 38) };
/**
 * Items of weapons_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0600[4] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x8000 },
    { MENU_TEXT(410, s_current_weapon_set), 0, 5, 2, 4, &gv_weaponset },
    { 0, 0xffc0, BY_REGION(162, 190), 5, 0x10 },
    { MENU_TEXT(168, chrSetText168), 0xffc0, BY_REGION(174, 202), 0x8000, 0x11, &arcadeoptions_page, { 101, 0, 0, 0 } }
};
/**
 * Weapon set page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef weapons_page __attribute__((section(".data"))) = { weaponsPageTick, weaponsPageDraw, 2, 0 };
/**
 * Header of the menu of the bot set page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrsets_menu __attribute__((section(".data"))) = { 5, 64, BY_REGION(32, 38) };
/**
 * Items of chrsets_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0500[5] __attribute__((section(".data"))) = {
    { MENU_TEXT(416, s_current_bot_set), 0, 0, 1, 4, &gv_chrset },
    { 0, 10, 15, 2, 0x8000 },
    { 0, 300, 15, 3, 0x8000 },
    { 0, 0xffc0, BY_REGION(162, 190), 4, 0x10 },
    { 0, 0xffc0, BY_REGION(174, 202), 0x8000, 0x11, &arcadeoptions_page, { 101, 0, 0, 0 } }
};
/**
 * Bot set page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef chrsets_page __attribute__((section(".data"))) = { chrsetsPageTick, chrsetsPageDraw, 1, 0 };
/**
 * Header of the menu of the audio and video options page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef audiovideo_menu __attribute__((section(".data"))) = { 6, 64, BY_REGION(32, 38) };
/**
 * Items of audiovideo_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i04b00[6] __attribute__((section(".data"))) = {
    { MENU_TEXT(174, s_music), 0, 0, 1, 4, &gv_playmusic, { 5, 2, 0, 0 } },
    { MENU_TEXT(175, s_music_volume), 0, BY_REGION(0, 1), 2, 0x2c, &gv_musicvolume, { 1, 3, 0, 0 } },
    { MENU_TEXT(176, s_sound), 0, BY_REGION(0, 1), 3, 0x24, &gv_playsound, { 2, 4, 0, 0 } },
    { MENU_TEXT(177, s_sound_volume), 0, BY_REGION(0, 1), 4, 0x2c, &gv_soundvolume, { 3, 5, 0, 0 } },
    { MENU_TEXT(179, s_screen_adjust), 0, BY_REGION(0, 1), 5, 0x24, &gv_dispx, { 4, 1, 0, 0 } },
    { MENU_TEXT(180, chrSetText168), 0, BY_REGION(174, 202), 0x8000, 1, &gametype_page }
};
/**
 * Audio and video options page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef audiovideo_page __attribute__((section(".data"))) = { audiovideoPageTick, audiovideoPageDraw, 1, 0 };
/**
 * Header of the menu of the ready prompt while others still choose.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrselect_ready_waiting __attribute__((section(".data"))) = { 2, 64, 0 };
/**
 * Items of chrselect_ready_waiting, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0903[2] __attribute__((section(".data"))) = {
    { MENU_TEXT(422, s_awaiting_other_players), 0xffc0, 0, 1, 0x10 },
    { MENU_TEXT(181, s_back_cancel), 0xffc0, 0, 2, 0x30 }
};
/**
 * Header of the menu of the ready prompt once everyone has chosen.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrselect_ready_go __attribute__((section(".data"))) = { 2, 64, 0 };
/**
 * Items of chrselect_ready_go, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0903b[2] __attribute__((section(".data"))) = {
    { MENU_TEXT(182, s_2_start_game), 0xffc0, 0, 1, 0x10 },
    { MENU_TEXT(183, s_back_cancel), 0xffc0, 0, 2, 0x30 }
};
/**
 * Header of the menu of the character select of the first player.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrselect_main_menu __attribute__((section(".data"))) = { 2, 0, 0 };
/**
 * Items of chrselect_main_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0901[2] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x10 },
    { MENU_TEXT(184, s_2_ok_3_back), 0, 10, 2, 0x30 }
};
/**
 * Header of the menu of the character select of the other players.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrselect_main_menu_p234 __attribute__((section(".data"))) = { 2, 0, 0 };
/**
 * Items of chrselect_main_menu_p234, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0901b[2] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x10 },
    { MENU_TEXT(185, goodieContinueText), 0, 8, 2, 0x30 }
};
/**
 * Header of the menu of the handicap choice in character select.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrselect_handicap_menu __attribute__((section(".data"))) = { 2, 0, 0 };
/**
 * Items of chrselect_handicap_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0905[2] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x10 },
    { MENU_TEXT(186, s_2_ok_3_back), 0, 10, 2, 0x30 }
};
/**
 * Header of the menu of the team choice in character select.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef chrselect_team_menu __attribute__((section(".data"))) = { 2, 0, 0 };
/**
 * Items of chrselect_team_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0904[2] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x10 },
    { MENU_TEXT(187, s_2_ok_3_back), 0, 10, 2, 0x30 }
};
/**
 * Per player pane of character select.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef chrplayer_page __attribute__((section(".data"))) = { chrplayerPageTick, chrplayerPageDraw, 1, 0 };
/**
 * Character select page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef characterselect_page __attribute__((section(".data"))) = {
    characterselectPageTick, characterselectPageDraw, 1, (FrontMpgPageFunc)characterselectPageDrawAfter
};
/**
 * Empty item used to clear unused option rows.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem null_menuitem __attribute__((section(".data"))) = { 0 };
/**
 * Header of the menu of the arcade options page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef arcadeoptions_menu __attribute__((section(".data"))) = { 16, 64, BY_REGION(32, 38) };
/**
 * Items of arcadeoptions_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0410[16] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x100 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { MENU_TEXT(188, s_weapon_set), 0, 666, 12, 0x104, &gv_weaponset, { 11, 13, 0, 0 } },
    { MENU_TEXT(189, s_bot_set), 0, 666, 13, 0x104, &gv_chrset, { 12, 14, 0, 0 } },
    { MENU_TEXT(190, s_go), 0, 666, 14, 0x100, 0, { 13, 2, 0, 0 } },
    { MENU_TEXT(191, s_back), 0, BY_REGION(174, 202), 0x8000, 1, &arcade_page },
    { 0, 100, BY_REGION(174, 202) }
};
/**
 * Option rows copied into the arcade options menu for Bag Tag.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem bagtag_menuitems[8] __attribute__((section(".data"))) = {
    { MENU_TEXT(192, s_time_limit), 32, BY_REGION(15, 18), 2, 4, &gv_timelimit },
    { MENU_TEXT(193, s_bag_carrier_can_shoot), 32, BY_REGION(0, 1), 3, 0x24, &gv_bagshoot },
    { MENU_TEXT(194, s_teamplay), 32, BY_REGION(0, 1), 4, 0x24, &gv_teamplay },
    { MENU_TEXT(195, s_use_team_starts), 32, BY_REGION(0, 1), 5, 0x24, &gv_useteamstarts },
    { MENU_TEXT(196, s_friendly_fire_damage), 32, BY_REGION(0, 1), 6, 0x24, &gv_friendfire },
    { MENU_TEXT(197, s_always_start_with_gun), 32, BY_REGION(0, 1), 7, 0x24, &gv_spawngun },
    { MENU_TEXT(198, s_display_radar), 32, BY_REGION(0, 1), 8, 0x24, &gv_dispradar },
    { MENU_TEXT(199, s_handicaps), 32, BY_REGION(0, 1), 9, 0x24, &gv_handicaps }
};
/**
 * Option rows copied into the arcade options menu for Capture The Bag.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem ctf_menuitems[6] __attribute__((section(".data"))) = {
    { MENU_TEXT(200, s_score_limit), 32, BY_REGION(15, 18), 2, 4, &gv_scorelimit },
    { MENU_TEXT(201, s_time_limit), 32, BY_REGION(0, 1), 3, 0x24, &gv_timelimit },
    { MENU_TEXT(202, s_friendly_fire_damage), 32, BY_REGION(0, 1), 4, 0x24, &gv_friendfire },
    { MENU_TEXT(203, s_always_start_with_gun), 32, BY_REGION(0, 1), 5, 0x24, &gv_spawngun },
    { MENU_TEXT(204, s_display_radar), 32, BY_REGION(0, 1), 6, 0x24, &gv_dispradar },
    { MENU_TEXT(205, s_handicaps), 32, BY_REGION(0, 1), 7, 0x24, &gv_handicaps }
};
/**
 * Option rows copied into the arcade options menu for Deathmatch.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem deathmatch_menuitems[10] __attribute__((section(".data"))) = {
    { MENU_TEXT(206, s_score_limit), 32, BY_REGION(15, 18), 2, 4, &gv_killlimit },
    { MENU_TEXT(207, s_score_method), 32, BY_REGION(0, 1), 3, 0x24, &gv_scoremethod },
    { MENU_TEXT(208, s_time_limit), 32, BY_REGION(0, 1), 4, 0x24, &gv_timelimit },
    { MENU_TEXT(209, s_teamplay), 32, BY_REGION(0, 1), 5, 0x24, &gv_teamplay },
    { MENU_TEXT(210, s_use_team_starts), 32, BY_REGION(0, 1), 6, 0x24, &gv_useteamstarts },
    { MENU_TEXT(211, s_friendly_fire_damage), 32, BY_REGION(0, 1), 7, 0x24, &gv_friendfire },
    { MENU_TEXT(212, s_always_start_with_gun), 32, BY_REGION(0, 1), 8, 0x24, &gv_spawngun },
    { MENU_TEXT(213, s_display_radar), 32, BY_REGION(0, 1), 9, 0x24, &gv_dispradar },
    { MENU_TEXT(214, s_one_shot_kill), 32, BY_REGION(0, 1), 10, 0x24, &gv_oneshotkill },
    { MENU_TEXT(215, s_handicaps), 32, BY_REGION(0, 1), 11, 0x24, &gv_handicaps }
};
/**
 * Option rows copied into the arcade options menu for Escort.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem escort_menuitems[4] __attribute__((section(".data"))) = {
    { MENU_TEXT(216, s_friendly_fire_damage), 32, BY_REGION(15, 18), 2, 4, &gv_friendfire },
    { MENU_TEXT(217, s_always_start_with_gun), 32, BY_REGION(0, 1), 3, 0x24, &gv_spawngun },
    { MENU_TEXT(218, s_display_radar), 32, BY_REGION(0, 1), 4, 0x24, &gv_dispradar },
    { MENU_TEXT(219, s_handicaps), 32, BY_REGION(0, 1), 5, 0x24, &gv_handicaps }
};
/**
 * Option rows copied into the arcade options menu for Knockout.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem knockout_menuitems[6] __attribute__((section(".data"))) = {
    { MENU_TEXT(220, s_score_limit), 32, BY_REGION(15, 18), 2, 4, &gv_scorelimit },
    { MENU_TEXT(221, s_time_limit), 32, BY_REGION(0, 1), 3, 0x24, &gv_timelimit },
    { MENU_TEXT(222, s_friendly_fire_damage), 32, BY_REGION(0, 1), 4, 0x24, &gv_friendfire },
    { MENU_TEXT(223, s_always_start_with_gun), 32, BY_REGION(0, 1), 5, 0x24, &gv_spawngun },
    { MENU_TEXT(224, s_display_radar), 32, BY_REGION(0, 1), 6, 0x24, &gv_dispradar },
    { MENU_TEXT(225, s_handicaps), 32, BY_REGION(0, 1), 7, 0x24, &gv_handicaps }
};
/**
 * Option rows copied into the arcade options menu for Last Stand.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem laststand_menuitems[3] __attribute__((section(".data"))) = {
    { MENU_TEXT(226, s_friendly_fire_damage), 32, BY_REGION(15, 18), 2, 4, &gv_friendfire },
    { MENU_TEXT(227, s_display_radar), 32, BY_REGION(0, 1), 3, 0x24, &gv_dispradar },
    { MENU_TEXT(228, s_handicaps), 32, BY_REGION(0, 1), 4, 0x24, &gv_handicaps }
};
/**
 * Arcade and multiplayer options page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef arcadeoptions_page __attribute__((section(".data"))) = {
    arcadeoptionsPageTick, arcadeoptionsPageDraw, 14, 0
};
/**
 * On or off option shared by the rows of the cheats list.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
GameVarUnits gv_cheat __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_onoff, cheatOnChange, 0, 540, 0, 0 };
/**
 * Header of the scrolling cheats list.
 * @behavior Its rows follow it directly; page ticks update the counts and draw code reads the
 *     position.
 */
CheatList cheats_list __attribute__((section(".data"))) = { 0, 0xfd66, 96, BY_REGION(38, 44) };
/**
 * Rows of cheats_list, filled from the unlocked cheats.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem cheats_mi[15] __attribute__((section(".data"))) = { { 0 } };
/**
 * Header of the menu of the cheats page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef cheats_menu __attribute__((section(".data"))) = { 2, 64, BY_REGION(32, 38) };
/**
 * Items of cheats_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i02000[2] __attribute__((section(".data"))) = {
    { 0, 0, 0, 0, 2, &cheats_list },
    { MENU_TEXT(232, s_back), 0, BY_REGION(174, 202), 0x8000, 1, &gametype_page }
};
/**
 * Cheats page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef cheats_page __attribute__((section(".data"))) = { cheatsPageTick, cheatsPageDraw, 0x3e8, 0 };
/**
 * Header of the menu of the map file browser.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef mapfile_menu __attribute__((section(".data"))) = { -666, 80, 40 };
/**
 * Items of mapfile_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem mfmi[14] __attribute__((section(".data"))) = { { 0 } };
/**
 * Title row of the map file browser.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_dirtop __attribute__((section(".data"))) = { titletop, 0, 0, 0, 0x100 };
/**
 * Row template of one saved map.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_dirfile __attribute__((section(".data"))) = { 0, 26 };
/**
 * Row shown when a card holds no maps.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_dirempty __attribute__((section(".data"))) = { MENU_TEXT(235, s_no_timesplitters_maps), 0, 40 };
/**
 * Back row of the map file browser.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_dirback __attribute__((section(".data"))) = {
    MENU_TEXT(489, s_3_exit_4_change_memory_card), 0, BY_REGION(140, 160)
};
/**
 * Page that loads a custom map for arcade mode.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef arcade_mmload_page __attribute__((section(".data"))) = {
    arcadeMmloadPageTick, arcadeMmloadPageDraw, 1, 0
};
/**
 * Level number of each arcade level choice, ending with the custom map entry.
 */
int arcadelevels[20] __attribute__((section(".data"))) = {
    26, 16, 21, 13, 14, 11, 2, 22,
    5, 15, 9, 17, 8, 18, 24, 10,
    27, 12, 100, 0
};
/**
 * Game mode number and map requirement bit of each arcade game mode choice.
 */
u8 gmtab[8][2] __attribute__((section(".data"))) = {
    { 3, 4 }, { 1, 1 }, { 2, 2 }, { 5, 16 }, { 4, 8 }, { 6, 32 }, { 0, 0 }, { 0, 0 }
};
/**
 * Tile set choice of a custom arcade map.
 * @behavior The options menu edits it through gvSetValue, which applies the range and runs the
 *     change handler.
 */
static GameVarUnits gv_tileset __attribute__((section(".data"))) = {
    0, 0, 4, 0, disp_tilesets, (void (*)(int *))tilesetOnChange, 0, 0, -176, 0
};
/**
 * Header of the menu of the arcade page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef arcade_menu1 __attribute__((section(".data"))) = { 11, 64, BY_REGION(32, 38) };
/**
 * Items of arcade_menu1, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0400[11] __attribute__((section(".data"))) = {
    { MENU_TEXT(248, s_tile_set), 0, 66, 1, 4, &gv_tileset, { 8, 3, 0, 0 } },
    { 0, 0, 80, 2, 0x100, 0, { 0, 3, 0, 0 } },
    { 0, 0, 0, 3, 0, 0, { 1, 4, 0, 0 } },
    { 0, 0, 0, 4, 0, 0, { 3, 5, 0, 0 } },
    { 0, 0, 0, 5, 0, 0, { 4, 6, 0, 0 } },
    { 0, 0, 0, 6, 0, 0, { 5, 7, 0, 0 } },
    { 0, 0, 0, 7, 0, 0, { 6, 8, 0, 0 } },
    { 0, 0, 0, 8, 0, 0, { 7, 1, 0, 0 } },
    { MENU_TEXT(249, s_back), 0, BY_REGION(174, 202), 0x8000, 1, &gametype_page },
    { 0, 100, BY_REGION(174, 202) },
    { 0, 256, BY_REGION(174, 202) }
};
/**
 * Arcade mode page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef arcade_page __attribute__((section(".data"))) = { arcadePageTick, arcadePageDraw, 3, 0 };
/**
 * Header of the menu of the story character select pane.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef storychrsel_menu __attribute__((section(".data"))) = { 2, 64, 0 };
/**
 * Items of storychrsel_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0450[2] __attribute__((section(".data"))) = {
    { 0, 0xffc0, 0, 1, 0x10 },
    { MENU_TEXT(127, s_2_start), 0xffc0, 10, 2, 0x30 }
};
/**
 * Per player pane of the story character select.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef storychrsel_page __attribute__((section(".data"))) = { storychrselPageTick, storychrselPageDraw, 1, 0 };
/**
 * Story character select page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef storychr_page __attribute__((section(".data"))) = { storychrPageTick, storychrPageDraw, 1, 0 };
/**
 * Header of the menu of the story level select page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef story_menu __attribute__((section(".data"))) = { 7, 64, BY_REGION(32, 38) };
/**
 * Items of story_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0440[7] __attribute__((section(".data"))) = {
    { 0, 0, 100, 1, 0x100, 0, { 0, 2, 0, 0 } },
    { MENU_TEXT(253, s_easy), 0, BY_REGION(115, 116), 2, 0, 0, { 4, 3, 0, 0 } },
    { MENU_TEXT(254, s_normal), 0, BY_REGION(0, 1), 3, 0x20, 0, { 2, 4, 0, 0 } },
    { MENU_TEXT(255, s_hard), 0, BY_REGION(0, 1), 4, 0x20, 0, { 3, 2, 0, 0 } },
    { MENU_TEXT(256, s_back), 0, BY_REGION(174, 202), 0x8000, 1, &gametype_page },
    { 0, 100, BY_REGION(174, 202) },
    { 0, 256, BY_REGION(174, 202) }
};
/**
 * Story level select page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef story_page __attribute__((section(".data"))) = { storyPageTick, storyPageDraw, 2, 0 };
/**
 * Challenge character select page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef challengechr_page __attribute__((section(".data"))) = {
    challengechrPageTick, challengechrPageDraw, 0, 0
};
/**
 * Header of the menu of the challenge select page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef challenge_menu __attribute__((section(".data"))) = { 4, 64, BY_REGION(32, 38) };
/**
 * Items of challenge_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0700[4] __attribute__((section(".data"))) = {
    { 0, 0, 80, 1, 0x100 },
    { 0, 0, BY_REGION(95, 98), 2 },
    { MENU_TEXT(259, s_back), 0, BY_REGION(174, 202), 0x8000, 1, &gametype_page },
    { MENU_TEXT(127, s_2_start), 100, BY_REGION(174, 202) }
};
/**
 * Challenge select page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef challenge_page __attribute__((section(".data"))) = { challengePageTick, challengePageDraw, 1, 0 };
/**
 * Player shown by the statistics page.
 * @behavior Items of the statistics menu point at it and gvSetValue applies its range.
 */
StatsOption gv_statsplayer __attribute__((section(".data"))) = { 0, 0, 3, 0, disp_statsplayer, 0, 0, 0, 0, 0 };
/**
 * Statistics type shown by the statistics page.
 * @behavior Items of the statistics menu point at it and gvSetValue applies its range.
 */
StatsOption gv_statstype __attribute__((section(".data"))) = { 0, 0, 3, 0, disp_statstype, 0, 0, 0, 0, 0 };
/**
 * Statistics category shown by the statistics page.
 * @behavior Items of the statistics menu point at it and gvSetValue applies its range.
 */
StatsOption gv_statscat __attribute__((section(".data"))) = { 0, 0, 1, 0, disp_statscat, 0, 0, 0, 0, 0 };
/**
 * Header of the menu of the statistics page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef statistics_menu __attribute__((section(".data"))) = { 4, 32, BY_REGION(32, 38) };
/**
 * Items of statistics_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i01000[4] __attribute__((section(".data"))) = {
    { MENU_TEXT(262, s_player), 0, 0, 1, 0x104, &gv_statsplayer, { 0, 2, 0, 0 } },
    { MENU_TEXT(263, s_game_type), 0, BY_REGION(30, 36), 2, 0x104, &gv_statstype, { 1, 3, 0, 0 } },
    { MENU_TEXT(264, s_page), 0, BY_REGION(45, 54), 3, 0x104, &gv_statscat, { 2, 0, 0, 0 } },
    { MENU_TEXT(265, s_back), 32, BY_REGION(174, 202), 0x8000, 1, &gametype_page }
};
/**
 * Statistics page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef statistics_page __attribute__((section(".data"))) = { statisticsPageTick, statisticsPageDraw, 1, 0 };
/**
 * Header of the menu of the main menu.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef gamemode_menu __attribute__((section(".data"))) = { 8, 64, BY_REGION(32, 38) };
/**
 * Items of gamemode_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0300[8] __attribute__((section(".data"))) = {
    { MENU_TEXT(312, s_story), 0xffc0, 40, 1, 0x111, &story_page, { 6, 2, 0, 0 } },
    { MENU_TEXT(313, arcadeOptionsTitle), 0xffc0, 60, 2, 0x111, &arcade_page, { 1, 3, 0, 0 } },
    { MENU_TEXT(314, s_challenge), 0xffc0, 80, 3, 0x111, &challenge_page, { 2, 4, 0, 0 } },
    { 0, 0, BY_REGION(130, 158), 4, 1, &statistics_page, { 3, 5, 0, 0 } },
    { MENU_TEXT(315, s_view_statistics), 0, BY_REGION(141, 169), 5, 1, &statistics_page, { 4, 6, 0, 0 } },
    { MENU_TEXT(316, s_audiovideo), 0, BY_REGION(152, 180), 6, 1, &audiovideo_page, { 5, 1, 0, 0 } },
    { MENU_TEXT(318, s_back), 0, BY_REGION(174, 202), 0x8000 },
    { 0, 100, BY_REGION(174, 202) }
};
/**
 * Main menu page that chooses the kind of game.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef gametype_page __attribute__((section(".data"))) = { gametypePageTick, gametypePageDraw, 2, 0 };
/**
 * Header of the menu a player sees after signing on.
 * @behavior Its rows follow it directly; page ticks update the counts and draw code reads the
 *     position.
 */
CheatList signon_ready_waiting __attribute__((section(".data"))) = { 2, 0, 64, 140 };
/**
 * Items of signon_ready_waiting, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0201[2] __attribute__((section(".data"))) = {
    { MENU_TEXT(422, s_awaiting_other_players), 0xffc0, 0, 1, 0x10 },
    { MENU_TEXT(323, s_back_cancel), 0xffc0, 0, 2, 0x30 }
};
/**
 * Header of the scrolling sign on name list.
 * @behavior Its rows follow it directly; page ticks update the counts and draw code reads the
 *     position.
 */
CheatList signonplr_list __attribute__((section(".data"))) = { 0xfd66, 6, 64 };
/**
 * Rows of signonplr_list, filled from the loaded sign ons.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem somi[146] __attribute__((section(".data"))) = { { 0 } };
/**
 * Sign on list row template.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_signon __attribute__((section(".data"))) = { 0 };
/**
 * Row that creates a new sign on.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_signonnew __attribute__((section(".data"))) = { MENU_TEXT(324, s_new_player), 0, 0, 0x7d0, 0x20 };
/**
 * Row that loads sign ons from a memory card.
 * @behavior Page ticks use it as a menu row.
 */
FrontMpgMenuItem mi_signonload __attribute__((section(".data"))) = {
    MENU_TEXT(325, s_load_sign_ons), 0, 0, 0x7d1, 0x20
};
/**
 * Header of the menu of the sign on pane.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef signonplr_menu __attribute__((section(".data"))) = { 1, 64, 0 };
/**
 * Items of signonplr_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
static FrontMpgMenuItem i0200[1] __attribute__((section(".data"))) = {
    { 0, 0, 0, 0, 2, &signonplr_list }
};
/**
 * Per player pane of the sign on screen.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef signonplr_page __attribute__((section(".data"))) = { signonplrPageTick, signonplrPageDraw, 0x7d1, 0 };
/**
 * Sign on screen.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef signon_page __attribute__((section(".data"))) = {
    signonPageTick, signonPageDrawBefore, 0x7d1, (FrontMpgPageFunc)signonPageDrawAfter
};
/**
 * Header of the menu of the number of players page.
 * @behavior Its items follow it directly, and page ticks pass it to menutick and stdMenumake.
 */
MenuDef nplayers_menu __attribute__((section(".data"))) = { 4, 0, BY_REGION(186, 220) };
/**
 * Items of nplayers_menu, which they follow in memory.
 * @behavior stdMenumake turns each row into a box.
 */
FrontMpgMenuItem i0100[4] __attribute__((section(".data"))) = {
    { MENU_TEXT(344, s_1up), 75, 0, 1, 0x100, 0, { 0, 0, 0, 2 } },
    { MENU_TEXT(345, s_2up), 225, 0, 2, 0x100, 0, { 0, 0, 1, 3 } },
    { MENU_TEXT(346, s_3up), 365, 0, 3, 0x100, 0, { 0, 0, 2, 4 } },
    { MENU_TEXT(347, s_4up), 515, 0, 4, 0x100, 0, { 0, 0, 3, 0 } }
};
/**
 * Number of players page.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef nplayers_page __attribute__((section(".data"))) = { nplayersPageTick, nplayersPageGfx, 1, 0 };
/**
 * Page that saves the statistics after a game.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef statsupdate_page __attribute__((section(".data"))) = { statsupdatePageTick, statsupdatePageDraw, 1, 0 };
/**
 * Page that announces unlocked rewards.
 * @behavior The front end calls its callbacks each frame while the page is open.
 */
FrontMpgPageDef goodies_page __attribute__((section(".data"))) = {
    (FrontMpgPageFunc)goodiesPageTick, (FrontMpgPageFunc)goodiesPageGfx, 1, 0
};
