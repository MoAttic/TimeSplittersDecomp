/* TimeSplitters (USA) v2.00, bg/tiles.c. */
#include "../../include/mm_types.h"
#include "../../include/mm_objs_layout.h"
#include "../../include/mm_dialogs_layout.h"
#include "../../include/pad.h"

/** Heading in degrees of each quarter turn of a placed tile. */
float tilerotang[4] = { 0.0f, 90.0f, 180.0f, 270.0f };

/** Rotation about the vertical axis for each quarter turn of a placed tile. */
float tilerotmtx[4][4][4] = {
	{
		{ 1.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f },
	},
	{
		{ 0.0f, 0.0f, 1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ -1.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f },
	},
	{
		{ -1.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f },
	},
	{
		{ 0.0f, 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ 1.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f },
	},
};

/* Retail keeps the single level grids of 8 bytes or less in .data, which -G8 would otherwise put in .sdata. */

/** Wall cells of the corridor double tile, 1 by 2 cells over 1 level. */
unsigned char tile1_1_data[2] __attribute__((section(".data"))) = {
	0x01,
	0x04,
};

/** Wall cells of the corner1 tile, 1 by 1 cells over 1 level. */
unsigned char tile1_2_data[1] __attribute__((section(".data"))) = {
	0x03,
};

/** Wall cells of the corridor single tile, 1 by 1 cells over 1 level. */
unsigned char tile1_3_data[1] __attribute__((section(".data"))) = {
	0x05,
};

/** Wall cells of the room1 tile, 2 by 2 cells over 1 level. */
unsigned char tile1_4_data[4] __attribute__((section(".data"))) = {
	0x08, 0x01,
	0x04, 0x02,
};

/** Wall cells of the tjunc tile, 2 by 3 cells over 1 level. */
unsigned char tile1_5_data[6] __attribute__((section(".data"))) = {
	0x01, 0x00,
	0x10, 0x02,
	0x04, 0x00,
};

/** Wall cells of the stair1 tile, 2 by 2 cells over 2 levels. */
unsigned char tile1_6_data[8] = {
	/* level 0 */
	0x08, 0x10,
	0x04, 0x10,
	/* level 1 */
	0x08, 0x10,
	0x04, 0x10,
};

/** Wall cells of the balcony1 tile, 2 by 3 cells over 2 levels. */
unsigned char tile1_7_data[12] = {
	/* level 0 */
	0x01, 0x10,
	0x08, 0x10,
	0x04, 0x02,
	/* level 1 */
	0x01, 0x10,
	0x08, 0x10,
	0x04, 0x02,
};

/** Wall cells of the room box1 tile, 2 by 2 cells over 1 level. */
unsigned char tile1_8_data[4] __attribute__((section(".data"))) = {
	0x08, 0x10,
	0x10, 0x04,
};

/** Wall cells of the launch bay tile, 3 by 2 cells over 2 levels. */
unsigned char tile1_9_data[12] = {
	/* level 0 */
	0x08, 0x10, 0x01,
	0x04, 0x10, 0x02,
	/* level 1 */
	0x08, 0x10, 0x01,
	0x04, 0x10, 0x02,
};

/** Wall cells of the tjunc small tile, 1 by 1 cells over 1 level. */
unsigned char tile1_10_data[1] __attribute__((section(".data"))) = {
	0x0d,
};

/** Wall cells of the room cross tile, 2 by 2 cells over 2 levels. */
unsigned char tile1_11_data[8] = {
	/* level 0 */
	0x08, 0x10,
	0x10, 0x02,
	/* level 1 */
	0x10, 0x01,
	0x08, 0x10,
};

/** Wall cells of the large dbl1 tile, 3 by 3 cells over 2 levels. */
unsigned char tile1_12_data[18] = {
	/* level 0 */
	0x08, 0x10, 0x03,
	0x08, 0x10, 0x02,
	0x0c, 0x10, 0x02,
	/* level 1 */
	0x08, 0x10, 0x02,
	0x08, 0x10, 0x02,
	0x08, 0x10, 0x02,
};

/** Wall cells of the large dbl1 corner tile, 3 by 3 cells over 2 levels. */
unsigned char tile1_13_data[18] = {
	/* level 0 */
	0x09, 0x01, 0x03,
	0x08, 0x10, 0x10,
	0x0c, 0x10, 0x10,
	/* level 1 */
	0x09, 0x01, 0x01,
	0x08, 0x10, 0x10,
	0x08, 0x10, 0x10,
};

