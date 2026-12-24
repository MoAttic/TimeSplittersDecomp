<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../../Home.md) | [Next](stats.md)

# signon

Source: `src/game/signon.c`

## Data

### struct GameVar

```c
struct GameVar
```

A numeric option that a menu shows and edits.

Behavior:

- gv_autosave is the instance of this unit: a yes or no option in the range 0 through 1. The front end and menu code clamp, format and draw it.

Invariants:

- `value` is the current setting. It SHOULD stay within min and max.
- `min` is the lowest allowed value.
- `max` is the highest allowed value.
- `flags` bit 0x1 makes gvSetValue clamp at the range ends instead of wrapping around. Bit 0x2 marks a 16.16 fixed point value.
- `disp` is a table of value and label pairs ended by a zero label, or null to show the number.
- `onchange` is called by gvSetValue with the variable and its old value. It MAY be null.
- `fmtArg` is the suffix printed after the number, or 0 for none.
- `unk1c` is the screen X at which the menu item draws the value right aligned, or 0 to use the default column.
- `label` is, despite its name, the X offset of the left arrow from that column, or 0 to place it from the text width.
- `unit` is, despite its name, the X offset of the right arrow from that column, or 0 for the default of 16.

### struct StatsScoreCond

```c
struct StatsScoreCond
```

A view of the score condition of a challenge, used to merge the best scores of several profiles.

Behavior:

- statsCombine reads only type, from the record challengeGetScoreCondition returns, to keep the better of two challenge scores.

Invariants:

- `version` is the first word of the record. statsCombine does not read it.
- `threshold` is the second word. statsCombine does not read it.
- `limit` is the third word. statsCombine does not read it.
- `type` is the comparison rule of the score: 0 and 1 keep the lower score, 3 and 4 keep the higher, and 2 keeps the one already held.

## Functions

### playerprefsNew

```c
void playerprefsNew(PlayerPrefs *prefs);
```

Fills a preferences record with the default settings.

Behavior:

- Writes the version, brightness 253 and the preference values.

Parameters:

- `prefs`: Record to fill.

### statsCombine

```c
void statsCombine(int numplayers);
```

Points the current game status at the stats of whoever is playing.

Behavior:

- One player with a profile uses that profile. Two or more get the sum of their profiles in a shared block, keeping the best times and scores. Calls cheatsUpdate.

Parameters:

- `numplayers`: Number of local players, each of whom MUST have a profile when there are two or more.

Note: A demo uses a freshly cleared shared block and skips cheatsUpdate.

### statsGet

```c
int statsGet(void);
```

Gets the current game status block.

Behavior:

- Reads curgamestatus. No side effects.

Returns: Address of the block chosen by statsCombine.

### statsGetPlayer

```c
int *statsGetPlayer(int idx);
```

Gets the stats block of a player's profile.

Behavior:

- Uses the shared multiplayer block in a demo or with no profile. No side effects.

Parameters:

- `idx`: Player slot, 0 through 3.

Returns: The stats block.

### statsDebug

```c
void statsDebug(void);
```

Holds the remains of a stats debug dump.

Behavior:

- Runs empty loops and changes nothing.

### statsNew

```c
void statsNew(int *stats);
```

Empties a stats block.

Behavior:

- Zeroes all 2804 bytes and resets its three lifetime records.

Parameters:

- `stats`: Block to clear.

### settingsGet

```c
int *settingsGet(void);
```

Pointer hazard: Player 0 MUST have a profile, since an index of -1 is not checked.

Gets the settings word of player 0's profile.

Behavior:

- Indexes signonarray with the profile of player 0. No side effects.

Returns: Pointer to the settings.

### settingsNew

```c
void settingsNew(int *s);
```

Resets a settings word.

Behavior:

- Writes 0.

Parameters:

- `s`: Settings word to clear.

### signonFileGetFree

```c
int signonFileGetFree(Signon *s);
```

Finds a free entry in the profile list of a save file.

Behavior:

- Looks for an empty name among 16 entries.

Parameters:

- `s`: First entry of the list.

Returns: Index of the first free entry, or -1 when full.

### signonGetFree

```c
int signonGetFree(void);
```

Finds a free entry in the profile list held in memory.

Behavior:

- Looks for an empty name among 144 entries.

Returns: Index of the first free entry, or -1 when full.

### signonMakeFileId

```c
int signonMakeFileId(void);
```

