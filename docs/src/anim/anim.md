<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../../include/zoombox_layout.md) | [Up](../../Home.md) | [Next](../bg/bg.md)

# anim

Source: `src/anim/anim.c`

## Data

### struct AnimEntry

```c
struct AnimEntry
```

No docblock yet.

### struct Skeleton

```c
struct Skeleton
```

No docblock yet.

### struct CalOb

```c
struct CalOb
```

No docblock yet.

### struct AnimKeyEntry

```c
struct AnimKeyEntry
```

No docblock yet.

### struct AnimKeyRef

```c
struct AnimKeyRef
```

No docblock yet.

### struct EadAnim

```c
struct EadAnim
```

No docblock yet.

### struct EarAnim

```c
struct EarAnim
```

No docblock yet.

## Functions

### animUpdate

```c
void animUpdate(AnimUpdateOb *ob);
```

Advances the animation state of a model for one frame and refreshes its matrices. Returns early when the model has no parts or the current player is not set up.

Parameters:

- `ob`: Update record holding the model and its owning prop.

### calPropMatrices

```c
void calPropMatrices(PropOb *ob, float scale);
```

Samples a prop animation at its current frame and builds the part matrices. Blends the two nearest keyframes and clamps at the end frame.

Parameters:

- `ob`: Prop whose animation state is sampled.
- `scale`: Scale applied to the translation channels.

### alignAnim

```c
static inline unsigned int alignAnim(unsigned int offset);
```

Rounds an offset up to the next 16 byte boundary.

Parameters:

- `offset`: Offset in bytes.

Returns: The offset aligned up to 16.

### loadAnimation

```c
void loadAnimation(const char *name, int index);
```

Loads an animation file, fixes up its track and key pointers in place and registers it in the animation table.

Parameters:

- `name`: Path of the animation file.
- `index`: Slot of the animation table to fill.

### setAnimProp

```c
void setAnimProp(int idx, int prop);
```

Stores the property flags of an animation table entry.

Parameters:

- `idx`: Animation table slot.
- `prop`: New property flag word.

### getAnimation

```c
AnimEntry *getAnimation(int idx);
```

Looks up an animation table entry.

Parameters:

- `idx`: Animation table slot.

Returns: The animation entry.

### calGlobalMatrices

```c
void calGlobalMatrices(CalOb *ob, float (*mtx)[16], int idx, int parent);
```

Walks the part tree and multiplies each local matrix by its parent to get global matrices. Recurses over children and siblings.

Parameters:

- `ob`: Model being posed.
- `mtx`: Matrix array indexed by part matrix index.
- `idx`: Part to start at.
- `parent`: Parent part, or negative for the root.

### calDoubleFillets

```c
void calDoubleFillets(CalDoubleOb *ob, int idx, float t);
```

Blends the matrices of fillet parts between two animation poses. Recurses down the part tree.

Parameters:

- `ob`: Model holding both poses.
- `idx`: Part to start at.
- `t`: Blend weight from 0 to 1.

### calDoubleFilletTrans

```c
void calDoubleFilletTrans(CalDoubleOb *ob, int idx);
```

Copies the translation of each fillet part child into the fillet matrix. Recurses down the part tree.

Parameters:

- `ob`: Model holding the pose.
- `idx`: Part to start at.

### getKeyFrames

```c
void getKeyFrames(int i, AnimKeyRef *r, float endFrame, int *keyLo, int *keyHi);
```

Finds the keyframes that bracket a frame. A frame of zero or a single frame animation gives key 0 for both.

Parameters:

- `i`: Track index.
- `r`: Animation and frame reference.
- `endFrame`: Last frame of the animation.
- `keyLo`: Receives the lower keyframe index.
- `keyHi`: Receives the upper keyframe index.

### setAnim

```c
void setAnim(AnimProp *p, int n, float blend, float speed);
```

Switches a prop to another animation with a blend. Does nothing while frames are not updating or while a non interruptible animation is still playing. A prop flagged 16 skips the blend.

Parameters:

- `p`: Animated prop.
- `n`: Animation table slot to play.
- `blend`: Blend time from the old animation.
- `speed`: Playback speed.

### eadCopy

```c
static inline void eadCopy(float *out, float *d);
```

Copies the seven channel floats of one animation sample.

Parameters:

- `out`: Destination sample.
- `d`: Source sample.

### extractAnimData

```c
void extractAnimData(void *object, AnimEntry *animation, int track, int frame, float *out, float scale);
```

Reads the channels of one track at a frame into a sample, by track type. Scales the translation by the given factor.

Parameters:

- `object`: Animation model the track belongs to.
- `animation`: Animation holding the tracks.
- `track`: Track index.
- `frame`: Frame to read.
- `out`: Receives the seven channel sample.
- `scale`: Translation scale.

### extractAnimRoot

```c
void extractAnimRoot(EarOb *ob, float *outx, float *outz, float *frames, int mode);
```

