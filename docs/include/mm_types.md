<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_tiles_layout.md) | [Up](../Home.md) | [Next](mmfile_layout.md)

# mm_types

Source: `include/mm_types.h`

## Data

### struct TileDoor

```c
struct TileDoor
```

A doorway of a map maker tile: its side, cell position, level and width.

Behavior:

- Stored in the tile shape tables. mmMakeSeals looks for a matching doorway on the neighbouring tile with mmFindPlug.

### struct TilePad

```c
struct TilePad
```

Position of one item type on a map maker tile.

Behavior:

- Part of the static PadBlock of a tile; read when drawing items and when writing the map.

### struct PadBlock

```c
struct PadBlock
```

Pointer hazard: The lookup loops read records[i].extref before testing i against count, and use records[count] when no number matches.

The item positions of one tile shape.

Behavior:

- Static data reached through tilepaddata, indexed by tile number. The pad and link records are also read by padAddTilePads through the same file layout.

### struct LightType

```c
struct LightType
```

One selectable light type of the map maker: its display name and type code.

Behavior:

- Static lighttypes table used by the light dialog and the light readout.

## Functions

None.

---

## Related

- Uses: none
- Used By: [lvsetup_layout](lvsetup_layout.md), [mm_dialogs_layout](mm_dialogs_layout.md), [mm_draw_layout](mm_draw_layout.md), [mm_main_layout](mm_main_layout.md)
- Related Blobs: none
