/* TimeSplitters (USA) v2.00, lv/setup_mansion.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIMansionHandler1(void);
void enemyAIFutureLastStandHandler(void);

/**
 * The one simple object of the Mansion level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `f` array of `setup_mansion_1up` and `setup_mansion_arcade`.
 */
LvPreA mansion_standard_props[1] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1FF, 270, 0.0015f, 11.5598f, 0.1695f, 0.0f, -1 },
};

/**
 * The 14 pickup records of the Mansion level in story mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_mansion_1up`.
 */
LvPreB mansion_pickups_1up[14] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0x1C0, -3, 2, 0.0f, 0, 0, 1323, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -3, 2, 0.0f, 0, 0, 1322, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -23, 32, 0.0f, 0, 0, 1271, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -23, 32, 0.0f, 0, 0, 1272, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, 335, 1, 0.0f, 0, 2, 1154, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1331, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -23, 32, 0.0f, 0, 0, 1063, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1338, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -23, 32, 0.0f, 0, 0, 1339, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1193, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1265, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -23, 32, 0.0f, 0, 0, 1388, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1152, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1263, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The 2 spawn points of the Mansion level in story mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_mansion_1up`.
 */
LvSetupExtref mansion_spawns_1up[2] = {
    /* kind, extref, mask, padnum */
    { 0x1C0, 1323, 6, 0 },
    { 0x1C0, 1322, 6, 0 },
};

/**
 * The 37 character entries of the Mansion level in story mode.
 *
 * @behavior `enemySetup` creates one character for each entry, reading it as a `PatrolInfo`; `group` is then its
 *     patrol path index. It is the `chars` array of `setup_mansion_1up`.
 */
LastStandSpawn mansion_NPCs_1up[37] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1342, 1091, 0x1C7, 0x200000, 2, 0 },
    { 1343, 0, 0x1C7, 0x100000, 2, 0 },
    { 1221, 0, 0x107, 8, 2, 3 },
    { 1229, 1085, 0x187, 0x80000, 2, 3 },
    { 1324, 1327, 0x1C7, 0x400000, 2, 0 },
    { 1325, 1327, 0x187, 0x200000, 2, 0 },
    { 1328, 1074, 0x107, 0x8000, 2, 0 },
    { 1330, 0, 0x188, 8, 2, 3 },
    { 1354, 0, 0x188, 8, 2, 3 },
    { 1061, 0, 0x108, 8, 2, 3 },
    { 1292, 0, 0x181, 8, 2, 3 },
    { 1367, 0, 0x1C8, 8, 2, 3 },
    { 1340, 0, 0x1C5, 8, 2, 3 },
    { 1341, 0, 0x185, 8, 2, 3 },
    { 1349, 0, 0x1C1, 8, 2, 3 },
    { 1348, 0, 0x185, 8, 2, 3 },
    { 1350, 0, 0x1C2, 8, -1, 3 },
    { 1351, 0, 0x182, 8, -1, 3 },
    { 1014, 0, 0x101, 8, 2, 3 },
    { 1313, 0, 0x1C2, 8, -1, 3 },
    { 1312, 0, 0x102, 8, -1, 3 },
    { 1020, 0, 0x101, 8, 2, 3 },
    { 1026, 0, 0x181, 8, 2, 3 },
    { 1311, 0, 0x1C1, 8, 2, 3 },
    { 1163, 0, 0x1C1, 8, 2, 3 },
    { 1172, 0, 0x181, 8, 2, 3 },
    { 1264, 0, 0x181, 8, 2, 3 },
    { 1184, 0, 0x101, 8, 2, 3 },
    { 1369, 0, 0x1C5, 8, 2, 3 },
    { 1370, 0, 0x185, 8, 2, 3 },
    { 1267, 0, 0x1C5, 8, 2, 3 },
    { 1191, 0, 0x105, 8, 2, 3 },
    { 1372, 0, 0x1C8, 8, 2, 3 },
    { 1268, 0, 0x185, 8, 2, 3 },
    { 1270, 0, 0x1C5, 8, 2, 3 },
    { 1111, 0, 0x188, 8, 2, 3 },
    { 1288, 0, 0x108, 8, 2, 3 },
};

/**
 * No patrol paths of the Mansion level in story mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_mansion_1up`.
 */
