/* TimeSplitters (USA) v2.00, lv/setup_planet.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIFutureLastStandHandler(void);

/**
 * The 3 simple objects of the Planet X level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `f` array of `setup_planet_1up` and `setup_planet_arcade`.
 */
LvPreA planet_standard_props[3] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1FF, 276, 7.2588f, 33.048f, 35.9412f, 0.0f, -1 },
    { 0x1FF, 277, 7.8f, 32.82273f, 35.4f, 0.0f, -1 },
    { 0x1FF, 284, 0.0f, 0.0f, 0.0f, 0.0f, -1 },
};

/**
 * The one simple object of the Planet X level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `a` array of `setup_planet_1up`.
 */
LvPreA planet_props[1] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1C0, 279, -36.87f, 0.0f, -43.97f, 0.0f, -1 },
};

/**
 * The 18 pickup records of the Planet X level in story mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_planet_1up`.
 */
LvPreB planet_pickups_1up[18] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0x40, -3, 2, 0.0f, 0, 0, 1314, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, -4, 2, 0.0f, 0, 0, 1314, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, -3, 2, 0.0f, 0, 0, 1455, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, -4, 2, 0.0f, 0, 0, 1455, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x80, -3, 2, 0.0f, 0, 0, 1370, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x80, -4, 2, 0.0f, 0, 0, 1370, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x80, -3, 2, 0.0f, 0, 0, 1485, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x80, -4, 2, 0.0f, 0, 0, 1485, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x100, -3, 2, 0.0f, 0, 0, 1520, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x100, -4, 2, 0.0f, 0, 0, 1520, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x100, -3, 2, 0.0f, 0, 0, 1519, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x100, -4, 2, 0.0f, 0, 0, 1519, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, 334, 1, 0.0f, 0, 2, 1227, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x180, 334, 1, 0.0f, 0, 2, 1439, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x40, 338, 16, 0.0f, 0, 1, 1341, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x180, 338, 16, 0.0f, 0, 1, 1475, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1398, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -32, 8, 1.0f, 0, 0, 1406, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The 6 spawn points of the Planet X level in story mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_planet_1up`.
 */
LvSetupExtref planet_spawns_1up[6] = {
    /* kind, extref, mask, padnum */
    { 0x40, 1314, 6, 0 },
    { 0x40, 1455, 6, 0 },
    { 0x80, 1370, 6, 0 },
    { 0x80, 1485, 6, 0 },
    { 0x100, 1520, 6, 0 },
    { 0x100, 1519, 6, 0 },
};

/**
 * The 18 character entries of the Planet X level in story mode.
 *
 * @behavior `enemySetup` creates one character for each entry, reading it as a `PatrolInfo`; `group` is then its
 *     patrol path index. It is the `chars` array of `setup_planet_1up`.
 */
LastStandSpawn planet_NPCs_1up[18] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1120, 0, 0x81, 0x100000, 4, 0 },
    { 1110, 0, 0x81, 0x100000, 1, 0 },
    { 1169, 0, 0x81, 0x100000, 2, 0 },
    { 1420, 0, 0x81, 0x100000, 4, 0 },
    { 1415, 0, 0x81, 0x100000, 4, 0 },
    { 1010, 0, 0x81, 0x100000, 1, 0 },
    { 1413, 0, 0x1C2, 8, 0, 3 },
    { 1479, 0, 0x1C2, 8, 0, 3 },
    { 1481, 0, 0x1C2, 8, 0, 3 },
    { 1483, 0, 0x1C2, 8, 0, 3 },
    { 1435, 0, 0x1C2, 8, 0, 3 },
    { 1436, 0, 0x1C2, 8, 0, 3 },
    { 1515, 1073, 0x101, 0x200000, 1, 0 },
    { 1516, 1073, 0x101, 0x400000, 1, 0 },
    { 1518, 1081, 0x101, 0x200000, 1, 0 },
    { 1517, 1081, 0x101, 0x400000, 1, 0 },
    { 1521, 1081, 0x102, 0x200000, 0, 0 },
    { 1522, 1081, 0x102, 0x400000, 0, 0 },
};

/**
 * No patrol paths of the Planet X level in story mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_planet_1up`.
 */
