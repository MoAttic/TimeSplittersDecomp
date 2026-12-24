<!-- cakeunbake:generated, do not edit by hand -->

[Prev](challenge.md) | [Up](../../Home.md) | [Next](demo.md)

# cheats

Source: `src/game/cheats.c`

## Data

### struct CheatDef

```c
struct CheatDef
```

One row of the cheat table: the label of a cheat, the play modes it works in and how it unlocks.

Behavior:

- cheatdefs holds 15 rows. The row index is the bit number of the cheat in unlockedcheats, allowedcheats and selectedcheats.

Invariants:

- `name` (us-1.1) is the label as a literal string, shown on the cheats menu.
- `text_id` (other versions) is the language table index of that label.
- `mode` is a bit mask: bit 0x1 lets the cheat apply in story play and bit 0x2 in arcade play.
- `unlock` is the unlock condition that cheatsUpdate passes to unlockedset. It MUST NOT be null.

## Functions

### cheatsUpdate

```c
void cheatsUpdate(void);
```

Recomputes which cheats the save data has unlocked.

Behavior:

- Rebuilds unlockedcheats, one bit per cheat, with all set when unlock override pcarray[3] is on. On level 102 it also sets allowedcheats to 8199.

### cheatsChrSelect

```c
int cheatsChrSelect(void);
```

Gets the mask of cheats that may apply in front end character views.

Behavior:

- Returns a constant. No side effects.

Returns: 8199, the bits of cheats 0, 1, 2 and 13.

### cheatsArcade

```c
int cheatsArcade(void);
```

Collects the unlocked cheats that work in arcade play.

Behavior:

- Filters unlockedcheats by mode bit 2. No side effects.

Returns: Bit mask of those cheats.

### cheatsStory

```c
int cheatsStory(void);
```

Collects the unlocked cheats that work in story mode.

Behavior:

- Filters unlockedcheats by mode bit 1. No side effects.

Returns: Bit mask of those cheats.

### cheatsMake

```c
void cheatsMake(void);
```

Sets up the cheat state at boot.

Behavior:

- Zeroes selectedcheats and allowedcheats.

### cheatsReset

```c
void cheatsReset(void);
```

Sets the cheats allowed in the level being started.

Behavior:

- Allows none in a demo or challenge (flags 0x2020), else the story mask for game type 7 and the arcade mask for any other.

---

## Related

- Uses: [cheats_layout](../../include/cheats_layout.md)
- Used By: none
- Related Blobs: none