PatrolPath mansion_patrolroutes_1up[0] __attribute__((section(".data"))) = {};

/**
 * The AI event handlers of the Mansion level in story mode.
 *
 * @behavior The enemy code calls one of the handlers per tick, in rotation. It is the `handlers` array of
 *     `setup_mansion_1up`.
 */
void (*mansion_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1, enemyAIMansionHandler1,
};

/**
 * The 70 character spawn points of the Mansion level in story mode.
 *
 * @behavior The enemy code creates characters from them as the level runs and updates the run time counters and
 *     timers in place. It is the `points` array of `setup_mansion_1up`.
 */
SpawnPoint mansion_spawninfos_1up[70] = {
    /* create, id, combo, flags, trigger, paddata, limits, total, delay, active, count, alive, timer */
    { 0x40, 4, -1, 0x40008, 1, 1290, 1, 1, 0.5f, 0, 0, 0, 0.0f },
    { 0x40, 3, -1, 0x40008, 1, 1289, 1, 1, 0.5f, 0, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1, 1290, 2, 2, 1.5f, 0, 0, 0, 0.0f },
    { 0x180, 3, -1, 0x40008, 1, 1289, 2, 2, 1.75f, 0, 0, 0, 0.0f },
    { 0x100, 4, -1, 0x40008, 1, 1095, 2, 2, 2.0f, 0, 0, 0, 0.0f },
    { 0x100, 3, -1, 0x40008, 1, 1096, 2, 2, 2.25f, 0, 0, 0, 0.0f },
    { 0x1C0, 4, -1, 0x40008, 1095, 1093, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1092, 1094, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1092, 1090, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1078, 1219, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 3, -1, 0x40008, 1078, 1217, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1075, 1361, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, -1, 0x40008, 1065, 1059, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1059, 1057, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1059, 1055, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, -1, 0x40008, 1329, 1071, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1067, 1069, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1077, 1065, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, -1, 0x40008, 1055, 1053, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 3, -1, 0x40008, 1055, 1050, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 1, 2, 0x40008, 1045, 1335, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 7, 2, 0x80000, 1344, 1332, 1, 0x5120001, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 1, 2, 8, 1344, 1213, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 2, 8, 1344, 1384, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x534, 1298, 455, 0x80000, 0, 3, 0, 0, 0.0f, 0, 0, 0, 0.0f },
    { 0x180, 3, -1, 0x40008, 1336, 1334, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1336, 1333, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 5, 2, 0x4000, 1044, 1346, 1, 0x4B20001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 8, 2, 0x400000, 1044, 1383, 1, 0x4B20001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1193, 1192, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 1, 2, 0x40008, 1200, 1208, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 1, 2, 0x40008, 1200, 1209, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, -1, 8, 1360, 1258, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 8, 1360, 1359, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1197, 1025, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1265, 1036, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1265, 1035, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 2, 8, 1388, 1016, 0x20001, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 2, 0x40008, 1388, 1196, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 7, 2, 0x4000, 1197, 1355, 1, 0x4AC0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x80, 1, 2, 0x40008, 1195, 1357, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 1, 2, 0x40008, 1355, 1357, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 8, 2, 0x400000, 1195, 1356, 1, 0x54D0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 8, 2, 0x200000, 1195, 1368, 1, 0x54D0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 2, 0x40008, 1153, 1147, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 1, 2, 0x40008, 1153, 1151, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, -1, 0x40008, 1143, 1137, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 8, 2, 0x8000, 1153, 1371, 1, 0x47A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 1, 2, 0x40008, 1152, 1373, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 1, 2, 0x40008, 1152, 1253, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 1, 2, 0x40008, 1379, 1300, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 1, 2, 0x40008, 1379, 1139, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 8, 2, 0x200000, 1379, 1378, 1, 0x4870001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1158, 1254, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1158, 1156, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x40008, 1155, 1375, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 2, 2, 0x40008, 1155, 1376, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 3, -1, 0x40008, 1154, 1347, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 4, -1, 0x40008, 1154, 1153, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 3, -1, 0x40008, 1158, 1140, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 4, -1, 0x40008, 1158, 1248, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 2, 2, 0x40008, 1132, 1380, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 2, 2, 0x40008, 1132, 1381, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 8, 2, 8, 1132, 1385, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x100, 8, 2, 8, 1132, 1386, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 8, 2, 8, 1132, 1387, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 1132, 1236, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 1132, 1102, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x100000, 1132, 1240, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x100000, 1132, 1277, 0x20001, 1, 3.0f, 6, 0, 0, 0.0f },
};

