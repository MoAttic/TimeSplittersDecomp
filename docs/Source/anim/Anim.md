<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MmFiles) | [Up](Home) | [Next](Bg)

# Anim

Source: `src/anim/anim.c`

## Data

### struct AnimEntry

```c
struct AnimEntry
```

No docblock yet.

### struct AnimCurUnk58

```c
struct AnimCurUnk58
```

No docblock yet.

### struct CurAnim

```c
struct CurAnim
```

No docblock yet.

### struct AnimChrSub

```c
struct AnimChrSub
```

No docblock yet.

### struct AnimChr

```c
struct AnimChr
```

No docblock yet.

### struct Skeleton

```c
struct Skeleton
```

No docblock yet.

### struct AnimUpdateChr

```c
struct AnimUpdateChr
```

No docblock yet.

### struct AnimUpdateProp

```c
struct AnimUpdateProp
```

No docblock yet.

### struct AnimUpdateModel

```c
struct AnimUpdateModel
```

No docblock yet.

### struct AnimUpdateOb

```c
struct AnimUpdateOb
```

No docblock yet.

### struct CalModel

```c
struct CalModel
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

### struct PropState

```c
struct PropState
```

No docblock yet.

### struct PropOb

```c
struct PropOb
```

No docblock yet.

### struct EadTrack

```c
struct EadTrack
```

No docblock yet.

### struct EadAnim

```c
struct EadAnim
```

No docblock yet.

### struct CalPart

```c
struct CalPart
```

No docblock yet.

### struct CalDoubleAlt

```c
struct CalDoubleAlt
```

No docblock yet.

### struct CalDoubleOb

```c
struct CalDoubleOb
```

No docblock yet.

### struct AnimSlot

```c
struct AnimSlot
```

No docblock yet.

### struct AnimObject

```c
struct AnimObject
```

No docblock yet.

### struct AnimActor

```c
struct AnimActor
```

No docblock yet.

### struct AnimProp

```c
struct AnimProp
```

No docblock yet.

### struct EadSkel

```c
struct EadSkel
```

No docblock yet.

### struct EadModel

```c
struct EadModel
```

No docblock yet.

### struct EarTrack

```c
struct EarTrack
```

No docblock yet.

### struct EarAnim

```c
struct EarAnim
```

No docblock yet.

### struct EarSkel

```c
struct EarSkel
```

No docblock yet.

### struct EarModel

```c
struct EarModel
```

No docblock yet.

### struct EarChr

```c
struct EarChr
```

No docblock yet.

### struct EarOb

```c
struct EarOb
```

No docblock yet.

### struct AnimHitReact

```c
struct AnimHitReact
```

No docblock yet.

### struct AhuSub

```c
struct AhuSub
```

No docblock yet.

### struct AhuCur

```c
struct AhuCur
```

No docblock yet.

### struct AhuOb

```c
struct AhuOb
```

No docblock yet.

## Functions

### animUpdate

```c
void animUpdate(AnimUpdateOb *ob);
```

No docblock yet.

### calPropMatrices

```c
void calPropMatrices(PropOb *ob, float scale);
```

No docblock yet.

### alignAnim

```c
static inline unsigned int alignAnim(unsigned int offset);
```

No docblock yet.

### loadAnimation

```c
void loadAnimation(const char *name, int index);
```

No docblock yet.

### setAnimProp

```c
void setAnimProp(int idx, int prop);
```

No docblock yet.

### getAnimation

```c
AnimEntry *getAnimation(int idx);
```

No docblock yet.

### calGlobalMatrices

```c
void calGlobalMatrices(CalOb *ob, float (*mtx)[16], int idx, int parent);
```

No docblock yet.

### calDoubleFillets

```c
void calDoubleFillets(CalDoubleOb *ob, int idx, float t);
```

No docblock yet.

### calDoubleFilletTrans

```c
void calDoubleFilletTrans(CalDoubleOb *ob, int idx);
```

No docblock yet.

### getKeyFrames

```c
void getKeyFrames(int i, AnimKeyRef *r, float endFrame, int *k0, int *k1);
```

No docblock yet.

### setAnim

```c
void setAnim(AnimProp *p, int n, float blend, float speed);
```

No docblock yet.

### eadCopy

```c
static inline void eadCopy(float *out, float *d);
```

No docblock yet.

### extractAnimData

```c
void extractAnimData(void *object, AnimEntry *animation, int track, int frame, float *out, float scale);
```

No docblock yet.

### extractAnimRoot

```c
void extractAnimRoot(EarOb *ob, float *outx, float *outz, float *frames, int mode);
```

No docblock yet.

### extractAnimRootData

```c
void extractAnimRootData(EarOb *ob, int anim, float *outx, float *outz, float *frames, int mode);
```

No docblock yet.

### anim_LoadMatrix

```c
void anim_LoadMatrix(int idx);
```

No docblock yet.

### anim_SetMatrixArray

```c
void anim_SetMatrixArray(void *arr);
```

No docblock yet.

### anim_SetModelview

```c
void anim_SetModelview(void *mtx, int mode);
```

No docblock yet.

### anim_PopModelview

```c
void anim_PopModelview(void);
```

No docblock yet.

### anim_GetModelview

```c
float *anim_GetModelview(void);
```

No docblock yet.

### curAnim

```c
int curAnim(AnimChr *a, int slot);
```

No docblock yet.

### curAnimBases

```c
int curAnimBases(AnimChr *a, int slot);
```

No docblock yet.

### curAnimSlot1

```c
int curAnimSlot1(AnimChr *a, int slot);
```

No docblock yet.

### curAnimSlot2

```c
int curAnimSlot2(AnimChr *a, int slot);
```

No docblock yet.

### curAnimComplete

```c
int curAnimComplete(CurAnim *a);
```

No docblock yet.

### curAnimSpeed

```c
void curAnimSpeed(CurAnim *a, float speed);
```

No docblock yet.

### animHitReact

```c
void animHitReact(AnimHitReact *anim);
```

No docblock yet.

### animHitReactUpdate

```c
void animHitReactUpdate(AhuOb *a);
```

No docblock yet.

### loadSkeleton

```c
void loadSkeleton(int idx, int arg);
```

No docblock yet.

### animRestart

```c
void animRestart(void);
```

No docblock yet.

### animReset

```c
void animReset(void);
```

No docblock yet.

### animMake

```c
void animMake(void);
```

No docblock yet.

### animTest

```c
void animTest(void *object);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