Computes the root motion offset of the model animation over a frame range. The mode picks the start and end frames.

Parameters:

- `ob`: Character holding the model.
- `outx`: Receives the x offset.
- `outz`: Receives the z offset.
- `frames`: Frame range, updated by the call.
- `mode`: Range selection mode.

### extractAnimRootData

```c
void extractAnimRootData(EarOb *ob, int anim, float *outx, float *outz, float *frames, int mode);
```

Computes the root motion offset of a named animation slot over a frame range. Like extractAnimRoot but for any slot.

Parameters:

- `ob`: Character whose scale is used.
- `anim`: Animation table slot.
- `outx`: Receives the x offset.
- `outz`: Receives the z offset.
- `frames`: Frame range, updated by the call.
- `mode`: Range selection mode.

### anim_LoadMatrix

```c
void anim_LoadMatrix(int idx);
```

Loads a matrix from the matrix array as the modelview.

Parameters:

- `idx`: Index into the matrix array, 64 bytes each.

### anim_SetMatrixArray

```c
void anim_SetMatrixArray(void *arr);
```

Sets the matrix array that anim_LoadMatrix reads.

Parameters:

- `arr`: Array of 4 by 4 matrices.

### anim_SetModelview

```c
void anim_SetModelview(void *mtx, int mode);
```

Pushes or replaces the modelview matrix. Bit 1 of the mode pushes a new stack level and bit 2 multiplies by the current top.

Parameters:

- `mtx`: Matrix to apply.
- `mode`: Combination of the push and multiply bits.

### anim_PopModelview

```c
void anim_PopModelview(void);
```

Pops one level of the modelview stack and clears the offset.

### anim_GetModelview

```c
float *anim_GetModelview(void);
```

Gets the matrix at the top of the modelview stack.

Returns: The current modelview matrix.

### curAnim

```c
int curAnim(AnimChr *a, int slot);
```

Maps an animation slot to the one that plays for this character. Applies the variant offset for the swapped slot ranges and the alternate range for mode 1.

Parameters:

- `a`: Character animation state.
- `slot`: Base animation slot.

Returns: The resolved animation slot.

### curAnimBases

```c
int curAnimBases(AnimChr *a, int slot);
```

Tests whether the current animation is a variant of the given base slot. Compares modulo the 11 slot variant stride.

Parameters:

- `a`: Character animation state.
- `slot`: Base animation slot.

Returns: Nonzero when the current animation belongs to the slot.

### curAnimSlot1

```c
int curAnimSlot1(AnimChr *a, int slot);
```

Tests the first animation slot of the character against a base slot after the variant mapping.

Parameters:

- `a`: Character animation state.
- `slot`: Base animation slot.

Returns: Nonzero when the first slot matches.

### curAnimSlot2

```c
int curAnimSlot2(AnimChr *a, int slot);
```

Tests the second animation slot of the character against a base slot after the variant mapping.

Parameters:

- `a`: Character animation state.
- `slot`: Base animation slot.

Returns: Nonzero when the second slot matches.

### curAnimComplete

```c
int curAnimComplete(CurAnim *a);
```

Tells whether the current animation has finished. Reads the completion flag of whichever slot is active.

Parameters:

- `a`: Current animation record.

Returns: Nonzero when the animation is complete.

### curAnimSpeed

```c
void curAnimSpeed(CurAnim *a, float speed);
```

Sets the playback speed of the current animation. Quirk: a negative stored speed is cleared first, then overwritten by the argument anyway.

Parameters:

- `a`: Current animation record.
- `speed`: New speed.

### animHitReact

```c
void animHitReact(AnimHitReact *anim);
```

Starts the hit reaction for 0.3 time units.

Parameters:

- `anim`: Animation state of the hit character.

### animHitReactUpdate

```c
void animHitReactUpdate(AhuOb *a);
```

Counts the hit reaction timer down by the frame time and clamps it at zero. Uses 50 Hz in the EU build and 60 Hz otherwise.

Parameters:

- `a`: Animation state of the hit character.

### loadSkeleton

```c
void loadSkeleton(int idx, int arg);
```

Allocates the buffers of a skeleton slot and marks it in use.

Parameters:

- `idx`: Skeleton slot.
- `arg`: Skeleton file name pointer stored for later loading.

### animRestart

```c
void animRestart(void);
```

Restarts the animation module. Does nothing.

### animReset

```c
void animReset(void);
```

Loads the front end animations when the level is the front end level 102. Does nothing for other levels.

### animMake

```c
void animMake(void);
```

Loads the animation pack, both skeletons and every game animation file into the animation table.

### animTest

```c
void animTest(void *object);
```

Walks the animation table and samples every animation as a check. Skips a few unused slots.

Parameters:

- `object`: Animation model sampled against.

---

## Related

- Uses: [anim_layout](../../include/anim_layout.md)
- Used By: none
- Related Blobs: none