/**
 * The 5 remote controlled props of the Mansion level in story mode.
 *
 * @behavior `lvLevelSetup` passes each entry whose create flags match to `remotePropNew`. It is the `e` array of
 *     `setup_mansion_1up`.
 */
LvPreE mansion_remotes_1up[5] = {
    /* create, prop, flags, owner, { pos }, yaw, { origin }, range, min, max, angle, velocity */
    { 0x1C0, 423, 2, 19, { -25.8f, 6.2f, -11.6f }, 0.0f, { -18.2f, 4.0f, -11.4f }, 6.0f, 50.0f, 130.0f, 90.0f, 0.5f },
    { 0x100, 423, 2, 19, { -21.6f, 6.2f, -15.3f }, 270.0f, { -21.4f, 4.0f, 2.86f }, 4.0f, 50.0f, 130.0f, 90.0f, 0.4f },
    { 0x1C0, 423, 2, 19, { -17.0f, 6.2f, -15.3f }, 270.0f, { -18.21f, 4.0f, -11.0f }, 6.0f, 50.0f, 130.0f, 90.0f, 0.3f },
    { 0x180, 423, 2, 19, { -12.56f, 6.2f, -15.3f }, 270.0f, { -14.24f, 4.0f, -11.0f }, 6.0f, 50.0f, 130.0f, 90.0f, 0.35f },
    { 0x1C0, 423, 2, 19, { -8.3f, 6.2f, -11.23f }, 180.0f, { -18.21f, 4.0f, -11.0f }, 6.0f, 50.0f, 130.0f, 90.0f, 0.45f },
};

/**
 * The 14 doors of the Mansion level.
 *
 * @behavior `lvLevelSetup` calls `doorNewInVolume` for each entry whose create flags match. It is the `c` array of
 *     `setup_mansion_1up` and `setup_mansion_arcade`.
 */
LvPreC mansion_doors_1up[14] = {
    /* create, prop, volume, options */
    { 0x1E0, 180, 1, 1 },
    { 0x1E0, 182, 2, 2 },
    { 0x1E0, 181, 3, 3 },
    { 0x1E0, 189, 4, 4 },
    { 0x1E0, 190, 5, 5 },
    { 0x1E0, 181, 6, 6 },
    { 0x1E0, 184, 7, 7 },
    { 0x1E0, 184, 8, 8 },
    { 0x1E0, 185, 9, 9 },
    { 0x1E0, 186, 10, 10 },
    { 0x1E0, 187, 11, 11 },
    { 0x1E0, 188, 12, 12 },
    { 0x1E0, 191, 13, 13 },
    { 0x1A0, 192, 14, 14 },
};

/**
 * The level setup table of the Mansion level in story mode.
 *
 * @behavior `lvGetSTORYSetup` returns it for level 8. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_mansion_1up = {
    .modeMask = 64,
    .gunpreset = 2,
    .props = mansion_pickups_1up,
    .numprops = 14,
    .c = mansion_doors_1up,
    .numc = 14,
    .extrefs = mansion_spawns_1up,
    .numextrefs = 2,
    .chars = mansion_NPCs_1up,
    .numchars = 37,
    .paths = mansion_patrolroutes_1up,
    .handlers = mansion_AIHandlers_1up,
    .numhandlers = 2,
    .points = mansion_spawninfos_1up,
    .numpoints = 70,
    .e = mansion_remotes_1up,
    .nume = 5,
    .f = mansion_standard_props,
    .numf = 1,
};

/**
 * The 63 pickup records of the Mansion level in arcade mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_mansion_arcade`.
 */
