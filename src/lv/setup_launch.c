/* TimeSplitters (USA) v2.00, lv/setup_launch.c. */
#include "../../include/car_layout.h"
#include "../../include/lvsetup_layout.h"

void enemyAIDefaultSpawnHandler1(void);
void enemyAILaunchHandler1(Enemy *e);

/**
 * The one simple object of the Launch level.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `f` array of `setup_launch_1up` and `setup_launch_arcade`.
 */
LvPreA launch_standard_props[1] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1FF, 246, 160.442f, 6.276f, 6.876f, 0.0f, -1 },
};

/**
 * The special effects of the Launch level: there are none.
 *
 * @behavior The array has no entries and shares its address with `taxi_fast_route`. It is the `fx` array of
 *     `setup_launch_1up` and `setup_launch_arcade`.
 */
LvEffect launch_fx[0] __attribute__((section(".data"))) = {};

/**
 * A vehicle path of the Launch level, 11 nodes long.
 *
 * @behavior The car code walks the nodes in order as the vehicle moves and only reads them. `args[1]` of
 *     `launch_cars_1up` and `launch_cars_arcade` point to it.
 */
CarNode taxi_fast_route[11] = {
    /* type, { pos }, angle, radius, arcBearing, speed, { bodyAngles }, yawOffset */
    { 6, { -19.9f, 1.0f, 28.3f }, 135.0f, 0.0f, 0.0f, 28.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 19.0f, 0.0f, -20.5f }, 0.0f, 0.0f, 0.0f, 28.0f, { 335.0f, 0.0f }, 8.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 225.0f, 11.0f, 90.0f, 28.0f, { 350.0f, 0.0f }, 0.0f },
    { 0, { -19.0f, 0.0f, -20.5f }, 0.0f, 0.0f, 0.0f, 28.0f, { 0.0f, 0.0f }, 0.0f },
    { 4, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 30.0f, { 0.0f, 0.0f }, 0.0f },
    { 6, { -19.9f, 1.0f, 28.3f }, 135.0f, 0.0f, 0.0f, 35.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 19.0f, 0.0f, -20.5f }, 0.0f, 0.0f, 0.0f, 18.0f, { 340.0f, 0.0f }, 5.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 225.0f, 11.0f, 90.0f, 18.0f, { 355.0f, 0.0f }, 0.0f },
    { 0, { -19.0f, 0.0f, -20.5f }, 0.0f, 0.0f, 0.0f, 26.0f, { 0.0f, 0.0f }, 0.0f },
    { 4, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 50.0f, { 0.0f, 0.0f }, 0.0f },
    { 5, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
};

/**
 * A vehicle path of the Launch level, 22 nodes long.
 *
 * @behavior The car code walks the nodes in order as the vehicle moves and only reads them. `args[1]` of
 *     `launch_cars_1up` and `launch_cars_arcade` point to it.
 */
