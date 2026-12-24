<!-- cakeunbake:generated, do not edit by hand -->

[Prev](car_layout.md) | [Up](../Home.md) | [Next](challenge_layout.md)

# cartridge_layout

Source: `include/cartridge_layout.h`

## Data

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

## Functions

None.

---

## Related

- Uses: [gun_layout](gun_layout.md)
- Used By: [cartridge](../src/gun/cartridge.md), [gun](../src/gun/gun.md)
- Related Blobs: none
