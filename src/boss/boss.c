#include "../../include/ps2regs.h"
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
int strcasecmp(const char *lhs, const char *rhs);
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
/**
 * Counts a logged event in lognum. The event id itself is dropped.
 *
 * @param event Event id passed by the caller, unused.
 * @note Only built for us-1.1, where the GS thread calls it with small ids as a lockup trace.
 */
void logevent(int event) {
    lognum++;
}
#endif

/**
 * Looks for a command line argument by name, case insensitively, and remembers where it was found.
 *
 * @param parm Argument text to look for.
 * @return Index of the matching argument, or 0 when absent.
 * @note Sets parmfound to the index or 0, so bossIsNextParm and bossGetNextParm read the value
 *   that follows.
 */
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

/**
 * Tells whether the argument after the last found one is a value rather than another switch.
 *
 * @return 1 when a value follows and does not start with a dash, else 0.
 */
int bossIsNextParm(void) {
    if (parmfound > 0 && parmfound + 1 < myargc && myargv[parmfound + 1][0] != '-') {
        return 1;
    }
    return 0;
}

/**
 * Consumes and returns the value argument after the last found switch.
 *
 * @return The value string, or 0 when none follows.
 * @note Advances parmfound, so repeated calls walk a list of values.
 */
char *bossGetNextParm(void) {
    if (bossIsNextParm()) {
        parmfound++;
        return myargv[parmfound];
    }
    return 0;
}
/**
 * Boot time constructor chain that creates every engine subsystem in dependency order.
 *
 * @note The memory pool size differs per version, with a different buffer length for eu, us-1.1
 *   and us-2.0.
 */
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

/**
 * Sets up the default GS double buffer description and patches in the engine's fill color and
 * tweaks.
 *
 * @param psm Pixel storage format of the frame buffers.
 * @param w Frame width in pixels.
 * @param h Frame height in pixels.
 * @param ztest Z test mode.
 * @param zpsm Z buffer pixel storage format.
 * @param clear Non zero to clear the frame buffer on swap.
 * @param fill Fill color written to both clear packets.
 * @note Forces a fixed value into the low 12 bits of a register word and mirrors it into the
 *   matching word of the second context.
 */
void sjeGsSetDefDBuff(short psm, short w, short h, short ztest, short zpsm, short clear, int fill) {
    unsigned long *p = (unsigned long *)db;
    sceGsSetDefDBuff(p, psm, w, h, ztest, zpsm, clear);
    p[3] = (p[3] & ~0xfffUL) | 676;
    p[24] = fill;
    p[54] = fill;
    p[8] = (p[8] & ~0xfffUL) | ((unsigned long)(unsigned int)p[3] & 0xfff);
}
/**
 * Sets the GS half pixel drawing offset for one of the two draw buffers.
 *
 * @param buf Which buffer to use, 0 or 1.
 * @param dy Vertical offset to add.
 */
void sjeGsSetHalfOffset(int buf, int dy) {
    void *draw = buf ? (db + 0x150) : (db + 0x60);
    sceGsSetHalfOffset(draw, 2048, 2048, (short)dy);
}
/**
 * Swaps the double buffers on the shared display buffer description.
 *
 * @param buf Index of the buffer to show.
 */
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
/**
 * Reboots the IOP, loads its eight modules, and creates the four frame sync semaphores and the
 * vblank and GS interrupt handlers.
 */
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
/**
 * Sends a block of scratchpad memory to main memory over the SPR DMA channel.
 *
 * @param spraddr Scratchpad address to read from.
 * @param addr Destination address in main memory.
 * @param size Size in bytes, a multiple of 16.
 * @note The size is converted to quadwords before the transfer.
 */
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size) {
    dmaSpr->madr = spraddr & 0x0fffffff;
    sceDmaSendN(dmaSpr, addr, size >> 4);
}
/**
 * Empty hook left from the profiling build of the CPU thread.
 */
void bossTurtleCpu(void) {
}

