<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../move/move.md) | [Up](../../Home.md) | [Next](../pad/pad.md)

# ob

Source: `src/ob/ob.c`

## Data

### struct ScratchMatrix

```c
struct ScratchMatrix
```

A scratchpad matrix as floats or as raw words.

Behavior:

- Overlays both views, so a write through one is seen by a read through any type.

## Functions

### v3Normalize

```c
void v3Normalize(float *dst, const float *src);
```

Normalize a 3D vector by dividing by its length.

Behavior:

- MUST write `src` divided by its length into `dst`.

Parameters:

- `dst`: Output vector of 3 floats. MAY alias `src`.
- `src`: Input vector of 3 floats. SHOULD have a nonzero length.

Note: Quirk: a zero vector gives NaN values because there is no length check. The sqrt.s macro emits the R5900 encoding.

### v3NormalizeFaster

```c
void v3NormalizeFaster(float *dst, const float *src);
```

Normalize a 3D vector using one reciprocal and three multiplies.

Behavior:

- MUST write `src` scaled by the reciprocal of its length into `dst`.

Parameters:

- `dst`: Output vector of 3 floats. MAY alias `src`.
- `src`: Input vector of 3 floats. SHOULD have a nonzero length.

### bglightRestart

```c
void bglightRestart(void);
```

Restart the background light list.

Behavior:

- MUST do nothing.

### bglightReset

```c
void bglightReset(void);
```

Clear the background light list and restart it.

Behavior:

- MUST set `numbglights` to 0 and then call bglightRestart.

### bglightAdd

```c
void bglightAdd(ObModel **ob);
```

Pointer hazard: The list keeps pointers into the model, so the model MUST outlive the list.

Add every light of every part of a model to the background light list.

Behavior:

- MUST append a pointer to each part light to `bglights` and MUST drop lights past 300.

Parameters:

- `ob`: Pointer to the model pointer. MUST NOT be null. The parts MUST precede the model in memory.

### bglightGet

```c
void bglightGet(ObInst *inst, float *pos, LightTest **first, LightTest **second);
```

Pointer hazard: The results point at shared static test records that the next call overwrites.

Find the two nearest background lights for an instance.

Behavior:

- MUST reuse the cached pair on seven of every eight frames per instance and MUST search again when a cached light is 20 units away or more. MUST ignore directional lights that face away. The two cached light indices are kept in the owner prop's partIndex and textureIndex.

Parameters:

- `inst`: Lit instance inside `obinstances` whose owner prop stores the two cached indices.
- `pos`: World position of the point to light, 3 floats.
- `first`: Receives the test of the nearest light. Its `light` is null when none is in range.
- `second`: Receives the test of the second nearest light. Its `light` is null when none is in range.

### obDistanceSquared

```c
static inline float obDistanceSquared(float *a, float *b);
```

Squared distance between two points.

Parameters:

- `a`: First point.
- `b`: Second point.

Returns: The squared distance.

### obInterpolate

```c
static inline void obInterpolate(float *d, float *a, float *b, float t);
```

Interpolates between two vectors.

Parameters:

- `d`: Result.
- `a`: Vector at t 0.
- `b`: Vector at t 1.
- `t`: Factor from 0 to 1.

### obLightFlickers

```c
static inline int obLightFlickers(int mode);
```

Tells whether a starting light mode changes the light over time.

Parameters:

- `mode`: Mode of a RoomLightInitial record.

Returns: 1 for the pulse, blink and flicker modes 1 to 3.

### obinstCalcAmbientLight

```c
void obinstCalcAmbientLight(ObInst *inst, float *out);
```

Finds the ambient colour of an instance from the floor below it.

Behavior:

- Reuses the colour kept in the owner prop when that is still good: on three of four frames, for an attached prop, and for a prop that stands still in a room with a constant light. Otherwise it drops a line from just above the prop, tests it against every triangle of the room model, and through a floor portal of the rooms below, and blends the vertex colours of the nearest triangle at the hit point. Grey 0.3 stands for no hit. The result goes to the prop. A player also gets a share of the colour of the muzzle flash, and the override colour of the instance goes on last.

Parameters:

- `inst`: Instance to light. Its owner prop MUST be set.
- `out`: Receives red, green and blue from 0 to 1.

Note: US 1.1 has no case for a detached head, whose position is relative to its first matrix.

### bgBulletGetClosest

