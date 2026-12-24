<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sscanf_layout.md) | [Up](../Home.md) | [Next](stats.md)

# starfield_layout

Source: `include/starfield_layout.h`

## Data

### struct Fire

```c
struct Fire
```

One of the fifty space fire particles of level 17, as six floats with the last word also read as a colour.

Behavior:

- The static array spacefires is seeded by starfieldRestart and advanced and drawn by starfieldGfx while room 47 is visible.

### struct Star

```c
struct Star
```

A moving star particle of the level 17 sky, reused by each of the three star volumes with its own mapping to position.

Behavior:

- The static array stars holds 200; starfieldRestart seeds them and starfieldGfx advances dy by dz times the frame time, calling setStar when it wraps.

### struct StarOrigin

```c
struct StarOrigin
```

Centre point of one of the three star volumes.

Behavior:

- The constants starOrigin11, starOrigin47 and starOrigin16 are copied to a local in starfieldGfx when their room is visible; the C position arithmetic repeats the values as literals and does not read the local.

## Functions

None.

---

## Related

- Uses: [cam_layout](cam_layout.md), [dmatag](dmatag.md)
- Used By: [starfield](../src/fx/starfield.md)
- Related Blobs: none
