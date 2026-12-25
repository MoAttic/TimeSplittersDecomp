/* TimeSplitters (USA) v2.00, lv/setup_tomb.c. */
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAITombHandler1(void);

/**
 * The 32 simple objects of the Tomb level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `a` array of `setup_tomb_1up`.
 */
LvPreA tomb_props[32] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1C0, 199, -4.546846f, -28.538246f, -85.71484f, 0.0f, -1 },
    { 0x1C0, 199, -4.551976f, -26.575148f, -79.24999f, 0.0f, -1 },
    { 0x1C0, 199, -7.983631f, 4.056267f, -40.856445f, 0.0f, -1 },
    { 0x1C0, 199, -20.792347f, -18.344797f, -59.77902f, 179.99998f, -1 },
    { 0x1C0, 199, -5.150106f, -16.092596f, -45.249023f, 0.0f, -1 },
    { 0x1C0, 199, 0.677734f, -16.086859f, -72.42097f, 89.99999f, -1 },
    { 0x1C0, 199, -0.063635f, 2.183124f, -4.464844f, 0.0f, -1 },
    { 0x1C0, 199, -19.452726f, 2.158729f, -63.392582f, 179.99998f, -1 },
    { 0x1C0, 199, -36.848633f, -5.866721f, -83.73732f, 89.99999f, -1 },
    { 0x1C0, 199, -33.72456f, -10.334361f, -58.82129f, 179.99998f, -1 },
    { 0x1C0, 199, -32.714844f, -18.345787f, -31.862614f, -89.99999f, -1 },
    { 0x1C0, 199, -39.655f, -14.357084f, -41.749023f, 179.99998f, -1 },
    { 0x1C0, 199, -27.68762f, -22.343075f, -26.82129f, 179.99998f, -1 },
    { 0x1C0, 199, -16.28613f, -14.337593f, -76.6985f, 89.99999f, -1 },
    { 0x1C0, 199, -14.487586f, 0.128521f, -19.92871f, 0.0f, -1 },
    { 0x1C0, 199, -23.479969f, -1.871595f, -63.392574f, 0.0f, -1 },
    { 0x1C0, 199, -14.96582f, -32.28687f, -90.63322f, 89.99999f, -1 },
    { 0x1C0, 199, -10.02022f, 0.034417f, -23.42871f, 0.0f, -1 },
    { 0x1C0, 199, -32.71484f, -14.355158f, -35.800907f, 89.99999f, -1 },
    { 0xC0, 293, 2.378221f, -3.600586f, -11.640372f, 42.0f, -1 },
    { 0xC0, 293, 1.125468f, -3.600586f, -10.658511f, 0.0f, -1 },
    { 0x1C0, 293, -11.989326f, -3.600586f, -26.320807f, 349.0f, -1 },
    { 0x1C0, 293, -12.098997f, -3.600586f, -27.722929f, 29.0f, -1 },
    { 0x1C0, 293, -9.791154f, 0.399414f, -71.49851f, 42.0f, -1 },
    { 0x1C0, 293, -11.300639f, 0.399414f, -73.72222f, 73.0f, -1 },
    { 0x1C0, 293, -24.38f, 0.4f, -77.36f, 161.0f, -1 },
    { 0x1C0, 293, -15.486232f, 0.399414f, -83.17658f, 0.0f, -1 },
    { 0x1C0, 293, -16.617199f, 0.399414f, -82.66835f, 23.0f, -1 },
    { 0x1C0, 293, -13.331467f, 0.399414f, -70.53047f, 0.0f, -1 },
    { 0x100, 293, 18.34074f, 0.0f, 16.702017f, 47.0f, -1 },
    { 0x100, 293, -17.970825f, 0.0f, 15.399812f, 332.0f, -1 },
    { 0x100, 293, -19.135637f, 0.0f, 16.401018f, 318.0f, -1 },
};

/**
 * The 20 pickup records of the Tomb level in story mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_tomb_1up`.
 */
