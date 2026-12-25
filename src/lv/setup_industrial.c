/* TimeSplitters (USA) v2.00, lv/setup_industrial.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAIFutureLastStandHandler(void);

/**
 * Simple objects of the industrial level setup.
 *
 * @behavior The `a` array of `setup_industrial_1up`. `lvLevelSetup` creates each entry whose
 *     create flags match through `setupProp`.
 */
LvPreA industrial_props[20] = {
    { 0x1C0, 202, 19.389898f, -0.99f, -52.101418f, 340.0f, -1 },
    { 0x1C0, 291, 17.047375f, -0.987376f, -31.623816f, -137.15794f, -1 },
    { 0x1C0, 291, 18.31476f, -0.973913f, -32.40757f, 0.0f, -1 },
    { 0x1C0, 291, 18.95771f, -0.999758f, -33.81366f, 89.99999f, -1 },
    { 0x1C0, 202, -1.391771f, -0.99f, -34.758595f, 0.0f, -1 },
    { 0x1C0, 291, -1.443839f, -1.0f, -33.382504f, 0.0f, -1 },
    { 0x1C0, 291, 18.071918f, -1.0f, 6.067892f, 0.0f, -1 },
    { 0x1C0, 291, 16.598188f, -0.917755f, 6.621243f, -89.99999f, -1 },
    { 0x1C0, 291, 12.865644f, -1.0f, 5.961893f, 0.0f, -1 },
    { 0x1C0, 291, 11.573889f, -1.0f, 5.279313f, 0.0f, -1 },
    { 0x1C0, 291, 28.238031f, 2.881836f, -15.529188f, 0.0f, -1 },
    { 0x1C0, 291, 27.153122f, 2.881836f, -9.39243f, 0.0f, -1 },
    { 0x1C0, 291, 7.748093f, 5.700195f, -37.329895f, 337.0f, -1 },
    { 0x1C0, 291, 7.906622f, 5.700195f, -40.13432f, 30.0f, -1 },
    { 0x1C0, 291, 6.291399f, 5.700195f, -47.07656f, 15.0f, -1 },
    { 0x1C0, 291, 6.673178f, 5.700195f, -48.547134f, 336.0f, -1 },
    { 0x180, 291, -9.33f, 6.4f, -13.05f, 336.0f, -1 },
    { 0x180, 291, -9.43f, 7.5f, -13.05f, 5.0f, -1 },
    { 0x100, 291, 11.36f, 5.7f, -36.31f, 43.0f, -1 },
    { 0x100, 291, 11.68f, 5.7f, -37.89f, 345.0f, -1 },
};

/**
 * Simple objects that the industrial level setup tables place as their second object array.
 *
 * @behavior The `f` array of `setup_industrial_1up` and `setup_industrial_arcade`. `lvLevelSetup`
 *     creates each entry whose create flags match through `setupProp`.
 */
LvPreA industrial_standard_props[2] = {
    { 0x1FF, 251, 27.742f, 10.363f, -12.1f, 0.0f, -1 },
    { 0x1FF, 252, 27.764f, 2.89f, -12.174f, 0.0f, -1 },
};

/**
 * Pickups of the industrial level story setup.
 *
 * @behavior The `props` array of `setup_industrial_1up`. `lvLevelSetup` creates a pickup on the
 *     pad of each entry whose create flags match.
 */
