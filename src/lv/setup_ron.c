/* TimeSplitters (USA) v2.00, lv/setup_ron.c. */
#include "../../include/lvsetup_layout.h"

/**
 * The pickups of the arcade setup of the Ron level.
 *
 * @behavior 12 records: 12 weapon set slots.
 */
LvPreB ron_pickups_ls[12] = {
    { 0x3F, -2, 2, 0.0f, 0, 0, 1001, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1002, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1003, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1004, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1005, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -1, 2, 0.0f, 0, 0, 1006, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -2, 2, 0.0f, 0, 0, 1007, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -3, 2, 0.0f, 0, 0, 1008, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1143, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1101, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -5, 2, 0.0f, 0, 0, 1124, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x3F, -4, 2, 0.0f, 0, 0, 1074, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
};

/**
 * The spawn points of the arcade setup of the Ron level.
 *
 * @behavior 24 entries, each a pad reference with the create flags and the mask of who may use it.
 */
LvSetupExtref ron_spawns_ls[24] = {
    { 0x20, 1009, 0x2, 0 },
    { 0x20, 1010, 0x2, 0 },
    { 0x20, 1011, 0x2, 0 },
    { 0x20, 1012, 0x2, 0 },
    { 0x20, 1013, 0x2, 0 },
    { 0x20, 1154, 0x1, 0 },
    { 0x20, 1115, 0x1, 0 },
    { 0x20, 1116, 0x1, 0 },
    { 0x20, 1114, 0x1, 0 },
    { 0x20, 1119, 0x1, 0 },
    { 0x20, 1117, 0x1, 0 },
    { 0x20, 1058, 0x1, 0 },
    { 0x20, 1132, 0x1, 0 },
    { 0x20, 1137, 0x1, 0 },
    { 0x20, 1136, 0x1, 0 },
    { 0x20, 1140, 0x1, 0 },
    { 0x20, 1139, 0x1, 0 },
    { 0x20, 1141, 0x1, 0 },
    { 0x20, 1099, 0x1, 0 },
    { 0x20, 1100, 0x1, 0 },
    { 0x20, 1095, 0x1, 0 },
    { 0x20, 1089, 0x1, 0 },
    { 0x20, 1094, 0x1, 0 },
    { 0x20, 1088, 0x1, 0 },
};

/**
 * The arcade level setup table of the Ron level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 8; it lists 12 pickups and 24 spawn
 *     points.
 */
LvPreSetup setup_ron_ls = {
    .modeMask = 0x3F,
    .gunpreset = 8,
    .props = ron_pickups_ls,
    .numprops = 12,
    .extrefs = ron_spawns_ls,
    .numextrefs = 24,
};
