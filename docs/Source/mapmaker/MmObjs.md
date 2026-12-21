<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MmMenus) | [Up](Home) | [Next](MmTiles)

# MmObjs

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

### struct TileDef

```c
struct TileDef
```

No docblock yet.

### struct ItemDef

```c
struct ItemDef
```

No docblock yet.

## Functions

### debugitems

```c
int debugitems(void);
```

No docblock yet.

### mmDebugObjects

```c
void mmDebugObjects(void);
```

No docblock yet.

### mmClearObjects

```c
void mmClearObjects(void);
```

No docblock yet.

### mmAllocObject

```c
MMObj *mmAllocObject(void);
```

No docblock yet.

### mmFreeSingleObject

```c
void mmFreeSingleObject(MMObj *obj);
```

No docblock yet.

### mmFreeObject

```c
void mmFreeObject(MMObj *obj);
```

No docblock yet.

### mmPlaceObject

```c
int mmPlaceObject(MMObj *obj);
```

No docblock yet.

### mmNewTile

```c
MMObj *mmNewTile(int type, int x, int y, int z, int rot);
```

No docblock yet.

### mmAllocItem

```c
MMItem *mmAllocItem(void);
```

No docblock yet.

### mmFreeItem

```c
void mmFreeItem(MMObj *obj, MMItem *item);
```

No docblock yet.

### mmDuplicateItems

```c
void mmDuplicateItems(MMObj *src, MMObj *dst);
```

No docblock yet.

### mmNewItem

```c
MMItem *mmNewItem(MMObj *obj, unsigned short a, int b);
```

No docblock yet.

### objFindItem

```c
MMItem *objFindItem(MMObj *obj, int unk00, int type);
```

No docblock yet.

### mmObjCount

```c
int mmObjCount(int type);
```

No docblock yet.

### mmMapCost

```c
int mmMapCost(void);
```

No docblock yet.

### mmItemListCount

```c
int mmItemListCount(MMItem *list, int type);
```

No docblock yet.

### mmItemCount

```c
int mmItemCount(int type);
```

No docblock yet.

### mmItemGroupCount

```c
void mmItemGroupCount(MMItem *list, int *counts);
```

No docblock yet.

### mmItemGroupName

```c
char *mmItemGroupName(int group);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