LvPreB tomb_pickups_1up[20] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0xC0, -2, 2, 0.0f, 0, 0, 1685, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0xC0, -2, 2, 0.0f, 0, 0, 1686, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x40, -4, 2, 0.0f, 0, 0, 1676, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x180, -24, 32, 0.0f, 0, 0, 1676, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -5, 2, 0.0f, 0, 0, 1675, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -21, 32, 0.0f, 0, 0, 1046, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x40, 326, 1, 0.0f, 0, 2, 1111, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x80, 326, 1, 0.0f, 0, 2, 1215, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x100, 326, 1, 0.0f, 0, 2, 1398, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1677, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, -30, 4, 0.5f, 0, 0, 1241, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, -30, 4, 0.5f, 0, 0, 1539, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x80, -30, 4, 0.5f, 0, 0, 1681, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -30, 4, 0.5f, 0, 0, 1612, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x180, -30, 4, 0.5f, 0, 0, 1111, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -4, 2, 0.0f, 0, 0, 1611, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x100, -30, 4, 0.5f, 0, 0, 1169, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x100, -30, 4, 0.5f, 0, 0, 1473, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x100, -32, 8, 0.6f, 0, 0, 1694, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x1C0, -5, 2, 0.0f, 0, 0, 1706, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
};

/**
 * The 2 spawn points of the Tomb level in story mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_tomb_1up`.
 */
LvSetupExtref tomb_spawns_1up[2] = {
    /* kind, extref, mask, padnum */
    { 0x1C0, 1685, 6, 0 },
    { 0x1C0, 1686, 6, 0 },
};

/**
 * The 66 character entries of the Tomb level in story mode.
 *
 * @behavior `enemySetup` creates one character for each entry, reading it as a `PatrolInfo`; `group` is then its
 *     patrol path index. It is the `chars` array of `setup_tomb_1up`.
 */
LastStandSpawn tomb_NPCs_1up[66] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1619, 0, 0x41, 8, 2, 3 },
    { 1632, 0, 0x81, 0x50000, 2, 2 },
    { 1632, 0, 0x101, 0x50000, 3, 2 },
    { 1687, 0, 0x81, 8, 2, 0 },
    { 1674, 0, 0x181, 8, 2, 1 },
    { 1689, 0, 0x101, 0x80000, 3, 4 },
    { 1691, 0, 0x101, 0x80000, 3, 4 },
    { 1678, 0, 0x101, 0x100000, 3, 0 },
    { 1030, 0, 0x81, 8, 1, 3 },
    { 1034, 0, 0x81, 8, 1, 3 },
    { 1047, 0, 0x1C1, 8, 1, 1 },
    { 1589, 0, 0x181, 8, 2, 1 },
    { 1057, 1053, 0x181, 0x4000, 1, 3 },
    { 1061, 0, 0x1C1, 8, 1, 3 },
    { 1538, 0, 0x181, 8, 2, 3 },
    { 1539, 0, 0x181, 8, 1, 3 },
    { 1064, 1058, 0x101, 0x8000, 1, 3 },
    { 1610, 0, 0x181, 8, 1, 2 },
    { 1545, 1707, 0x181, 0x8000, 1, 3 },
    { 1073, 0, 0x181, 8, 2, 3 },
    { 1240, 0, 0x101, 8, 2, 3 },
    { 1545, 0, 0x41, 0x50000, 2, 25 },
    { 1537, 1082, 0x1C1, 0x4000, 1, 3 },
    { 1531, 0, 0xC1, 0x80000, 1, 3 },
    { 1530, 0, 0x81, 0x80000, 2, 3 },
    { 1535, 0, 0x81, 0x80000, 1, 3 },
    { 1531, 0, 0x101, 0x80000, 1, 7 },
    { 1530, 0, 0x101, 0x80000, 2, 7 },
    { 1535, 0, 0x101, 0x80000, 1, 7 },
    { 1702, 1071, 0x181, 0x400000, 1, 3 },
    { 1522, 1090, 0x1C1, 0x80000, 3, 3 },
    { 1523, 1090, 0x181, 0x80000, 3, 3 },
    { 1527, 0, 0x181, 0x80000, 1, 3 },
    { 1546, 1104, 1, 0x8000, 0, 3 },
    { 1591, 0, 0x181, 8, 1, 1 },
    { 1592, 0, 0x1C1, 8, 2, 3 },
    { 1593, 0, 0x1C1, 8, 1, 3 },
    { 1114, 0, 0x1C1, 8, 3, 3 },
    { 1594, 0, 0x181, 8, 1, 3 },
    { 1547, 0, 0x181, 8, 0, 3 },
    { 1119, 0, 0x181, 8, 0, 3 },
    { 1106, 0, 0x45, 0x50000, -1, 3 },
    { 1112, 0, 0x45, 8, -1, 3 },
    { 1548, 0, 0x181, 8, 1, 0 },
    { 1232, 0, 0x101, 8, 1, 1 },
    { 1234, 0, 0x81, 0x100000, 1, 3 },
    { 1233, 0, 0x81, 0x100000, 3, 3 },
    { 1554, 0, 0x182, 8, 1, 3 },
    { 1559, 0, 0x182, 0x100000, 1, 3 },
    { 1556, 0, 0x182, 8, 1, 3 },
    { 1135, 0, 0x102, 8, 3, 3 },
    { 1126, 0, 0x102, 8, 3, 3 },
    { 1137, 0, 0x102, 8, 3, 3 },
    { 1141, 0, 0x102, 8, 3, 3 },
    { 1564, 0, 0x101, 8, 3, 3 },
    { 1579, 0, 0x101, 8, 3, 3 },
    { 1713, 1219, 0x101, 0x200000, 3, 3 },
    { 1709, 1219, 0x101, 0x400000, 3, 3 },
    { 1712, 1219, 0x101, 0x200000, 3, 3 },
    { 1711, 1219, 0x101, 0x400000, 3, 3 },
    { 1410, 0, 0x102, 8, 3, 3 },
    { 1284, 0, 0x102, 8, 3, 3 },
    { 1714, 0, 0x101, 0x100000, 3, 3 },
    { 1352, 0, 0x101, 0x100000, 3, 3 },
    { 1716, 0, 0x101, 0x100000, 3, 3 },
    { 1715, 0, 0x101, 0x100000, 3, 3 },
};

