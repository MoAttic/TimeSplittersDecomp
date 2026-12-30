#include "../../include/chr_layout.h"
#include "../../include/lv.h" /* TimeSplitters (USA) v2.00, lv/lv.c. */
#include "../../include/lv_globals.h"
#define IMAGEPROC_NO_GLOBALS
#include "../../include/imageproc.h"
#include "../../include/types.h"
#include "../../include/boss.h"
#include "../../include/debugmenu.h"
#include "../../include/joy.h"
#include "../../include/mm_files.h"
/**
 * One entry of the level table `lvinfo`.
 *
 * @behavior Pairs a level number with its name and presentation settings.
 * @invariant The table ends at an entry without a name.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Level name, null in the last entry. */
    const char *name;
#else
    /** Index of the level name in the current language. */
    short textid;
#endif
    /** Level number, as stored in `lvlevelnum`. */
    int levelid;
    /** Music track of the level. */
    int tune;
    /** Sky prop id, -1 for none. */
    int skyprop;
    /** Glow texture number. */
    int glowtex;
    /** Packed background clear colour. */
    u32 bgcol;
} LvInfo;

#include "../../include/lv_layout.h"
#include "../../include/player_layout.h"
#include "../../include/enemy_layout.h"
#include "../../include/mm_main_layout.h"
#include "../../include/preload_layout.h"
#include "../../include/prop_layout.h"

/**
 * The header of a loaded user map, read for the map's music choice.
 * @behavior lvGetTuneNum gets it from mmfileGetInfo on mmtempbuffer when level 100 is loaded; it points into that
 * buffer and owns nothing.
 * @hazard mmfileGetInfo returns null for a buffer that is not a valid map, and lvGetTuneNum does not check for it.
 */
typedef MapHeader MmFileInfo;

/** The current player's character record, which is the type specific data of the player's prop. */
#define LV_PLAYER_CHR ((EnemyChr *)currentplayer->prop->door)





int lvgamenum __attribute__((section(".sdata"))) = 2;
static int lv_sdata_pad __attribute__((section(".sdata"))) = 0;

LvInfo lvinfo[] __attribute__((section(".data"))) = {
#ifdef VERSION_US_1_1
    { "Prison", 1, 0, -1, 0, 0x00000080 },
    { "Village", 2, 14, 204, 0, 0x00000080 },
    { "NSA1", 3, 0, -1, 0, 0x00000080 },
    { "Outskirts", 4, 0, -1, 0, 0x00000080 },
    { "Chemical Plant", 5, 24, -1, 0, 0x50c8ff80 },
    { "Test", 6, 0, -1, 0, 0x00000080 },
    { "Asylum", 7, 0, -1, 0, 0x00000080 },
    { "Mansion", 8, 11, 208, 0, 0x00000080 },
    { "Planet-X", 9, 12, 210, 0, 0x00000080 },
    { "Compound", 10, 23, 205, 0, 0x00000080 },
    { "Streets", 11, 6, 206, 0, 0x00000080 },
    { "Warzone", 12, 16, 205, 0, 0x00000080 },
    { "Site", 13, 17, 207, 0, 0x00000080 },
    { "Cyberden", 14, 10, -1, 0, 0x00000080 },
    { "Bank", 15, 7, -1, 0, 0x50c8ff80 },
    { "Graveyard", 16, 9, 211, 0, 0x00000080 },
    { "Spaceship", 17, 22, -1, 0, 0x00000080 },
    { "Mall", 18, 26, -1, 0, 0x50c8ff80 },
    { "spare12", 19, 0, -1, 0, 0x00000080 },
    { "spare11", 20, 0, -1, 0, 0x00000080 },
    { "Chinese", 21, 8, 212, 0, 0x00000080 },
    { "Castle", 22, 13, 206, 0, 0x00000080 },
    { "Tomb", 23, 15, 209, 0, 0x00000080 },
    { "Docks", 24, 18, 203, 0, 0x00000080 },
    { "Ron", 25, 3, -1, 0, 0x00000080 },
    { "Tomb", 26, 15, -1, 0, 0x00000080 },
    { "Spaceways", 27, 20, 209, 0, 0x50c8ff80 },
    { "Tech", 28, 5, -1, 0, 0x00000080 },
    { "spare2", 29, 0, -1, 0, 0x00000080 },
    { "spare1", 30, 0, -1, 0, 0x00000080 },
    { "tileset", 100, 0, -1, 0, 0x00000080 },
    { "frontred", 101, 0, -1, 0, 0x00000080 },
    { "frontmpg", 102, 27, -1, 0, 0x00000080 },
    { "mapmaker", 103, 25, -1, 0, 0x00000080 },
    { "dummy", 104, 0, -1, 0, 0x00000080 },
    { "credits", 105, 21, -1, 0, 0x00000080 },
    { 0, 0, 0, -1, 0, 0x00000080 },
#else
    { 0x0330,   1,  0,   -1, 0, 0x00000080 },
    { 0x0331,   2, 14,  204, 0, 0x00000080 },
    { 0x0332,   3,  0,   -1, 0, 0x00000080 },
    { 0x0333,   4,  0,   -1, 0, 0x00000080 },
    { 0x0334,   5, 24,   -1, 0, 0x50c8ff80 },
    { 0x0335,   6,  0,   -1, 0, 0x00000080 },
    { 0x0336,   7,  0,   -1, 0, 0x00000080 },
    { 0x0337,   8, 11,  208, 0, 0x00000080 },
    { 0x0338,   9, 12,  210, 0, 0x00000080 },
    { 0x0339,  10, 23,  205, 0, 0x00000080 },
    { 0x033a,  11,  6,  206, 0, 0x00000080 },
    { 0x033b,  12, 16,  205, 0, 0x00000080 },
    { 0x033c,  13, 17,  207, 0, 0x00000080 },
    { 0x033d,  14, 10,   -1, 0, 0x00000080 },
    { 0x033e,  15,  7,   -1, 0, 0x50c8ff80 },
    { 0x033f,  16,  9,  211, 0, 0x00000080 },
    { 0x0340,  17, 22,   -1, 0, 0x00000080 },
    { 0x0341,  18, 26,   -1, 0, 0x50c8ff80 },
    { 0x0342,  19,  0,   -1, 0, 0x00000080 },
    { 0x0343,  20,  0,   -1, 0, 0x00000080 },
    { 0x0344,  21,  8,  212, 0, 0x00000080 },
    { 0x0345,  22, 13,  206, 0, 0x00000080 },
    { 0x0346,  23, 15,  209, 0, 0x00000080 },
    { 0x0347,  24, 18,  203, 0, 0x00000080 },
    { 0x0348,  25,  3,   -1, 0, 0x00000080 },
    { 0x0349,  26, 15,   -1, 0, 0x00000080 },
    { 0x034a,  27, 20,  209, 0, 0x50c8ff80 },
    { 0x034b,  28,  5,   -1, 0, 0x00000080 },
    { 0x034c,  29,  0,   -1, 0, 0x00000080 },
    { 0x034d,  30,  0,   -1, 0, 0x00000080 },
    { 0x034e, 100,  0,   -1, 0, 0x00000080 },
    { 0x034f, 101,  0,   -1, 0, 0x00000080 },
    { 0x0350, 102, 27,   -1, 0, 0x00000080 },
    { 0x0351, 103, 25,   -1, 0, 0x00000080 },
    { 0x0352, 104,  0,   -1, 0, 0x00000080 },
    { 0x0353, 105, 21,   -1, 0, 0x00000080 },
    { 0x0000,   0,  0,   -1, 0, 0x00000080 },
#endif
};

