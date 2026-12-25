/* TimeSplitters (USA) v2.00, lv/setup_spaceship.c. */
#include "../../include/lvsetup_layout.h"

/**
 * The 7 simple objects that the setups of the Spaceship level share.
 *
 * @behavior Prop numbers 265, 266, 267, 268, 269, 274, 275. Listed by `setup_spaceship_arcade`.
 */
LvPreA spaceship_standard_props[7] = {
    { 0x1FF, 265, 55.4f, 19.167f, 32.211f, 0.0f, -1 },
    { 0x1FF, 266, 42.637f, 7.297f, 0.734f, 0.0f, -1 },
    { 0x1FF, 267, -20.0f, -10.0f, 100.0f, 0.0f, -1 },
    { 0x1FF, 268, -10.788f, 7.768f, 59.666f, 0.0f, -1 },
    { 0x1FF, 269, 69.48f, 14.88f, -25.18f, 0.0f, -1 },
    { 0x1FF, 274, 1.9177f, 1.822f, 34.49f, 0.0f, -1 },
    { 0x1FF, 275, 3.3f, 1.78f, 34.53f, 0.0f, -1 },
};

/**
 * The pickups of the arcade setup of the Spaceship level.
 *
 * @behavior 58 records: 26 weapon set slots, 16 health items, 4 armour items, 7 items of prop 334 and 5 team
 *     bases.
 */