/**
 * A patrol path of the Tomb level in story mode: 2 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol0_1up[3] = { 1015, 1019, -1 };

/**
 * A patrol path of the Tomb level in story mode: 2 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol1_1up[3] = { 1032, 1038, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol2_1up[5] = { 1632, 1633, 1641, 1638, -1 };

/**
 * A patrol path of the Tomb level in story mode: 8 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol3_1up[9] = { 1106, 1103, 1110, 1100, 1108, 1101, 1107, 1102, -1 };

/**
 * A patrol path of the Tomb level in story mode: 6 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol4_1up[7] = { 1217, 1200, 1216, 1196, 1206, 1208, -1 };

/**
 * A patrol path of the Tomb level in story mode: 8 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol5_1up[9] = { 1561, 1164, 1152, 1156, 1153, 1560, 1150, 1555, -1 };

/**
 * A patrol path of the Tomb level in story mode: 6 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol6_1up[7] = { 1227, 1219, 1221, 1219, 1225, 1226, -1 };

/**
 * A patrol path of the Tomb level in story mode: 6 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol7_1up[7] = { 1230, 1223, 1225, 1229, 1228, 1229, -1 };

/**
 * A patrol path of the Tomb level in story mode: 6 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol8_1up[7] = { 1257, 1256, 1251, 1250, 1259, 1250, -1 };

/**
 * A patrol path of the Tomb level in story mode: 6 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol9_1up[7] = { 1261, 1252, 1254, 1252, 1251, 1260, -1 };

/**
 * A patrol path of the Tomb level in story mode: 8 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol10_1up[9] = { 1221, 1223, 1225, 1226, 1228, 1229, 1225, 1219, -1 };

/**
 * A patrol path of the Tomb level in story mode: 8 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol11_1up[9] = { 1254, 1252, 1251, 1251, 1259, 1260, 1251, 1256, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol12_1up[5] = { 1300, 1286, 1304, 1308, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol13_1up[5] = { 1309, 1318, 1302, 1318, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol14_1up[5] = { 1299, 1509, 1297, 1509, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol15_1up[5] = { 1307, 1279, 1281, 1279, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol16_1up[5] = { 1306, 1293, 1301, 1293, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol17_1up[5] = { 1294, 1302, 1297, 1302, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol18_1up[5] = { 1317, 1402, 1405, 1297, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol19_1up[5] = { 1313, 1314, 1280, 1314, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol20_1up[5] = { 1283, 1318, 1294, 1318, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol21_1up[5] = { 1351, 1348, 1344, 1348, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol22_1up[5] = { 1344, 1335, 1332, 1335, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol23_1up[5] = { 1329, 1323, 1339, 1329, -1 };

/**
 * A patrol path of the Tomb level in story mode: 4 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol24_1up[5] = { 1508, 1354, 1348, 1354, -1 };

/**
 * A patrol path of the Tomb level in story mode: 2 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of `tomb_patrolroutes_1up`
 *     point to it.
 */
