<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bullet_layout.md) | [Up](../Home.md) | [Next](car_layout.md)

# cam_layout

Source: `include/cam_layout.h`

## Data

### struct CamVec

```c
struct CamVec
```

Three-component float vector for camera positions and directions.

Behavior:

- Value type used by the camera update for eye, target, up and look vectors and for line-test results. It owns nothing.

### struct CamPlayer

```c
struct CamPlayer
```

The camera's view of a player record: identity, body and view vectors, camera position and the matrix pointers.

Behavior:

- camTick reads and writes it through currentplayer once per frame. It repoints the four matrix pointers to the static buffer selected by the player index and the double-buffer flag mnum, so the matrices are not owned by the record. Members that neither the camera nor the debug menu use follow PlayerRecord, which covers the same memory.

## Functions

None.

---

## Related

- Uses: [credits_layout](credits_layout.md), [player_layout](player_layout.md), [prop_layout](prop_layout.md)
- Used By: [decal_layout](decal_layout.md), [front_mpg_layout](front_mpg_layout.md), [particle_layout](particle_layout.md), [specialfx_layout](specialfx_layout.md), [starfield_layout](starfield_layout.md), [cam](../src/cam/cam.md)
- Related Blobs: none
