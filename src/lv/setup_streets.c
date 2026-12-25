/* TimeSplitters (USA) v2.00, lv/setup_streets.c. */
#include "../../include/car_layout.h"
#include "../../include/lvsetup_layout.h"

/**
 * The route of the first vehicle of `streets_cars_escort`, prop 310.
 *
 * @behavior 19 nodes of 44 bytes that the car code walks: type, position, heading, arc radius and bearing,
 *     speed, body angles and yaw offset.
 */
CarNode streets_route[19] = {
    { 6, { -21.0f, -0.2f, 19.25f }, 270.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { -21.05f, -0.2f, 19.25f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { -25.75f, -0.2f, 14.55f }, 180.0f, 4.7f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { -25.75f, -0.2f, -0.25f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { -19.75f, -0.2f, -6.25f }, 90.0f, 6.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { -10.0f, -0.2f, -6.25f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { -5.0f, -0.2f, -5.0f }, 61.0275f, 10.625f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 1, { 0.0f, -0.2f, -3.75f }, 90.0f, 10.625f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 6.75f, -0.2f, -3.75f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 1, { 12.75f, -0.2f, -9.75f }, 180.0f, 6.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 12.75f, -0.2f, -15.25f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 1, { 11.5f, -0.2f, -20.25f }, 208.9725f, 10.625f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 10.25f, -0.2f, -25.25f }, 180.0f, 10.625f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 10.25f, -0.2f, -29.25f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 16.25f, -0.2f, -35.25f }, 90.0f, 6.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 42.75f, -0.2f, -35.25f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 48.75f, -0.2f, -29.25f }, 0.0f, 6.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 48.75f, -0.2f, -3.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 3, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
};

/**
 * The live trailing points of the prop 310 vehicle of `streets_cars_escort`.
 *
 * @behavior Two points that follow the vehicle and place its trailer.
 */
CarPair streets_car1_trailingpos[1] = {
    { { -19.0f, -0.2f, 19.25f }, { -15.0f, -0.2f, 19.25f } },
};

/**
 * The previous tick copy of `streets_car1_trailingpos`.
 *
 * @behavior Two points that follow the vehicle and place its trailer.
 */
CarPair streets_car1_lasttrailingpos[1] = {
    { { -19.0f, -0.2f, 19.25f }, { -15.0f, -0.2f, 19.25f } },
};

/**
 * The route of the second vehicle of `streets_cars_escort`, prop 313.
 *
 * @behavior 17 nodes of 44 bytes that the car code walks: type, position, heading, arc radius and bearing,
 *     speed, body angles and yaw offset.
 */
CarNode streets_plane_route[17] = {
    { 6, { 0.0f, 0.0f, -250.0f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 340.0f }, 0.0f },
    { 0, { 0.0f, 25.0f, 100.5f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 340.0f }, 0.0f },
    { 8, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 0.0f, 25.0f, 100.5f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 345.0f }, 0.0f },
    { 0, { 0.0f, 20.0f, 60.5f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 350.0f }, 0.0f },
    { 0, { 0.0f, 0.0f, 60.5f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 355.0f }, 0.0f },
    { 0, { 0.0f, 0.0f, 30.5f }, 0.0f, 0.0f, 0.0f, 40.0f, { 350.0f, 0.0f }, 0.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 45.0f, 200.0f, 90.0f, 40.0f, { 340.0f, 0.0f }, 0.0f },
    { 0, { 350.0f, -70.0f, 350.0f }, 0.0f, 0.0f, 0.0f, 60.0f, { 350.0f, 0.0f }, 0.0f },
    { 4, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 30.0f, { 0.0f, 0.0f }, 0.0f },
    { 6, { 800.0f, 0.0f, 700.0f }, 225.0f, 0.0f, 0.0f, 50.0f, { 0.0f, 330.0f }, 0.0f },
    { 0, { -500.0f, 50.0f, -500.0f }, 225.0f, 0.0f, 0.0f, 50.0f, { 0.0f, 0.0f }, 0.0f },
    { 8, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { -100.0f, -10.0f, -100.0f }, 225.0f, 0.0f, 0.0f, 70.0f, { 0.0f, 355.0f }, 0.0f },
    { 0, { -400.0f, -40.0f, -400.0f }, 225.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 340.0f }, 0.0f },
    { 4, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 50.0f, { 0.0f, 0.0f }, 0.0f },
    { 5, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
};

/**
 * The vehicles of the Streets level.
 *
 * @behavior 2 vehicles (prop 310, 313) passed to `carPropNew` with the path mode, route, path direction,
 *     trailing points and last argument.
 */
LvPreD streets_cars_escort[2] = {
    { 0x8, 310,
      { 0, (int)streets_route, 19, (int)streets_car1_trailingpos, (int)streets_car1_lasttrailingpos, 2 } },
    { 0x1FF, 313, { 1, (int)streets_plane_route, 17, 0, 0, 0 } },
};

/**
 * The pickups of the arcade setup of the Streets level.
 *
 * @behavior 44 records: 20 weapon set slots, 6 health items, 2 armour items, 6 team bases, 9 items of prop 331
 *     and 1 item of prop 334.
 */
