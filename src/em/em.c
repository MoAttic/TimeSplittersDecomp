/* TimeSplitters (USA) v2.00, em/em.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *entries;
    void *texs;
    u8 map[6144];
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
void emLoadTexture();

#ifdef VERSION_EU
__asm__(".include \"asm/data/em/em.c.0/data.0000_0530.s\"");
TexBuf texbuf[5] __attribute__((section(".data"))) = {{0}};
u32 pTex[38] __attribute__((section(".data"))) = {0};
#elif defined(VERSION_US_1_1)
__asm__(".include \"asm/data/em/em.c.0/data.0000_04f0.s\"");
TexBuf texbuf[5] __attribute__((section(".data"))) = {{0}};
u32 pTex[38] __attribute__((section(".data"))) = {0};
#else
__asm__(".include \"asm/data/em/em.c.0/data.s\"");
__asm__(".include \"asm/data/em/em.c.0/data.p1.0000_04d0.s\"");

TexBuf texbuf[5] __attribute__((section(".data.p1"))) = {{0}};
u32 pTex[38] __attribute__((section(".data.p1"))) = {0};
#endif

TexBuf *thistexbuf __attribute__((section(".sdata"))) = &texbuf[0];
static int em_sdata_pad __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/em/em.c.0/sdata.0008_0014.s\"");
#else
__asm__(".include \"asm/data/em/em.c.0/sdata.0008_000c.s\"");
#endif

short texids[5008] __attribute__((section(".bss")));

void emResetTexBuffer(int idx) {
    TexBuf *tb = &texbuf[idx];
    memset(tb->texs, 0, tb->maxtex * 40);
    memset(tb->map, 0, 6144);
    memset(tb->flags, 0, 512);
    tb->nextid = tb->maxtex - 1;
}

void emCreateTexBuffer(int idx, int start, int count, int maxtex) {
    TexBuf *tb = &texbuf[idx];
    tb->start = start;
    tb->count = count;
    tb->maxtex = maxtex;
    tb->entries = memAlloc(((maxtex << 7) + 15) & ~15, 1);
    tb->texs = memAlloc((tb->maxtex * 40 + 15) & ~15, 1);
    emResetTexBuffer(idx);
}

void emSelectTexBuffer(int idx) {
    thistexbuf = &texbuf[idx];
}

void emRestart(void) {
    emSelectTexBuffer(0);
}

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

__asm__(".include \"asm/fn/emPrintStats.s\"");
__asm__(".include \"asm/fn/emGetNextPos.s\"");

int GSBufferWidth(int *tex) {
    int w = tex[1];
    int res;
    if ((u32)w > 64) {
        res = (u32)w >> 6;
    } else {
        res = (((u8 *)tex)[36] & 1) ? 2 : 1;
    }
    return res;
}

extern char emDmaTimeoutMsg1[];
extern char emDmaTimeoutMsg2[];
__asm__(".pushsection .rodata\n.set emDmaTimeoutMsg1, .\n.set emDmaTimeoutMsg2, . + 64\n.popsection");
__asm__(".include \"asm/data/em/em.c.0/rodata.0000_0080.s\"");

#define D2_CHCR ((volatile u32 *)0x1000a000)
#define D2_MADR ((volatile u32 *)0x1000a010)
#define D2_QWC ((volatile u32 *)0x1000a020)
int scePrintf(const char *fmt, ...);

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
__asm__(".include \"asm/fn/emLoadTexture.s\"");

void emLoadTextureAddr(int a0, int a1, int *outid) {
    TexBuf *tb = thistexbuf;
    *outid = tb->nextid--;
    emLoadTexture(*outid, (char *)a0, (void *)a1);
}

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