```c
Bullet *bgBulletGetClosest(ObInst *inst, float *pos, float *strength);
```

Pointer hazard: The shared muzzle flash record is overwritten by each call.

Find the bullet or explosion that lights an instance most strongly.

Behavior:

- MUST prefer the gun muzzle flash when the owner is in room 201 to 204, a player room. Otherwise MUST pick the closest bullet or explosion and write its strength.

Parameters:

- `inst`: Lit instance with an owner record.
- `pos`: World position of the point to light, 3 floats.
- `strength`: Receives the light strength. It MAY stay unwritten when the return is null.

Returns: The lighting bullet, or the shared muzzle flash record for a flash or explosion, or null when nothing lights the point.

Note: Quirk: versions differ. US 1.1 searches explosions on every call. US 2.0 and EU refresh that search once per four frames per instance.

### obInstLightUpdate

```c
void obInstLightUpdate(ObInst *obj);
```

Build the light direction and colour matrices of a lit instance.

Behavior:

- MUST take preset lights on level 102. Elsewhere MUST blend two background lights, one bullet or explosion light and the ambient light. MUST rotate the directions into the space of every model matrix.

Parameters:

- `obj`: Lit instance to update. Its `directions` and `colours` buffers are written.

Note: On level 102 the preset is the owner prop's poolIndex, and -1 leaves the instance unchanged. Values 201 to 204 in the owner's room word select the four players.
Note: The colour and position of a light that stays in its slot move 5 percent toward the new value per call.

### obRestart

```c
void obRestart(void);
```

Drop every object instance.

Behavior:

- MUST set the instance count and the deleted instance count to 0.

### obReset

```c
void obReset(void);
```

Allocate and clear the instance pool for a level.

Behavior:

- MUST allocate 20 instances on level 102 and 300 elsewhere, clear them and restart the pool.

### obMergePolys

```c
int obMergePolys(ObMerge *in, ObChunkBounds *dst, ObChunkBounds *src, ObChunkBounds *other, float (*points)[3]);
```

Merge pairs of coplanar polygons that share an edge into a new polygon list.

Behavior:

- MUST join a pair only when the result stays convex, MUST drop straight corners and MUST copy polygons that find no partner. MUST set the count of each merged source polygon to 0.

Parameters:

- `in`: Merge work state. Its polygon and index counts are reset and then count the output.
- `dst`: Receives the output list. Its polygon and index buffers MUST be large enough.
- `src`: Input list. Merged entries are consumed.
- `other`: List searched for partners. The caller passes `src`.
- `points`: Vertex array that the polygon indices refer to.

Returns: Nonzero when at least one pair was merged, so another pass MAY merge more.

Note: The match needs k to hold the neighbour of the shared edge, each pick written as prev == end ? next : prev, b taken after its count is checked, and p and q started at null. Without the null the compiler knows that they come from points, and reads each corner once instead of twice.

### obMergeChunkPolys

```c
void obMergeChunkPolys(ObMerge *merge, ObGeometry *geom, int *chunk, ObChunkBounds *bounds);
```

Pointer hazard: Passes 1 and 2 write into buffers sized by the earlier passes, so the passes MUST run in order over the same chunks.

Turn the triangle strips of one chunk into merged collision polygons.

Behavior:

- MUST split the strips into triangles and, when the pass needs them, merge until no pair remains. Pass 0 MUST only measure the work size, pass 1 MUST add the output size and pass 2 MUST write the output.

Parameters:

- `merge`: Merge state shared across the chunks. `pass` MUST be 0, 1 or 2.
- `geom`: Geometry that owns the strip packets and vertices.
- `chunk`: Chunk record. Word 1 is the first packet and word 3 the first vertex.
- `bounds`: Receives the polygon list in pass 2.

### obCalcChunkBounds

```c
void obCalcChunkBounds(ObGeometry *geometry, ObVifChunk *chunk, struct ObBounds *bounds);
```

Compute the bounding box of the vertices of one chunk.

Behavior:

- MUST walk the strip packets until the end bit and write the minimum and maximum of each axis.

Parameters:

- `geometry`: Geometry that owns the packets and vertices.
- `chunk`: Chunk record with the first packet and first vertex.
- `bounds`: Receives the minimum and maximum corners.

Note: The vertex sum is accumulated and then discarded.

### obCalcPartBounds

```c
void obCalcPartBounds(ObPart *p, void *bounds);
```

