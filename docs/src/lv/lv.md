<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../joy/joy.md) | [Up](../../Home.md) | [Next](lvsetup.md)

# lv

Source: `src/lv/lv.c`

## Data

### struct LvInfo

```c
struct LvInfo
```

No docblock yet.

## Functions

### lvGetNumFromName

```c
int lvGetNumFromName(const char *name);
```

Turns a level name from the command line or menus into its level id.

Behavior:

- Compares the name, ignoring case, with the level table names, localised outside US 1.1.

Parameters:

- `name`: level name or decimal number.

Returns: the level id, or `atoi(name)` when no name matches.

### lvGetNameFromNum

```c
const char *lvGetNameFromNum(int level);
```

Gives the display name of a level.

Behavior:

- Searches the level table. Outside US 1.1 the name is taken in the current language.

Parameters:

- `level`: level id.

Returns: the name, or null when the id is not listed.

### lvGetTuneNum

```c
int lvGetTuneNum(void);
```

Chooses the music track of the current level.

Behavior:

- Reads the level table, or the loaded map file on level 100.

Returns: track number, or 0 for no music.

Note: The `-snd` switch returns 0. A map file's explicit track wins over its tune setting 0 to 4.

### lvGetSkyPropNum

```c
int lvGetSkyPropNum(void);
```

Gives the sky prop of the current level.

Behavior:

- Reads the level table.

Returns: sky prop id, or -1 when the level has none or is not listed.

---

## Related

- Uses: [lv_layout](../../include/lv_layout.md), [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
