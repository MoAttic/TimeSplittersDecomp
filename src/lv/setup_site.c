/* TimeSplitters (USA) v2.00, lv/setup_site.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIFutureLastStandHandler(void);

/**
 * The pickups of the arcade setup of the Site level.
 *
 * @behavior 40 records: 20 weapon set slots, 7 health items, 1 armour item, 8 items of prop 330 and 4 team
 *     bases.
 */
LvPreB site_pickups_dm[40] = {
    { 0x1F, -1, 2, 0.0f, 0, 0, 1227, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -2, 2, 0.0f, 0, 0, 1262, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1038, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1190, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -5, 2, 0.0f, 0, 0, 1250, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1099, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -2, 2, 0.0f, 0, 0, 1275, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -3, 2, 0.0f, 0, 0, 1254, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -4, 2, 0.0f, 0, 0, 1070, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -5, 2, 0.0f, 0, 0, 1233, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1F, -1, 2, 0.0f, 0, 0, 1042, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -2, 2, 0.0f, 0, 0, 1266, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -3, 2, 0.0f, 0, 0, 1260, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -4, 2, 0.0f, 0, 0, 1136, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x4, -30, 4, 0.25f, 0, 0, 1141, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x5, -30, 4, 0.25f, 0, 0, 1168, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x2F, -30, 4, 0.25f, 0, 0, 1261, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1034, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -30, 4, 0.25f, 0, 0, 1263, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1F, -32, 8, 0.5f, 0, 0, 1016, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1, 330, 1, 0.0f, 0, 5, 1141, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1255, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1145, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1168, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1233, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1179, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1003, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -30, 4, 0.25f, 0, 0, 1166, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1306, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1309, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1057, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1308, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -30, 4, 0.25f, 0, 0, 1001, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1260, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1006, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1002, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1261, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1262, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1004, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 330, 1, 0.0f, 0, 0, 1259, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
};

/**
 * The spawn points of the arcade setup of the Site level.
 *
 * @behavior 37 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref site_spawns_dm[37] = {
    { 0x1F, 1276, 0x3, 0 },
    { 0x1F, 1132, 0x7, 0 },
    { 0x1F, 1145, 0x3, 0 },
    { 0x1F, 1147, 0x3, 0 },
    { 0x1F, 1217, 0x3, 0 },
    { 0x1F, 1226, 0x3, 0 },
    { 0x1F, 1041, 0x3, 0 },
    { 0x1F, 1045, 0x3, 0 },
    { 0x1F, 1277, 0x3, 0 },
    { 0x1F, 1088, 0xB, 0 },
    { 0x1F, 1172, 0x3, 0 },
    { 0x1F, 1252, 0x3, 0 },
    { 0x1F, 1178, 0x3, 0 },
    { 0x1F, 1166, 0x3, 0 },
    { 0x1F, 1159, 0x3, 0 },
    { 0x1F, 1102, 0x3, 0 },
    { 0x1F, 1270, 0x3, 0 },
    { 0x1F, 1141, 0x7, 0 },
    { 0x1F, 1131, 0x7, 0 },
    { 0x1F, 1136, 0x7, 0 },
    { 0x1F, 1126, 0x5, 0 },
    { 0x1F, 1275, 0xB, 0 },
    { 0x1F, 1087, 0xB, 0 },
    { 0x1F, 1086, 0xB, 0 },
    { 0x1F, 1095, 0xB, 0 },
    { 0x1F, 1269, 0x13, 0 },
    { 0x1F, 1067, 0x13, 0 },
    { 0x1F, 1076, 0x13, 0 },
    { 0x1F, 1314, 0x13, 0 },
    { 0x1F, 1101, 0x11, 0 },
    { 0x1F, 1173, 0x23, 0 },
    { 0x1F, 1311, 0x23, 0 },
    { 0x1F, 1312, 0x23, 0 },
    { 0x1F, 1313, 0x23, 0 },
    { 0x1F, 1181, 0x21, 0 },
    { 0x20, 1324, 0x6, 0 },
    { 0x20, 1325, 0x6, 0 },
};

/**
 * The remote controlled props of the arcade setup of the Site level.
 *
 * @behavior 1 entry of prop 425, passed to `remotePropNew` with their position, pivot and aiming limits.
 */
LvPreE site_remotes_arcade[1] = {
    { 0x20, 425, 32, 27, { -63.49f, -0.53f, -5.74f }, 90.0f, { 12.96f, 0.0f, 48.85f }, 4.0f, 0.0f, 0.0f, 0.0f,
      1.0f },
};

/**
 * The 4 simple objects of the arcade setup of the Site level.
 *
 * @behavior Prop number 201. Listed by `setup_site_dm`.
 */
LvPreA site_props_arcade[4] = {
    { 0x20, 201, -61.8f, -0.53f, -0.3f, 0.0f, 0 },
    { 0x20, 201, -48.07f, -0.53f, -1.32f, 0.0f, 0 },
    { 0x20, 201, -50.87f, -0.59f, -8.0f, 0.0f, 0 },
    { 0x20, 201, -59.9f, -0.53f, -12.0f, 0.0f, 0 },
};

/**
 * The characters of the arcade setup of the Site level.
 *
 * @behavior 7 entries in spawn groups or patrol path 0, 1, 2, 3, 4, listed by `setup_site_dm`.
 */
LastStandSpawn site_NPCs_arcade[7] = {
    { 1307, 0, 0x5, 0x8, 4, 1 },
    { 1124, 0, 0x3, 0x8, 1, 2 },
    { 1058, 0, 0x2, 0x8, 2, 3 },
    { 1309, 0, 0x4, 0x8, 2, 4 },
    { 1244, 0, 0x7, 0x100000, 3, 0 },
    { 1323, 0, 0x7, 0x100000, 3, 0 },
    { 1168, 0, 0x7, 0x100000, 3, 0 },
};

/**
 * The AI event handlers of the arcade setup of the Site level.
 *
 * @behavior The enemy code calls one of them per tick in rotation. Listed by `setup_site_dm`.
 */
void (*site_AIHandlers_arcade[1])(void) __attribute__((section(".data"))) = { enemyAIFutureLastStandHandler };

/**
 * The arcade level setup table of the Site level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 3; it lists 4 simple objects, 40 pickups,
 *     37 spawn points, 7 characters, 1 AI handler and 1 remote prop.
 */
LvPreSetup setup_site_dm = {
    .modeMask = 0x17,
    .gunpreset = 3,
    .a = site_props_arcade,
    .numa = 4,
    .props = site_pickups_dm,
    .numprops = 40,
    .extrefs = site_spawns_dm,
    .numextrefs = 37,
    .chars = site_NPCs_arcade,
    .numchars = 7,
    .handlers = site_AIHandlers_arcade,
    .numhandlers = 1,
    .e = site_remotes_arcade,
    .nume = 1,
};
