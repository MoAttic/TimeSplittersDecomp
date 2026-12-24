<!-- cakeunbake:generated, do not edit by hand -->

[Prev](newlib_reent.md) | [Up](../Home.md) | [Next](pad.md)

# ob_layout

Source: `include/ob_layout.h`

## Data

### struct Light

```c
struct Light
```

Lighting view of a light record: position, direction, colour and intensity.

Behavior:

- bglights entries are cast to it by bglightGet and the lighting update. It aliases an ObBgLight in loaded model data and is only read through this type. A light affects points within 20 units.

### struct ObVifChunk

```c
struct ObVifChunk
```

Descriptor of one draw chunk of a model part.

Behavior:

- Elements of the arrays at ObPart::chunks, loaded model data ended by a negative format. Used to build the VIF and DMA lists.

### struct ObGeometry

```c
struct ObGeometry
```

The six vertex arrays of one geometry set of a model part.

Behavior:

- Embedded twice in ObPart. The arrays are loaded model data relocated by obRelocate; ob.c reads them for bounds, collision polygons, vertex transforms and DMA references, and rewrites positions, bind bytes and normals in place when vertices are moved into bone space, so that must run only once per loaded model.

### struct OgProp

```c
struct OgProp
```

Prop flag word as instance drawing reads it.

Behavior:

- obInstGfx casts ObInst::owner to this; the prop system owns the object.

### struct ObPart

```c
struct ObPart
```

One part record of a loaded model: hierarchy links, chunk lists, lights and two geometry sets.

Behavior:

- The numparts records precede the model header, so the first is found at header minus numparts. Loaded with the model file; obRelocate fixes its pointers, and obCalcPartBounds stores a heap allocated ObChunkBounds array in its last word. obRelocate views the same 80 bytes as RlPart.

### struct ObTexInfo

```c
struct ObTexInfo
```

One entry of a model's texture list.

Behavior:

- Lives in the model file, or in a heap copy made by obLoadTextures for embedded textures. The loader rewrites offset, and a value of -1 ends the list.

### struct ObLightOwner

```c
struct ObLightOwner
```

Prop fields that bullet and explosion lighting reads and caches: id and last explosion light.

Behavior:

- bgBulletGetClosest reaches it through ObInst::owner. The prop system owns the object; builds other than US 1.1 write the cache.

### struct ObInstDel

```c
struct ObInstDel
```

The words of a model instance that are cleared to delete it.

Behavior:

- obInstDelete writes through it and counts the freed slot in num_deleted_instances; obInstNew reuses a slot whose first word is 0. The heap memory the instance used is not freed here.

### struct ObFlashState

```c
struct ObFlashState
```

Instance of a muzzle flash prop, seen for its part mask.

Behavior:

- Reached through ObFlash::state; read only by bgBulletGetClosest.

### struct ObFlash

```c
struct ObFlash
```

Muzzle flash prop of a hand, seen for its instance pointer.

Behavior:

- Reached through ObHand::flash; the prop system owns it.

### struct ObHand

```c
struct ObHand
```

One hand of a player as lighting reads it: flash prop and position.

Behavior:

- Embedded in ObPlayer::hand; bgBulletGetClosest passes it to gunGetBulletType and uses pos as the light position.

### struct ObPlayer

```c
struct ObPlayer
```

Player record as object lighting sees it: velocity, both hands and the inverse view matrix.

Behavior:

- players is an array of these owned by the player system; ob.c only reads it. The size matters because players is indexed by player number.

### struct ObBullet

```c
struct ObBullet
```

A light emitting bullet as instance lighting sees it: list links, colour and position.

Behavior:

- bulletGetClosest returns pointers to the bullet system's records; MuzzleFlashBullet is a static one that bgBulletGetClosest refills for muzzle flashes and explosions, so its contents last only until the next call.

### struct ObModel

```c
struct ObModel
```

Header of a loaded model, located after its array of part records.

Behavior:

- Loaded with the model file and relocated by obLoad. obPrecalcGfxData allocates the four per part pointer tables. All instances of a model share it.

### struct ObInst

```c
struct ObInst
```

Pointer hazard: obInstNew does not check the slot count against max_instances.

One placed instance of a model: owner prop and drawing overrides.

Behavior:

- obReset allocates the pool obinstances (300 entries of 328 bytes, 20 on level 102); obInstNew takes a slot and obInstDelete frees it. The model pointer is the first word, and other views name the remaining offsets (LightInstance, ObSkeletonInstance, ObInstAnim, ObLineInst).

### struct LightTest

```c
struct LightTest
```

A candidate light for one point with its offset and squared distance.

Behavior:

- The three statics test1 to test3 are rotated by bglightGet to keep the two nearest; the returned pointers are valid until the next call.

### struct Lighting

```c
struct Lighting
```

Prop fields that cache the two nearest lights of its instance.

Behavior:

- Reached through LitInst::lighting. bglightGet rewrites the cache about once every eight frames per instance, or when a cached light is 20 units or more away.