Pointer hazard: The part keeps the allocated arrays. The later allocations are not checked.

Build the collision boxes and merged polygons of one model part.

Behavior:

- MUST allocate one entry per chunk, store the array in the part and fill its boxes and polygons. MUST store null when the part has no chunk.

Parameters:

- `p`: Model part to process.
- `bounds`: Selects the geometry. Null uses the first chunk list, any other value the second. It is stored in every entry as its mode.

Note: The game exits with status 1 when the entry array cannot be allocated.

### obCalcBounds

```c
void obCalcBounds(ObModel *ob, void *bounds);
```

Build the collision data of every part of a model.

Behavior:

- MUST call obCalcPartBounds once per part.

Parameters:

- `ob`: Model whose parts precede it in memory.
- `bounds`: Geometry selector passed to obCalcPartBounds.

### obRelocate

```c
void obRelocate(ObModel *ob, int base);
```

Pointer hazard: MUST run exactly once on a loaded file. A second run corrupts every pointer.

Turn the file offsets of every model part into pointers.

Behavior:

- MUST add `base` to each nonzero pointer word of each part and MUST clear the collision box pointer.

Parameters:

- `ob`: Loaded model whose parts precede it in memory.
- `base`: Load address of the file.

### obPreloadTextures

```c
void obPreloadTextures(int id);
```

Queue the numbered textures of a preloaded model.

Behavior:

- MUST register each texture of the list with the second preload pass and mark the record preloaded. MUST do nothing without a preload record or for a list that holds addresses.

Parameters:

- `id`: File id of the model.

### obLoadSetClip

```c
void obLoadSetClip(int clip);
```

Set the clipping flag used when DMA lists are built.

Behavior:

- MUST store `clip` in `doclip`.

Parameters:

- `clip`: Nonzero enables clipping.

### texinfoRelocate

```c
void texinfoRelocate(ObTexInfo *info, int base);
```

Turn the texture offsets of a list into addresses.

Behavior:

- MUST add `base` to every entry that has flag 0x10000000, up to the entry whose offset is -1.

Parameters:

- `info`: Texture list that ends with an offset of -1.
- `base`: Load address of the file.

### obResetTextures

```c
void obResetTextures(void);
```

Release the four texture buffers.

Behavior:

- MUST mark all four buffers free and reset texture buffers 1 to 4.

### obLoadTextures

```c
void obLoadTextures(void *ob);
```

Pointer hazard: With no free buffer the buffer number stays -1 and the code writes before `tbuffers`.

Load the textures of a model.

Behavior:

- MUST copy an address list, take a free texture buffer and load each entry by address. Otherwise MUST load each entry by number into buffer 0. MUST mark the model loaded.

Parameters:

- `ob`: Model texture header.

### obFreeTextures

```c
void obFreeTextures(ObTex *tex);
```

Pointer hazard: A model that uses buffer 0 indexes one before `tbuffers`.

Release the texture buffer of a model.

Behavior:

- MUST mark the model unloaded and free its buffer.

Parameters:

- `tex`: Model texture header. It MUST own buffer 1 to 4.

### obLoad

```c
void *obLoad(int id);
```

Load a model file and prepare it for drawing.

Behavior:

- MUST take the preloaded data, the file in memory or a fresh load, relocate it, load numbered textures and build the graphics data.

Parameters:

- `id`: File id of the model.

Returns: The relocated model inside the file buffer.

Note: Textures of a list that holds addresses are loaded later, by obInstNew.

### partPrecalcVifData

```c
void partPrecalcVifData(ObModel *ob, int part, int buffer);
```

Pointer hazard: The pointer is null for a part without chunks or of another type.

Build the VIF unpack commands of one part and buffer.

Behavior:

- MUST write one command block per chunk, 80 bytes for part type 0 and 96 bytes for types 1 to 3, and store the block pointer in the model.

Parameters:

- `ob`: Model that owns the part.
- `part`: Part index from 0 to numparts - 1.
- `buffer`: Chunk set, 0 or 1.

### obPushRef

```c
static __inline__ void obPushRef(void *data, int qwc);
```

Append one DMA tag that sends data by reference.

Parameters:

- `data`: Quadword aligned data.
- `qwc`: Size in quadwords.

### partPrecalcDmaData

```c
void partPrecalcDmaData(ObModel *ob, int part, int buffer);
```

Build the DMA list that draws one part and buffer.

Behavior:

