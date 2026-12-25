<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_menus_layout.md) | [Up](../Home.md) | [Next](mm_tiles_layout.md)

# mm_objs_layout

Source: `include/mm_objs_layout.h`

## Data

### struct TileDef

```c
struct TileDef
```

Pointer hazard: link is null until mmMakeTileRotations has built the rotation chain; mmNewTile dereferences it unchecked.

Map editor object code's view of a tile definition, exposing its build cost and next rotation.

Behavior:

- The records are the TileCell entries of the tiles table, so this overlays the same memory. mmNewTile reads the cost and follows link three times to collect the four rotations.

### struct MMItem

```c
struct MMItem
```

Pointer hazard: mmFreeItem puts the item on the free list even when it was not found on the given object, so an item MUST NOT be freed twice.

One item placed on a map editor tile, kept in a singly linked list per object.

Behavior:

- Allocated from the fixed pool itemspool (258 entries) by mmAllocItem and returned by mmFreeItem; the owning MMObj holds the list head. Free entries are chained through next on the free list.

### struct MMObj

```c
struct MMObj
```

Pointer hazard: mmNewTile does not check mmAllocObject for a null result and writes through it.

One object of a map editor map, in practice a placed tile with its items.

Behavior:

- Allocated zeroed from the 1024 entry objects pool by mmAllocObject, linked into mapobjects by mmPlaceObject, and returned to the free list by mmFreeSingleObject, which also frees the items of a tile. The record is 60 bytes.

Note: mm_main.c and mm_draw.c view the same records through MmObj and FbObj, whose names differ: z here is the floor level and y is the second plan axis.

## Functions

None.

---

## Related

- Uses: [mm_menus_layout](mm_menus_layout.md), [mm_tiles_layout](mm_tiles_layout.md)
- Used By: [mm_dialogs](../src/mapmaker/mm_dialogs.md), [src/mapmaker/mm_menus](../src/mapmaker/mm_menus.md), [mm_objs](../src/mapmaker/mm_objs.md)
- Related Blobs: none
