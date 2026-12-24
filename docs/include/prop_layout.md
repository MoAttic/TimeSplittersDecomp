<!-- cakeunbake:generated, do not edit by hand -->

[Prev](printf_layout.md) | [Up](../Home.md) | [Next](propsetup_layout.md)

# prop_layout

Source: `include/prop_layout.h`

## Data

### struct PropHandler

```c
struct PropHandler
```

Pointer hazard: propSetHandler does not clear damage, so a reused prop slot keeps the previous prop's damage callback until the level restarts.

One callback slot of a prop: a generic callback, a damage callback and a data argument.

Behavior:

- Each Prop holds ten. Slot 2 is activation, slot 3 damage and slot 5 a per frame tick. propSetHandler sets fn and data; initDamagedProps sets the damage members.

### struct PropDef

```c
struct PropDef
```

Static description of one prop id: its kind, model and behaviour flags.

Behavior:

- The entries of proptable (713), indexed by prop id. propNew loads the model on first use and caches it in ob; propReset clears the cached pointers for a new level.

### struct DoorData

```c
struct DoorData
```

Pointer hazard: leveldoors is 608 bytes (room for 15 records) and numdoors is not bounds checked.

Run time state of one door prop: how it moves and how far it is open.

Behavior:

- propNew hands door props consecutive records of the leveldoors allocation and doorNew initialises them; doorPropTick animates them. They live until the level ends.

### struct DestructibleData

```c
struct DestructibleData
```

View of a character record used by propKill to reach its armour word.

Behavior:

- propKill casts the type specific data of a character prop to this, clears the word and then applies a very large damage. It owns nothing.

### struct GunData

```c
struct GunData
```

View of the gun prop linked to an auto gun or deer gun, used to change its flags.

Behavior:

- initDamagedProps creates the second prop with propNew and stores it in Prop.gunData; the destroy handlers then set bits through this view. The memory is an ordinary Prop.

### struct PropGeometryRecord

```c
struct PropGeometryRecord
```

One record of a model part's vertex run list, as used to size override buffers.

Behavior:

- Model data; lists end at the first record with a negative marker. The last valid record's count plus start gives the part's vertex total.

Note: CentreRecord views the same words with start and count in the opposite order; only their sum is used through this type.

### struct PropPart

```c
struct PropPart
```

One 80 byte part record of a prop model: its vertex lists, part flags and pivot data.

Behavior:

- An array of numparts records sits immediately before the model header (PropObModel). Model data; prop code only alters partFlags.

### struct PropObModel

```c
struct PropObModel
```

Header of a loaded prop model: how many parts, matrices and lights it has.

Behavior:

- Shared model data referenced by every object instance of the model. The part records precede it in memory.

Note: propSetMtxRoll writes 1 into mtxCount, which affects every instance sharing the model.

### struct PropObDefinition

```c
struct PropObDefinition
```

View of the prop that owns an object instance, used to read its flags for lighting.

Behavior:

- ObInstance.definition points at the owning Prop; the lighting update reads it through this type. It owns nothing.

### struct ObInstance

```c
struct ObInstance
```

Pointer hazard: mtx and lightData point into per frame memory and MUST NOT be kept across frames.

A prop's own instance of a model: matrices, lighting and per instance overrides.

Behavior:

- Created by obInstNew from propNew and released by propDelete through obInstDelete. Matrix and light buffers are reallocated from display memory every frame by propTickBefore.

### struct PropChr

```c
struct PropChr
```

Two field view used to read a character's number, or an owning prop's room.

Behavior:

- propUpdate applies it to a character record; propSetAttached reads Prop.chr, which for an object instance cast to Prop is the owning prop. It owns nothing.

### struct Prop

```c
struct Prop
```

Pointer hazard: propNew does not check num_props against max_props. A reused slot is not cleared, so members propNew does not set keep old values.

One object in the level: door, character, pickup, vehicle, turret, projectile head, corpse or scenery.

Behavior:

- propNew takes a free or new slot of the levelprops array (max_props entries), creates its ObInstance and type data, and files it in a collision list. propDelete releases the instance and marks the slot free for reuse; the array lives for the level.

Invariants:

- flags10 bit 0x80000000 marks a free slot; such a slot MUST be skipped.

### struct PropHead

```c
struct PropHead
```