### struct LitInst

```c
struct LitInst
```

Instance view used by the light search to reach the owner's light cache.

Behavior:

- bglightGet receives instances as this type and derives the slot number from their position in obinstances, so its size must equal the instance size.

### struct LightSource

```c
struct LightSource
```

Prop fields that instance lighting reads: kind, id, position, yaw and light preset.

Behavior:

- Reached through LightInstance::source; the prop system owns the object and ob.c only reads it.

### struct LightInstance

```c
struct LightInstance
```

Instance view used to compute and store its per frame lighting.

Behavior:

- obInstLightUpdate reads the model, matrices and source and writes the direction and colour outputs, which obInstNew places in scratchpad memory. It keeps smoothed light positions and colours in the instance between frames.

### struct ObBounds

```c
struct ObBounds
```

Axis aligned bounding box in part space.

Behavior:

- The first member of ObChunkBounds, filled by obCalcChunkBounds and tested by obInstLineTest.

### struct ObPolygon

```c
struct ObPolygon
```

A convex collision polygon: vertex count, normal and vertex index list.

Behavior:

- Built from the triangle strips and merged by obMergeChunkPolys; the final polygons and their indices share one output block with the other chunks of a part. obInstLineTest reads them.

### struct ObChunkBounds

```c
struct ObChunkBounds
```

Collision record of one model chunk: bounding box and merged polygons.

Behavior:

- obCalcPartBounds allocates one array per part and stores it in the part record; decal code reads the same records as DecalFace.

### struct ObMerge

```c
struct ObMerge
```

Working state of the three pass polygon merge over the chunks of one part.

Behavior:

- obCalcPartBounds keeps it on its stack. Pass 0 finds the scratch size, pass 1 sizes the output, pass 2 writes it. The two scratch buffers are one allocation freed afterwards; the output block stays with the part.

### struct RlPart

```c
struct RlPart
```

Model part record as twenty pointer sized words for relocation.

Behavior:

- obRelocate adds the file load address to every nonzero pointer word and clears the chunk bounds word.

### struct ObDoubleBuffer

```c
struct ObDoubleBuffer
```

Instance view holding per frame DMA lists and vertex colour buffers, so that colours can change while the last frame draws.

Behavior:

- obPrecalcDbufGfxData, called from room lighting on first use, heap allocates the tables, lists and buffers; index 0 or 1 in each table is the frame.

### struct ObBones

```c
struct ObBones
```

Bone to part matrix mapping of a skinned model, with two saved bone matrices.

Behavior:

- obBindSkeleton allocates it and its arrays the first time a model is bound and caches it in the prop table entry for later instances.

### struct Skeleton

```c
struct Skeleton
```

One entry of the skeletons table: working buffers and the file name of a character skeleton.

Behavior:

- loadSkeleton fills slot 0 (male) and 1 (female) from animMake, allocating both buffers with memAlloc pool 2. The object code binds instances to an entry and loads arg as animation slot 2 to pose them.

### struct ObSkeletalModel

```c
struct ObSkeletalModel
```

Prop table entry as instance creation reads it: model, skeleton number and cached bones.

Behavior:

- obInstNew receives it from the prop system; obBindSkeleton stores the bone mapping in it.

### struct ObSkeletonInstance

```c
struct ObSkeletonInstance
```

Instance view of the skeleton and bone mapping pointers.

Behavior:

- obBindSkeleton sets both; obInstNew clears them for unskinned instances. Neither pointed object is owned by the instance.

### struct ObInstAnim

```c
struct ObInstAnim
```

Animation state of an instance as reset when a new animation is set.

Behavior:

- obInstSetAnim writes it. The words are the two animation slots that anim.c reads as AnimSlot a and b.

### struct ObMatrix

```c
struct ObMatrix
```

A 4x4 float matrix with translation in the last row.

Behavior:

- Used by value for stack temporaries and as the element type of instance matrix arrays.

### struct ObMatrixAlignment

```c
struct ObMatrixAlignment
```

Instance view used to copy posed bone matrices to part matrices.

Behavior:

- matrixAlign walks the model's parts through it and records the bone mapping.

### struct Pose

```c
struct Pose
```

Position and rotation of one bone.

Behavior:

- extractAnimData fills one on relocateParts' stack; it is stored in the skeleton and turned into a scratchpad matrix.

### struct ObLineOwner

```c
struct ObLineOwner
```

Prop fields a line test needs to bring the line into model space.

Behavior:

- Reached through ObLineInst::owner; the prop system owns it.

### struct ObLineInst

```c
struct ObLineInst
```

Instance fields used to test a line against a model's collision polygons.

Behavior:

- obInstLineTest reads it and records the instance as the possible last hit; callers must keep it alive while that record is used.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [em_layout](em_layout.md), [preload_layout](preload_layout.md)
- Used By: [anim_layout](anim_layout.md), [bg_layout](bg_layout.md), [gun_layout](gun_layout.md), [ob](../src/ob/ob.md)
- Related Blobs: none
