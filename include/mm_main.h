#ifndef MM_MAIN_H
#define MM_MAIN_H

#include "mm_main_layout.h"

int mmCellBits(int x, int z);
void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light);
void mmSetLightFromRGB(u32 col);
void mmClearMap(void);
void mmClampMouse(int *rect);
void mapmakerTick(void);
int mmCheckGameModes(int flags);
int mmCalcFileSize(void);
int mmBackupMap(void);
void mmUndoMap(void);
void mapmakerMake(void);
void mapmakerPreload(void);
void mapmakerReset(void);
void mapmakerEnd(void);

extern int editlevel;
extern int editmode;
extern int flyingobjcost;
extern int lasso_x;
extern int lasso_y;
extern int lassocount;
extern int mapcost;
extern char mmGmStr916[];
extern char mmGmStr917[];
extern char mmGmStr918[];
extern char mmHelp898[];
extern char mmHelp899[];
extern char mmHelp900[];
extern char mmHelp901[];
extern char mmHelp902[];
extern char mmHelp903[];
extern char mmHelp904[];
extern char mmHelp905[];
extern char mmHelp906[];
extern char mmHelp907[];
extern char mmHelp908[];
extern char mmHelp909[];
extern char mmHelp910[];
extern char mmHelp911[];
extern char mmHelp912[];
extern char mmHelp913[];
extern char mmHelp914[];
extern int otherlevel;
extern int savemouse_x;
extern int savemouse_y;
extern int select_box;
extern int warnlevel;

#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern void *mmtempbuffer;
extern int editmode;
extern int editlevel;
extern int otherlevel;
extern int warnlevel;
extern int select_box;
extern int mapcost;
extern int flyingobjcost;
#endif
extern int nummapobjects;
#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern int lasso_x;
extern int lasso_y;
extern int lassocount;
extern int savemouse_x;
extern int savemouse_y;
#endif
extern float lighthue;
extern float lightsaturation;
extern float lightvolume;
extern int mmcursor;
extern int itemgrouplimits[10];
extern MmObj *zoomtileobj;
extern char gv_tileset[];
extern PadBlock *tilepaddata[];
extern float tilerotmtx[][4][4];
extern MmObj *objects;
extern void *itemspool;

#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern unsigned int editflags;
#endif
#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern MmObj *mmMainHighlightobj __asm__("highlightobj");
#endif
#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern MmObj *mmMainUsedobj __asm__("usedobj");
#endif
#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern MmObj *mmcellobject;
#endif
extern char mmMainMapname[] __asm__("mapname");
extern char mapdesc[];
extern MmMainFront *mmMainFront __asm__("front");
extern MmObj *mmMainMapobjects __asm__("mapobjects");
extern int w_x;
extern int w_y;
extern int m_x;
extern int m_y;
extern int scale_wtomx;
extern int scale_wtomy;
extern int m_w;
extern int m_h;
extern u8 panning;
extern HelpText mmMainButton_text[5] __asm__("button_text");
extern int w_w;
extern int w_h;
extern int m_x2;
extern int m_y2;
extern int scale_mtowx;
extern int scale_mtowy;
extern u8 mmMainLighttype __asm__("lighttype");
extern u8 mmMainLightphase __asm__("lightphase");
extern float mmMainTilerotang[4] __asm__("tilerotang");
extern float zoomtileroty;
extern float zoomtiledist;
extern float zoomtiletilt;
extern int zoomtilenum;
extern int zoomtileflags;
extern MmTileDef mmMainTileset1[] __asm__("tileset1");
extern MmMargins mmMainPagemargins __asm__("pagemargins");
extern int *mmMainLanguages[] __asm__("languages");
extern int mmMainMenuitem_fgcol __asm__("menuitem_fgcol");
extern int mmMainMenuitem_bgcol __asm__("menuitem_bgcol");
extern int menuitem_normalfont;
extern int menuitem_bigfont;

#endif
