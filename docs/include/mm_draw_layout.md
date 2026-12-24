<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_dialogs_layout.md) | [Up](../Home.md) | [Next](mm_files.md)

# mm_draw_layout

Source: `include/mm_draw_layout.h`

## Data

### struct MmDrawFront

```c
struct MmDrawFront
```

View of the front-end state with the page count and on-screen cursor used by the map editor's 2D view.

Behavior:

- Cast from front; the drawing code only reads it.

### struct FbTile

```c
struct FbTile
```

Shape of a map editor tile: cell grids per level and the doors on its edges.

Behavior:

- Entries of the tile set, pointed to by placed objects, one per rotation. The drawing code only reads them; an entry's index from tileset1 selects its pad block.

### struct Item

```c
struct Item
```

One item placed on a map editor tile, in a singly linked list.

Behavior:

- Owned by the editor's object list; the 2D view walks it to mark the items.

### struct FbObj

```c
struct FbObj
```

An object placed in the map editor, such as a room tile, with its position, rotation and items.

Behavior:

- Objects form linked lists (mapobjects and the held usedobj chain) owned by the editor. The 2D view reads them, and makes stack copies to draw a held object at the cursor.

### struct MmLightInfo

```c
struct MmLightInfo
```

Light setting of a placed tile: its light type and phase.

Behavior:

- Overlays the payload words of FbObj; read to label the highlighted tile.

### struct MmWindow

```c
struct MmWindow
```

View of the screen window record giving the active rectangle of the map editor.

Behavior:

- Cast from the global window; mmInitView copies the rectangle into the view globals.

## Functions

None.

---

## Related

- Uses: [mm_types](mm_types.md)
- Used By: [mm_draw](../src/mapmaker/mm_draw.md)
- Related Blobs: none
