/* TimeSplitters (USA) v2.00, em/dl.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 qwc;
    u8 pad2;
    u8 id;
    u32 next;
    u32 pad8[2];
} DmaTag;

typedef struct {
    u32 pad[8];
    void *kick;
    u32 pad24;
} TexBufEntry;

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

void dlFinish(void) {
    u32 *p = (u32 *)memdbAlloc(48);
    ((u8 *)gfxtag)[3] = 48;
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

void dlSelectTextureKick(int idx) {
    void *kick;
    if (idx < 0) idx = 0;
    kick = thistexbuf->entries[idx].kick;
    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)kick;
    gfxtag->qwc = 8;
    gfxtag++;
    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)texturekick;
    gfxtag->qwc = 6;
    gfxtag++;
}

void dlLoadTexture(int base, int stride, int format, int width, int height, void *data) {
    typedef unsigned long long u64;
    DmaTag *tag;
    u64 *p = memdbAlloc(112);
    int qwc = (width * height * 2) >> 4;
    ((u8 *)gfxtag)[3] = 48;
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
    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)data;
    gfxtag->qwc = qwc;
    gfxtag++;
}

void dlSetClipTag(int id) {
    int tag = 48;
    ((u8 *)gfxtag)[3] = tag;
    gfxtag->next = (u32)&cliptagvifpackets[id];
    gfxtag->qwc = 3;
    gfxtag++;
}

int dlSetZB(int mode) {
    int prev = zbmode;
    if (mode != prev && mode != -1) {
        DmaTag *tag;
        int qwc = 4;
        ((u8 *)gfxtag)[3] = 48;
        zbmode = mode;
        tag = gfxtag;
        tag->next = (u32)&zbvifpackets[mode * 16];
        tag->qwc = qwc;
        gfxtag = tag + 1;
    }
    return prev;
}

void dlLabel(u32 label) {
    u32 *p = (u32 *)memdbAlloc(48);
    ((u8 *)gfxtag)[3] = 48;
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

void dlSetFixedRGBA(u32 rgba) {
    fixed_rgba = rgba;
}

#ifdef VERSION_US_1_1
int dlSetBlend(int mode) {
    int prev = dlBlendMode;
    if (mode != prev && mode != -1) {
        u32 *p = (u32 *)memdbAlloc(80);
        ((u8 *)gfxtag)[3] = 48;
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
int dlSetBlend(int mode) {
    int prev = dlBlendMode;
    if (mode != prev && mode != -1) {
        dlBlendMode = mode;
        if (mode < 3) {
            u32 offset = (u32)mode * 80;
            ((u8 *)gfxtag)[3] = 48;
            gfxtag->next = offset + (u32)dlSetBlendVif;
            gfxtag->qwc = 5;
            gfxtag++;
        } else {
            u32 *p = (u32 *)memdbAlloc(80);
            ((u8 *)gfxtag)[3] = 48;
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
void dlSetClip(int x1, int y1, int x2, int y2) {
    u32 *p = (u32 *)memdbAlloc(48);
    ((u8 *)gfxtag)[3] = 48;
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

void dlClearFB(int x1, int y1, int x2, int y2, int rgba) {
    u32 *p = (u32 *)memdbAlloc(80);
    ((u8 *)gfxtag)[3] = 48;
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

void dlSetFBMSK(int fbmsk) {
    unsigned char *draw = lastfrbuf ? (db + 0x150) : (db + 0x60);
    DlGsFrame val = *(DlGsFrame *)draw;
    u32 *p;
    val.FBMSK = fbmsk;
    p = (u32 *)memdbAlloc(48);
    ((u8 *)gfxtag)[3] = 48;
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
void dlFillRectangle(int x1, int y1, int x2, int y2, int rgba) {
    u32 *p = (u32 *)memdbAlloc(80);
    ((u8 *)gfxtag)[3] = 48;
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
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2) {
    u32 *p = (u32 *)memdbAlloc(80);
    ((u8 *)gfxtag)[3] = 48;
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
void dlDrawPoint(int x, int y, int rgba) {
    u32 *p = (u32 *)memdbAlloc(64);
    ((u8 *)gfxtag)[3] = 48;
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
void dlDrawLine(int x1, int y1, int x2, int y2, int rgba) {
    u32 *p = (u32 *)memdbAlloc(80);
    ((u8 *)gfxtag)[3] = 48;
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
    ((u8 *)gfxtag)[3] = 48;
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

void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, int col) {
    u32 *p = (u32 *)memdbAlloc(80);
    int prev = dlSetZB(0);

    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)texrect_begin;
    gfxtag->qwc = 2;
    gfxtag++;

    ((u8 *)gfxtag)[3] = 48;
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

    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)texrect_end;
    gfxtag->qwc = 1;
    gfxtag++;

    dlSetZB(prev);
}

void dlTextureRectangleFloat(float x1, float y1, float x2, float y2,
                             int texU1, int texV1, int texU2, int texV2, int col) {
    u32 *p = (u32 *)memdbAlloc(80);
    int prev = dlSetZB(0);
#ifdef VERSION_EU
    int yOffset = 30720;
#else
    int yOffset = 30976;
#endif

    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)texrect_begin;
    gfxtag->qwc = 2;
    gfxtag++;

    ((u8 *)gfxtag)[3] = 48;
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

    ((u8 *)gfxtag)[3] = 48;
    gfxtag->next = (u32)texrect_end;
    gfxtag->qwc = 1;
    gfxtag++;

    dlSetZB(prev);
}

void dlPushDmaTag(DmaTag *tag) {
    pushgfxtag = gfxtag;
    gfxtag = tag;
}

void dlPopDmaTag(void) {
    DmaTag *t;
    ((u8 *)gfxtag)[3] = 96;
    t = gfxtag;
    t->next = 0;
    gfxtag = pushgfxtag;
    t->qwc = 0;
    pushgfxtag = 0;
}
