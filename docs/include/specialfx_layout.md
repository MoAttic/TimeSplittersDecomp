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

## Functions

None.

---

## Related

- Uses: [cam_layout](cam_layout.md), [chr_layout](chr_layout.md), [dmatag](dmatag.md), [game_layout](game_layout.md), [particle_layout](particle_layout.md), [preload_layout](preload_layout.md), [prop_layout](prop_layout.md), [texbuf](texbuf.md)
- Used By: [src/enemy/enemy](../src/enemy/enemy.md), [specialfx](../src/fx/specialfx.md), [player](../src/player/player.md), [.unpin_us_2_0_0_q547091904_prop](../src/prop/.unpin_us_2_0_0_q547091904_prop.md), [.unpin_us_2_0_0_q581263105_prop](../src/prop/.unpin_us_2_0_0_q581263105_prop.md), [.unpin_us_2_0_0_q709438002_prop](../src/prop/.unpin_us_2_0_0_q709438002_prop.md), [.unpin_us_2_0_0_q907171455_prop](../src/prop/.unpin_us_2_0_0_q907171455_prop.md), [src/prop/prop](../src/prop/prop.md)
- Related Blobs: none