int strcasecmp(const char *lhs, const char *rhs);
int atoi(const char *s);
int bossCheckParm(const char *parm);
MmFileInfo *mmfileGetInfo(void *buf);
void packfileRestart(void);
void animRestart(void);
void memdbRestart(int type);
void emRestart(void);
void zbtestRestart(void);
void timerRestart(void);
void obRestart(void);
void propRestart(void);
void chrRestart(void);
void camRestart(void);
void windowRestart(void);
void frontRestart(void);
void enemyRestart(void);
void soundRestart(void);
void bglightRestart(void);
void packfileReset(void);
void animReset(void);
void memdbReset(int type);
void emReset(void);
void preloadReset(void);
void zbtestReset(void);
void mcardReset(void);
void timerReset(void);
void obReset(void);
void propReset(void);
void chrReset(void);
void camReset(void);
void windowReset(void);
void frontReset(void);
void enemyReset(void);
void soundReset(void);
void bglightReset(void);
void textPreload(void);
void frontmpgPreload(void);
void mapmakerPreload(void);
void loadingPreload(void);
void creditsPreload(void);
void particlePreload(void);
void decalPreload(void);
void weatherPreload(void);
void starfieldPreload(void);
void specialfxPreload(void);
void specialPreload(void);
void zbtestPreload(void);
void playerPreload(void);
void bgPreload(void);
void padPreload(void);
void hudPreload(void);
void gunPreload(void);
void enemyPreload(void);
void ingamemenuPreload(void);
void pickupposPreload(void);
void lvLevelSetupPreload(void);
void statsRestart(void);
void textRestart(void);
void soundRestartAfter(void);
void pickupposRestart(void);
void particleRestart(void);
void weatherRestart(void);
void zbtestRestartAfter(void);
void starfieldRestart(void);
void specialRestart(void);
void specialfxRestart(void);
void ingamemenuRestart(void);
void bgRestart(void);
void roomlightRestart(void);
void padRestart(void);
void hudRestart(void);
void gunRestart(void);
void bulletRestart(void);
void cartridgesRestart(void);
void playerRestart(void);
void musicRestart(void);
void menuEndMessage(void);
void decalRestart(void);
void lvSoundsRestart(void);
void textReset(void);
void soundResetAfter(void);
void frontredReset(void);
void frontmpgReset(void);
void musicReset(void);
void mapmakerReset(void);
void loadingReset(void);
void creditsReset(void);
void statsReset(void);
void pickupposReset(void);
void particleReset(void);
void weatherReset(void);
void zbtestResetAfter(void);
void starfieldReset(void);
void specialfxReset(void);
void specialReset(void);
void ingamemenuReset(void);
void bgReset(void);
void roomlightReset(void);
void padReset(void);
void hudReset(void);
void gunReset(void);
void bulletReset(void);
void cartridgesReset(void);
void playerReset(void);
void decalReset(void);
void lvSoundsReset(void);
void musicEnd(void);
void playerEnd(void);
void frontredEnd(void);
void frontmpgEnd(void);
void mapmakerEnd(void);
void creditsEnd(void);
void cartridgesEnd(void);
void specialEnd(void);
void bulletEnd(void);
void gunEnd(void);
void hudEnd(void);
void padEnd(void);
void roomlightEnd(void);
void bgEnd(void);
void ingamemenuEnd(void);
void decalEnd(void);
void enemyEnd(void);
void windowEnd(void);
void specialfxEnd(void);
void chrEnd(void);
void propEnd(void);
void particleEnd(void);
void timerEnd(void);
void zbtestEnd(void);
void soundEnd(void);
void mcardEnd(void);
void frontEnd(void);
void textEnd(void);
void packfileEnd(void);
void memEnd(void);
void propTickBefore(void);
void starfieldTick(void);
void weatherTick(void);
void bgGetRoomsTick(void);
void aiTickBefore(void);
void bulletTick(void);
void decalTick(void);
void cartridgesTick(void);
void specialfxTick(void);
void particleTick(void);
void playerAutoAimTick(void);
void windowTick(void);
void windowSet(int x1, int y1, int x2, int y2);
void animMtxTick(void);
void propTickAfter(void);
void soundTick(void);
void musicTick(void);
void mcardTick(void);
void loadingTick(void);
void mapmakerTick(void);
void camTick(void);
void creditsTick(void);
void bgTick(void);
void roomlightTick(void);
void chrgunTick(void);
void aiEndTick(void);
void timerTick(void);
int statsTick(void);
void lvSoundsTick(void);
void ingamemenuCheckUnpause(void);
void frontSet(int p);
void frontTick(void);
void menuTick(void);
int debugmenuGetJoyMode(void);
int joyNewBut(int p);
void ingamemenuPause(int p);
void joyClearButs(int p, int mask);
void ingamemenuStart(int p);
void playerTick(void);
void hudTick(void);
void gunTick(void);
void bgPortalTick(void);
void propTickPlayer(void);

