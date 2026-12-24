#include "../../include/mm_objs_layout.h"
#include "../../include/mm_objs.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_objs.c. */
#include "../../include/boss.h"
#include "../../include/fx.h"


#ifdef VERSION_US_2_0
static const unsigned int sdata_pad[5] __attribute__((section(".sdata"))) = {
	0x00000000, 0x63697242, 0x0000006b, 0x4f525245, 0x00000052
};
#endif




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



void mmFreeSingleObject(MMObj *obj);
MMItem *mmAllocItem(void);
void mmFreeItem(MMObj *obj, MMItem *item);
int mmMapCost(void);
int mmCalcFileSize(void);
void mmSetTileLight(MMObj *obj, int a, int b, int col);
int mmItemListCount(MMItem *list, int type);

/**
 * Exposes the item pool headroom for debugging.
 * @behavior Reads numfreeitems with no side effects.
 * @return number of free item records
 */
int debugitems(void)
{
	return numfreeitems;
}

/**
 * Debug hook on the placed object list whose checks are absent from this build.
 * @behavior Walks mapobjects to its end and changes nothing.
 */
void mmDebugObjects(void)
{
	MMObj *p = mapobjects;
	while (p) {
		p = p->next;
	}
}

/**
 * Returns every object and item record to the free pools.
 * @behavior Chains all 1024 entries of objects and all 258 entries of itemspool into the free
 *     lists, resets the free counts and drops the held object (usedobj). It does not reset
 *     mapobjects, nummapobjects or highlightobj.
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
 * Takes a blank map object from the pool.
 * @behavior Pops the free object list, zeroes all 60 bytes of the record and lowers numfreeobjs.
 * @return the object, or null when the pool is empty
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
 * Removes one object from wherever the map holds it and recycles it.
 * @behavior Clears highlightobj if it points at the object, unlinks it from mapobjects when
 *     present (lowering nummapobjects), releases the items of a tile object and pushes it on the
 *     free list.
 * @param obj object to release, MUST NOT be null or already free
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
 * Recycles a whole chain of objects, such as the held selection.
 * @behavior Calls mmFreeSingleObject on obj and on every object reachable through next.
 * @param obj head of the chain, may be null
 * @note Passing a member of mapobjects also frees everything that follows it on the map.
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
 * Commits a chain of objects to the map if it stays within the map budget.
 * @behavior Checks that the map cost including the chain is at most 5000 and that the saved file
 *     stays under 8189 bytes, then links the chain to the front of mapobjects and raises
 *     nummapobjects. Overlap is not checked.
 * @param obj head of the chain, MUST NOT be null and MUST NOT already be on the map
 * @return 1 when placed, 0 when a limit would be exceeded and nothing changed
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
 * Creates a tile object ready to be placed.
 * @behavior Allocates an object, links the tile definition and its three rotations, takes the tile
 *     cost and gives it light type 0, phase 0 and a neutral light colour. It is not added to the
 *     map.
 * @param type index into tiles, 0 to 20
 * @param x map X in fixed point, 0x200000 per cell
 * @param y second horizontal map coordinate (Z), same units as x
 * @param z level number
 * @param rot quarter turns, 0 to 3
 * @return the new object
 * @hazard The result of mmAllocObject is not checked, so the object pool MUST NOT be empty.
 */
MMObj *mmNewTile(int type, int x, int y, int z, int rot) {
    MMObj *obj = mmAllocObject();
    TileDef *t = tiles[type];
    obj->type = 1;
    obj->cost = t->cost;
    obj->tile = t;
    obj->linkA = t->link;
    obj->linkB = t->link->link;
    obj->linkC = t->link->link->link;
    obj->flags = 0;
    mmSetTileLight(obj, 0, 0, 0x7f7f7f80);
    obj->x = x;
    obj->y = y;
    obj->z = z;
    obj->rot = rot;
    return obj;
}
/**
 * Takes a blank item record from the pool.
 * @behavior Pops the free item list, sets slot and type to 0xffff and lowers numfreeitems. The
 *     next field keeps its old value.
 * @return the item, or null when the pool is empty
 */
