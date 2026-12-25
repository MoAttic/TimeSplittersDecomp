#include "../../include/dl_layout.h"
#include "../../include/dl.h"
/* TimeSplitters (USA) v2.00, em/dl.c. */
#include "../../include/boss.h"

void *memdbAlloc(int size);

/* The VU1 microprogram entry packets and the prebuilt VIF packets that the display list links by reference. */
unsigned int startucode[48] = {
	0x14000000, 0, 0, 0,
	0x14000000, 0, 0, 0,
	0x140001a4, 0, 0, 0,
	0x140001a4, 0, 0, 0,
	0x140001a4, 0, 0, 0,
	0x140001a4, 0, 0, 0,
	0x1400035c, 0, 0, 0,
	0x140006a4, 0, 0, 0,
	0x14000500, 0, 0, 0,
	0x14000500, 0, 0, 0,
	0x140006a4, 0, 0, 0,
	0x140006a4, 0, 0, 0,
};
unsigned int ucode_loadgif[6] = {
	0, 0, 0, 0, 0, 0,
};
unsigned int ucode_loadxyzw[6] = {
	0x00000018, 0x00000010, 0x00000018, 0x00000018, 0x00000020, 0x00000018,
};
unsigned int ucode_loadst[6] = {
	0x00000098, 0x00000074, 0x00000098, 0x00000078, 0x00000068, 0x00000078,
};
unsigned int ucode_loadrgba[6] = {
	0x00000058, 0x00000042, 0x00000058, 0x00000048, 0x00000044, 0x00000048,
};
unsigned int ucode_loadnorm[6] = {
	0, 0, 0, 0x000000a8, 0x000000b0, 0x000000a8,
};
unsigned int ucode_loadbind[6] = {
	0, 0x000000a6, 0, 0, 0x0000008c, 0,
};
unsigned int texturekick[24] = {
	0x6c018000, 0x00008003, 0x30264000, 0x00000412,
	0, 0x6c038018, 0, 0,
	0, 0, 0, 0,
	0, 0, 0, 0,
	0, 0, 0x6e03c058, 0xffffffff,
	0xffffffff, 0xffffffff, 0x14000000, 0x11000000,
};
#ifdef VERSION_US_1_1
/* US 1.1 starts the clip packets on a 32 byte boundary. */
ClipTagVif cliptagvifpackets[2] __attribute__((aligned(32))) = {
	{ {
		0x6c028014, 0x00008000, 0x3026c000, 0x00000412,
		0, 0x00008000, 0, 0,
		0, 0x14000796, 0x11000000, 0,
	} },
	{ {
		0x6c028014, 0x00008000, 0x302ec000, 0x00000412,
		0, 0x00008000, 0, 0,
		0, 0x14000796, 0x11000000, 0,
	} },
};
#else
ClipTagVif cliptagvifpackets[2] = {
	{ {
		0x6c028014, 0x00008000, 0x3026c000, 0x00000412,
		0, 0x00008000, 0, 0,
		0, 0x14000796, 0x11000000, 0,
	} },
	{ {
		0x6c028014, 0x00008000, 0x302ec000, 0x00000412,
		0, 0x00008000, 0, 0,
		0, 0x14000796, 0x11000000, 0,
	} },
};
#endif
unsigned int zbvifpackets[64] = {
	0x6c038000, 0x00008002, 0x10000000, 0x0000000e,
	0, 0x00030000, 0, 0x00000047,
	0, 0x02000050, 0x00000001, 0x0000004e,
	0, 0x140007fc, 0x11000000, 0,
	0x6c038000, 0x00008002, 0x10000000, 0x0000000e,
	0, 0x00030000, 0, 0x00000047,
	0, 0x02000050, 0, 0x0000004e,
	0, 0x140007fc, 0x11000000, 0,
	0x6c038000, 0x00008002, 0x10000000, 0x0000000e,
	0, 0x00050000, 0, 0x00000047,
	0, 0x02000050, 0x00000001, 0x0000004e,
	0, 0x140007fc, 0x11000000, 0,
	0x6c038000, 0x00008002, 0x10000000, 0x0000000e,
	0, 0x00050000, 0, 0x00000047,
	0, 0x02000050, 0, 0x0000004e,
	0, 0x140007fc, 0x11000000, 0,
};
unsigned int dmvifpackets[36] = {
	0x6c028000, 0x00008001, 0x10000000, 0x0000000e,
	0, 0, 0, 0x00000044,
	0, 0x140007fc, 0x11000000, 0,
	0x6c028000, 0x00008001, 0x10000000, 0x0000000e,
	0, 0x42530617, 0x53421706, 0x00000044,
	0, 0x140007fc, 0x11000000, 0,
	0x6c028000, 0x00008001, 0x10000000, 0x0000000e,
	0, 0x13132020, 0x13132020, 0x00000044,
	0, 0x140007fc, 0x11000000, 0,
};
#ifndef VERSION_US_1_1
BlendVif dlSetBlendVif[3] = {
	{ {
		0x6c048000, 0x00008003, 0x10000000, 0x0000000e,
		0, 0x00000088, 0, 0x00000042,
		0, 0, 0, 0x00000049,
		0, 0, 0, 0x0000003b,
		0, 0x140007fc, 0x11000000, 0,
	} },
	{ {
		0x6c048000, 0x00008003, 0x10000000, 0x0000000e,
		0, 0x00000044, 0, 0x00000042,
		0, 0, 0, 0x00000049,
		0, 0, 0, 0x0000003b,
		0, 0x140007fc, 0x11000000, 0,
	} },
	{ {
		0x6c048000, 0x00008003, 0x10000000, 0x0000000e,
		0, 0x00000048, 0, 0x00000042,
		0, 0, 0, 0x00000049,
		0, 0, 0, 0x0000003b,
		0, 0x140007fc, 0x11000000, 0,
	} },
};
#endif
unsigned int texrect_begin[8] = {
	0, 0, 0, 0x6c068000,
	0x00008001, 0x50ab4000, 0x00053531, 0,
};
unsigned int texrect_end[4] = {
	0x140007fc, 0x11000000, 0, 0,
};