CarNode taxi_slow_route[22] = {
    /* type, { pos }, angle, radius, arcBearing, speed, { bodyAngles }, yawOffset */
    { 6, { -16.3f, 0.8f, -31.7f }, 45.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 13.0f, 0.0f, 13.4f }, 0.0f, 0.0f, 0.0f, 13.0f, { 345.0f, 0.0f }, 5.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 90.0f, 15.0f, 90.0f, 14.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 45.0f, 21.0f, 90.0f, 10.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 5.0f, 11.0f, 90.0f, 5.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 0.0f, 11.0f, 90.0f, 1.0f, { 0.0f, 5.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 357.0f, 11.0f, 90.0f, 0.4f, { 0.0f, 359.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 352.0f, 11.0f, 90.0f, 1.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 350.0f, 11.0f, 90.0f, 3.0f, { 0.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 260.0f, 10.0f, 90.0f, 8.0f, { 355.0f, 0.0f }, 5.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 315.0f, 15.5f, 90.0f, 15.0f, { 1.0f, 0.0f }, 0.0f },
    { 0, { -18.7f, 0.0f, 20.0f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 0.0f }, 0.0f },
    { 4, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 20.0f, { 0.0f, 0.0f }, 0.0f },
    { 6, { -16.3f, 0.8f, -31.7f }, 45.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 0.0f }, 0.0f },
    { 0, { 16.7f, 0.0f, 17.8f }, 0.0f, 0.0f, 0.0f, 15.0f, { 345.0f, 0.0f }, 5.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 100.0f, 13.0f, 90.0f, 16.0f, { 15.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 0.0f, 10.2f, 90.0f, 15.0f, { 15.0f, 0.0f }, 0.0f },
    { 2, { 0.0f, 0.0f, 0.0f }, 270.0f, 14.0f, 90.0f, 15.0f, { 340.0f, 0.0f }, 0.0f },
    { 1, { 0.0f, 0.0f, 0.0f }, 315.0f, 21.5f, 90.0f, 18.0f, { 2.0f, 0.0f }, 0.0f },
    { 0, { -18.7f, 0.0f, 20.0f }, 0.0f, 0.0f, 0.0f, 40.0f, { 0.0f, 0.0f }, 0.0f },
    { 4, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 10.0f, { 0.0f, 0.0f }, 0.0f },
    { 5, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, { 0.0f, 0.0f }, 0.0f },
};

/**
 * The 2 simple objects of the Launch level in story mode.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. It is the `a` array of `setup_launch_1up`.
 */
LvPreA launch_props_1up[2] = {
    /* flags, prop, x, y, z, angle, extref */
    { 0x1C0, 292, 172.0f, 5.22f, 24.45f, 80.0f, -1 },
    { 0x1C0, 292, 170.0f, 5.22f, 27.45f, 330.0f, -1 },
};

/**
 * The 10 pickup records of the Launch level in story mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_launch_1up`.
 */
LvPreB launch_pickups_1up[10] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 0x1C0, -2, 2, 0.0f, 0, 0, 1030, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -3, 2, 0.0f, 0, 0, 1001, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -3, 2, 0.0f, 0, 0, 1003, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x1C0, -24, 32, 0.0f, 0, 0, 1809, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, -24, 32, 0.0f, 0, 0, 1808, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x1C0, 337, 1, 0.0f, 0, 2, 1869, 0.0f, 0.0f, 0.0f, 1.0f, 0 },
    { 0x1C0, 338, 16, 0.0f, 0, 1, 1237, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0xC0, -30, 4, 0.5f, 0, 0, 1555, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x40, -32, 8, 0.5f, 0, 0, 1463, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x180, -32, 8, 0.25f, 0, 0, 1463, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};

/**
 * The 8 doors of the Launch level.
 *
 * @behavior `lvLevelSetup` calls `doorNewInVolume` for each entry whose create flags match. It is the `c` array of
 *     `setup_launch_1up` and `setup_launch_arcade`.
 */
LvPreC launch_standard_doors[8] = {
    /* create, prop, volume, options */
    { 0x1FF, 280, 1, 1 },
    { 0x1FF, 280, 2, 2 },
    { 0x1FF, 280, 3, 3 },
    { 0x1FF, 280, 4, 4 },
    { 0x1FF, 280, 5, 5 },
    { 0x1FF, 280, 6, 6 },
    { 0x1FF, 280, 7, 7 },
    { 0x1FF, 280, 8, 8 },
};

/**
 * The 2 spawn points of the Launch level in story mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_launch_1up`.
 */
LvSetupExtref launch_spawns_1up[2] = {
    /* kind, extref, mask, padnum */
    { 0x1C0, 1001, 6, 0 },
    { 0x1C0, 1003, 6, 0 },
};

/**
 * The 17 character entries of the Launch level in story mode.
 *
 * @behavior `enemySetup` creates one character for each entry, reading it as a `PatrolInfo`; `group` is then its
 *     patrol path index. It is the `chars` array of `setup_launch_1up`.
 */
LastStandSpawn launch_NPCs_1up[17] = {
    /* extref, trigger, create, behavior, combo, group */
    { 1098, 0, 0x182, 8, 2, 1 },
    { 1095, 0, 0x182, 8, 2, 1 },
    { 1870, 0, 0x182, 8, 2, 1 },
    { 1871, 0, 0x182, 8, 2, 1 },
    { 1708, 0, 0x1C2, 8, 2, 1 },
    { 1707, 0, 0x1C2, 8, 2, 1 },
    { 1597, 1094, 0x1C3, 0x80000, 1, 0 },
    { 1572, 1083, 0x1C3, 0x80000, 1, 0 },
    { 1757, 1014, 0x1C3, 0x400000, 1, 0 },
    { 1756, 1014, 0x1C3, 0x200000, 1, 0 },
    { 1023, 1019, 0x1C3, 0x8000, 1, 0 },
    { 1769, 0, 0x1C2, 8, 2, 3 },
    { 1768, 0, 0x1C2, 8, 2, 3 },
    { 1858, 1027, 0x1C3, 0x8000, 1, 0 },
    { 1863, 0, 0x1C1, 0x100000, 2, 3 },
    { 1864, 0, 0x1C1, 0x100000, 2, 3 },
    { 1249, 0, 0x1C1, 8, 2, 3 },
};

/**
 * No patrol paths of the Launch level in story mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_launch_1up`.
 */
PatrolPath launch_patrolroutes_1up[0] __attribute__((section(".data"))) = {};

/**
 * The AI event handlers of the Launch level in story mode.
 *
 * @behavior The enemy code calls one of the handlers per tick, in rotation. It is the `handlers` array of
 *     `setup_launch_1up`.
 */
void (*launch_AIHandlers_1up[2])(void) __attribute__((section(".data"))) = {
    enemyAIDefaultSpawnHandler1, (void (*)(void))enemyAILaunchHandler1,
};

/**
 * The 46 character spawn points of the Launch level in story mode.
 *
 * @behavior The enemy code creates characters from them as the level runs and updates the run time counters and
 *     timers in place. It is the `points` array of `setup_launch_1up`.
 */
SpawnPoint launch_spawninfos_1up[46] = {
    /* create, id, combo, flags, trigger, paddata, limits, total, delay, active, count, alive, timer */
    { 0x180, 6, 0, 0x2000000, 1074, 1872, 1, 0x4330001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 6, 0, 0x2000000, 1074, 1873, 1, 0x4330001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x4000, 1074, 1861, 1, 0x4340001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x4000, 1074, 1862, 1, 0x4340001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 4, 2, 0x80000, 1092, 1614, 1, 0x4450001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 4, 2, 0x80000, 1082, 1615, 1, 0x43B0001, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 5, 1, 0x40008, 1540, 1555, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 5, 1, 0x40008, 1460, 1463, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 0x40008, 1642, 1508, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 0x40008, 1648, 1477, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 3, 1, 0x40008, 1016, 1744, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x100, 3, 1, 0x40008, 1016, 1743, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 1, 0x40008, 1017, 1759, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 1, 0x40008, 1017, 1760, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x200000, 1027, 1859, 1, 0x4050001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x400000, 1027, 1860, 1, 0x4060001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 0x40008, 1029, 1040, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 1, 0x40008, 1030, 1039, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 6, 0, 0x2000000, 1031, 1778, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 6, 0, 0x2000000, 1031, 1780, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 6, 0, 0x2000000, 1035, 1039, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x180, 2, 3, 0x40008, 1035, 1040, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 8, 1033, 1046, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 0x100000, 1033, 1050, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 0x100000, 1033, 1051, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 0x4000, 1040, 1855, 1, 0x4150001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 8, 1040, 1810, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 10, 0, 0x80000, 1048, 1856, 1, 0x4200001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 10, 0, 0x80000, 1048, 1857, 1, 0x4200001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 0x200000, 1855, 1853, 1, 0x4230001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 3, 0x400000, 1855, 1854, 1, 0x4230001, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 4, 0x100000, 1855, 1792, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 3, 4, 0x100000, 1855, 1793, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x40008, 1570, 1191, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x100000, 1065, 1293, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x40008, 1570, 1198, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 2, 2, 0x100000, 1065, 1292, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 0x40008, 1214, 1234, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 0x40008, 1214, 1233, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 4, 2, 0x40008, 1214, 1866, 1, 1, 0.5f, 2, 0, 0, 0.0f },
    { 0x1C0, 0, 0, 0x40008, 0, -268431606, 1, 0x64, 1.0f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, 0, 0x40008, 0, -268430321, 1, 0x64, 1.0f, 4, 0, 0, 0.0f },
    { 0x1C0, 0, 0, 0x40008, 0, -268429036, 1, 0x64, 1.0f, 4, 0, 0, 0.0f },
    { 0x100, 0, 0, 0x40008, 0, 1827, 1, 1, 1.0f, 4, 0, 0, 0.0f },
    { 0x100, 4, 2, 0x40008, 1208, 1255, 1, 1, 1.0f, 6, 0, 0, 0.0f },
    { 0x100, 4, 2, 0x40008, 1208, 1252, 1, 1, 1.0f, 6, 0, 0, 0.0f },
};

/**
 * The 2 vehicles of the Launch level in story mode.
 *
 * @behavior `lvLevelSetup` passes the prop number and the six arguments to `carPropNew`; `args[1]` is the path of
 *     the vehicle. It is the `d` array of `setup_launch_1up`.
 */
LvPreD launch_cars_1up[2] = {
    /* flags, prop, { args } */
    { 0x1C0, 311, { 1, (int)taxi_fast_route, 11, 0, 0, 0 } },
    { 0x1C0, 311, { 1, (int)taxi_slow_route, 22, 0, 0, 0 } },
};

/**
 * The 9 remote controlled props of the Launch level in story mode.
 *
 * @behavior `lvLevelSetup` passes each entry whose create flags match to `remotePropNew`. It is the `e` array of
 *     `setup_launch_1up`.
 */
LvPreE launch_remotes_1up[9] = {
    /* create, prop, flags, owner, { pos }, yaw, { origin }, range, min, max, angle, velocity */
    { 0x1C0, 420, 2, 4, { 167.1f, 8.09f, 8.61f }, 180.0f, { 152.39f, 5.22f, 6.81f }, 10.0f, 10.0f, 170.0f, 90.0f, 1.0f },
    { 0x180, 420, 2, 4, { 153.79f, 8.09f, 8.61f }, 0.0f, { 155.0f, 5.22f, 6.81f }, 10.0f, 10.0f, 170.0f, 90.0f, 1.0f },
    { 0x1C0, 420, 2, 4, { 217.98f, 9.5f, 7.18f }, 190.0f, { 211.78f, 4.63f, 20.6f }, 10.0f, 10.0f, 170.0f, 40.0f, 1.0f },
    { 0x1C0, 420, 2, 4, { 217.98f, 9.5f, 33.98f }, 170.0f, { 211.78f, 4.63f, 20.6f }, 10.0f, 10.0f, 170.0f, 140.0f, 1.0f },
    { 0x180, 420, 2, 4, { 206.81f, 20.0f, 24.49f }, 0.0f, { 223.26f, 10.0f, 20.5f }, 100.0f, 0.0f, 180.0f, 90.0f, 1.0f },
    { 0x180, 420, 2, 4, { 206.81f, 20.0f, 16.64f }, 0.0f, { 223.26f, 10.0f, 20.5f }, 100.0f, 0.0f, 180.0f, 90.0f, 1.0f },
    { 0x180, 420, 2, 8, { 224.26f, 18.91f, 19.49f }, 228.0f, { 215.41f, 16.38f, 28.53f }, 10.0f, 70.0f, 110.0f, 90.0f, 1.0f },
    { 0x1C0, 420, 2, 4, { 202.38f, 9.0f, 22.17f }, 180.0f, { 180.7f, 5.16f, 20.46f }, 10.0f, 60.0f, 120.0f, 90.0f, 1.0f },
    { 0x1C0, 420, 2, 4, { 202.38f, 9.0f, 18.91f }, 180.0f, { 180.7f, 5.16f, 20.46f }, 10.0f, 60.0f, 120.0f, 90.0f, 1.0f },
};

/**
 * The level setup table of the Launch level in story mode.
 *
 * @behavior `lvGetSTORYSetup` returns it for level 27. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_launch_1up = {
    .modeMask = 64,
    .gunpreset = 8,
    .a = launch_props_1up,
    .numa = 2,
    .props = launch_pickups_1up,
    .numprops = 10,
    .c = launch_standard_doors,
    .numc = 8,
    .extrefs = launch_spawns_1up,
    .numextrefs = 2,
    .chars = launch_NPCs_1up,
    .numchars = 17,
    .paths = launch_patrolroutes_1up,
    .handlers = launch_AIHandlers_1up,
    .numhandlers = 2,
    .points = launch_spawninfos_1up,
    .numpoints = 46,
    .d = launch_cars_1up,
    .numd = 2,
    .e = launch_remotes_1up,
    .nume = 9,
    .f = launch_standard_props,
    .numf = 1,
    .fx = launch_fx,
};

/**
 * The 77 pickup records of the Launch level in arcade mode.
 *
 * @behavior `lvLevelSetup` places a pickup on the pad of each record whose create flags match;
 *     `lvLevelSetPadNumbers` writes `padnum`. It is the `props` array of `setup_launch_arcade`.
 */
LvPreB launch_pickups_arcade[77] = {
    /* flags, prop, type, height, pad10, options, extref, x, y, z, angle, padnum */
    { 5, -1, 2, 0.0f, 0, 0, 1181, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 7, -1, 2, 0.0f, 0, 0, 1227, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -2, 2, 0.0f, 0, 0, 1795, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -2, 2, 0.0f, 0, 0, 1261, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -3, 2, 0.0f, 0, 0, 1279, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 4, -3, 2, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1316, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -4, 2, 0.0f, 0, 0, 1222, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 5, -5, 2, 0.0f, 0, 0, 1340, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1790, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.5f, 0, 0, 1258, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1224, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1300, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x17, -30, 4, 0.5f, 0, 0, 1378, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -30, 4, 0.5f, 0, 0, 1234, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 5, -32, 8, 0.6f, 0, 0, 1237, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -1, 2, 0.0f, 0, 0, 1316, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -1, 2, 0.0f, 0, 0, 1359, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -1, 2, 0.0f, 0, 0, 1249, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x12, -3, 2, 0.0f, 0, 0, 1222, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -3, 2, 0.0f, 0, 0, 1237, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -4, 2, 0.0f, 0, 0, 1276, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -5, 2, 0.0f, 0, 0, 1285, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 2, -6, 16, 0.0f, 0, 1, 1258, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -7, 16, 0.0f, 0, 2, 1865, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -8, 16, 0.0f, 0, 3, 1343, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 2, -9, 16, 0.0f, 0, 4, 1820, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -30, 4, 0.5f, 0, 0, 1231, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -32, 8, 0.6f, 0, 0, 1249, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -32, 8, 0.6f, 0, 0, 1819, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1259, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -1, 2, 0.0f, 0, 0, 1385, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -2, 2, 0.0f, 0, 0, 1818, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -2, 2, 0.0f, 0, 0, 1227, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -2, 2, 0.0f, 0, 0, 1396, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -3, 2, 0.0f, 0, 0, 1276, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -4, 2, 0.0f, 0, 0, 1285, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -5, 2, 0.0f, 0, 0, 1237, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 0x10, -6, 16, 0.0f, 0, 1, 1355, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -7, 16, 0.0f, 0, 2, 1374, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -8, 16, 0.0f, 0, 3, 1347, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, -9, 16, 0.0f, 0, 4, 1366, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 0x10, 337, 1, 0.0f, 0, 0, 1278, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 337, 1, 0.0f, 0, 0, 1280, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 337, 1, 0.0f, 0, 0, 1230, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 337, 1, 0.0f, 0, 0, 1234, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 337, 1, 0.0f, 0, 0, 1262, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 0x10, 337, 1, 0.0f, 0, 0, 1260, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
    { 1, 337, 1, 0.0f, 0, 5, 1249, 0.0f, 0.0f, 0.0f, 0.47f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1144, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1815, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1790, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -1, 2, 0.0f, 0, 0, 1258, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1143, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1817, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1316, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -2, 2, 0.0f, 0, 0, 1359, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1166, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1516, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1300, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1048, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -3, 2, 0.0f, 0, 0, 1770, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -4, 2, 0.0f, 0, 0, 1462, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -4, 2, 0.0f, 0, 0, 1222, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -5, 2, 0.0f, 0, 0, 1539, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -5, 2, 0.0f, 0, 0, 1340, 0.0f, 0.0f, 90.0f, 0.15f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1588, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1487, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1466, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1022, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1812, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1231, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1192, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -30, 4, 0.5f, 0, 0, 1378, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -32, 8, 0.6f, 0, 0, 1101, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -32, 8, 0.6f, 0, 0, 1249, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
    { 8, -6, 16, 0.0f, 0, 1, 1237, 0.0f, 0.0f, 0.0f, 0.15f, 0 },
};

/**
 * The 70 spawn points of the Launch level in arcade mode.
 *
 * @behavior `lvGetRandomPad` chooses among them by `mask`, after `lvLevelSetPadNumbers` resolves `padnum`. It is the
 *     `extrefs` array of `setup_launch_arcade`.
 */
LvSetupExtref launch_spawns_arcade[70] = {
    /* kind, extref, mask, padnum */
    { 5, 1794, 3, 0 },
    { 5, 1248, 3, 0 },
    { 5, 1229, 3, 0 },
    { 5, 1269, 3, 0 },
    { 5, 1291, 3, 0 },
    { 5, 1352, 3, 0 },
    { 5, 1371, 3, 0 },
    { 5, 1067, 3, 0 },
    { 5, 1276, 3, 0 },
    { 5, 1285, 3, 0 },
    { 5, 1235, 3, 0 },
    { 5, 1818, 3, 0 },
    { 5, 1819, 3, 0 },
    { 5, 1253, 3, 0 },
    { 7, 1259, 7, 0 },
    { 7, 1261, 7, 0 },
    { 7, 1256, 7, 0 },
    { 7, 1253, 7, 0 },
    { 7, 1248, 5, 0 },
    { 7, 1789, 11, 0 },
    { 7, 1791, 11, 0 },
    { 7, 1794, 11, 0 },
    { 7, 1792, 11, 0 },
    { 7, 1796, 11, 0 },
    { 7, 1352, 19, 0 },
    { 7, 1371, 19, 0 },
    { 7, 1823, 19, 0 },
    { 7, 1822, 19, 0 },
    { 7, 1338, 19, 0 },
    { 7, 1234, 35, 0 },
    { 7, 1235, 35, 0 },
    { 7, 1225, 35, 0 },
    { 7, 1229, 35, 0 },
    { 7, 1827, 35, 0 },
    { 0x10, 1833, 7, 0 },
    { 0x10, 1834, 7, 0 },
    { 0x10, 1846, 7, 0 },
    { 0x10, 1845, 7, 0 },
    { 0x10, 1842, 7, 0 },
    { 0x10, 1839, 11, 0 },
    { 0x10, 1840, 11, 0 },
    { 0x10, 1841, 11, 0 },
    { 0x10, 1843, 11, 0 },
    { 0x10, 1844, 11, 0 },
    { 0x10, 1835, 19, 0 },
    { 0x10, 1836, 19, 0 },
    { 0x10, 1850, 19, 0 },
    { 0x10, 1849, 19, 0 },
    { 0x10, 1823, 19, 0 },
    { 0x10, 1837, 35, 0 },
    { 0x10, 1838, 35, 0 },
    { 0x10, 1822, 35, 0 },
    { 0x10, 1847, 35, 0 },
    { 0x10, 1848, 35, 0 },
    { 8, 1095, 5, 0 },
    { 8, 1098, 5, 0 },
    { 8, 1167, 5, 0 },
    { 8, 1133, 7, 0 },
    { 8, 1106, 7, 0 },
    { 8, 1175, 7, 0 },
    { 8, 1173, 7, 0 },
    { 8, 1142, 5, 0 },
    { 8, 1248, 11, 0 },
    { 8, 1279, 11, 0 },
    { 8, 1454, 11, 0 },
    { 8, 1544, 11, 0 },
    { 8, 1229, 11, 0 },
    { 8, 1344, 11, 0 },
    { 8, 1371, 11, 0 },
    { 8, 1057, 11, 0 },
};

/**
 * The 2 vehicles of the Launch level in arcade mode.
 *
 * @behavior `lvLevelSetup` passes the prop number and the six arguments to `carPropNew`; `args[1]` is the path of
 *     the vehicle. It is the `d` array of `setup_launch_arcade`.
 */
LvPreD launch_cars_arcade[2] = {
    /* flags, prop, { args } */
    { 8, 311, { 1, (int)taxi_fast_route, 11, 0, 0, 0 } },
    { 8, 311, { 1, (int)taxi_slow_route, 22, 0, 0, 0 } },
};

/**
 * No simple objects of the Launch level in arcade mode.
 *
 * @behavior `lvLevelSetupPreload` queues the models and `lvLevelSetup` creates each entry whose create flags match
 *     through `setupProp`. No setup table of this file points to it.
 */
LvPreA launch_props_arcade[0] __attribute__((section(".data"))) = {};

/**
 * A patrol path of the Launch level: 56 pad references, then the end marker -1.
 *
 * @behavior A character on the path walks the pads in order and starts over at -1. `pads` of
 *     `launch_patrolroutes_arcade` point to it.
 */
static int launch_patrol_esc[57] = {
    1002, 1154, 1155, 1806, 1142, 1076, 1087, 1090, 1092, 1722, 1602, 1599, 1725, 1478, 1013, 1014, 1747, 1017, 1742,
    1754, 1019, 1020, 1024, 1025, 1026, 1030, 1031, 1779, 1035, 1036, 1045, 1049, 1060, 1059, 1067, 1068, 1069, 1072,
    1070, 1071, 1179, 1184, 1196, 1327, 1330, 1326, 1325, 1203, 1263, 1264, 1260, 1250, 1246, 1242, 1241, 1237, -1,
};

/**
 * The one patrol path of the Launch level in arcade mode.
 *
 * @behavior Each entry names a pad list and its size in bytes. The enemy code follows the list and never reads the
 *     size. It is the `paths` array of `setup_launch_arcade`.
 */
PatrolPath launch_patrolroutes_arcade[1] __attribute__((section(".data"))) = {
    /* pads, padCount */
    { launch_patrol_esc, sizeof(launch_patrol_esc) },
};

/**
 * The AI event handlers of the Launch level in arcade mode.
 *
 * @behavior The enemy code calls one of the handlers per tick, in rotation. It is the `handlers` array of
 *     `setup_launch_arcade`.
 */
void (*launch_AIHandlers_arcade[0])(void) __attribute__((section(".data"))) = {};

/**
 * The level setup table of the Launch level in arcade mode.
 *
 * @behavior `lvGetARCADESetup` returns it for level 27. `lvLevelSetupPreload` queues the models it names and
 *     `lvLevelSetup` creates the level from its arrays.
 */
LvPreSetup setup_launch_arcade = {
    .modeMask = 31,
    .gunpreset = 8,
    .props = launch_pickups_arcade,
    .numprops = 77,
    .c = launch_standard_doors,
    .numc = 8,
    .extrefs = launch_spawns_arcade,
    .numextrefs = 70,
    .paths = launch_patrolroutes_arcade,
    .numpaths = 1,
    .handlers = launch_AIHandlers_arcade,
    .d = launch_cars_arcade,
    .numd = 2,
    .f = launch_standard_props,
    .numf = 1,
    .fx = launch_fx,
};
