#ifndef MM_MENUS_H
#define MM_MENUS_H

#include "mm_menus_layout.h"
#include "mm_dialogs_layout.h"

/**
 * The static definition of one editor menu page, passed to frontPageSet.
 * @behavior Read by the front end, which runs tick and draw each frame while the page is open and drawAfter over it.
 * The definitions live in mm_menus.c and are never freed.
 */
typedef struct {
    /** Handles input and builds the boxes of the page. */
    void (*tick)(EditorPage *);
    /** Draws the page behind its boxes. */
    void (*draw)(EditorPage *);
    /**
     * Id of the box focused when the page opens; mmExitMenu writes the low halfword so that reopening the page restores
     * the cursor.
     */
    int cursor;
    /** Runs after the page is drawn, or null. */
    void (*drawAfter)(EditorPage *);
} MenuPageDef;

int mmGetTuneNum(void);
void mmSetTuneNum(int tune);
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
void mmStartMainMenu(void);
void padactPageDraw(EditorPage *page);
void padactPageTick(EditorPage *page);

extern StartLabel disp_padactstart[];
extern u8 disptunenums[];
extern u8 gamemodeenable[4];
extern u8 gamemodelist[];
extern u8 gv_gridintensity[];
extern MenuValue gv_padactarmour;
extern MenuValue gv_padactdrop;
extern MenuValue gv_padactgun;
extern MenuValue gv_padacthealth;
extern MenuValue gv_padactstart;
extern MenuValue gv_tune;
extern EditorMenuEntry m0100[];
extern IIt m0400[];
extern MenuLayout mapsettings_menu;
extern int menusize[];
extern char mmArrow[];
extern u8 mmClearText[];
extern char mmDeletingText[];
extern char mmEnterDescText[];
extern u8 mmFullText[];
extern u8 mmInfoText[];
extern char mmLimitFormat[];
extern char mmMapsPath[];
extern u8 mmQuitText[];
extern char mmSavingText[];
extern char mmTestmapHelpText[];
extern char mmUnnamedMap[];
extern char mmValueFormat[];
extern MenuLayout mmmain_menu;
extern MenuPageDef mmmain_page;
extern MenuPageDef mapnameedit_page;
extern int msgbox_saveflags;
extern int msgbox_state;
extern int newfileentry;
extern int numlistentries;
extern MenuLayout padact_menu;
extern int rolloffset;
extern MenuLayout settings_menu;
extern char tempmapdesc[];
extern MenuLayout testmap_menu;

extern ZoomBox zoomboxes[];
extern MmTextBox *textbox;
extern int pagemargins[];
extern u8 flashalpha;
extern EditorMenuEntry *highlightitem[4];
extern int menuitem_normalfont;
extern u8 menuitemflash;
extern int menuitem_bigfont;
extern int menuitem_fgcol;
extern int menuitem_bgcol;
extern char **languages[];
extern u8 fontflags;
extern int *curfont;
extern u8 mapname[];
/* mm_dialogs.c defines mmcursor as a CursorType. mm_main.h still declares it int, so units that include that header
   keep its declaration. */
#ifndef MM_MAIN_H
extern CursorType mmcursor;
#endif
/* front.c defines disp_none. front.h declares other types for the front end calls mm_menus.c makes. */
extern MenuChoice disp_none[];
#if defined(VERSION_US_1_1)
extern char *gamemodedata[][3];
#endif
#if !(defined(VERSION_US_1_1))
extern short gamemodedata[][6];
#endif
extern int firstmap;
extern int nummapobjects;
extern EditorPadSlot *aimpadinfo;
extern int itemgrouplimits[];
extern u16 padactcuritem;

extern u32 editflags;
#ifdef VERSION_EU
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
#endif
#if !(defined(VERSION_EU) || (defined(VERSION_US_1_1)))
#endif
extern char mapdesc[];

#endif