/** Wall cells of the large dbl1 cross tile, 3 by 3 cells over 2 levels. */
unsigned char tile1_14_data[18] = {
	/* level 0 */
	0x09, 0x01, 0x03,
	0x08, 0x10, 0x02,
	0x0c, 0x04, 0x06,
	/* level 1 */
	0x09, 0x01, 0x03,
	0x08, 0x10, 0x02,
	0x0c, 0x04, 0x06,
};

/** Wall cells of the corridor stair tile, 1 by 2 cells over 2 levels. */
unsigned char tile1_15_data[4] = {
	/* level 0 */
	0x01,
	0x04,
	/* level 1 */
	0x01,
	0x04,
};

/** Wall cells of the base1 tile, 3 by 3 cells over 2 levels. */
unsigned char tile1_16_data[18] = {
	/* level 0 */
	0x08, 0x10, 0x01,
	0x10, 0x10, 0x10,
	0x10, 0x10, 0x10,
	/* level 1 */
	0x10, 0x10, 0x10,
	0x10, 0x10, 0x10,
	0x10, 0x10, 0x10,
};

/** Wall cells of the massive1 tile, 9 by 9 cells over 3 levels. */
unsigned char tile1_17_data[243] = {
	/* level 0 */
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x08, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x02,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	/* level 1 */
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	/* level 2 */
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
	0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
};

/** Wall cells of the open small tile, 1 by 1 cells over 1 level. */
unsigned char tile1_18_data[1] __attribute__((section(".data"))) = {
	0x0f,
};

/** Wall cells of the adapter tile, 3 by 1 cells over 1 level. */
unsigned char tile1_19_data[3] __attribute__((section(".data"))) = {
	0x04, 0x05, 0x04,
};

/** Wall cells of the large dbl1 ring tile, 3 by 3 cells over 2 levels. */
unsigned char tile1_20_data[18] = {
	/* level 0 */
	0x09, 0x01, 0x03,
	0x08, 0x10, 0x02,
	0x0c, 0x04, 0x06,
	/* level 1 */
	0x09, 0x01, 0x03,
	0x08, 0x10, 0x02,
	0x0c, 0x04, 0x06,
};

/** Wall cells of the cross tile, 3 by 3 cells over 1 level. */
unsigned char tile1_21_data[9] = {
	0x10, 0x01, 0x10,
	0x08, 0x10, 0x02,
	0x10, 0x04, 0x10,
};