LvPreB spaceship_pickups_arcade[58] = {
    { 0x5, -1, 2, 0.0f, 0, 0, 1016, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -3, 2, 0.0f, 0, 0, 1169, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x16, -2, 2, 0.0f, 0, 0, 1142, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -5, 2, 0.0f, 0, 0, 1091, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -4, 2, 0.0f, 0, 0, 1115, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -2, 2, 0.0f, 0, 0, 1119, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -1, 2, 0.0f, 0, 0, 1234, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x5, -5, 2, 0.0f, 0, 0, 1276, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -2, 2, 0.0f, 0, 0, 1366, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1136, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1096, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1125, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1113, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1222, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1033, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x5, -30, 4, 0.5f, 0, 0, 1012, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1375, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1374, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1333, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x5, -33, 8, 0.6f, 0, 0, 1178, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -33, 8, 0.6f, 0, 0, 1263, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1, 334, 1, 0.0f, 0, 5, 1142, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x8, -1, 2, 0.0f, 0, 0, 1142, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -1, 2, 0.0f, 0, 0, 1009, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -3, 2, 0.0f, 0, 0, 1166, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -4, 2, 0.0f, 0, 0, 1061, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -4, 2, 0.0f, 0, 0, 1335, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -1, 2, 0.0f, 0, 0, 1371, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -2, 2, 0.0f, 0, 0, 1372, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -2, 2, 0.0f, 0, 0, 1113, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -4, 2, 0.0f, 0, 0, 1276, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -5, 2, 0.0f, 0, 0, 1033, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -30, 4, 0.5f, 0, 0, 1130, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -30, 4, 0.5f, 0, 0, 1096, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -30, 4, 0.5f, 0, 0, 1234, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -30, 4, 0.5f, 0, 0, 1366, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -30, 4, 0.5f, 0, 0, 1277, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -30, 4, 0.5f, 0, 0, 1022, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -33, 8, 0.6f, 0, 0, 1084, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -33, 8, 0.6f, 0, 0, 1352, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -6, 16, 0.0f, 0, 1, 1178, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1017, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1091, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1027, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1087, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1169, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1276, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -5, 2, 0.0f, 0, 0, 1391, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1009, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1186, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1371, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1095, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1060, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1063, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1064, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1065, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1061, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 334, 1, 0.0f, 0, 0, 1062, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
};

/**
 * The spawn points of the arcade setup of the Spaceship level.
 *
 * @behavior 48 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref spaceship_spawns_arcade[48] = {
    { 0x5, 1166, 0x3, 0 },
    { 0x5, 1145, 0x3, 0 },
    { 0x5, 1098, 0x3, 0 },
    { 0x5, 1063, 0x3, 0 },
    { 0x5, 1049, 0x3, 0 },
    { 0x5, 1009, 0x3, 0 },
    { 0x5, 1251, 0x3, 0 },
    { 0x5, 1235, 0x3, 0 },
    { 0x5, 1236, 0x3, 0 },
    { 0x5, 1364, 0x3, 0 },
    { 0x5, 1365, 0x3, 0 },
    { 0x5, 1348, 0x3, 0 },
    { 0x5, 1187, 0x3, 0 },
    { 0x5, 1149, 0x3, 0 },
    { 0x5, 1087, 0x3, 0 },
    { 0x5, 1369, 0x3, 0 },
    { 0x8, 1256, 0x7, 0 },
    { 0x8, 1367, 0x7, 0 },
    { 0x8, 1368, 0x7, 0 },
    { 0x8, 1265, 0x7, 0 },
    { 0x8, 1364, 0x5, 0 },
    { 0x8, 1348, 0x5, 0 },
    { 0x8, 1187, 0x5, 0 },
    { 0x8, 1235, 0x5, 0 },
    { 0x8, 1149, 0xB, 0 },
    { 0x8, 1087, 0xB, 0 },
    { 0x8, 1369, 0xB, 0 },
    { 0x8, 1145, 0xB, 0 },
    { 0x17, 1012, 0x7, 0 },
    { 0x17, 1016, 0x7, 0 },
    { 0x17, 1388, 0x7, 0 },
    { 0x17, 1389, 0x7, 0 },
    { 0x17, 1028, 0x5, 0 },
    { 0x17, 1180, 0xB, 0 },
    { 0x17, 1179, 0xB, 0 },
    { 0x17, 1176, 0xB, 0 },
    { 0x17, 1168, 0xB, 0 },
    { 0x17, 1165, 0x9, 0 },
    { 0x17, 1246, 0x13, 0 },
    { 0x17, 1367, 0x13, 0 },
    { 0x17, 1368, 0x13, 0 },
    { 0x17, 1267, 0x13, 0 },
    { 0x17, 1277, 0x13, 0 },
    { 0x17, 1379, 0x23, 0 },
    { 0x17, 1380, 0x23, 0 },
    { 0x17, 1381, 0x23, 0 },
    { 0x17, 1383, 0x23, 0 },
    { 0x17, 1385, 0x23, 0 },
};

/**
 * The pad references of the patrol path of the arcade setup of the Spaceship level.
 *
 * @behavior Walked in order; -1 restarts from the first pad.
 */
static int spaceship_patrol_esc[39] = {
    1254, 1251, 1250, 1248, 1245, 1238, 1212, 1204, 1192, 1104, 1100, 1095, 1079, 1075, 1072, 1068, 1064, 1060,
      1063, 1056, 1051, 1045, 1037, 1039, 1123, 1128, 1132, 1140, 1144, 1143, 1150, 1148, 1160, 1163, 1169, 1181,
      1179, 1178, -1,
};

/**
 * The patrol paths of the arcade setup of the Spaceship level.
 *
 * @behavior Each path is a pad list with its size in bytes.
 */
PatrolPath spaceship_patrolroutes_arcade[1] __attribute__((section(".data"))) = {
    { spaceship_patrol_esc, sizeof(spaceship_patrol_esc) },
};

/**
 * Empty AI handler array of the arcade setup of the Spaceship level.
 *
 * @behavior Holds no entries. No setup table points to it.
 */
void (*spaceship_AIHandlers_arcade[0])(void) __attribute__((section(".data"))) = {};

/**
 * The arcade level setup table of the Spaceship level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 7; it lists 58 pickups, 48 spawn points
 *     and 7 objects in the second array.
 */
LvPreSetup setup_spaceship_arcade = {
    .modeMask = 0x1F,
    .gunpreset = 7,
    .props = spaceship_pickups_arcade,
    .numprops = 58,
    .extrefs = spaceship_spawns_arcade,
    .numextrefs = 48,
    .paths = spaceship_patrolroutes_arcade,
    .numpaths = 1,
    .f = spaceship_standard_props,
    .numf = 7,
};
