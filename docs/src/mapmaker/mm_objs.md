<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_menus.md) | [Up](../../Home.md) | [Next](mm_tiles.md)

# mm_objs

Source: `src/mapmaker/mm_objs.c`

## Data

None.

## Functions

### debugitems

```c
int debugitems(void);
```

Exposes the item pool headroom for debugging.

Behavior:

- Reads numfreeitems with no side effects.

Returns: number of free item records

### mmDebugObjects

```c
void mmDebugObjects(void);
```

Debug hook on the placed object list whose checks are absent from this build.

Behavior:

- Walks mapobjects to its end and changes nothing.

### mmClearObjects

```c
void mmClearObjects(void);
```

Returns every object and item record to the free pools.

Behavior:

- Chains all 1024 entries of objects and all 258 entries of itemspool into the free lists, resets the free counts and drops the held object (usedobj). It does not reset mapobjects, nummapobjects or highlightobj.

### mmAllocObject

```c
MMObj *mmAllocObject(void);
```

Takes a blank map object from the pool.

Behavior:

- Pops the free object list, zeroes all 60 bytes of the record and lowers numfreeobjs.

Returns: the object, or null when the pool is empty

### mmFreeSingleObject

```c
void mmFreeSingleObject(MMObj *obj);
```

Removes one object from wherever the map holds it and recycles it.

Behavior:

- Clears highlightobj if it points at the object, unlinks it from mapobjects when present (lowering nummapobjects), releases the items of a tile object and pushes it on the free list.

Parameters:

- `obj`: object to release, MUST NOT be null or already free

### mmFreeObject

```c
void mmFreeObject(MMObj *obj);
```

Recycles a whole chain of objects, such as the held selection.

Behavior:

- Calls mmFreeSingleObject on obj and on every object reachable through next.

Parameters:

- `obj`: head of the chain, may be null

Note: Passing a member of mapobjects also frees everything that follows it on the map.

### mmPlaceObject

```c
int mmPlaceObject(MMObj *obj);
```

Commits a chain of objects to the map if it stays within the map budget.

Behavior:

- Checks that the map cost including the chain is at most 5000 and that the saved file stays under 8189 bytes, then links the chain to the front of mapobjects and raises nummapobjects. Overlap is not checked.

Parameters:

- `obj`: head of the chain, MUST NOT be null and MUST NOT already be on the map

Returns: 1 when placed, 0 when a limit would be exceeded and nothing changed

### mmNewTile

```c
MMObj *mmNewTile(int type, int x, int y, int z, int rot);
```

Pointer hazard: The result of mmAllocObject is not checked, so the object pool MUST NOT be empty.

Creates a tile object ready to be placed.

Behavior:

- Allocates an object, links the tile definition and its three rotations, takes the tile cost and gives it light type 0, phase 0 and a neutral light colour. It is not added to the map.

Parameters:

- `type`: index into tiles, 0 to 20
- `x`: map X in fixed point, 0x200000 per cell
- `y`: second horizontal map coordinate (Z), same units as x
- `z`: level number
- `rot`: quarter turns, 0 to 3

Returns: the new object

### mmAllocItem

```c
MMItem *mmAllocItem(void);
```

Takes a blank item record from the pool.

Behavior:

- Pops the free item list, sets slot and type to 0xffff and lowers numfreeitems. The next field keeps its old value.

Returns: the item, or null when the pool is empty

### mmFreeItem

```c
void mmFreeItem(MMObj *obj, MMItem *item);
```

Pointer hazard: The item is freed even if obj does not hold it, so it MUST NOT be on another list.

Detaches an item from its owner and recycles it.

Behavior:

- Unlinks the item from the list of obj when it is found there and pushes it on the free list, raising numfreeitems.

Parameters:

- `obj`: owner, or null to free an item that is on no list
- `item`: item to release, MUST NOT be null or already free

### mmDuplicateItems

```c
void mmDuplicateItems(MMObj *src, MMObj *dst);
```

Gives one object a copy of the items of another.

Behavior:

- Prepends a new record for each source item to the list of dst, in reverse order. Stops silently when the item pool runs out.

Parameters:

- `src`: object to copy from, MUST NOT be null
- `dst`: object that receives the copies, MUST NOT be null

### mmNewItem

```c
MMItem *mmNewItem(MMObj *obj, unsigned short a, int b);
```

Attaches a new item to an object.

Behavior:

- Allocates an item, fills it and pushes it on the front of the list of obj.

Parameters:

- `obj`: owner, MUST NOT be null
- `a`: pad slot the item sits on, matched against the pad types of the tile
- `b`: item type, an index into itemdefs

Returns: the item, or null when the pool is empty

### objFindItem

```c
MMItem *objFindItem(MMObj *obj, int slot, int type);
```

Looks up an item of an object by pad slot or by item type.

Behavior:

- Returns the first item of the list that matches either value; writes nothing.

Parameters:

- `obj`: object to search, MUST NOT be null
- `slot`: pad slot to match
- `type`: item type to match

Returns: the item, or null

### mmObjCount

```c
int mmObjCount(int type);
```

Counts the placed objects of one kind.

Behavior:

- Walks mapobjects and writes nothing.

Parameters:

- `type`: object kind, 1 for tiles

Returns: number of matches, 0 when nummapobjects is 0

### mmMapCost

```c
int mmMapCost(void);
```

Measures how much of the map budget the placed objects use.

Behavior:

- Sums the cost of every object plus one per item on each tile; writes nothing.

Returns: total map cost, 0 when nummapobjects is 0

### mmItemListCount

```c
int mmItemListCount(MMItem *list, int type);
```

Counts the items on one list, all of them or a single type.

Behavior:

- Walks the list and writes nothing.

Parameters:

- `list`: first item, may be null
- `type`: item type to count, or a negative value to count every item

Returns: number of items counted

### mmItemCount

```c
int mmItemCount(int type);
```

Counts items of a type over every tile on the map.

Behavior:

- Sums mmItemListCount over the tile objects of mapobjects; held objects are not included.

Parameters:

- `type`: item type, or a negative value for all items

Returns: number of items

### mmItemGroupCount

```c
void mmItemGroupCount(MMItem *list, int *counts);
```

Tallies the items of a list by item group so group limits can be enforced.

Behavior:

- Adds one to counts[group] for each item, taking the group from itemdefs. Does not clear counts first.

Parameters:

- `list`: first item, may be null
- `counts`: totals indexed by group; callers pass 10 entries

### mmItemGroupName

```c
char *mmItemGroupName(int group);
```

Gives the text that names an item group in messages.

Behavior:

- Uses a dedicated string for groups 0, 5, 6 and 7, otherwise the name of the first of 20 itemdefs entries in the group. Writes nothing.

Parameters:

- `group`: item group number

Returns: name string, or null if no item belongs to the group

Note: Text comes from the current language table, or from fixed strings in the US 1.1 build.

---

## Related

- Uses: [mm_objs_layout](../../include/mm_objs_layout.md)
- Used By: none
- Related Blobs: none
