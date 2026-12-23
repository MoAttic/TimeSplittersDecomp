#include "../../include/ps2regs.h"
#include "../../include/em_layout.h"
/* TimeSplitters (USA) v2.00, em/em.c. */

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int width, height;
    u32 mask;
    u8 order[32];
} TexSize;
typedef struct {
    u32 used;
    int flags;
    TexSize *layout;
} TexPage;
extern TexSize tsizes[];
int PowerOf2(int);

typedef struct {
    void *entries;
    void *texs;
    TexPage map[512];
    u8 flags[512];
    int nextid;
    int start;
    int count;
    int maxtex;
} TexBuf;

extern int lvlevelnum;

void *memAlloc(int size, int align);
void *memset(void *dst, int val, unsigned int size);
int sprintf(char *s, const char *fmt, ...);

#ifdef VERSION_EU
__asm__(".include \"asm/data/em/em.c.0/data.0000_0530.s\"");
TexBuf texbuf[5] __attribute__((section(".data"))) = {{0}};
u32 emTexPad[14] __attribute__((section(".data"))) = {0};
u32 pTex[24] __attribute__((section(".data"))) = {0};
#elif defined(VERSION_US_1_1)
__asm__(".include \"asm/data/em/em.c.0/data.0000_04f0.s\"");
TexBuf texbuf[5] __attribute__((section(".data"))) = {{0}};
u32 emTexPad[14] __attribute__((section(".data"))) = {0};
u32 pTex[24] __attribute__((section(".data"))) = {0};
#else
__asm__(".include \"asm/data/em/em.c.0/data.s\"");
__asm__(".include \"asm/data/em/em.c.0/data.p1.0000_04d0.s\"");

TexBuf texbuf[5] __attribute__((section(".data.p1"))) = {{0}};
u32 emTexPad[14] __attribute__((section(".data.p1"))) = {0};
u32 pTex[24] __attribute__((section(".data.p1"))) = {0};
#endif

TexBuf *thistexbuf __attribute__((section(".sdata"))) = &texbuf[0];
static int em_sdata_pad __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/em/em.c.0/sdata.0008_0014.s\"");
#else
__asm__(".include \"asm/data/em/em.c.0/sdata.0008_000c.s\"");
#endif

short texids[5008] __attribute__((section(".bss")));

/**
 * Clears the texture records, page map and flags of a texture buffer and resets its id allocator.
 *
 * @param idx Texture buffer index.
 */
void emResetTexBuffer(int idx) {
    TexBuf *tb = &texbuf[idx];
    memset(tb->texs, 0, tb->maxtex * 40);
    memset(tb->map, 0, sizeof(tb->map));
    memset(tb->flags, 0, 512);
    tb->nextid = tb->maxtex - 1;
}

/**
 * Sets up a texture buffer that covers a range of GS pages and allocates its command and texture
 * record memory.
 *
 * @param idx Texture buffer index.
 * @param start First GS page of the buffer.
 * @param count Number of GS pages.
 * @param maxtex Maximum number of textures.
 */
void emCreateTexBuffer(int idx, int start, int count, int maxtex) {
    TexBuf *tb = &texbuf[idx];
    tb->start = start;
    tb->count = count;
    tb->maxtex = maxtex;
    tb->entries = memAlloc(((maxtex << 7) + 15) & ~15, 1);
    tb->texs = memAlloc((tb->maxtex * 40 + 15) & ~15, 1);
    emResetTexBuffer(idx);
}

/**
 * Makes a texture buffer the current one.
 *
 * @param idx Texture buffer index.
 */
void emSelectTexBuffer(int idx) {
    thistexbuf = &texbuf[idx];
}

/**
 * Restarts the module by selecting texture buffer 0.
 */
void emRestart(void) {
    emSelectTexBuffer(0);
}

/**
 * Clears the texture id table and creates the texture buffers. The level with number 102 uses five
 * small buffers and every other level uses one large buffer.
 */