/** Plug pads of the corner1 tile: pad number inside the tile and door bits. */
Plug corner1_plugpads[3] = {
	{ 1002, 0x01 },
	{ 1003, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the corridor double tile: pad number inside the tile and door bits. */
Plug corridor_double_plugpads[3] = {
	{ 1002, 0x01 },
	{ 1001, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the corridor single tile: pad number inside the tile and door bits. */
Plug corridor_single_plugpads[3] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the room1 tile: pad number inside the tile and door bits. */
Plug room1_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1002, 0x08 },
	{ 1003, 0x04 },
	{ 1004, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the tjunc tile: pad number inside the tile and door bits. */
Plug tjunc_plugpads[4] = {
	{ 1001, 0x01 },
	{ 1002, 0x04 },
	{ 1003, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the stair1 tile: pad number inside the tile and door bits. */
Plug stair1_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 1013, 0x04 },
	{ 1012, 0x08 },
	{ 0, 0x00 },
};

/** Plug pads of the balcony1 tile: pad number inside the tile and door bits. */
Plug balcony1_plugpads[8] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 1003, 0x04 },
	{ 1004, 0x08 },
	{ 1005, 0x10 },
	{ 1006, 0x20 },
	{ 1007, 0x40 },
	{ 0, 0x00 },
};

/** Plug pads of the room box1 tile: pad number inside the tile and door bits. */
Plug room_box1_plugpads[3] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the launch bay tile: pad number inside the tile and door bits. */
Plug launch_bay_plugpads[9] = {
	{ 1001, 0x02 },
	{ 1002, 0x01 },
	{ 1003, 0x08 },
	{ 1004, 0x04 },
	{ 1013, 0x10 },
	{ 1012, 0x20 },
	{ 1014, 0x80 },
	{ 1011, 0x40 },
	{ 0, 0x00 },
};

/** Plug pads of the tjunc small tile: pad number inside the tile and door bits. */
Plug tjunc_small_plugpads[4] = {
	{ 1001, 0x01 },
	{ 1002, 0x04 },
	{ 1003, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the room cross tile: pad number inside the tile and door bits. */
Plug room_cross_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 1010, 0x04 },
	{ 1011, 0x08 },
	{ 0, 0x00 },
};

/** Plug pads of the large dbl1 tile: pad number inside the tile and door bits. */
Plug large_dbl1_plugpads[11] = {
	{ 1001, 0x01 },
	{ 1002, 0x08 },
	{ 1008, 0x02 },
	{ 1007, 0x02 },
	{ 1006, 0x02 },
	{ 1003, 0x04 },
	{ 1004, 0x04 },
	{ 1005, 0x04 },
	{ 1009, 0x10 },
	{ 1010, 0x20 },
	{ 0, 0x00 },
};

/** Plug pads of the large dbl1 corner tile: pad number inside the tile and door bits. */
Plug large_dbl1_corner_plugpads[11] = {
	{ 1001, 0x01 },
	{ 1002, 0x01 },
	{ 1003, 0x01 },
	{ 1007, 0x04 },
	{ 1004, 0x02 },
	{ 1005, 0x02 },
	{ 1006, 0x02 },
	{ 1008, 0x08 },
	{ 1009, 0x10 },
	{ 1010, 0x20 },
	{ 0, 0x00 },
};

/** Plug pads of the large dbl1 cross tile: pad number inside the tile and door bits. */
Plug large_dbl1_cross_plugpads[17] = {
	{ 1001, 0x01 },
	{ 1002, 0x01 },
	{ 1003, 0x01 },
	{ 1010, 0x04 },
	{ 1011, 0x04 },
	{ 1012, 0x04 },
	{ 1004, 0x08 },
	{ 1005, 0x08 },
	{ 1006, 0x08 },
	{ 1007, 0x02 },
	{ 1008, 0x02 },
	{ 1009, 0x02 },
	{ 1018, 0x40 },
	{ 1019, 0x20 },
	{ 1020, 0x80 },
	{ 1021, 0x10 },
	{ 0, 0x00 },
};

/** Plug pads of the corridor stair tile: pad number inside the tile and door bits. */
Plug corridor_stair_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 1004, 0x04 },
	{ 1003, 0x08 },
	{ 0, 0x00 },
};

/** Plug pads of the base1 tile: pad number inside the tile and door bits. */
Plug base1_plugpads[3] = {
	{ 1006, 0x02 },
	{ 1003, 0x01 },
	{ 0, 0x00 },
};

/** Plug pads of the massive1 tile: pad number inside the tile and door bits. */
Plug massive1_plugpads[3] = {
	{ 1001, 0x01 },
	{ 1002, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the open small tile: pad number inside the tile and door bits. */
Plug open_small_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1002, 0x04 },
	{ 1003, 0x02 },
	{ 1007, 0x08 },
	{ 0, 0x00 },
};

/** Plug pads of the adapter tile: pad number inside the tile and door bits. */
Plug adapter_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1008, 0x02 },
	{ 1002, 0x02 },
	{ 1009, 0x02 },
	{ 0, 0x00 },
};

/** Plug pads of the large dbl1 ring tile: pad number inside the tile and door bits. */
Plug large_dbl1_ring_plugpads[25] = {
	{ 1001, 0x01 },
	{ 1002, 0x01 },
	{ 1003, 0x01 },
	{ 1018, 0x40 },
	{ 1013, 0x40 },
	{ 1014, 0x40 },
	{ 1010, 0x04 },
	{ 1011, 0x04 },
	{ 1012, 0x04 },
	{ 1015, 0x20 },
	{ 1019, 0x20 },
	{ 1016, 0x20 },
	{ 1004, 0x08 },
	{ 1005, 0x08 },
	{ 1006, 0x08 },
	{ 1022, 0x80 },
	{ 1020, 0x80 },
	{ 1023, 0x80 },
	{ 1007, 0x02 },
	{ 1008, 0x02 },
	{ 1009, 0x02 },
	{ 1021, 0x10 },
	{ 1024, 0x10 },
	{ 1025, 0x10 },
	{ 0, 0x00 },
};

