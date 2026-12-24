#include "../../include/boss.h"
#include "../../include/boss_globals.h"
#include "../../include/ps2regs.h"
/* TimeSplitters (USA) v2.00, boss/boss.c. */
#include "../../include/timer.h"
#include "../../include/boss_layout.h"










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

volatile BossDbInfo dbinfo[2] = {{1, 0, 0}, {1, 0, 0}};
#ifndef VERSION_US_1_1
char **languages[5] = {english, french, italian, german, spanish};
#endif
#ifdef VERSION_EU
#define MEM_POOL_SIZE 0x1ac4400
#elif defined(VERSION_US_1_1)
#define MEM_POOL_SIZE 0x1ae5c00
#else
#define MEM_POOL_SIZE 0x1ae1c00
#endif
unsigned char membuffer[MEM_POOL_SIZE] __attribute__((section(".bss"))) = {0};
unsigned int cpustack[32768] __attribute__((section(".bss"))) = {0};
unsigned int gsstack[16384] __attribute__((section(".bss"))) = {0};
unsigned int dmalist2[240000] __attribute__((section(".bss"))) = {0};
BossParms bossgameparms __attribute__((section(".bss"))) = {0};

unsigned int dmalists[2] = {0x00100000, (unsigned int)dmalist2};
volatile int curcpudmabuf = 0;
volatile int curgsdmabuf = 0;
int ucodetris = 0;
int bgtris = 0;
int bgcurtris = 0;
int ucodecycles = 0;
int bgroomsdrawn = 0;
int gsstart_sid = -1;
int gsdone_sid = -1;
int bufffree_sid = -1;
int gsavail_sid = -1;
int cpu_tid = -1;
int gs_tid = -1;
volatile int gsdone = 1;
volatile int cpudone = 0;
#ifdef VERSION_US_1_1
volatile int li5 = 0;
volatile int li6 = 0;
int li7 = 0;
int li8 = 0;
unsigned int logptr = 0x05000000;
int lognum = 0;
#else
int cur_language = 0;
#endif
int displayallfileops = 1;
int restart = 0;
int maxdmalistlen = 0;
int numdmafail = 0;
int firsttime = 1;
#ifdef VERSION_US_1_1
int lvfirstframe = 3;
int bossCpuCount = 0;
#else
int lvfirstframe = 6;
#endif
int alarm_activated = 0;
int lastfrbuf = 0;
int framedropcount = 0;
char *defaultargs[3] = {0, "dummy", "1"};
unsigned char scratchbuffer[133120] __attribute__((aligned(128))) = {0};
unsigned char db[560] = {0};
unsigned char base_ptr[160] = {0};
char bossILink[] = "-ilink";
int bosscammode = 0;
int bosscampropnum = 0;
BossTag *gfxtag = 0;
int lvend = 0;
DmaChan *dmaVif1 = 0;
DmaChan *dmaSpr = 0;
int myargc = 0;
char **myargv = 0;

int parmfound __attribute__((section(".sbss"))) = 0;
float gfxstarttime __attribute__((section(".sbss"))) = 0;
float gfxendtime __attribute__((section(".sbss"))) = 0;

#ifdef VERSION_US_1_1
/**
 * Counts one trace event in place of logging its id.
 *
 * @behavior Increments lognum. The event id is discarded.
 * @param event Event id chosen by the caller. Not read.
 * @note Built only for us-1.1, where the CPU thread, GS thread and GS interrupt handler call it with
 * small ids as a lockup trace.
 */
void logevent(int event) {
    lognum++;
}
#endif

/**
 * Looks up a command line switch, ignoring case, and remembers its position for reading values.
 *
 * @behavior Compares parm with myargv[1] up to myargv[myargc - 1] using strcasecmp and stops at the
 * first match. Sets parmfound to the matching index, or to 0 when none matches.
 * @param parm Switch text to look for. MUST be a NUL terminated string.
 * @return Index of the first matching argument, or 0 when absent.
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
 * Tells whether a value argument follows the last switch found.
 *
 * @behavior Reads parmfound, myargc and myargv. Changes nothing.
 * @return 1 when parmfound is above 0 and the argument after it exists and does not start with a dash,
 * else 0.
 */
