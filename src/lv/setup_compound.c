/* TimeSplitters (USA) v2.00, lv/setup_compound.c. */
#include "../../include/car_layout.h"
#include "../../include/lvsetup_layout.h"

/**
 * The flight route of the helicopter in `compound_cars`.
 *
 * @behavior 10 nodes of 44 bytes that the car code walks: type, position, heading, arc radius and bearing,
 *     speed, body angles and yaw offset.
 */
CarNode compound_copter_route[10] = {
    { 6, { -91.0f, 15.0f, -30.0f }, 0.0f, 0.0f, 0.0f, 20.0f, { 340.0f, 20.0f }, 20.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 180.0f, 70.0f, 90.0f, 20.0f, { 340.0f, 20.0f }, 20.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 70.0f, 90.0f, 30.0f, { 340.0f, 20.0f }, 40.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 180.0f, 70.0f, 90.0f, 20.0f, { 340.0f, 20.0f }, 20.0f },
    { 0, { 0.0f, 20.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 1.0f, { 0.0f, 20.0f }, 90.0f },
    { 0, { 0.0f, -0.5f, 0.0f }, 0.0f, 0.0f, 0.0f, 1.0f, { 0.0f, 10.0f }, 100.0f },
    { 0, { 0.0f, 1.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 1.0f, { 0.0f, 10.0f }, 95.0f },
    { 0, { 0.0f, -20.5f, 0.0f }, 0.0f, 0.0f, 0.0f, 15.0f, { 0.0f, 10.0f }, 0.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 0.0f, 70.0f, 90.0f, 15.0f, { 340.0f, 10.0f }, 20.0f },
    { 7, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 1.0f },
};

/**
 * The vehicles of the Compound level.
 *
 * @behavior 1 vehicle (prop 312) passed to `carPropNew` with the path mode, route, path direction, trailing
 *     points and last argument.
 */
LvPreD compound_cars[1] = {
    { 0x1FF, 312, { 1, (int)compound_copter_route, 10, 0, 0, 0 } },
};

/**
 * The pickups of the arcade setup of the Compound level.
 *
 * @behavior 40 records: 24 weapon set slots, 4 health items, 1 armour item, 4 team bases and 7 items of prop
 *     324.
 */
LvPreB compound_pickups_arcade[40] = {
    { 0x3F, -1, 2, 0.0f, 0, 0, 1078, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1015, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1081, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -2, 2, 0.0f, 0, 0, 1079, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1197, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1120, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1192, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1178, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -2, 2, 0.0f, 0, 0, 1179, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1147, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1025, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1168, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1164, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -2, 2, 0.0f, 0, 0, 1090, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1110, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1107, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -1, 2, 0.0f, 0, 0, 1035, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1, -2, 2, 0.0f, 0, 0, 1034, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1106, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1096, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1113, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1101, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1111, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1066, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1122, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1028, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1114, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -30, 4, 0.25f, 0, 0, 1173, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x3F, -32, 8, 0.6f, 0, 0, 1130, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1085, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1174, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1121, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1083, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1, 324, 1, 0.0f, 0, 5, 1089, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1198, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1199, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1200, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1201, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1161, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 324, 1, 0.0f, 0, 0, 1075, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
};

/**
 * The spawn points of the arcade setup of the Compound level.
 *
 * @behavior 36 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref compound_spawns_arcade[36] = {
    { 0x3F, 1115, 0x3, 0 },
    { 0x3F, 1177, 0x3, 0 },
    { 0x3F, 1125, 0x3, 0 },
    { 0x3F, 1097, 0x3, 0 },
    { 0x3F, 1084, 0x3, 0 },
    { 0x3F, 1112, 0x3, 0 },
    { 0x3F, 1186, 0x3, 0 },
    { 0x3F, 1136, 0x3, 0 },
    { 0x5, 1091, 0x7, 0 },
    { 0x5, 1146, 0x7, 0 },
    { 0x5, 1163, 0x7, 0 },
    { 0x5, 1169, 0x7, 0 },
    { 0x3F, 1189, 0x7, 0 },
    { 0x3F, 1175, 0xB, 0 },
    { 0x3F, 1191, 0xB, 0 },
    { 0x5, 1109, 0xB, 0 },
    { 0x3F, 1108, 0xB, 0 },
    { 0x3F, 1105, 0xB, 0 },
    { 0x3F, 1117, 0x13, 0 },
    { 0x3F, 1118, 0x13, 0 },
    { 0x3F, 1181, 0x13, 0 },
    { 0x3F, 1180, 0x13, 0 },
    { 0x5, 1195, 0x13, 0 },
    { 0x5, 1019, 0x23, 0 },
    { 0x5, 1077, 0x23, 0 },
    { 0x3F, 1082, 0x23, 0 },
    { 0x3F, 1080, 0x23, 0 },
    { 0x3F, 1156, 0x23, 0 },
    { 0x12, 1084, 0x7, 0 },
    { 0x12, 1025, 0x7, 0 },
    { 0x12, 1133, 0x7, 0 },
    { 0x12, 1204, 0x7, 0 },
    { 0x12, 1205, 0xB, 0 },
    { 0x12, 1120, 0x13, 0 },
    { 0x12, 1015, 0x23, 0 },
    { 0x12, 1081, 0x23, 0 },
};

/**
 * The arcade level setup table of the Compound level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 3; it lists 40 pickups, 36 spawn points
 *     and 1 vehicle.
 */
LvPreSetup setup_compound_arcade = {
    .modeMask = 0x17,
    .gunpreset = 3,
    .props = compound_pickups_arcade,
    .numprops = 40,
    .extrefs = compound_spawns_arcade,
    .numextrefs = 36,
    .d = compound_cars,
    .numd = 1,
};
