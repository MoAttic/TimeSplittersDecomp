#ifndef GUI_H
#define GUI_H


#include "gui_layout.h"
void guiFlashAlpha(void);
void guiPreload(void);
void guiRestart(void);
void guiReset(void);
void guiDrawButton(int x, int y, int idx, int lit);
int guiGetImageWidth(int idx);
int guiGetImageHeight(int idx);
void guiDrawImage(int idx, float x, float y, unsigned int col);
unsigned int hsv2col(float h, float s, float v);
void guiHGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
void guiVGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
void guiTriGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
void guiDrawFormattedText(unsigned char *text, int unused, int y, int font, unsigned int col1, unsigned int col2);
void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int col, unsigned int fillcol);
void guiLoadingGfx(void);

extern const char guiButtonTextureFormat[];
extern const char guiCursorTextureFormat[];
extern const char gui_loading_str[];

extern unsigned char fontflags;
extern int tickframenum;
extern int texnum_text_gfx[9];
extern char **languages[];

int guiPreloadGetTexName(const char *name) __asm__("preloadGetTexName");
void guiDlTextureRectangleFloat(int texU1, int texV1, int texU2, int texV2, int col, float x1, float y1, float x2, float y2) __asm__("dlTextureRectangleFloat");
extern Font *guiCurfont __asm__("curfont");
extern GuiTexBuf *guiThistexbuf __asm__("thistexbuf");

extern GuiWindow guiWindow __asm__("window");

#endif
