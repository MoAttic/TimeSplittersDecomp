<!-- cakeunbake:generated, do not edit by hand -->

[Prev](special_layout.md) | [Up](../Home.md) | [Next](sprintf_layout.md)

# specialfx_layout

Source: `include/specialfx_layout.h`

## Data

### struct SpecialFxGroup

```c
struct SpecialFxGroup
```

One running special effect: its kind, anchor points, age, random value and the props and particle systems it owns.

Behavior:

- 56 slots in fxgroups. specialfxNew claims a free slot, specialfxGroupsTick ages it and runs the handler for type, and specialfxFree deletes the props and particles and marks it free.

Invariants:

- type is -1 exactly when the slot is free.

### struct SpawnFxGroup

```c
struct SpawnFxGroup
```

Pointer hazard: The completion branch of spawnfxTick reads prop->child without testing prop for null.

One spawn or respawn transition: the prop being faded, its timer and colour.

Behavior:

- 14 slots in spawngroups. specialfxNewSpawn claims one and starts the matching effects, spawnfxTick fades the prop, and specialfxFreeSpawn marks it free.

### struct SpecialFxVector

```c
struct SpecialFxVector
```

A world position or direction passed to the spawn space tests.

Behavior:

- Used by value and by pointer for line tests and wall distances.

### struct SpecialFxPlayer

```c
struct SpecialFxPlayer
```

View of the current player record giving the camera data used by effect drawing.

Behavior:

- currentplayer is declared with this type in the effect code and only read.

## Functions

None.

---

## Related

- Uses: [chr_layout](chr_layout.md), [dmatag](dmatag.md), [game_layout](game_layout.md), [particle_layout](particle_layout.md), [preload_layout](preload_layout.md), [prop_layout](prop_layout.md), [texbuf](texbuf.md)
- Used By: [specialfx](../src/fx/specialfx.md)
- Related Blobs: none
