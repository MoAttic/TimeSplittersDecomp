#include "../../include/mm_objs_layout.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_objs.c. */
typedef struct MMItem {
	unsigned short unk00;
	unsigned short type;
	struct MMItem *next;
} MMItem;

typedef struct MMObj {
	enum { TileType = 1 } type;
	int unk04;
	int cost;
	int x;
	int y;
	int z;
	int rot;
	int unk1c;
	int unk20;
	void *tile;
	void *unk28;
	void *unk2c;
	void *unk30;
	MMItem *items;
	struct MMObj *next;
} MMObj;

extern void *memset(void *s, int c, unsigned int n);

extern TileDef *tiles[];
extern ItemDef itemdefs[];

#ifdef VERSION_US_2_0
static const unsigned int sdata_pad[5] __attribute__((section(".sdata"))) = {
	0x00000000, 0x63697242, 0x0000006b, 0x4f525245, 0x00000052
};
#endif

extern int nummapobjects;
extern MMObj *mapobjects;
extern MMObj *objects;
extern MMItem *itemspool;
extern int numfreeobjs;

__asm__(
#ifdef VERSION_US_2_0
	".pushsection .sdata.p1,\"aw\",@progbits\n"
#else
	".pushsection .sdata,\"aw\",@progbits\n"
#endif
	"\t.align 2\n"
	"\t.globl nummapobjects\n"
	"nummapobjects:\n"
	"\t.word 0\n"
	"\t.globl mapobjects\n"
	"mapobjects:\n"
	"\t.word 0\n"
	"\t.globl objects\n"
	"objects:\n"
	"\t.word 0\n"
	"\t.globl itemspool\n"
	"itemspool:\n"
	"\t.word 0\n"
	"\t.globl numfreeobjs\n"
	"numfreeobjs:\n"
	"\t.word 0\n"
	"\t.popsection\n"
);

MMObj *freeobjs __attribute__((section(".sbss")));
MMItem *freeitems __attribute__((section(".sbss")));
int numfreeitems __attribute__((section(".sbss")));

extern MMObj *highlightobj;
extern int usedobj;
extern char **languages[];
extern int cur_language;

void mmFreeSingleObject(MMObj *obj);
MMItem *mmAllocItem(void);
void mmFreeItem(MMObj *obj, MMItem *item);
int mmMapCost(void);
int mmCalcFileSize(void);
void mmSetTileLight(MMObj *obj, int a, int b, int col);
int mmItemListCount(MMItem *list, int type);

/**
 * Debug helper that reports how many map items are free.
 *
 * @return Count of free items.
 */
int debugitems(void)
{
	return numfreeitems;
}

/**
 * Debug helper that walks the placed object list. It has no other effect.
 */
void mmDebugObjects(void)
{
	MMObj *p = mapobjects;
	while (p) {
		p = p->next;
	}
}

/**
 * Rebuilds the free lists for all 1024 objects and 258 items and resets the used object marker.
 */
void mmClearObjects(void)
{
	int i;
	MMObj *o;
	MMItem *it;
	for (i = 0; i < 1023; i++) {
		objects[i].next = &objects[i + 1];
	}
	o = &objects[1023];
	o->next = 0;
	numfreeobjs = 1024;
	freeobjs = objects;
	usedobj = 0;
	for (i = 0; i < 257; i++) {
		(itemspool + i)->next = itemspool + i + 1;
	}
	it = &itemspool[257];
	it->next = 0;
	freeitems = itemspool;
	numfreeitems = 258;
}

/**
 * Takes an object off the free list and zeroes its first 60 bytes.
 *
 * @return The object, or null when none are free.
 */
MMObj *mmAllocObject(void)
{
	MMObj *obj = freeobjs;
	if (obj) {
		freeobjs = obj->next;
		memset(obj, 0, 60);
		numfreeobjs--;
	}
	return obj;
}

/**
 * Unlinks one object from the placed list, frees the items of a tile object and returns it to the
 * free list. Clears the highlight if it pointed at this object.
 *
 * @param obj Object to release.
 */
