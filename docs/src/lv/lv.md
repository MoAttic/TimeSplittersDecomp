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

Finds a level id by its name, ignoring case.

Parameters:

- `name`: Level name.

Returns: Level id, or the name parsed as a number when no level has that name.

### lvGetNameFromNum

```c
const char *lvGetNameFromNum(int level);
```

Finds the name of a level by its id.

Parameters:

- `level`: Level id.

Returns: Level name, or null when unknown.

### lvGetTuneNum

```c
int lvGetTuneNum(void);
```

Chooses the music track of the current level.

Returns: Track number, or 0 for none.

Note: The -snd switch silences the music, and level 100 reads its track from the loaded map file.

### lvGetSkyPropNum

```c
int lvGetSkyPropNum(void);
```

Gets the sky prop of the current level from the level table.

Returns: Sky prop id, or a fallback value when the level is not listed.

---

## Related

- Uses: [lv_layout](../../include/lv_layout.md), [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
