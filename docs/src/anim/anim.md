<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../../include/zoombox_layout.md) | [Up](../../Home.md) | [Next](../bg/bg.md)

# anim

Source: `src/anim/anim.c`

## Data

### struct AnimKeyEntry

```c
struct AnimKeyEntry
```

The head of a loaded animation as the sampling and keyframe code reads it.

Behavior:

- Overlays an entry of pAnimations after loadAnimation has turned its offsets into pointers. Read-only here.

### struct AnimKeyRef

```c
struct AnimKeyRef
```

The head of an animation state: which animation plays and how far in it is.

Behavior:

- getKeyFrames reads it through the state of a prop.

### struct PartMatrix

```c
struct PartMatrix
```

One part matrix of an instance, as sixteen floats or as rows.

Behavior:

- calMatrices writes the translation through it.

### struct EadAnim

```c
struct EadAnim
```

The header of an animation file as loadAnimation and extractAnimData see it.

Behavior:

- loadAnimation fills endFrame, keys and tracks in place inside the loaded file.

### struct EarAnim

```c
struct EarAnim
```

The header of a loaded animation as the root motion functions see it.

Behavior:

- The same layout as EadAnim with the track records typed as EadTrack. Read-only.

## Functions

### animUpdate

```c
void animUpdate(AnimUpdateOb *ob);
```

Pointer hazard: A special prop with a null matrix array falls through to the identity loop, which writes through that null pointer unless the slot is 1.

Refreshes the part matrices of a prop model for one frame.

Behavior:

- Does nothing when the model is null, the current player's matrix pointer (word 441) is null or the model has no parts. A type 8 prop whose chr kind is not 3, and a type 16 or 4096 prop with an id below 80, goes to calMatrices if it has a matrix array. Any other model keeps its matrices when its animation slot is 1, else every part matrix is set to identity.

Parameters:

- `ob`: Model instance with its matrix array and owning prop; ob->prop MUST be valid when the model has parts.

### calMatrices

```c
void calMatrices(AnimUpdateOb *ob);
```

Original bug: A non-looping blend target that runs past its end is set to the end time of slot a's animation, not its own.
Original bug: When a looping blend target wraps, its previous root position is moved by the first key minus the first key, so it does not move; slot a uses first minus last.

Poses the part matrices of an animated character or prop for one frame.

Behavior:

- Copies the prop's yawMax to its yaw, then advances slot a and, while a blend is pending, slot b. Once the blend time is up it copies b over a, clears blend, weight, fraction and b.anim and sets blendDone. Slerps the keyframe rotations into ob's part matrices, applies the turn-on-the-spot heading, the hit reaction and the part tree, then the fillets, aim pitch, size cheats and root movement. animUpdate is its caller in this unit.

Parameters:

- `ob`: Model instance with its matrix array and owning prop.

Note: Only parts of characters below lvnumplayers, of corpses and of props with a bit of 0xf000000 are all posed. Other props get their first track alone.

### calPropMatrices

```c
void calPropMatrices(PropOb *ob, float scale);
```

Advances the animation of a prop and poses its part matrices from the two nearest keyframes.

Behavior:

- Adds updateframesf * speed / 60 seconds (50 in EU) to the time, wrapping looping animations (property bit 1) and clamping others at the end, and sets the complete flag. On a loop it shifts the previous root position by the first minus last key. Slerps rotations, converts them into the first matrix, chains the part tree with calGlobalMatrices, then sets the root delta (property bit 2) or zeroes it.

Parameters:

- `ob`: Prop whose animation state is advanced and whose matrices are written; its animation slot MUST be loaded.
- `scale`: Factor applied to sampled translations.

Note: Outside US 1.1, returns after advancing the time when prop flag 0x100 is set or no bit of 0xf000000 is set. US 1.1 takes translation from the lower key without interpolating.
Note: Every track writes the same first matrix, so only the last track's pose remains there.

### alignAnim

```c
static inline unsigned int alignAnim(unsigned int offset);
```

Rounds an offset or address up to the next 16 byte boundary.

