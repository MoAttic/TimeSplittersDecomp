<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats.md) | [Up](../../Home.md) | [Next](../gun/bullet.md)

# unlock

Source: `src/game/unlock.c`

## Data

### struct UnlockDef

```c
struct UnlockDef
```

No docblock yet.

### struct UnlockSet

```c
struct UnlockSet
```

No docblock yet.

### struct UnlockStoryEntry

```c
struct UnlockStoryEntry
```

No docblock yet.

## Functions

### chrPlayable

```c
int chrPlayable(int chr);
```

Tells whether a character can be picked as a player.

Parameters:

- `chr`: Character number.

Returns: 1 when playable, else 0.

Note: A cheat flag makes every unlockable character playable.

### chrAvail

```c
int chrAvail(int chr);
```

Tells whether a character is available in the character lists.

Parameters:

- `chr`: Character number.

Returns: 1 when available, else 0.

Note: A cheat flag makes every unlockable character available.

### levelAvailSTORY

```c
int levelAvailSTORY(int lvl, int mode);
```

Tells whether a level is available in story mode.

Parameters:

- `lvl`: Level number.
- `mode`: Story difficulty or mode.

Returns: 1 when available, else 0.

### levelAvail

```c
int levelAvail(int lvl);
```

Tells whether a level is unlocked for play.

Parameters:

- `lvl`: Level number.

Returns: 1 when available, else 0.

### botsetAvail

```c
int botsetAvail(int idx);
```

Tells whether a bot set is unlocked.

Parameters:

- `idx`: Bot set index.

Returns: 1 when unlocked, else 0.

### challengeModeAvail

```c
int challengeModeAvail(void);
```

Tells whether challenge mode is unlocked.

Returns: 1 when unlocked, else 0.

### challengeAvail

```c
int challengeAvail(int chal);
```

Tells whether a challenge is unlocked.

Parameters:

- `chal`: Challenge number, three per set.

Returns: 1 when unlocked, else 0.

### unlockedset

```c
int unlockedset(UnlockSet *set);
```

Tells whether all the definitions of an unlock set are met.

Parameters:

- `set`: Set to test.

Returns: 1 when every definition is met, else 0.

### unlockedEx

```c
int unlockedEx(UnlockDef *def, int mode);
```

Tells whether one unlock definition is met by the save data.

Parameters:

- `def`: Definition to test.
- `mode`: Test mode.

Returns: 1 when met, else 0.

Note: A cheat flag makes every definition count as met.

---

## Related

- Uses: [unlock_layout](../../include/unlock_layout.md)
- Used By: none
- Related Blobs: none
