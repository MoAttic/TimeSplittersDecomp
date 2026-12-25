/* TimeSplitters (USA) v2.00, lv/setup_scifi.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIScifiHandler1(void);

/**
 * The 4 simple objects that the setups of the Sci-Fi level share.
 *
 * @behavior Prop numbers 253, 287. Listed by `setup_scifi_1up` and `setup_scifi_arcade`.
 */
LvPreA scifi_standard_props[4] = {
    { 0x1FF, 253, 58.994f, 1.702f, 24.897f, 0.0f, -1 },
    { 0x1FF, 253, 12.38f, 1.613f, 44.204f, 180.0f, -1 },
    { 0x1FF, 253, 46.219f, 0.813f, -13.84f, -90.0f, -1 },
    { 0x1FF, 287, 35.83f, 4.667f, -51.81f, 0.0f, 0 },
};

/**
 * The special effects that the setups of the Sci-Fi level share.
 *
 * @behavior 2 effects passed to `specialfxNew`, listed by `setup_scifi_1up` and `setup_scifi_arcade`.
 */
LvEffect scifi_fx[2] = {
    { 0, { 22.33f, 3.0f, -57.88f }, 0 },
    { 0, { 22.45f, 3.0f, -51.48f }, 0 },
};

/**
 * The pickups of the story setup of the Sci-Fi level.
 *
 * @behavior 14 records: 6 weapon set slots, 2 health items, 2 armour items, 3 items of prop 331 and 1 item of
 *     prop 338.
 */
