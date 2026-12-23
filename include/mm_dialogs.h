#ifndef MM_DIALOGS_H
#define MM_DIALOGS_H

#include "mm_dialogs_layout.h"

void mmDialogsSetCurLightCol(int col);
int mmDialogsGetCurLightColRGB(void);
void mmResetCursorPos(void);
void zoomtilePreload(void);
void zoomtileReset(void);
void mm_setpadicon(int **z);
void zoomtileWindow(int x, int y, int w);
float zoomtileSizeToDist(int type);
void zoomtileTick(void);
void zoomtileGfx(void);
void mmStartMainDialog(void);
void mmStartZoomTileView(ZtObj *o);
void mmDialogsMake(void);
void mmDialogsReset(void);

#endif
