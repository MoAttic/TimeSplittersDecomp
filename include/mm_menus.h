#ifndef MM_MENUS_H
#define MM_MENUS_H

#include "mm_menus_layout.h"
#include "mm_dialogs_layout.h"

int mmGetTuneNum(void);
void mmSetTuneNum(int tune);
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
void mmStartMainMenu(void);
void padact_pageDraw(EditorPage *page);
void padact_pageTick(EditorPage *page);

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

#endif