PatrolPath planet_patrolroutes_1up[0] __attribute__((section(".data"))) = {};

/**
 * The AI event handler of the Planet X level in story mode.
 *
 * @behavior The enemy code calls one handler per tick, in rotation. It is the `handlers` array of
 *     `setup_planet_1up`.
 */
void (*planet_AIHandlers_1up[1])(void) __attribute__((section(".data"))) = { enemyAIDefaultSpawnHandler1 };

/**
 * The 78 character spawn points of the Planet X level in story mode.
 *
 * @behavior The enemy code creates characters from them as the level runs and updates the run time counters and
 *     timers in place. It is the `points` array of `setup_planet_1up`.
 */
SpawnPoint planet_spawninfos_1up[78] = {
    /* create, id, combo, flags, trigger, paddata, limits, total, delay, active, count, alive, timer */
    { 0x100, 2, 0, 0x40008, 1081, 1096, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 2, 0, 0x40008, 1081, 1100, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 0x400000, 1097, 1489, 1, 0x44D0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 0x200000, 1097, 1488, 1, 0x44F0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 0x4000, 1097, 1490, 1, 0x44F0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 0x4000, 1107, 1324, 1, 0x44F0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 0x4000, 1111, 1441, 1, 0x44F0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 8, 1112, 1128, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 8, 1112, 1120, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 8, 1119, 1408, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 0x40008, 1406, 1511, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 1, 0x40008, 1406, 1512, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 0x200000, 1131, 1492, 1, 0x46E0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 0x400000, 1131, 1493, 1, 0x46E0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 0x8000, 1131, 1144, 1, 0x46D0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 8, 1133, 1427, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 8, 1133, 1151, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 8, 1133, 1495, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 0, 8, 1133, 1494, 0x20001, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 3, 8, 1154, 1167, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1154, 1362, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1164, 1172, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1164, 1190, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1174, 1194, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1161, 1362, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1363, 1359, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1359, 1356, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1357, 1354, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1351, 1345, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1351, 1364, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 2, 1, 8, 1346, 1212, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 2, 1, 8, 1346, 1213, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x40, 0, -1, 8, 1346, 1212, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 8, 1346, 1213, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 8, 0, 1212, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x40, 0, -1, 8, 0, 1213, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 8, 1175, 1179, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x400000, 1182, 1506, 1, 0x4A10001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x4000, 1182, 1507, 1, 0x4A10001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1178, 1508, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1178, 1509, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 8, 1201, 1211, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 8, 1201, 1212, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 8, 1201, 1213, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 8, 1218, 1339, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1337, 1037, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1337, 1040, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1040, 1043, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1041, 1497, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1041, 1498, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1042, 1499, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1439, 1438, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1439, 1410, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1439, 1411, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1439, 1412, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 8, 1439, 1046, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 8, 1439, 1059, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 0, 0x400000, 1036, 1476, 1, 0x4080001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 0, 0x200000, 1036, 1478, 1, 0x40A0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1183, 1177, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1171, 1157, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1348, 1342, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1043, 1037, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1033, 1313, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1017, 1015, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1018, 1376, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1018, 1382, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1022, 1019, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1018, 1016, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1016, 1014, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1015, 1013, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1014, 1012, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1027, 1510, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1027, 1509, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1050, 1047, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1050, 1044, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1052, 1050, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1055, 1053, 1, 1, 0.5f, 6, 0, 0, 0.0f },
};