void emReset(void) {
    int i;
    for (i = 0; i < 5000; i++) {
        texids[i] = -1;
    }
    if (lvlevelnum == 102) {
        emCreateTexBuffer(0, 160, 288, 200);
        emCreateTexBuffer(1, 448, 16, 16);
        emCreateTexBuffer(2, 464, 16, 16);
        emCreateTexBuffer(3, 480, 16, 16);
        emCreateTexBuffer(4, 496, 16, 16);
    } else {
        emCreateTexBuffer(0, 160, 352, 512);
    }
    emRestart();
}

__asm__("\t.p2align 3\n");

/**
 * Counts used texture pages. The printing code is gone, so only the loops remain.
 *
 * @note Quirk: inline asm keeps a conditional flag test that matches the original code.
 */
void emPrintStats(void) {
    int i;
    int count = 0;
    for (i = 0; i < thistexbuf->count; i++) {
        register TexBuf *tb __asm__("$3") = thistexbuf;
        register int flags __asm__("$2");
        register char *entry __asm__("$2");
        int used;
        __asm__("" : "+r"(tb));
        entry = (char *)tb + i * 12;
        __asm__("" : "+r"(entry));
        flags = *(int *)(entry + 12);
        used = flags & 1;
        /* The stats output is absent, but the conditional flag test remains. */
        __asm__ volatile(".set push\n\t.set noreorder\n\t"
                         "beqzl %1,1f\n\tandi %0,%0,2\n1:\n\t.set pop"
                         : "+r"(flags) : "r"(used));
        if (used) {
            count++;
        } else if (flags) {
            count--;
        }
    }
    for (i = thistexbuf->count - 1; i >= 0; i--) {
    }
}

/**
 * Finds GS memory for a texture or a palette in the current buffer and writes the address into the
 * texture record.
 *
 * @param tex Texture record as an int array. Index 4 gets the texture address and index 6 gets the
 *     palette address.
 * @param palette Nonzero to place a palette, zero to place pixel data.
 * @param unused Not used.
 * @return 1 when a place was found or the size is unsupported, 0 when no page is free.
 */
int emGetNextPos(int *tex, int palette, int unused) {
    int i, j, k;

    if (palette) {
        for (i = thistexbuf->count - 1; i >= 0; i--)
            if ((thistexbuf->map[i].flags & 1) && thistexbuf->map[i].used < 8)
                break;
        if (i < 0) {
            for (i = thistexbuf->count - 1; i >= 0; i--)
                if (!(thistexbuf->map[i].flags & 3))
                    break;
        }
        if (i < 0)
            return 0;
        thistexbuf->map[i].flags |= 1;
        tex[6] = (thistexbuf->start + i) * 32 + thistexbuf->map[i].used * 4;
        thistexbuf->map[i].used++;
        return 1;
    } else {
        int width, height, pages;
        unsigned pageWidth, pageHeight;
        TexSize *layout;
        u32 mask;
        if (((EmTex *)tex)->flags & 1) {
            pageWidth = 128;
            pageHeight = 64;
            width = tex[1];
            height = 1 << PowerOf2(((u16 *)tex)[1]);
        } else {
            pageWidth = 128;
            pageHeight = 64;
            width = tex[1] * 2;
            height = 2 << PowerOf2(((u16 *)tex)[1]);
        }
        if (width < 16)
            width = 16;
        if (height < 16)
            height = 16;
        layout = 0;
        mask = 0;
        for (i = 0; (unsigned)i < 28; i++) {
            if (width == tsizes[i].width && height == tsizes[i].height) {
                layout = &tsizes[i];
                mask = tsizes[i].mask;
                break;
            }
        }
        if (!layout) {
            tex[4] = 0;
            return 1;
        }
        pages = 1;
        if (layout->width > pageWidth)
            pages = layout->width / pageWidth;
        if (layout->height > pageHeight)
            pages *= layout->height / pageHeight;

        for (i = 0; i < thistexbuf->count; i++) {
            if ((thistexbuf->map[i].flags & 2) && thistexbuf->map[i].layout == layout &&
                thistexbuf->map[i].used != 0xffffffffu) {
                for (j = 0; j < 32; j++) {
                    unsigned offset = layout->order[j];
                    u32 bits = mask >> offset;
                    if (!(thistexbuf->map[i].used & bits)) {
                        /* Keep the page count live across the allocation loop. */
                        __asm__ volatile("" : "+r"(pages));
                        tex[4] = (thistexbuf->start + i) * 32 + offset;
                        for (k = 0; k < pages; k++) {
                            thistexbuf->map[i + k].used |= bits;
                            thistexbuf->map[i + k].flags |= 2;
                            thistexbuf->map[i + k].layout = layout;
                        }
                        return 1;
                    }
                }
            }
        }
        for (i = 0; i < thistexbuf->count; i++) {
            if (!(thistexbuf->map[i].flags & 3)) {
                tex[4] = (thistexbuf->start + i) * 32;
                for (k = 0; k < pages; k++) {
                    thistexbuf->map[i + k].used = mask;
                    thistexbuf->map[i + k].layout = layout;
                    thistexbuf->map[i + k].flags = 2;
                }
                return 1;
            }
        }
        return 0;
    }
}