- MUST chain the VIF commands, vertex streams, texture commands and microprogram of each chunk and store the list in the model. MUST store null on level 102.

Parameters:

- `ob`: Model that owns the part. partPrecalcVifData MUST have run for it.
- `part`: Part index from 0 to numparts - 1.
- `buffer`: Chunk set, 0 or 1.

### obPrecalcGfxData

```c
void obPrecalcGfxData(ObModel *ob);
```

Build the graphics data of every part of a model.

Behavior:

- MUST allocate the VIF and DMA tables and fill both buffers of every part.

Parameters:

- `ob`: Relocated model.

### obPrecalcDbufGfxData

```c
void obPrecalcDbufGfxData(ObInst *input);
```

Pointer hazard: The model tables are swapped for a moment and restored, so the call MUST NOT run while the model is drawn.

Give an instance its own double buffered vertex data and DMA lists.

Behavior:

- MUST allocate two copies of the data of each part that has entries, build a DMA list for each copy and mark the instance active.

Parameters:

- `input`: Instance with a model whose graphics data is built.

### partSetTextureOffset

```c
void partSetTextureOffset(ObModel *ob, int idx, int off);
```

Shift the texture indices of a part, its children and its siblings.

Behavior:

- MUST add `off` to every nonnegative texture index of both entry lists. MUST NOT descend below a part of type 3.

Parameters:

- `ob`: Model that owns the parts.
- `idx`: First part index.
- `off`: Amount to add.

### obSetTexList

```c
void obSetTexList(ObTex *tex, void *list);
```

Replace the texture list of a model.

Behavior:

- MUST call partSetTextureOffset2 with 0 and then store the list.

Parameters:

- `tex`: Model texture header.
- `list`: New texture list. It MUST outlive the model.

### partTransform

```c
void partTransform(void *a, int idx, int option, void *mat);
```

Pointer hazard: The change is permanent, so a second call applies the matrix again.

Apply a matrix to the vertex data of a part, its children and its siblings.

Behavior:

- MUST transform every vertex of the chosen chunk list in place. For the second set MUST also transform the light vectors and part points.

Parameters:

- `a`: Model that owns the parts.
- `idx`: First part index.
- `option`: Geometry set, 0 or 1.
- `mat`: Transform matrix.

### obTransform

```c
void obTransform(void *a, void *b);
```

Apply a matrix to both geometry sets of a model.

Behavior:

- MUST call partTransform from part 0 for set 0 and set 1.

Parameters:

- `a`: Model to transform.
- `b`: Transform matrix.

### partColour

```c
void partColour(void *a, int idx, int alt, void *colour);
```

Pointer hazard: The change is permanent, so repeated calls darken the model.

Multiply the vertex colours of a part, its children and its siblings by a colour.

Behavior:

- MUST scale each byte of each vertex colour by the byte of the packed colour in the opposite position, divided by 256.

Parameters:

- `a`: Model that owns the parts.
- `idx`: First part index.
- `alt`: Geometry set, 0 or 1.
- `colour`: Packed 32 bit colour passed as a pointer value.

### obColour

```c
void obColour(void *a, void *b);
```

Multiply both vertex colour sets of a model by a colour.

Behavior:

- MUST call partColour from part 0 for set 0 and set 1.

Parameters:

- `a`: Model to colour.
- `b`: Packed 32 bit colour passed as a pointer value.

### obInstNew

```c
ObInst *obInstNew(int *owner, ObSkeletalModel *model);
```

Pointer hazard: The pool size is not checked. Animated instances share one scratchpad address for their matrices.

Create an object instance for a model.

Behavior:

- MUST load the textures when needed, reuse a deleted slot or take a new one, and reset its state. MUST bind the skeleton for skeleton 0 or 1 and add the model lights when the owner type is 2.

Parameters:

- `owner`: Owner record of the instance.
- `model`: Skeletal model record to instance.

Returns: The new instance.

### obInstResetOverride

```c
void obInstResetOverride(ObInst *o);
```

Restore the default draw overrides of an instance.

Behavior:

- MUST select the default blend, dither and depth modes and clear the override colour. The default blend mode is 0 on US 1.1 and -1 elsewhere.

Parameters:

- `o`: Instance to reset.

### obBindSkeleton

```c
void obBindSkeleton(ObInst *inst, ObSkeletalModel *model, int secondary);
```

Pointer hazard: A skeleton of -1 gives a null pointer that is then read.

