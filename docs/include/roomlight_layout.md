<!-- cakeunbake:generated, do not edit by hand -->

[Prev](refill_layout.md) | [Up](../Home.md) | [Next](sdr_main.md)

# roomlight_layout

Source: `include/roomlight_layout.h`

## Data

### struct RoomProp

```c
struct RoomProp
```

Lighting view of the prop that draws a room.

Behavior:

- Entries of roomprops, indexed by room number from 1; created by bg.c, not owned by the lighting code.

### struct LightBuffer

```c
struct LightBuffer
```

48-byte per part record of an instance's override table.

Behavior:

- Allocated for all room parts by roomlightReset; obInstLight stores the colour buffer it filled there.

### struct RoomLightSet

```c
struct RoomLightSet
```

Object instance view used to retint a room's vertex colours.

Behavior:

- obInstLight casts the room's instance to it; the precalculated double buffers are built on first use by obPrecalcDbufGfxData.

### struct RoomLight

```c
struct RoomLight
```

Live animated light of one room.

Behavior:

- Array allocated by roomlightReset with bgNumRooms + 1 entries indexed by room; entry 0 is unused. roomlightTick animates it and roomlightSet changes it.

### struct RoomLightInitial

```c
struct RoomLightInitial
```

Starting light settings of one room of a tile level.

Behavior:

- Array allocated by bg.c (as BgInitialLight), one per room with room 1 first; the pointer is 0 on other levels.

### struct Override

```c
struct Override
```

One 24-byte half of a part's lighting override record.

Behavior:

- roomlightRestart zeroes two of these per room part; obInstLight later writes colour pointers through the LightBuffer view.

### struct LightPart

```c
struct LightPart
```

80-byte model part record as room lighting reads it.

Behavior:

- The records precede the model header; read only.

### struct RoomLightData

```c
struct RoomLightData
```

Instance view used to attach the override table at level start.

Behavior:

- Overlays the room instance; roomlightRestart points list into the shared overrides block, which roomlightReset allocates.

## Functions

None.

---

## Related

- Uses: none
- Used By: [roomlight](../src/fx/roomlight.md)
- Related Blobs: none
