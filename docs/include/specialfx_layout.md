<!-- cakeunbake:generated, do not edit by hand -->

[Prev](special_layout.md) | [Up](../Home.md) | [Next](sprintf_layout.md)

# specialfx_layout

Source: `include/specialfx_layout.h`

## Data

### struct SpecialFxProp

```c
struct SpecialFxProp
```

View of a prop created or faded by the spawn and special effects.

Behavior:

- Effect code creates effect props with specialPropNew or takes the spawning character's prop, rewrites their transform and data, and deletes them according to type.

### struct SpecialFxTexture

```c
struct SpecialFxTexture
```

View of a preloaded texture entry giving the texture number of an effect texture.

Behavior:

- specialfxRestart looks up the electric and blast textures and keeps their numbers.

### struct FxManual

```c
struct FxManual
```

View of a manual particle system: its particle count, transform and per-particle arrays.

Behavior:

- particleNewManual owns the object; specialfx fills the particles once at creation and rotates or scales the matrix each tick. specialfxFree releases it with particleFree.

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

### struct FxTag

```c
struct FxTag
```

DMA tag appended to the display list by the effect quad renderer.

Behavior:

- fxRef and quadRenderAligned fill the tag at gfxtag and advance it.

### struct FxTexture

```c
struct FxTexture
```

One 40-byte texture entry of the current texture buffer, holding its selection packet.

Behavior:

- quadRenderAligned links the packet of the chosen texture into the display list with 8 quadwords.

### struct FxBuffer

```c
struct FxBuffer
```

View of the current texture buffer that reaches its texture entry table.

Behavior:

- thistexbuf is declared with this type in the effect code and only read.

### struct SpecialFxPlayer

```c
struct SpecialFxPlayer
```

View of the current player record giving the camera data used by effect drawing.

Behavior:

- currentplayer is declared with this type in the effect code and only read.

### struct SpawnChr

```c
struct SpawnChr
```

View of a character record passed to specialfxNewSpawn.

Behavior:

- Gives the team for the colour choice and the prop to fade.

### struct SpecialfxGameParms

```c
struct SpecialfxGameParms
```

View of the game parameters with the game type and option flags used by spawn effects.

Behavior:

- curgameparms is declared with this type in the effect code and only read.

## Functions

None.

---

## Related

- Uses: none
- Used By: [specialfx](../src/fx/specialfx.md)
- Related Blobs: none