int bossIsNextParm(void) {
    if (parmfound > 0 && parmfound + 1 < myargc && myargv[parmfound + 1][0] != '-') {
        return 1;
    }
    return 0;
}

/**
 * Consumes the next value argument of the last switch found.
 *
 * @behavior When bossIsNextParm holds, increments parmfound and returns that argument, so repeated
 * calls walk a list of values. Otherwise changes nothing.
 * @return The argument string, or 0 when no value follows.
 * @hazard The caller MUST check bossIsNextParm or the result before it dereferences the string.
 */
char *bossGetNextParm(void) {
    if (bossIsNextParm()) {
        parmfound++;
        return myargv[parmfound];
    }
    return 0;
}
/**
 * Creates every engine subsystem once at boot, in dependency order.
 *
 * @behavior Calls bossMake, trigMake, memMake over membuffer, then the make functions of packfile,
 * profile, window, joy, sound, music, mcard, mcseq, ilink, cheats, signon, frontmpg and mapmaker.
 * @note The size of the memory pool given to memMake differs between eu, us-1.1 and us-2.0.
 */
void bossMakeAll(void) {
    bossMake();
    trigMake();
    memMake(membuffer, MEM_POOL_SIZE);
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
 * Builds the shared GS double buffer description and applies the engine's display tweaks to it.
 *
 * @behavior Calls sceGsSetDefDBuff on db. Then sets the low 12 bits (DX) of the display register of
 * both display environments to 676, taking the second from the first, and writes fill to the 64 bit
 * words at byte offsets 192 and 432 of db, the dither register slot of the two draw environments.
 * @param psm GS pixel storage format of the frame buffers.
 * @param w Frame width in pixels.
 * @param h Frame height in pixels.
 * @param ztest Depth test mode passed to sceGsSetDefDBuff.
 * @param zpsm GS pixel storage format of the depth buffer.
 * @param clear Clear flag passed to sceGsSetDefDBuff.
 * @param fill Value stored in both dither register slots.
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
 * Sets the drawing offset of one buffer for the field about to be shown.
 *
 * @behavior Calls sceGsSetHalfOffset on the draw environment at db + 0x60 or db + 0x150 with center
 * (2048, 2048).
 * @param buf 0 selects the first draw environment, any other value the second.
 * @param dy Half offset flag, truncated to 16 bits. The vertical blank handler passes 0 or 1.
 */
void sjeGsSetHalfOffset(int buf, int dy) {
    void *draw = buf ? (db + 0x150) : (db + 0x60);
    sceGsSetHalfOffset(draw, 2048, 2048, (short)dy);
}
/**
 * Displays one buffer of the shared double buffer description.
 *
 * @behavior Calls sceGsSwapDBuff on db, which programs the GS with that buffer's environments.
 * @param buf Index of the buffer to show, 0 or 1.
 */
void sjeGsSwapDBuff(int buf) {
    sceGsSwapDBuff(db, buf);
}
/**
 * Creation parameters of a kernel semaphore.
 * @behavior Passed to CreateSema by bossMake, which sets only the initial and maximum counts.
 */
typedef struct {
    /** Count at the moment of the query. */
    int currentCount;
    /** Highest count the semaphore can reach. */
    int maxCount;
    /** Count the semaphore starts with. */
    int initCount;
    /** Number of threads waiting on it. */
    int numWaitThreads;
    /** Kernel attribute bits. */
    unsigned int attr;
    /** Caller defined option word. */
    unsigned int option;
} BossSemaParam;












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

/**
 * Bit fields of the control register of an EE DMA channel.
 * @behavior Overlays the register at the start of a channel block; bossMake sets tte on the VIF1 channel.
 */
typedef struct {
    /** Transfer direction. */
    unsigned int dir : 1;
    /** Reserved bit. */
    unsigned int pad1 : 1;
    /** Transfer mode: normal, chain or interleave. */
    unsigned int mod : 2;
    /** Address stack pointer depth. */
    unsigned int asp : 2;
    /** Set to transfer the DMA tag itself along with the data. */
    unsigned int tte : 1;
    /** Remaining control bits, not accessed here. */
    unsigned int rest : 25;
} BossChcr;
/**
 * Brings up the IOP, the graphics hardware and the thread synchronisation the game runs on.
 *
 * @behavior Initialises SIF RPC and the disc, reboots the IOP, loads eight modules, resets GS and DMA,
 * sets dmaVif1 and dmaSpr, clears video memory, builds the double buffer, creates gsstart_sid,
 * gsdone_sid, gsavail_sid and bufffree_sid, and installs the vertical blank and GS interrupt handlers.
 * @note The reboot, sync, module load and handler install calls are retried until they succeed, so a
 * persistent failure hangs the boot. The video mode and frame height are PAL 256 in eu and 224 lines
 * in the US builds.
 */
void bossMake(void) {
    BossSemaParam sema;
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(1);
    while (!sceSifRebootIop("cdrom0:\\MODULES\\IOP.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(1);
    sceFsReset();
    sceCdDiskReady(0);
    while (sceSifLoadModule("cdrom0:\\MODULES\\SIO2MAN.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\MTAPMAN.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\PADMAN.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\MCMAN.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\MCSERV.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\LIBSD.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\SDRDRV.IRX;1", 0, 0) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\MODULES\\STREAM.IRX;1", 0, 0) < 0) {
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
 * Copies a block from scratchpad to main memory over the scratchpad DMA channel without waiting.
 *
 * @behavior Writes the low 28 bits of spraddr to the word at offset 0x80 of the dmaSpr registers and
 * starts sceDmaSendN to addr with size / 16 quadwords.
 * @param spraddr Scratchpad address to read from.
 * @param addr Destination address in main memory.
 * @param size Length in bytes. SHOULD be a multiple of 16, the remainder is not copied.
 */
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size) {
    dmaSpr->madr = spraddr & 0x0fffffff;
    sceDmaSendN(dmaSpr, addr, size >> 4);
}
/**
 * Placeholder for the CPU slowdown hook of the profiling build.
 *
 * @behavior Does nothing. bossMainLoop calls it when turtlecpu is set.
 */
void bossTurtleCpu(void) {
}

/**
 * Placeholder for the GS slowdown hook of the profiling build.
 *
 * @behavior Does nothing. bossMainLoop calls it when turtlegs is set.
 */
void bossTurtleGs(void) {
}



/* The final VU program ends just beyond the last label in its unit. */
__asm__(".set ucode_loadend, _$NEWLDIR3 + 104");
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
 * Runs one frame of CPU work: ticks the game and builds the display list the GS thread will send.
 *
 * @behavior Ticks profiling, debug menu, links, rumble, memory and game state, then each local player,
 * setting or clearing that player's bit (0x1000000 << i) in its prop flags. Writes DMA tags through
 * gfxtag from dmalists[curcpudmabuf], clears the screen, draws each local view with its matrix and
 * border, blanks the fourth quadrant for three players, then adds the overlays and the end tag.
 * @note Changes currentplayer and the GS and VU setup of each view. us-1.1 also calls logevent and
 * selects a different blend mode for the borders.
 * @hazard The display list is written with no bounds check against its buffer.
 */
void bossMainLoop(void) {
    int i, port;
    int qwc;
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
                currentplayer->prop->flags10 &= ~(0x1000000 << i);
            else
                currentplayer->prop->flags10 |= 0x1000000 << i;
        }
        lvTickPlayer();
    }
    lvTickAfter();
    /* Keep the DMA tag writes in the order used by each display list. */
#ifdef VERSION_US_1_1
    {
        int off = curcpudmabuf;
        register BossWord *lists __asm__("$2") = dmalists;
        int ev = curcpudmabuf;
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
        char *start;
        int len;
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
        BossWord *m;
        BossWord end;
        register BossWord flush __asm__("$7");
        register BossTag *tag __asm__("$5");
        BossWord first;
        BossPlayer *cp;
        BossTag *next;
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
        cp = currentplayer;
        end |= 0x79d;
        __asm__("" : : "r"(cp), "r"(end));
        tag = gfxtag;
        flush = 0x11000000;
        m = cp->matrix;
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
            BossWord word;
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
 * Placeholder for the screen dump feature.
 *
 * @behavior Does nothing.
 */
void bossScreenDump(void) {
}














void gameDeferedReset(BossParms *parms);


#ifdef VERSION_US_1_1
void logevent(int event);
#endif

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
 * Runs the CPU thread: loads or restarts a level, then builds frames until the level ends, forever.
 *
 * @behavior Restarts or resets the subsystems according to restart, then loops bossMainLoop, fills
 * dbinfo for the built list, flips curcpudmabuf, sets cpudone and waits on bufffree_sid for the GS
 * side and the link. When lvend is set, ends profiling and the game and starts the next level.
 * @note The first 6 frames after a load stay marked busy and skip the first buffer wait, so they are
 * not sent to the GS. us-1.1 also requests level 102 after 10 frames of level 104.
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
        scePrintf("lvstart\n");
#endif
        if (gsdone) {
            curcpudmabuf = 0;
            curgsdmabuf = 0;
            cpudone = 0;
        } else {
            scePrintf("gs not done at start\n");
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
                    bossgameparms.levelnum = 102;
                    gameDeferedReset(&bossgameparms);
                }
            }
#endif
            if (lvend) {
                cpudone = 0;
                dbinfo[0].busy = 1;
                dbinfo[1].busy = 1;
                if (!gsdone) {
                    scePrintf("gs not done at end\n");
                }
            }
        } while (!lvend);
        profileEnd();
        gameEnd();
    }
}
/**
 * Alarm callback that releases the GS thread when a display list never signals completion.
 *
 * @behavior Stores arg in alarm_activated and signals gsdone_sid from interrupt context. us-1.1 also
 * writes the trace values 1 and 2 to li5 around the signal.
 * @param id Alarm id. Not read.
 * @param time Alarm time. Not read.
 * @param arg Value given to SetAlarm, here the display list address. MUST be nonzero to be seen as
 * a timeout.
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

/**
 * Runs the GS thread: waits for a finished display list, sends it to the GS and times the frame.
 *
 * @behavior Loops forever on gsstart_sid. For the first two sends of a list it starts an alarm, sends
 * dmalists[curgsdmabuf] over dmaVif1 and waits on gsdone_sid, running the depth buffer copy and test
 * before the first. It updates gsdone, the GS frame times and ucodecycles, programs EE timers 0 and 1,
 * and signals bufffree_sid when cpudone is set.
 * @note After a DMA timeout us-1.1 spins forever. The other builds count it in numdmafail and reset
 * DMA channel 1, VIF1, GIF and the GS status.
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
                scePrintf("DMA did not terminate\n");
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





#define FRAMENUM (*(volatile int *)&framenum)

void timeTickRetrace(void);
int iPollSema(int sid);
/**
 * Vertical blank handler that flips the display and hands the next ready list to the GS thread.
 *
 * @behavior When the GS thread is idle, flips lastfrbuf, sets the field offset, swaps buffers, and
 * signals gsstart_sid for a list that is not busy and at least 2 frames old (modulo 128), preferring
 * the newer frame number when both are. Otherwise sets framedropcount to 30. Always calls
 * timeTickRetrace, then runs sync and ei.
 * @return Always 1.
 * @note While framedropcount counts down the field offset is held at 0. Except in us-1.1, idle also
 * requires iPollSema on gsavail_sid to succeed.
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
/**
 * GS interrupt handler that reports a display list as drawn.
 *
 * @behavior Writes 1 to the GS CSR register to acknowledge the signal event, signals gsdone_sid, then
 * runs sync and ei. us-1.1 first calls logevent.
 * @return Always 1.
 */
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
/**
 * Walks the length of a localised string. A leftover check with no result.
 *
 * @behavior When s is not null, takes strlen and counts it down in an empty loop. Writes nothing.
 * @param s NUL terminated string, or null.
 * @note Built for every version except us-1.1.
 */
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
/**
 * Creation parameters of a kernel thread.
 * @behavior Filled in by the boot code for the CPU and GS threads and passed to CreateThread.
 */