/**
 * Computes the GS buffer width in 64 pixel units for a texture.
 *
 * @param tex Texture record as an int array. Index 1 is the width.
 * @return The buffer width, at least 1 or 2 for small textures with the paletted flag.
 */
int GSBufferWidth(int *tex) {
    int w = tex[1];
    int res;
    if ((u32)w > 64) {
        res = (u32)w >> 6;
    } else {
        res = (((EmTex *)tex)->flags & 1) ? 2 : 1;
    }
    return res;
}

extern char emDmaTimeoutMsg1[];
extern char emDmaTimeoutMsg2[];
__asm__(".pushsection .rodata\n.set emDmaTimeoutMsg1, .\n.set emDmaTimeoutMsg2, . + 64\n.popsection");
__asm__(".include \"asm/data/em/em.c.0/rodata.0000_0080.s\"");

#define D2_CHCR ((volatile u32 *)EE_D2_CHCR)
#define D2_MADR ((volatile u32 *)EE_D2_MADR)
#define D2_QWC ((volatile u32 *)EE_D2_QWC)
int scePrintf(const char *fmt, ...);

/**
 * Starts two DMA transfers on channel 2. The first sends the image load packet and the second
 * sends the pixel data. Each wait gives up after about 100000 polls.
 *
 * @param packet Image load packet.
 * @param data Pixel data to upload.
 * @return 0 on success, -1 when the DMA channel times out.
 */
int sjeGsExecLoadImage(void *packet, void *data) {
    u32 i = 0;
    while (*D2_CHCR & 0x100) {
        if (i++ > 100000) {
            scePrintf(emDmaTimeoutMsg1);
            return -1;
        }
    }
    *D2_QWC = 6;
    *D2_MADR = (u32)packet & 0x0fffffff;
    *D2_CHCR = 0x101;
    __asm__ volatile ("sync");
    while (*D2_CHCR & 0x100) {
        if (i++ > 100000) {
            scePrintf(emDmaTimeoutMsg2);
            return -1;
        }
    }
    *D2_QWC = (int)(((unsigned long long *)packet)[10] & 0x7fff);
    *D2_MADR = (u32)data & 0x0fffffff;
    *D2_CHCR = 0x101;
    __asm__ volatile ("sync");
    return 0;
}
typedef unsigned long long EmWord;
typedef struct {
    u16 width, height;
    u32 stride;
    int clampS, clampT;
    u32 address;
    u8 *pixels;
    u32 palette;
    void *colors;
    u32 *commands;
    u8 flags, levels;
    u16 pad;
} EmImage;
extern int gsavail_sid;
void ImageLoadFromMem(char *, EmImage *);
void ImageLoad(char *, EmImage *);
void sceDmaGetChan(int);
void sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
void FlushCache(int);
void WaitSema(int);
void sceGsSyncPath(int, int);
void SignalSema(int);
#ifdef VERSION_US_1_1
extern int li1, li2;
#define EM_STAGE(n, v) li##n = (v)
#else
#define EM_STAGE(n, v)
#endif
#define EM_MIP(n)                                                                                            \
    ((EmWord)addr[n] | ((EmWord)width[n] << 14) | ((EmWord)addr[n + 1] << 20) |                              \
     ((EmWord)width[n + 1] << 34) | ((EmWord)addr[n + 2] << 40) | ((EmWord)width[n + 2] << 54))