/**
 * Empty hook left from the profiling build of the GS thread.
 */
void bossTurtleGs(void) {
}

typedef unsigned int BossWord;
typedef struct {
    unsigned short qwc;
    unsigned char pad, id;
    BossWord next, reserved[2];
} BossTag;
typedef struct {
    int pad[4], flags;
} BossProp;
typedef struct {
    int index, left, top, right, bottom;
    unsigned char pad14[364];
    BossProp *prop;
    unsigned char pad184[1372];
    BossWord *matrix;
    unsigned char pad6e4[56];
} BossPlayer;
extern BossPlayer *players, *currentplayer;
extern int lvnumplayers, lvlevelnum, turtlecpu, turtlegs, gamestate;
extern BossTag *gfxtag;
extern unsigned int dmalists[2];
extern volatile int curcpudmabuf;
extern char ucode_loadstart[], ucode_loadend[];
/* The final VU program ends just beyond the last label in its unit. */
__asm__(".set ucode_loadend, _$NEWLDIR3 + 104");
extern int window[];
void profileTick(void);
void debugmenuTick(void);
void windowSet(int, int, int, int);
void ilinkTick(void);
void joySetShock(int, int, int);
void memdbTick(void);
void gameTick(void);
void lvTickBefore(void);
int camGetMode(void);
void lvTickPlayer(void);
void lvTickAfter(void);
void *memdbAlloc(int);
void dlSetClip(int, int, int, int);
int dlSetZB(int);
int lvGetBgCol(void);
void dlClearFB(int, int, int, int, int);
int ilinkGetStartLocalPlayerNum(void);
int ilinkGetNumLocalPlayers(void);
void lvGfx(void);
int dlSetBlend(int);
void dlFillRectangle(int, int, int, int, int);
void playerSetWindow(BossPlayer *);
void zbtestAdvanceAddPtr(void);
void zbtestAdvanceDrawPtr(void);
void guiLoadingGfx(void);
void debugmenuGfx(void);
void profileGfx(void);
void dlFinish(void);
#ifdef VERSION_EU
#define SCREEN_HEIGHT 256
#else
#define SCREEN_HEIGHT 224
#endif

/**
 * Runs one frame of CPU side work, ticking input, sound, game state and building the display list
 * for the GS thread.
 */
