/* TimeSplitters (USA) v2.00, lv/setup_village.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIVillageHandler1(void);

/**
 * Simple objects that the village level setup tables place as their second object array.
 *
 * @behavior The `f` array of `setup_village_1up` and `setup_village_arcade`. `lvLevelSetup`
 *     creates each entry whose create flags match through `setupProp`.
 */
LvPreA village_standard_props[3] = {
    { 0x1FF, 248, -1.19f, 4.264f, 5.15f, 0.0f, -1 },
    { 0x1FF, 249, -0.45f, 2.434f, -7.834f, 0.0f, -1 },
    { 0x1FF, 316, 0.0f, 0.0f, -6.3f, 0.0f, -1 },
};

/**
 * Simple objects of the village level setups.
 *
 * @behavior The `a` array of `setup_village_1up` and `setup_village_arcade`. `lvLevelSetup`
 *     creates each entry whose create flags match through `setupProp`.
 */
LvPreA village_props[13] = {
    { 0x40, 200, -37.81f, -1.11f, 0.69f, 183.0f, -1 },
    { 0x40, 200, -37.81f, -1.11f, -1.54f, 183.0f, -1 },
    { 0x1C0, 200, 1.779679f, 0.0f, 6.482481f, 183.0f, -1 },
    { 0x1C0, 200, 11.211864f, -2.648334f, -30.281994f, -47.369553f, -1 },
    { 0x1C0, 200, 11.918247f, -2.620649f, -35.899166f, 343.22067f, -1 },
    { 0x1C0, 200, 44.256638f, 6.745826f, -78.24033f, 286.02066f, -1 },
    { 0x1C0, 200, 42.992252f, 6.841332f, -77.87682f, 141.58891f, -1 },
    { 0x1C0, 200, 42.00059f, 6.814995f, -77.38256f, 65.64887f, -1 },
    { 0x1C0, 200, -32.78122f, -2.847754f, -6.811572f, 197.0f, -1 },
    { 0x1C0, 200, -31.60351f, -2.847754f, -7.018004f, 198.0f, -1 },
    { 0x1C0, 200, -18.788801f, -1.085025f, 3.587644f, 201.99998f, -1 },
    { 0x1C0, 200, -16.103582f, -1.088184f, -12.548267f, 0.0f, -1 },
    { 0x1C0, 200, -15.471891f, -1.088731f, -11.564195f, 0.0f, -1 },
};

/**
 * Pickups of the village level story setup.
 *
 * @behavior The `props` array of `setup_village_1up`. `lvLevelSetup` creates a pickup on the pad
 *     of each entry whose create flags match.
 */
