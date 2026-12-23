<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_menus.md) | [Up](../../Home.md) | [Next](mm_tiles.md)

# mm_objs

Source: `src/mapmaker/mm_objs.c`

## Data

### struct MMItem

```c
struct MMItem
```

No docblock yet.

### struct MMObj

```c
struct MMObj
```

No docblock yet.

## Functions

### debugitems

```c
int debugitems(void);
```

Debug helper that reports how many map items are free.

Returns: Count of free items.

### mmDebugObjects

```c
void mmDebugObjects(void);
```

Debug helper that walks the placed object list. It has no other effect.

### mmClearObjects

```c
void mmClearObjects(void);
```

Rebuilds the free lists for all 1024 objects and 258 items and resets the used object marker.

### mmAllocObject

```c
MMObj *mmAllocObject(void);
```

Takes an object off the free list and zeroes its first 60 bytes.

Returns: The object, or null when none are free.

### mmFreeSingleObject

```c
void mmFreeSingleObject(MMObj *obj);
```

Unlinks one object from the placed list, frees the items of a tile object and returns it to the free list. Clears the highlight if it pointed at this object.

Parameters:

- `obj`: Object to release.

### mmFreeObject

```c
void mmFreeObject(MMObj *obj);
```

Frees a whole chain of objects by following the next links.

Parameters:

- `obj`: Head of the chain, may be null.

### mmPlaceObject

```c
int mmPlaceObject(MMObj *obj);
```

Adds a chain of objects to the map if the map cost limit of 5000 and the file size limit of 8189 bytes both still hold.

Parameters:

- `obj`: Head of the chain to place.

Returns: 1 when placed, 0 when a limit would be exceeded.

### mmNewTile

```c
MMObj *mmNewTile(int type, int x, int y, int z, int rot);
```

Creates a tile object from the tile set with default light and links its level data.

Parameters:

- `type`: Index into the tile table.
- `x`: X position.
- `y`: Y position.
- `z`: Z position.
- `rot`: Rotation, 0 to 3.

Returns: The new object.

### mmAllocItem

```c
MMItem *mmAllocItem(void);
```

Takes an item off the free list and marks its id and type as unset (0xffff).

Returns: The item, or null when none are free.

### mmFreeItem

```c
void mmFreeItem(MMObj *obj, MMItem *item);
```

Unlinks an item from its owner object and returns it to the free list.

Parameters:

- `obj`: Owner object, may be null.
- `item`: Item to release.

### mmDuplicateItems

```c
void mmDuplicateItems(MMObj *src, MMObj *dst);
```

Copies the item list of one object onto another. Stops quietly when items run out. The copied list ends up in reverse order.

Parameters:

- `src`: Object to copy from.
- `dst`: Object that receives the copies.

### mmNewItem

```c
MMItem *mmNewItem(MMObj *obj, unsigned short a, int b);
```

Allocates an item and pushes it on the front of an object's list.

Parameters:

- `obj`: Owner object.
- `a`: Value stored in the first field.
- `b`: Item type.

Returns: The item, or null when none are free.

### objFindItem

```c
MMItem *objFindItem(MMObj *obj, int unk00, int type);
```

Finds the first item whose first field or type matches. Either match is enough.

Parameters:

- `obj`: Object to search.
- `unk00`: First field value to match.
- `type`: Type value to match.

Returns: The item, or null.

### mmObjCount

```c
int mmObjCount(int type);
```

Counts placed objects of one type.

Parameters:

- `type`: Object type.

Returns: Number of matches.

### mmMapCost

```c
int mmMapCost(void);
```

Sums the cost of all placed objects plus one per item on each tile object.

Returns: Total map cost.

### mmItemListCount

```c
int mmItemListCount(MMItem *list, int type);
```

Counts items in a list.

Parameters:

- `list`: First item.
- `type`: Type to count, or a negative value to count every item.

Returns: Number of items counted.

### mmItemCount

```c
int mmItemCount(int type);
```

Counts items of a type across all tile objects on the map.

Parameters:

- `type`: Item type, or negative for all.

Returns: Number of items.

### mmItemGroupCount

```c
void mmItemGroupCount(MMItem *list, int *counts);
```

Adds one to a per group counter for every item in a list.

Parameters:

- `list`: First item.
- `counts`: Array of group counters, updated in place.

### mmItemGroupName

```c
char *mmItemGroupName(int group);
```

Returns the display name of an item group.

Parameters:

- `group`: Group index.

Returns: Name string. The text comes from the language table, or from fixed strings in the US 1.1 build.

---

## Related

- Uses: [mm_objs_layout](../../include/mm_objs_layout.md)
- Used By: none
- Related Blobs: none