int zbmode __attribute__((section(".sdata"))) = -1;
int dlBlendMode __attribute__((section(".sdata"))) = -1;
int dlDitherMode __attribute__((section(".sdata"))) = -1;
DmaTag *pushgfxtag __attribute__((section(".sdata"))) = 0;
static int sdata_pad __attribute__((section(".sdata"))) = 0;
u32 fixed_rgba __attribute__((section(".sbss")));

/**
 * Queues the GS signal packet that marks the end of the frame's drawing.
 *
 * @behavior Builds a 48 byte packet writing 0 to the GS SIGNAL register and appends its DMA tag.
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
 * Queues the register setup that makes a loaded texture current.
 *
 * @behavior Appends the slot's draw packet and the shared texture kick packet to the display list.
 * @param idx slot in the current texture buffer; negative values become 0, no upper check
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
 * Queues an image upload to GS memory inside the display list.
 *
 * @behavior Builds the transfer register packet in display memory and appends it, followed by a
 *   DMA tag for the pixels.
 * @param base GS destination base address
 * @param stride destination buffer width in 64 pixel units
 * @param format GS pixel storage format
 * @param width image width in pixels
 * @param height image height in pixels
 * @param data pixel data; MUST stay valid until the list has been sent
 * @note The transfer size is computed at 2 bytes per pixel whatever the format.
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
 * Queues one of the two prebuilt clip packets.
 *
 * @behavior Appends a DMA tag for the packet.
 * @param id packet index, 0 or 1; not range checked
 */
void dlSetClipTag(int id) {
    int tag = 48;
    gfxtag->id = tag;
    gfxtag->next = (u32)&cliptagvifpackets[id];
    gfxtag->qwc = 3;
    gfxtag++;
}

/**
 * Changes the depth buffer mode of following draws.
 *
 * @behavior When the mode differs from the current one, records it and appends its prebuilt
 *   packet.
 * @param mode depth mode 0 to 3, or -1 for no change; not range checked
 * @return the previous mode, -1 before the first change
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
 * Queues a label value that the GS records when drawing reaches it.
 *
 * @behavior Builds a 48 byte packet writing `label` to the GS LABEL register with a zero mask word
 *   and appends its DMA tag.
 * @param label value for the ID half of the register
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
 * Changes the dither matrix of following draws.
 *
 * @behavior When the mode differs, records it and appends the matching prebuilt packet.
 * @param mode matrix 0 to 2, or -1 for no change
 * @return the previous mode, -1 before the first change
 * @note Another value is recorded but queues nothing.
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
 * Stores the constant used by later blend setup.
 *
 * @behavior Sets fixed_rgba, which dlSetBlend writes into the high word of the alpha register when
 *   it builds a packet. Nothing is queued.
 * @param rgba value for the high word; its low byte is the GS fixed alpha
 */
void dlSetFixedRGBA(u32 rgba) {
    fixed_rgba = rgba;
}

