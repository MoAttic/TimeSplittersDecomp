/* TimeSplitters (USA) v2.00, lv/setup_docks.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIDocksHandler1(void);

/**
 * The 25 simple objects of the Docks level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `a` array of `setup_docks_1up` and `setup_docks_arcade`.
 */
LvPreA docks_props[25] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1C0, 291, 24.6f, 0.0f, 5.7f, 330.0f, -1 },
    { 0x1C0, 291, 23.16f, 0.0f, 5.58f, 61.0f, -1 },
    { 0x1C0, 291, 23.22f, 1.1f, 5.67f, 34.0f, -1 },
    { 0x1C0, 291, 24.6f, 1.1f, 5.48f, 36.0f, -1 },
    { 0x1C0, 291, 19.95f, 0.0f, 5.25f, 322.0f, -1 },
    { 0x1C0, 291, 18.86f, 0.0f, 5.81f, 40.0f, -1 },
    { 0x1C0, 291, 19.29f, 1.1f, 5.47f, 0.0f, -1 },
    { 0x1C0, 291, 19.64f, 0.0f, -28.57f, 10.0f, -1 },
    { 0x1C0, 291, 22.18f, 0.0f, -32.45f, 341.0f, -1 },
    { 0x1C0, 291, 23.34f, 0.0f, -32.23f, 347.0f, -1 },
    { 0x1C0, 291, 3.246719f, 0.0f, -16.55882f, 8.0f, -1 },
    { 0x1C0, 291, 1.315331f, 0.0f, -21.496597f, 342.0f, -1 },
    { 0x1C0, 195, -9.128048f, 0.0f, -10.822387f, 48.0f, -1 },
    { 0x1C0, 195, -9.106405f, 0.0f, -12.485429f, 0.0f, -1 },
    { 0x1C0, 195, -11.11726f, 0.0f, -4.725302f, 41.0f, -1 },
    { 0x1C0, 291, -10.198796f, 0.0f, -3.37924f, 342.0f, -1 },
    { 0x1C0, 195, -1.62f, 6.0f, -40.36f, 2.0f, -1 },
    { 0x1C0, 195, 2.58f, 6.0f, -28.93f, 282.0f, -1 },
    { 0x1C0, 291, 9.87f, 0.0f, 61.83f, 28.0f, -1 },
    { 0x1C0, 291, 9.8f, 0.0f, 60.43f, 95.0f, -1 },
    { 0x1C0, 291, 10.4f, 0.0f, 59.2f, 333.0f, -1 },
    { 0x1C0, 291, 10.62f, 0.0f, 57.73f, 245.0f, -1 },
    { 0x1C0, 291, 9.77f, 0.0f, 56.56f, 305.0f, -1 },
    { 0x1C0, 291, 11.22f, 0.0f, 55.97f, 139.0f, -1 },
    { 0x1C0, 291, 10.17f, 1.11f, 59.67f, 306.0f, -1 },
};

/**
 * The 3 simple objects of the Docks level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `f` array of `setup_docks_1up` and `setup_docks_arcade`.
 */
LvPreA docks_standard_props[3] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1FF, 315, 0.0f, 0.0f, 0.0f, 0.0f, -1 },
    { 0x1FF, 318, 0.0f, 0.0f, 0.0f, 0.0f, -1 },
    { 0x1FF, 314, 0.0f, 0.75f, 0.0f, 0.0f, -1 },
};

/**
 * The 13 pickup records of the Docks level in story mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_docks_1up`.
 */
