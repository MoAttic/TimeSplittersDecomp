/* TimeSplitters (USA) v2.00, lv/setup_tech.c. */
#include "../../include/lvsetup_layout.h"

/**
 * Empty pickup array of the arcade setup of the Tech level.
 *
 * @behavior Holds no entries. `setup_tech_arcade` points to it.
 */
LvPreB tech_pickups_arcade[0] __attribute__((section(".data"))) = {};

/**
 * Empty spawn point array of the arcade setup of the Tech level.
 *
 * @behavior Holds no entries. `setup_tech_arcade` points to it.
 */
LvSetupExtref tech_spawns_arcade[0] __attribute__((section(".data"))) = {};

/**
 * The arcade level setup table of the Tech level.
 *
 * @behavior `lvGetARCADESetup` hands out the table. Weapon set preset 6; every array is empty.
 */
LvPreSetup setup_tech_arcade = {
    .modeMask = 0x4,
    .gunpreset = 6,
    .props = tech_pickups_arcade,
    .extrefs = tech_spawns_arcade,
};
