#include "../../include/dl_layout.h"
/* TimeSplitters (USA) v2.00, em/dl.c. */

typedef struct {
    u32 pad0;
    TexBufEntry *entries;
} TexBuf;

extern DmaTag *gfxtag;
extern TexBuf *thistexbuf;

void *memdbAlloc(int size);

typedef struct { u32 w[12]; } ClipTagVif;
typedef struct { u32 w[20]; } BlendVif;
extern unsigned int startucode[48];
extern unsigned int ucode_loadgif[6];
extern unsigned int ucode_loadxyzw[6];
extern unsigned int ucode_loadst[6];
extern unsigned int ucode_loadrgba[6];
extern unsigned int ucode_loadnorm[6];
extern unsigned int ucode_loadbind[6];
extern unsigned int texturekick[24];
extern ClipTagVif cliptagvifpackets[2];
extern unsigned int zbvifpackets[64];
extern unsigned int dmvifpackets[36];
extern BlendVif dlSetBlendVif[3];
extern unsigned int texrect_begin[8];
extern unsigned int texrect_end[4];

__asm__(".include \"asm/data/em/dl.c.0/data.s\"");

int zbmode __attribute__((section(".sdata"))) = -1;
int dlBlendMode __attribute__((section(".sdata"))) = -1;
int dlDitherMode __attribute__((section(".sdata"))) = -1;
DmaTag *pushgfxtag __attribute__((section(".sdata"))) = 0;
static int sdata_pad __attribute__((section(".sdata"))) = 0;
u32 fixed_rgba __attribute__((section(".sbss")));

/**
 * Appends the end of list packet to the display list. It adds a label style VIF packet and then
 * advances the DMA tag cursor.
 */
void dlFinish(void) {
    u32 *p = (u32 *)memdbAlloc(48);
    gfxtag->id = 48;
    *p = 0x6c028000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    *p++ = 0x10000000;
    *p++ = 14;
    gfxtag->qwc = 3;
    *p++ = 0;
    gfxtag++;
    *p++ = 0;
    *p++ = 0;
    *p++ = 96;
    *p++ = 0;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}

/**
 * Queues the texture kick packet for a texture slot so the next draws use that texture.
 *
 * @param idx Index into the current texture buffer entries. Negative values are clamped to 0.
 */
void dlSelectTextureKick(int idx) {
    void *kick;
    if (idx < 0) idx = 0;
    kick = thistexbuf->entries[idx].kick;
    gfxtag->id = 48;
    gfxtag->next = (u32)kick;
    gfxtag->qwc = 8;
    gfxtag++;
    gfxtag->id = 48;
    gfxtag->next = (u32)texturekick;
    gfxtag->qwc = 6;
    gfxtag++;
}

/**
 * Queues a GIF image upload of texture pixels to GS memory. The packet is built in scratch memory
 * and the pixel data is chained as a second DMA tag.
 *
 * @param base GS texture base address.
 * @param stride Buffer width in 64 pixel units.
 * @param format GS pixel storage format.
 * @param width Image width in pixels.
 * @param height Image height in pixels.
 * @param data Pixel data that is chained to the upload.
 * @note Quirk: the packet header stores are kept separate from the DMA address store to match the
 *     original codegen.
 */
void dlLoadTexture(int base, int stride, int format, int width, int height, void *data) {
    typedef unsigned long long u64;
    DmaTag *tag;
    u64 *p = memdbAlloc(112);
    int qwc = (width * height * 2) >> 4;
    gfxtag->id = 48;
    tag = gfxtag;
    tag->qwc = 7;
    gfxtag++;
    *(u32 **)&tag->next = (u32 *)p;
    /* Keep the packet header stores separate from the DMA address store. */
    ((void **)p)[0] = 0;
    ((void **)p)[1] = (void *)(0x06008000);
    ((void **)p)[2] = (void *)(0x13000000);
    ((void **)p)[3] = (void *)(0x50000000 | (qwc + 6));
    p[4] = ((u64)base << 32) | ((u64)stride << 48) | ((u64)format << 56);
    p[8] = width | ((u64)height << 32);
    p[2] = 0x1000000000000004ULL;
    p[3] = 14;
    p[5] = 80;
    p[6] = 0;
    p[7] = 81;
    p[9] = 82;
    p[10] = 0;
    p[11] = 83;
    p[12] = 0x0800000000000000ULL | (qwc | 0x8000);
    p[13] = 0;
    gfxtag->id = 48;
    gfxtag->next = (u32)data;
    gfxtag->qwc = qwc;
    gfxtag++;
}