void bossMainLoop(void) {
    int i, port;
    register int qwc __asm__("$18");
    BossWord *p;
    currentplayer = players;
    profileTick();
    debugmenuTick();
    windowSet(0, 0, 639, SCREEN_HEIGHT - 1);
    ilinkTick();
    for (port = 0; port < 4; port++)
        joySetShock(port, 0, 0);
    memdbTick();
    gameTick();
    lvTickBefore();
    for (i = 0; i < lvnumplayers; i++) {
        currentplayer = &players[i];
        if (currentplayer->prop) {
            if (camGetMode() != 2 && lvlevelnum != 6)
                currentplayer->prop->flags &= ~(0x1000000 << i);
            else
                currentplayer->prop->flags |= 0x1000000 << i;
        }
        lvTickPlayer();
    }
    lvTickAfter();
    /* Keep the DMA tag writes in the order used by each display list. */
#ifdef VERSION_US_1_1
    {
        register int off __asm__("$3") = curcpudmabuf;
        register BossWord *lists __asm__("$2") = dmalists;
        register int ev __asm__("$4") = curcpudmabuf;
        off <<= 2;
        __asm__("" : : "r"(off), "r"(ev), "r"(lists));
        qwc = 5;
        __asm__("" : "+r"(off), "+r"(ev) : "r"(qwc));
        off += (int)lists;
        ev += 120;
        __asm__("" : : "r"(off), "r"(ev));
        gfxtag = (BossTag *)*(BossWord *)off;
        logevent(ev);
    }
    gfxtag->id = 48;
    {
        int len = (ucode_loadend - ucode_loadstart) >> 4;
        gfxtag->next = (BossWord)ucode_loadstart;
        gfxtag->qwc = len;
    }
    gfxtag++;
    p = memdbAlloc(48);
#else
    {
        register int bytes __asm__("$4");
        register BossTag *dma __asm__("$6");
        register char *start __asm__("$7");
        register int len __asm__("$3");
        dma = (BossTag *)dmalists[curcpudmabuf];
        start = ucode_loadstart;
        len = (ucode_loadend - start) >> 4;
        bytes = 48;
        gfxtag = dma;
        dma->id = 48;
        __asm__("" : : "r"(bytes), "r"(len), "r"(start) : "memory");
        qwc = 5;
        __asm__("" : : "r"(qwc) : "memory");
        gfxtag->next = (BossWord)start;
        gfxtag->qwc = len;
        gfxtag++;
        p = memdbAlloc(bytes);
    }
#endif
    gfxtag->id = 48;
    *p = 0x01000404;
    gfxtag->next = (BossWord)p;
    p++;
    *p++ = 0x6c028000;
    *p++ = 0x8001;
    *p++ = 0x10000000;
    *p++ = 14;
    gfxtag->qwc = 3;
    *p++ = 0;
    gfxtag++;
    *p++ = 1;
    *p++ = 0;
    *p++ = 70;
    *p++ = 0;
    *p++ = 0x140007fc;
    *p = 0x11000000;
    dlSetClip(0, 0, 640, SCREEN_HEIGHT);
    dlSetZB(1);
    dlClearFB(0, 0, 640, SCREEN_HEIGHT, lvGetBgCol());
    dlSetZB(3);
    for (i = ilinkGetStartLocalPlayerNum(); i < ilinkGetStartLocalPlayerNum() + ilinkGetNumLocalPlayers();
         i++) {
        register BossWord cmd __asm__("$3");
        register BossWord id __asm__("$4");
        register BossWord *m __asm__("$4");
        register BossWord end __asm__("$6");
        register BossWord flush __asm__("$7");
        register BossTag *tag __asm__("$5");
        BossWord first;
        register BossPlayer *cp __asm__("$2");
        register BossTag *next __asm__("$2");
        currentplayer = &players[i];
        windowSet(currentplayer->left, currentplayer->top, currentplayer->right, currentplayer->bottom);
        /* Keep the VIF command and matrix stores interleaved on the EE. */
        p = memdbAlloc(80);
        tag = gfxtag;
        id = 48;
        __asm__("" : "+r"(p) : "r"(tag), "r"(id));
        cmd = 0x6c040000;
        tag->id = id;
        cmd |= 0x8000;
        *p = cmd;
        __asm__("" : : "m"(*p));
        end = 0x14000000;
        __asm__("" : "+r"(end));
        cp = currentplayer;
        end |= 0x79d;
        __asm__("" : : "r"(cp), "r"(end));
        tag = gfxtag;
        flush = 0x11000000;
        m = cp->matrix;
        __asm__("" : : "r"(m), "r"(end), "r"(flush));
        ((volatile BossTag *)tag)->next = (BossWord)p;
        next = tag + 1;
        first = *(volatile BossWord *)m;
        __asm__("" : : "r"(next), "r"(first));
        p++;
        gfxtag = next;
        ((volatile BossTag *)tag)->qwc = qwc;
        *p++ = first;
        *p++ = m[1];
        *p++ = m[2];
        *p++ = m[3];
        *p++ = m[4];
        *p++ = m[5];
        *p++ = m[6];
        *p++ = m[7];
        *p++ = m[8];
        *p++ = m[9];
        *p++ = m[10];
        *p++ = m[11];
        {
            register BossWord word __asm__("$3");
            *p = m[12];
            word = m[13];
            __asm__("" : : "r"(word));
            p++;
            *p++ = word;
        }
        *p++ = m[14];
        *p++ = m[15];
        *p++ = end;
        *p++ = flush;
        *p = 0;
        lvGfx();
        if (turtlecpu)
            bossTurtleCpu();
        if (turtlegs)
            bossTurtleGs();
        dlSetClip(0, 0, 639, SCREEN_HEIGHT - 1);
#ifdef VERSION_US_1_1
        dlSetBlend(1);
#else
        dlSetBlend(0);
#endif
        dlFillRectangle(currentplayer->left - 2, currentplayer->top - 1, currentplayer->right + 1,
                        currentplayer->top, 128);
        dlFillRectangle(currentplayer->left - 2, currentplayer->bottom, currentplayer->right + 1,
                        currentplayer->bottom + 1, 128);
        dlFillRectangle(currentplayer->left - 2, currentplayer->top - 1, currentplayer->left + 1,
                        currentplayer->bottom + 1, 128);
        dlFillRectangle(currentplayer->right - 1, currentplayer->top - 1, currentplayer->right + 2,
                        currentplayer->bottom + 1, 128);
    }
    if (ilinkGetNumLocalPlayers() == 3 && lvGetBgCol() != 128) {
        BossPlayer *player = &players[3];
        int old = dlSetZB(1);
        player->index = 3;
        playerSetWindow(player);
        windowSet(player->left, player->top, player->right, player->bottom);
        dlClearFB(player->left - 2, player->top - 1, player->right + 2, player->bottom, 128);
        dlSetZB(old);
    }
    zbtestAdvanceAddPtr();
    zbtestAdvanceDrawPtr();
    windowSet(0, 0, 639, SCREEN_HEIGHT - 1);
    dlSetClip(window[0], window[5], window[1], window[6]);
    if (gamestate == 6)
        guiLoadingGfx();
    debugmenuGfx();
    profileGfx();
    dlFinish();
    gfxtag->id = 112;
    gfxtag->next = 0;
    gfxtag->qwc = 0;
    gfxtag++;
#ifdef VERSION_US_1_1
    logevent(curcpudmabuf + 240);
#endif
}