static int tomb1_patrol25_1up[3] = { 1545, 1073, -1 };

/**
 * The 26 patrol paths of the Tomb level in story mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_tomb_1up`.
 */
PatrolPath tomb_patrolroutes_1up[26] = {
    /* pads, padCount */
    { tomb1_patrol0_1up, sizeof(tomb1_patrol0_1up) },
    { tomb1_patrol1_1up, sizeof(tomb1_patrol1_1up) },
    { tomb1_patrol2_1up, sizeof(tomb1_patrol2_1up) },
    { tomb1_patrol3_1up, sizeof(tomb1_patrol3_1up) },
    { tomb1_patrol4_1up, sizeof(tomb1_patrol4_1up) },
    { tomb1_patrol5_1up, sizeof(tomb1_patrol5_1up) },
    { tomb1_patrol6_1up, sizeof(tomb1_patrol6_1up) },
    { tomb1_patrol7_1up, sizeof(tomb1_patrol7_1up) },
    { tomb1_patrol8_1up, sizeof(tomb1_patrol8_1up) },
    { tomb1_patrol9_1up, sizeof(tomb1_patrol9_1up) },
    { tomb1_patrol10_1up, sizeof(tomb1_patrol10_1up) },
    { tomb1_patrol11_1up, sizeof(tomb1_patrol11_1up) },
    { tomb1_patrol12_1up, sizeof(tomb1_patrol12_1up) },
    { tomb1_patrol13_1up, sizeof(tomb1_patrol13_1up) },
    { tomb1_patrol14_1up, sizeof(tomb1_patrol14_1up) },
    { tomb1_patrol15_1up, sizeof(tomb1_patrol15_1up) },
    { tomb1_patrol16_1up, sizeof(tomb1_patrol16_1up) },
    { tomb1_patrol17_1up, sizeof(tomb1_patrol17_1up) },
    { tomb1_patrol18_1up, sizeof(tomb1_patrol18_1up) },
    { tomb1_patrol19_1up, sizeof(tomb1_patrol19_1up) },
    { tomb1_patrol20_1up, sizeof(tomb1_patrol20_1up) },
    { tomb1_patrol21_1up, sizeof(tomb1_patrol21_1up) },
    { tomb1_patrol22_1up, sizeof(tomb1_patrol22_1up) },
    { tomb1_patrol23_1up, sizeof(tomb1_patrol23_1up) },
    { tomb1_patrol24_1up, sizeof(tomb1_patrol24_1up) },
    { tomb1_patrol25_1up, sizeof(tomb1_patrol25_1up) },
};

/**
 * The AI event handlers of the Tomb level in story mode.
 *
 * @behavior The enemy code calls one of the handlers per tick, in rotation. It is the `handlers` array of
 *     `setup_tomb_1up`.
 */
void (*tomb_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1, enemyAITombHandler1,
};

/**
 * The 59 character spawn points of the Tomb level in story mode.
 *
 * @behavior The enemy code creates characters from them as the level runs and updates the run time counters and
 *     timers in place. It is the `points` array of `setup_tomb_1up`.
 */