/** Plug pads of the cross tile: pad number inside the tile and door bits. */
Plug cross_plugpads[5] = {
	{ 1001, 0x01 },
	{ 1002, 0x04 },
	{ 1003, 0x02 },
	{ 1004, 0x08 },
	{ 0, 0x00 },
};

/** Plug pad list of each tile of tileset1. */
Plug *tileplugpads[21] = {
	corridor_double_plugpads,
	corner1_plugpads,
	corridor_single_plugpads,
	room1_plugpads,
	tjunc_plugpads,
	stair1_plugpads,
	balcony1_plugpads,
	room_box1_plugpads,
	launch_bay_plugpads,
	tjunc_small_plugpads,
	room_cross_plugpads,
	large_dbl1_plugpads,
	large_dbl1_corner_plugpads,
	large_dbl1_cross_plugpads,
	corridor_stair_plugpads,
	base1_plugpads,
	massive1_plugpads,
	open_small_plugpads,
	adapter_plugpads,
	large_dbl1_ring_plugpads,
	cross_plugpads,
};

/**
 * The built in map maker tiles: footprint, level count, cell data, placement cost and doorways.
 * @behavior Each entry gives only its first level; mmLoadTiles points the upper levels into the same cell array and
 * builds the three rotations.
 */
TileDef tileset1[21] = {
	/* 0: corridor double */
	{ 1, 2, 1, { tile1_1_data }, 42, 2, {
		{ 1, 0, 0, 0, 1 },
		{ 3, 0, 2, 0, 1 },
	}, 0 },
	/* 1: corner1 */
	{ 1, 1, 1, { tile1_2_data }, 28, 2, {
		{ 1, 0, 0, 0, 1 },
		{ 2, 1, 0, 0, 1 },
	}, 0 },
	/* 2: corridor single */
	{ 1, 1, 1, { tile1_3_data }, 40, 2, {
		{ 1, 0, 0, 0, 1 },
		{ 3, 0, 1, 0, 1 },
	}, 0 },
	/* 3: room1 */
	{ 2, 2, 1, { tile1_4_data }, 61, 4, {
		{ 1, 1, 0, 0, 1 },
		{ 2, 2, 1, 0, 1 },
		{ 3, 0, 2, 0, 1 },
		{ 4, 0, 0, 0, 1 },
	}, 0 },
	/* 4: tjunc */
	{ 2, 3, 1, { tile1_5_data }, 100, 3, {
		{ 1, 0, 0, 0, 1 },
		{ 3, 0, 3, 0, 1 },
		{ 2, 2, 1, 0, 1 },
	}, 0 },
	/* 5: stair1 */
	{ 2, 2, 2, { tile1_6_data }, 69, 4, {
		{ 3, 0, 2, 0, 1 },
		{ 4, 0, 0, 0, 1 },
		{ 3, 0, 2, 1, 1 },
		{ 4, 0, 0, 1, 1 },
	}, 0 },
	/* 6: balcony1 */
	{ 2, 3, 2, { tile1_7_data }, 95, 8, {
		{ 3, 0, 3, 0, 1 },
		{ 4, 0, 1, 0, 1 },
		{ 1, 0, 0, 0, 1 },
		{ 2, 2, 2, 0, 1 },
		{ 3, 0, 3, 1, 1 },
		{ 4, 0, 1, 1, 1 },
		{ 1, 0, 0, 1, 1 },
		{ 2, 2, 2, 1, 1 },
	}, 0 },
	/* 7: room box1 */
	{ 2, 2, 1, { tile1_8_data }, 50, 2, {
		{ 4, 0, 0, 0, 1 },
		{ 3, 1, 2, 0, 1 },
	}, 0 },
	/* 8: launch bay */
	{ 3, 2, 2, { tile1_9_data }, 113, 8, {
		{ 4, 0, 0, 0, 1 },
		{ 1, 2, 0, 0, 1 },
		{ 2, 3, 1, 0, 1 },
		{ 3, 0, 2, 0, 1 },
		{ 4, 0, 0, 1, 1 },
		{ 1, 2, 0, 1, 1 },
		{ 2, 3, 1, 1, 1 },
		{ 3, 0, 2, 1, 1 },
	}, 0 },
	/* 9: tjunc small */
	{ 1, 1, 1, { tile1_10_data }, 33, 3, {
		{ 1, 0, 0, 0, 1 },
		{ 3, 0, 1, 0, 1 },
		{ 4, 0, 0, 0, 1 },
	}, 0 },
	/* 10: room cross */
	{ 2, 2, 2, { tile1_11_data }, 66, 4, {
		{ 4, 0, 0, 0, 1 },
		{ 2, 2, 1, 0, 1 },
		{ 1, 1, 0, 1, 1 },
		{ 4, 0, 1, 1, 1 },
	}, 0 },
	/* 11: large dbl1 */
	{ 3, 3, 2, { tile1_12_data }, 125, 6, {
		{ 1, 2, 0, 0, 1 },
		{ 4, 0, 0, 0, 3 },
		{ 2, 3, 0, 0, 3 },
		{ 3, 0, 3, 0, 1 },
		{ 4, 0, 0, 1, 3 },
		{ 2, 3, 0, 1, 3 },
	}, 0 },
	/* 12: large dbl1 corner */
	{ 3, 3, 2, { tile1_13_data }, 117, 6, {
		{ 1, 0, 0, 0, 3 },
		{ 4, 0, 0, 0, 3 },
		{ 2, 3, 0, 0, 1 },
		{ 3, 0, 3, 0, 1 },
		{ 4, 0, 0, 1, 3 },
		{ 1, 0, 0, 1, 3 },
	}, 0 },
	/* 13: large dbl1 cross */
	{ 3, 3, 2, { tile1_14_data }, 156, 8, {
		{ 1, 0, 0, 0, 3 },
		{ 4, 0, 0, 0, 3 },
		{ 2, 3, 0, 0, 3 },
		{ 3, 0, 3, 0, 3 },
		{ 4, 0, 0, 1, 3 },
		{ 2, 3, 0, 1, 3 },
		{ 1, 0, 0, 1, 3 },
		{ 3, 0, 3, 1, 3 },
	}, 0 },
	/* 14: corridor stair */
	{ 1, 2, 2, { tile1_15_data }, 50, 4, {
		{ 1, 0, 0, 0, 1 },
		{ 3, 0, 2, 0, 1 },
		{ 1, 0, 0, 1, 1 },
		{ 3, 0, 2, 1, 1 },
	}, 0 },
	/* 15: base1 */
	{ 3, 3, 2, { tile1_16_data }, 97, 2, {
		{ 1, 2, 0, 0, 1 },
		{ 4, 0, 0, 0, 1 },
	}, 0 },
	/* 16: massive1 */
	{ 9, 9, 3, { tile1_17_data }, 650, 2, {
		{ 4, 0, 6, 0, 1 },
		{ 2, 9, 6, 0, 1 },
	}, 0 },
	/* 17: open small */
	{ 1, 1, 1, { tile1_18_data }, 36, 4, {
		{ 1, 0, 0, 0, 1 },
		{ 3, 0, 1, 0, 1 },
		{ 4, 0, 0, 0, 1 },
		{ 2, 1, 0, 0, 1 },
	}, 0 },
	/* 18: adapter */
	{ 3, 1, 1, { tile1_19_data }, 25, 2, {
		{ 1, 1, 0, 0, 1 },
		{ 3, 0, 1, 0, 3 },
	}, 0 },
	/* 19: large dbl1 ring */
	{ 3, 3, 2, { tile1_20_data }, 146, 8, {
		{ 1, 0, 0, 0, 3 },
		{ 4, 0, 0, 0, 3 },
		{ 2, 3, 0, 0, 3 },
		{ 3, 0, 3, 0, 3 },
		{ 4, 0, 0, 1, 3 },
		{ 2, 3, 0, 1, 3 },
		{ 1, 0, 0, 1, 3 },
		{ 3, 0, 3, 1, 3 },
	}, 0 },
	/* 20: cross */
	{ 3, 3, 1, { tile1_21_data }, 150, 4, {
		{ 1, 1, 0, 0, 1 },
		{ 3, 1, 3, 0, 1 },
		{ 2, 3, 1, 0, 1 },
		{ 4, 0, 1, 0, 1 },
	}, 0 },
};

