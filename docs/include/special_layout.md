<!-- cakeunbake:generated, do not edit by hand -->

[Prev](soundtool_layout.md) | [Up](../Home.md) | [Next](specialfx_layout.md)

# special_layout

Source: `include/special_layout.h`

## Data

### struct SpecialData

```c
struct SpecialData
```

The 148 byte state block of a special prop: the words every prop shares and the ones only some ids use.

Behavior:

- specialPropNew takes a block from the level array or the temporary pool, clears it and fills it by id. The prop keeps it in its type data pointer until specialPropDelete releases a pool slot.

### struct HologramChr

```c
struct HologramChr
```

Character record viewed for its state and prop, used for proximity tests by scenery.

Behavior:

- special.c declares chrinfo as an array of these. hologramPropTick and liftPropTick scan lvnumplayers plus numactivechars records.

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

- Uses: [prop_layout](prop_layout.md)
- Used By: [special](../src/prop/special.md)
- Related Blobs: none