MMItem *mmAllocItem(void)
{
	MMItem *it = 0;
	if (freeitems != 0) {
		it = freeitems;
		freeitems = it->next;
		numfreeitems--;
		it->slot = 0xffff;
		it->type = 0xffff;
	}
	return it;
}
/**
 * Detaches an item from its owner and recycles it.
 * @behavior Unlinks the item from the list of obj when it is found there and pushes it on the free
 *     list, raising numfreeitems.
 * @param obj owner, or null to free an item that is on no list
 * @param item item to release, MUST NOT be null or already free
 * @hazard The item is freed even if obj does not hold it, so it MUST NOT be on another list.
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
 * Gives one object a copy of the items of another.
 * @behavior Prepends a new record for each source item to the list of dst, in reverse order. Stops
 *     silently when the item pool runs out.
 * @param src object to copy from, MUST NOT be null
 * @param dst object that receives the copies, MUST NOT be null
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
		it->slot = s->slot;
		it->type = s->type;
		it->next = head;
		head = it;
		s = s->next;
	}
	dst->items = head;
}

/**
 * Attaches a new item to an object.
 * @behavior Allocates an item, fills it and pushes it on the front of the list of obj.
 * @param obj owner, MUST NOT be null
 * @param a pad slot the item sits on, matched against the pad types of the tile
 * @param b item type, an index into itemdefs
 * @return the item, or null when the pool is empty
 */
MMItem *mmNewItem(MMObj *obj, unsigned short a, int b) {
    MMItem *item = mmAllocItem();
    if (item == 0) {
        return 0;
    }
    item->next = obj->items;
    obj->items = item;
    item->slot = a;
    item->type = b;
    return item;
}
/**
 * Looks up an item of an object by pad slot or by item type.
 * @behavior Returns the first item of the list that matches either value; writes nothing.
 * @param obj object to search, MUST NOT be null
 * @param slot pad slot to match
 * @param type item type to match
 * @return the item, or null
 */
MMItem *objFindItem(MMObj *obj, int slot, int type)
{
	MMItem *it = obj->items;
	while (it) {
		if (it->slot == slot || it->type == type) {
			return it;
		}
		it = it->next;
	}
	return 0;
}

/**
 * Counts the placed objects of one kind.
 * @behavior Walks mapobjects and writes nothing.
 * @param type object kind, 1 for tiles
 * @return number of matches, 0 when nummapobjects is 0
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
 * Measures how much of the map budget the placed objects use.
 * @behavior Sums the cost of every object plus one per item on each tile; writes nothing.
 * @return total map cost, 0 when nummapobjects is 0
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
 * Counts the items on one list, all of them or a single type.
 * @behavior Walks the list and writes nothing.
 * @param list first item, may be null
 * @param type item type to count, or a negative value to count every item
 * @return number of items counted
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
 * Counts items of a type over every tile on the map.
 * @behavior Sums mmItemListCount over the tile objects of mapobjects; held objects are not
 *     included.
 * @param type item type, or a negative value for all items
 * @return number of items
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
 * Tallies the items of a list by item group so group limits can be enforced.
 * @behavior Adds one to counts[group] for each item, taking the group from itemdefs. Does not
 *     clear counts first.
 * @param list first item, may be null
 * @param[in,out] counts totals indexed by group; callers pass 10 entries
 */
void mmItemGroupCount(MMItem *list, int *counts)
{
	while (list) {
		counts[itemdefs[list->type].group]++;
		list = list->next;
	}
}

/**
 * Gives the text that names an item group in messages.
 * @behavior Uses a dedicated string for groups 0, 5, 6 and 7, otherwise the name of the first of
 *     20 itemdefs entries in the group. Writes nothing.
 * @param group item group number
 * @return name string, or null if no item belongs to the group
 * @note Text comes from the current language table, or from fixed strings in the US 1.1 build.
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
