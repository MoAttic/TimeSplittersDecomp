#ifndef MM_OBJS_LAYOUT_H
#define MM_OBJS_LAYOUT_H

/**
 * Map editor object code's view of a tile definition, exposing its build cost and next rotation.
 * @behavior The records are the TileCell entries of the tiles table, so this overlays the same memory. mmNewTile reads
 * the cost and follows link three times to collect the four rotations.
 * @hazard link is null until mmMakeTileRotations has built the rotation chain; mmNewTile dereferences it unchecked.
 */
typedef struct TileDef {
	/** Unaccessed bytes covering the dimensions and the first three level row pointers of TileCell. */
	int pad[6];
	/**
	 * Map cost of one placement. It occupies the fourth level row slot of TileCell (byte offset 24), which the built in
	 * tile data fills with the cost.
	 */
	int cost;
	/** Unaccessed bytes covering the door count and door slots of TileCell. */
	int pad2[21];
	/** The next quarter turn rotation of the tile (the rot member of TileCell). */
	struct TileDef *link;
} TileDef;

/**
 * Definition of one kind of map editor item: its display name and limit group.
 * @behavior An entry of the static itemdefs table, indexed by item type. The object code only reads it; other modules
 * view the same 16 byte records through their own structs.
 * @note The first word differs by build: a name pointer in US 1.1, a language string index otherwise.
 */
typedef struct {
#ifdef VERSION_US_1_1
	/** US 1.1 only: the group's display name string, returned by mmItemGroupName. */
	char *name;
#else
	/** Other builds: index into the current language string table. */
	short name_id;
	/** Upper half of the first word in builds that use name_id. Not accessed. */
	short pad;
#endif
	/** Item group; indexes the per group counters filled by mmItemGroupCount. */
	int group;
	/**
	 * Not accessed through this type. Other views read the first word as the item's map dot colour and the second as its
	 * prop number.
	 */
	int pad2[2];
} ObjItemRec;

/**
 * One item placed on a map editor tile, kept in a singly linked list per object.
 * @behavior Allocated from the fixed pool itemspool (258 entries) by mmAllocItem and returned by mmFreeItem; the owning
 * MMObj holds the list head. Free entries are chained through next on the free list.
 * @hazard mmFreeItem puts the item on the free list even when it was not found on the given object, so an item MUST NOT
 * be freed twice.
 */
typedef struct MMItem {
	/** Item pad type within the tile, matched against the tile's pad data to find the position; 0xffff when unset. */
	unsigned short slot;
	/** Index into itemdefs; 0xffff when unset. */
	unsigned short type;
	/** Next item of the same object, or next free item. */
	struct MMItem *next;
} MMItem;

/**
 * One object of a map editor map, in practice a placed tile with its items.
 * @behavior Allocated zeroed from the 1024 entry objects pool by mmAllocObject, linked into mapobjects by
 * mmPlaceObject, and returned to the free list by mmFreeSingleObject, which also frees the items of a tile. The record
 * is 60 bytes.
 * @note mm_main.c and mm_draw.c view the same records through MmObj and FbObj, whose names differ: z here is the floor
 * level and y is the second plan axis.
 * @hazard mmNewTile does not check mmAllocObject for a null result and writes through it.
 */
typedef struct MMObj {
	/** 1 for a tile; a freshly allocated object holds 0. */
	/**
	 * Kind tag of a map editor object; only the tile kind is defined.
	 * @behavior mmNewTile stores it, and cost, counting and freeing code test it to decide whether the object carries
	 * items.
	 */
	enum {
        /** 1, a placed tile that may own items. */
        TileType = 1
    } type;
	/** Bit 0 marks the object as selected by the editor's lasso. */
	int flags;
	/** Map cost of the object, excluding its items. */
	int cost;
	/** Plan position on the first axis in fixed point, 2 to the power 21 units per cell. */
	int x;
	/** Plan position on the second axis, in the same fixed point units as x. */
	int y;
	/** Floor level of the tile. */
	int z;
	/** Quarter turn orientation, 0 to 3. */
	int rot;
	/**
	 * Overlaid by the tile light settings: byte 0 is the light type and byte 1 the light phase, written by mmSetTileLight.
	 */
	int unk1c;
	/** Despite the name, the packed light colour of the tile, written by mmSetTileLight (default 0x7f7f7f80). */
	int nameId;
	/** Tile definition for rotation 0. */
	void *tile;
	/** Tile definition for rotation 1. */
	void *linkA;
	/** Tile definition for rotation 2. */
	void *linkB;
	/** Tile definition for rotation 3. */
	void *linkC;
	/** Head of the object's MMItem list; the items are owned by the object. */
	MMItem *items;
	/** Next object in the placed, carried or free list. */
	struct MMObj *next;
} MMObj;

#endif
