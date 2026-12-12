/* TimeSplitters (USA) v2.00, boss/boss.c. */

typedef struct {
    unsigned char pad0[128];
    unsigned int madr;
} DmaChan;

extern unsigned char db[];
extern int gsdone_sid;
extern int alarm_activated;
extern volatile int li5;
extern int lognum;
extern int parmfound;
extern int myargc;
extern char **myargv;
extern DmaChan *dmaSpr;
extern unsigned char membuffer[];

void sceGsSwapDBuff(void *dbuff, int buf);
void sceGsSetHalfOffset(void *draw, short c1, short c2, short dy);
int strlen(const char *s);
int strcasecmp(const char *s1, const char *s2);
int iSignalSema(int sid);
void sceDmaSendN(DmaChan *ch, void *addr, int size);
void bossMake(void);
void trigMake(void);
void memMake(void *buf, int size);
void packfileMake(void);
void profileMake(void);
void windowMake(void);
void joyMake(void);
void soundMake(void);
void musicMake(void);
void mcardMake(void);
void mcseqMake(void);
void ilinkMake(void);
void cheatsMake(void);
void signonMake(void);
void frontmpgMake(void);
void mapmakerMake(void);

__asm__(".include \"asm/data/boss/boss.c.0/data.s\"");
__asm__(".pushsection .rodata\n"
        ".set bossIopImage, .\n.set bossModule1, . + 32\n.set bossModule2, . + 64\n"
        ".set bossModule3, . + 96\n.set bossModule4, . + 128\n.set bossModule5, . + 160\n"
        ".set bossModule6, . + 192\n.set bossModule7, . + 224\n.set bossModule8, . + 256\n"
        ".popsection");
__asm__(".include \"asm/data/boss/boss.c.0/rodata.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/sdata.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/sbss.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/bss.s\"");

#ifdef VERSION_US_1_1
void logevent(int event) {
    lognum++;
}
#endif

int bossCheckParm(const char *parm) {
    int i;
    for (i = 1; i < myargc; i++) {
        if (strcasecmp(parm, myargv[i]) == 0) {
            parmfound = i;
            return i;
        }
    }
    parmfound = 0;
    return 0;
}

int bossIsNextParm(void) {
    if (parmfound > 0 && parmfound + 1 < myargc && myargv[parmfound + 1][0] != '-') {
        return 1;
    }
    return 0;
}

char *bossGetNextParm(void) {
    if (bossIsNextParm()) {
        parmfound++;
        return myargv[parmfound];
    }
    return 0;
}
void bossMakeAll(void) {
    bossMake();
    trigMake();
#ifdef VERSION_EU
    memMake(membuffer, 0x1ac4400);
#elif defined(VERSION_US_1_1)
    memMake(membuffer, 0x1ae5c00);
#else
    memMake(membuffer, 0x1ae1c00);
#endif
    packfileMake();
    profileMake();
    windowMake();
    joyMake();
    soundMake();
    musicMake();
    mcardMake();
    mcseqMake();
    ilinkMake();
    cheatsMake();
    signonMake();
    frontmpgMake();
    mapmakerMake();
}
void sceGsSetDefDBuff(void *dbuff, short psm, short w, short h, short ztest, short zpsm, short clear);

void sjeGsSetDefDBuff(short psm, short w, short h, short ztest, short zpsm, short clear, int fill) {
    unsigned long *p = (unsigned long *)db;
    sceGsSetDefDBuff(p, psm, w, h, ztest, zpsm, clear);
    p[3] = (p[3] & ~0xfffUL) | 676;
    p[24] = fill;
    p[54] = fill;
    p[8] = (p[8] & ~0xfffUL) | ((unsigned long)(unsigned int)p[3] & 0xfff);
}
void sjeGsSetHalfOffset(int buf, int dy) {
    void *draw = buf ? (db + 0x150) : (db + 0x60);
    sceGsSetHalfOffset(draw, 2048, 2048, (short)dy);
}
void sjeGsSwapDBuff(int buf) {
    sceGsSwapDBuff(db, buf);
}
typedef struct {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} BossSemaParam;
extern char bossIopImage[];
extern char bossModule1[];
extern char bossModule2[];
extern char bossModule3[];
extern char bossModule4[];
extern char bossModule5[];
extern char bossModule6[];
extern char bossModule7[];
extern char bossModule8[];
extern DmaChan *dmaVif1;
extern int gsstart_sid;
extern int gsavail_sid;
extern int bufffree_sid;
void sceSifInitRpc(int mode);
int sceCdInit(int mode);
int sceCdMmode(int mode);
int sceSifRebootIop(const char *img);
int sceSifSyncIop(void);
int sceFsReset(void);
int sceCdDiskReady(int mode);
int sceSifLoadModule(const char *name, int args, const char *argp);
void sceGsResetPath(void);
void sceDmaReset(int mode);
DmaChan *sceDmaGetChan(int id);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void clearvram(int a, int b, int c, int d);
int CreateSema(BossSemaParam *p);
int AddIntcHandler(int cause, int (*handler)(void), int next);
int vblIntHandler(void);
int gsIntHandler(void);

