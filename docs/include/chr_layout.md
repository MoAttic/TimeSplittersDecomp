<!-- cakeunbake:generated, do not edit by hand -->

[Prev](chr.md) | [Up](../Home.md) | [Next](credits_layout.md)

# chr_layout

Source: `include/chr_layout.h`

## Data

### struct ChrDef

```c
struct ChrDef
```

One entry of the chrs table describing a character type: name, sounds, models and scale.

Behavior:

- Static data indexed by character type. chrNew, chrPreload and chrGetScale read it. The front end views the same entries as FrontMpgChrDef.

### struct ChrLossEntry

```c
struct ChrLossEntry
```

Character record viewed as team number and a row of kill counts against every character.

Behavior:

- Overlays a 4624-byte chrinfo record; chrCountKills and chrCountLosses sum across the records.

Note: The array is declared to the end of the record. Only the 108 entries of CnChr state belong to it, one per character slot.

### struct ChrFlag

```c
struct ChrFlag
```

View of a flag prop's data giving the team the flag belongs to.

Behavior:

- Reached through ChrFlagProp flag and only read by updateTeamFlags.

### struct ChrTeamProp

```c
struct ChrTeamProp
```

View of a character prop that leads to its character record for team flag updates.

Behavior:

- updateTeamFlags reads the carrier's team through it.

### struct ChrFlagProp

```c
struct ChrFlagProp
```

View of a flag prop that leads to its flag data.

Behavior:

- Passed to updateTeamFlags when the flag is picked up or dropped.

### struct ChrMine

```c
struct ChrMine
```

View of a placed mine record giving the character that owns it.

Behavior:

- chrClearGuns writes owner -1 on each mine listed by the character and forgets the pointer; the mine itself stays.

### struct ChrGunClear

```c
struct ChrGunClear
```

View of a character record covering held weapons, carried bag, ammunition and placed mines.

Behavior:

- chrClearGuns drops the bag and both held props and empties the ammunition and mine list. It does nothing for character modes 2 and 3.

### struct FloorMotion

```c
struct FloorMotion
```

Current and previous line segment of a moving floor, used to carry characters along it.

Behavior:

- Reached through MovingFloor motion; chrAddFloorMoveToPos reads it for floor prop id 310.

### struct MovingFloor

```c
struct MovingFloor
```

View of a prop a character stands on, giving its movement since the previous update.

Behavior:

- chrAddFloorMoveToPos applies the translation and turn to the character, or remaps the position along the segment for prop id 310. The prop system owns it.

### struct FloorChr

```c
struct FloorChr
```

View of a character record holding the floor it stands on.

Behavior:

- Overlays a chrinfo record in chrAddFloorMoveToPos; chrRespawn clears both fields.

### struct BbSub

```c
struct BbSub
```

Vertex data of a model part, as used by the bone fitting and hit test code.

Behavior:

- Embedded in BbPart; the arrays belong to the loaded model and are read only.

### struct BbPart

```c
struct BbPart
```

80-byte model part record with its geometry, as read by findBestBonePos and the character hit tests.

Behavior:

- The records precede the model header in loaded model data and are read only.

### struct FpSub

```c
struct FpSub
```

Vertex data of a model part, as used when computing part centres and character bounds.

Behavior:

- Embedded in FpPart; read only and owned by the loaded model.

### struct FpPart

```c
struct FpPart
```

80-byte model part record as read by findPartCenterPos and initialiseChrBoundingBoxData.

Behavior:

- Lies in the table just before the model header; read only.

### struct FpModel

```c
struct FpModel
```

Model header view giving the part count used to locate the part table.

Behavior:

- The part table lies numparts * 80 bytes before the header; bounds code only reads it.

### struct FpOb

```c
struct FpOb
```

View of a model instance giving its model and current part matrices.

Behavior:

- Used to place part vertices in world space; the instance owns the matrix array.

### struct ChrHitShape

```c
struct ChrHitShape
```

Hit volume of one model part, a sphere or a cylinder stored in the space of one bone.

Behavior:

- initialiseChrBoundingBoxData writes one per part into the character record; chrLineTestChr and chrSwipeTestChr transform it by the bone matrix and test it.

Note: bone, radiusSq and the points are filled only for parts that have geometry.

### struct ChrBounds

```c
struct ChrBounds
```

View of a character record used to build its hit shapes and overall bounds.

Behavior:

- chrNew passes the new record to initialiseChrBoundingBoxData when a bounding box is requested; the model must already be posed.

### struct ChrHitOb

```c
struct ChrHitOb
```

Model instance view used by the character hit tests.

Behavior:

- Read by chrLineTestChr and chrSwipeTestChr; the pointed-to data belongs to the instance.

### struct ChrHitProp

```c
struct ChrHitProp
```

View of a character prop as the target of line and swipe hit tests.

Behavior:

- The prop system passes its character props to chrLineTestChr and chrSwipeTestChr; nothing is written to the prop.

### struct CnObj

```c
struct CnObj
```

View of a new character's object instance giving its flag halfword.

Behavior:

- chrNew sets bits 0xc000 on it straight after creating the prop.

### struct CnPad

```c
struct CnPad
```

Level pad record viewed as a spawn position and facing.

Behavior:

- levelpads is level data; chrNew reads an entry when given a non-negative pad number.

### struct CnProp

```c
struct CnProp
```

View of a prop while chrNew turns it into a character.

Behavior:

- propNew creates it; chrNew sets its flag word, links it both ways with a chrinfo record and returns it. The prop system owns it.

### struct CnChr

```c
struct CnChr
```

A 4624-byte character record as initialised by chrNew.

Behavior:

- chrReset allocates the chrinfo array (4 records in level 102, otherwise 108) and chrRestart zeroes it. chrNew fills a slot and links it to its prop; chrRespawn resets its transient state.

### struct RespawnProp

```c
struct RespawnProp
```

View of a character's prop with the fields chrRespawn resets or reads.

Behavior:

- chrRespawn restores visibility flags and opacity and uses the position and heading to reseed the record.

### struct ChrSelect

```c
struct ChrSelect
```

View of a character record used to assign its team and colour.

Behavior:

- Enemy setup passes character records to chrSelectTeam after chrNew.

### struct SdPad

```c
struct SdPad
```

Level pad record viewed for its flags when choosing a death animation.

Behavior:

- chrSelectDeathAnim reads the pad the character is at; level data, read only.

### struct SdSkel

```c
struct SdSkel
```

View of a skeleton record giving its slot number for death animation selection.

Behavior:

- Overlays a Skeleton entry and is only read.

### struct SdModel

```c
struct SdModel
```

View of a model instance that reaches its skeleton.

Behavior:

- Read by chrSelectDeathAnim.

### struct SdChr

```c
struct SdChr
```

Character record fields that decide which death animation plays.

Behavior:

- Read by chrSelectDeathAnim; the values are maintained by respawn and enemy code.

### struct SdProp

```c
struct SdProp
```

View of a character prop as passed to death animation selection.

Behavior:

- chrSelectDeathAnim reads it and starts the chosen animation with setAnim.

### struct ChrScoreEntry

```c
struct ChrScoreEntry
```

Character record viewed as team and score.

Behavior:

- Overlays chrinfo records in teamGetScore and chrGetScore.

## Functions

None.

---

## Related

- Uses: none
- Used By: [include/chr](chr.md), [src/chr/chr](../src/chr/chr.md)
- Related Blobs: none