Behavior:

- Pure arithmetic with no side effects.

Parameters:

- `offset`: Offset or address in bytes.

Returns: offset rounded up to a multiple of 16.

### loadAnimation

```c
void loadAnimation(const char *name, int index);
```

Pointer hazard: The file pointer is not checked for null. The header is read at the 16 byte aligned address while the other pointers are computed from the raw address, so the buffer MUST be 16 byte aligned.

Loads an animation file, turns its layout into pointers and registers it in the animation table.

Behavior:

- Gets the file with fileGetMem, sets the track, key and track data pointers inside the buffer, sets the end time to (frames - 1) / 60 seconds, stores the header tag in animRightTag[index] and stores the header in pAnimations[index].

Parameters:

- `name`: Path of the animation file.
- `index`: Animation table slot to fill; not range checked.

### setAnimProp

```c
void setAnimProp(int idx, int prop);
```

Pointer hazard: No range or null check on the slot.

Sets the property flags of a loaded animation.

Behavior:

- Overwrites the prop word of pAnimations[idx]. Bits read in this file: 1 loops, 2 tracks root motion, 8 cannot be interrupted until complete, 16 switches away without blending, 32 may interrupt such an animation.

Parameters:

- `idx`: Animation table slot; MUST already be loaded.
- `prop`: New property flag word.

### getAnimation

```c
AnimEntry *getAnimation(int idx);
```

Looks up an entry of the animation table.

Behavior:

- Reads pAnimations[idx] without side effects.

Parameters:

- `idx`: Animation table slot; not range checked.

Returns: The entry, or whatever the table holds for a slot that was never loaded.

### calGlobalMatrices

```c
void calGlobalMatrices(CalOb *ob, float (*mtx)[16], int idx, int parent);
```

Pointer hazard: Part and matrix indices are not checked.

Turns local part matrices into global ones by walking the part tree.

Behavior:

- For a part of type 0 with a parent, sets its matrix to parent times itself and makes it the parent of its descendants. Recurses into the child (not for type 3) with that parent and into the next sibling with the original parent.

Parameters:

- `ob`: Instance whose model has the 80 byte part records stored just before its header.
- `mtx`: Matrix array indexed by each part's matrix index, updated in place.
- `idx`: Part to start at.
- `parent`: Part index of the nearest type 0 ancestor, or negative for none.

### calDoubleFillets

```c
void calDoubleFillets(CalDoubleOb *ob, int idx, float t);
```

Pointer hazard: A type 2 part is assumed to have a child.

Builds the matrices of the fillet parts, blending two poses.

Behavior:

- For each type 2 part calls calInbetweenMatrix with t, the child's matrix from the alternate pose, the child's matrix, the part's own matrix, ob and the part's matrix index. Recurses into the child (not for type 3) and the next sibling.

Parameters:

- `ob`: Instance holding the model, the current matrices and the alternate pose.
- `idx`: Part to start at.
- `t`: Blend weight handed to calInbetweenMatrix; the caller in ob.c passes 0.5.

### calDoubleFilletTrans

```c
void calDoubleFilletTrans(CalDoubleOb *ob, int idx);
```

Pointer hazard: A type 2 part is assumed to have a child.

Moves each fillet part matrix to the position of its child.

Behavior:

- For each type 2 part copies elements 12 to 14 of the child's matrix into the part's matrix. Recurses into the child (not for type 3) and the next sibling.

Parameters:

- `ob`: Instance holding the model and its matrices.
- `idx`: Part to start at.

### getKeyFrames

```c
void getKeyFrames(int i, AnimKeyRef *r, float endFrame, int *keyLo, int *keyHi);
```

Finds the keyframes that bracket the current animation time.

Behavior:

- Gives key 0 for both at time 0 or for a one key animation, and the last key for both at the end time. Otherwise searches backwards for the last key before the time and returns it with its successor, or returns an exactly matching key twice. Gives 0 for both when nothing matches. Key times are stored in 60ths of a second.

Parameters:

- `i`: Ignored on entry; reused as the loop counter.
- `r`: Animation slot and time in seconds; the slot MUST be loaded.
- `endFrame`: Ignored; the end time is read from the animation.
- `keyLo`: Receives the lower keyframe index.
- `keyHi`: Receives the upper keyframe index.

### setAnim

```c
void setAnim(AnimProp *p, int n, float blend, float speed);
```

Pointer hazard: An actor mode other than 0, 1 or 2 gives slot -1 and indexes pAnimations out of bounds.

Starts an animation on a character, either at once or blended from the current one.

Behavior:

- Does nothing when updateframesi is 0, the current slot is 1, or a non interruptible animation (bit 8) is incomplete and n lacks bit 32. Maps n for the variant and female skeleton, sets the turn side, plays a flinch sound for slots 444 to 446 and 460 to 464, resets turn for slots 566 to 606, then writes the current (blend 0) or target animation and shifts p->pos[1] by the root height change. Starting a blend also sets blendStarted.

Parameters:

- `p`: Character prop with its animation object and actor.
- `n`: Base animation slot.
- `blend`: Blend time; 0 switches immediately. Forced to 0 when the current animation has bit 16.
- `speed`: Playback rate, 1.0 being normal.

Note: Outside US 1.1 a blend to the slot already targeted does not first promote that target to current.

### eadCopy

```c
static inline void eadCopy(float *out, float *d);
```

Copies one seven float animation sample.

Behavior:

- Copies d[0] to d[6] into out: translation in 0 to 2 and rotation quaternion in 3 to 6.

Parameters:

- `out`: Destination of seven floats.
- `d`: Source of seven floats.

### extractAnimData

```c
void extractAnimData(void *object, AnimEntry *animation, int track, int frame, float *out, float scale);
```

Pointer hazard: Any other track type leaves out unset and still scales its first three floats.

Samples one track of an animation at a key and scales its translation.

Behavior:

- Reads by track type: 0 one static sample; 2 static translation with a rotation per key; 4 a full first sample, then translation per key with the first rotation; 8 a full sample per key. Female skeletons (mode 1) scale by a further 1.03999, except death slots 566 and up on tracks above 0.

Parameters:

- `object`: Animation object giving the skeleton and current slot.
- `animation`: Loaded animation holding the tracks.
- `track`: Track index; not range checked.
- `frame`: Key index; not range checked.
- `out`: Receives seven floats: translation then quaternion.
- `scale`: Translation scale.

Note: In US 1.1 those death tracks instead take their translation from the skeleton's bone offsets, times scale.

### extractAnimRoot

```c
void extractAnimRoot(EarOb *ob, float *outx, float *outz, float *frames, int mode);
```

Pointer hazard: A mode outside 0 to 2 indexes the track data with -1. A track type other than 0, 2, 4 or 8 leaves both values unset and still scales them.

Gets where the root of the character's current animation starts and ends on one axis.

Behavior:

- Stores the animation's duration, then reads the first and last key translation of track 0 on the chosen axis and scales both by the character scale, times 1.03999 for a female skeleton.

Parameters:

- `ob`: Character prop with its animation object and actor scale.
- `outx`: Receives the value at the first key.
- `outz`: Receives the value at the last key (equal to the first for track types 0 and 2).
- `frames`: Receives the duration in 60ths of a second.
- `mode`: Axis: 0 x, 1 y, 2 z.

### extractAnimRootData

```c
void extractAnimRootData(EarOb *ob, int anim, float *outx, float *outz, float *frames, int mode);
```

Pointer hazard: A mode outside 0 to 2 indexes the track data with -1. A track type other than 0, 2, 4 or 8 leaves both values unset and still scales them.

Gets where the root of a given animation slot starts and ends on one axis.

Behavior:

- Stores the animation's duration, then reads the first and last key translation of track 0 on the chosen axis and scales both by the character scale, times 1.03999 for a female skeleton. Like extractAnimRoot but for any slot.

Parameters:

- `ob`: Character prop giving the skeleton mode and scale.
- `anim`: Animation table slot; MUST be loaded.
- `outx`: Receives the value at the first key.
- `outz`: Receives the value at the last key (equal to the first for track types 0 and 2).
- `frames`: Receives the duration in 60ths of a second.
- `mode`: Axis: 0 x, 1 y, 2 z.

### animLoadMatrix

```c
void animLoadMatrix(int idx);
```

Multiplies a matrix from the bound array onto the modelview.

Behavior:

- Calls animSetModelview in multiply mode on element idx of animMTXarray, so the product becomes current without pushing a stack level.

Parameters:

- `idx`: Index of a 64 byte matrix in the array; not range checked.

### animSetMatrixArray

```c
void animSetMatrixArray(void *arr);
```

Binds the matrix array that animLoadMatrix reads.

Behavior:

- Writes arr to animMTXarray.

Parameters:

- `arr`: Array of 4 by 4 float matrices, kept by pointer.

### animSetModelview

```c
void animSetModelview(void *mtx, int mode);
```

Pointer hazard: The stack depth is not checked.

Loads or multiplies a matrix on the modelview stack, optionally pushing a level.

Behavior:

- With mode bit value 2 writes top times mtx above the top, else copies mtx. With value 1 the result becomes a new stack level. A multiply without push leaves the result one above the top and sets animMTX_offset to 1. Updates animMTX, animMTX_stackpos and animMTX_offset.

Parameters:

- `mtx`: Matrix of 16 floats.
- `mode`: 0 load, 1 push and load, 2 multiply, 3 push and multiply.

Note: Mode 0 overwrites the top without clearing animMTX_offset.

### animPopModelview

```c
void animPopModelview(void);
```

Pointer hazard: Underflow is not checked.

Pops one level of the modelview stack.

Behavior:

- Decrements animMTX_stackpos and clears animMTX_offset.

### animGetModelview

```c
float *animGetModelview(void);
```

Gets the current modelview matrix.

Behavior:

- Reads animMTX at animMTX_stackpos plus animMTX_offset.

Returns: Pointer to the current 16 float matrix inside animMTX.

### curAnim

```c
int curAnim(AnimChr *a, int slot);
```

Tests whether a character is playing, or blending to, a base animation slot.

Behavior:

- Adds 11 per variant for slots 3 to 13 and 113 to 123 when the actor exists with mode 0, and adds 38 to slots 443 to 474 for a female skeleton, then compares with the current and target slots.

Parameters:

- `a`: Character prop with its animation object and actor.
- `slot`: Base animation slot.

Returns: 1 when either slot matches, else 0.

### curAnimBases

```c
int curAnimBases(AnimChr *a, int slot);
```

Original bug: When a variant slot is asked for and neither playing slot is in a variant range, the fallback compares an uninitialized local.

Tests whether a character plays any variant of a base animation slot.

Behavior:

- For a mode 0 actor and slots 3 to 13 or 113 to 123, compares modulo the 11 slot stride, using the current slot if it is in the variant range, else the target slot. Other requests compare both slots, adding 38 to slots 443 to 474 for a female skeleton.

Parameters:

- `a`: Character prop with its animation object and actor.
- `slot`: Base animation slot.

Returns: 1 when it matches, else 0.

### curAnimSlot1

```c
int curAnimSlot1(AnimChr *a, int slot);
```

Pointer hazard: Unlike curAnim, the actor pointer is not checked for null.

Tests whether the current animation of a character is a base slot.

Behavior:

- Adds 11 per variant for slots 3 to 13 and 113 to 123 when the actor mode is 0, and adds 38 to slots 443 to 474 for a female skeleton, then compares with the current slot.

Parameters:

- `a`: Character prop with its animation object and actor.
- `slot`: Base animation slot.

Returns: 1 when the current slot matches, else 0.

### curAnimSlot2

```c
int curAnimSlot2(AnimChr *a, int slot);
```

Pointer hazard: Unlike curAnim, the actor pointer is not checked for null.