/**
 * Queues one of the prebuilt clip packets.
 *
 * @param id Index into the clip packet table.
 */
void dlSetClipTag(int id) {
    int tag = 48;
    gfxtag->id = tag;
    gfxtag->next = (u32)&cliptagvifpackets[id];
    gfxtag->qwc = 3;
    gfxtag++;
}

/**
 * Switches the depth buffer mode by queuing a prebuilt packet when the mode changes. A mode of -1
 * is ignored.
 *
 * @param mode Depth buffer mode index.
 * @return The previous depth buffer mode.
 */
int dlSetZB(int mode) {
    int prev = zbmode;
    if (mode != prev && mode != -1) {
        DmaTag *tag;
        int qwc = 4;
        gfxtag->id = 48;
        zbmode = mode;
        tag = gfxtag;
        tag->next = (u32)&zbvifpackets[mode * 16];
        tag->qwc = qwc;
        gfxtag = tag + 1;
    }
    return prev;
}

/**
 * Queues a marker packet that stores a label value for the GS to see.
 *
 * @param label Label value written into the packet.
 */
void dlLabel(u32 label) {
    u32 *p = (u32 *)memdbAlloc(48);
    gfxtag->id = 48;
    *p = 0x6c028000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    *p++ = 0x10000000;
    *p++ = 14;
    gfxtag->qwc = 3;
    *p++ = 0;
    gfxtag++;
    *p++ = label;
    *p++ = 0;
    *p++ = 98;
    *p++ = 0;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}

/**
 * Selects one of three prebuilt dither matrix packets when the mode changes. A mode of -1 is
 * ignored.
 *
 * @param mode Dither matrix index from 0 to 2.
 * @return The previous dither mode.
 */
int dlSetDitherMatrix(int mode) {
    int prev = dlDitherMode;
    if (mode != prev && mode != -1) {
        switch (mode) {
        case 0:
            gfxtag->id = 48;
            gfxtag->next = (u32)&dmvifpackets[0];
            gfxtag->qwc = 3;
            gfxtag++;
            break;
        case 1:
            gfxtag->id = 48;
            gfxtag->next = (u32)&dmvifpackets[12];
            gfxtag->qwc = 3;
            gfxtag++;
            break;
        case 2:
            gfxtag->id = 48;
            gfxtag->next = (u32)&dmvifpackets[24];
            gfxtag->qwc = 3;
            gfxtag++;
            break;
        }
        dlDitherMode = mode;
    }
    return prev;
}

/**
 * Stores the fixed color used by blend modes that need an alpha constant.
 *
 * @param rgba Packed color value.
 */
void dlSetFixedRGBA(u32 rgba) {
    fixed_rgba = rgba;
}

#ifdef VERSION_US_1_1
/**
 * Selects a blend mode when it changes and queues the GS alpha registers for it. A mode of -1 is
 * ignored. Which modes use prebuilt packets differs by version.
 *
 * @param mode Blend mode index.
 * @return The previous blend mode.
 */
int dlSetBlend(int mode) {
    int prev = dlBlendMode;
    if (mode != prev && mode != -1) {
        u32 *p = (u32 *)memdbAlloc(80);
        gfxtag->id = 48;
        *p = 0x6c048000;
        gfxtag->next = (u32)p;
        p++;
        *p++ = 0x8003;
        gfxtag->qwc = 5;
        *p++ = 0x10000000;
        gfxtag++;
        *p++ = 14;
        *p++ = 0;
        switch (mode) {
        case 1:
            *p++ = 136;
            break;
        case 2:
            *p++ = 68;
            break;
        case 3:
            *p++ = 72;
            break;
        case 4:
            *p++ = 100;
            break;
        case 5:
            *p++ = 104;
            break;
        }
        *p++ = fixed_rgba;
        *p++ = 66;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 73;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 59;
        *p++ = 0;
        *p++ = 0x140007fc;
        *p++ = 0x11000000;
        *p = 0;
        dlBlendMode = mode;
    }
    return prev;
}
#else
/**
 * Selects a blend mode when it changes and queues the GS alpha registers for it. A mode of -1 is
 * ignored. Which modes use prebuilt packets differs by version.
 *
 * @param mode Blend mode index.
 * @return The previous blend mode.
 */
