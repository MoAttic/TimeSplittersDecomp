#ifndef MM_MENUS_H
#define MM_MENUS_H

#include "mm_menus_layout.h"
#include "mm_dialogs_layout.h"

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
extern GvVal gv_padactarmour;
extern GvVal gv_padactdrop;
extern GvVal gv_padactgun;
extern GvVal gv_padacthealth;
extern GvVal gv_padactstart;
extern GvVal gv_tune;
extern EditorMenuEntry m0100[];
extern IIt m0400[];
extern u8 mapsettings_menu[];
extern int menusize[];
extern unsigned char mfstate;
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
extern u8 mmmain_menu[];
extern u8 mmmain_page[];
extern int msgbox_saveflags;
extern int msgbox_state;
extern int newfileentry;
extern int numlistentries;
extern MenuLayout padact_menu;
extern int rolloffset;
extern u8 settings_menu[];
extern char tempmapdesc[];
extern u8 testmap_menu[];

extern ZoomBox zoomboxes[];
extern char msgbox_msg[];
extern int msgbox_colour;
extern MmTextBox *textbox;
extern int curmapentry;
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
extern int mmcursor;
extern u8 message_page[];
extern u8 mapname[];
#if defined(VERSION_US_1_1)
extern char *gamemodedata[][3];
#endif
#if !(defined(VERSION_US_1_1))
extern short gamemodedata[][6];
#endif
extern MapFileMenu mapfile_menu;
extern int firstmap;
extern int numdispfiles;
extern int nummapobjects;
extern EditorPadSlot *aimpadinfo;
extern int itemgrouplimits[];
extern u16 padactcuritem;

extern int (*msgbox_func)(void);
extern u32 editflags;
#ifdef VERSION_EU
extern EditorFrontCtl *mmMenusFront __asm__("front");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern EditorFrontCtl *mmMenusFront __asm__("front");
#endif
#if !(defined(VERSION_EU) || (defined(VERSION_US_1_1)))
extern EditorFrontCtl *mmMenusFront __asm__("front");
#endif
extern EditorWinGeom mmMenusWindow __asm__("window");
extern char mmMenusMapdesc[] __asm__("mapdesc");
extern PadObject *mmMenusZoomtileobj __asm__("zoomtileobj");
extern PadObject *mmMenusMapobjects __asm__("mapobjects");
extern ItemDef mmMenusItemdefs[] __asm__("itemdefs");

#endif