Tests whether the blend target animation of a character is a base slot.

Behavior:

- Adds 11 per variant for slots 3 to 13 and 113 to 123 when the actor mode is 0, and adds 38 to slots 443 to 474 for a female skeleton, then compares with the target slot.

Parameters:

- `a`: Character prop with its animation object and actor.
- `slot`: Base animation slot.

Returns: 1 when the target slot matches, else 0.

### curAnimComplete

```c
int curAnimComplete(CurAnim *a);
```

Tells whether the animation now in charge has finished.

Behavior:

- Reads the complete flag of the blend target when one is set, else of the current animation.

Parameters:

- `a`: Animation object of a character.

Returns: The stored complete flag, nonzero once the animation has reached its end or wrapped.

### curAnimSpeed

```c
void curAnimSpeed(CurAnim *a, float speed);
```

Sets the playback rate of the current animation.

Behavior:

- Writes speed to the current animation; the blend target's rate is not changed.

Parameters:

- `a`: Animation object of a character.
- `speed`: New rate, 1.0 being normal.

Note: A negative stored rate is first cleared, then overwritten by speed anyway.

### animHitReact

```c
void animHitReact(Prop *anim);
```

Starts the hit reaction of a prop.

Behavior:

- Sets hitTimer to 0.3 seconds and writes nothing else.

Parameters:

- `anim`: Prop that was hit.

### animHitReactUpdate

```c
void animHitReactUpdate(Prop *a);
```

Advances the hit reaction and builds its two bone rotations.

Behavior:

- Counts hitTimer down by updateframesf / 60 seconds (50 in EU), clamped at 0, picks the two reaction matrix numbers from the model's bones and builds Z rotations in matrixA and matrixB with matrixRotZ. The first angle falls linearly from 20 degrees; the second swings from 17 to -17 degrees above 0.18 s, then eases to 0 with a cubic. calMatrices runs it while hitTimer is positive and multiplies the two rotations into the pose at parentIndex and childIndex. The first rotation is built in the matrixA slot (matrixA, instanceOwner and matrixATail).

Parameters:

- `a`: Character prop; its ob supplies the skeleton.

Note: The -1 written to parentIndex and childIndex at expiry is overwritten in the same call.

### loadSkeleton

```c
void loadSkeleton(int idx, int arg);
```

Prepares a skeleton table slot.

Behavior:

- Allocates 1152 and 512 byte buffers with memAlloc, marks skeletons[idx] in use and records its index and file name.

Parameters:

- `idx`: Skeleton slot; 0 is male and 1 female as set by animMake. Not range checked.
- `arg`: Skeleton file name pointer, passed as an int and stored.

### animRestart

```c
void animRestart(void);
```

Restart hook of the animation module.

Behavior:

- Does nothing.

### animReset

```c
void animReset(void);
```

Loads the extra animations that only the front end needs.

Behavior:

- When lvlevelnum is 102, loads front end files into slots from 617 to 714 with loadAnimation and sets their property flags with setAnimProp. Does nothing on other levels.

### animMake

```c
void animMake(void);
```

Original bug: Slots 112 and 222 load tr_m0f and ctr_m0f again, where the pattern of their neighbours calls for the m2f files.

Loads all game animation data at start up.

Behavior:

- Loads ANIM.PAK with packfileLoad, sets up the male and female skeletons, fills the game animation slots with loadAnimation, sets their property flags with setAnimProp, then calls animRestart.

### animTest

```c
void animTest(void *object);
```

Pointer hazard: Entries are not checked for null, and the range includes slots animMake never loads, such as the front end ones.

Debug sweep that samples the last key of every animation.

Behavior:

- Calls extractAnimData on track 0 for slots 3 to 714, skipping 498 to 512, 565, 586 and 607; the results are discarded.

Parameters:

- `object`: Animation object sampled against.

---

## Related

- Uses: [anim_layout](../../include/anim_layout.md), [include/chr](../../include/chr.md), [chr_layout](../../include/chr_layout.md)
- Used By: none
- Related Blobs: none