int dlSetBlend(int mode) {
    int prev = dlBlendMode;
    if (mode != prev && mode != -1) {
        dlBlendMode = mode;
        if (mode < 3) {
            u32 offset = (u32)mode * 80;
            gfxtag->id = 48;
            gfxtag->next = offset + (u32)dlSetBlendVif;
            gfxtag->qwc = 5;
            gfxtag++;
        } else {
            u32 *p = (u32 *)memdbAlloc(80);
            gfxtag->id = 48;
            *p = 0x6c048000;
            gfxtag->next = (u32)p;
            p++;
            *p++ = 0x8003;
            gfxtag->qwc = 5;
            *p++ = 0x10000000;
            gfxtag++;
            *p++ = 14;
            *p++ = 0;
            switch (mode) {
            case 3:
                *p++ = 100;
                break;
            case 4:
                *p++ = 104;
                break;
            }
            *p++ = fixed_rgba;
            *p++ = 66;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
            *p++ = 73;
            *p++ = 0;
            *p++ = 0;
            *p++ = 0;
            *p++ = 59;
            *p++ = 0;
            *p++ = 0x140007fc;
            *p++ = 0x11000000;
            *p = 0;
        }
    }
    return prev;
}
#endif
/**
 * Queues a scissor rectangle. Coordinates are clamped to the screen, 640 wide and 224 tall, or 256
 * tall on EU.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 */
void dlSetClip(int x1, int y1, int x2, int y2) {
    u32 *p = (u32 *)memdbAlloc(48);
    gfxtag->id = 48;
    *p = 0x6c028000;
    gfxtag->next = (u32)p;
    p++;
    if (x2 >= 640) x2 = 639;
    *p++ = 0x8001;
    if (x1 < 0) x1 = 0;
    *p++ = 0x10000000;
#ifdef VERSION_EU
    if (y2 >= 256) y2 = 255;
#else
    if (y2 >= 224) y2 = 223;
#endif
    *p++ = 14;
    *p++ = 0;
    *p++ = x1 | (x2 << 16);
    if (y1 < 0) y1 = 0;
    *p++ = y1 | (y2 << 16);
    *p++ = 64;
    gfxtag->qwc = 3;
    *p++ = 0;
    gfxtag++;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}
#ifdef VERSION_EU
#define DL_YOFS 30720
#else
#define DL_YOFS 30976
#endif

/**
 * Queues a flat colored sprite that clears the frame buffer region.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param rgba Packed color. The bytes are reordered for the GS.
 */
void dlClearFB(int x1, int y1, int x2, int y2, int rgba) {
    u32 *p = (u32 *)memdbAlloc(80);
    gfxtag->id = 48;
    *p = 0x6c048000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    *p++ = 0x30274000;
    *p++ = 3822;
    *p++ = 0;
    *p++ = ((rgba >> 24) & 0xff) | (((rgba >> 16) & 0xff) << 8) | (((rgba >> 8) & 0xff) << 16) | ((rgba & 0xff) << 24);
    *p++ = 0x3f800000;
    *p++ = 1;
    *p++ = 0;
    *p++ = ((x1 * 16 + 27648) & 0xffff) | ((y1 * 16 + DL_YOFS) << 16);
    *p++ = 0;
    *p++ = 5;
    gfxtag->qwc = 5;
    gfxtag++;
    *p++ = 0;
    *p++ = ((x2 * 16 + 27664) & 0xffff) | ((y2 * 16 + DL_YOFS + 16) << 16);
    *p++ = 0;
    *p++ = 5;
    *p++ = 0;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}
extern int lastfrbuf;
extern unsigned char db[];

