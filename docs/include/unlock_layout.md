<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ungetc_layout.md) | [Up](../Home.md) | [Next](vfprintf_layout.md)

# unlock_layout

Source: `include/unlock_layout.h`

## Data

### struct ChallengeStat

```c
struct ChallengeStat
```

A pair of words in the saved challenge table as the unlock rules see it, starting at a best score.

Behavior:

- Read from the stats block returned by statsGet. The stats storage is owned by the sign on system.

Note: The pair is shifted by one word against the played and score records used elsewhere.

### struct SaveData

```c
struct SaveData
```

View of a saved stats block giving story best times per level and the challenge scores.

Behavior:

- The pointer returned by statsGet cast to this type by the unlock tests; only read.

### struct UnlockDef

```c
struct UnlockDef
```

One unlock rule: what kind of progress is tested and with which values.

Behavior:

- Static data in unlock.c, evaluated by unlockedEx. A nonzero type is also satisfied by the unlock all cheat.

### struct UnlockSet

```c
struct UnlockSet
```

A counted list of unlock rules that must all be met.

Behavior:

- Tested by unlockedset.

### struct UnlockStoryEntry

```c
struct UnlockStoryEntry
```

One story mission as the unlock test reads the story table, mainly for its level number.

Behavior:

- Elements of the static storydata table, which the front end reads as StoryEntry. The member set differs between the US 1.1 build and the others.

## Functions

None.

---

## Related

- Uses: none
- Used By: [unlock](../src/game/unlock.md)
- Related Blobs: none