#define EM_REG(reg)                                                                                          \
    *p++ = bits & 0xffffffffULL;                                                                             \
    *p++ = (bits >> 32) & 0xffffffffULL;                                                                     \
    *p++ = reg;                                                                                              \
    *p++ = 0

/**
 * Loads a texture file, uploads each mip level and the palette to GS memory and builds the texture
 * command packet for the draw list.
 *
 * @param id Texture slot in the current buffer.
 * @param name File name or memory source of the texture.
 * @param params Option words. Index 1 and 2 are clamp s and t, and index 3 holds flags such as
 *     0x10000000 to load from memory and 0x20000000 for nearest filtering. May be null.
 * @note Quirk: register pins and stage markers keep the original codegen.
 */
void emLoadTexture(int id, char *name, void *params) {
    int *options = params;
    EmImage level;
    u32 addr[8] __attribute__((aligned(16))), width[8] __attribute__((aligned(16)));
    EmImage *image = &((EmImage *)thistexbuf->texs)[id];
    int i;
    u32 *p;
    EmWord bits;
    image->clampS = options ? options[1] : 0;
    image->clampT = options ? options[2] : 0;
    if (options && (options[3] & 0x10000000))
        ImageLoadFromMem(name, image);
    else
        ImageLoad(name, image);
    if (image->flags & 1)
        emGetNextPos((int *)image, 1, 0);
    level = *image;
    i = 0;
    while (i < image->levels) {
        int size;
        if (!emGetNextPos((int *)&level, 0, 0))
            level.address = 0;
        addr[i] = level.address;
        width[i] = GSBufferWidth((int *)&level);
        if (!level.address)
            goto end;
        sceDmaGetChan(2);
        if (!(level.stride & 7) && !(level.height & 3)) {
            sceGsSetDefLoadImage(pTex, addr[i], width[i], image->flags & 1 ? 19 : 0, 0, 0, level.stride,
                                 level.height);
            FlushCache(0);
            EM_STAGE(1, 1);

#ifdef VERSION_US_1_1
            {
                register int sid __asm__("$4") = gsavail_sid;
                __asm__("" : : "r"(sid) : "memory");
                WaitSema(sid);
            }
#else
            WaitSema(gsavail_sid);
#endif
            sjeGsExecLoadImage(pTex, level.pixels);
            EM_STAGE(1, 2);
            sceGsSyncPath(0, 0);
            SignalSema(gsavail_sid);
            {
                register int stage __asm__("$3") = 3;
                EM_STAGE(1, stage);
            }
        }
        size = level.stride * level.height;
        if (!(image->flags & 1))
            size <<= 2;
        level.pixels += size;
        level.stride >>= 1;
        level.width >>= 1;
        level.height >>= 1;
        i++;
    }
end:
    image->levels = i;
    if (image->flags & 1) {
        sceGsSetDefLoadImage(pTex, image->palette, 1, 0, 0, 0, 16, 16);
        FlushCache(0);
        EM_STAGE(2, 1);

#ifdef VERSION_US_1_1
        {
            register int sid __asm__("$4") = gsavail_sid;
            __asm__("" : : "r"(sid) : "memory");
            WaitSema(sid);
        }
#else
        WaitSema(gsavail_sid);
#endif
        sjeGsExecLoadImage(pTex, image->colors);
        EM_STAGE(2, 2);
        sceGsSyncPath(0, 0);
        SignalSema(gsavail_sid);
        {
            register int stage __asm__("$3") = 3;
            EM_STAGE(2, stage);
        }
    }
    p = image->commands = (u32 *)thistexbuf->entries + 32 * id;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x6c0780d8;
    *p++ = 1;
    *p++ = 0x60000000;
    *p++ = 0xeeeeee;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *p++ = 63;
    *p++ = 0;
    if (image->flags & 2) {
        int min = options && (options[3] & 0x20000000) ? 2 : 4;
        int mag = options && (options[3] & 0x20000000) ? 0 : 1;
        {
            EmWord mode;
            EmWord bias;
            register EmWord levels __asm__("$2");
            levels = image->levels - 1;
            mode = ((EmWord)min << 6) | ((EmWord)mag << 5);
            __asm__("" : "+r"(mode));
            bias = 0xffffffe200000000ULL;
            levels <<= 2;
            levels |= bias;
            bits = levels | mode;
        }
    } else {
        int filter = options && (options[3] & 0x20000000) ? 0 : 1;
        {
            EmWord f = filter;
            bits = (f << 5) | (f << 6);
        }
    }
    EM_REG(20);
    if (image->flags & 1)
        bits = addr[0] | ((EmWord)width[0] << 14) | 0x1300000 | ((EmWord)PowerOf2(image->width) << 26) |
               ((EmWord)PowerOf2(image->height) << 30) | (1ULL << 34) | ((EmWord)image->palette << 37) |
               (1ULL << 63);
    else
        bits = addr[0] | ((EmWord)width[0] << 14) | ((EmWord)PowerOf2(image->width) << 26) |
               ((EmWord)PowerOf2(image->height) << 30) | (1ULL << 34);
    EM_REG(6);
    bits = image->flags & 2 ? EM_MIP(1) : 0;
    EM_REG(52);
    bits = (image->flags & 2) && image->levels >= 4 ? EM_MIP(4) : 0;
    EM_REG(54);
    {
        register int u __asm__("$6") = image->clampS ? 2 : 0;
        EmWord w = (EmWord)(image->width - 1) << 14;
        EmWord h = (EmWord)(image->height - 1) << 34;
        if (image->clampT) {
            register EmWord tmp __asm__("$3") = u | h;
            register EmWord other __asm__("$2") = w | 8;
            bits = tmp | other;
        } else
            bits = u | w | h;
    }
    EM_REG(8);
}