/**
 * Empty stub of the screen dump feature.
 */
void bossScreenDump(void) {
}

typedef struct {
    int busy;
    int frame;
    int count;
} BossDbInfo;
extern volatile BossDbInfo dbinfo[2];
extern volatile int curgsdmabuf;
extern int ucodetris;
extern int bgtris;
extern int bgcurtris;
extern int bufffree_sid;
extern volatile int gsdone;
extern volatile int cpudone;
extern int displayallfileops;
extern int restart;
extern int maxdmalistlen;
#ifdef VERSION_US_1_1
extern int firsttime __asm__("firsttime.132");
extern int lvfirstframe __asm__("lvfirstframe.133");
#else
extern int firsttime __asm__("firsttime.129");
extern int lvfirstframe __asm__("lvfirstframe.130");
#endif
extern int lvend;
extern int framenum;
extern char bossGsNotDoneStart[];
typedef struct {
    int players, local, bots, numteams;
    unsigned char teams[5], characters[28], values[15];
    int level, pad, mode, time, flags, pad2, limit, limit2, rest[4];
} BossParms;
extern BossParms bossgameparms;

void gameDeferedReset(BossParms *parms);
extern char bossCpuMainStart[];
extern char bossDmaFailed[];
#ifdef VERSION_US_1_1
extern int bossCpuCount __asm__("count.134");
void logevent(int event);
__asm__(".set bossCpuMainStart, bossIopImage + 288\n.set bossGsNotDoneStart, bossIopImage + 304\n"
        ".set bossGsNotDoneEnd, bossIopImage + 328\n.set bossDmaFailed, bossIopImage + 352");
#else
__asm__(".set bossGsNotDoneStart, bossIopImage + 288\n.set bossGsNotDoneEnd, bossIopImage + 312\n"
        ".set bossDmaFailed, bossIopImage + 336");
