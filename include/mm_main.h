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

#endif