LvPreB streets_pickups_arcade[44] = {
    { 0x3F, -1, 2, 0.0f, 0, 0, 1178, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1018, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x2F, -3, 2, 0.0f, 0, 0, 1106, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1153, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1171, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1218, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1242, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1190, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1065, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1007, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1223, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1209, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1220, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1170, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1227, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x37, -30, 4, 0.25f, 0, 0, 1148, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1027, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -32, 8, 0.6f, 0, 0, 1068, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x2, -6, 16, 0.0f, 0, 1, 1034, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1159, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1244, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1184, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x2, -30, 4, 0.25f, 0, 0, 1219, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -3, 2, 0.0f, 0, 0, 1103, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -3, 2, 0.0f, 0, 0, 1049, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -32, 8, 0.6f, 0, 0, 1219, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -6, 16, 0.0f, 0, 1, 1053, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1241, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1106, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1105, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1251, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1250, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1252, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1253, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 331, 1, 0.0f, 0, 0, 1248, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x8, -1, 2, 0.0f, 0, 0, 1140, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -1, 2, 0.0f, 0, 0, 1144, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -2, 2, 0.0f, 0, 0, 1155, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -3, 2, 0.0f, 0, 0, 1148, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -4, 2, 0.0f, 0, 0, 1237, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x8, -30, 4, 0.25f, 0, 0, 1156, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x8, -6, 16, 0.0f, 0, 1, 1266, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, 334, 1, 0.0f, 0, 5, 1069, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
};

/**
 * The spawn points of the arcade setup of the Streets level.
 *
 * @behavior 56 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref streets_spawns_arcade[56] = {
    { 0x3F, 1030, 0x3, 0 },
    { 0x3F, 1219, 0x3, 0 },
    { 0x3F, 1208, 0x3, 0 },
    { 0x3F, 1049, 0x3, 0 },
    { 0x3F, 1244, 0x3, 0 },
    { 0x3F, 1155, 0x3, 0 },
    { 0x3F, 1144, 0x3, 0 },
    { 0x3F, 1231, 0x3, 0 },
    { 0x3F, 1105, 0x3, 0 },
    { 0x3F, 1233, 0x3, 0 },
    { 0x3F, 1228, 0x3, 0 },
    { 0x3F, 1010, 0x3, 0 },
    { 0x3F, 1235, 0x3, 0 },
    { 0x3F, 1182, 0x3, 0 },
    { 0x3F, 1179, 0x3, 0 },
    { 0x3F, 1174, 0x3, 0 },
    { 0x27, 1032, 0x7, 0 },
    { 0x27, 1033, 0x7, 0 },
    { 0x27, 1028, 0x7, 0 },
    { 0x27, 1031, 0x7, 0 },
    { 0x27, 1030, 0x7, 0 },
    { 0x37, 1151, 0xB, 0 },
    { 0x37, 1258, 0xB, 0 },
    { 0x37, 1154, 0xB, 0 },
    { 0x37, 1157, 0xB, 0 },
    { 0x37, 1145, 0xB, 0 },
    { 0x3F, 1201, 0x13, 0 },
    { 0x3F, 1247, 0x13, 0 },
    { 0x3F, 1203, 0x13, 0 },
    { 0x3F, 1204, 0x13, 0 },
    { 0x3F, 1236, 0x13, 0 },
    { 0x3F, 1185, 0x21, 0 },
    { 0x3F, 1186, 0x23, 0 },
    { 0x3F, 1188, 0x23, 0 },
    { 0x3F, 1189, 0x23, 0 },
    { 0x3F, 1187, 0x23, 0 },
    { 0x10, 1240, 0x7, 0 },
    { 0x10, 1225, 0x7, 0 },
    { 0x10, 1038, 0x7, 0 },
    { 0x10, 1036, 0x7, 0 },
    { 0x10, 1208, 0x5, 0 },
    { 0x8, 1151, 0x7, 0 },
    { 0x8, 1258, 0x7, 0 },
    { 0x8, 1154, 0x7, 0 },
    { 0x8, 1157, 0x7, 0 },
    { 0x8, 1145, 0x7, 0 },
    { 0x8, 1152, 0x7, 0 },
    { 0x8, 1256, 0x7, 0 },
    { 0x8, 1257, 0x7, 0 },
    { 0x8, 1189, 0x9, 0 },
    { 0x8, 1201, 0x9, 0 },
    { 0x8, 1010, 0x9, 0 },
    { 0x8, 1182, 0x9, 0 },
    { 0x8, 1208, 0x9, 0 },
    { 0x8, 1233, 0x9, 0 },
    { 0x8, 1061, 0x9, 0 },
};

/**
 * The pad references of the patrol path of the arcade setup of the Streets level.
 *
 * @behavior Walked in order; -1 restarts from the first pad.
 */
static int streets_patrol_esc[14] = {
    1159, 1147, 1133, 1127, 1114, 1265, 1095, 1088, 1048, 1053, 1261, 1262, 1266, -1,
};

/**
 * The patrol paths of the arcade setup of the Streets level.
 *
 * @behavior Each path is a pad list with its size in bytes.
 */
PatrolPath streets_patrolroutes_arcade[1] __attribute__((section(".data"))) = {
    { streets_patrol_esc, sizeof(streets_patrol_esc) },
};

/**
 * The arcade level setup table of the Streets level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 6; it lists 44 pickups and 56 spawn
 *     points.
 */
LvPreSetup setup_streets_arcade = {
    .modeMask = 0x1F,
    .gunpreset = 6,
    .props = streets_pickups_arcade,
    .numprops = 44,
    .extrefs = streets_spawns_arcade,
    .numextrefs = 56,
    .paths = streets_patrolroutes_arcade,
    .numpaths = 1,
};
