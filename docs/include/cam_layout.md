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

### struct CamProp

```c
struct CamProp
```

View of a level prop as the camera sees it: class, flag word and world position.

Behavior:

- Returned by propGetNext or held by the player record. The camera does not own it. The chase camera clears flag bit 0x20 on the player's own prop for the duration of its line test and then restores the word.

### struct CamPlayer

```c
struct CamPlayer
```

View of the current player record holding the camera angles, projection settings, camera position and matrix pointers.

Behavior:

- camTick reads and writes it through currentplayer once per frame. It repoints the four matrix pointers to the static buffer selected by the player index and the double-buffer flag mnum, so the matrices are not owned by the record.

### struct CamWindow

```c
struct CamWindow
```

View of the global screen window that exposes only its pixel width and height.

Behavior:

- The window module creates and updates the underlying record; camTick only reads width and height to derive the aspect ratio of the projection.

## Functions

None.

---

## Related

- Uses: none
- Used By: [cam](../src/cam/cam.md)
- Related Blobs: none