/**
 * Turns a level name from the command line or menus into its level id.
 *
 * @behavior Compares the name, ignoring case, with the level table names, localised outside US 1.1.
 * @param name level name or decimal number.
 * @return the level id, or `atoi(name)` when no name matches.
 */
int lvGetNumFromName(const char *name) {
    int i;
#ifdef VERSION_US_1_1
    for (i = 0; lvinfo[i].name; i++) {
        if (strcasecmp(name, lvinfo[i].name) == 0) {
            return lvinfo[i].levelid;
        }
    }
#else
    for (i = 0; languages[cur_language][lvinfo[i].textid]; i++) {
        if (strcasecmp(name, languages[cur_language][lvinfo[i].textid]) == 0) {
            return lvinfo[i].levelid;
        }
    }
#endif
    return atoi(name);
}

/**
 * Gives the display name of a level.
 *
 * @behavior Searches the level table. Outside US 1.1 the name is taken in the current language.
 * @param level level id.
 * @return the name, or null when the id is not listed.
 */
const char *lvGetNameFromNum(int level) {
    int i;
#ifdef VERSION_US_1_1
    for (i = 0; lvinfo[i].name; i++) {
        if (lvinfo[i].levelid == level) {
            return lvinfo[i].name;
        }
    }
#else
    for (i = 0; languages[cur_language][lvinfo[i].textid]; i++) {
        if (lvinfo[i].levelid == level) {
            return languages[cur_language][lvinfo[i].textid];
        }
    }
#endif
    return 0;
}


/**
 * Chooses the music track of the current level.
 *
 * @behavior Reads the level table, or the loaded map file on level 100.
 * @return track number, or 0 for no music.
 * @note The `-snd` switch returns 0. A map file's explicit track (MapHeader tune) wins over the default of its tileset 0 to 4.
 */