LvPreB docks_pickups_1up[13] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1309, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1309, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1308, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1308, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, 336, 1, 0.0f, 0, 2, 1450, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1277, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1455, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, -5, 2, 0.0f, 0, 0, 1456, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, -30, 4, 0.5f, 0, 0, 1380, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x80, -23, 32, 0.0f, 0, 0, 1380, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x80, -23, 32, 0.0f, 0, 0, 1456, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x40, -25, 32, 0.0f, 0, 0, 1458, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -32, 8, 0.5f, 0, 0, 1458, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The 2 spawn points of the Docks level in story mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_docks_1up`.
 */
LvSetupExtref docks_spawns_1up[2] = {
    /* kind, extref, mask, padnum */
    { 0x1C0, 1309, 6, 0 },
    { 0x1C0, 1308, 6, 0 },
};

/**
 * The 38 character entries of the Docks level in story mode.
 *
 * @behavior `enemySetup` creates one character for each entry, reading it as a `PatrolInfo`; `group` is then its
 *     patrol path index. It is the `chars` array of `setup_docks_1up`.
 */
LastStandSpawn docks_NPCs_1up[38] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1153, 0, 0x41, 0x50000, 1, 0 },
    { 1147, 0, 0x81, 0x50000, 1, 4 },
    { 1017, 0, 0x1C1, 0x50000, 1, 1 },
    { 1443, 1428, 0x101, 0x80000, 1, 0 },
    { 1442, 1428, 0x101, 0x80000, 1, 0 },
    { 1444, 1427, 0x181, 0x400000, 1, 0 },
    { 1346, 0, 0x1C1, 8, 1, 0 },
    { 1347, 1137, 0x1C1, 0x80000, 1, 0 },
    { 1348, 1137, 0x1C1, 0x80000, 1, 0 },
    { 1355, 0, 0x1C4, 0x100000, 3, 0 },
    { 1354, 0, 0x84, 0x100000, 3, 0 },
    { 1358, 0, 0x104, 0x100000, 3, 0 },
    { 1361, 0, 0x44, 0x100000, 3, 0 },
    { 1365, 0, 0x84, 0x100000, 3, 0 },
    { 1369, 0, 0x104, 0x100000, 3, 0 },
    { 1366, 0, 0x44, 0x100000, 3, 0 },
    { 1373, 0, 0x1C4, 0x100000, 3, 0 },
    { 1371, 0, 0x1C4, 0x100000, 3, 0 },
    { 1352, 0, 0x1C1, 0x80000, 1, 0 },
    { 1122, 0, 0x81, 0x80000, 1, 0 },
    { 1353, 0, 0x101, 0x80000, 1, 0 },
    { 1303, 1039, 0x1C4, 0x4000, 1, 0 },
    { 1052, 0, 0x1C1, 8, 1, 3 },
    { 1178, 0, 0x1C1, 8, 1, 3 },
    { 1175, 0, 0x1C1, 8, 1, 3 },
    { 1305, 1025, 0x1C4, 0x4000, 1, 0 },
    { 1315, 0, 0x81, 8, 1, 3 },
    { 1316, 0, 0x101, 8, 1, 3 },
    { 1317, 0, 0x1C1, 0x100000, 1, 3 },
    { 1248, 0, 0x1C1, 8, 1, 3 },
    { 1313, 0, 0x81, 8, 1, 3 },
    { 1314, 0, 0x101, 8, 1, 3 },
    { 1378, 1229, 0x81, 0x4000, 1, 0 },
    { 1272, 0, 0x1C1, 8, 1, 3 },
    { 1206, 0, 0x101, 8, 1, 3 },
    { 1404, 0, 0x84, 0x100000, 3, 0 },
    { 1457, 0, 0x1C3, 8, 1, 3 },
    { 1459, 0, 0x1C3, 8, 1, 3 },
};

/**
 * A patrol path of the Docks level in story mode: 5 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `docks_patrolroutes_1up` point to it.
 */
static int docks_patrol00_1up[6] = { 1153, 1149, 1139, 1137, 1135, -1 };

/**
 * A patrol path of the Docks level in story mode: 2 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `docks_patrolroutes_1up` point to it.
 */
static int docks_patrol01_1up[3] = { 1017, 1013, -1 };

/**
 * A patrol path of the Docks level in story mode: 2 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `docks_patrolroutes_1up` point to it.
 */
static int docks_patrol02_1up[3] = { 1013, 1006, -1 };

/**
 * A patrol path of the Docks level in story mode: 5 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `docks_patrolroutes_1up` point to it.
 */
static int docks_patrol03_1up[6] = { 1296, 1295, 1294, 1291, 1290, -1 };

/**
 * A patrol path of the Docks level in story mode: 8 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `docks_patrolroutes_1up` point to it.
 */
static int docks_patrol04_1up[9] = { 1147, 1148, 1441, 1144, 1141, 1142, 1143, 1150, -1 };

/**
 * The 5 patrol paths of the Docks level in story mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_docks_1up`.
 */
