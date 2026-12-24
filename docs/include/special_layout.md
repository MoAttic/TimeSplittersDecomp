<!-- cakeunbake:generated, do not edit by hand -->

[Prev](soundtool_layout.md) | [Up](../Home.md) | [Next](specialfx_layout.md)

# special_layout

Source: `include/special_layout.h`

## Data

### struct SpecialObModel

```c
struct SpecialObModel
```

Model header view used by the animated scenery props: part count and texture slot.

Behavior:

- Reached through SpecialOb model. The part records lie numparts * 80 bytes before the header.

### struct SpecialOb

```c
struct SpecialOb
```

View of a scenery prop's object instance: model and matrix array.

Behavior:

- Reached through SpecialProp ob. The prop tick functions rewrite the matrices each frame.

### struct SpecialProp

```c
struct SpecialProp
```

View of a prop used as animated or interactive level scenery, dispatched on its id.

Behavior:

- specialPropNew creates it with propNew and gives it a data block: from the 25-entry level array or, for temporary props, the 50-entry pool. specialPropDelete releases a pool slot and deletes the prop.

Note: A damage callback is stored at offset 0x190 through a raw offset.

### struct WaterGroup

```c
struct WaterGroup
```

One vertex range record of a water part, used to size the wave weight array.

Behavior:

- An array of these belongs to the model; vtxlistWaterxyzPre walks it until the next record's marker is negative.

### struct WaterPart

```c
struct WaterPart
```

80-byte model part of a water surface as read by the wave weight precomputation.

Behavior:

- Lies before the model header; vtxlistWaterxyzPre reads part 0 only.

### struct WaterPreloadTexture

```c
struct WaterPreloadTexture
```

View of a preloaded texture entry giving its texture number for the water animation frames.

Behavior:

- waterPropNew looks up the 16 water textures and copies each number into watertexinfo.

### struct SpecialModelPart

```c
struct SpecialModelPart
```

80-byte scenery model part giving the source vertex streams that are deformed each frame.

Behavior:

- Lies before the model header. The tick functions read the streams and write deformed copies into override chunks, leaving the model data unchanged.

### struct SwingData

```c
struct SwingData
```

Pendulum state of a swinging prop inside its data block.

Behavior:

- swingProp integrates one axis per call; the damage and wind code add to velocity.

### struct Spaceship1Part

```c
struct Spaceship1Part
```

View of a model part giving the second vertex stream of the first spaceship.

Behavior:

- spaceship1PropTick reads it to build a shifted copy in an override chunk.

### struct HologramChr

```c
struct HologramChr
```

Character record viewed for its state and prop, used for proximity tests by scenery.

Behavior:

- special.c declares chrinfo as an array of these. hologramPropTick and liftPropTick scan lvnumplayers plus numactivechars records.

### struct LiftData

```c
struct LiftData
```

State of the lift prop inside its data block.

Behavior:

- specialPropNew initialises it for id 278; liftPropTick moves the prop between its base position and target on a 14 second cycle.

### struct PlanetSpawnData

```c
struct PlanetSpawnData
```

Colour gradient and vertical scale of the planet spawn effect inside its data block.

Behavior:

- planetspawnPropTick builds vertex colours that blend by height and scales the matrix.

### struct WaterParameters

```c
struct WaterParameters
```

One wave parameter for each of the three water props.

Behavior:

- Constant tables copied to locals by vtxlistWaterxyzPre.

### struct WaterTextureInfo

```c
struct WaterTextureInfo
```

One frame of the animated water texture.

Behavior:

- The watertexinfo array of 16 is filled by waterPropNew; waterPropTick picks a frame every 5 game frames.

### struct SwingVector

```c
struct SwingVector
```

A three float vector used for swing axes and rotation angles of impact handling.

Behavior:

- Copied from constant tables or zeroed locally by the damage and wind code.

## Functions

None.

---

## Related

- Uses: none
- Used By: [special](../src/prop/special.md)
- Related Blobs: none