Attach a skeleton and its shared bone tables to an instance.

Behavior:

- MUST allocate the bone tables of the model once, pose the skeleton and record the bone matrix numbers.

Parameters:

- `inst`: Instance to bind.
- `model`: Skeletal model record. `skeleton` SHOULD be 0 or 1.
- `secondary`: Nonzero also converts the part vertices into bone space. The caller passes nonzero the first time.

### obInstDelete

```c
void obInstDelete(ObInst *inst);
```

Release an object instance.

Behavior:

- MUST clear the instance kind and timer and count one more deleted instance.

Parameters:

- `inst`: Live instance. It MUST NOT be deleted twice.

### obInstSetAnim

```c
void obInstSetAnim(ObInst *o, int anim, float speed);
```

Start an animation on an instance.

Behavior:

- MUST set the animation and speed, rewind to frame 0 and clear the blend state.

Parameters:

- `o`: Instance to animate.
- `anim`: Animation id.
- `speed`: Playback speed multiplier. 1.0 is normal and 0 holds the frame.

### obPushCall

```c
static __inline__ void obPushCall(void *data);
```

Append one DMA tag that calls a finished list.

Parameters:

- `data`: First tag of the list.

### partGfx

```c
void partGfx(ObInst *inst, int part, int buffer);
```

Draw one part of an instance, its glows and the parts below and beside it.

Behavior:

- Skips the part when its mask and the mask of the instance share no bit. Queues the matrix, the light matrices and the chunks as DMA tags: the finished list of the model, the list of the instance, or tags built here. A model without matrices, an attached prop and a prop of mode 4 build their matrix from the prop. Pass 0 then draws the glows of the part: nine points of each light are tested against the depth buffer and the visible share fades the glow.

Parameters:

- `inst`: Instance to draw.
- `part`: Part index. The walk goes on with its child, not for kind 3, and its next part.
- `buffer`: Geometry pass, 0 or 1.

Note: Outside US 1.1 a glow of type 0 smaller than 8 pixels is dropped.

### obInstGfx

```c
void obInstGfx(ObInst *inst, int flag);
```

Draw an instance for the current player.

Behavior:

- MUST skip an instance hidden from that player or flagged 0x100. MUST apply the draw overrides, draw the parts and restore the previous modes.

Parameters:

- `inst`: Instance to draw.
- `flag`: Geometry pass. A blend override with a nonzero flag draws pass 0 and then pass 1.

### getBoneMatrixNum

```c
void getBoneMatrixNum(ObModel *model, ObBones *bones);
```

Record the matrix numbers of the named bones of a model.

Behavior:

- MUST count bones by parts of kind 0, fill the part to bone table and store the matrices of bones 0, 1, 2, 6, 10 and 11.

Parameters:

- `model`: Model whose parts are walked.
- `bones`: Bone tables to fill. `partToBone` MUST hold numparts entries.

### relocateParts

```c
void relocateParts(ObInst *inst, void *model, int first);
```

Pose a skeleton in its rest frame and align the model matrices to it.

Behavior:

- MUST load the animation, build the bone matrices in the scratchpad, align the model to them and store the hand bone matrices and root height.

Parameters:

- `inst`: Instance with a skeleton and bone tables.
- `model`: Path of the skeleton animation file.
- `first`: Zero also converts the part vertices into bone space with partRelocate.

Note: A file name that ends in fskel.raw scales by the last character scale divided by 1.03999.

### matrixAlign

```c
void matrixAlign(ObInst *inst, const ObMatrix *matrices, int part, int *index);
```

Copy the bone matrices to the matrix slots of the parts in tree order.

Behavior:

- MUST skip parts of kind 1 and 3, map each bone to its matrix for parts of kind 0, and visit children and siblings.

Parameters:

- `inst`: Instance whose matrices are written.
- `matrices`: One matrix per bone in bone order.
- `part`: First part index.
- `index`: Running bone index. It advances once per part of kind 0.

### partRelocate

```c
void partRelocate(ObModel **ob, int part);
```

Convert a part tree into bone space.

Behavior:

- MUST call transformPart for both geometry sets of the part, its children and its siblings. MUST NOT descend below a part of kind 3.

Parameters:

- `ob`: Pointer to the model pointer.
- `part`: First part index.

### transformPart

```c
void transformPart(ObModel **ob, ObPart *p, int flag);
```