Pointer hazard: getfreehead returns null when all slots are busy, and headPropNew writes through the result unchecked.

Raw 112 byte storage slot for a flying head's state.

Behavior:

- levelheads holds 15 slots tracked by headused. getfreehead hands one to a head prop and freehead returns it on deletion; the contents are used through HeadData and HeadTickData.

### struct BagState

```c
struct BagState
```

View of a bag pickup's data used to decide who may carry it.

Behavior:

- Overlays the pickup record of the bag prop (see NewPickupData); it owns nothing.

### struct BagHolder

```c
struct BagHolder
```

View of a bag prop that exposes its pickup data pointer.

Behavior:

- pickupPropTick casts the bag Prop to this for propChrCanPickupBag.

### struct BagChr

```c
struct BagChr
```

View of a character record with the members that matter for bag pickup and messages.

Behavior:

- Overlays an entry of the character array or the record a character prop points to; it owns nothing.

### struct PickupPreloadTexture

```c
struct PickupPreloadTexture
```

View of a preloaded texture record that yields its texture number.

Behavior:

- Returned by preloadGetTexName for the pickup position marker; owned by the preloader.

### struct AimPlayer

```c
struct AimPlayer
```

View of a 1820 byte player record with the members prop aiming, use and lighting code reads.

Behavior:

- Overlays entries of players and the currentplayer record; the player code owns them.

### struct PropWallData

```c
struct PropWallData
```

One vertical collision wall of a prop: a segment with bottom and top heights.

Behavior:

- Template walls are built once per prop id from the model bounds; each prop owns transformed copies in wall memory, rewritten by propCalculateWalls.

### struct PropObAnim

```c
struct PropObAnim
```

View of a character's object instance with its animation members.

Behavior:

- Overlays ObInstance; the animation system owns the data.

### struct ChrData

```c
struct ChrData
```

View of a character record with the state and effect members prop code reads.

Behavior:

- Overlays the record a character prop points to; the character code owns it. fx holds the effect created by chrPropTickAfter and freed there.

### struct CentreRecord

```c
struct CentreRecord
```

One vertex run of a model part as used to compute model bounds.

Behavior:

- Model data, read until a negative marker.

### struct CentreVerts

```c
struct CentreVerts
```

Vertex array header of one stream of a model part.

Behavior:

- Embedded twice in CentrePart; the vertex memory belongs to the model.

### struct CentrePart

```c
struct CentrePart
```

Bounds code's view of an 80 byte model part record.

Behavior:

- The same records as PropPart, stored just before the model header; read to find the model's extent.

### struct PropRemoteSlot

```c
struct PropRemoteSlot
```

Pointer hazard: Each allocation holds 25 records and numremotes is not bounds checked.

140 byte storage slot for one remote turret's state.

Behavior:

- propNew takes slots from levelremotes in order and points link at the matching 108 byte record of levelchrremotes; the turret state is used through RTRemote, which overlays the slot.

### struct PropPartTypes

```c
struct PropPartTypes
```

View of a skeleton block that maps model parts to body part types.

Behavior:

- Reached through an instance's skeleton pointer; model owned data.

### struct RTLink

```c
struct RTLink
```

Companion record of a remote turret identifying who fires through it.

Behavior:

- One 108 byte record of levelchrremotes per turret; remotePropNew sets it up and the gun code uses it to fire.

### struct DoorVolume

```c
struct DoorVolume
```

Level volume record giving the placement of a door.

Behavior:

- Returned by bgGetVolume and read by doorNewInVolume; owned by the background data.

### struct LobsterData

```c
struct LobsterData
```

Animation angles of the lobster pickup, stored in the tail of its pickup record.

Behavior:

- lobsterPropTick overlays it on the NewPickupData of prop id 325 and rewrites the angles each frame.

### struct LobsterPart

```c
struct LobsterPart
```

Lobster code's view of the first model part, exposing its pivot points.

Behavior:

- The same record as PropPart; model data.

### struct PickupData

```c
struct PickupData
```

Tick code's view of a pickup's data: what it gives, where it belongs and how it behaves.

Behavior:

- Overlays NewPickupData, whose member names differ; pickupPropTick reads and updates it.

### struct PickupChr

```c
struct PickupChr
```

Pickup code's view of a 4624 byte character record: inventory, team and position prop.

