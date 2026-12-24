<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontfx.md) | [Up](../../Home.md) | [Next](gui.md)

# frontred

Source: `src/front/frontred.c`

## Data

None.

## Functions

### frontredReset

```c
void frontredReset(void);
```

Sizes the temporary level menu so that later selection and drawing know where the list ends.

Behavior:

- Counts the entries of `levels` up to the first null name and stores the count in `numlevels`. It does not reset `curselect`.

Note: Runs when level 101 is reset.

### frontredEnd

```c
void frontredEnd(void);
```

Provides the teardown hook of the temporary level menu, which holds nothing to release.

Behavior:

- Does nothing and has no side effects. It is called when level 101 ends.

### frontredTick

```c
void frontredTick(void);
```

Lets the first controller pick a level from the temporary menu and leave for it.

Behavior:

- Reads the new presses of player 0. Down and up move `curselect` within the list without wrapping. Cross or Start writes the level number of the selected entry to `lvend`, which ends the current level.

Invariants:

- `frontredReset` MUST have run so that `numlevels` matches `levels`.

### frontredGfx

```c
void frontredGfx(void);
```

Shows the temporary level menu with the current choice highlighted.

Behavior:

- Sets the blend mode (2 on US 1.1, 1 elsewhere) without restoring it, then prints the title and every entry name from `levels` near the top left of `window`. The entry at `curselect` is drawn bright and the others dim.

Note: Outside US 1.1 every entry name is a dash placeholder, so the list shows no level names.

---

## Related

- Uses: [include/frontred](../../include/frontred.md)
- Used By: none
- Related Blobs: none
