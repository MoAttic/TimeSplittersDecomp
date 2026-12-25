/* TimeSplitters (USA) v2.00, lv/setup_chinese.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIChineseHandler1(void);

/**
 * Simple objects of the Chinese level setups.
 *
 * @behavior The `a` array of `setup_chinese_1up` and `setup_chinese_arcade`. `lvLevelSetup`
 *     creates each entry whose create flags match through `setupProp`.
 */
LvPreA chinese_props[10] = {
    { 0x1C0, 195, -6.352659f, 8.0f, 23.038172f, 158.0f, -1 },
    { 0x1C0, 195, 2.319395f, 8.0f, -4.129281f, 75.0f, -1 },
    { 0x1C0, 195, -8.923099f, 8.0f, -1.527644f, 259.0f, -1 },
    { 0x1C0, 195, 15.469074f, 8.0f, -1.727872f, 20.0f, -1 },
    { 0x1C0, 195, 7.069489f, 1.700195f, 44.28696f, 313.0f, -1 },
    { 0x1C0, 195, -0.330649f, 1.700195f, 43.655445f, 97.0f, -1 },
    { 0x1C0, 195, 4.505524f, 1.700195f, 45.543144f, 300.0f, -1 },
    { 0x1C0, 195, 3.230433f, 1.700195f, 45.422825f, 103.0f, -1 },
    { 0x1C0, 195, 6.233202f, 1.700195f, 38.970074f, 176.0f, -1 },
    { 0x1C0, 195, 12.069017f, 1.700195f, 41.396698f, 0.0f, -1 },
};

/**
 * Simple objects that the Chinese level setup tables place as their second object array.
 *
 * @behavior The `f` array of `setup_chinese_1up` and `setup_chinese_arcade`. `lvLevelSetup`
 *     creates each entry whose create flags match through `setupProp`.
 */
LvPreA chinese_standard_props[22] = {
    { 0x1FF, 250, 0.53625f, 10.005f, 24.32375f, 0.0f, -1 },
    { 0x1FF, 257, 3.9625f, 1.7f, 42.5f, 0.0f, -1 },
    { 0x1FF, 254, -15.0f, 14.1f, 31.0f, 0.0f, -1 },
    { 0x1FF, 254, -15.0f, 14.1f, 27.25f, 0.0f, -1 },
    { 0x1FF, 254, -15.0f, 14.1f, 23.5f, 0.0f, -1 },
    { 0x1FF, 254, 15.0f, 14.1f, 10.25f, 180.0f, -1 },
    { 0x1FF, 254, 15.0f, 14.1f, 6.5f, 180.0f, -1 },
    { 0x1FF, 254, 15.0f, 14.1f, 2.75f, 180.0f, -1 },
    { 0x1FF, 256, 10.25f, 15.0f, 11.075f, 0.0f, -1 },
    { 0x1FF, 256, 10.25f, 15.0f, 4.375f, 0.0f, -1 },
    { 0x1FF, 256, -10.25f, 15.0f, 23.625f, 0.0f, -1 },
    { 0x1FF, 256, -10.25f, 15.0f, 29.375f, 0.0f, -1 },
    { 0x1FF, 256, 0.0f, 15.0f, 6.875f, 0.0f, -1 },
    { 0x1FF, 256, 0.0f, 16.0f, 19.25f, 0.0f, -1 },
    { 0x1FF, 255, 8.576375f, 4.7528f, 42.833374f, 0.0f, 0 },
    { 0x1FF, 255, 8.60025f, 4.7396f, 42.489502f, 0.0f, 1 },
    { 0x1FF, 255, 8.67375f, 4.7006f, 42.6865f, 0.0f, 2 },
    { 0x1FF, 255, 8.724375f, 4.6738f, 42.844376f, 0.0f, 3 },
    { 0x1FF, 255, 8.821751f, 4.6214f, 42.608124f, 0.0f, 4 },
    { 0x1FF, 317, -17.125f, 7.0f, 21.125f, 0.0f, -1 },
    { 0x1FF, 319, -23.29625f, 6.168f, 17.32625f, 0.0f, -1 },
    { 0x1FF, 273, 20.5025f, 10.5f, 33.125f, 0.0f, -1 },
};