Behavior:

- Overlays chrinfo entries; pickupPropTick gives items by writing to them.

### struct PickupTickPad

```c
struct PickupTickPad
```

View of a level pad used to release its occupied mark.

Behavior:

- Overlays 28 byte entries of levelpads.

### struct PickupGun

```c
struct PickupGun
```

View of a 400 byte weapon definition used to test its flags on pickup.

Behavior:

- Entries of the static weapon table, read by pickupPropTick.

### struct PickupCombo

```c
struct PickupCombo
```

View of a weapon combination entry that yields its display name.

Behavior:

- Entries of guncombos, read when building the pickup message. The layout differs by build: a string pointer in US 1.1, a language string index otherwise.

### struct PickupPlayer

```c
struct PickupPlayer
```

Opaque 1820 byte player record used only as the players array stride.

Behavior:

- pickupPropTick indexes players with it to send the bag stolen message.

### struct PickupEscort

```c
struct PickupEscort
```

Escort objective entry naming the prop being escorted.

Behavior:

- Read by pickupPropTick so the escorted character collects nothing in that mode.

### struct DropChr

```c
struct DropChr
```

Character record view used to score a delivered or returned bag.

Behavior:

- Overlays chrinfo entries; propDropBagOnDrop reads the team and raises the score.

### struct DropBag

```c
struct DropBag
```

View of a bag pickup record with its team and home placement.

Behavior:

- Overlays NewPickupData; propDropBagOnDrop uses it to judge and reset the bag.

### struct HeadSourceData

```c
struct HeadSourceData
```

View of a character record with what is needed to knock its head off.

Behavior:

- Overlays the record of the character being hit; headPropNew reads it.

### struct HeadSkeleton

```c
struct HeadSkeleton
```

View of a skeleton block that yields its matrix data.

Behavior:

- Model owned; passed to transformHead by headPropNew.

### struct HeadSourceOb

```c
struct HeadSourceOb
```

View of the object instance of the character losing its head.

Behavior:

- Overlays ObInstance and reaches the skeleton.

### struct HeadData

```c
struct HeadData
```

Pointer hazard: The slot pointer can be null when all 15 slots are in use, and headPropNew does not check it.

Creation side view of a flying head's state.

Behavior:

- headPropNew initialises it in the PropHead slot; headPropTick then reads the same bytes as HeadTickData.

### struct RTPlayer

```c
struct RTPlayer
```

Player record view used when a player takes over a remote turret.

Behavior:

- Reached through a character prop's handlerFlags word; remotePropTick reads input and sets mode.

### struct RTChr

```c
struct RTChr
```

Character record view with the weapon, aim and turret members used by remote turrets.

Behavior:

- Overlays chrinfo entries; remotePropTick swaps the weapon away while a player operates a turret.

### struct RTPad

```c
struct RTPad
```

View of a player's preferences used to test whether turret recoil may rumble.

Behavior:

- Reached through RTPlayerSlot; it is the preference record the player code owns.

### struct RTPlayerSlot

```c
struct RTPlayerSlot
```

View of a player record with its preferences and character prop.

Behavior:

- Overlays 1820 byte entries of players; read by remotePropTick.

### struct RTFront

```c
struct RTFront
```

View of the front end state that exposes the pause flag.

Behavior:

- Read through the front global so turret input is ignored while paused.

### struct ChrTickGun

```c
struct ChrTickGun
```

View of a 400 byte weapon definition used to pick character animations.

Behavior:

- Entries of the chrTickGuns table, indexed by weapon number.

### struct ChrTickTeam

```c
struct ChrTickTeam
```

View of the record a character points to for its glow team.

Behavior:

- chrPropTick reads it from character record offset 4516 to colour the pulse; when the pointer is null the instance's own colour is used.

### struct ChrAfterSkeleton

```c
struct ChrAfterSkeleton
```

Skeleton block view listing the matrices used for attachments and effects.

Behavior:

- Model owned data reached from a character's object instance.

### struct ChrAfterOb

```c
struct ChrAfterOb
```

View of a character's object instance with matrices, skeleton and animation state.

Behavior:

- Overlays ObInstance during chrPropTickAfter.

### struct PickupDropData

```c
struct PickupDropData
```

View of a pickup record while it flies to a pad after being dropped.