typedef struct {
    unsigned long lo : 32;
    unsigned long FBMSK : 32;
} DlGsFrame;

/**
 * Queues a write of the GS frame register with a new frame buffer write mask for the buffer being
 * drawn.
 *
 * @param fbmsk Bit mask of frame buffer bits that are protected from writes.
 */
void dlSetFBMSK(int fbmsk) {
    unsigned char *draw = lastfrbuf ? (db + 0x150) : (db + 0x60);
    DlGsFrame val = *(DlGsFrame *)draw;
    u32 *p;
    val.FBMSK = fbmsk;
    p = (u32 *)memdbAlloc(48);
    gfxtag->id = 48;
    *p = 0x6c028000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    gfxtag->qwc = 3;
    *p++ = 0x10000000;
    gfxtag++;
    *p++ = 14;
    *p++ = 0;
    *p++ = (int)(*(long *)&val);
    *p++ = ((u32 *)&val)[1];
    *p++ = (int)((long *)draw)[1];
    *p++ = 0;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}
/**
 * Queues a solid color rectangle in screen pixels.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param rgba Packed color. The bytes are reordered for the GS.
 */
void dlFillRectangle(int x1, int y1, int x2, int y2, int rgba) {
    u32 *p = (u32 *)memdbAlloc(80);
    gfxtag->id = 48;
    *p = 0x6c048000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8003;
    *p++ = 0x10274000;
    *p++ = 14;
    *p++ = 0;
    *p++ = ((rgba >> 24) & 0xff) | (((rgba >> 16) & 0xff) << 8) | (((rgba >> 8) & 0xff) << 16) | ((rgba & 0xff) << 24);
    *p++ = 0x3f800000;
    *p++ = 1;
    *p++ = 0;
    *p++ = ((x1 * 16 + 27648) & 0xffff) | ((y1 * 16 + DL_YOFS) << 16);
    *p++ = 0xffffffff;
    *p++ = 5;
    gfxtag->qwc = 5;
    gfxtag++;
    *p++ = 0;
    *p++ = ((x2 * 16 + 27664) & 0xffff) | ((y2 * 16 + DL_YOFS + 16) << 16);
    *p++ = 0xffffffff;
    *p++ = 5;
    *p++ = 0;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}
/**
 * Queues a solid color rectangle with float screen coordinates.
 *
 * @param rgba Packed color.
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @note Quirk: the color is the first argument here, unlike dlFillRectangle.
 */
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2) {
    u32 *p = (u32 *)memdbAlloc(80);
    gfxtag->id = 48;
    *p = 0x6c048000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    *p++ = 0x30274000;
    *p++ = 1361;
    *p++ = 0;
    *p++ = (u32)rgba >> 24;
    *p++ = (rgba >> 16) & 0xff;
    *p++ = (rgba >> 8) & 0xff;
    *p++ = rgba & 0xff;
    *p++ = (int)(x1 * 16.0f) + 27648;
#ifdef VERSION_EU
    *p++ = (int)(y1 * 16.0f) + 30720;
#else
    *p++ = (int)(y1 * 16.0f) + 30976;
#endif
    *p++ = 0xffffffff;
    *p++ = 0;
    *p++ = (int)(x2 * 16.0f) + 27648;
#ifdef VERSION_EU
    *p++ = (int)(y2 * 16.0f) + 30720;
#else
    *p++ = (int)(y2 * 16.0f) + 30976;
#endif
    *p++ = 0xffffffff;
    *p++ = 0;
    *p++ = 0x140007fc;
    gfxtag->qwc = 5;
    *p++ = 0x11000000;
    gfxtag++;
    *p = 0;
}
/**
 * Queues a single colored point.
 *
 * @param x Screen x in pixels.
 * @param y Screen y in pixels.
 * @param rgba Packed color.
 */
