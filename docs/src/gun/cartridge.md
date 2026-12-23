<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bullet.md) | [Up](../../Home.md) | [Next](gun.md)

# cartridge

Source: `src/gun/cartridge.c`

## Data

### struct MatrixValue

```c
struct MatrixValue
```

No docblock yet.

### enum Motion

```c
enum Motion
```

No docblock yet.

### struct CaseHand

```c
struct CaseHand
```

No docblock yet.

### struct CaseView

```c
struct CaseView
```

No docblock yet.

### struct CaseGun

```c
struct CaseGun
```

No docblock yet.

### struct CaseChr

```c
struct CaseChr
```

No docblock yet.

## Functions

### cartridgesRestart

```c
void cartridgesRestart(void);
```

Clears the cartridge group.

### cartridgesReset

```c
void cartridgesReset(void);
```

Resets the cartridge module, the same as a restart.

### cartridgesEnd

```c
void cartridgesEnd(void);
```

Deletes the prop of every live cartridge.

### addCartridge

```c
void addCartridge(int player, int remote, int type, CaseHand *hand, CaseView *view, CaseGun *gun, CaseChr *chr);
```

Spawns an ejected shell casing for a shot. It uses the first person view data for the local player and the hand data for a remote one. When the ring of 10 is full the oldest casing is dropped. The velocity comes from the barrel direction, a random scatter and the motion of the shooter.

Parameters:

- `player`: Player index. Selects the viewport draw flags.
- `remote`: Nonzero for a character seen by other players.
- `type`: Casing model type. Unknown types spawn nothing.
- `hand`: Hand data with the barrel points.
- `view`: First person view data.
- `gun`: Gun data with spread and scale.
- `chr`: Character data that holds the owner prop.

Note: Quirk: register pins keep the original codegen. The type table is also read through a linked offset.

### cartridgesTick

```c
void cartridgesTick(void);
```

Moves every live casing each frame. It applies gravity, bounces off the floor height, damps the sideways speed, spins the model and removes casings older than 100 frames.

Note: Quirk: the EU build uses stronger gravity and a faster spin, and an asm macro loads the rest threshold from the type table.

---

## Related

- Uses: [cartridge_layout](../../include/cartridge_layout.md)
- Used By: none
- Related Blobs: none
