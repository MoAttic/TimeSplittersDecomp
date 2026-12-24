<!-- cakeunbake:generated, do not edit by hand -->

Prev | [Up](../Home.md) | [Next](bg_layout.md)

# anim_layout

Source: `include/anim_layout.h`

## Data

### struct AnimCurUnk58

```c
struct AnimCurUnk58
```

View of the loaded skeleton record that an animation object points to at offset 0x58, used to read the skeleton slot number.

Behavior:

- Overlays a Skeleton entry, which loadSkeleton fills at animMake time. curAnim, curAnimSlot1, curAnimSlot2, curAnimBases and setAnim read only mode. The record is owned by the skeletons table.

### struct CurAnim

```c
struct CurAnim
```

View of a prop's animation object that exposes the playing and incoming animation ids, their completion flags and the current playback speed.

Behavior:

- Same memory as AnimObject, reached through AnimChr cur. curAnim and its variants compare slot1 and flag with a mapped animation id, curAnimComplete picks a completion flag and curAnimSpeed writes speed.

### struct AnimChrSub

```c
struct AnimChrSub
```

View of a character record that exposes the character mode, which decides whether stance variant offsets apply.

Behavior:

- Reached through AnimChr sub, which is the prop's character record at offset 0x160. The character code owns it; the curAnim functions only read it.

### struct AnimChr

```c
struct AnimChr
```

Pointer hazard: curAnimSlot1 and curAnimSlot2 dereference sub without the null test that curAnim and curAnimBases make.

View of an animated character prop as read by the current-animation queries.

Behavior:

- Overlays a Prop. curAnim, curAnimBases, curAnimSlot1 and curAnimSlot2 map a base animation id through the stance bank and skeleton before comparing it. The prop system owns it.

### struct AnimUpdateChr

```c
struct AnimUpdateChr
```

View of a character record used by animUpdate to test the character mode.

Behavior:

- Reached through AnimUpdateProp chr and only read. A character prop whose mode is not 3 gets full skeletal matrices from calMatrices.

### struct AnimUpdateProp

```c
struct AnimUpdateProp
```

View of the prop that owns a model instance, used by animUpdate to choose between posing the skeleton and resetting matrices.

Behavior:

- Reached through AnimUpdateOb prop and only read by animUpdate. The prop system owns it.

Note: The pointer at offset 0x160 refers to different data per prop type: calMatrices reads it as corpse data for type 4096 and as a character record otherwise.

### struct AnimUpdateModel

```c
struct AnimUpdateModel
```

Model header view giving the number of matrices that animUpdate resets.

Behavior:

- Overlays the loaded ObModel header reached through AnimUpdateOb model. It is read-only here.

Note: The member named numparts sits at the offset of ObModel numMatrices; the part count is the first word, named kind here.

### struct AnimUpdateOb

```c
struct AnimUpdateOb
```

Pointer hazard: mtx is not null-checked before the identity loop.

View of a model instance passed to animUpdate, holding its model, matrix array, current animation id and owning prop.

Behavior:

- Callers pass a prop's object instance. animUpdate either hands it to calMatrices or sets every matrix to identity. The matrix array belongs to the instance and is overwritten each update.

### struct CalModel

```c
struct CalModel
```

Model header as used by the part tree walkers, which find the part table from the part count.

Behavior:

- The table of numparts records of 80 bytes (CalPart) lies immediately before this header in the loaded model. The header is read-only for the walkers.

Invariants:

- The part table starts exactly numparts * 80 bytes below the header.

### struct PropState

```c
struct PropState
```

Playback state of a single animation on a model instance, as sampled by calPropMatrices: animation id, time, root motion and completion.

Behavior:

- Embedded in PropOb at the position of animation slot a, with the same layout as AnimSlot. calPropMatrices advances frame and updates delta, prev and complete.

### struct PropOb

```c
struct PropOb
```

View of a prop model instance with one animation, the input of calPropMatrices.

Behavior:

- The front end passes a stage prop's object instance. calPropMatrices advances state, writes the sampled rotation and translation into the first matrix and then composes the part hierarchy.

Note: Every track of the animation is written into the first matrix, so the last track wins.

### struct EadTrack

```c
struct EadTrack
```

One bone or part track of a loaded animation file, giving its sample encoding and sample data.

Behavior:

- Records follow the file header at a 16-byte boundary. loadAnimation sets data and x16 in place; extractAnimData reads type and data. Each sample is 3 translation floats and 4 quaternion floats.

### struct CalPart

```c
struct CalPart
```

One 80-byte node of a model's part tree, giving its role, matrix and links to child and sibling.

Behavior:

- The records are stored just before the model header and are walked recursively from index 0 by calGlobalMatrices, calDoubleFillets and calDoubleFilletTrans. Read-only there.

### struct CalDoubleAlt

```c
struct CalDoubleAlt
```

View of a skeleton record giving its matrix buffer as the second input of fillet blending.

Behavior:

- Reached through CalDoubleOb alt, the instance's skeleton pointer. The buffer is the 1152-byte block allocated by loadSkeleton.

