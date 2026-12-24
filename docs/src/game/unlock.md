<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats.md) | [Up](../../Home.md) | [Next](../gun/bullet.md)

# unlock

Source: `src/game/unlock.c`

## Data

None.

## Functions

### chrPlayable

```c
int chrPlayable(int chr);
```

Tells whether a character can be picked by a player.

Behavior:

- Tests its unlock definition. Unlock override pcarray[1] opens every unlockable character. No side effects.

Parameters:

- `chr`: Character number, 0 through 79.

Returns: 1 when playable, else 0.

### chrAvail

```c
int chrAvail(int chr);
```

Tells whether a character may appear in character lists.

Behavior:

- Characters 20 through 24 follow their own unlocks. Others count when an open bot set holds them or a player may pick them. Override pcarray[2] opens every unlockable one.

Parameters:

- `chr`: Character number, 0 through 79.

Returns: 1 when available, else 0.

### levelAvailSTORY

```c
int levelAvailSTORY(int lvl, int mode);
```

Tells whether a story level may be started.

Behavior:

- Levels 2, 5 and 9 need the first story group cleared, and 8, 24 and 27 the second. All others are open, as is everything under override pcarray[0].

Parameters:

- `lvl`: Level number.
- `mode`: 0 to test the solo records, nonzero the co-op ones.

Returns: 1 when available, else 0.

### levelAvail

```c
int levelAvail(int lvl);
```

Tells whether a level is unlocked for play.

Behavior:

- Story levels follow levelAvailSTORY on the solo records, others their own unlock definition, and 26, 100 and 103 are always open. No side effects.

Parameters:

- `lvl`: Level number.

Returns: 1 when available, else 0, including for unknown levels.

### botsetAvail

```c
int botsetAvail(int idx);
```

Tells whether a bot set is unlocked.

Behavior:

- Set 0 is always open and sets 1 through 7 follow their unlock definitions.

Parameters:

- `idx`: Bot set index.

Returns: 1 when unlocked, else 0.

### challengeModeAvail

```c
int challengeModeAvail(void);
```

Tells whether challenge mode is unlocked.

Behavior:

- Tests its unlock definition. No side effects.

Returns: 1 when unlocked, else 0.

### challengeAvail

```c
int challengeAvail(int chal);
```

Tells whether a challenge is unlocked.

Behavior:

- The first of each set of three is open for sets 0 to 2, and later needs set - 2 earlier sets finished. The second and third need a score on the one before.

Parameters:

- `chal`: Challenge number, 0 through 26.

Returns: 1 when unlocked, else 0.

### unlockedset

```c
int unlockedset(UnlockSet *set);
```

Tells whether every definition of an unlock set is met.

Behavior:

- Tests each with unlockedEx on the solo records. No side effects.

Parameters:

- `set`: Set of definitions.

Returns: 1 when all are met or the set is empty, else 0.

### unlockedEx

```c
int unlockedEx(UnlockDef *def, int mode);
```

Tells whether the current save records meet one unlock definition.

Behavior:

- Tests a level time, a challenge score or a whole story group by the type of the definition. Override val1 meets every definition of nonzero type. No side effects.

Parameters:

- `def`: Definition to test.
- `mode`: 0 to read the solo level times, nonzero the co-op ones.

Returns: 1 when met, else 0.

---

## Related

- Uses: [include/signon](../../include/signon.md), [unlock_layout](../../include/unlock_layout.md)
- Used By: none
- Related Blobs: none
