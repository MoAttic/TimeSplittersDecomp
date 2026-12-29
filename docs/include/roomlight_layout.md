<!-- cakeunbake:generated, do not edit by hand -->

[Prev](refill_layout.md) | [Up](../Home.md) | [Next](sdr_main.md)

# roomlight_layout

Source: `include/roomlight_layout.h`

## Data

### struct RoomLightBufferState

```c
struct RoomLightBufferState
```

The two words of an instance that start at ObInst.active: the double buffer state.

Behavior:

- obInstLight reaches it through the address of active and flips index on each retint.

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

- roomlightRestart zeroes two of these per room part; obInstLight later writes colour pointers through ObGeometry, which has the same size.

## Functions

None.

---

## Related

- Uses: [ob_layout](ob_layout.md), [prop_layout](prop_layout.md)
- Used By: [roomlight](../src/fx/roomlight.md)
- Related Blobs: none