LvPreB industrial_pickups_1up[10] = {
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1389, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -1, 2, 0.0f, 0, 0, 1390, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1389, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1390, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -2, 2, 0.0f, 0, 0, 1327, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -5, 2, 0.0f, 0, 0, 1071, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xC0, -30, 4, 0.5f, 0, 0, 1231, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -32, 8, 0.5f, 0, 0, 1072, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, 333, 1, 0.0f, 0, 2, 1369, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1391, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * Spawn points and player starts of the industrial level story setup.
 *
 * @behavior The `extrefs` array of `setup_industrial_1up`. `lvLevelSetPadNumbers` writes the pad
 *     numbers, then `lvGetRandomPad` and the player start choice read them.
 */
LvSetupExtref industrial_spawns_1up[2] = {
    { 0x1C0, 1389, 6, 0 },
    { 0x1C0, 1390, 6, 0 },
};

/**
 * Scripted characters of the industrial level story setup.
 *
 * @behavior The `chars` array of `setup_industrial_1up`. The enemy code creates and respawns
 *     patrol characters from them; `lvGetRandomLastStandNPC` draws wave spawns by group.
 */
LastStandSpawn industrial_NPCs_1up[37] = {
    { 1395, 1379, 0x184, 0x80000, 2, 0 },
    { 1293, 1100, 0x1C1, 0x80000, 2, 0 },
    { 1124, 1100, 0x1C2, 0x80000, 2, 0 },
    { 1324, 0, 0x1C4, 0x100000, 1, 0 },
    { 1178, 0, 0x105, 0x100000, 4, 0 },
    { 1341, 0, 0x185, 0x100000, 2, 0 },
    { 1340, 0, 0x1C4, 0x100000, 1, 0 },
    { 1344, 0, 0x105, 0x100000, 4, 0 },
    { 1355, 0, 0x1C4, 0x100000, 2, 0 },
    { 1349, 0, 0x104, 0x100000, 2, 0 },
    { 1350, 0, 0x184, 0x100000, 2, 0 },
    { 1375, 0, 0x102, 8, 2, 3 },
    { 1376, 0, 0x1C2, 8, 2, 3 },
    { 1232, 0, 0x1C2, 8, 2, 3 },
    { 1363, 0, 0x1C5, 0x100000, 3, 0 },
    { 1364, 0, 0x105, 0x100000, 3, 0 },
    { 1185, 0, 0x1C5, 0x100000, 4, 0 },
    { 1356, 0, 0x1C1, 0x100000, 2, 3 },
    { 1357, 0, 0x102, 0x80000, 2, 3 },
    { 1358, 0, 0x1C3, 0x100000, 2, 3 },
    { 1099, 0, 0x1C5, 8, 2, 3 },
    { 1362, 1088, 0x104, 0x4000, 2, 0 },
    { 1373, 1088, 0x1C4, 0x8000, 2, 0 },
    { 1326, 0, 0x1C3, 8, 2, 3 },
    { 1370, 0, 0x103, 0x100000, 2, 3 },
    { 1374, 0, 0x1C1, 8, 1, 3 },
    { 1371, 1091, 0x1C4, 0x440000, 2, 0 },
    { 1372, 1091, 0x1C4, 0x240000, 2, 0 },
    { 1359, 0, 0x1C2, 0x100000, 2, 0 },
    { 1365, 1283, 0x1C4, 0x200000, 2, 0 },
    { 1321, 0, 0x1C3, 8, 2, 3 },
    { 1330, 0, 0x1C5, 8, 2, 3 },
    { 1347, 1263, 0x1C4, 0x440000, 2, 0 },
    { 1346, 1263, 0x1C4, 0x240000, 2, 0 },
    { 1065, 0, 0x1C5, 0x50000, 2, 0 },
    { 1206, 0, 0x1C5, 0x50000, 1, 1 },
    { 1218, 0, 0x1C5, 0x50000, 1, 2 },
};

/**
 * Pad references of patrol path 0 of `industrial_patrolroutes_1up`, ended by -1.
 *
 * @behavior The enemy code walks a character along these pads and starts again from the first one
 *     at the -1 entry.
 */
static int industrial_patrol00_1up[3] = {
    1065, 1057, -1,
};

/**
 * Pad references of patrol path 1 of `industrial_patrolroutes_1up`, ended by -1.
 *
 * @behavior The enemy code walks a character along these pads and starts again from the first one
 *     at the -1 entry.
 */
static int industrial_patrol01_1up[3] = {
    1206, 1210, -1,
};

/**
 * Pad references of patrol path 2 of `industrial_patrolroutes_1up`, ended by -1.
 *
 * @behavior The enemy code walks a character along these pads and starts again from the first one
 *     at the -1 entry.
 */
static int industrial_patrol02_1up[3] = {
    1218, 1212, -1,
};

/**
 * Patrol paths of the industrial level story setup.
 *
 * @behavior The `paths` array of `setup_industrial_1up`. Each entry names the pad list of a path
 *     and holds its size.
 * @note The second word of each path is the size of the pad list in bytes, not its number of pads;
 *     no code reads it.
 */
PatrolPath industrial_patrolroutes_1up[3] = {
    { industrial_patrol00_1up, sizeof industrial_patrol00_1up },
    { industrial_patrol01_1up, sizeof industrial_patrol01_1up },
    { industrial_patrol02_1up, sizeof industrial_patrol02_1up },
};

/**
 * AI event handlers of the industrial level story setup.
 *
 * @behavior The `handlers` array of `setup_industrial_1up`. The enemy code calls one of them per
 *     tick in rotation.
 */
void (*industrial_AIHandlers_1up[1])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1,
};