#undef EM_STAGE
#undef EM_MIP
#undef EM_REG

/**
 * Loads a texture into the next free slot and returns that slot. The name is passed as an address
 * in an int.
 *
 * @param name Address of the file name.
 * @param texData Address of the option words.
 * @param outid Receives the texture slot.
 */
void emLoadTextureAddr(int name, int texData, int *outid) {
    TexBuf *tb = thistexbuf;
    *outid = tb->nextid--;
    emLoadTexture(*outid, (char *)name, (void *)texData);
}

/**
 * Loads a numbered texture from the textures folder unless it is already loaded.
 *
 * @param num Texture number.
 * @param tex Texture option bytes. Byte 12 becomes the slot flags.
 * @param outid Receives the texture slot. May be null.
 */
void emLoadTextureNum(int num, u8 *tex, int *outid) {
    char buf[1008];
    if (texids[num] >= 0) {
        if (outid) {
            *outid = texids[num];
        }
        return;
    }
    thistexbuf->flags[thistexbuf->nextid] = tex[12];
    texids[num] = thistexbuf->nextid--;
    sprintf(buf, "host0:textures/%04d.qpm", num);
    emLoadTexture(texids[num], buf, tex);
    if (outid) {
        *outid = texids[num];
    }
}

/**
 * Loads a texture by file name into the next free slot.
 *
 * @param name File name of the texture.
 * @param tex Option words.
 * @param outid Receives the texture slot.
 */
void emLoadTextureName(char *name, void *tex, int *outid) {
    TexBuf *tb = thistexbuf;
    int id = tb->nextid--;
    emLoadTexture(id, name, tex);
    *outid = id;
}
__asm__(
    "\t.pushsection .text,\"ax\",@progbits\n"
    "\t.p2align 3\n"
    "\t.popsection\n"
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.align 4\n"
    "\t.popsection\n"
);
