#ifndef DL_H
#define DL_H

#include "dl_layout.h"

void dlFinish(void);
void dlSelectTextureKick(int idx);
void dlSetClipTag(int id);
int dlSetZB(int mode);
int dlSetDitherMatrix(int mode);
void dlSetFixedRGBA(u32 rgba);
#ifndef VERSION_US_1_1
int dlSetBlend(int mode);
#endif
void dlSetClip(int x1, int y1, int x2, int y2);
void dlClearFB(int x1, int y1, int x2, int y2, int rgba);
void dlSetFBMSK(int fbmsk);
void dlFillRectangle(int x1, int y1, int x2, int y2, int rgba);
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2);
void dlDrawLine(int x1, int y1, int x2, int y2, int rgba);
void dlDrawTriangleStrip(int *v, int count, int textured);
void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, int col);
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2, int texU1, int texV1, int texU2, int texV2, int col);
void dlPushDmaTag(DmaTag *tag);
void dlPopDmaTag(void);

extern ClipTagVif cliptagvifpackets[2];
extern BlendVif dlSetBlendVif[3];
extern unsigned int dmvifpackets[36];
extern unsigned int texrect_begin[8];
extern unsigned int texrect_end[4];
extern unsigned int texturekick[24];
extern unsigned int zbvifpackets[64];

extern DmaTag *gfxtag;
extern unsigned int startucode[48];
extern unsigned int ucode_loadgif[6];
extern unsigned int ucode_loadxyzw[6];
extern unsigned int ucode_loadst[6];
extern unsigned int ucode_loadrgba[6];
extern unsigned int ucode_loadnorm[6];
extern unsigned int ucode_loadbind[6];
extern unsigned char db[];

extern TexBuf *dlThistexbuf __asm__("thistexbuf");

#endif
