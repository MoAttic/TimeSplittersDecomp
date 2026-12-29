#include "../../include/ps2regs.h"
#include "../../include/eesync.h"
#include "../../include/em_layout.h"
#include "../../include/em.h"
/* TimeSplitters (USA) v2.00, em/em.c. */
#include "../../include/boss.h"
#include "../../include/lv.h"
int powerOf2(int);



void *memAlloc(int size, int align);
void *memset(void *dst, int val, unsigned int size);
int sprintf(char *s, const char *fmt, ...);

/* tsizes starts on a 128 byte boundary, which in US 1.1 and EU leaves zero bytes ahead of it. */
#ifdef VERSION_EU
/** Zero words that bring tsizes to its 128 byte boundary. */
u32 emDataAlign[24] __attribute__((section(".data"))) = {0};
#define EM_DATA __attribute__((section(".data")))
#elif defined(VERSION_US_1_1)
/** Zero words that bring tsizes to its 128 byte boundary. */
u32 emDataAlign[8] __attribute__((section(".data"))) = {0};
#define EM_DATA __attribute__((section(".data")))
#else
#define EM_DATA __attribute__((section(".data.p1")))
#endif

/**
 * Every texture size that can be placed in GS memory.
 *
 * @behavior Each row gives a footprint, the used bits it occupies and the block offsets to try.
 */
TexSize tsizes[28] EM_DATA = {
    {16, 16, 0x80000000, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
        16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31}},
    {16, 32, 0xa0000000, {0, 1, 4, 5, 8, 9, 12, 13, 16, 17, 20, 21, 24, 25, 28, 29}},
    {16, 64, 0xa0a00000, {0, 1, 4, 5, 16, 17, 20, 21}},
    {16, 128, 0xa0a00000, {0, 1, 4, 5, 16, 17, 20, 21}},
    {32, 16, 0xc0000000, {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30}},
    {32, 32, 0xf0000000, {0, 4, 8, 12, 16, 20, 24, 28}},
    {32, 64, 0xf0f00000, {0, 4, 16, 20}},
    {32, 128, 0xf0f00000, {0, 4, 16, 20}},
    {32, 256, 0xf0f00000, {0, 4, 16, 20}},
    {64, 16, 0xcc000000, {0, 2, 8, 10, 16, 18, 24, 26}},
    {64, 32, 0xff000000, {0, 8, 16, 24}},
    {64, 64, 0xffff0000, {0, 16}},
    {64, 128, 0xffff0000, {0, 16}},
    {64, 256, 0xffff0000, {0, 16}},
    {128, 16, 0xcc00cc00, {0, 2, 8, 10}},
    {128, 32, 0xff00ff00, {0, 8}},
    {128, 64, 0xffffffff, {0}},
    {128, 128, 0xffffffff, {0}},
    {128, 256, 0xffffffff, {0}},
    {128, 512, 0xffffffff, {0}},
    {256, 32, 0xff00ff00, {0}},
    {256, 64, 0xffffffff, {0}},
    {256, 128, 0xffffffff, {0}},
    {256, 256, 0xffffffff, {0}},
    {256, 512, 0xffffffff, {0}},
    {512, 64, 0xffffffff, {0}},
    {512, 128, 0xffffffff, {0}},
    {512, 512, 0xffffffff, {0}},
};

/** The five texture buffers; emReset creates one or all five. */
TexCache texbuf[5] EM_DATA = {{0}};
/** Zero words between texbuf and pTex that no code reads. */
u32 emTexPad[14] EM_DATA = {0};
/** Load image packet that emLoadTexture fills for each upload. */
u32 pTex[24] EM_DATA = {0};

#undef EM_DATA

TexCache *thistexbuf __attribute__((section(".sdata"))) = &texbuf[0];
static int em_sdata_pad __attribute__((section(".sdata"))) = 0;
/** A three letter tag in the small data that no code reads. */
char emMemTag[4] __attribute__((section(".sdata"))) = "mem";
#ifdef VERSION_US_1_1
/** Upload stage of the mip levels, written only by US 1.1. */
int li1 __attribute__((section(".sdata"))) = 0;
/** Upload stage of the palette, written only by US 1.1. */
int li2 __attribute__((section(".sdata"))) = 0;
#endif