void dlDrawPoint(int x, int y, int rgba) {
    u32 *p = (u32 *)memdbAlloc(64);
    gfxtag->id = 48;
    *p = 0x6c038000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    *p++ = 0x20204000;
    *p++ = 81;
    *p++ = 0;
    *p++ = (u32)rgba >> 24;
    *p++ = (rgba >> 16) & 0xff;
    *p++ = (rgba >> 8) & 0xff;
    *p++ = rgba & 0xff;
    *p++ = (x << 4) + 27648;
#ifdef VERSION_EU
    *p++ = (y << 4) + 30720;
#else
    *p++ = (y << 4) + 30976;
#endif
    *p++ = 0xffffffff;
    *p++ = 0;
    *p++ = 0x140007fc;
    gfxtag->qwc = 4;
    *p++ = 0x11000000;
    gfxtag++;
    *p = 0;
}
/**
 * Queues a colored line between two points.
 *
 * @param x1 Start x in pixels.
 * @param y1 Start y in pixels.
 * @param x2 End x in pixels.
 * @param y2 End y in pixels.
 * @param rgba Packed color.
 */
void dlDrawLine(int x1, int y1, int x2, int y2, int rgba) {
    u32 *p = (u32 *)memdbAlloc(80);
    gfxtag->id = 48;
    *p = 0x6c048000;
    gfxtag->next = (u32)p;
    p++;
    *p++ = 0x8001;
    *p++ = 0x3020c000;
    *p++ = 1301;
    *p++ = 0;
    *p++ = (x1 << 4) + 27648;
#ifdef VERSION_EU
    *p++ = (y1 << 4) + 30720;
#else
    *p++ = (y1 << 4) + 30976;
#endif
    *p++ = 0xffffffff;
    *p++ = 0;
    *p++ = (u32)rgba >> 24;
    *p++ = (rgba >> 16) & 0xff;
    *p++ = (rgba >> 8) & 0xff;
    *p++ = rgba & 0xff;
    *p++ = (x2 << 4) + 27648;
#ifdef VERSION_EU
    *p++ = (y2 << 4) + 30720;
#else
    *p++ = (y2 << 4) + 30976;
#endif
    *p++ = 0xffffffff;
    *p++ = 0;
    *p++ = 0x140007fc;
    gfxtag->qwc = 5;
    *p++ = 0x11000000;
    gfxtag++;
    *p = 0;
}
/**
 * Queues a triangle strip built from an array of vertices. Each vertex holds a color, x and y, and
 * also two texture coordinates when textured.
 *
 * @param v Vertex data as 32 bit words.
 * @param count Number of vertices.
 * @param textured Nonzero when each vertex also carries texture coordinates.
 * @note Quirk: registers $3, $6 and $16 are pinned to match the original codegen.
 */
void dlDrawTriangleStrip(int *v, int count, int textured) {
    register u32 tag __asm__("$3");
    register DmaTag *dma __asm__("$6");
    int i;
    u32 *p;
    register int size __asm__("$16");
    int words = count * 2;
    if (textured)
        words = count * 3;
    size = words + 2;
    p = memdbAlloc(size * 16);
    gfxtag->id = 48;
    tag = words + 1;
    *p = 0x6c008000 | (tag << 16);
    dma = gfxtag;
    dma->next = (u32)p;
    p++;
    *p++ = 0x8000 + count;
    *p++ = textured ? 0x30ae4000 : 0x20264000;
    *p++ = textured ? 1299 : 81;
    *p++ = 0;
    dma->qwc = size;
    gfxtag = dma + 1;
    for (i = 0; i < count; i++) {
        u32 color = *v++;
        float x = *v++;
        float y = *v++;
        if (textured) {
            *p++ = *v++ + 8;
            *p++ = *v++ + 8;
            *p++ = 0;
            *p++ = 0;
        }
        *p++ = color >> 24;
        *p++ = (color >> 16) & 255;
        *p++ = (color >> 8) & 255;
        *p++ = color & 255;
        *p++ = (int)(x * 16.0f) + 27648;
        *p++ = (int)(y * 16.0f) + DL_YOFS;
        *p++ = 0xffffffff;
        *p++ = 0;
    }
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}

/**
 * Queues a textured rectangle with integer coordinates. The depth buffer mode is set to 0 for the
 * draw and restored afterward.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param texU1 Texture u at the first corner.
 * @param texV1 Texture v at the first corner.
 * @param texU2 Texture u at the second corner.
 * @param texV2 Texture v at the second corner.
 * @param col Packed vertex color.
 */