void mmFreeSingleObject(MMObj *obj)
{
	MMObj *cur;
	if (highlightobj == obj)
		highlightobj = 0;
	if (mapobjects == obj) {
		mapobjects = obj->next;
		nummapobjects--;
	} else {
		cur = mapobjects;
		while (cur && cur->next != obj)
			cur = cur->next;
		if (cur) {
			cur->next = obj->next;
			nummapobjects--;
		}
	}
	if (obj->type == TileType) {
		while (obj->items)
			mmFreeItem(obj, obj->items);
	}
	obj->next = freeobjs;
	freeobjs = obj;
	numfreeobjs++;
}

/**
 * Frees a whole chain of objects by following the next links.
 *
 * @param obj Head of the chain, may be null.
 */
void mmFreeObject(MMObj *obj)
{
	while (obj) {
		MMObj *next = obj->next;
		mmFreeSingleObject(obj);
		obj = next;
	}
}

/**
 * Adds a chain of objects to the map if the map cost limit of 5000 and the file size limit of 8189
 * bytes both still hold.
 *
 * @param obj Head of the chain to place.
 * @return 1 when placed, 0 when a limit would be exceeded.
 */
int mmPlaceObject(MMObj *obj) {
    int n = 0, cost = 0, items = 0;
    MMObj *p;
    for (p = obj; p; p = p->next) {
        if (p->type == 1) {
            int c;
            n++;
            c = mmItemListCount(p->items, -1);
            cost += p->cost;
            if (c) {
                items += c;
                cost += c;
            }
        }
    }
    if (mmMapCost() + cost > 5000) return 0;
    if ((unsigned)(mmCalcFileSize() + n * 36 + items * 4) >= 8189) return 0;
    p = obj;
    while (p->next) {
        p = p->next;
        nummapobjects++;
    }
    p->next = mapobjects;
    mapobjects = obj;
    nummapobjects++;
    return 1;
}

/**
 * Creates a tile object from the tile set with default light and links its level data.
 *
 * @param type Index into the tile table.
 * @param x X position.
 * @param y Y position.
 * @param z Z position.
 * @param rot Rotation, 0 to 3.
 * @return The new object.
 */
MMObj *mmNewTile(int type, int x, int y, int z, int rot) {
    MMObj *obj = mmAllocObject();
    TileDef *t = tiles[type];
    obj->type = 1;
    obj->cost = t->cost;
    obj->tile = t;
    obj->unk28 = t->unk70;
    obj->unk2c = t->unk70->unk70;
    obj->unk30 = t->unk70->unk70->unk70;
    obj->unk04 = 0;
    mmSetTileLight(obj, 0, 0, 0x7f7f7f80);
    obj->x = x;
    obj->y = y;
    obj->z = z;
    obj->rot = rot;
    return obj;
}
/**
 * Takes an item off the free list and marks its id and type as unset (0xffff).
 *
 * @return The item, or null when none are free.
 */
MMItem *mmAllocItem(void)
{
	MMItem *it = 0;
	if (freeitems != 0) {
		it = freeitems;
		freeitems = it->next;
		numfreeitems--;
		it->unk00 = 0xffff;
		it->type = 0xffff;
	}
	return it;
}
/**
 * Unlinks an item from its owner object and returns it to the free list.
 *
 * @param obj Owner object, may be null.
 * @param item Item to release.
 */
void mmFreeItem(MMObj *obj, MMItem *item)
{
	MMItem *it = freeitems;
	while (it != 0) {
		it = it->next;
	}
	if (obj != 0) {
		MMItem *cur = obj->items;
		MMItem *prev = 0;
		while (cur != 0 && cur != item) {
			prev = cur;
			cur = cur->next;
		}
		if (cur == item) {
			if (prev != 0) {
				prev->next = item->next;
			} else {
				obj->items = item->next;
			}
		}
	}
	item->next = freeitems;
	freeitems = item;
	numfreeitems++;
}

/**
 * Copies the item list of one object onto another. Stops quietly when items run out. The copied
 * list ends up in reverse order.
 *
 * @param src Object to copy from.
 * @param dst Object that receives the copies.
 */