typedef struct {
    /** Thread state reported by the kernel. */
    int status;
    /** Function the thread runs. */
    void (*entry)(void);
    /** Lowest address of the stack. */
    unsigned int *stack;
    /** Stack size in bytes. */
    int size;
    /** Global pointer value of the thread. */
    void *gpReg;
    /** Priority at creation; lower runs first. */
    int priority;
    /** Priority while running. */
    int currentPriority;
    /** Kernel attribute bits. */
    unsigned int attr;
    /** Caller defined option word. */
    unsigned int option;
    /** Kind of object the thread waits on. */
    int waitType;
    /** Id of the object the thread waits on. */
    int waitId;
    /** Pending wakeup requests. */
    int wakeupCount;
} BossThread;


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

/* EE addresses are 32 bits. GNU as otherwise expands la with daddiu. */
__asm__(".macro la reg, symbol\n"
        "lui \\reg, %hi(\\symbol)\n"
        "addiu \\reg, \\reg, %lo(\\symbol)\n"
        ".endm");
/**
 * Boots the engine, reads the command line into the game setup and starts the CPU and GS threads.
 *
 * @behavior Uses defaultargs when argc is below 2, runs bossMakeAll, seeds the random generator, fills
 * bossgameparms from the level, player count, bot count, link and prop view arguments, fills both
 * thread stacks with a marker, creates and starts cpu_tid and gs_tid, enables the VBlank and GS
 * interrupts, then sleeps. Calls exit(0) on a player count outside 1 to 4 or an incomplete prop view.
 * @param argc Argument count.
 * @param argv Argument strings: level name, player count and bot count, then optional switches.
 * @return 0, only if SleepThread returns.
 * @bug The link switch passes bossGetNextParm to atoi unchecked, so a missing value passes null.
 * @hazard The bot count is not range checked against the characters array of bossgameparms.
 */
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
    bossgameparms.levelnum = 104;
    bossgameparms.gametype = 3;
    bossgameparms.players = 1;
    bossgameparms.local = 1;
    bossgameparms.difficulty = 1;
    bossgameparms.flags = 2;
    bossgameparms.timeLimit = 0;
    bossgameparms.teamScoreLimit = 0;
    if (argv[1][0] != '-')
        bossgameparms.levelnum = lvGetNumFromName(argv[1]);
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
    if (bossCheckParm("-propview") && bossIsNextParm()) {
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

/**
 * Builder state of a GIF packet for the SDK sceGifPk functions.
 * @behavior Holds four words that sceGifPkInit and the later calls maintain while the screen clear packet is built.
 */
typedef struct {
    /** Words owned by the SDK packet builder. */
    unsigned int words[4];
} GsPacket;


DmaChan *sceDmaGetChan(int channel);
void sceGifPkInit(GsPacket *packet, void *base);
void sceGifPkReset(GsPacket *packet);
void sceGifPkAddGsData(GsPacket *packet, unsigned long long data);
void sceGifPkTerminate(GsPacket *packet);
int sceGifPkSize(GsPacket *packet);
void FlushCache(int mode);
int sceGsSyncPath(int mode, int timeout);

/* Packs the GS RGBAQ register: 8 bit colour channels and the float bits of Q in the upper word. */
#define GS_RGBAQ(r, g, b, a, q) ((r) | ((g) << 8) | ((b) << 16) | ((a) << 24) | ((q) << 32))

/**
 * Fills the whole of GS video memory with one color.
 *
 * @behavior Builds a GIF packet at base_ptr that sets up a 1024 x 1024 frame at address 0 and draws a
 * sprite over it, flushes the cache, sends it on DMA channel 2 and waits for the GS path to finish.
 * @param red Red, only the low 8 bits are used.
 * @param green Green, only the low 8 bits are used.
 * @param blue Blue, only the low 8 bits are used.
 * @param alpha Alpha, only the low 8 bits are used.
 */
void clearvram(int red, int green, int blue, int alpha) {
    unsigned long long r = red & 0xff;
    unsigned long long g = green & 0xff;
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

    sceGifPkAddGsData(&packet, GS_RGBAQ(r, g, b, a, 0x3f800000ULL));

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
