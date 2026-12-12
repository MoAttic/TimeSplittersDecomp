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
__asm__(".include \"asm/fn/bossMake.s\"");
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
__asm__(".include \"asm/fn/vblIntHandler.s\"");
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
