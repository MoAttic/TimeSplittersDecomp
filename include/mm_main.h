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
#endif