short texids[5008] __attribute__((section(".bss")));

/**
 * Forgets every texture held by a texture buffer.
 *
 * @behavior Zeroes the texture records, page map and slot flags and restarts slot allocation at
 *   maxtex-1, counting down. The texids cache is not touched.
 * @param idx texture buffer index, 0 to 4; not range checked
 */
void emResetTexBuffer(int idx) {
    TexCache *tb = &texbuf[idx];
    memset(tb->texs, 0, tb->maxtex * 40);
    memset(tb->map, 0, sizeof(tb->map));
    memset(tb->flags, 0, 512);
    tb->nextid = tb->maxtex - 1;
}

/**
 * Defines a texture buffer over a range of GS pages and allocates its records.
 *
 * @behavior Stores the range, allocates a 128 byte draw packet and a 40 byte record per texture,
 *   then resets the buffer.
 * @param idx texture buffer index, 0 to 4
 * @param start first GS page
 * @param count number of pages
 * @param maxtex number of texture slots
 * @hazard The allocations are not checked.
 */
void emCreateTexBuffer(int idx, int start, int count, int maxtex) {
    TexCache *tb = &texbuf[idx];
    tb->start = start;
    tb->count = count;
    tb->maxtex = maxtex;
    tb->entries = memAlloc(((maxtex << 7) + 15) & ~15, 1);
    tb->texs = memAlloc((tb->maxtex * 40 + 15) & ~15, 1);
    emResetTexBuffer(idx);
}

/**
 * Chooses the texture buffer that loads and draws use.
 *
 * @behavior Sets thistexbuf.
 * @param idx texture buffer index, 0 to 4; not range checked
 */
void emSelectTexBuffer(int idx) {
    thistexbuf = &texbuf[idx];
}

/**
 * Returns texture selection to the main buffer for a restart.
 *
 * @behavior Selects texture buffer 0; loaded textures are kept.
 */
void emRestart(void) {
    emSelectTexBuffer(0);
}

/**
 * Rebuilds the texture buffers for a new level.
 *
 * @behavior Marks 5000 texture numbers as unloaded, creates five buffers on level 102 or one large
 *   buffer otherwise, and selects buffer 0.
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

/**
 * Counts used texture pages, as the remains of a debug printout.
 *
 * @behavior Counts palette pages up and pixel pages down over the current buffer into a local that is
 *   discarded; no side effects.
 */
void emPrintStats(void) {
    int i;
    short count = 0;
    /* The stats output is absent; only the page tests remain in the program. */
    for (i = 0; i < thistexbuf->count; i++) {
        if (thistexbuf->map[i].flags & 1)
            count++;
        else if (thistexbuf->map[i].flags & 2)
            count--;
    }
    for (i = thistexbuf->count - 1; i >= 0; i--) {
    }
}

/**
 * Allocates GS memory for a texture level or palette in the current buffer.
 *
 * @behavior Marks page slots used. A palette shares a palette page holding up to 8; pixel data
 *   reuses a page of the same size class or takes an empty one.
 * @param tex texture record as words; receives the address in word 4, or the palette address in
 *   word 6
 * @param palette non-zero to place a palette, zero to place the pixels
 * @param unused ignored
 * @return 1 when placed or when the size is unsupported (address 0), 0 when no page is free
 * @hazard A texture spanning several pages does not check that the following pages are free or
 *   inside the buffer.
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
            height = 1 << powerOf2(((u16 *)tex)[1]);
        } else {
            pageWidth = 128;
            pageHeight = 64;
            width = tex[1] * 2;
            height = 2 << powerOf2(((u16 *)tex)[1]);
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
        pages = layout->width > pageWidth ? layout->width / pageWidth : 1;
        if (layout->height > pageHeight)
            pages *= layout->height / pageHeight;

        for (i = 0; i < thistexbuf->count; i++) {
            if ((thistexbuf->map[i].flags & 2) && thistexbuf->map[i].layout == layout &&
                thistexbuf->map[i].used != 0xffffffffu) {
                for (j = 0; j < 32; j++) {
                    unsigned offset = layout->order[j];
                    u32 bits = mask >> offset;
                    if (!(thistexbuf->map[i].used & bits)) {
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
 * Gets the GS buffer width for a texture level.
 *
 * @behavior Divides a stride above 64 pixels by 64, else picks a minimum width.
 * @param tex texture record as words; word 1 is the row stride in pixels
 * @return the width in 64 pixel units; 2 for a small paletted texture, else at least 1
 */