### struct CalDoubleOb

```c
struct CalDoubleOb
```

View of a skeletal model instance used to build its fillet matrices.

Behavior:

- calDoubleFillets and calDoubleFilletTrans walk the parts and write fillet matrices into u.mtx. The instance owns that array.

Note: calDoubleFillets passes alt, child and weight to calInbetweenMatrix, which only copies the child's current matrix into the fillet matrix.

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

Animation-related part of a character's model instance: skeleton, current and incoming animation slots and blend timing.

Behavior:

- Reached through AnimProp ob. setAnim starts animations here, calMatrices advances and blends them each update and extractAnimData samples with its skeleton. The prop's instance owns it.

Invariants:

- b.anim is non-zero only while a blend from a to b is pending.

### struct AnimActor

```c
struct AnimActor
```

View of a character record with the fields setAnim needs: type, skeletal mode, scale and aim angles.

Behavior:

- Reached through AnimProp actor. The character code owns it; setAnim reads it and clears the aim angles when a death animation starts.

### struct AnimProp

```c
struct AnimProp
```

Pointer hazard: Values of the actor mode above 2 make setAnim use animation id -1, which then indexes pAnimations out of range.

View of an animated character prop, the subject of setAnim.

Behavior:

- Overlays a Prop. setAnim reads its animation object, position, heading, stance variant and character record, and lowers pos[1] by the vertical root offset.

### struct EadSkel

```c
struct EadSkel
```

View of a skeleton record giving its rest pose and slot number to the track sampler.

Behavior:

- Overlays a Skeleton entry reached through EadModel skel. extractAnimData reads it to apply the female skeleton's scale and, in US 1.1, its rest translations.

### struct EadModel

```c
struct EadModel
```

View of a model instance giving extractAnimData its skeleton and current animation id.

Behavior:

- extractAnimData casts its object argument to this type. It is read-only.

### struct EarTrack

```c
struct EarTrack
```

Track record of an animation file as read for root motion offsets; same layout as EadTrack.

Behavior:

- extractAnimRoot and extractAnimRootData read only the first track of an animation, using type and data.

### struct EarSkel

```c
struct EarSkel
```

View of a skeleton record used by the root motion functions to detect the female skeleton.

Behavior:

- Overlays a Skeleton entry reached through EarModel skel and is only read.

### struct EarModel

```c
struct EarModel
```

View of a character's animation object giving its skeleton and current animation id for root motion.

Behavior:

- Reached through EarOb model. extractAnimRoot reads anim to pick the animation; both root functions read skel.

### struct EarChr

```c
struct EarChr
```

View of a character record exposing the model scale used on root motion offsets.

Behavior:

- Reached through EarOb chr; only read.

### struct EarOb

```c
struct EarOb
```

View of a character prop passed to the root motion functions.

Behavior:

- Overlays a Prop. extractAnimRoot and extractAnimRootData read the animation object and the character record; enemy and player code use the results to set playback speed.

### struct AnimHitReact

```c
struct AnimHitReact
```

View of a character prop exposing the hit reaction timer.

Behavior:

- animHitReact is called on a damaged prop and only sets the timer; calMatrices runs animHitReactUpdate while it is positive.

### struct AhuSub

```c
struct AhuSub
```

View of a model instance's bone table giving the two matrices twisted by a hit reaction.

Behavior:

- Overlays ObBones reached through AhuCur sub and is read by animHitReactUpdate.

### struct AhuCur

```c
struct AhuCur
```

View of a character's animation object that exposes its bone table.

Behavior:

- Reached through AhuOb cur and only read during a hit reaction.

### struct AhuOb

```c
struct AhuOb
```

View of a character prop holding the hit reaction timer and the rotations it produces.

Behavior:

- animHitReactUpdate counts time down and writes the two rotation matrices and bone indices; calMatrices then multiplies them into the pose while the timer is running.

Note: The -1 written to bone0 and bone1 when the timer expires is overwritten later in the same call.

### struct AnimEntry

```c
struct AnimEntry
```

Header view of a loaded animation file as stored in the pAnimations table.

Behavior:

- loadAnimation registers the aligned file data in pAnimations and the memory stays with the file loader. setAnimProp then overwrites the fourth word with property flags.

Note: The fourth word holds the right foot tag in the file; loadAnimation saves it to animRightTag before the flags replace it.

### struct CalOb

```c
struct CalOb
```

Minimal view of a model instance for calGlobalMatrices, which needs only the model header.

Behavior:

- calPropMatrices and the object code cast their instances to it. The matrix array is passed to the function separately.

### struct Skeleton

```c
struct Skeleton
```

One entry of the skeletons table: working buffers and the file name of a character skeleton.

Behavior:

- loadSkeleton fills slot 0 (male) and 1 (female) from animMake, allocating both buffers with memAlloc pool 2. The object code binds instances to an entry and loads arg as animation slot 2 to pose them.

## Functions

None.

---

## Related

- Uses: none
- Used By: [chr_layout](chr_layout.md), [anim](../src/anim/anim.md)
- Related Blobs: none