/**
 * Character spawn points of the industrial level story setup.
 *
 * @behavior The `points` array of `setup_industrial_1up`. The enemy code creates characters from
 *     each entry and keeps its run counters in it.
 */
SpawnPoint industrial_spawninfos_1up[14] = {
    { 0x1C0, 4, 0, 0x40008, 1156, 1345, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x100000, 0, 1352, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x100000, 0, 1354, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 6, 3, 0x4000, 1182, 1360, 1, 0x4A60001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 3, 0x4000, 1182, 1367, 1, 0x4A60001, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 4, 1, 0x200000, 1182, 1368, 1, 0x4A60001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 1, 0x400000, 1190, 1334, 1, 0x4F40001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 1, 3, 0x8000, 1268, 1361, 1, 0x4EF0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 9, 3, 0x80000, 1282, 1366, 1, 0x5010001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 9, 3, 0x80000, 1282, 1307, 1, 0x5010001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 0, 1310, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 0, 1217, 1, 1, 0.5f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1217, 1384, 2, 2, 1.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 0, -1, 0x40008, 1068, 1392, 1, 1, 1.0f, 6, 0, 0, 0.0f },
};

/**
 * Remote controlled props of the industrial level story setup.
 *
 * @behavior The `e` array of `setup_industrial_1up`. `lvLevelSetup` passes each entry whose create
 *     flags match to `remotePropNew`.
 */
LvPreE industrial_remotes_1up[3] = {
    { 0x80, 420, 2, 2, { -16.07f, 9.31f, -14.2f }, 0.0f, { -10.8f, 4.0f, -14.8f }, 10.0f, 10.0f,
        170.0f, 90.0f, 1.0f },
    { 0x100, 420, 2, 2, { -11.07f, 9.31f, -14.2f }, 180.0f, { -13.8f, 4.0f, -14.4f }, 10.0f,
        10.0f, 170.0f, 90.0f, 1.0f },
    { 0x1C0, 420, 2, 2, { -6.09f, 9.6f, -25.42f }, 270.0f, { -6.47f, 6.4f, -19.0f }, 10.0f, 10.0f,
        170.0f, 90.0f, 1.0f },
};

/**
 * The story level setup table of the industrial level.
 *
 * @behavior `lvGetSTORYSetup` hands it out for level 5 in game mode 7. `lvLevelSetupPreload`
 *     queues the models that its arrays name and `lvLevelSetup` creates the level from them.
 */
LvPreSetup setup_industrial_1up = {
    .modeMask = 0x40,
    .gunpreset = 4,
    .a = industrial_props,
    .numa = 20,
    .props = industrial_pickups_1up,
    .numprops = 10,
    .extrefs = industrial_spawns_1up,
    .numextrefs = 2,
    .chars = industrial_NPCs_1up,
    .numchars = 37,
    .paths = industrial_patrolroutes_1up,
    .numpaths = 3,
    .handlers = industrial_AIHandlers_1up,
    .numhandlers = 1,
    .points = industrial_spawninfos_1up,
    .numpoints = 14,
    .e = industrial_remotes_1up,
    .nume = 3,
    .f = industrial_standard_props,
    .numf = 2,
};

/**
 * Pickups of the industrial level arcade setup.
 *
 * @behavior The `props` array of `setup_industrial_arcade`. `lvLevelSetup` creates a pickup on the
 *     pad of each entry whose create flags match.
 */
