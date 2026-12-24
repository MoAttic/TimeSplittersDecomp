#include "../../include/ps2regs.h"
#include "../../include/em_layout.h"
#include "../../include/em.h"
/* TimeSplitters (USA) v2.00, em/em.c. */
#include "../../include/boss.h"
#include "../../include/lv.h"
int powerOf2(int);



void *memAlloc(int size, int align);
void *memset(void *dst, int val, unsigned int size);
int sprintf(char *s, const char *fmt, ...);

#ifdef VERSION_EU
__asm__(".include \"asm/data/em/em.c.0/data.0000_0530.s\"");
TexCache texbuf[5] __attribute__((section(".data"))) = {{0}};
u32 emTexPad[14] __attribute__((section(".data"))) = {0};
u32 pTex[24] __attribute__((section(".data"))) = {0};
#elif defined(VERSION_US_1_1)
__asm__(".include \"asm/data/em/em.c.0/data.0000_04f0.s\"");
TexCache texbuf[5] __attribute__((section(".data"))) = {{0}};
u32 emTexPad[14] __attribute__((section(".data"))) = {0};
u32 pTex[24] __attribute__((section(".data"))) = {0};
#else
__asm__(".include \"asm/data/em/em.c.0/data.s\"");
__asm__(".include \"asm/data/em/em.c.0/data.p1.0000_04d0.s\"");

TexCache texbuf[5] __attribute__((section(".data.p1"))) = {{0}};
u32 emTexPad[14] __attribute__((section(".data.p1"))) = {0};
u32 pTex[24] __attribute__((section(".data.p1"))) = {0};
#endif

TexCache *thistexbuf __attribute__((section(".sdata"))) = &texbuf[0];
static int em_sdata_pad __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/em/em.c.0/sdata.0008_0014.s\"");
#else
__asm__(".include \"asm/data/em/em.c.0/sdata.0008_000c.s\"");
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
 * @behavior Loops over the current buffer's pages into a local that is discarded; no side effects.
 */
void emPrintStats(void) {
    int i;
    int count = 0;
    for (i = 0; i < thistexbuf->count; i++) {
        register TexCache *tb = thistexbuf;
        register int flags __asm__("$2");
        register char *entry __asm__("$2");
        int used;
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



__asm__(".include \"asm/data/em/em.c.0/rodata.0000_0080.s\"");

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


void imageLoadFromMem(char *, EmImage *);
void imageLoad(char *, EmImage *);
void sceDmaGetChan(int);
void sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
void FlushCache(int);
void WaitSema(int);
void sceGsSyncPath(int, int);
void SignalSema(int);
#ifdef VERSION_US_1_1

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

#ifdef VERSION_US_1_1
            {
                int sid = gsavail_sid;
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
            int sid = gsavail_sid;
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
__asm__(
    "\t.pushsection .text,\"ax\",@progbits\n"
    "\t.p2align 3\n"
    "\t.popsection\n"
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.align 4\n"
    "\t.popsection\n"
);