SpawnPoint tomb_spawninfos_1up[59] = {
    /* create, id, combo, flags, trigger, paddata, limits, total, delay, active, count, alive, timer */
    { 0x180, 1, 1, 0x4000, 1044, 1054, 1, 0x4180001, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 1, 1, 8, 1044, 1240, 0x20001, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x180, 1, 1, 0x200000, 1043, 1708, 1, 0x4150001, 1.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1110, 1547, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x180, 4, -1, 0x40008, 1107, 1105, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x1C0, 6, 3, 0x40008, 1113, 1244, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 6, 3, 0x40008, 1247, 1086, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x1C0, 6, 3, 8, 1244, 1529, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1113, 1115, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1054, 1240, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1588, 1009, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1076, 1070, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1067, 1059, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 0x40008, 1627, 1682, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 8, 1009, 1640, 0x20001, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x40, 0, -1, 8, 1009, 1636, 0x20001, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 6, -1, 0x40008, 1068, 1074, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x180, 5, -1, 0x40008, 1076, 1077, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 4, -1, 0x40008, 1159, 1158, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 4, -1, 0x40008, 1191, 1185, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 3, -1, 0x40008, 1213, 1694, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 3, -1, 0x40008, 1213, 1214, 1, 1, 1.0f, 2, 0, 0, 0.0f },
    { 0x180, 1, 1, 0x200000, 1143, 1704, 1, 0x4AC0001, 1.0f, 2, 0, 0, 0.0f },
    { 0x180, 1, 1, 0x400000, 1143, 1703, 1, 0x4AC0001, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 1, 1, 0x200000, 1144, 1705, 1, 0x4B60001, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 1, 1, 0x200000, 1144, 1706, 1, 0x4B80001, 1.0f, 2, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1213, 1201, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x80, 0, -1, 0x40008, 1213, 1210, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1194, 1181, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1184, 1189, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1190, 1154, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1191, 1158, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1145, 1142, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1116, 1107, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1116, 1102, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x180, 0, -1, 0x40008, 1116, 1106, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1327, 1336, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1347, 1343, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1343, 1338, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1333, 1337, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1337, 1323, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1337, 1358, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1337, 1352, 1, 1, 1.5f, 2, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1253, -268431606, 1, 0x32, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 0, -268430321, 1, 0x32, 2.0f, 4, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1269, 1252, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1212, 1211, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1169, 1501, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1496, 1490, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1483, 1489, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1478, 1481, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1459, 1469, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1449, 1450, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1449, 1444, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1438, 1433, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1030, 1621, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1030, 1619, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 1030, 1620, 1, 1, 1.5f, 6, 0, 0, 0.0f },
    { 0x100, 0, -1, 0x40008, 1627, 1677, 1, 1, 1.0f, 6, 0, 0, 0.0f },
};

/**
 * The 6 doors of the Tomb level.
 *
 * @behavior `lvLevelSetup` calls `doorNewInVolume` for each entry whose create flags match. It is the `c` array of
 *     `setup_tomb_1up`.
 */
LvPreC tomb_doors_1up[6] = {
    /* create, prop, volume, options */
    { 0x1C0, 174, 1, 1 },
    { 0x1C0, 174, 2, 2 },
    { 0x40, 175, 3, 3 },
    { 0x40, 174, 4, 4 },
    { 0x80, 174, 5, 5 },
    { 0x180, 282, 6, 6 },
};

/**
 * The level setup table of the Tomb level in story mode.
 *
 * @behavior `lvGetSTORYSetup` returns it for level 23. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_tomb_1up = {
    .modeMask = 64,
    .a = tomb_props,
    .numa = 32,
    .props = tomb_pickups_1up,
    .numprops = 20,
    .c = tomb_doors_1up,
    .numc = 6,
    .extrefs = tomb_spawns_1up,
    .numextrefs = 2,
    .chars = tomb_NPCs_1up,
    .numchars = 66,
    .paths = tomb_patrolroutes_1up,
    .numpaths = 26,
    .handlers = tomb_AIHandlers_1up,
    .numhandlers = 2,
    .points = tomb_spawninfos_1up,
    .numpoints = 59,
};

/**
 * The 54 pickup records of the Tomb level in arcade mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_tomb_arcade`.
 */