LvPreB village_pickups_1up[12] = {
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1250, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1250, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, -30, 4, 0.5f, 0, 0, 1291, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1244, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, -30, 4, 0.5f, 0, 0, 1145, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x180, -30, 4, 0.25f, 0, 0, 1145, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x180, -30, 4, 0.25f, 0, 0, 1298, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, 332, 1, 0.0f, 0, 2, 1298, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x180, 332, 1, 0.0f, 0, 2, 1325, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1295, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * Spawn points and player starts of the village level story setup.
 *
 * @behavior The `extrefs` array of `setup_village_1up`. `lvLevelSetPadNumbers` writes the pad
 *     numbers, then `lvGetRandomPad` and the player start choice read them.
 */
LvSetupExtref village_spawns_1up[2] = {
    { 0x1C0, 1250, 6, 0 },
    { 0x1C0, 1249, 6, 0 },
};

/**
 * Scripted characters of the village level story setup.
 *
 * @behavior The `chars` array of `setup_village_1up`. The enemy code creates and respawns patrol
 *     characters from them; `lvGetRandomLastStandNPC` draws wave spawns by group.
 */
LastStandSpawn village_NPCs_1up[46] = {
    { 1187, 0, 0x1C3, 0x1000000, 2, 0 },
    { 1189, 0, 0x1C5, 0x1000000, 2, 0 },
    { 1012, 0, 0x1C4, 8, 2, 3 },
    { 1008, 0, 0x1C1, 8, 2, 3 },
    { 1005, 0, 0x1C1, 8, 2, 3 },
    { 1328, 0, 0x1C4, 8, 2, 3 },
    { 1198, 0, 0x1C1, 8, 2, 3 },
    { 1294, 0, 0x1C2, 8, 2, 3 },
    { 1196, 0, 0x1C1, 0x1000000, 2, 0 },
    { 1200, 0, 0x105, 0x1000000, 2, 0 },
    { 1205, 0, 0x104, 0x1000000, 2, 0 },
    { 1260, 0, 0x1C2, 0x80000, 2, 3 },
    { 1025, 0, 0x181, 8, 2, 3 },
    { 1045, 0, 0x1C5, 8, 2, 3 },
    { 1046, 0, 0x186, 8, 2, 3 },
    { 1238, 0, 0x103, 8, 2, 3 },
    { 1146, 0, 0x186, 8, -1, 3 },
    { 1334, 0, 0x1C6, 8, -1, 3 },
    { 1243, 0, 0x185, 8, 2, 3 },
    { 1286, 0, 0x1C5, 8, 2, 3 },
    { 1235, 0, 0x1C3, 0x1000000, 2, 0 },
    { 1335, 1026, 0x1C3, 0x200000, 2, 0 },
    { 1224, 0, 0x183, 8, 2, 3 },
    { 1219, 0, 0x1C1, 8, 2, 3 },
    { 1207, 0, 0x1C5, 0x1000000, 2, 0 },
    { 1209, 0, 0x105, 0x1000000, 2, 0 },
    { 1058, 0, 0x1C2, 0x80000, 2, 3 },
    { 1067, 0, 0x182, 0x80000, 2, 3 },
    { 1213, 0, 0x1C3, 0x1000000, 2, 0 },
    { 1075, 0, 0x1C3, 8, 2, 3 },
    { 1088, 0, 0x1C1, 8, 2, 3 },
    { 1076, 0, 0x42, 0x80000, 2, 3 },
    { 1077, 0, 0x42, 0x80000, 2, 3 },
    { 1076, 0, 0x182, 8, 2, 3 },
    { 1077, 0, 0x182, 8, 2, 3 },
    { 1216, 0, 0x1C5, 0x100000, 2, 0 },
    { 1217, 0, 0x1C3, 0x100000, 2, 0 },
    { 1098, 0, 0x1C2, 8, 2, 3 },
    { 1318, 0, 0x184, 8, 2, 3 },
    { 1159, 0, 0x1C3, 8, 2, 3 },
    { 1322, 0, 0x103, 0x100000, 2, 3 },
    { 1317, 0, 0x1C4, 8, 2, 3 },
    { 1311, 0, 0x1C2, 8, 2, 3 },
    { 1321, 0, 0x1C3, 8, 2, 3 },
    { 1122, 0, 0x1C3, 8, 2, 3 },
    { 1337, 0, 0x103, 8, 2, 3 },
};

/**
 * Empty array of patrol paths of the village level.
 *
 * @behavior `setup_village_1up` names it as its `paths` array with a count of 0.
 */
PatrolPath village_patrolroutes_1up[0] __attribute__((section(".data"))) = {};

/**
 * AI event handlers of the village level story setup.
 *
 * @behavior The `handlers` array of `setup_village_1up`. The enemy code calls one of them per tick
 *     in rotation.
 */
void (*village_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1,
    enemyAIVillageHandler1,
};

/**
 * Character spawn points of the village level story setup.
 *
 * @behavior The `points` array of `setup_village_1up`. The enemy code creates characters from each
 *     entry and keeps its run counters in it.
 */
SpawnPoint village_spawninfos_1up[42] = {
    { 0x180, 9, -1, 8, 1244, 1242, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x180, 9, -1, 8, 1244, 1315, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1109, 1110, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 5, 2, 0x400000, 1111, 1331, 1, 0x4590001, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 9, -1, 8, 1116, 1117, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 5, 2, 0x200000, 1114, 1270, 1, 0x45B0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1114, 1332, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x100, 9, -1, 8, 1121, 1122, 1, 1, 3.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x80000, 1114, 1336, 0x40001, 0x45E0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 3, 2, 0x200000, 1122, 1326, 1, 0x4F30001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 8, -1, 0x40008, 0, 1123, 1, 1, 3.0f, 4, 0, 0, 0.0f },
    { 0x180, 8, -1, 8, 1127, 1329, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x100, 9, -1, 8, 1127, 1133, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 9, -1, 8, 1132, 1134, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x100, 8, -1, 8, 1128, 1135, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 9, -1, 8, 1134, 1330, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1141, 1314, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x100, 9, -1, 8, 1141, 1148, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1141, 1032, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 8, 1150, 1025, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 8, 1150, 1023, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 8, 1145, 1265, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 8, 1145, 1260, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 8, 1150, 1249, 1, 0x14, 0.1f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 8, 1150, 1250, 1, 0x14, 0.15f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 8, 1150, 1295, 1, 0x14, 0.2f, 6, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1032, 1203, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1034, 1037, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 9, -1, 8, 1031, 1263, 1, 1, 3.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 0, 1199, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 0, 1186, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 0, 1188, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 0, 1063, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 0, 1066, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1061, 1042, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1042, 1027, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1039, 1261, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1027, 1259, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1052, 1017, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1013, 1007, 1, 1, 0.5f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 0, 1002, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 8, 0, 1001, 1, 1, 0.5f, 4, 0, 0, 0.0f },
};

/**
 * Doors of the village level story setup.
 *
 * @behavior The `c` array of `setup_village_1up`. `lvLevelSetup` calls `doorNewInVolume` for each
 *     entry whose create flags match.
 */
LvPreC village_doors_1up[1] = {
    { 0x1C0, 193, 1, 1 },
};

/**
 * The story level setup table of the village level.
 *
 * @behavior `lvGetSTORYSetup` hands it out for level 2 in game mode 7. `lvLevelSetupPreload`
 *     queues the models that its arrays name and `lvLevelSetup` creates the level from them.
 */
LvPreSetup setup_village_1up = {
    .modeMask = 0x40,
    .gunpreset = 1,
    .a = village_props,
    .numa = 13,
    .props = village_pickups_1up,
    .numprops = 12,
    .c = village_doors_1up,
    .numc = 1,
    .extrefs = village_spawns_1up,
    .numextrefs = 2,
    .chars = village_NPCs_1up,
    .numchars = 46,
    .paths = village_patrolroutes_1up,
    .handlers = village_AIHandlers_1up,
    .numhandlers = 2,
    .points = village_spawninfos_1up,
    .numpoints = 42,
    .f = village_standard_props,
    .numf = 3,
};

/**
 * Pickups of the village level arcade setup.
 *
 * @behavior The `props` array of `setup_village_arcade`. `lvLevelSetup` creates a pickup on the
 *     pad of each entry whose create flags match.
 */
LvPreB village_pickups_arcade[52] = {
    { 0x3F, -1, 2, 0.0f, 0, 0, 1253, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -2, 2, 0.0f, 0, 0, 1252, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1005, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1009, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1188, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1273, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -2, 2, 0.0f, 0, 0, 1277, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1269, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1311, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1321, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1312, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -5, 2, 0.0f, 0, 0, 1313, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1320, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1126, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1138, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1129, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1044, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1058, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x2D, -5, 2, 0.0f, 0, 0, 1145, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x2F, -1, 2, 0.0f, 0, 0, 1078, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1079, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1284, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1065, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1225, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1291, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1285, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1314, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1228, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x2F, -32, 8, 0.6f, 0, 0, 1315, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -6, 16, 0.0f, 0, 1, 1295, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -7, 16, 0.0f, 0, 2, 1338, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1128, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -9, 16, 0.0f, 0, 4, 1297, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -6, 16, 0.0f, 0, 1, 1049, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -7, 16, 0.0f, 0, 2, 1106, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -9, 16, 0.0f, 0, 4, 1339, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -2, 2, 0.0f, 0, 0, 1344, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1030, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1048, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -2, 2, 0.0f, 0, 0, 1327, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1108, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1345, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -2, 2, 0.0f, 0, 0, 1346, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -32, 8, 0.6f, 0, 0, 1294, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 325, 1, 0.0f, 0, 0, 1298, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 325, 1, 0.0f, 0, 0, 1087, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 325, 1, 0.0f, 0, 0, 1299, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 325, 1, 0.0f, 0, 0, 1319, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 325, 1, 0.0f, 0, 0, 1085, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 325, 1, 0.0f, 0, 0, 1074, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 1, 325, 1, 0.0f, 0, 5, 1037, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
};

/**
 * Spawn points and player starts of the village level arcade setup.
 *
 * @behavior The `extrefs` array of `setup_village_arcade`. `lvLevelSetPadNumbers` writes the pad
 *     numbers, then `lvGetRandomPad` and the player start choice read them.
 */
LvSetupExtref village_spawns_arcade[47] = {
    { 0x3F, 1008, 3, 0 },
    { 0x3F, 1294, 3, 0 },
    { 0x3F, 1232, 3, 0 },
    { 0x3F, 1067, 3, 0 },
    { 0x3F, 1148, 3, 0 },
    { 0x3F, 1319, 3, 0 },
    { 0x3F, 1242, 3, 0 },
    { 0x3F, 1318, 3, 0 },
    { 0x3F, 1270, 3, 0 },
    { 0x3F, 1317, 3, 0 },
    { 0x3F, 1316, 3, 0 },
    { 0x3F, 1046, 3, 0 },
    { 0x2F, 1249, 7, 0 },
    { 0x2F, 1250, 7, 0 },
    { 0x2F, 1254, 7, 0 },
    { 0x2F, 1300, 7, 0 },
    { 0x2F, 1256, 7, 0 },
    { 0x2F, 1306, 0xB, 0 },
    { 0x2F, 1307, 0xB, 0 },
    { 0x2F, 1308, 0xB, 0 },
    { 0x2F, 1309, 0xB, 0 },
    { 0x2F, 1310, 0xB, 0 },
    { 0x3F, 1130, 0x13, 0 },
    { 0x3F, 1137, 0x13, 0 },
    { 0x3F, 1133, 0x13, 0 },
    { 0x3F, 1266, 0x13, 0 },
    { 0x3F, 1144, 0x13, 0 },
    { 0x2F, 1076, 0x23, 0 },
    { 0x2F, 1077, 0x23, 0 },
    { 0x2F, 1080, 0x23, 0 },
    { 0x2F, 1085, 0x23, 0 },
    { 0x2F, 1088, 0x23, 0 },
    { 0x10, 1242, 0x23, 0 },
    { 0x10, 1243, 0x23, 0 },
    { 0x10, 1286, 0x23, 0 },
    { 0x10, 1342, 0x23, 0 },
    { 0x10, 1343, 0x23, 0 },
    { 0x10, 1155, 0xB, 0 },
    { 0x10, 1317, 0xB, 0 },
    { 0x10, 1107, 0xB, 0 },
    { 0x10, 1104, 0xB, 0 },
    { 0x10, 1156, 0xB, 0 },
    { 0x10, 1199, 7, 0 },
    { 0x10, 1027, 7, 0 },
    { 0x10, 1052, 7, 0 },
    { 0x10, 1024, 7, 0 },
    { 0x10, 1023, 7, 0 },
};

/**
 * The arcade level setup table of the village level.
 *
 * @behavior `lvGetARCADESetup` hands it out for level 2. `lvLevelSetupPreload` queues the models
 *     that its arrays name and `lvLevelSetup` creates the level from them.
 */
LvPreSetup setup_village_arcade = {
    .modeMask = 0x17,
    .gunpreset = 1,
    .a = village_props,
    .numa = 13,
    .props = village_pickups_arcade,
    .numprops = 52,
    .extrefs = village_spawns_arcade,
    .numextrefs = 47,
    .f = village_standard_props,
    .numf = 3,
};