LvPreB scifi_pickups_1up[14] = {
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1259, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1262, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -3, 2, 0.0f, 0, 0, 1265, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1380, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -5, 2, 0.0f, 0, 0, 1357, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -5, 2, 0.0f, 0, 0, 1277, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x180, -30, 4, 0.25f, 0, 0, 1276, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x180, -32, 8, 1.0f, 0, 0, 1148, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1393, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -32, 8, 1.0f, 0, 0, 1141, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, 331, 1, 0.0f, 0, 2, 1282, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x80, 331, 1, 0.0f, 0, 2, 1353, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x100, 331, 1, 0.0f, 0, 2, 1328, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1260, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The spawn points of the story setup of the Sci-Fi level.
 *
 * @behavior 2 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref scifi_spawns_1up[2] = {
    { 0x1C0, 1259, 0x6, 0 },
    { 0x1C0, 1262, 0x6, 0 },
};

/**
 * The characters of the story setup of the Sci-Fi level.
 *
 * @behavior 42 entries in spawn groups or patrol path 0, 3, listed by `setup_scifi_1up`.
 */
LastStandSpawn scifi_NPCs_1up[42] = {
    { 1130, 0, 0x101, 0x100000, 4, 0 },
    { 1134, 0, 0x1C1, 0x100000, 1, 0 },
    { 1124, 0, 0x181, 0x100000, 0, 0 },
    { 1120, 0, 0x1C1, 0x100000, 1, 0 },
    { 1253, 0, 0x1C2, 0x100000, 3, 0 },
    { 1248, 0, 0x1C1, 0x8, 0, 0 },
    { 1249, 0, 0x101, 0x80000, 0, 0 },
    { 1269, 0, 0x1C1, 0x80000, 1, 0 },
    { 1076, 0, 0x181, 0x8, 1, 0 },
    { 1252, 0, 0x181, 0x8, 1, 3 },
    { 1254, 0, 0x1C1, 0x8, 0, 3 },
    { 1250, 0, 0x181, 0x8, 1, 3 },
    { 1251, 0, 0x1C1, 0x8, 0, 3 },
    { 1366, 0, 0x1C3, 0x8, 0, 3 },
    { 1334, 0, 0x1C2, 0x8, 1, 3 },
    { 1369, 1051, 0x184, 0x8000, 3, 3 },
    { 1356, 0, 0x103, 0x8, 4, 3 },
    { 1225, 0, 0x103, 0x8, 4, 3 },
    { 1340, 0, 0x1C2, 0x8, 0, 3 },
    { 1219, 0, 0x183, 0x8, 1, 3 },
    { 1371, 0, 0x183, 0x8, 1, 3 },
    { 1345, 0, 0x1C4, 0x8, 3, 3 },
    { 1348, 0, 0x1C2, 0x8, 0, 3 },
    { 1349, 0, 0x183, 0x8, 4, 3 },
    { 1350, 0, 0x102, 0x8, 3, 3 },
    { 1382, 0, 0x1C1, 0x100000, 1, 0 },
    { 1383, 0, 0x181, 0x100000, 1, 0 },
    { 1294, 0, 0x183, 0x8, 4, 3 },
    { 1384, 1152, 0x1C4, 0x4000, 3, 3 },
    { 1175, 0, 0x1C1, 0x8, 0, 3 },
    { 1185, 0, 0x1C2, 0x8, 0, 3 },
    { 1194, 0, 0x101, 0x8, 0, 3 },
    { 1205, 0, 0x102, 0x8, 0, 3 },
    { 1199, 0, 0x1C1, 0x8, 0, 3 },
    { 1202, 0, 0x182, 0x8, 0, 3 },
    { 1319, 0, 0x1C2, 0x80000, 3, 0 },
    { 1376, 0, 0x183, 0x8, 4, 3 },
    { 1291, 0, 0x1C2, 0x8, 0, 3 },
    { 1374, 0, 0x183, 0x8, 1, 3 },
    { 1288, 0, 0x1C3, 0x8, 1, 3 },
    { 1362, 0, 0x1C4, 0x8, 3, 3 },
    { 1361, 0, 0x103, 0x8, 4, 3 },
};

/**
 * Empty patrol path array of the story setup of the Sci-Fi level.
 *
 * @behavior Holds no entries. `setup_scifi_1up` points to it.
 */
PatrolPath scifi_patrolroutes_1up[0] __attribute__((section(".data"))) = {};

/**
 * The AI event handlers of the story setup of the Sci-Fi level.
 *
 * @behavior The enemy code calls one of them per tick in rotation. Listed by `setup_scifi_1up`.
 */
void (*scifi_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1, enemyAIScifiHandler1,
};

/**
 * The character spawn points of the story setup of the Sci-Fi level.
 *
 * @behavior 15 spawners, each with its create flags, character, gun combo, pads, limits and delay.
 *     `enemyRestart` clears their run-time counters.
 */
SpawnPoint scifi_spawninfos_1up[15] = {
    { 0x180, 3, 4, 0x40008, 1076, 1055, 0x1, 0x3, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 0x40008, 1255, 1111, 0x1, 0x4, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 2, 3, 0x40008, 1255, 1140, 0x1, 0x4, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 2, 3, 0x80000, 1163, 1306, 0x1, 0x1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 2, 3, 0x80000, 1163, 1307, 0x1, 0x1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 3, 0x8, 0, 1373, 0x1, 0x1, 0.4f, 4, 0, 0, 0.0f },
    { 0x1C0, 1, 3, 0x8, 0, 1017, 0x1, 0x1, 0.4f, 4, 0, 0, 0.0f },
    { 0x1C0, 1, 3, 0x8, 0, 1045, 0x1, 0x1, 0.4f, 4, 0, 0, 0.0f },
    { 0x180, 4, 3, 0x40008, 0, 1280, 0x1, 0x6, 1.0f, 4, 0, 0, 0.0f },
    { 0x180, 2, 1, 0x40008, 0, 1215, 0x1, 0x6, 2.0f, 4, 0, 0, 0.0f },
    { 0x180, 3, 4, 0x40008, 0, 1075, 0x1, 0x6, 3.0f, 4, 0, 0, 0.0f },
    { 0x1C0, 3, 1, 0x40008, 0, 1287, 0x1, 0x4, 1.5f, 4, 0, 0, 0.0f },
    { 0x40, 0, 0, 0x40008, 0, -268430326, 0x2, 0x32, 1.5f, 4, 0, 0, 0.0f },
    { 0x80, 0, 0, 0x40008, 0, -268429046, 0x1, 0x32, 0.5f, 4, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 0, -268429046, 0x1, 0x32, 0.5f, 4, 0, 0, 0.0f },
};

/**
 * The remote controlled props of the story setup of the Sci-Fi level.
 *
 * @behavior 3 entries of prop 420, passed to `remotePropNew` with their position, pivot and aiming limits.
 */
LvPreE scifi_remotes_1up[3] = {
    { 0x180, 420, 2, 7, { 49.92f, 3.2f, 9.84f }, 180.0f, { 17.07f, 0.0f, 9.58f }, 20.0f, 30.0f, 150.0f, 90.0f,
      1.0f },
    { 0x180, 420, 2, 7, { 47.8f, 7.4f, -18.13f }, 180.0f, { 24.4f, 4.67f, -25.92f }, 20.0f, 0.0f, 100.0f, 80.0f,
      1.0f },
    { 0x100, 420, 2, 7, { 14.42f, 5.5f, -54.87f }, 0.0f, { 42.13f, -0.33f, -54.64f }, 20.0f, 0.0f, 180.0f, 90.0f,
      1.0f },
};

/**
 * Empty simple object array of the story setup of the Sci-Fi level.
 *
 * @behavior Holds no entries. `setup_scifi_1up` points to it.
 */
LvPreA scifi_props_1up[0] __attribute__((section(".data"))) = {};

/**
 * The doors of the story setup of the Sci-Fi level.
 *
 * @behavior 4 doors, each placed in a background volume by `doorNewInVolume`.
 */
LvPreC scifi_doors_1up[4] = {
    { 0x1C0, 179, 1, 1 },
    { 0x1C0, 179, 2, 2 },
    { 0x1C0, 179, 3, 3 },
    { 0x1C0, 179, 4, 4 },
};

/**
 * The story level setup table of the Sci-Fi level.
 *
 * @behavior `lvGetSTORYSetup` hands out the table. Weapon set preset 6; it lists 14 pickups, 4 doors, 2 spawn
 *     points, 42 characters, 2 AI handlers, 15 character spawn points, 3 remote props, 4 objects in the second
 *     array and 2 special effects.
 */
LvPreSetup setup_scifi_1up = {
    .modeMask = 0x40,
    .gunpreset = 6,
    .a = scifi_props_1up,
    .props = scifi_pickups_1up,
    .numprops = 14,
    .c = scifi_doors_1up,
    .numc = 4,
    .extrefs = scifi_spawns_1up,
    .numextrefs = 2,
    .chars = scifi_NPCs_1up,
    .numchars = 42,
    .paths = scifi_patrolroutes_1up,
    .handlers = scifi_AIHandlers_1up,
    .numhandlers = 2,
    .points = scifi_spawninfos_1up,
    .numpoints = 15,
    .e = scifi_remotes_1up,
    .nume = 3,
    .f = scifi_standard_props,
    .numf = 4,
    .fx = scifi_fx,
    .numfx = 2,
};

/**
 * The pickups of the arcade setup of the Sci-Fi level.
 *
 * @behavior 45 records: 31 weapon set slots, 2 health items, 1 armour item, 4 team bases and 7 items of prop
 *     331.
 */
LvPreB scifi_pickups_arcade[45] = {
    { 0x3F, -1, 2, 0.0f, 0, 0, 1083, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1245, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1130, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1248, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1124, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1326, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1313, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1307, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1328, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1355, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1148, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1152, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1356, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1295, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1297, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1275, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1346, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1348, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1279, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1336, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1335, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1251, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1364, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1358, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1039, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1286, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -2, 2, 0.0f, 0, 0, 1362, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -2, 2, 0.0f, 0, 0, 1032, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -3, 2, 0.0f, 0, 0, 1018, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -3, 2, 0.0f, 0, 0, 1363, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -5, 2, 0.0f, 0, 0, 1349, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1287, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1334, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x5, -32, 8, 1.0f, 0, 0, 1260, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1246, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1205, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1292, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1282, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1385, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1386, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1390, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1391, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1392, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1389, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, 331, 1, 0.0f, 0, 5, 1368, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
};

/**
 * The spawn points of the arcade setup of the Sci-Fi level.
 *
 * @behavior 26 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref scifi_spawns_arcade[26] = {
    { 0x5, 1267, 0x3, 0 },
    { 0x5, 1359, 0x3, 0 },
    { 0x5, 1361, 0x3, 0 },
    { 0x5, 1366, 0x3, 0 },
    { 0x5, 1020, 0x3, 0 },
    { 0x5, 1035, 0x3, 0 },
    { 0x3F, 1285, 0x7, 0 },
    { 0x3F, 1082, 0x7, 0 },
    { 0x3F, 1078, 0x7, 0 },
    { 0x3F, 1131, 0x7, 0 },
    { 0x3F, 1123, 0x7, 0 },
    { 0x3F, 1323, 0xB, 0 },
    { 0x3F, 1329, 0xB, 0 },
    { 0x3F, 1312, 0xB, 0 },
    { 0x3F, 1354, 0xB, 0 },
    { 0x3F, 1353, 0xB, 0 },
    { 0x3F, 1149, 0x13, 0 },
    { 0x3F, 1294, 0x13, 0 },
    { 0x3F, 1153, 0x13, 0 },
    { 0x3F, 1296, 0x13, 0 },
    { 0x3F, 1150, 0x13, 0 },
    { 0x3F, 1274, 0x23, 0 },
    { 0x3F, 1277, 0x23, 0 },
    { 0x3F, 1344, 0x23, 0 },
    { 0x3F, 1347, 0x23, 0 },
    { 0x3F, 1340, 0x23, 0 },
};

/**
 * Empty simple object array of the arcade setup of the Sci-Fi level.
 *
 * @behavior Holds no entries. `setup_scifi_arcade` points to it.
 */
LvPreA scifi_props_arcade[0] __attribute__((section(".data"))) = {};

/**
 * The arcade level setup table of the Sci-Fi level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 6; it lists 45 pickups, 26 spawn points,
 *     4 objects in the second array and 2 special effects.
 */
LvPreSetup setup_scifi_arcade = {
    .modeMask = 0x17,
    .gunpreset = 6,
    .a = scifi_props_arcade,
    .props = scifi_pickups_arcade,
    .numprops = 45,
    .extrefs = scifi_spawns_arcade,
    .numextrefs = 26,
    .f = scifi_standard_props,
    .numf = 4,
    .fx = scifi_fx,
    .numfx = 2,
};