int lvGetTuneNum(void) {
    int i;
    if (bossCheckParm("-snd")) {
        return 0;
    }
    if (lvlevelnum == 100) {
        MmFileInfo *info = mmfileGetInfo(mmtempbuffer);
        if (info->tune) {
            return info->tune;
        }
        switch (info->tileset) {
        case 0: return 3;
        case 1: return 2;
        case 2: return 1;
        case 3: return 5;
        case 4: return 4;
        }
        return 0;
    }
#ifdef VERSION_US_1_1
    for (i = 0; lvinfo[i].name; i++) {
        if (lvinfo[i].levelid == lvlevelnum) {
            return lvinfo[i].tune;
        }
    }
#else
    for (i = 0; languages[cur_language][lvinfo[i].textid]; i++) {
        if (lvinfo[i].levelid == lvlevelnum) {
            return lvinfo[i].tune;
        }
    }
#endif
    return 0;
}

int lvlevelnum __attribute__((section(".sdata"))) = 0;
int lvnumplayers __attribute__((section(".sdata"))) = 0;

/**
 * Gives the sky prop of the current level.
 *
 * @behavior Reads the level table.
 * @return sky prop id, or -1 when the level has none or is not listed.
 */
int lvGetSkyPropNum(void) {
    int i = 0;
#ifdef VERSION_US_1_1
    while (lvinfo[i].name) {
#else
    while (languages[cur_language][lvinfo[i].textid]) {
#endif
        if (lvinfo[i].levelid == lvlevelnum) {
            return lvinfo[i].skyprop;
        }
        i++;
    }
    return -1;
}

/**
 * Gives the glow texture of the current level.
 *
 * @behavior Reads the level table.
 * @return the table's `glowtex` value, or -1 when the level is not listed.
 */
int lvGetGlowTexNum(void) {
    int i = 0;
#ifdef VERSION_US_1_1
    while (lvinfo[i].name) {
#else
    while (languages[cur_language][lvinfo[i].textid]) {
#endif
        if (lvinfo[i].levelid == lvlevelnum) {
            return lvinfo[i].glowtex;
        }
        i++;
    }
    return -1;
}

/**
 * Gives the background clear colour of the current level.
 *
 * @behavior Reads the level table.
 * @return packed colour of the level, or 0xff000080 when it is not listed.
 */
u32 lvGetBgCol(void) {
    int i = 0;
#ifdef VERSION_US_1_1
    while (lvinfo[i].name) {
#else
    while (languages[cur_language][lvinfo[i].textid]) {
#endif
        if (lvinfo[i].levelid == lvlevelnum) {
            return lvinfo[i].bgcol;
        }
        i++;
    }
    return 0xff000080;
}

/**
 * First half of a level restart: rewinds the engine systems that everything else builds on.
 *
 * @behavior Restarts packfile, animation, memory pool 0, textures, z test, timer, object, prop,
 *     character, camera, window, front end, enemy, sound and background light modules.
 */
void lvRestartBefore(void) {
    packfileRestart();
    animRestart();
    memdbRestart(0);
    emRestart();
    zbtestRestart();
    timerRestart();
    obRestart();
    propRestart();
    chrRestart();
    camRestart();
    windowRestart();
    frontRestart();
    enemyRestart();
    soundRestart();
    bglightRestart();
}

/**
 * First half of loading a level: resets the engine systems before assets are preloaded.
 *
 * @behavior Sets `lvgamenum` to 1 on level 101 and 2 elsewhere, then resets the core modules. The
 *     memory card module is reset only on levels 102 and 103.
 */
void lvResetBefore(void) {
    if (lvlevelnum == 101) {
        lvgamenum = 1;
    } else {
        lvgamenum = 2;
    }
    packfileReset();
    animReset();
    memdbReset(0);
    emReset();
    preloadReset();
    zbtestReset();
    if (lvlevelnum == 102 || lvlevelnum == 103) {
        mcardReset();
    }
    timerReset();
    obReset();
    propReset();
    chrReset();
    camReset();
    windowReset();
    frontReset();
    enemyReset();
    soundReset();
    bglightReset();
}

#ifdef VERSION_US_1_1
char loadingtexfilenames[3][100] __attribute__((section(".bss"), aligned(8)));
int loadingtexnum[4] __attribute__((section(".bss"), aligned(16)));
int sprintf(char *s, const char *fmt, ...);
void preloadAddTexName(const char *name, int flag);
#endif

/**
 * Queues every asset the level needs before it is set up.
 *
 * @behavior Preloads text, then the assets of the menu, map maker, loading, credits or game modules
 *     by level number, then the level setup assets.
 * @note US 1.1 queues its three loading screen textures itself on level 104.
 */
void lvPreload(void) {
    textPreload();
    switch (lvlevelnum) {
    case 101:
        break;
    case 102:
        frontmpgPreload();
        break;
    case 103:
        mapmakerPreload();
        break;
    case 104:
#ifdef VERSION_US_1_1
    {
        int i;
        for (i = 0; i < 3; i++) {
            sprintf(loadingtexfilenames[i], "host0:textures/misc/loading%db.qpm", i + 1);
            preloadAddTexName(loadingtexfilenames[i], 0);
        }
    }
#else
        loadingPreload();
#endif
        break;
    case 105:
        creditsPreload();
        break;
    default:
        particlePreload();
        decalPreload();
        weatherPreload();
        starfieldPreload();
        specialfxPreload();
        specialPreload();
        zbtestPreload();
        playerPreload();
        bgPreload();
        padPreload();
        hudPreload();
        gunPreload();
        enemyPreload();
        ingamemenuPreload();
        pickupposPreload();
        break;
    }
    lvLevelSetupPreload();
}

/**
 * Second half of a level restart: rewinds the gameplay modules.
 *
 * @behavior Restarts statistics, text, effects, background, lighting, pads, HUD, weapons, players,
 *     music, decals and level sounds, and memory pool 2.
 */
void lvRestartAfter(void) {
    statsRestart();
    textRestart();
    soundRestartAfter();
    pickupposRestart();
    particleRestart();
    weatherRestart();
    zbtestRestartAfter();
    starfieldRestart();
    specialRestart();
    specialfxRestart();
    memdbRestart(2);
    ingamemenuRestart();
    bgRestart();
    roomlightRestart();
    padRestart();
    hudRestart();
    gunRestart();
    bulletRestart();
    cartridgesRestart();
    playerRestart();
    musicRestart();
    menuEndMessage();
    decalRestart();
    lvSoundsRestart();
}

/**
 * Second half of loading a level: brings up the modules that the level type uses.
 *
 * @behavior Resets text and sound, picks the memory pool and resets either the modules of a front
 *     end level (101 to 105) or the full set of gameplay modules.
 */
void lvResetAfter(void) {
    textReset();
    soundResetAfter();
    switch (lvlevelnum) {
    case 101:
        memdbReset(1);
        playerReset();
        frontredReset();
        break;
    case 102:
        memdbReset(1);
        playerReset();
        frontmpgReset();
        musicReset();
        break;
    case 103:
        memdbReset(2);
        playerReset();
        mapmakerReset();
        musicReset();
        break;
    case 104:
        memdbReset(1);
        playerReset();
        musicReset();
#ifndef VERSION_US_1_1
        loadingReset();
#endif
        break;
    case 105:
        memdbReset(2);
        playerReset();
        creditsReset();
        musicReset();
        break;
    default:
        statsReset();
        pickupposReset();
        particleReset();
        weatherReset();
        zbtestResetAfter();
        starfieldReset();
        specialfxReset();
        specialReset();
        memdbReset(2);
        ingamemenuReset();
        bgReset();
        roomlightReset();
        padReset();
        hudReset();
        gunReset();
        bulletReset();
        cartridgesReset();
        playerReset();
        musicReset();
        menuEndMessage();
        decalReset();
        lvSoundsReset();
        break;
    }
}

/**
 * Tears the level down.
 *
 * @behavior Ends music, players and the modules of the level type, then the shared engine modules
 *     and memory. The memory card is ended on levels 102 and 103.
 */
void lvEnd(void) {
    switch (lvlevelnum) {
    case 101:
        musicEnd();
        playerEnd();
        frontredEnd();
        break;
    case 102:
        musicEnd();
        playerEnd();
        frontmpgEnd();
        break;
    case 103:
        musicEnd();
        playerEnd();
        mapmakerEnd();
        break;
    case 104:
        musicEnd();
        playerEnd();
        break;
    case 105:
        musicEnd();
        playerEnd();
        creditsEnd();
        break;
    default:
        musicEnd();
        cartridgesEnd();
        specialEnd();
        playerEnd();
        bulletEnd();
        gunEnd();
        hudEnd();
        padEnd();
        roomlightEnd();
        bgEnd();
        ingamemenuEnd();
        decalEnd();
        break;
    }
    enemyEnd();
    windowEnd();
    specialfxEnd();
    chrEnd();
    propEnd();
    particleEnd();
    timerEnd();
    zbtestEnd();
    soundEnd();
    if (lvlevelnum == 102 || lvlevelnum == 103) {
        mcardEnd();
    }
    frontEnd();
    textEnd();
    packfileEnd();
    memEnd();
}

/**
 * Runs the frame work that comes before the player updates.
 *
 * @behavior On gameplay levels ticks pickups, weather, room lists, AI, props, bullets, decals,
 *     casings, effects and auto aim. Front end levels tick props only, level 104 nothing.
 */
void lvTickBefore(void) {
    switch (lvlevelnum) {
    case 101:
        propTickBefore();
        break;
    case 102:
        propTickBefore();
        break;
    case 103:
        propTickBefore();
        break;
    case 104:
        break;
    case 105:
        propTickBefore();
        break;
    default:
        ipTick();
        starfieldTick();
        weatherTick();
        bgGetRoomsTick();
        aiTickBefore();
        propTickBefore();
        bulletTick();
        decalTick();
        cartridgesTick();
        specialfxTick();
        particleTick();
        playerAutoAimTick();
        break;
    }
}

/**
 * Runs the frame work that comes after the player updates.
 *
 * @behavior Ticks by level type: front end levels tick the window and, except level 104, animation,
 *     props, sound and music. Gameplay levels tick the background, lighting, characters, AI, sound,
 *     timer and statistics.
 * @hazard Front end levels read `currentplayer`, which MUST be set.
 */
void lvTickAfter(void) {
    switch (lvlevelnum) {
    case 101:
        windowTick();
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        animMtxTick();
        propTickAfter();
        soundTick();
        musicTick();
        mcardTick();
        break;
    case 102:
        windowTick();
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        animMtxTick();
        propTickAfter();
        soundTick();
        musicTick();
        mcardTick();
        break;
    case 104:
        windowTick();
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
#ifndef VERSION_US_1_1
        loadingTick();
#endif
        break;
    case 103:
        windowTick();
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        mapmakerTick();
        camTick();
        animMtxTick();
        propTickAfter();
        soundTick();
        musicTick();
        mcardTick();
        break;
    case 105:
        windowTick();
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        creditsTick();
        animMtxTick();
        propTickAfter();
        soundTick();
        musicTick();
        break;
    default:
        bgTick();
        animMtxTick();
        roomlightTick();
        propTickAfter();
        chrgunTick();
        aiEndTick();
        soundTick();
        musicTick();
        timerTick();
        statsTick();
        lvSoundsTick();
        ingamemenuCheckUnpause();
        break;
    }
}

/**
 * Updates one local player for this frame.
 *
 * @behavior Sets up the player's window and front end, then ticks the camera on front end levels,
 *     or on gameplay levels the menus, player, HUD, camera, weapons, portal visibility and props.
 * @note Button 0x800 or a disconnected pad pauses, and button 0x100 calls `ingamemenuStart`.
 *     `currentplayer` MUST be set.
 */
void lvTickPlayer(void) {
    frontSet(currentplayer->index);
    windowTick();
    windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
    frontTick();
    switch (lvlevelnum) {
    case 101:
    case 102:
    case 104:
    case 105:
        camTick();
        break;
    case 103:
        break;
    default:
        if (currentplayer->index == 0) {
            menuTick();
        }
        if (debugmenuGetJoyMode() != 1) {
            if ((joyNewBut(currentplayer->index) & 0x800) || joy_justdisconnected) {
                ingamemenuPause(currentplayer->index);
                joyClearButs(currentplayer->index, 0x800);
            } else if (joyNewBut(currentplayer->index) & 0x100) {
                ingamemenuStart(currentplayer->index);
                joyClearButs(currentplayer->index, 0x100);
            }
        }
        playerTick();
        hudTick();
        camTick();
        gunTick();
        bgPortalTick();
        propTickPlayer();
        break;
    }
}




int camGetMode(void);
void bulletMakeAttachedMinesInvisible(Prop *);
void *memdbAlloc(int);
void dlSetClipTag(int);
void bgFloorGfx(void);
void bgGfx(void);
void bgPortalGfx(void);
void bgPortalRectGfx(void);
void bgVolumeGfx(void);
void bgWallGfx(void);
void bulletGfx(void);
void creditsGfx(void);
void frontGfx(void);
void guiFlashAlpha(void);
void gunGfx(void);
void hudGfx(void);
void loadingGfx(void);
void mapmakerGfx(void);
void menuGfx(void);
void padGfx(void);
void particleGfx(void);
void pickupposGfx(void);
void playerHitPosGfx(void);
void propEditGfx(void);
void propGfxRoomPreproc(void);
void propUpdateRooms(void);
void specialfxGfx(void);
void starfieldGfx(void);
void weatherGfx(void);
void windowGfx(void);
void zbtestGfx(void);


#ifdef VERSION_US_1_1

Preload *preloadGetTexName(char *);
int textSelect(int);
void textSize(int *, int *, char *);
void textOutline(int, int, char *, int, int);
void textPrint(int *, int *, char *, int);
int dlSetBlend(int);
void dlSelectTextureKick(int);
void dlTextureRectangle(int, int, int, int, int, int, int, int, int);
#endif

/**
 * Draws the frame of the current player.
 *
 * @behavior Updates prop rooms, then draws the screen of a front end level, or on gameplay levels
 *     the background, first person guns, effects, debug views that are switched on, HUD and menus.
 *     It hides the player's own props while the background draws.
 * @note `currentplayer` MUST be set. US 1.1 draws the level 104 loading screen here and a DMA
 *     failure banner.
 * @note It restores the flags10 words it saved for both held props, but afterwards sets bit 0 of the
 *     carried bag or flag prop whatever its earlier value was.
 * @hazard The player's prop and its character record are followed without a null check.
 */
void lvGfx(void) {
#ifdef VERSION_US_1_1
    char buf[2000];
#endif
    u32 flags[4];
    union {
        Prop *prop;
        u32 flags;
    } held[2];
    u32 *packet, *matrix;

    propUpdateRooms();
    propGfxRoomPreproc();
    frontSet(currentplayer->index);
    if (!currentplayer->index) {
        guiFlashAlpha();
    }
    switch (lvlevelnum) {
    case 101:
    case 102:
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        windowGfx();
        dlSetClipTag(1);
        frontGfx();
        break;
    case 104:
#ifdef VERSION_US_1_1
    {
        int w, h, x, y, i;

        for (i = 0; i < 3; i++) {
            loadingtexnum[i] = preloadGetTexName(loadingtexfilenames[i])->loaded.texture;
        }
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        windowGfx();
        dlSetClipTag(1);
        sprintf(buf, "TimeSplitters\n");
        textSelect(2);
        fontflags &= ~1;
        textSize(&w, &h, buf);
        x = window.xc - w / 2;
        y = window.yc - 80;
        dlSetBlend(2);
        textOutline(x, y, buf, 0x40787880, 0x5080);
        sprintf(buf, "Loading...\n");
        textSelect(1);
        fontflags &= ~1;
        textSize(&w, &h, buf);
        x = window.xc - w / 2;
        y = window.yc - h / 2;
        dlSetBlend(2);
        textPrint(&x, &y, buf, 0x7f7f7f7f);
        dlSelectTextureKick(loadingtexnum[0]);
        dlTextureRectangle(64, 10, 576, 74, 0, 0, 8192, 2048, 0x7f7f7f7f);
        dlSelectTextureKick(loadingtexnum[1]);
        dlTextureRectangle(64, 74, 576, 138, 0, 0, 8192, 2048, 0x7f7f7f7f);
        dlSelectTextureKick(loadingtexnum[2]);
        dlTextureRectangle(64, 138, 576, 170, 0, 0, 8192, 1024, 0x7f7f7f7f);
        sprintf(buf, "\"TimeSplitters\" and \"Free Radical Design\" and all associated logos are trademarks of Free Radical Design Limited.\n"
                     "\"Eidos\" and the Eidos logo are trademarks of Eidos PLC.\n"
                     "\"Linux\" is the trademark of Linus Torvalds and is used with his permission.\n\n"
                     "(C) Free Radical Design Limited 1999-2000. All rights reserved.\n");
        fontflags |= 1;
        textSize(&w, &h, buf);
        x = window.xc - w / 2;
        y = window.y1 - h - 10;
        dlSetBlend(2);
        textPrint(&x, &y, buf, 0x7f7f7f7f);
        fontflags &= ~1;
    }
#else
        loadingGfx();
#endif
        break;
    case 103:
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        windowGfx();
        dlSetClipTag(1);
        mapmakerGfx();
        frontGfx();
        break;
    case 105:
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        windowGfx();
        dlSetClipTag(1);
        creditsGfx();
        break;
    default:
        windowSet(currentplayer->x1, currentplayer->y1, currentplayer->x2, currentplayer->y2);
        windowGfx();
        dlSetClipTag(1);
        held[0].prop = (Prop *)LV_PLAYER_CHR->hands[0].prop;
        held[1].prop = (Prop *)LV_PLAYER_CHR->hands[1].prop;
        flags[1] = held[0].prop ? held[0].prop->flags10 : 0;
        flags[2] = held[1].prop ? held[1].prop->flags10 : 0;
        if (camGetMode() != 2) {
            bulletMakeAttachedMinesInvisible(currentplayer->prop);
            if (held[0].prop) {
                held[0].prop->flags10 &= ~1u;
            }
            if (held[1].prop) {
                held[1].prop->flags10 &= ~1u;
            }
            if (LV_PLAYER_CHR->bagprop) {
                ((Prop *)LV_PLAYER_CHR->bagprop)->flags10 &= ~1u;
            }
            if (LV_PLAYER_CHR->hands[1].prop) {
                ((Prop *)LV_PLAYER_CHR->hands[1].prop)->flags10 &= ~1u;
            }
            if (LV_PLAYER_CHR->hands[0].prop) {
                ((Prop *)LV_PLAYER_CHR->hands[0].prop)->flags10 &= ~1u;
            }
        }
        bgGfx();
        if (held[0].prop) {
            held[0].prop->flags10 = flags[1];
        }
        if (held[1].prop) {
            held[1].prop->flags10 = flags[2];
        }
        if (LV_PLAYER_CHR->bagprop) {
            ((Prop *)LV_PLAYER_CHR->bagprop)->flags10 |= 1;
        }
        if (currentplayer->moveState != 4 && camGetMode() != 2) {
            gunGfx();
        }
        packet = memdbAlloc(80);
        gfxtag->id = 48;
        gfxtag->next = packet;
        gfxtag->qwc = 5;
        gfxtag++;
        matrix = (u32 *)currentplayer->viewMatrix;
        *packet++ = 0x01000404;
        *packet++ = 0x6c048004;
        *packet++ = matrix[0];
        *packet++ = matrix[1];
        *packet++ = matrix[2];
        *packet++ = matrix[3];
        *packet++ = matrix[4];
        *packet++ = matrix[5];
        *packet++ = matrix[6];
        *packet++ = matrix[7];
        *packet++ = matrix[8];
        *packet++ = matrix[9];
        *packet++ = matrix[10];
        *packet++ = matrix[11];
        *packet++ = matrix[12];
        *packet++ = matrix[13];
        *packet++ = matrix[14];
        *packet++ = matrix[15];
        *packet++ = 0x140007a8;
        *packet++ = 0x11000000;
        pickupposGfx();
        starfieldGfx();
        weatherGfx();
        bulletGfx();
        particleGfx();
        specialfxGfx();
        zbtestGfx();
        if (viewfloors) {
            bgFloorGfx();
        }
        if (viewwalls) {
            bgWallGfx();
        }
        if (viewvolumes) {
            bgVolumeGfx();
        }
        if (viewportals) {
            bgPortalGfx();
        }
        if (viewportalrects) {
            bgPortalRectGfx();
        }
        padGfx();
        propEditGfx();
        ipGfx();
        playerHitPosGfx();
        hudGfx();
        menuGfx();
        frontGfx();
        break;
    }
#ifdef VERSION_US_1_1
    if (numdmafail) {
        int w, h;
        sprintf(buf, "                       \n", numdmafail);
        textSize(&w, &h, buf);
        textOutline((640 - w) / 2, (224 - h) / 2, buf, 0x3f7f7f7f, 127);
    }
    if (lvlevelnum == 104) {
        int w, h;
        char *line;
        line = "                                ";
        textSize(&w, &h, line);
        textOutline((640 - w) / 2, 4, line, 0x3f7f7f7f, 127);
        line = "               ";
        textSize(&w, &h, line);
        textOutline((640 - w) / 2, 125, line, 0x3f7f7f7f, 127);
    }
#endif
}


/**
 * Starts the ambient loops of a newly loaded level.
 *
 * @behavior Calls `lvSoundsRestart`.
 */
void lvSoundsReset(void) {
    lvSoundsRestart();
}



int soundStartLoopRange(int sound, float *pos, float range);

/** Ambient loop position 1 of level 11. */
const LvSoundPosition level11Ambient1 = { { 42.5f, 3.4f, -22.5f } };
/** Ambient loop position 2 of level 11. */
const LvSoundPosition level11Ambient2 = { { 16.4f, 0.7f, 4.1f } };
/** Ambient loop position 3 of level 11. */
const LvSoundPosition level11Ambient3 = { { 21.5f, 3.7f, -39.3f } };
/** Ambient loop position 1 of level 21. */
const LvSoundPosition level21Ambient1 = { { 4.71f, 9.69f, 30.64f } };
/** Ambient loop position 2 of level 21. */
const LvSoundPosition level21Ambient2 = { { 7.0f, 4.65f, 34.16f } };
/** Ambient loop position 3 of level 21. */
const LvSoundPosition level21Ambient3 = { { 3.97f, 13.31f, 1.43f } };
/** Ambient loop position 1 of level 17. */
const LvSoundPosition level17Ambient1 = { { 12.09f, 2.69f, 9.41f } };
/** Ambient loop position 2 of level 17. */
const LvSoundPosition level17Ambient2 = { { 30.28f, 2.61f, 27.75f } };

/**
 * Places the looping ambient sounds of the levels that have them.
 *
 * @behavior Starts positioned loops on levels 11, 17 and 21. Other levels get none.
 */
void lvSoundsRestart(void) {
    LvSoundPosition first, second, level11Third, level21Third;

    switch (lvlevelnum) {
    case 11:
        first = level11Ambient1;
        soundStartLoopRange(4, first.coords, 15.0f);
        second = level11Ambient2;
        soundStartLoopRange(4, second.coords, 15.0f);
        level11Third = level11Ambient3;
        soundStartLoopRange(5, level11Third.coords, 15.0f);
        break;
    case 21:
        first = level21Ambient1;
        soundStartLoopRange(16, first.coords, 15.0f);
        second = level21Ambient2;
        soundStartLoopRange(16, second.coords, 15.0f);
        level21Third = level21Ambient3;
        soundStartLoopRange(15, level21Third.coords, 5.0f);
        break;
    case 17:
        first = level17Ambient1;
        soundStartLoopRange(1, first.coords, 20.0f);
        second = level17Ambient2;
        soundStartLoopRange(1, second.coords, 20.0f);
        break;
    }
}

/**
 * Per frame hook for level sounds.
 *
 * @behavior Does nothing.
 */
void lvSoundsTick(void) {
}

/**
 * Picks the dither mode for translucent geometry.
 *
 * @behavior Depends only on the level number.
 * @return 1 on level 23, otherwise 2.
 */
int lvGetDitherForXLU(void) {
    return (lvlevelnum == 0x17) ? 1 : 2;
}