LvPreB industrial_pickups_arcade[55] = {
    { 0x1F, -1, 2, 0.0f, 0, 0, 1307, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1311, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1322, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1286, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1210, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1326, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1099, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1293, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1294, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1324, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1130, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1003, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1010, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1317, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1002, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1319, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1291, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1086, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1063, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1066, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1057, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1329, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1055, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1295, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1065, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1189, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1325, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1331, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1037, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.6f, 0, 0, 1207, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.6f, 0, 0, 1318, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -6, 16, 0.0f, 0, 1, 1303, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1126, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -8, 16, 0.0f, 0, 3, 1068, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1070, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -6, 16, 0.0f, 0, 1, 1323, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -8, 16, 0.0f, 0, 3, 1015, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1333, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1316, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1377, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1378, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1193, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1194, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1191, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 333, 1, 0.0f, 0, 0, 1192, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 1, 333, 1, 0.0f, 0, 5, 1261, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1079, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1388, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1078, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -4, 2, 0.0f, 0, 0, 1009, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -5, 2, 0.0f, 0, 0, 1386, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -32, 8, 0.6f, 0, 0, 1087, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -6, 16, 0.0f, 0, 1, 1057, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x20, -4, 2, 0.0f, 0, 0, 1007, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -4, 2, 0.0f, 0, 0, 1290, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
};

/**
 * Spawn points and player starts of the industrial level arcade setup.
 *
 * @behavior The `extrefs` array of `setup_industrial_arcade`. `lvLevelSetPadNumbers` writes the
 *     pad numbers, then `lvGetRandomPad` and the player start choice read them.
 */
LvSetupExtref industrial_spawns_arcade[45] = {
    { 0x1F, 1087, 3, 0 },
    { 0x1F, 1185, 3, 0 },
    { 0x1F, 1265, 3, 0 },
    { 0x1F, 1315, 3, 0 },
    { 0x1F, 1320, 3, 0 },
    { 0x1F, 1139, 3, 0 },
    { 0x1F, 1145, 3, 0 },
    { 0x1F, 1226, 3, 0 },
    { 0x1F, 1032, 3, 0 },
    { 0x17, 1274, 7, 0 },
    { 0x17, 1305, 7, 0 },
    { 0x17, 1219, 7, 0 },
    { 0x17, 1321, 7, 0 },
    { 0x17, 1287, 7, 0 },
    { 0x17, 1127, 0xB, 0 },
    { 0x17, 1125, 0xB, 0 },
    { 0x17, 1114, 0xB, 0 },
    { 0x17, 1327, 0xB, 0 },
    { 0x17, 1171, 0xB, 0 },
    { 0x17, 1067, 0x13, 0 },
    { 0x17, 1069, 0x13, 0 },
    { 0x17, 1020, 0x13, 0 },
    { 0x17, 1013, 0x13, 0 },
    { 0x17, 1078, 0x13, 0 },
    { 0x17, 1072, 0x23, 0 },
    { 0x17, 1071, 0x23, 0 },
    { 0x17, 1058, 0x23, 0 },
    { 0x17, 1061, 0x23, 0 },
    { 0x17, 1064, 0x23, 0 },
    { 8, 1381, 7, 0 },
    { 8, 1382, 7, 0 },
    { 8, 1008, 7, 0 },
    { 8, 1383, 7, 0 },
    { 8, 1384, 7, 0 },
    { 8, 1010, 7, 0 },
    { 8, 1385, 7, 0 },
    { 8, 1016, 7, 0 },
    { 8, 1327, 9, 0 },
    { 8, 1145, 9, 0 },
    { 8, 1231, 9, 0 },
    { 8, 1319, 9, 0 },
    { 8, 1310, 9, 0 },
    { 8, 1314, 9, 0 },
    { 0x20, 1067, 6, 0 },
    { 0x20, 1397, 6, 0 },
};

/**
 * Scripted characters of the industrial level arcade setup.
 *
 * @behavior The `chars` array of `setup_industrial_arcade`. The enemy code creates and respawns
 *     patrol characters from them; `lvGetRandomLastStandNPC` draws wave spawns by group.
 */
LastStandSpawn industrial_NPCs_arcade[19] = {
    { 1207, 0, 6, 0x100000, 0, 0 },
    { 1206, 0, 5, 0x100000, 0, 0 },
    { 1205, 0, 6, 0x100000, 0, 0 },
    { 1204, 0, 5, 0x100000, 0, 0 },
    { 1203, 0, 6, 0x100000, 0, 0 },
    { 1202, 0, 5, 0x100000, 0, 0 },
    { 1201, 0, 6, 0x100000, 0, 0 },
    { 1208, 0, 5, 0x100000, 0, 0 },
    { 1209, 0, 6, 0x100000, 0, 0 },
    { 1210, 0, 5, 0x100000, 0, 0 },
    { 1408, 0, 6, 0x100000, 0, 0 },
    { 1406, 0, 5, 0x100000, 0, 0 },
    { 1405, 0, 6, 0x100000, 0, 0 },
    { 1404, 0, 5, 0x100000, 0, 0 },
    { 1403, 0, 6, 0x100000, 0, 0 },
    { 1402, 0, 5, 0x100000, 0, 0 },
    { 1401, 0, 6, 0x100000, 0, 0 },
    { 1014, 0, 5, 0x100000, 1, 0 },
    { 1398, 0, 6, 0x100000, 2, 0 },
};

/**
 * Simple objects of the industrial level arcade setup.
 *
 * @behavior The `a` array of `setup_industrial_arcade`. `lvLevelSetup` creates each entry whose
 *     create flags match through `setupProp`.
 */
LvPreA industrial_props_arcade[5] = {
    { 0x20, 202, 15.96f, -0.99f, -54.22f, 0.0f, 0 },
    { 0x20, 291, 19.3f, -1.0f, -38.50142f, 340.0f, -1 },
    { 0x20, 291, 18.1f, -1.0f, -37.799065f, 22.0f, -1 },
    { 0x20, 291, 16.7f, -1.0f, -38.589355f, 341.0f, -1 },
    { 0x20, 291, 16.7f, 0.1f, -38.589355f, 4.0f, -1 },
};

/**
 * AI event handlers of the industrial level arcade setup.
 *
 * @behavior The `handlers` array of `setup_industrial_arcade`. The enemy code calls one of them
 *     per tick in rotation.
 */
void (*industrial_AIHandlers_arcade[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1,
    enemyAIFutureLastStandHandler,
};

/**
 * Pad references of patrol path 0 of `industrial_patrolroutes_arcade`, ended by -1.
 *
 * @behavior The enemy code walks a character along these pads and starts again from the first one
 *     at the -1 entry.
 */
static int industrial_patrol_esc[11] = {
    1379, 1018, 1013, 1024, 1027, 1031, 1040, 1044, 1046, 1057,
    -1,
};

/**
 * Patrol paths of the industrial level arcade setup.
 *
 * @behavior The `paths` array of `setup_industrial_arcade`. Each entry names the pad list of a
 *     path and holds its size.
 * @note The second word of each path is the size of the pad list in bytes, not its number of pads;
 *     no code reads it.
 */
PatrolPath industrial_patrolroutes_arcade[1] __attribute__((section(".data"))) = {
    { industrial_patrol_esc, sizeof industrial_patrol_esc },
};

/**
 * The arcade level setup table of the industrial level.
 *
 * @behavior `lvGetARCADESetup` hands it out for level 5. `lvLevelSetupPreload` queues the models
 *     that its arrays name and `lvLevelSetup` creates the level from them.
 */
LvPreSetup setup_industrial_arcade = {
    .modeMask = 0x3F,
    .gunpreset = 4,
    .a = industrial_props_arcade,
    .numa = 5,
    .props = industrial_pickups_arcade,
    .numprops = 55,
    .extrefs = industrial_spawns_arcade,
    .numextrefs = 45,
    .chars = industrial_NPCs_arcade,
    .numchars = 19,
    .paths = industrial_patrolroutes_arcade,
    .numpaths = 1,
    .handlers = industrial_AIHandlers_arcade,
    .numhandlers = 2,
    .f = industrial_standard_props,
    .numf = 2,
};

/**
 * Pad references of the barrels that one challenge adds to the industrial level, ended by -1.
 *
 * @behavior `lvLevelSetup` places prop 202 on each of these pads in a challenge game whose
 *     `curgameparms[17]` is 15.
 */
int challenge6a_barrel_pads[73] = {
    1389, 1390, 1384, 1067, 1069, 1397, 1020, 1292, 1395, 1291,
    1080, 1086, 1087, 1029, 1033, 1032, 1040, 1074, 1073, 1066,
    1065, 1064, 1061, 1060, 1072, 1057, 1071, 1232, 1139, 1250,
    1319, 1256, 1346, 1252, 1192, 1320, 1286, 1321, 1322, 1308,
    1369, 1312, 1311, 1139, 1396, 1261, 1266, 1185, 1189, 1327,
    1099, 1326, 1109, 1138, 1137, 1135, 1146, 1145, 1357, 1210,
    1206, 1313, 1315, 1377, 1316, 1333, 1125, 1126, 1127, 1117,
    1118, 1293, -1,
};