LvPreB mansion_pickups_arcade[63] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 5, -1, 2, 0.0f, 0, 0, 1258, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1219, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1241, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1265, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1248, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1250, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1264, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1076, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1235, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1209, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1216, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1213, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1226, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1227, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1021, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1027, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1270, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1262, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1061, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -32, 8, 0.6f, 0, 0, 1034, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -32, 8, 0.6f, 0, 0, 1240, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1121, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1280, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1287, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1286, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1242, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1054, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1292, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1293, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1051, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1057, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1207, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1311, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1011, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1012, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1024, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1269, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1248, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1304, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1142, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1235, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x2F, -3, 2, 0.0f, 0, 0, 1163, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1034, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1173, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -30, 4, 0.25f, 0, 0, 1204, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x2F, -30, 4, 0.25f, 0, 0, 1259, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.6f, 0, 0, 1221, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1115, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1050, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1029, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1139, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -3, 2, 0.0f, 0, 0, 1259, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -30, 4, 0.25f, 0, 0, 1258, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 335, 1, 0.0f, 0, 0, 1273, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 335, 1, 0.0f, 0, 0, 1256, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 335, 1, 0.0f, 0, 0, 1166, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 335, 1, 0.0f, 0, 0, 1320, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 335, 1, 0.0f, 0, 0, 1163, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 335, 1, 0.0f, 0, 0, 1319, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x20, -3, 2, 0.0f, 0, 0, 1021, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -3, 2, 0.0f, 0, 0, 1027, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 1, 335, 1, 0.0f, 0, 5, 1075, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
};

/**
 * The 54 spawn points of the Mansion level in arcade mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_mansion_arcade`.
 */
LvSetupExtref mansion_spawns_arcade[54] = {
    /* kind, extref, mask, padnum */
    { 5, 1056, 3, 0 },
    { 5, 1063, 3, 0 },
    { 5, 1071, 3, 0 },
    { 5, 1218, 3, 0 },
    { 5, 1206, 3, 0 },
    { 5, 1204, 3, 0 },
    { 5, 1215, 3, 0 },
    { 5, 1247, 3, 0 },
    { 5, 1189, 3, 0 },
    { 5, 1166, 3, 0 },
    { 5, 1261, 3, 0 },
    { 5, 1183, 3, 0 },
    { 5, 1249, 3, 0 },
    { 5, 1254, 3, 0 },
    { 5, 1224, 3, 0 },
    { 5, 1223, 3, 0 },
    { 5, 1115, 3, 0 },
    { 0x1F, 1288, 7, 0 },
    { 0x1F, 1276, 7, 0 },
    { 0x1F, 1119, 7, 0 },
    { 0x1F, 1118, 7, 0 },
    { 0x1F, 1117, 7, 0 },
    { 0x1F, 1296, 11, 0 },
    { 0x1F, 1295, 11, 0 },
    { 0x1F, 1294, 11, 0 },
    { 0x1F, 1299, 11, 0 },
    { 0x1F, 1297, 11, 0 },
    { 0x1F, 1020, 19, 0 },
    { 0x1F, 1026, 19, 0 },
    { 0x1F, 1310, 19, 0 },
    { 0x1F, 1313, 19, 0 },
    { 0x1F, 1312, 19, 0 },
    { 0x200, 1025, 33, 0 },
    { 0x200, 1024, 33, 0 },
    { 0x200, 1311, 33, 0 },
    { 0x200, 1353, 33, 0 },
    { 0x200, 1018, 33, 0 },
    { 0x200, 1424, 33, 0 },
    { 0x200, 1425, 33, 0 },
    { 0x200, 1081, 33, 0 },
    { 0x200, 1008, 33, 0 },
    { 0x200, 1426, 33, 0 },
    { 0x200, 1314, 33, 0 },
    { 0x200, 1313, 33, 0 },
    { 0x200, 1310, 33, 0 },
    { 0x200, 1207, 33, 0 },
    { 0x200, 1023, 33, 0 },
    { 0x1F, 1268, 35, 0 },
    { 0x1F, 1307, 35, 0 },
    { 0x1F, 1308, 35, 0 },
    { 0x1F, 1309, 35, 0 },
    { 0x1F, 1255, 35, 0 },
    { 0x20, 1350, 6, 0 },
    { 0x20, 1351, 6, 0 },
};