Pointer hazard: The data is converted in place, so a part MUST NOT be converted twice.

Move the vertices of one part into the space of its bone matrices.

Behavior:

- MUST rewrite positions and normals in place. For joint parts of kinds 1 to 3 MUST also remap each vertex matrix number to 0 for the parent, 1 for the child or 2 for the part.

Parameters:

- `ob`: Pointer to the model pointer.
- `p`: Part to convert.
- `flag`: Geometry set, 0 or 1.

### transformHead

```c
void transformHead(void *ob, ObPart *part, float *mtx);
```

Move the first geometry set of a part into the space of a matrix.

Behavior:

- MUST rewrite positions and normals in place for every entry of the first list.

Parameters:

- `ob`: Unused.
- `part`: Part to convert. A part without a first list is left unchanged.
- `mtx`: 4 by 4 matrix of 16 floats.

### linePointDistanceSquared

```c
float linePointDistanceSquared(const float *start, const float *direction, const float *point);
```

Compute the squared distance from a point to an infinite line.

Behavior:

- MUST project the point on the line and return the squared distance to the projection.

Parameters:

- `start`: A point on the line, 3 floats.
- `direction`: Line direction of 3 floats. SHOULD have a nonzero length.
- `point`: Point to measure, 3 floats.

Returns: The squared distance.

### obConfirmLastHitInst

```c
void obConfirmLastHitInst(void);
```

Accept the pending line test hit as the last hit.

Behavior:

- MUST copy the possible instance, part, chunk and polygon to the last hit record.

### obSetLastHitInst

```c
void obSetLastHitInst(void *inst, int part, int chunk, int poly);
```

Set the last hit record.

Behavior:

- MUST store the four values.

Parameters:

- `inst`: Hit instance, or null to clear the record.
- `part`: Part index.
- `chunk`: Chunk index.
- `poly`: Polygon index.

### obGetLastHitInst

```c
void *obGetLastHitInst(int *part, int *chunk, int *poly);
```

Read the last hit record.

Behavior:

- MUST write the requested indices only when an instance is recorded.

Parameters:

- `part`: Receives the part index. MAY be null.
- `chunk`: Receives the chunk index. MAY be null.
- `poly`: Receives the polygon index. MAY be null.

Returns: The hit instance, or null when there is none.

### obInstLineTest

```c
int obInstLineTest(ObInst *inst, float *start, float *dir, int ray, float *hit, float *normal);
```

Test a line against the collision polygons of an instance.

Behavior:

- MUST find the hit nearest to the start, report it in world space and record it as the possible last hit.

Parameters:

- `inst`: Instance with built collision data.
- `start`: Line start, 3 floats.
- `dir`: Vector from the start to the end, 3 floats.
- `ray`: Zero limits the hit to the length of `dir`. Nonzero accepts any distance.
- `hit`: Receives the hit point. MAY be null.
- `normal`: Receives the unit normal. MAY be null.

Returns: 1 on a hit and 0 otherwise.

Note: The owner type 2 marks a model that is already in world space.

### obInstSetOverrideStates

```c
void obInstSetOverrideStates(ObInst *o, int a, int b, int c, unsigned char d);
```

Override the draw states of an instance.

Behavior:

- MUST store the blend mode, dither matrix, depth mode and fixed alpha.

Parameters:

- `o`: Instance to change.
- `a`: Blend mode. The default mode of the build disables the override.
- `b`: Dither matrix, or -1 for no override.
- `c`: Depth mode, or -1 for no override.
- `d`: Fixed alpha from 0 to 255.

### obInstSetOverrideCol

```c
void obInstSetOverrideCol(ObInst *o, float f, int a, int b, int c);
```

Store the override colour of an instance.

Behavior:

- MUST store the factor and the three colour components.

Parameters:

- `o`: Instance to change.
- `f`: Override strength.
- `a`: First colour component.
- `b`: Second colour component.
- `c`: Third colour component.

### testspecialfillets

```c
void testspecialfillets(int **p);
```

Count down the value behind a double pointer.

Behavior:

- MUST have no visible effect.

Parameters:

- `p`: Pointer to a pointer to a count. Both pointers MUST NOT be null.

---

## Related

- Uses: [anim_layout](../../include/anim_layout.md), [include/chr](../../include/chr.md), [include/game](../../include/game.md), [ob_layout](../../include/ob_layout.md), [player_layout](../../include/player_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