#endif
extern char bossGsNotDoneEnd[];
void scePrintf(const char *fmt, ...);
int WaitSema(int sid);
void timeTickStart(void);
void timeTickEnd(void);
void profileRestart(void);
void profileReset(void);
void profileEnd(void);
void memRestart(void);
void memReset(void);
void gameRestart(void);
void gameReset(void);
void gameResetAfter(void);
void gameEnd(void);
void lvRestartBefore(void);
void lvRestartAfter(void);
void lvResetBefore(void);
void lvResetAfter(void);
void lvLevelSetup(void);
void lvPreload(void);
void animMake(void);
void preloadExec(void);
void preloadPass2Exec(void);
void soundPreload(void);
void bgPreloadTextures(void);
int ilinkOKToTick(void);

/**
 * Entry point of the CPU thread, an endless loop that handles restarts, level setup and then the
 * frame loop.
 */
void cpuMain(void) {
    timeTickStart();
    while (1) {
        if (restart) {
            displayallfileops = 1;
            profileRestart();
            memRestart();
            gameRestart();
            lvRestartBefore();
            lvRestartAfter();
            lvLevelSetup();
            gameResetAfter();
        } else {
            displayallfileops = 0;
            profileReset();
            memReset();
            gameReset();
            if (firsttime && lvlevelnum != 104) {
                animMake();
                firsttime = 0;
            }
            lvResetBefore();
            lvPreload();
            preloadExec();
            soundPreload();
            bgPreloadTextures();
            preloadPass2Exec();
            displayallfileops = 1;
            lvResetAfter();
            lvLevelSetup();
            gameResetAfter();
        }
        timeTickEnd();
        timeTickStart();
        lvfirstframe = 6;
#ifdef VERSION_US_1_1
        scePrintf(bossCpuMainStart);
#endif
        if (gsdone) {
            curcpudmabuf = 0;
            curgsdmabuf = 0;
            cpudone = 0;
        } else {
            scePrintf(bossGsNotDoneStart);
        }
        lvend = 0;
        do {
            int len;
#ifdef VERSION_US_1_1
            logevent(curcpudmabuf + 100);
#endif
            ucodetris = 0;
            bgtris = 0;
            bgcurtris = 0;
            dbinfo[curcpudmabuf].busy = 1;
            dbinfo[curcpudmabuf].frame = framenum;
            dbinfo[curcpudmabuf].count = 0;
            bossMainLoop();
            len = (((unsigned int)gfxtag & 0x0fffffff) - (dmalists[curcpudmabuf] & 0x0fffffff)) >> 4;
            if (maxdmalistlen < len) {
                maxdmalistlen = len;
            }
            timeTickEnd();
            if (lvfirstframe == 0) {
                dbinfo[curcpudmabuf].busy = 0;
            }
            curcpudmabuf = 1 - curcpudmabuf;
            cpudone = 1;
            if (lvfirstframe == 0) {
                WaitSema(bufffree_sid);
            }
            if (lvfirstframe) {
                lvfirstframe--;
            }
            while (!ilinkOKToTick()) {
                ilinkTick();
                WaitSema(bufffree_sid);
            }
            cpudone = 0;
            timeTickStart();
#ifdef VERSION_US_1_1
            if (lvlevelnum == 104) {
                if (++bossCpuCount == 10) {
                    bossgameparms.level = 102;
                    gameDeferedReset(&bossgameparms);
                }
            }
#endif
            if (lvend) {
                cpudone = 0;
                dbinfo[0].busy = 1;
                dbinfo[1].busy = 1;
                if (!gsdone) {
                    scePrintf(bossGsNotDoneEnd);
                }
            }
        } while (!lvend);
        profileEnd();
        gameEnd();
    }
}
/**
 * Alarm handler that wakes the GS thread when it appears stuck.
 *
 * @param id Alarm id, unused.
 * @param time Elapsed time, unused.
 * @param arg Value to publish in alarm_activated.
 * @note In us-1.1 it also stamps a trace marker around the semaphore signal.
 */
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
extern volatile int curgsdmabuf;
extern int gsstart_sid;
extern int gsavail_sid;
extern int bufffree_sid;
extern volatile int gsdone;
extern volatile int cpudone;
extern int numdmafail;
extern int ucodecycles;
extern float gfxstarttime;
extern float gfxendtime;
#ifdef VERSION_US_1_1
extern float lastgfxstarttime;
#else
extern volatile float lastgfxstarttime;
#endif
extern float lastgfxendtime;
extern DmaChan *dmaVif1;
extern char bossDmaFailed[];
void scePrintf(const char *fmt, ...);
int WaitSema(int sid);
int SignalSema(int sid);
int SetAlarm(unsigned short time, void (*cb)(int, int, int), int arg);
int ReleaseAlarm(int id);
void FlushCache(int mode);
void sceDmaSend(DmaChan *ch, unsigned int addr);
float timeGet(void);
void zbtestCopyZB(void);
void zbtestDoTest(void);
void zbtestAdvanceTestPtr(void);
void lockupalarm(int id, int time, int arg);