/** Light types the map maker offers: display name and type code. */
LightType lighttypes[11] = {
#ifdef VERSION_US_1_1
	{ "On", 0 },
	{ "Off", 1 },
	{ "Flickering, slow", 4 },
	{ "Flickering, medium", 5 },
	{ "Flickering, fast", 6 },
	{ "Switching, slow", 8 },
	{ "Switching, medium", 9 },
	{ "Switching, fast", 10 },
	{ "Pulsing, slow", 12 },
	{ "Pulsing, medium", 13 },
	{ "Pulsing, fast", 14 },
#else
	{ 1, 0 },
	{ 2, 1 },
	{ 3, 4 },
	{ 4, 5 },
	{ 5, 6 },
	{ 6, 8 },
	{ 7, 9 },
	{ 8, 10 },
	{ 9, 12 },
	{ 10, 13 },
	{ 11, 14 },
#endif
};

/** Most items of each item group a map may hold. */
int itemgrouplimits[10] = { 44, 1, 1, 1, 1, 32, 16, 16, 1, 16 };

/**
 * Placeable item types of the map maker: name, limit group, editor map colour and prop number.
 * @behavior A negative prop number is a placeholder that lvGetPropNum resolves.
 */
ZtItemDef itemdefs[20] = {
#ifdef VERSION_US_1_1
	{ "Start All", 0, 0x3f7f3f80, -1 },
	{ "Start Team RED", 0, 0x3f7f3f80, -1 },
	{ "Start Team BLUE", 0, 0x3f7f3f80, -1 },
	{ "Start Team YELLOW", 0, 0x3f7f3f80, -1 },
	{ "Start Team GREEN", 0, 0x3f7f3f80, -1 },
	{ "Bag Base RED", 1, 0x7f7f3f80, -6 },
	{ "Bag Base BLUE", 2, 0x7f7f3f80, -7 },
	{ "Bag Base YELLOW", 3, 0x7f7f3f80, -8 },
	{ "Bag Base GREEN", 4, 0x7f7f3f80, -9 },
	{ "Pickup Gun 1", 5, 0x3f7f7f80, -1 },
	{ "Pickup Gun 2", 5, 0x3f7f7f80, -2 },
	{ "Pickup Gun 3", 5, 0x3f7f7f80, -3 },
	{ "Pickup Gun 4", 5, 0x3f7f7f80, -4 },
	{ "Pickup Gun 5", 5, 0x3f7f7f80, -5 },
	{ "Bag (BagTag)", 8, 0x70503080, -34 },
	{ "Bag (KnockOut)", 9, 0x70503080, -34 },
	{ "Health Lo", 6, 0x7f3f3f80, -30 },
	{ "Health Hi", 6, 0x7f3f3f80, -31 },
	{ "Armor Lo", 7, 0x7f3f3f80, -32 },
	{ "Armor Hi", 7, 0x7f3f3f80, -33 },
#else
	{ 12, 0, 0x3f7f3f80, -1 },
	{ 13, 0, 0x3f7f3f80, -1 },
	{ 14, 0, 0x3f7f3f80, -1 },
	{ 15, 0, 0x3f7f3f80, -1 },
	{ 16, 0, 0x3f7f3f80, -1 },
	{ 17, 1, 0x7f7f3f80, -6 },
	{ 18, 2, 0x7f7f3f80, -7 },
	{ 19, 3, 0x7f7f3f80, -8 },
	{ 20, 4, 0x7f7f3f80, -9 },
	{ 21, 5, 0x3f7f7f80, -1 },
	{ 22, 5, 0x3f7f7f80, -2 },
	{ 23, 5, 0x3f7f7f80, -3 },
	{ 24, 5, 0x3f7f7f80, -4 },
	{ 25, 5, 0x3f7f7f80, -5 },
	{ 26, 8, 0x70503080, -34 },
	{ 27, 9, 0x70503080, -34 },
	{ 28, 6, 0x7f3f3f80, -30 },
	{ 29, 6, 0x7f3f3f80, -31 },
	{ 30, 7, 0x7f3f3f80, -32 },
	{ 31, 7, 0x7f3f3f80, -33 },
#endif
};

/** Geometry file name of each tile, filled when the tile files are preloaded. */
char tilefilenames[21][64] = { "" };

/** Pad file name of each tile, filled when the tile files are preloaded. */
char tilepadfilenames[21][64] = { "" };

/** Loaded pad file of each tile. */
PadBlock *tilepaddata[21] = { 0 };