typedef struct {
    unsigned int dir : 1;
    unsigned int pad1 : 1;
    unsigned int mod : 2;
    unsigned int asp : 2;
    unsigned int tte : 1;
    unsigned int rest : 25;
} BossChcr;
void bossMake(void) {
    BossSemaParam sema;
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(1);
    while (!sceSifRebootIop(bossIopImage)) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(1);
    sceFsReset();
    sceCdDiskReady(0);
    while (sceSifLoadModule(bossModule1, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule2, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule3, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule4, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule5, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule6, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule7, 0, 0) < 0) {
    }
    while (sceSifLoadModule(bossModule8, 0, 0) < 0) {
    }
    sceGsResetPath();
    sceDmaReset(1);
    dmaVif1 = sceDmaGetChan(1);
    ((BossChcr *)dmaVif1)->tte = 0;
    dmaSpr = sceDmaGetChan(8);
#ifdef VERSION_EU
    sceGsResetGraph(0, 1, 3, 1);
    clearvram(0, 0, 0, 0);
    sjeGsSetDefDBuff(2, 640, 256, 2, 50, 0, 1);
#else
    sceGsResetGraph(0, 1, 2, 1);
    clearvram(0, 0, 0, 0);
    sjeGsSetDefDBuff(2, 640, 224, 2, 50, 0, 1);
#endif
    ((unsigned long *)db)[24] = 1;
    ((unsigned long *)db)[54] = 1;
    sema.maxCount = 1;
    sema.initCount = 0;
    gsstart_sid = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 0;
    gsdone_sid = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 1;
    gsavail_sid = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 1;
    bufffree_sid = CreateSema(&sema);
    while (!AddIntcHandler(3, vblIntHandler, 0)) {
    }
    while (!AddIntcHandler(0, gsIntHandler, 0)) {
    }
}
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size) {
    dmaSpr->madr = spraddr & 0x0fffffff;
    sceDmaSendN(dmaSpr, addr, size >> 4);
}
void bossTurtleCpu(void) {
}

void bossTurtleGs(void) {
}

__asm__(".include \"asm/fn/bossMainLoop.s\"");
void bossScreenDump(void) {
}

