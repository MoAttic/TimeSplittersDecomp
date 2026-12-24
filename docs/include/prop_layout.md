<!-- cakeunbake:generated, do not edit by hand -->

[Prev](prop.md) | [Up](../Home.md) | [Next](propsetup_layout.md)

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

### struct PropObModel

```c
struct PropObModel
```

Header of a loaded prop model: how many parts, matrices and lights it has.

Behavior:

- Shared model data referenced by every object instance of the model. The part records precede it in memory.

Note: propSetMtxRoll writes 1 into mtxCount, which affects every instance sharing the model.

### struct PropPlayer

```c
struct PropPlayer
```

A 1820 byte player record with the members prop aiming, use, turret and lighting code reads.

Behavior:

- The entries of players and the currentplayer record; the player code owns them.

### struct PropCharacter

```c
struct PropCharacter
```

A 4624 byte character record with the members prop code reads and writes.

Behavior:

- The entries of chrinfo, and the type data of a character prop. The character code owns them.

### struct CorpseMtx

```c
struct CorpseMtx
```

A 4 by 4 float matrix wrapped so it can be copied by assignment.

Behavior:

- A corpse copies two of these from the object instance of the dead character.

### struct PropSkeleton

```c
struct PropSkeleton
```

A skeleton block of a character model: the matrices used for attachments and effects, and the body part types.

Behavior:

- Model owned data reached from a character's object instance.

### struct PropAnimState

```c
struct PropAnimState
```

The animation words of an object instance as prop code reads them.

Behavior:

- Written by the animation system; prop code only reads them.

### struct ObInstance

```c
struct ObInstance
```

Pointer hazard: mtx, view and light point into per frame memory and MUST NOT be kept across frames.

A prop's own instance of a model: matrices, lighting, animation and per instance overrides.

Behavior:

- Created by obInstNew from propNew and released by propDelete through obInstDelete. Matrix and light buffers are reallocated from display memory every frame by propTickBefore.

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

### struct PropWallData

```c
struct PropWallData
```

One vertical collision wall of a prop: a segment with bottom and top heights.

Behavior:

- Template walls are built once per prop id from the model bounds; each prop owns transformed copies in wall memory, rewritten by propCalculateWalls.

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

### struct PropGun

```c
struct PropGun
```

View of a 400 byte weapon definition: its ammunition type and flags.

Behavior:

- Entries of the guns table, indexed by weapon number. Prop code only reads them.

### struct PickupCombo

```c
struct PickupCombo
```

A weapon combination entry: its strength rank, the gun in each hand and its display name.

Behavior:

- Entries of guncombos, read when building the pickup message. The field widths differ by build.

### struct PickupEscort

```c
struct PickupEscort
```

Escort objective entry naming the prop being escorted.

Behavior:

- Read by pickupPropTick so the escorted character collects nothing in that mode.

### struct RTFront

```c
struct RTFront
```

View of the front end state that exposes the pause flag.

Behavior:

- Read through the front global so turret input is ignored while paused.

### struct ChrTickTeam

```c
struct ChrTickTeam
```

View of the record a character points to for its glow team.

Behavior:

- chrPropTick reads it from character record offset 4516 to colour the pulse; when the pointer is null the instance's own colour is used.

### struct PdChallengeMod

```c
struct PdChallengeMod
```

Per character damage modifiers of a challenge.

Behavior:

- An entry of the challenge setup table, indexed by character number and read by propDamage.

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

Pointer hazard: getfreehead returns null when all slots are busy, and headPropNew writes through the result unchecked.

The 112 byte state of a flying head.

Behavior:

- levelheads holds 15 slots tracked by headused. getfreehead hands one to a head prop and freehead returns it on deletion. headPropNew initialises the slot and headPropTick runs it; the head is deleted when it reaches state 4.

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

### struct PropLevelPad

```c
struct PropLevelPad
```

A 28 byte level pad record.

Behavior:

- levelpads holds the pads. Prop code reads their positions and marks them while a pickup occupies them.

### struct NewPickupData

```c
struct NewPickupData
```

The 120 byte record of a pickup prop, kept in the prop's type data pointer.

Behavior:

- propNewPickup fills a record from levelpickups (120 entries) or, for temporary drops, from the 20 entry tmpPickupData pool, which recycles the oldest. The pickup, lobster, bag and drop code read and update it.

### struct CorpseData

```c
struct CorpseData
```

Type data of a corpse prop: its pool slot and the aim pose at death.

Behavior:

- propNewCorpse takes one of 30 slots of corpseData and propDeleteCorpse returns it; no corpse is made when all are used.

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

### struct PropObAnim

```c
struct PropObAnim
```

View of a character's object instance with its animation members.

Behavior:

- Overlays ObInstance; the animation system owns the data.

### struct PickupData

```c
struct PickupData
```

Tick code's view of a pickup's data: what it gives, where it belongs and how it behaves.

Behavior:

- Overlays NewPickupData, whose member names differ; pickupPropTick reads and updates it.

### struct AttachProp

```c
struct AttachProp
```

View of a prop that exposes the saved position of a held item.

Behavior:

- propAttachUpdate stores the held bone's translation (or the world position when the holder is hidden) here each tick, and propDrop adds it to the holder's position. The offset differs by build.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [texbuf](texbuf.md)
- Used By: [anim_layout](anim_layout.md), [cam_layout](cam_layout.md), [car_layout](car_layout.md), [challenge_layout](challenge_layout.md), [chr_layout](chr_layout.md), [decal_layout](decal_layout.md), [enemy_layout](enemy_layout.md), [front_mpg_layout](front_mpg_layout.md), [gun_layout](gun_layout.md), [hud_layout](hud_layout.md), [ingame_layout](ingame_layout.md), [move_layout](move_layout.md), [ob_layout](ob_layout.md), [include/prop](prop.md), [roomlight_layout](roomlight_layout.md), [special_layout](special_layout.md), [specialfx_layout](specialfx_layout.md), [zbtest_layout](zbtest_layout.md), [bg](../src/bg/bg.md), [lv](../src/lv/lv.md), [src/prop/prop](../src/prop/prop.md)
- Related Blobs: none