void mmDuplicateItems(MMObj *src, MMObj *dst)
{
	MMItem *s = src->items;
	MMItem *head = dst->items;
	while (s) {
		MMItem *it = mmAllocItem();
		if (!it) {
			break;
		}
		it->unk00 = s->unk00;
		it->type = s->type;
		it->next = head;
		head = it;
		s = s->next;
	}
	dst->items = head;
}

/**
 * Allocates an item and pushes it on the front of an object's list.
 *
 * @param obj Owner object.
 * @param a Value stored in the first field.
 * @param b Item type.
 * @return The item, or null when none are free.
 */
MMItem *mmNewItem(MMObj *obj, unsigned short a, int b) {
    MMItem *item = mmAllocItem();
    if (item == 0) {
        return 0;
    }
    item->next = obj->items;
    obj->items = item;
    item->unk00 = a;
    item->type = b;
    return item;
}
/**
 * Finds the first item whose first field or type matches. Either match is enough.
 *
 * @param obj Object to search.
 * @param unk00 First field value to match.
 * @param type Type value to match.
 * @return The item, or null.
 */
MMItem *objFindItem(MMObj *obj, int unk00, int type)
{
	MMItem *it = obj->items;
	while (it) {
		if (it->unk00 == unk00 || it->type == type) {
			return it;
		}
		it = it->next;
	}
	return 0;
}

/**
 * Counts placed objects of one type.
 *
 * @param type Object type.
 * @return Number of matches.
 */
int mmObjCount(int type)
{
	int count = 0;
	MMObj *p;
	if (!nummapobjects) {
		return 0;
	}
	p = mapobjects;
	while (p) {
		if (p->type == type) {
			count++;
		}
		p = p->next;
	}
	return count;
}

/**
 * Sums the cost of all placed objects plus one per item on each tile object.
 *
 * @return Total map cost.
 */
int mmMapCost(void)
{
	int cost = 0;
	if (nummapobjects) {
		MMObj *p = mapobjects;
		while (p) {
			cost += p->cost;
			if (p->type == 1) {
				cost += mmItemListCount(p->items, -1);
			}
			p = p->next;
		}
	}
	return cost;
}

/**
 * Counts items in a list.
 *
 * @param list First item.
 * @param type Type to count, or a negative value to count every item.
 * @return Number of items counted.
 */
int mmItemListCount(MMItem *list, int type)
{
	int count = 0;
	while (list) {
		if (type < 0) {
			count++;
		} else if (list->type == type) {
			count++;
		}
		list = list->next;
	}
	return count;
}

/**
 * Counts items of a type across all tile objects on the map.
 *
 * @param type Item type, or negative for all.
 * @return Number of items.
 */
int mmItemCount(int type)
{
	MMObj *p = mapobjects;
	int count = 0;
	while (p) {
		if (p->type == 1 && p->items) {
			count += mmItemListCount(p->items, type);
		}
		p = p->next;
	}
	return count;
}

/**
 * Adds one to a per group counter for every item in a list.
 *
 * @param list First item.
 * @param counts Array of group counters, updated in place.
 */
void mmItemGroupCount(MMItem *list, int *counts)
{
	while (list) {
		counts[itemdefs[list->type].group]++;
		list = list->next;
	}
}

#ifdef VERSION_US_1_1
extern char mmItemGroupStrings[];
#endif
/**
 * Returns the display name of an item group.
 *
 * @param group Group index.
 * @return Name string. The text comes from the language table, or from fixed strings in the US 1.1
 *     build.
 */
char *mmItemGroupName(int group)
{
	int i;
	switch (group) {
#ifdef VERSION_US_1_1
	case 0:
		return mmItemGroupStrings;
	case 5:
		return mmItemGroupStrings + 16;
	case 6:
		return mmItemGroupStrings + 40;
	case 7:
		return mmItemGroupStrings + 56;
#else
	case 0:
		return languages[cur_language][1020];
	case 5:
		return languages[cur_language][1021];
	case 6:
		return languages[cur_language][1022];
	case 7:
		return languages[cur_language][1023];
#endif
	}
	for (i = 0; i < 20; i++) {
		if (itemdefs[i].group == group) {
#ifdef VERSION_US_1_1
			return itemdefs[i].name;
#else
			return languages[cur_language][itemdefs[i].name_id];
#endif
		}
	}
	return 0;
}
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