int gsBufferWidth(int *tex) {
    int w = tex[1];
    int res;
    if ((u32)w > 64) {
        res = (u32)w >> 6;
    } else {
        res = (((EmTex *)tex)->flags & 1) ? 2 : 1;
    }
    return res;
}



/** Message printed when channel 2 stays busy before the load packet is sent. */
char emDmaTimeoutMsg1[64] __attribute__((section(".rodata"))) =
    "sjeGsExecLoadImage: DMA Ch.2 does not terminate (before)\n";
/** Message printed when channel 2 stays busy after the load packet is sent. */
char emDmaTimeoutMsg2[64] __attribute__((section(".rodata"))) =
    "sjeGsExecLoadImage: DMA Ch.2 does not terminate (during)\n";

#define D2_CHCR ((volatile u32 *)EE_D2_CHCR)
#define D2_MADR ((volatile u32 *)EE_D2_MADR)
#define D2_QWC ((volatile u32 *)EE_D2_QWC)
int scePrintf(const char *fmt, ...);

/**
 * Uploads an image to GS memory through DMA channel 2.
 *
 * @behavior Waits for the channel, sends the 6 quadword load packet, waits again and starts the
 *   pixel transfer without waiting for it to end.
 * @param packet image load packet; its pixel quadword count is read from it
 * @param data pixel data to upload
 * @return 0 once the pixel transfer has started, -1 on timeout
 * @note Both waits share one limit of about 100000 polls; a timeout prints a message.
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
    EE_SYNC();
    while (*D2_CHCR & 0x100) {
        if (i++ > 100000) {
            scePrintf(emDmaTimeoutMsg2);
            return -1;
        }
    }
    *D2_QWC = (int)(((unsigned long long *)packet)[10] & 0x7fff);
    *D2_MADR = (u32)data & 0x0fffffff;
    *D2_CHCR = 0x101;
    EE_SYNC();
    return 0;
}


void imageLoadFromMem(char *, EmImage *);
void imageLoad(char *, EmImage *);
void *sceDmaGetChan(int);
void sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
void FlushCache(int);
int WaitSema(int);
void sceGsSyncPath(int, int);
int SignalSema(int);
#ifdef VERSION_US_1_1
/* Upload stage markers, stored in order around each call so a stall can be located. */
#define EM_STAGE(n, v) (*(volatile int *)&li##n = (v))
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
 * Loads a texture into a slot of the current buffer and prepares its draw packet.
 *
 * @behavior Decodes the image, allocates and uploads each mip level and the palette under
 *   gsavail_sid, then builds the slot's filter, texture, mipmap and clamp register packet.
 * @param id slot index in the current buffer
 * @param name file path, or the image data when loading from memory
 * @param params option words, or null: word 1 clamp s, word 2 clamp t, word 3 flags (0x10000000
 *   from memory, 0x20000000 nearest filtering)
 * @note Levels that do not fit are dropped. A level whose stride is not a multiple of 8 or height
 *   not of 4 is counted but not uploaded.
 * @note US 1.1 records the current step of each upload in li1 (mip levels) and li2 (palette).
 * @hazard `id` and the mip count are not range checked.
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
        imageLoadFromMem(name, image);
    else
        imageLoad(name, image);
    if (image->flags & 1)
        emGetNextPos((int *)image, 1, 0);
    level = *image;
    i = 0;
    while (i < image->levels) {
        int size;
        if (!emGetNextPos((int *)&level, 0, 0))
            level.address = 0;
        addr[i] = level.address;
        width[i] = gsBufferWidth((int *)&level);
        if (!level.address)
            goto end;
        sceDmaGetChan(2);
        if (!(level.stride & 7) && !(level.height & 3)) {
            sceGsSetDefLoadImage(pTex, addr[i], width[i], image->flags & 1 ? 19 : 0, 0, 0, level.stride,
                                 level.height);
            FlushCache(0);
            EM_STAGE(1, 1);
            WaitSema(gsavail_sid);
            sjeGsExecLoadImage(pTex, level.pixels);
            EM_STAGE(1, 2);
            sceGsSyncPath(0, 0);
            SignalSema(gsavail_sid);
            EM_STAGE(1, 3);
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
        WaitSema(gsavail_sid);
        sjeGsExecLoadImage(pTex, image->colors);
        EM_STAGE(2, 2);
        sceGsSyncPath(0, 0);
        SignalSema(gsavail_sid);
        EM_STAGE(2, 3);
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
            EmWord levels;
            levels = image->levels - 1;
            mode = ((EmWord)min << 6) | ((EmWord)mag << 5);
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
        bits = addr[0] | ((EmWord)width[0] << 14) | 0x1300000 | ((EmWord)powerOf2(image->width) << 26) |
               ((EmWord)powerOf2(image->height) << 30) | (1ULL << 34) | ((EmWord)image->palette << 37) |
               (1ULL << 63);
    else
        bits = addr[0] | ((EmWord)width[0] << 14) | ((EmWord)powerOf2(image->width) << 26) |
               ((EmWord)powerOf2(image->height) << 30) | (1ULL << 34);
    EM_REG(6);
    bits = image->flags & 2 ? EM_MIP(1) : 0;
    EM_REG(52);
    bits = (image->flags & 2) && image->levels >= 4 ? EM_MIP(4) : 0;
    EM_REG(54);
    {
        int u = image->clampS ? 2 : 0;
        EmWord w = (EmWord)(image->width - 1) << 14;
        EmWord h = (EmWord)(image->height - 1) << 34;
        if (image->clampT) {
            EmWord tmp = u | h;
            EmWord other = w | 8;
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
 * Loads a texture into the next slot, taking its pointers as integers.
 *
 * @behavior Takes the next slot of the current buffer and calls emLoadTexture.
 * @param name address of the file path or image data
 * @param texData address of the option words, or 0
 * @param outid receives the slot
 * @hazard Running out of slots is not detected.
 */
void emLoadTextureAddr(int name, int texData, int *outid) {
    TexCache *tb = thistexbuf;
    *outid = tb->nextid--;
    emLoadTexture(*outid, (char *)name, (void *)texData);
}

/**
 * Loads a numbered game texture once and returns its slot.
 *
 * @behavior On first use records option byte 12 as the slot flags, takes a slot, caches it in
 *   texids and loads `host0:textures/NNNN.qpm`; later calls only return the cached slot.
 * @param num texture number, below 5000; not range checked
 * @param tex option bytes as for emLoadTexture; MUST NOT be null on a first load
 * @param outid receives the slot; may be null
 * @note The cache does not record which buffer holds the slot.
 * @hazard Running out of slots is not detected.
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
 * Loads a texture by file path into the next slot.
 *
 * @behavior Takes the next slot of the current buffer and calls emLoadTexture; nothing is cached.
 * @param name file path, or image data when the options ask for a memory load
 * @param tex option words, or null
 * @param outid receives the slot
 * @hazard Running out of slots is not detected.
 */
void emLoadTextureName(char *name, void *tex, int *outid) {
    TexCache *tb = thistexbuf;
    int id = tb->nextid--;
    emLoadTexture(id, name, tex);
    *outid = id;
}