#ifdef VERSION_US_1_1
extern volatile int li6;
#endif
/**
 * Entry point of the GS thread, which waits for a finished display list and sends it to the GS.
 */
void gsMain(void) {
    while (1) {
        int alarm;
#ifdef VERSION_US_1_1
        li6 = 1;
#endif
        gsdone = 1;
#ifdef VERSION_US_1_1
        logevent(3);
#endif
        WaitSema(gsstart_sid);
#ifdef VERSION_US_1_1
        logevent(4);
        {
            register float start __asm__("$f1") = gfxstarttime;
            register float end __asm__("$f2") = gfxendtime;
            gsdone = 0;
            li6 = 2;
            lastgfxstarttime = start;
            lastgfxendtime = end;
        }
#else
        gsdone = 0;
        lastgfxstarttime = gfxstarttime;
        lastgfxendtime = gfxendtime;
#endif
        {
            float t = timeGet();
#ifdef VERSION_US_1_1
            li6 = 3;
#endif
            *(volatile unsigned int *)EE_TIMER0_MODE = 131;
            *(volatile unsigned int *)EE_TIMER0_COUNT = 0;
            gfxstarttime = t;
        }
        dbinfo[curgsdmabuf].count++;
#ifdef VERSION_US_1_1
        li6 = 4;
#endif
        if (dbinfo[curgsdmabuf].count < 3) {
            if (dbinfo[curgsdmabuf].count == 1) {
#ifdef VERSION_US_1_1
                li6 = 5;
                logevent(curgsdmabuf + 50);
#endif
                WaitSema(gsavail_sid);
#ifdef VERSION_US_1_1
                logevent(curgsdmabuf + 60);
#endif
                zbtestCopyZB();
#ifdef VERSION_US_1_1
                logevent(curgsdmabuf + 70);
#endif
                SignalSema(gsavail_sid);
#ifdef VERSION_US_1_1
                li6 = 6;
#endif
                zbtestDoTest();
#ifdef VERSION_US_1_1
                li6 = 7;
#endif
                zbtestAdvanceTestPtr();
#ifdef VERSION_US_1_1
                li6 = 8;
#endif
            }
            alarm = SetAlarm(3144, lockupalarm, dmalists[curgsdmabuf]);
            alarm_activated = 0;
#ifdef VERSION_US_1_1
            li6 = 9;
            logevent(curgsdmabuf + 80);
#endif
            WaitSema(gsavail_sid);
#ifdef VERSION_US_1_1
            logevent(curgsdmabuf + 90);
            li6 = 91;
#endif
            FlushCache(0);
#ifdef VERSION_US_1_1
            logevent(curgsdmabuf + 10);
#endif
            sceDmaSend(dmaVif1, dmalists[curgsdmabuf]);
#ifdef VERSION_US_1_1
            li6 = 10;
            logevent(curgsdmabuf + 200);
#endif
            WaitSema(gsdone_sid);
#ifdef VERSION_US_1_1
            logevent(curgsdmabuf + 210);
            li6 = 11;
#endif
            SignalSema(gsavail_sid);
            if (!alarm_activated) {
                ReleaseAlarm(alarm);
            } else {
                scePrintf(bossDmaFailed);
#ifdef VERSION_US_1_1
                for (;;) {
                }
#else
                numdmafail++;
                *(volatile unsigned int *)EE_D_ENABLEW = 0;
                *(volatile unsigned int *)EE_D1_CHCR = 5;
                *(volatile unsigned int *)EE_VIF1_FBRST = 1;
                *(volatile unsigned int *)EE_GIF_CTRL = 1;
                *(volatile unsigned long *)EE_GS_CSR = 256;
                *(volatile unsigned int *)EE_D_ENABLEW = 1;
#endif
            }
        }
#ifdef VERSION_US_1_1
        li6 = 12;
#endif
        gfxendtime = timeGet();
        while (gfxendtime < gfxstarttime) {
            gfxendtime += 128.0f;
        }
#ifdef VERSION_US_1_1
        li6 = 13;
        {
            register int mode __asm__("$4") = 131;
            register int step __asm__("$5") = 14;
            *(volatile unsigned int *)EE_TIMER1_MODE = mode;
            ucodecycles = (long)*(volatile int *)EE_TIMER1_COUNT * 0x112492;
            li6 = step;
            if (cpudone) {
                /* Keep the timer mode live through the cycle calculation. */
                __asm__("" : : "r"(mode));
                li6 = 15;
                SignalSema(bufffree_sid);
            }
            li6 = 16;
        }
#else
        *(volatile unsigned int *)EE_TIMER1_MODE = 131;
        ucodecycles = (long)*(volatile int *)EE_TIMER1_COUNT * 0x112492;
        if (cpudone) {
            SignalSema(bufffree_sid);
        }
#endif
    }
}
extern int gsdone;
extern int gsavail_sid;
extern int gsstart_sid;
extern int lastfrbuf;
extern int framedropcount;
extern int framenum;
#define FRAMENUM (*(volatile int *)&framenum)
extern volatile int curgsdmabuf;
void timeTickRetrace(void);
int iPollSema(int sid);
/**
 * Vertical blank interrupt handler that flips the frame buffer and kicks off the next GS display
 * list when one is ready.
 *
 * @return Handler status value for the interrupt dispatcher.
 */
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
        sjeGsSetHalfOffset(lastfrbuf != 0, framedropcount ? 0 : (FRAMENUM & 1));
        sjeGsSwapDBuff(lastfrbuf);
        iSignalSema(gsavail_sid);
        if (dbinfo[0].busy == 0) {
            int d = dbinfo[0].frame - 128;
            int t = FRAMENUM - d;
            t %= 128;
            ready0 = t >= 2;
        }
        if (dbinfo[1].busy == 0) {
            int d = dbinfo[1].frame - 128;
            int t = FRAMENUM - d;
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
    *(volatile unsigned long long *)EE_GS_CSR = 1;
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
typedef struct {
    int status;
    void (*entry)(void);
    unsigned int *stack;
    int size;
    void *gpReg;
    int priority;
    int reserved[6];
} BossThread;

extern char *defaultargs[];
extern int bosscammode, bosscampropnum, cpu_tid, gs_tid;
extern unsigned int cpustack[32768], gsstack[16384];
extern char _gp[] __attribute__((section(".sdata")));
extern char bossPropView[], bossILink[];
extern char *english[], *french[], *italian[], *german[], *spanish[];
void newrndseed(int);
int rtcGetTime(void);
void *memset(void *, int, unsigned int);
int lvGetNumFromName(char *);
int atoi(char *);
void exit(int);
void ilinkConnect(void);
int CreateThread(BossThread *);
void StartThread(int, void *);
int sceGsSyncV(int);
void EnableIntc(int);
int sceGsGetIMR(void);
void sceGsPutIMR(int);
void SleepThread(void);
__asm__(".set bossILink, bosscammode - 8\n.set bossPropView, bossDmaFailed + 24");

/* EE addresses are 32 bits. GNU as otherwise expands la with daddiu. */
__asm__(".macro la reg, symbol\n"
        "lui \\reg, %hi(\\symbol)\n"
        "addiu \\reg, \\reg, %lo(\\symbol)\n"
        ".endm");
int main(int argc, char **argv) {
    int i, slot;
#ifndef VERSION_US_1_1
    int languageIndex;
#endif
    unsigned int *p;
    BossThread thread;
#ifndef VERSION_US_1_1
    for (languageIndex = 1; languageIndex < 1246; languageIndex++) {
        checkstring(english[languageIndex]);
        checkstring(french[languageIndex]);
        checkstring(italian[languageIndex]);
        checkstring(german[languageIndex]);
        checkstring(spanish[languageIndex]);
    }
#endif
    if (argc < 2) {
        argc = 3;
        argv = defaultargs;
    }
    myargc = argc;
    myargv = argv;
    bossMakeAll();
    newrndseed(rtcGetTime());
    memset(&bossgameparms, 0, sizeof(bossgameparms));
    bossgameparms.level = 104;
    bossgameparms.mode = 3;
    bossgameparms.players = 1;
    bossgameparms.local = 1;
    bossgameparms.time = 1;
    bossgameparms.flags = 2;
    bossgameparms.limit = 0;
    bossgameparms.limit2 = 0;
    if (argv[1][0] != '-')
        bossgameparms.level = lvGetNumFromName(argv[1]);
    if (argc > 2 && argv[2][0] != '-')
        bossgameparms.players = bossgameparms.local = atoi(argv[2]);
    if (bossgameparms.players < 1 || bossgameparms.players > 4)
        exit(0);
    bosscammode = 0;
    bosscampropnum = 0;
    bossgameparms.bots = 0;
    if (argc > 3 && argv[3][0] != '-')
        bossgameparms.bots = atoi(argv[3]);
    if (bossCheckParm(bossILink)) {
        bossgameparms.local = atoi(bossGetNextParm());
        ilinkConnect();
        newrndseed(0);
    }
    if (bossCheckParm(bossPropView) && bossIsNextParm()) {
        bosscampropnum = atoi(bossGetNextParm());
        if (!bossIsNextParm())
            exit(0);
        switch (*bossGetNextParm()) {
        case '0':
        case 'f':
            bosscammode = 4;
            break;
        case '1':
        case 'b':
            bosscammode = 6;
            break;
        }
    }
    for (i = 0, slot = bossgameparms.players; i < bossgameparms.bots; i++, slot++) {
        if (!(slot & 1))
            bossgameparms.characters[slot] = 54;
        else
            bossgameparms.characters[slot] = 8;
        if (!slot)
            bossgameparms.characters[0] = 69;
    }
    gameDeferedReset(&bossgameparms);
    for (p = cpustack; p < cpustack + 32768; p++)
        *p = 0x494e4954;
    for (p = gsstack; p < gsstack + 16384; p++)
        *p = 0x494e4954;
    thread.entry = cpuMain;
    thread.stack = cpustack;
    thread.size = sizeof(cpustack);
    thread.gpReg = _gp;
    thread.priority = 2;
    cpu_tid = CreateThread(&thread);
    thread.entry = gsMain;
    thread.stack = gsstack;
    thread.size = sizeof(gsstack);
    thread.priority = 1;
    thread.gpReg = _gp;
    gs_tid = CreateThread(&thread);
    StartThread(cpu_tid, 0);
    StartThread(gs_tid, 0);
    while (!sceGsSyncV(0)) {
    }
    EnableIntc(3);
    EnableIntc(0);
    sceGsPutIMR(sceGsGetIMR() & ~256);
    SleepThread();
    return 0;
}
__asm__(".purgem la");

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
