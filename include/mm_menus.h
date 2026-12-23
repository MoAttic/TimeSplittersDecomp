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
extern unsigned char mfstate__003a4730;
extern unsigned char mfstate__003b0038;
extern unsigned char mfstate__003ca240;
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
#if defined(VERSION_EU)
extern char msgbox_msg[] __asm__("msgbox_msg__01fc0480");
extern int msgbox_colour __asm__("msgbox_colour__003ca234");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern char msgbox_msg[] __asm__("msgbox_msg__01fbc038");
extern int msgbox_colour __asm__("msgbox_colour__003a4724");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern char msgbox_msg[] __asm__("msgbox_msg__01fc3a00");
extern int msgbox_colour __asm__("msgbox_colour__003b002c");
#endif
#if defined(VERSION_EU)
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003ca254");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003a4744");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003b004c");
#endif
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
#if defined(VERSION_EU)
extern u8 message_page[] __asm__("message_page__00356bc0");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern u8 message_page[] __asm__("message_page__0034b640");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern u8 message_page[] __asm__("message_page__00356828");
#endif
extern u8 mapname[];
#if defined(VERSION_US_1_1)
extern char *gamemodedata[][3];
#endif
#if !(defined(VERSION_US_1_1))
extern short gamemodedata[][6];
#endif
extern char **languages[];
#if defined(VERSION_EU)
extern MapFileMenu mapfile_menu __asm__("mapfile_menu__00356f40");
extern int firstmap __asm__("firstmap__003c8c24");
extern int numdispfiles __asm__("numdispfiles__003ca258");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern MapFileMenu mapfile_menu __asm__("mapfile_menu__0034b9c0");
extern int firstmap __asm__("firstmap__003a2f08");
extern int numdispfiles __asm__("numdispfiles__003a4748");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern MapFileMenu mapfile_menu __asm__("mapfile_menu__00356ba8");
extern int firstmap __asm__("firstmap__003ae9bc");
extern int numdispfiles __asm__("numdispfiles__003b0050");
#endif
extern int nummapobjects;
extern EditorPadSlot *aimpadinfo;
extern int itemgrouplimits[];
extern u16 padactcuritem;

#ifdef VERSION_EU
extern int (*msgbox_func)(void) __asm__("msgbox_func__003ca230");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern int (*msgbox_func)(void) __asm__("msgbox_func__003a4720");
#endif
#if !(defined(VERSION_EU) || (defined(VERSION_US_1_1)))
extern int (*msgbox_func)(void) __asm__("msgbox_func__003b0028");
#endif
extern u32 mmMenusEditflags __asm__("editflags");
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