PatrolPath docks_patrolroutes_1up[5] = {
    /* pads, padCount */
    { docks_patrol00_1up, sizeof(docks_patrol00_1up) },
    { docks_patrol01_1up, sizeof(docks_patrol01_1up) },
    { docks_patrol02_1up, sizeof(docks_patrol02_1up) },
    { docks_patrol03_1up, sizeof(docks_patrol03_1up) },
    { docks_patrol04_1up, sizeof(docks_patrol04_1up) },
};

/**
 * The AI event handlers of the Docks level in story mode.
 *
 * @behavior The enemy code calls one of the handlers per tick, in rotation. It is the `handlers` array of
 *     `setup_docks_1up`.
 */
void (*docks_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1, enemyAIDocksHandler1,
};

/**
 * The 21 character spawn points of the Docks level in story mode.
 *
 * @behavior The enemy code creates characters from them as the level runs and updates the run time counters and
 *     timers in place. It is the `points` array of `setup_docks_1up`.
 */
SpawnPoint docks_spawninfos_1up[21] = {
    /* create, id, combo, flags, trigger, paddata, limits, total, delay, active, count, alive, timer */
    { 0x1C0, 1, 1, 0x80000, 1091, 1451, 1, 0x4E30001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 1, 1, 8, 1091, 1452, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 1, 1, 8, 1091, 1453, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x200000, 1030, 1020, 1, 0x4020001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x400000, 1030, 1446, 1, 0x4020001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 2, 0x40008, 1289, 1394, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 2, 0x40008, 1290, 1406, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 2, 8, 1008, 1292, 0x20001, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x200000, 1025, 1386, 1, 0x50A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x400000, 1025, 1447, 1, 0x50A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x80000, 1026, 1449, 0x40001, 0x50A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x80000, 1026, 1396, 0x40001, 0x50A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x80000, 1026, 1448, 0x40001, 0x50A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1450, 1394, 1, 1, 0.55f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1394, 1410, 1, 1, 0.55f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1290, 1006, 1, 1, 0.55f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1290, 1004, 1, 1, 0.55f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1164, 1115, 1, 1, 0.55f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1289, -268431611, 1, 0x32, 2.5f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1289, -268429040, 1, 0x32, 1.5f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1289, -268426471, 1, 0x32, 3.5f, 6, 0, 0, 0.0f },
};

/**
 * The 2 remote controlled props of the Docks level in story mode.
 *
 * @behavior `lvLevelSetup` passes each entry whose create flags match to `remotePropNew`. It is the `e` array of
 *     `setup_docks_1up`.
 */
LvPreE docks_remotes_1up[2] = {
    /* create, prop, flags, owner, { pos }, yaw, { origin }, range, min, max, angle, velocity */
    { 0x1C0, 420, 2, 2, { 2.4f, 4.5f, 53.5f }, 180.0f, { 4.89f, 0.0f, 70.0f }, 10.0f, 140.0f, 220.0f, 180.0f, 0.5f },
    { 0x1C0, 420, 2, 2, { 9.324f, 5.0f, 23.604f }, 90.0f, { -1.25f, 0.0f, 13.0f }, 4.0f, 90.0f, 180.0f, 135.0f, 0.7f },
};

/**
 * The 4 doors of the Docks level.
 *
 * @behavior `lvLevelSetup` calls `doorNewInVolume` for each entry whose create flags match. It is the `c` array of
 *     `setup_docks_1up`.
 */