void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, int col) {
    u32 *p = (u32 *)memdbAlloc(80);
    int prev = dlSetZB(0);

    gfxtag->id = 48;
    gfxtag->next = (u32)texrect_begin;
    gfxtag->qwc = 2;
    gfxtag++;

    gfxtag->id = 48;
    *p = (u32)col >> 24;
    gfxtag->next = (u32)p;
    p++;
    *p++ = (col >> 16) & 0xff;
    *p++ = (col >> 8) & 0xff;
    *p++ = col & 0xff;
    *p++ = texU1 + 8;
    gfxtag->qwc = 5;
    *p++ = texV1 + 8;
    gfxtag++;
    *p++ = 0;
    *p++ = 0;
    *p++ = (x1 << 4) + 27648;
#ifdef VERSION_EU
    *p++ = (y1 << 4) + 30720;
#else
    *p++ = (y1 << 4) + 30976;
#endif
    *p++ = -1;
    *p++ = 0;
    *p++ = texU2 + 8;
    *p++ = texV2 + 8;
    *p++ = 0;
    *p++ = 0;
    *p++ = (x2 << 4) + 27648;
#ifdef VERSION_EU
    *p++ = (y2 << 4) + 30720;
#else
    *p++ = (y2 << 4) + 30976;
#endif
    *p++ = -1;
    *p = 0;

    gfxtag->id = 48;
    gfxtag->next = (u32)texrect_end;
    gfxtag->qwc = 1;
    gfxtag++;

    dlSetZB(prev);
}

/**
 * Queues a textured rectangle with float screen coordinates. The depth buffer mode is set to 0 for
 * the draw and restored afterward.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param texU1 Texture u at the first corner.
 * @param texV1 Texture v at the first corner.
 * @param texU2 Texture u at the second corner.
 * @param texV2 Texture v at the second corner.
 * @param col Packed vertex color.
 */
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2,
                             int texU1, int texV1, int texU2, int texV2, int col) {
    u32 *p = (u32 *)memdbAlloc(80);
    int prev = dlSetZB(0);
#ifdef VERSION_EU
    int yOffset = 30720;
#else
    int yOffset = 30976;
#endif

    gfxtag->id = 48;
    gfxtag->next = (u32)texrect_begin;
    gfxtag->qwc = 2;
    gfxtag++;

    gfxtag->id = 48;
    *p = (u32)col >> 24;
    gfxtag->next = (u32)p;
    p++;
    *p++ = (col >> 16) & 0xff;
    *p++ = (col >> 8) & 0xff;
    *p++ = col & 0xff;
    *p++ = texU1 + 8;
    *p++ = texV1 + 8;
    *p++ = 0;
    *p++ = 0;
    gfxtag->qwc = 5;
    *p++ = (int)(x1 * 16.0f) + 27648;
    gfxtag++;
    *p++ = (int)(y1 * 16.0f) + yOffset;
    *p++ = -1;
    *p++ = 0;
    *p++ = texU2 + 8;
    *p++ = texV2 + 8;
    *p++ = 0;
    *p++ = 0;
    *p++ = (int)(x2 * 16.0f) + 27648;
    *p++ = (int)(y2 * 16.0f) + yOffset;
    p[0] = -1;
    p[1] = 0;

    gfxtag->id = 48;
    gfxtag->next = (u32)texrect_end;
    gfxtag->qwc = 1;
    gfxtag++;

    dlSetZB(prev);
}

/**
 * Redirects display list output into another DMA tag list and remembers the current cursor so it
 * can be restored.
 *
 * @param tag New DMA tag cursor.
 */
void dlPushDmaTag(DmaTag *tag) {
    pushgfxtag = gfxtag;
    gfxtag = tag;
}

/**
 * Ends the redirected list with a return tag and restores the saved DMA tag cursor.
 */
void dlPopDmaTag(void) {
    DmaTag *t;
    gfxtag->id = 96;
    t = gfxtag;
    t->next = 0;
    gfxtag = pushgfxtag;
    t->qwc = 0;
    pushgfxtag = 0;
}
