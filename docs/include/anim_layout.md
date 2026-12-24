<!-- cakeunbake:generated, do not edit by hand -->

Prev | [Up](../Home.md) | [Next](bg_layout.md)

# anim_layout

Source: `include/anim_layout.h`

## Data

### struct Skeleton

```c
struct Skeleton
```

One entry of the skeletons table: working buffers and the file name of a character skeleton.

Behavior:

- loadSkeleton fills slot 0 (male) and 1 (female) from animMake, allocating both buffers with memAlloc pool 2. The object code binds instances to an entry and loads arg as animation slot 2 to pose them.

### struct CalModel

```c
struct CalModel
```

Model header giving the part and matrix counts that the animation code needs.

Behavior:

- The table of numparts records of 80 bytes (ObPart) lies immediately before this header in the loaded model. animUpdate and the part tree walkers only read it.

Invariants:

- The part table starts exactly numparts * 80 bytes below the header.

### struct AnimSlot

```c
struct AnimSlot
```

Playback state of one of the two animations of a character: id, time, sampled root motion, speed and turn progress.

Behavior:

- AnimObject holds slot a (current) and slot b (blending in). setAnim resets a slot when starting an animation, calMatrices advances it and copies b over a when the blend ends.

### struct AnimObject

```c
struct AnimObject
```

Pointer hazard: mtx is not null-checked by the identity loop of animUpdate, nor skeleton by the fillet and root motion code.

Animation-related part of a prop's model instance: matrices, skeleton, current and incoming animation slots, blend timing and owner.

Behavior:

- setAnim starts animations here, calMatrices advances and blends them each update, extractAnimData samples with the skeleton, calPropMatrices plays slot a and writes the first matrix, and the fillet functions write fillet matrices. The prop's instance owns it.

Invariants:

- b.anim is non-zero only while a blend from a to b is pending.

### struct AnimChr

```c
struct AnimChr
```

Pointer hazard: curAnimSlot1 and curAnimSlot2 dereference the character record without the null test that curAnim and curAnimBases make.

An animated character prop as read by the current-animation queries.

Behavior:

- Wraps the Prop so that anim.h and its callers have a struct tag to name. prop.ob is the model instance, prop.timer the stance variant index (multiplied by 11 and added to locomotion animation ids) and prop.door the character record. A character record with species 0 takes the stance variant offset on animation ids 3 to 13 and 113 to 123.

### struct AhuOb

```c
struct AhuOb
```

View of a character prop holding the hit reaction timer and the rotations it produces.

Behavior:

- animHitReact only sets the timer. calMatrices runs animHitReactUpdate while it is positive, which counts it down and writes the two rotation matrices and bone indices that calMatrices then multiplies into the pose.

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
- Used By: [chr_layout](chr_layout.md), [anim](../src/anim/anim.md)
- Related Blobs: none