LvPreC docks_doors_1up[4] = {
    /* create, prop, volume, options */
    { 0x1C0, 281, 1, 1 },
    { 0x1C0, 281, 2, 2 },
    { 0x1C0, 281, 3, 3 },
    { 0x1C0, 281, 5, 5 },
};

/**
 * The level setup table of the Docks level in story mode.
 *
 * @behavior `lvGetSTORYSetup` returns it for level 24. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_docks_1up = {
    .modeMask = 64,
    .gunpreset = 5,
    .a = docks_props,
    .numa = 25,
    .props = docks_pickups_1up,
    .numprops = 13,
    .c = docks_doors_1up,
    .numc = 4,
    .extrefs = docks_spawns_1up,
    .numextrefs = 2,
    .chars = docks_NPCs_1up,
    .numchars = 38,
    .paths = docks_patrolroutes_1up,
    .numpaths = 5,
    .handlers = docks_AIHandlers_1up,
    .numhandlers = 2,
    .points = docks_spawninfos_1up,
    .numpoints = 21,
    .e = docks_remotes_1up,
    .nume = 2,
    .f = docks_standard_props,
    .numf = 3,
};

/**
 * The 67 pickup records of the Docks level in arcade mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_docks_arcade`.
 */
LvPreB docks_pickups_arcade[67] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0xD, -1, 2, 0.0f, 0, 0, 1065, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1064, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -2, 2, 0.0f, 0, 0, 1188, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -3, 2, 0.0f, 0, 0, 1068, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -4, 2, 0.0f, 0, 0, 1049, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -5, 2, 0.0f, 0, 0, 1184, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1048, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1035, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -1, 2, 0.0f, 0, 0, 1163, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1159, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -3, 2, 0.0f, 0, 0, 1024, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -4, 2, 0.0f, 0, 0, 1400, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -5, 2, 0.0f, 0, 0, 1029, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1017, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -3, 2, 0.0f, 0, 0, 1266, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -4, 2, 0.0f, 0, 0, 1314, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1324, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1260, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1316, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -1, 2, 0.0f, 0, 0, 1196, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -2, 2, 0.0f, 0, 0, 1284, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -3, 2, 0.0f, 0, 0, 1132, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1129, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -30, 4, 0.5f, 0, 0, 1307, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1308, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1142, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1415, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1412, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1396, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1410, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1280, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1284, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1128, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1125, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1206, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1327, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1273, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1402, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -8, 16, 0.0f, 0, 3, 1277, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1129, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -8, 16, 0.0f, 0, 3, 1278, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1250, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1257, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1423, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1251, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1421, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1252, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1256, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1422, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1420, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1253, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1424, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 336, 1, 0.0f, 0, 0, 1425, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 1, 336, 1, 0.0f, 0, 5, 1069, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1411, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1328, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1440, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1329, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1148, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1439, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1350, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1383, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1292, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -5, 2, 0.0f, 0, 0, 1398, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -6, 16, 0.0f, 0, 1, 1277, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
};

/**
 * The 56 spawn points of the Docks level in arcade mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_docks_arcade`.
 */