/**
 * The 36 Last Stand spawn entries of the Mansion level in arcade mode.
 *
 * @behavior `lvGetRandomLastStandNPC` picks among the entries of one `group` whose pad no active character is on. It
 *     is the `chars` array of `setup_mansion_arcade`.
 */
LastStandSpawn mansion_NPCs_arcade[36] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1389, 0, 3, 8, -1, 1 },
    { 1039, 0, 3, 8, -1, 1 },
    { 1392, 0, 3, 8, -1, 1 },
    { 1337, 0, 3, 8, -1, 1 },
    { 1390, 0, 3, 8, -1, 1 },
    { 1391, 0, 3, 8, -1, 1 },
    { 1395, 0, 4, 8, -1, 2 },
    { 1265, 0, 4, 8, -1, 2 },
    { 1396, 0, 4, 8, -1, 2 },
    { 1393, 0, 4, 8, -1, 2 },
    { 1399, 0, 4, 8, -1, 2 },
    { 1394, 0, 4, 8, -1, 2 },
    { 1409, 0, 6, 8, -1, 3 },
    { 1410, 0, 6, 8, -1, 3 },
    { 1411, 0, 6, 8, -1, 3 },
    { 1408, 0, 6, 8, -1, 3 },
    { 1407, 0, 6, 8, -1, 3 },
    { 1406, 0, 6, 8, -1, 3 },
    { 1400, 0, 2, 8, -1, 4 },
    { 1401, 0, 2, 8, -1, 4 },
    { 1402, 0, 2, 8, -1, 4 },
    { 1403, 0, 2, 8, -1, 4 },
    { 1404, 0, 2, 8, -1, 4 },
    { 1405, 0, 2, 8, -1, 4 },
    { 1415, 0, 1, 8, -1, 5 },
    { 1416, 0, 1, 8, -1, 5 },
    { 1417, 0, 1, 8, -1, 5 },
    { 1414, 0, 1, 8, -1, 5 },
    { 1413, 0, 1, 8, -1, 5 },
    { 1412, 0, 1, 8, -1, 5 },
    { 1422, 0, 5, 8, -1, 6 },
    { 1388, 0, 5, 8, -1, 6 },
    { 1418, 0, 5, 8, -1, 6 },
    { 1421, 0, 5, 8, -1, 6 },
    { 1420, 0, 5, 8, -1, 6 },
    { 1419, 0, 5, 8, -1, 6 },
};

/**
 * The AI event handler of the Mansion level in arcade mode.
 *
 * @behavior The enemy code calls one handler per tick, in rotation. It is the `handlers` array of
 *     `setup_mansion_arcade`.
 */
void (*mansion_AIHandlers_arcade[1])(void) __attribute__((section(".data"))) = { enemyAIFutureLastStandHandler };

/**
 * The level setup table of the Mansion level in arcade mode.
 *
 * @behavior `lvGetARCADESetup` returns it for level 8. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_mansion_arcade = {
    .modeMask = 55,
    .gunpreset = 2,
    .props = mansion_pickups_arcade,
    .numprops = 63,
    .c = mansion_doors_1up,
    .numc = 14,
    .extrefs = mansion_spawns_arcade,
    .numextrefs = 54,
    .chars = mansion_NPCs_arcade,
    .numchars = 36,
    .handlers = mansion_AIHandlers_arcade,
    .numhandlers = 1,
    .f = mansion_standard_props,
    .numf = 1,
};
