<!-- cakeunbake:generated, do not edit by hand -->

[Prev](car_layout.md) | [Up](../Home.md) | [Next](challenge_layout.md)

# cartridge_layout

Source: `include/cartridge_layout.h`

## Data

### struct CartridgeProp

```c
struct CartridgeProp
```

Pointer hazard: The struct is shorter than the real prop. addCartridge also writes 1 to the word at byte 0x8c, and both spawn paths read three floats at byte 0x70 of the owner prop as its previous position. Only pointers from the prop system MUST be used as this type.

Partial view of a world prop as the shell casing code uses it: room, draw flags, model, position, velocity and rotation.

Behavior:

- A casing's prop is created by propNew in addCartridge and released with propDelete by cartridgesEnd, by the ring overflow path and by age expiry in cartridgesTick. The same view is laid over the shooter's prop (position and rotation) and over the first person view model prop (rotation).

### struct Cartridge

```c
struct Cartridge
```

One ejected shell casing in flight, with the state needed to tumble it, bounce it on a floor and expire it.

Behavior:

- Lives in a slot of CartridgeGroup.items. addCartridge fills the slot and creates its prop; the slot is released once age reaches 100 frames, when the ring is full or when the level ends.

Invariants:

- prop is non-null for each slot inside the live range of the ring.

### struct CartridgeGroup

```c
struct CartridgeGroup
```

Pointer hazard: cartridgesRestart clears the ring without deleting props; cartridgesEnd MUST run first if the props are still live.

Fixed ring buffer of ten shell casings shared by all shooters.

Behavior:

- The only instance is cartridge_groups, cleared by cartridgesRestart. addCartridge appends at (next + num) modulo 10 and drops the oldest entry when full; cartridgesTick expires entries from the front.

Invariants:

- num is between 0 and 10 and next is between 0 and 9.

### struct MatrixValue

```c
struct MatrixValue
```

A matrix word readable as a float or as a pointer.

Behavior:

- Used by cartridgesTick to zero the translation words of the casing's draw matrix, only through the float member.

### enum Motion

```c
enum Motion
```

Integer overlay used to zero a casing's velocity and spin words when it comes to rest.

Behavior:

- cartridgesTick casts the float arrays vel and spin to this type and stores Stopped, which writes the bit pattern of 0.0f.

### struct CaseHand

```c
struct CaseHand
```

Hand data of a shooting character as addCartridge reads it: a type code and the two barrel points.

Behavior:

- View over gun module hand data, passed by the caller (gun.c passes it as HandCaseRec). Not owned by the casing code. The points are used when the shooter is remote; the type is checked on the local path.

### struct CaseModelState

```c
struct CaseModelState
```

First person view data of the firing gun: the view model prop and the two barrel points.

Behavior:

- View over the gun module's firing state (gun.c passes CaseFireState). Used by addCartridge only for a local shooter.

### struct CaseGun

```c
struct CaseGun
```

Per-gun casing ejection parameters.

Behavior:

- View over gun module data (gun.c passes GunCaseRec), read by addCartridge and not modified.

### struct CaseChr

```c
struct CaseChr
```

View of the shooting character used to find the prop that owns the gun.

Behavior:

- Passed to addCartridge as the shooter (gun.c passes a GunChr). The casing inherits this prop's frame movement and takes its Y position as the floor height.

### struct CartridgePlayer

```c
struct CartridgePlayer
```

View of the current player record that exposes the player's world prop to the casing code.

Behavior:

- The type of the currentplayer global as declared by cartridge.h. The player record is owned by the game; this module only reads it, including a matrix pointer at byte 0x6ec through a raw cast.

## Functions

None.

---

## Related

- Uses: none
- Used By: [cartridge](../src/gun/cartridge.md)
- Related Blobs: none