#ifdef VERSION_US_1_1
/**
 * Changes the alpha blend equation of following draws.
 *
 * @behavior When the mode differs, records it and appends a packet: us-1.1 builds one for modes 1
 *   to 5; other versions use prebuilt ones for 0 to 2 and build 3 and 4.
 * @param mode blend index, or -1 for no change; MUST be 1 to 5 on us-1.1 and 0 to 4 elsewhere
 * @return the previous mode, -1 before the first change
 * @hazard Other values produce a bad packet or tag.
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
 * Changes the alpha blend equation of following draws.
 *
 * @behavior When the mode differs, records it and appends a packet: us-1.1 builds one for modes 1
 *   to 5; other versions use prebuilt ones for 0 to 2 and build 3 and 4.
 * @param mode blend index, or -1 for no change; MUST be 1 to 5 on us-1.1 and 0 to 4 elsewhere
 * @return the previous mode, -1 before the first change
 * @hazard Other values produce a bad packet or tag.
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
 * Sets the scissor rectangle of following draws.
 *
 * @behavior Queues a GS scissor register write with x1 and y1 raised to 0 and x2 and y2 limited to
 *   the screen: 640 by 224, or by 256 on eu.
 * @param x1 left edge in pixels
 * @param y1 top edge in pixels
 * @param x2 right edge, inclusive
 * @param y2 bottom edge, inclusive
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
 * Queues a flat rectangle that also writes depth 0.
 *
 * @behavior Appends a sprite covering both corners inclusively.
 * @param x1 left edge in screen pixels
 * @param y1 top edge
 * @param x2 right edge, inclusive
 * @param y2 bottom edge, inclusive
 * @param rgba color as 0xRRGGBBAA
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


/**
 * Changes which frame buffer bits following draws may write.
 *
 * @behavior Queues a FRAME register write copied from the current draw environment with the new
 *   mask; the stored environment is not changed.
 * @param fbmsk mask of bits protected from writes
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
 * Queues a solid rectangle in integer screen pixels.
 *
 * @behavior Appends a sprite covering both corners inclusively, at the maximum depth value.
 * @param x1 left edge
 * @param y1 top edge
 * @param x2 right edge, inclusive
 * @param y2 bottom edge, inclusive
 * @param rgba color as 0xRRGGBBAA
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
 * Queues a solid rectangle with sub-pixel corners.
 *
 * @behavior Appends a sprite between the corners at 1/16 pixel precision, at the maximum depth
 *   value.
 * @param rgba color as 0xRRGGBBAA
 * @param x1 left edge in screen pixels
 * @param y1 top edge
 * @param x2 right edge
 * @param y2 bottom edge
 * @note The color comes first here, unlike dlFillRectangle, and no extra pixel is added to the far
 *   edge.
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
 * Queues one colored pixel.
 *
 * @behavior Appends a point primitive at the maximum depth value.
 * @param x screen x in pixels
 * @param y screen y in pixels
 * @param rgba color as 0xRRGGBBAA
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
 * Queues a single-color line.
 *
 * @behavior Appends a line primitive at the maximum depth value.
 * @param x1 start x in screen pixels
 * @param y1 start y
 * @param x2 end x
 * @param y2 end y
 * @param rgba color as 0xRRGGBBAA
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
 * Queues a colored or textured triangle strip.
 *
 * @behavior Converts the vertex array into one display list packet at the maximum depth value.
 * @param v per vertex integers: color 0xRRGGBBAA, screen x, screen y, then u and v in 1/16 texels
 *   when textured
 * @param count number of vertices
 * @param textured non-zero when vertices carry u and v
 * @hazard The unpack count is 8 bits, so count*2+1 (count*3+1 textured) MUST NOT exceed 256.
 * @note n holds the vertex data word count while the header is built, then the vertex index. The
 *   register pin on tag keeps the unpack code's registers; without it the two are swapped.
 */
void dlDrawTriangleStrip(int *v, int count, int textured) {
    DmaTag *dma;
    register u32 tag __asm__("$3");
    int n;
    u32 *p;
    int size;
    n = count * 2;
    if (textured)
        n = count * 3;
    size = n + 2;
    p = memdbAlloc(size * 16);
    dma = gfxtag;
    dma->id = 48;
    tag = n + 1;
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
    for (n = 0; n < count; n++) {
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
 * Queues a textured rectangle in integer screen pixels.
 *
 * @behavior Sets depth mode 0, appends the rectangle between the prebuilt begin and end packets,
 *   then restores the previous mode. Uses the current texture.
 * @param x1 left edge
 * @param y1 top edge
 * @param x2 right edge
 * @param y2 bottom edge
 * @param texU1 u at the first corner in 1/16 texels; 8 is added
 * @param texV1 v at the first corner in 1/16 texels; 8 is added
 * @param texU2 u at the second corner
 * @param texV2 v at the second corner
 * @param col vertex color as 0xRRGGBBAA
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
 * Queues a textured rectangle with sub-pixel corners.
 *
 * @behavior Sets depth mode 0, appends the rectangle between the prebuilt begin and end packets,
 *   then restores the previous mode. Uses the current texture.
 * @param x1 left edge in screen pixels
 * @param y1 top edge
 * @param x2 right edge
 * @param y2 bottom edge
 * @param texU1 u at the first corner in 1/16 texels; 8 is added
 * @param texV1 v at the first corner in 1/16 texels; 8 is added
 * @param texU2 u at the second corner
 * @param texV2 v at the second corner
 * @param col vertex color as 0xRRGGBBAA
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
 * Redirects display list output into another tag list.
 *
 * @behavior Saves the gfxtag cursor and replaces it.
 * @param tag new DMA tag cursor
 * @note Only one level is saved; callers MUST call dlPopDmaTag before pushing again.
 */
void dlPushDmaTag(DmaTag *tag) {
    pushgfxtag = gfxtag;
    gfxtag = tag;
}

/**
 * Ends a redirected tag list and resumes the main list.
 *
 * @behavior Appends a DMA return tag to the redirected list and restores the saved cursor.
 * @note MUST follow dlPushDmaTag.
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