/**
 * The level setup table of the Planet X level in story mode.
 *
 * @behavior `lvGetSTORYSetup` returns it for level 9. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_planet_1up = {
    .modeMask = 64,
    .gunpreset = 7,
    .a = planet_props,
    .numa = 1,
    .props = planet_pickups_1up,
    .numprops = 18,
    .extrefs = planet_spawns_1up,
    .numextrefs = 6,
    .chars = planet_NPCs_1up,
    .numchars = 18,
    .paths = planet_patrolroutes_1up,
    .handlers = planet_AIHandlers_1up,
    .numhandlers = 1,
    .points = planet_spawninfos_1up,
    .numpoints = 78,
    .f = planet_standard_props,
    .numf = 3,
};

/**
 * The 44 pickup records of the Planet X level in arcade mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_planet_arcade`.
 */
LvPreB planet_pickups_arcade[44] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0x1F, -1, 2, 0.0f, 0, 0, 1322, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1325, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1430, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1228, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1434, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1436, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1069, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1065, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1401, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1425, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1090, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1247, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1179, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1428, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1423, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1213, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1053, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1416, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1383, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1010, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1403, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1395, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1023, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.6f, 0, 0, 1443, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1407, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1231, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1439, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1431, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1444, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1445, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1446, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1447, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1448, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1449, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1450, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 1, 334, 1, 0.0f, 0, 5, 1289, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x20, -1, 2, 0.0f, 0, 0, 1285, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -2, 2, 0.0f, 0, 0, 1401, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -4, 2, 0.0f, 0, 0, 1402, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -5, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -30, 4, 0.25f, 0, 0, 1008, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x20, -30, 4, 0.25f, 0, 0, 1280, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x20, -30, 4, 0.25f, 0, 0, 1443, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x20, -32, 8, 0.6f, 0, 0, 1303, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The 39 spawn points of the Planet X level in arcade mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_planet_arcade`.
 */
LvSetupExtref planet_spawns_arcade[39] = {
    /* kind, extref, mask, padnum */
    { 5, 1008, 3, 0 },
    { 5, 1402, 3, 0 },
    { 5, 1331, 3, 0 },
    { 5, 1303, 3, 0 },
    { 5, 1409, 3, 0 },
    { 5, 1375, 3, 0 },
    { 5, 1015, 3, 0 },
    { 5, 1419, 3, 0 },
    { 5, 1408, 3, 0 },
    { 5, 1398, 3, 0 },
    { 5, 1169, 3, 0 },
    { 5, 1429, 3, 0 },
    { 5, 1413, 3, 0 },
    { 0x1F, 1324, 7, 0 },
    { 0x1F, 1323, 7, 0 },
    { 0x1F, 1321, 7, 0 },
    { 0x1F, 1326, 7, 0 },
    { 0x1F, 1327, 7, 0 },
    { 0x1F, 1440, 7, 0 },
    { 0x1F, 1226, 11, 0 },
    { 0x1F, 1230, 11, 0 },
    { 0x1F, 1225, 11, 0 },
    { 0x1F, 1229, 11, 0 },
    { 0x1F, 1227, 11, 0 },
    { 0x1F, 1442, 11, 0 },
    { 0x1F, 1438, 19, 0 },
    { 0x1F, 1410, 19, 0 },
    { 0x1F, 1068, 19, 0 },
    { 0x1F, 1064, 19, 0 },
    { 0x1F, 1410, 19, 0 },
    { 0x1F, 1061, 19, 0 },
    { 0x1F, 1307, 35, 0 },
    { 0x1F, 1433, 35, 0 },
    { 0x1F, 1432, 35, 0 },
    { 0x1F, 1437, 35, 0 },
    { 0x1F, 1435, 35, 0 },
    { 0x1F, 1394, 35, 0 },
    { 0x20, 1291, 6, 0 },
    { 0x20, 1314, 6, 0 },
};

/**
 * The 30 Last Stand spawn entries of the Planet X level in arcade mode.
 *
 * @behavior `lvGetRandomLastStandNPC` picks among the entries of one `group` whose pad no active character is on. It
 *     is the `chars` array of `setup_planet_arcade`.
 */
LastStandSpawn planet_NPCs_arcade[30] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1420, 0, 4, 0x100000, 1, 0 },
    { 1010, 0, 4, 0x100000, 1, 0 },
    { 1500, 0, 4, 0x100000, 1, 0 },
    { 1501, 0, 4, 0x100000, 1, 0 },
    { 1271, 0, 1, 8, 0, 1 },
    { 1270, 0, 1, 8, 1, 1 },
    { 1269, 0, 1, 8, 0, 1 },
    { 1268, 0, 1, 8, 1, 1 },
    { 1267, 0, 1, 8, 0, 1 },
    { 1091, 0, 2, 8, 1, 2 },
    { 1093, 0, 2, 8, 0, 2 },
    { 1092, 0, 2, 8, 1, 2 },
    { 1462, 0, 2, 8, 0, 2 },
    { 1249, 0, 2, 8, 1, 2 },
    { 1252, 0, 2, 8, 0, 2 },
    { 1463, 0, 2, 8, 1, 2 },
    { 1113, 0, 3, 8, 0, 3 },
    { 1112, 0, 3, 8, 1, 3 },
    { 1106, 0, 3, 8, 0, 3 },
    { 1108, 0, 3, 8, 1, 3 },
    { 1109, 0, 3, 8, 0, 3 },
    { 1466, 0, 7, 8, 1, 4 },
    { 1303, 0, 7, 8, 0, 4 },
    { 1464, 0, 7, 8, 1, 4 },
    { 1465, 0, 7, 8, 0, 4 },
    { 1467, 0, 7, 8, 1, 4 },
    { 1261, 0, 5, 8, 0, 5 },
    { 1390, 0, 5, 8, 1, 5 },
    { 1471, 0, 5, 8, 0, 5 },
    { 1461, 0, 5, 8, 1, 5 },
};

/**
 * The one remote controlled prop of the Planet X level in arcade mode.
 *
 * @behavior `lvLevelSetup` passes each entry whose create flags match to `remotePropNew`. It is the `e` array of
 *     `setup_planet_arcade`.
 */
LvPreE planet_remotes_arcade[1] = {
    /* create, prop, flags, owner, { pos }, yaw, { origin }, range, min, max, angle, velocity */
    { 0x20, 425, 0x20, 27, { 32.78f, 1.0f, 7.53f }, 90.0f, { 12.96f, 0.0f, 48.85f }, 4.0f, 0.0f, 0.0f, 0.0f, 1.0f },
};

/**
 * The 4 simple objects of the Planet X level in arcade mode.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `a` array of `setup_planet_arcade`.
 */
LvPreA planet_props_arcade[4] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x20, 201, 22.56f, 0.0f, -0.8f, 0.0f, 0 },
    { 0x20, 201, 36.8f, 0.0f, -9.8f, 0.0f, 0 },
    { 0x20, 201, 44.39f, 0.0f, 6.72f, 0.0f, 0 },
    { 0x20, 201, 23.19f, 0.0f, 18.33f, 0.0f, 0 },
};

/**
 * The AI event handler of the Planet X level in arcade mode.
 *
 * @behavior The enemy code calls one handler per tick, in rotation. It is the `handlers` array of
 *     `setup_planet_arcade`.
 */
void (*planet_AIHandlers_arcade[1])(void) __attribute__((section(".data"))) = { enemyAIFutureLastStandHandler };

/**
 * The level setup table of the Planet X level in arcade mode.
 *
 * @behavior `lvGetARCADESetup` returns it for level 9. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_planet_arcade = {
    .modeMask = 55,
    .gunpreset = 7,
    .a = planet_props_arcade,
    .numa = 4,
    .props = planet_pickups_arcade,
    .numprops = 44,
    .extrefs = planet_spawns_arcade,
    .numextrefs = 39,
    .chars = planet_NPCs_arcade,
    .numchars = 30,
    .handlers = planet_AIHandlers_arcade,
    .numhandlers = 1,
    .e = planet_remotes_arcade,
    .nume = 1,
    .f = planet_standard_props,
    .numf = 3,
};