Makes an id for a new save file.

Behavior:

- Puts tickframenum modulo 60 in the top 6 bits over the low 26 bits of the clock time.

Returns: The id.

### signonNew

```c
int signonNew(const char *name);
```

Creates a profile with default preferences and empty records.

Behavior:

- Fills a free entry and marks it as tied to no file and no card slot.

Parameters:

- `name`: Profile name. It MUST fit the name field, since the copy is not bounded.

Returns: Index of the new profile, or -1 when the list is full.

### signonFileGetName

```c
int signonFileGetName(Signon *s, const char *name);
```

Finds a profile by name in the list of a save file.

Behavior:

- Compares all 16 entries. No side effects.

Parameters:

- `s`: First entry of the list.
- `name`: Name to find.

Returns: Its index, or -1 when missing.

### signonGetName

```c
int signonGetName(const char *name);
```

Finds a profile by name in memory.

Behavior:

- Compares each used entry. No side effects.

Parameters:

- `name`: Name to find.

Returns: Its index, or -1 when missing.

### signonCheckSlot

```c
void signonCheckSlot(int *file, int slot);
```

Drops profiles left over from another file in the same card slot.

Behavior:

- Deletes every profile in memory that is tied to the slot but carries a different file id.

Parameters:

- `file`: Header of the save file now in the slot, with its id in file[1].
- `slot`: Memory card number.

### signonAddFile

```c
void signonAddFile(int *header, int source);
```

Merges the profiles of a loaded save file into memory.

Behavior:

- Calls signonCheckSlot, then ties a profile with the same name and file id to the slot, or copies it into a free entry. Profiles that find no free entry are dropped.

Parameters:

- `header`: Save file image: the file id in word 1 and up to 16 profiles from word 4.
- `source`: Memory card number the file came from.

### signonFileCount

```c
int signonFileCount(Signon *s);
```

Counts the profiles in the list of a save file.

Behavior:

- Counts entries up to the first empty name, at most 16.

Parameters:

- `s`: First entry of the list.

Returns: Number of profiles.

### signonFileDelete

```c
void signonFileDelete(Signon *s, int idx);
```

Removes a profile from the list of a save file.

Behavior:

- Shifts the later entries down and empties the last.

Parameters:

- `s`: First entry of the 16 entry list.
- `idx`: Entry to remove, 0 through 15.

Note: The shift copies between overlapping entries with memcpy.

### signonFileSize

```c
int signonFileSize(void);
```

Gets the memory card size of a profile file.

Behavior:

- Calls memcardFileSize for 0xb790 bytes of data.

Returns: The size memcardFileSize reports.

### signonDelete

```c
void signonDelete(int idx);
```

Removes a profile from memory and renumbers the player assignments.

Behavior:

- Unassigns players using it, moves later assignments down by one, and shifts the profile and file info lists over the gap.

Parameters:

- `idx`: Profile index, 0 through 143.

### signonCount

```c
int signonCount(void);
```

Counts the profiles in memory.

Behavior:

- Counts entries up to the first empty name. No side effects.

Returns: Number of profiles, at most 144.

### signonMemCount

```c
int signonMemCount(void);
```

Counts the profiles kept only in memory.

Behavior:

- Counts the profiles whose card slot is 8, the mark for no card. No side effects.

Returns: Number of such profiles.

### signonSet

```c
void signonSet(int idx, int val);
```

Assigns a profile to a player.

Behavior:

- Stores it in playersignon.

Parameters:

- `idx`: Player slot, 0 through 3.
- `val`: Profile index, or -1 for none.

### signonMake

```c
void signonMake(void);
```

Sets up the profile list at boot.

Behavior:

- Allocates and clears room for 144 profiles, resets their file info, unassigns all players and clears the current game status.

### debugsignon

```c
void debugsignon(void);
```

Holds the remains of a profile list debug dump.

Behavior:

- Once a second loops over the profiles and changes nothing.

### signonGet

```c
int signonGet(int idx);
```

Gets the profile assigned to a player.

Behavior:

- Reads playersignon. No side effects.

Parameters:

- `idx`: Player slot, 0 through 3.

Returns: Profile index, or -1 for none.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [include/mcard](../../include/mcard.md), [mm_files](../../include/mm_files.md), [include/signon](../../include/signon.md), [signon_layout](../../include/signon_layout.md)
- Used By: none
- Related Blobs: none
