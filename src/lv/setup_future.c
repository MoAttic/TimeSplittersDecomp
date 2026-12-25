/* TimeSplitters (USA) v2.00, lv/setup_future.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIFutureLastStandHandler(void);

/**
 * The pickups of the arcade setup of the Future level.
 *
 * @behavior 44 records: 23 weapon set slots, 8 health items, 2 armour items, 7 items of prop 324 and 4 team
 *     bases.
 */
LvPreB future_pickups_arcade[44] = {
    { 0x1F, -1, 2, 0.0f, 0, 0, 1209, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1206, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1268, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1277, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1100, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1259, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1273, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1276, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1211, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1256, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1240, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1081, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1245, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1234, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1220, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -2, 2, 0.0f, 0, 0, 1282, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1223, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1280, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1243, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -30, 4, 0.5f, 0, 0, 1235, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.5f, 0, 0, 1218, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1189, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xD, -30, 4, 0.25f, 0, 0, 1203, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1263, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1225, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1199, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.25f, 0, 0, 1237, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.25f, 0, 0, 1062, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1, 324, 1, 0.0f, 0, 5, 1264, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1166, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1319, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1287, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1284, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1061, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1334, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1333, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1246, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1332, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1331, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x20, -1, 2, 0.0f, 0, 0, 1203, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -2, 2, 0.0f, 0, 0, 1160, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -4, 2, 0.0f, 0, 0, 1271, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x20, -30, 4, 0.25f, 0, 0, 1268, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The spawn points of the arcade setup of the Future level.
 *
 * @behavior 47 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref future_spawns_arcade[47] = {
    { 0x1F, 1043, 0x2, 0 },
    { 0x1F, 1241, 0x2, 0 },
    { 0x1F, 1208, 0x1, 0 },
    { 0x1F, 1207, 0x1, 0 },
    { 0x1F, 1267, 0x1, 0 },
    { 0x1F, 1170, 0x1, 0 },
    { 0x1F, 1215, 0x1, 0 },
    { 0x1F, 1212, 0x1, 0 },
    { 0x1F, 1210, 0x1, 0 },
    { 0x1F, 1202, 0x1, 0 },
    { 0x1F, 1275, 0x1, 0 },
    { 0x1F, 1261, 0x1, 0 },
    { 0x1F, 1265, 0x1, 0 },
    { 0x1F, 1228, 0x1, 0 },
    { 0x1F, 1110, 0x1, 0 },
    { 0x1F, 1086, 0x2, 0 },
    { 0x1F, 1236, 0x2, 0 },
    { 0x1F, 1079, 0x2, 0 },
    { 0x1F, 1231, 0x2, 0 },
    { 0x1F, 1246, 0x2, 0 },
    { 0x1F, 1251, 0x2, 0 },
    { 0x1F, 1222, 0x2, 0 },
    { 0x1F, 1219, 0x2, 0 },
    { 0x1F, 1279, 0x2, 0 },
    { 0x1F, 1040, 0x2, 0 },
    { 0x17, 1272, 0x7, 0 },
    { 0x17, 1274, 0x7, 0 },
    { 0x17, 1203, 0x7, 0 },
    { 0x17, 1162, 0x7, 0 },
    { 0x17, 1269, 0x5, 0 },
    { 0x17, 1210, 0xB, 0 },
    { 0x17, 1328, 0xB, 0 },
    { 0x17, 1111, 0xB, 0 },
    { 0x17, 1325, 0xB, 0 },
    { 0x17, 1326, 0xB, 0 },
    { 0x17, 1304, 0x13, 0 },
    { 0x17, 1309, 0x13, 0 },
    { 0x17, 1278, 0x13, 0 },
    { 0x17, 1214, 0x13, 0 },
    { 0x17, 1275, 0x11, 0 },
    { 0x17, 1265, 0x23, 0 },
    { 0x17, 1142, 0x23, 0 },
    { 0x17, 1261, 0x23, 0 },
    { 0x17, 1324, 0x23, 0 },
    { 0x17, 1197, 0x21, 0 },
    { 0x20, 1341, 0x6, 0 },
    { 0x20, 1342, 0x6, 0 },
};

/**
 * The characters of the arcade setup of the Future level.
 *
 * @behavior 25 entries in spawn groups or patrol path 0, 1, 2, 3, listed by `setup_future_arcade`.
 */
LastStandSpawn future_NPCs_arcade[25] = {
    { 1361, 0, 0x6, 0x100000, 3, 0 },
    { 1362, 0, 0x6, 0x100000, 3, 0 },
    { 1363, 0, 0x6, 0x100000, 3, 0 },
    { 1364, 0, 0x6, 0x100000, 3, 0 },
    { 1270, 0, 0x3, 0x8, 0, 1 },
    { 1349, 0, 0x3, 0x8, 1, 1 },
    { 1351, 0, 0x3, 0x8, 0, 1 },
    { 1168, 0, 0x3, 0x8, 1, 1 },
    { 1169, 0, 0x3, 0x8, 0, 1 },
    { 1352, 0, 0x3, 0x8, 1, 1 },
    { 1350, 0, 0x3, 0x8, 0, 1 },
    { 1357, 0, 0x1, 0x8, 1, 2 },
    { 1353, 0, 0x1, 0x8, 0, 2 },
    { 1358, 0, 0x1, 0x8, 1, 2 },
    { 1354, 0, 0x1, 0x8, 0, 2 },
    { 1359, 0, 0x1, 0x8, 1, 2 },
    { 1355, 0, 0x1, 0x8, 0, 2 },
    { 1360, 0, 0x1, 0x8, 1, 2 },
    { 1031, 0, 0x7, 0x8, 0, 3 },
    { 1030, 0, 0x7, 0x8, 1, 3 },
    { 1347, 0, 0x7, 0x8, 0, 3 },
    { 1345, 0, 0x7, 0x8, 1, 3 },
    { 1346, 0, 0x7, 0x8, 0, 3 },
    { 1032, 0, 0x7, 0x8, 1, 3 },
    { 1029, 0, 0x7, 0x8, 0, 3 },
};

/**
 * The 3 simple objects of the arcade setup of the Future level.
 *
 * @behavior Prop number 202. Listed by `setup_future_arcade`.
 */
LvPreA future_props_arcade[3] = {
    { 0x20, 202, -5.58f, -0.21f, -9.46f, 0.0f, 0 },
    { 0x20, 202, -3.39f, -0.21f, -5.05f, 100.0f, 0 },
    { 0x20, 202, -6.01f, -0.12f, -0.5f, 200.0f, 0 },
};

/**
 * The remote controlled props of the arcade setup of the Future level.
 *
 * @behavior 1 entry of prop 425, passed to `remotePropNew` with their position, pivot and aiming limits.
 */
LvPreE future_remotes_arcade[1] = {
    { 0x20, 425, 32, 27, { -12.29f, 1.97f, -4.51f }, 90.0f, { 12.96f, 0.0f, 48.85f }, 4.0f, 0.0f, 0.0f, 0.0f,
      1.0f },
};

/**
 * The AI event handlers of the arcade setup of the Future level.
 *
 * @behavior The enemy code calls one of them per tick in rotation. Listed by `setup_future_arcade`.
 */
void (*future_AIHandlers_arcade[1])(void) __attribute__((section(".data"))) = { enemyAIFutureLastStandHandler };

/**
 * The arcade level setup table of the Future level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 7; it lists 3 simple objects, 44 pickups,
 *     47 spawn points, 25 characters, 1 AI handler and 1 remote prop.
 */
LvPreSetup setup_future_arcade = {
    .modeMask = 0x37,
    .gunpreset = 7,
    .a = future_props_arcade,
    .numa = 3,
    .props = future_pickups_arcade,
    .numprops = 44,
    .extrefs = future_spawns_arcade,
    .numextrefs = 47,
    .chars = future_NPCs_arcade,
    .numchars = 25,
    .handlers = future_AIHandlers_arcade,
    .numhandlers = 1,
    .e = future_remotes_arcade,
    .nume = 1,
};
