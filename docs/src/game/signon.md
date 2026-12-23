<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../../Home.md) | [Next](stats.md)

# signon

Source: `src/game/signon.c`

## Data

### struct GVDisp

```c
struct GVDisp
```

No docblock yet.

### struct GameVar

```c
struct GameVar
```

No docblock yet.

### struct PlayerPrefs

```c
struct PlayerPrefs
```

No docblock yet.

### struct Signon

```c
struct Signon
```

No docblock yet.

### struct SignonInfo

```c
struct SignonInfo
```

No docblock yet.

### struct StatsScoreCond

```c
struct StatsScoreCond
```

No docblock yet.

### struct StatsLevel

```c
struct StatsLevel
```

No docblock yet.

### struct StatsChallenge

```c
struct StatsChallenge
```

No docblock yet.

### struct StatsData

```c
struct StatsData
```

No docblock yet.

## Functions

### playerprefsNew

```c
void playerprefsNew(PlayerPrefs *prefs);
```

Fills a player preferences record with default values.

Parameters:

- `prefs`: Record to fill.

### statsCombine

```c
void statsCombine(int numplayers);
```

Merges the stats of the local players into the current game status.

Parameters:

- `numplayers`: Number of players.

### statsGet

```c
int statsGet(void);
```

Gets the current game status block.

Returns: Address of the status block.

### statsGetPlayer

```c
int *statsGetPlayer(int idx);
```

Gets the stats of a player's save profile.

Parameters:

- `idx`: Player slot.

Returns: Stats block of the profile, or the shared multiplayer block when none applies.

### statsDebug

```c
void statsDebug(void);
```

Debug hook that walks the stats, with no output.

### statsNew

```c
void statsNew(int *stats);
```

Zeroes a stats block.

Parameters:

- `stats`: Block to clear.

### settingsGet

```c
int *settingsGet(void);
```

Gets the settings of the first player's profile.

Returns: Pointer to the settings.

### settingsNew

```c
void settingsNew(int *s);
```

Resets a settings block.

Parameters:

- `s`: Settings block to clear.

### signonFileGetFree

```c
int signonFileGetFree(Signon *s);
```

Finds a free profile slot in a save file list.

Parameters:

- `s`: Start of the list of 16 profiles.

Returns: Index of the free slot, or -1 when full.

### signonGetFree

```c
int signonGetFree(void);
```

Finds a free profile slot in the main list of 144 profiles.

Returns: Index of the free slot, or -1 when full.

### signonMakeFileId

```c
int signonMakeFileId(void);
```

Builds a file id from the clock and the frame counter.

Returns: Id value.

### signonNew

```c
int signonNew(const char *name);
```

Creates a new profile with default preferences.

Parameters:

- `name`: Name of the profile.

Returns: Index of the new profile, or -1 when the list is full.

### signonFileGetName

```c
int signonFileGetName(Signon *s, const char *name);
```

Finds a profile by name in a save file list.

Parameters:

- `s`: Start of the list of 16 profiles.
- `name`: Name to search for.

Returns: Index of the profile, or -1 when missing.

### signonGetName

```c
int signonGetName(const char *name);
```

Finds a profile by name in the main list.

Parameters:

- `name`: Name to search for.

Returns: Index of the profile, or -1 when missing.

### signonCheckSlot

```c
void signonCheckSlot(int *file, int slot);
```

Makes the profile and slot choices of the four players consistent.

Parameters:

- `file`: File being checked.
- `slot`: Slot number.

### signonAddFile

```c
void signonAddFile(int *header, int source);
```

Adds the profiles of a save file to the main list.

Parameters:

- `header`: Save file header.
- `source`: Source slot of the file.

### signonFileCount

```c
int signonFileCount(Signon *s);
```

Counts the profiles of a save file list.

Parameters:

- `s`: Start of the list of 16 profiles.

Returns: Number of profiles.

### signonFileDelete

```c
void signonFileDelete(Signon *s, int idx);
```

Removes a profile from a save file list and shifts the rest down.

Parameters:

- `s`: Start of the list of 16 profiles.
- `idx`: Index to remove.

### signonFileSize

```c
int signonFileSize(void);
```

Gets the size of a profile file on the memory card.

Returns: Size in bytes.

### signonDelete

```c
void signonDelete(int idx);
```

Removes a profile from the main list and fixes the player assignments.

Parameters:

- `idx`: Index to remove.

### signonCount

```c
int signonCount(void);
```

Counts the profiles in the main list.

Returns: Number of profiles.

### signonMemCount

```c
int signonMemCount(void);
```

Counts the profiles that came from the memory card.

Returns: Number of profiles.

### signonSet

```c
void signonSet(int idx, int val);
```

Assigns a profile to a player.

Parameters:

- `idx`: Player index.
- `val`: Profile index, or -1 for none.

### signonMake

```c
void signonMake(void);
```

Allocates and clears the main profile list at boot.

### debugsignon

```c
void debugsignon(void);
```

Debug hook that lists the profiles once a second.

---

## Related

- Uses: [signon_layout](../../include/signon_layout.md)
- Used By: none
- Related Blobs: none