LvSetupExtref docks_spawns_arcade[56] = {
    /* kind, extref, mask, padnum */
    { 0x3F, 1181, 3, 0 },
    { 0x3F, 1175, 3, 0 },
    { 0x3F, 1303, 3, 0 },
    { 0x3F, 1046, 3, 0 },
    { 0x3F, 1160, 3, 0 },
    { 0x3F, 1287, 3, 0 },
    { 0x3F, 1007, 3, 0 },
    { 0x3F, 1304, 3, 0 },
    { 0x3F, 1313, 3, 0 },
    { 0x3F, 1206, 3, 0 },
    { 0x3F, 1278, 3, 0 },
    { 0x3F, 1131, 3, 0 },
    { 0x3F, 1199, 3, 0 },
    { 0x3F, 1325, 3, 0 },
    { 0x3F, 1309, 3, 0 },
    { 0x37, 1270, 7, 0 },
    { 0x37, 1272, 7, 0 },
    { 0x37, 1413, 7, 0 },
    { 0x37, 1414, 7, 0 },
    { 0x37, 1265, 7, 0 },
    { 0x37, 1312, 7, 0 },
    { 0x37, 1388, 11, 0 },
    { 0x37, 1387, 11, 0 },
    { 0x37, 1400, 11, 0 },
    { 0x37, 1398, 11, 0 },
    { 0x37, 1380, 11, 0 },
    { 0x37, 1409, 11, 0 },
    { 0x37, 1282, 19, 0 },
    { 0x2F, 1278, 19, 0 },
    { 0x37, 1279, 19, 0 },
    { 0x37, 1275, 19, 0 },
    { 0x37, 1198, 19, 0 },
    { 0x37, 1200, 19, 0 },
    { 0x37, 1337, 35, 0 },
    { 0x37, 1336, 35, 0 },
    { 0x37, 1411, 35, 0 },
    { 0x37, 1416, 35, 0 },
    { 0x37, 1417, 35, 0 },
    { 0x37, 1418, 35, 0 },
    { 0x10, 1281, 19, 0 },
    { 8, 1433, 7, 0 },
    { 8, 1438, 7, 0 },
    { 8, 1330, 7, 0 },
    { 8, 1154, 7, 0 },
    { 8, 1308, 7, 0 },
    { 8, 1437, 7, 0 },
    { 8, 1285, 7, 0 },
    { 8, 1152, 7, 0 },
    { 8, 1052, 9, 0 },
    { 8, 1303, 9, 0 },
    { 8, 1059, 9, 0 },
    { 8, 1336, 9, 0 },
    { 8, 1032, 9, 0 },
    { 8, 1305, 9, 0 },
    { 8, 1270, 9, 0 },
    { 8, 1313, 9, 0 },
};

/**
 * A patrol path of the Docks level: 16 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `docks_patrolroutes_arcade` point to it.
 */
static int docks_patrol_esc[17] = {
    1428, 1139, 1135, 1098, 1093, 1086, 1081, 1429, 1431, 1430, 1210, 1205, 1204, 1196, 1432, 1277, -1,
};

/**
 * The one patrol path of the Docks level in arcade mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_docks_arcade`.
 */
PatrolPath docks_patrolroutes_arcade[1] __attribute__((section(".data"))) = {
    /* pads, padCount */
    { docks_patrol_esc, sizeof(docks_patrol_esc) },
};

/**
 * The 3 remote controlled props of the Docks level in arcade mode.
 *
 * @behavior `lvLevelSetup` passes each entry whose create flags match to `remotePropNew`. It is the `e` array of
 *     `setup_docks_arcade`.
 */
LvPreE docks_remotes_arcade[3] = {
    /* create, prop, flags, owner, { pos }, yaw, { origin }, range, min, max, angle, velocity */
    { 8, 420, 2, 19, { 9.324f, 5.0f, 15.6f }, 270.0f, { 6.5f, 0.0f, 16.35f }, 4.0f, 10.0f, 170.0f, 90.0f, 1.0f },
    { 8, 420, 2, 19, { 9.324f, 5.0f, 23.604f }, 90.0f, { 6.5f, 0.0f, 16.35f }, 4.0f, 10.0f, 170.0f, 90.0f, 1.0f },
    { 8, 420, 2, 19, { 4.308f, 5.0f, 54.804f }, 270.0f, { 12.96f, 0.0f, 48.85f }, 4.0f, 90.0f, 170.0f, 90.0f, 1.0f },
};

/**
 * The level setup table of the Docks level in arcade mode.
 *
 * @behavior `lvGetARCADESetup` returns it for level 24. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_docks_arcade = {
    .modeMask = 31,
    .gunpreset = 5,
    .a = docks_props,
    .numa = 25,
    .props = docks_pickups_arcade,
    .numprops = 67,
    .extrefs = docks_spawns_arcade,
    .numextrefs = 56,
    .paths = docks_patrolroutes_arcade,
    .numpaths = 1,
    .e = docks_remotes_arcade,
    .nume = 3,
    .f = docks_standard_props,
    .numf = 3,
};