Behavior:

- Overlays NewPickupData after propDrop; droppingPickupPropTick counts it down and settles the pickup.

### struct DropPad

```c
struct DropPad
```

View of a level pad used to release it when a dropped bag is delivered.

Behavior:

- Overlays 28 byte entries of levelpads.

### struct PdChr

```c
struct PdChr
```

Character record view with the inventory and pad members used when dropping a carried item.

Behavior:

- Passed to propDrop by character code, which owns it.

### struct PdGun

```c
struct PdGun
```

View of a 400 byte weapon definition that yields its ammunition type.

Behavior:

- Read from the guns table when a dropped weapon becomes a pickup.

### struct PdPad

```c
struct PdPad
```

View of a level pad with its occupied flag and position.

Behavior:

- Overlays 28 byte entries of levelpads; propDrop chooses one and marks it.

### struct PdData

```c
struct PdData
```

View of a pickup record as propDrop sets up its flight.

Behavior:

- Overlays NewPickupData; later read as PickupDropData.

### struct PropTickOb

```c
struct PropTickOb
```

Pointer hazard: The buffers belong to the display frame and MUST NOT be freed or retained.

View of an object instance used to allocate its per frame buffers.

Behavior:

- propTickBefore fills the pointers with memdbAlloc results each frame.

### struct AttachPart

```c
struct AttachPart
```

View of the first model part of an attached item, exposing its pivot.

Behavior:

- The same record as PropPart; model data used to spin the second bone.

### struct AttachProp

```c
struct AttachProp
```

View of a prop that exposes the saved position of a held item.

Behavior:

- propAttachUpdate stores the held bone's translation (or the world position when the holder is hidden) here each tick, and propDrop adds it to the holder's position. The offset differs by build.

### struct PdChallengeMod

```c
struct PdChallengeMod
```

Per character damage modifiers of a challenge.

Behavior:

- An entry of the challenge setup table, indexed by character number and read by propDamage.

### struct PdChallengeSetup

```c
struct PdChallengeSetup
```

View of a challenge definition that reaches its damage modifier table.

Behavior:

- Returned by challengeGetSetup; owned by the challenge data.

### struct PdChrDef

```c
struct PdChrDef
```

Character definition view used for its voice sounds.

Behavior:

- Entries of chrs, indexed by the character's definition number.

### struct PdHud

```c
struct PdHud
```

View of a 352 byte HUD record that receives the damage flash.

Behavior:

- Entries of hudparms, indexed by player number.

### struct PropOverride

```c
struct PropOverride
```

Pointer hazard: levelgfxpointers holds 200 entries and numgfxpointers is not bounds checked.

Table entry of replacement vertex buffers for one stream of one model part.

Behavior:

- Two entries per part, carved from levelgfxpointers by allocateOverridePointers. The buffers come from per frame memory and propTickBefore nulls them every frame.

### struct WallMem

```c
struct WallMem
```

Pointer hazard: propAllocWallMem returns null for requests over 4096 bytes.

Header of one block of the prop wall and floor bump allocator.

Behavior:

- The first block is the static s_PropWallMem; further 4112 byte blocks come from memAlloc as needed. propRestartWallMem zeroes the fill counts, so allocations are never freed singly. 4096 data bytes follow the header.

### struct PropOrigBounds

```c
struct PropOrigBounds
```

Original bug: For type 4 (door) props only the first four wallParts entries and the first floorParts entry are written, once per part, although there are four walls and one floor per part.

Model space collision template of one prop id: its walls and floors and the model matrix each follows.

Behavior:

- PropWallsFloors holds one per id. propCalculateWallsFloorsOriginal allocates the data in one block when the model loads; props copy and transform it into their own lists.

### struct PropFloor

```c
struct PropFloor
```

Pointer hazard: vertices is a zero length array; sizeof covers only the header.

One walkable polygon carried by a prop, with a variable number of corners.

Behavior:

- Template floors are built from model bounds; each prop owns a copy in wall memory that propCalculateFloors transforms. It has the layout movement code reads as Floor.

### struct RTRemote

```c
struct RTRemote
```

Original bug: While sweeping, the height used to place the aim point adds the pivot's x offset to the turret height where the y offset would be expected.

State of a remote turret: aiming limits, target, operator and recoil.

