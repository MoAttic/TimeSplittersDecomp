<!-- cakeunbake:generated, do not edit by hand -->

Prev | [Up](../Home.md) | [Next](bg_layout.md)

# anim_layout

Source: `include/anim_layout.h`

## Data

### struct AnimChr

```c
struct AnimChr
```

Pointer hazard: curAnimSlot1 and curAnimSlot2 dereference the character record without the null test that curAnim and curAnimBases make.

An animated character prop as read by the current-animation queries.

Behavior:

- Wraps the Prop so that anim.h and its callers have a struct tag to name. prop.ob is the model instance, prop.timer the stance variant index (multiplied by 11 and added to locomotion animation ids) and prop.door the character record. A character record with mode 0 takes the stance variant offset on animation ids 3 to 13 and 113 to 123.

### struct AhuOb

```c
struct AhuOb
```

View of a character prop holding the hit reaction timer and the rotations it produces.

Behavior:

- animHitReact only sets the timer. calMatrices runs animHitReactUpdate while it is positive, which counts it down and writes the two rotation matrices and bone indices that calMatrices then multiplies into the pose. The record is a Prop: cur is Prop::ob, mtx0 overlays the first matrix slot (matrixA), mtx1 is matrixB and bone0 and bone1 are parentIndex and childIndex. time and padcc lie in the bytes that Prop leaves to align matrixA, so Prop names no member for the timer.

Note: The -1 written to bone0 and bone1 when the timer expires is overwritten later in the same call.

### struct EadTrack

```c
struct EadTrack
```

One bone or part track of a loaded animation file, giving its sample encoding and sample data.

Behavior:

- Records follow the file header at a 16-byte boundary. loadAnimation sets data and x16 in place; extractAnimData reads type and data. Each sample is 3 translation floats and 4 quaternion floats.

### struct AnimEntry

```c
struct AnimEntry
```

Header view of a loaded animation file as stored in the pAnimations table.

Behavior:

- loadAnimation registers the aligned file data in pAnimations and the memory stays with the file loader. setAnimProp then overwrites the fourth word with property flags.

Note: The fourth word holds the right foot tag in the file; loadAnimation saves it to animRightTag before the flags replace it.

## Functions

None.

---

## Related

- Uses: [enemy_layout](enemy_layout.md), [ob_layout](ob_layout.md), [prop_layout](prop_layout.md)
- Used By: [chr_layout](chr_layout.md), [anim](../src/anim/anim.md), [ob](../src/ob/ob.md)
- Related Blobs: none