LvPreB tomb_pickups_arcade[54] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 5, -1, 2, 0.0f, 0, 0, 1392, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1427, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1512, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -1, 2, 0.0f, 0, 0, 1522, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1376, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1382, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1511, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1529, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1537, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1509, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1510, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1521, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1531, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1398, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -30, 4, 0.5f, 0, 0, 1426, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.5f, 0, 0, 1513, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1391, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1381, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1375, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1530, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.25f, 0, 0, 1535, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1390, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1546, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1393, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1557, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1549, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1362, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1412, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1539, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1540, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1414, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1419, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -1, 2, 0.0f, 0, 0, 1556, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1376, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -2, 2, 0.0f, 0, 0, 1427, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1315, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1313, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1531, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -4, 2, 0.0f, 0, 0, 1558, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -5, 2, 0.0f, 0, 0, 1398, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -30, 4, 0.5f, 0, 0, 1514, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.5f, 0, 0, 1515, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -6, 16, 0.0f, 0, 1, 1389, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -7, 16, 0.0f, 0, 2, 1547, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -8, 16, 0.0f, 0, 3, 1409, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x12, -9, 16, 0.0f, 0, 4, 1553, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -5, 2, 0.0f, 0, 0, 1375, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, 326, 1, 0.0f, 0, 1, 1398, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x10, 326, 1, 0.0f, 0, 1, 1394, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x10, 326, 1, 0.0f, 0, 1, 1395, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x10, 326, 1, 0.0f, 0, 1, 1396, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 0x10, 326, 1, 0.0f, 0, 1, 1397, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 1, 326, 1, 0.0f, 0, 5, 1389, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
};

/**
 * The 39 spawn points of the Tomb level in arcade mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_tomb_arcade`.
 */
LvSetupExtref tomb_spawns_arcade[39] = {
    /* kind, extref, mask, padnum */
    { 5, 1412, 3, 0 },
    { 5, 1524, 3, 0 },
    { 5, 1528, 3, 0 },
    { 5, 1313, 3, 0 },
    { 5, 1527, 3, 0 },
    { 5, 1523, 3, 0 },
    { 5, 1525, 3, 0 },
    { 5, 1417, 3, 0 },
    { 5, 1514, 3, 0 },
    { 5, 1515, 3, 0 },
    { 5, 1363, 3, 0 },
    { 5, 1372, 3, 0 },
    { 5, 1330, 3, 0 },
    { 5, 1534, 3, 0 },
    { 5, 1532, 3, 0 },
    { 0x17, 1392, 7, 0 },
    { 0x17, 1391, 7, 0 },
    { 0x17, 1534, 7, 0 },
    { 0x17, 1533, 7, 0 },
    { 0x17, 1388, 7, 0 },
    { 0x17, 1545, 7, 0 },
    { 0x17, 1529, 11, 0 },
    { 0x17, 1530, 11, 0 },
    { 0x17, 1364, 11, 0 },
    { 0x17, 1367, 11, 0 },
    { 0x17, 1548, 11, 0 },
    { 0x17, 1363, 11, 0 },
    { 0x17, 1521, 19, 0 },
    { 0x17, 1522, 19, 0 },
    { 0x17, 1541, 19, 0 },
    { 0x17, 1542, 19, 0 },
    { 0x17, 1543, 19, 0 },
    { 0x17, 1544, 19, 0 },
    { 0x17, 1512, 35, 0 },
    { 0x17, 1513, 35, 0 },
    { 0x17, 1554, 35, 0 },
    { 0x17, 1417, 35, 0 },
    { 0x17, 1418, 35, 0 },
    { 0x17, 1555, 35, 0 },
};

/**
 * The level setup table of the Tomb level in arcade mode.
 *
 * @behavior `lvGetARCADESetup` returns it for level 26. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_tomb_arcade = {
    .modeMask = 23,
    .props = tomb_pickups_arcade,
    .numprops = 54,
    .extrefs = tomb_spawns_arcade,
    .numextrefs = 39,
};