Behavior:

- Overlays the turret's PropRemoteSlot; remotePropNew initialises it and remotePropTick runs it. Angles are in degrees.

### struct DropTeamNames

```c
struct DropTeamNames
```

US 1.1 table of the four team name strings used in bag messages.

Behavior:

- propDropBagOnDrop copies it from constant data onto the stack.

### struct DropTeamText

```c
struct DropTeamText
```

Table of the four team name string indices used in bag messages outside US 1.1.

Behavior:

- propDropBagOnDrop copies it from constant data onto the stack.

### struct HeadMtx

```c
struct HeadMtx
```

A 16 word matrix slot viewed as floats, integers or pointers.

Behavior:

- headPropTick casts the head's model matrix to it to read and write the translation.

### struct HeadTickData

```c
struct HeadTickData
```

Original bug: On a bounce the speed is computed as sqrtf(x squared) plus y squared plus z squared, with the square root around only the first term.

Per frame state of a flying head.

Behavior:

- Lives in the PropHead slot that HeadData initialised. The head is deleted when it reaches state 4.

### struct DropPadProp

```c
struct DropPadProp
```

Pairing of a pad number with the delivery prop found there.

Behavior:

- Returned by enemyGetPadProp; read when a dropped bag lands.

### struct PropWindow

```c
struct PropWindow
```

Screen rectangle layout declared for prop code.

Behavior:

- Not used in src; prop.c clips through the global window type from another header.

### struct PdTeam

```c
struct PdTeam
```

Team table entry giving a team's name and colour.

Behavior:

- Entries of propDamageTeams, read for the last kill warning. The first word differs by build.

### struct PickupPad

```c
struct PickupPad
```

View of a level pad that yields its position for spawning a pickup.

Behavior:

- Overlays 28 byte entries of levelpads.

### struct NewPickupData

```c
struct NewPickupData
```

Full 120 byte pickup record created for every pickup prop.

Behavior:

- propNewPickup fills a record from levelpickups (120 entries) or, for temporary drops, from the 20 entry tmpPickupData pool, which recycles the oldest. Tick, bag and drop code view it through other structs.

### struct CorpseMtx

```c
struct CorpseMtx
```

A 4 by 4 float matrix wrapped so it can be copied by assignment.

Behavior:

- Used inside CorpseOb when a corpse copies its source's matrices.

### struct CorpseOb

```c
struct CorpseOb
```

View of an object instance with the pose and limb state a corpse inherits.

Behavior:

- propNewCorpse copies these members from the dead character's instance to the new one; ownership of the pointed to limb objects is not transferred by any code here.

### struct CorpseData

```c
struct CorpseData
```

Type data of a corpse prop: its pool slot and the aim pose at death.

Behavior:

- propNewCorpse takes one of 30 slots of corpseData and propDeleteCorpse returns it; no corpse is made when all are used.

### struct PropPickupData

```c
struct PropPickupData
```

View of a pickup record used to make a collected pickup reappear.

Behavior:

- Overlays NewPickupData in propMakeVisible.

### struct AnimOb

```c
struct AnimOb
```

View of an object instance with its world and per viewport matrix arrays.

Behavior:

- animMtxTick reads the world matrices and writes the view space ones; all arrays are per frame memory.

### struct PlayerMtxHolder

```c
struct PlayerMtxHolder
```

View of a player record that yields its view matrix.

Behavior:

- Overlays 1820 byte entries of players in animMtxTick.

### struct AimDirectionRef

```c
struct AimDirectionRef
```

View of a character record that yields its aim direction.

Behavior:

- propGetAimProp applies it to the current player's character data.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [texbuf](texbuf.md)
- Used By: [anim_layout](anim_layout.md), [cam_layout](cam_layout.md), [challenge_layout](challenge_layout.md), [chr_layout](chr_layout.md), [decal_layout](decal_layout.md), [enemy_layout](enemy_layout.md), [front_mpg_layout](front_mpg_layout.md), [gun_layout](gun_layout.md), [hud_layout](hud_layout.md), [ingame_layout](ingame_layout.md), [move_layout](move_layout.md), [ob_layout](ob_layout.md), [bg](../src/bg/bg.md), [lv](../src/lv/lv.md), [prop](../src/prop/prop.md)
- Related Blobs: none
