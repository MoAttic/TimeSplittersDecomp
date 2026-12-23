<!-- cakeunbake:generated, do not edit by hand -->

[Prev](challenge.md) | [Up](../../Home.md) | [Next](demo.md)

# cheats

Source: `src/game/cheats.c`

## Data

### struct UnlockDef

```c
struct UnlockDef
```

No docblock yet.

### struct CheatDef

```c
struct CheatDef
```

No docblock yet.

## Functions

### cheatsUpdate

```c
void cheatsUpdate(void);
```

Recomputes which cheats are unlocked.

### cheatsChrSelect

```c
int cheatsChrSelect(void);
```

Gets the constant flag word that enables the character select cheat.

Returns: The constant 8199.

### cheatsArcade

```c
int cheatsArcade(void);
```

Collects the unlocked cheats that apply to arcade mode.

Returns: Bit mask of arcade cheats.

### cheatsStory

```c
int cheatsStory(void);
```

Collects the unlocked cheats that apply to story mode.

Returns: Bit mask of story cheats.

### cheatsMake

```c
void cheatsMake(void);
```

Clears the selected and allowed cheats at boot.

### cheatsReset

```c
void cheatsReset(void);
```

Sets the allowed cheats for the level being started from the game mode.

Note: Cheats are off for the game flags 0x2020.

---

## Related

- Uses: [cheats_layout](../../include/cheats_layout.md)
- Used By: none
- Related Blobs: none