typedef struct {
    int busy;
    int frame;
    int count;
} BossDbInfo;
extern volatile BossDbInfo dbinfo[2];
__asm__(".include \"asm/fn/cpuMain.s\"");
void lockupalarm(int id, int time, int arg) {
    alarm_activated = arg;
#ifdef VERSION_US_1_1
    li5 = 1;
    iSignalSema(gsdone_sid);
    li5 = 2;
#else
    iSignalSema(gsdone_sid);
#endif
}
__asm__(".include \"asm/fn/gsMain.s\"");
extern int gsdone;
extern int gsavail_sid;
extern int gsstart_sid;
extern int lastfrbuf;
extern int framedropcount;
extern volatile int framenum;
extern volatile int curgsdmabuf;
void timeTickRetrace(void);
int iPollSema(int sid);
int vblIntHandler(void) {
    int ready0;
    int ready1;
    timeTickRetrace();
#ifdef VERSION_US_1_1
    if (gsdone) {
#else
    if (gsdone && iPollSema(gsavail_sid)) {
#endif
        ready0 = 0;
        ready1 = 0;
        lastfrbuf = 1 - lastfrbuf;
        if (framedropcount) {
            framedropcount--;
        }
        sjeGsSetHalfOffset(lastfrbuf != 0, framedropcount ? 0 : (framenum & 1));
        sjeGsSwapDBuff(lastfrbuf);
        iSignalSema(gsavail_sid);
        if (dbinfo[0].busy == 0) {
            int d = dbinfo[0].frame - 128;
            int t = framenum - d;
            t %= 128;
            ready0 = t >= 2;
        }
        if (dbinfo[1].busy == 0) {
            int d = dbinfo[1].frame - 128;
            int t = framenum - d;
            t %= 128;
            ready1 = t >= 2;
        }
        if (ready0 && ready1) {
            if (dbinfo[0].frame < dbinfo[1].frame) {
                ready0 = 0;
            } else {
                ready1 = 0;
            }
        }
        if (ready0) {
            curgsdmabuf = 0;
            iSignalSema(gsstart_sid);
        } else if (ready1) {
            curgsdmabuf = 1;
            iSignalSema(gsstart_sid);
        }
    } else {
        framedropcount = 30;
    }
    __asm__ volatile(".set push\n\t.set arch=r5900\n\tsync\n\tei\n\t.set pop");
    return 1;
}
int gsIntHandler(void) {
#ifdef VERSION_US_1_1
    logevent(20);
#endif
    *(volatile unsigned long long *)0x12001000 = 1;
    iSignalSema(gsdone_sid);
    __asm__ volatile(".set push\n\t.set arch=r5900\n\tsync\n\tei\n\t.set pop");
    return 1;
}
#ifndef VERSION_US_1_1
void checkstring(const char *s) {
    int len;
    if (s != 0) {
        len = strlen(s);
        if (len > 0) {
            do {
                len--;
            } while (len != 0);
        }
    }
}
#endif
__asm__(".include \"asm/fn/main.s\"");
typedef struct {
    unsigned int words[4];
} GsPacket;

extern unsigned char base_ptr[];
DmaChan *sceDmaGetChan(int channel);
void sceGifPkInit(GsPacket *packet, void *base);
void sceGifPkReset(GsPacket *packet);
void sceGifPkAddGsData(GsPacket *packet, unsigned long long data);
void sceGifPkTerminate(GsPacket *packet);
int sceGifPkSize(GsPacket *packet);
void FlushCache(int mode);
int sceGsSyncPath(int mode, int timeout);

void clearvram(int red, int green, int blue, int alpha) {
    unsigned long long r = red & 0xff;
    register unsigned long long g __asm__("$18") = green & 0xff;
    unsigned long long b = blue & 0xff;
    unsigned long long a = alpha & 0xff;
    GsPacket packet;
    DmaChan *gif = sceDmaGetChan(2);
    unsigned int address;

    sceGifPkInit(&packet, base_ptr);
    sceGifPkReset(&packet);
    sceGifPkAddGsData(&packet, 0x1000000000008009ULL);
    sceGifPkAddGsData(&packet, 14);
    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, 26);
    sceGifPkAddGsData(&packet, 0x100000);
    sceGifPkAddGsData(&packet, 76);
    sceGifPkAddGsData(&packet, 0);
    sceGifPkAddGsData(&packet, 24);
    sceGifPkAddGsData(&packet, 0x0400000004000000ULL);
    sceGifPkAddGsData(&packet, 64);
    sceGifPkAddGsData(&packet, 0);
    sceGifPkAddGsData(&packet, 71);
    sceGifPkAddGsData(&packet, 6);
    sceGifPkAddGsData(&packet, 0);

    /* Keep the color packing after the packet setup calls in ee-gcc. */
    __asm__ volatile ("" : "+r" (g) : "m" (packet));
    g <<= 8;
    b <<= 16;
    r |= 0x3f80000000000000ULL;
    b |= g;
    a <<= 24;
    r |= b;
    sceGifPkAddGsData(&packet, r | a);

    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, 0);
    sceGifPkAddGsData(&packet, 4);
    sceGifPkAddGsData(&packet, 0x40004000);
    sceGifPkAddGsData(&packet, 4);
    sceGifPkTerminate(&packet);
    FlushCache(0);
    address = packet.words[1] & 0x0fffffff;
    sceDmaSendN(gif, (void *)address, sceGifPkSize(&packet));
    sceGsSyncPath(0, 0);
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
