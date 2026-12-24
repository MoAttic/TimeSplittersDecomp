<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_draw_layout.md) | [Up](../Home.md) | [Next](mm_main_layout.md)

# mm_files

Source: `include/mm_files.h`

## Data

### struct MapDirEntry

```c
struct MapDirEntry
```

One saved map in the memory card map directory: its name, save time and data block.

Behavior:

- Entries live in MapDir.entries and are copied into the static entryinfo while a map is loaded or saved. The front end reads them as MapEntry and mmfile.c as FileDirSlot.

### struct MapDir

```c
struct MapDir
```

Directory at the start of the map save file on the memory card.

Behavior:

- mapdir1 points to it; mmfileReset allocates it each level and the file pages load it from the card and write it back. mmfile.c sees the same memory as FileDirTable.

Invariants:

- numentries does not exceed 100.

### struct FileItem

```c
struct FileItem
```

One row of the map editor's load and save page, in menu item form.

Behavior:

- mapfilePageTick builds the rows directly after the mapfile_menu header by copying static template items (new file, map, back and so on) and editing the copy.

## Functions

None.

---

## Related

- Uses: none
- Used By: [file](../src/file/file.md), [preload](../src/file/preload.md), [gui](../src/front/gui.md), [mcseq](../src/front/mcseq.md), [src/game/signon](../src/game/signon.md), [lv](../src/lv/lv.md), [src/mapmaker/mm_menus](../src/mapmaker/mm_menus.md), [src/mcard/mcard](../src/mcard/mcard.md), [sceecd](../src/util/sceecd.md)
- Related Blobs: none