/**
 * Pickups of the Chinese level story setup.
 *
 * @behavior The `props` array of `setup_chinese_1up`. `lvLevelSetup` creates a pickup on the pad
 *     of each entry whose create flags match.
 */
LvPreB chinese_pickups_1up[10] = {
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1254, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1255, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -2, 2, 0.0f, 0, 0, 1257, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, 330, 1, 0.0f, 0, 2, 1338, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1286, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1033, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -32, 8, 1.0f, 0, 0, 1302, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1202, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1227, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, -30, 4, 0.5f, 0, 0, 1238, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * Spawn points and player starts of the Chinese level story setup.
 *
 * @behavior The `extrefs` array of `setup_chinese_1up`. `lvLevelSetPadNumbers` writes the pad
 *     numbers, then `lvGetRandomPad` and the player start choice read them.
 */
LvSetupExtref chinese_spawns_1up[2] = {
    { 0x1C0, 1254, 6, 0 },
    { 0x1C0, 1255, 6, 0 },
};

/**
 * Scripted characters of the Chinese level story setup.
 *
 * @behavior The `chars` array of `setup_chinese_1up`. The enemy code creates and respawns patrol
 *     characters from them; `lvGetRandomLastStandNPC` draws wave spawns by group.
 */
LastStandSpawn chinese_NPCs_1up[57] = {
    { 1042, 0, 0x102, 8, 1, 0 },
    { 1037, 0, 0x1C2, 8, 2, 3 },
    { 1036, 0, 0x182, 8, 1, 0 },
    { 1041, 0, 0x1C2, 0x50000, 2, 0 },
    { 1331, 1040, 0x1C2, 0x200000, 3, 0 },
    { 1242, 0, 0x1C2, 0x100000, 3, 0 },
    { 1033, 0, 0x182, 8, 1, 3 },
    { 1241, 0, 0x102, 8, 2, 3 },
    { 1259, 0, 0x101, 0x100000, 3, 0 },
    { 1110, 0, 0x181, 0x100000, 3, 0 },
    { 1111, 0, 0x1C1, 0x100000, 4, 0 },
    { 1260, 1038, 0x1C1, 0x80000, 2, 0 },
    { 1159, 0, 0x182, 8, 1, 3 },
    { 1262, 0, 0x1C2, 0x100000, 2, 3 },
    { 1263, 0, 0x103, 8, 0, 3 },
    { 1332, 1032, 0x1C2, 0x200000, 1, 0 },
    { 1336, 1032, 0x182, 0x200000, 1, 0 },
    { 1180, 0, 0x1C2, 8, 2, 3 },
    { 1172, 0, 0x102, 8, 1, 3 },
    { 1017, 0, 0x1C2, 8, 2, 3 },
    { 1181, 1018, 0x1C1, 0x80000, 2, 0 },
    { 1261, 1174, 0x1C1, 0x80000, 3, 0 },
    { 1151, 1015, 0x181, 0x80000, 3, 0 },
    { 1003, 0, 0x1C2, 8, 1, 3 },
    { 1183, 0, 0x1C2, 8, 2, 3 },
    { 1184, 1010, 0x181, 0x80000, 1, 4 },
    { 1185, 0, 0x1C1, 0x80000, 2, 4 },
    { 1186, 0, 0x101, 0x80000, 3, 4 },
    { 1324, 0, 0x184, 0x100000, 3, 0 },
    { 1325, 0, 0x1C4, 0x100000, 3, 0 },
    { 1326, 0, 0x104, 0x100000, 3, 0 },
    { 1199, 0, 0x1C2, 8, 2, 3 },
    { 1200, 0, 0x102, 8, 2, 3 },
    { 1213, 0, 0x183, 8, 2, 3 },
    { 1214, 0, 0x1C3, 8, 2, 3 },
    { 1215, 0, 0x183, 8, 2, 3 },
    { 1212, 0, 0x1C1, 0x80000, 2, 7 },
    { 1210, 0, 0x183, 0x80000, 2, 7 },
    { 1208, 0, 0x183, 8, 3, 3 },
    { 1209, 0, 0x1C3, 8, 1, 3 },
    { 1239, 0, 0x183, 8, 3, 3 },
    { 1240, 0, 0x101, 8, 1, 3 },
    { 1207, 0, 0x1C3, 0x80000, 2, 7 },
    { 1312, 0, 0x182, 8, 3, 3 },
    { 1299, 0, 0x1C2, 8, 3, 3 },
    { 1300, 0, 0x102, 8, 3, 3 },
    { 1290, 1069, 0x1C1, 0x80000, 2, 7 },
    { 1304, 1069, 0x181, 0x80000, 2, 3 },
    { 1291, 0, 0x1C2, 8, 2, 3 },
    { 1293, 0, 0x102, 8, 2, 3 },
    { 1278, 0, 0x1C3, 8, 3, 1 },
    { 1288, 0, 0x182, 8, 4, 1 },
    { 1330, 0, 0x101, 8, 3, 3 },
    { 1303, 0, 0x1C4, 8, 4, 3 },
    { 1179, 0, 0x1C2, 8, 3, 0 },
    { 1231, 0, 0x184, 8, 3, 3 },
    { 1232, 0, 0x104, 8, 3, 3 },
};

/**
 * Pad references of patrol path 0 of `chinese_patrolroutes_1up`, ended by -1.
 *
 * @behavior The enemy code walks a character along these pads and starts again from the first one
 *     at the -1 entry.
 */
static int chinese_patrol00_1up[3] = {
    1258, 1041, -1,
};

/**
 * Patrol paths of the Chinese level story setup.
 *
 * @behavior The `paths` array of `setup_chinese_1up`. Each entry names the pad list of a path and
 *     holds its size.
 * @note The second word of each path is the size of the pad list in bytes, not its number of pads;
 *     no code reads it.
 */
PatrolPath chinese_patrolroutes_1up[1] __attribute__((section(".data"))) = {
    { chinese_patrol00_1up, sizeof chinese_patrol00_1up },
};

/**
 * AI event handlers of the Chinese level story setup.
 *
 * @behavior The `handlers` array of `setup_chinese_1up`. The enemy code calls one of them per tick
 *     in rotation.
 */
void (*chinese_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1,
    enemyAIChineseHandler1,
};

/**
 * Character spawn points of the Chinese level story setup.
 *
 * @behavior The `points` array of `setup_chinese_1up`. The enemy code creates characters from each
 *     entry and keeps its run counters in it.
 */
SpawnPoint chinese_spawninfos_1up[8] = {
    { 0x1C0, 3, 3, 0x40008, 1133, 1219, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 1, 3, 0x40008, 1133, 1327, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 1, 3, 0x40008, 1133, 1233, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 3, 0x40008, 1094, 1202, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 3, 3, 0x40008, 1090, 1202, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 0, 0, 0x40008, 0, -268431611, 2, 0x32, 1.0f, 4, 0, 0, 0.0f },
    { 0x180, 0, 0, 0x40008, 0, -268431606, 1, 0x32, 1.0f, 4, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 0, -268430326, 1, 0x32, 0.5f, 4, 0, 0, 0.0f },
};

/**
 * Remote controlled props of the Chinese level story setup.
 *
 * @behavior The `e` array of `setup_chinese_1up`. `lvLevelSetup` passes each entry whose create
 *     flags match to `remotePropNew`.
 */
LvPreE chinese_remotes_1up[1] = {
    { 0x100, 420, 2, 1, { -6.81f, 4.32f, 19.24f }, 220.0f, { -7.44f, 1.7f, 26.27f }, 10.0f, 20.0f,
        170.0f, 140.0f, 0.5f },
};

/**
 * Doors of the Chinese level story setup.
 *
 * @behavior The `c` array of `setup_chinese_1up`. `lvLevelSetup` calls `doorNewInVolume` for each
 *     entry whose create flags match.
 */
LvPreC chinese_doors_1up[2] = {
    { 0x1C0, 173, 1, 1 },
    { 0x1C0, 173, 2, 2 },
};

/**
 * The story level setup table of the Chinese level.
 *
 * @behavior `lvGetSTORYSetup` hands it out for level 21 in game mode 7. `lvLevelSetupPreload`
 *     queues the models that its arrays name and `lvLevelSetup` creates the level from them.
 */
LvPreSetup setup_chinese_1up = {
    .modeMask = 0x40,
    .gunpreset = 3,
    .a = chinese_props,
    .numa = 10,
    .props = chinese_pickups_1up,
    .numprops = 10,
    .c = chinese_doors_1up,
    .numc = 2,
    .extrefs = chinese_spawns_1up,
    .numextrefs = 2,
    .chars = chinese_NPCs_1up,
    .numchars = 57,
    .paths = chinese_patrolroutes_1up,
    .numpaths = 1,
    .handlers = chinese_AIHandlers_1up,
    .numhandlers = 2,
    .points = chinese_spawninfos_1up,
    .numpoints = 8,
    .e = chinese_remotes_1up,
    .nume = 1,
    .f = chinese_standard_props,
    .numf = 22,
};

/**
 * Pickups of the Chinese level arcade setup.
 *
 * @behavior The `props` array of `setup_chinese_arcade`. `lvLevelSetup` creates a pickup on the
 *     pad of each entry whose create flags match.
 */
LvPreB chinese_pickups_arcade[48] = {
    { 5, -2, 2, 0.0f, 0, 0, 1157, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1292, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1171, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1303, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1203, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1295, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1179, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1306, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1288, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1232, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1222, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1228, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1219, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1314, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1234, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1197, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1033, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1189, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1039, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1158, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1037, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1244, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1028, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1180, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1312, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1181, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1188, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1004, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1185, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1316, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1227, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1184, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1290, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x2F, -32, 8, 0.6f, 0, 0, 1196, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -32, 8, 0.6f, 0, 0, 1221, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -32, 8, 0.6f, 0, 0, 1286, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1287, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1302, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1245, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1006, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1088, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1197, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1196, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1198, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1195, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1191, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 1, 330, 1, 0.0f, 0, 5, 1216, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
};

/**
 * Spawn points and player starts of the Chinese level arcade setup.
 *
 * @behavior The `extrefs` array of `setup_chinese_arcade`. `lvLevelSetPadNumbers` writes the pad
 *     numbers, then `lvGetRandomPad` and the player start choice read them.
 */
LvSetupExtref chinese_spawns_arcade[28] = {
    { 0x3F, 1073, 3, 0 },
    { 0x3F, 1208, 3, 0 },
    { 0x3F, 1213, 3, 0 },
    { 0x3F, 1182, 3, 0 },
    { 0x3F, 1111, 3, 0 },
    { 0x3F, 1103, 3, 0 },
    { 0x3F, 1262, 3, 0 },
    { 0x3F, 1195, 3, 0 },
    { 0x3F, 1301, 7, 0 },
    { 0x17, 1305, 7, 0 },
    { 0x17, 1300, 7, 0 },
    { 0x3F, 1291, 7, 0 },
    { 0x17, 1293, 7, 0 },
    { 0x17, 1231, 0xB, 0 },
    { 0x3F, 1236, 0xB, 0 },
    { 0x17, 1225, 0xB, 0 },
    { 0x3F, 1226, 0xB, 0 },
    { 0x17, 1223, 0xB, 0 },
    { 0x17, 1242, 0x13, 0 },
    { 0x3F, 1241, 0x13, 0 },
    { 0x17, 1313, 0x13, 0 },
    { 0x17, 1159, 0x13, 0 },
    { 0x17, 1036, 0x13, 0 },
    { 0x3F, 1003, 0x23, 0 },
    { 0x17, 1005, 0x23, 0 },
    { 0x17, 1008, 0x23, 0 },
    { 0x17, 1007, 0x23, 0 },
    { 0x17, 1142, 0x23, 0 },
};

/**
 * The arcade level setup table of the Chinese level.
 *
 * @behavior `lvGetARCADESetup` hands it out for level 21. `lvLevelSetupPreload` queues the models
 *     that its arrays name and `lvLevelSetup` creates the level from them.
 */
LvPreSetup setup_chinese_arcade = {
    .modeMask = 0x17,
    .gunpreset = 3,
    .a = chinese_props,
    .numa = 10,
    .props = chinese_pickups_arcade,
    .numprops = 48,
    .extrefs = chinese_spawns_arcade,
    .numextrefs = 28,
    .f = chinese_standard_props,
    .numf = 22,
};
