<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../cam/cam.md) | [Up](../../Home.md) | [Next](../em/dl.md)

# chr

Source: `src/chr/chr.c`

## Data

### struct BbGeom

```c
struct BbGeom
```

One vertex run of the geometry of a character part.

Behavior:

- The bounds code reads runs in order until end is negative, taking count vertices from index start.

### struct BbModel

```c
struct BbModel
```

Header of a character model as the bone bounds code reads it.

Behavior:

- The part records sit directly below this header in memory, numparts of them at 80 bytes each.

### struct BbOb

```c
struct BbOb
```

A posed character: its model and the matrix of each bone.

Behavior:

- Read only by findBestBonePos.

### struct FpGeom

```c
struct FpGeom
```

One vertex run of the geometry of a character part.

Behavior:

- The bounds code reads runs in order until end is negative, taking count vertices from index start.

### struct RespawnObject

```c
struct RespawnObject
```

The object record of a prop, seen as words.

Behavior:

- chrRespawn zeroes chosen words of it when a character comes back.

### struct CpSounds

```c
struct CpSounds
```

The sound ids a character definition lists.

Behavior:

- chrPreload queues each list up to its first zero entry.

## Functions

### chrRestart

```c
void chrRestart(void);
```

Pointer hazard: chrinfo MUST already be allocated by chrReset with the same level number.

Clears every slot of the character table for a fresh or restarted level.

Behavior:

- Zeroes chrinfo for 4 records of 4624 bytes when lvlevelnum is 102, otherwise 108 records.

### chrReset

```c
void chrReset(void);
```

Allocates the character table for the level and clears it.

Behavior:

- Stores a memAlloc block of 4 (lvlevelnum 102) or 108 records of 4624 bytes in chrinfo, then calls chrRestart.

### chrEnd

```c
void chrEnd(void);
```

Forgets the character table when the level is left for good.

Behavior:

- Sets chrinfo to null unless restart is nonzero. Does not free the block itself.

### chrConfirmLastHitPart

```c
void chrConfirmLastHitPart(void);
```

Accepts the part found by the latest hit test as the real hit.

Behavior:

- Copies s_PossibleLastHitPart into s_LastHitPart.

### chrGetLastHitPart

```c
int chrGetLastHitPart(void);
```

Reports which model part the accepted hit struck.

Behavior:

- Reads s_LastHitPart. No side effects.

Returns: The part index held in s_LastHitPart.

### chrSetLastHitPart

```c
void chrSetLastHitPart(int part);
```

Records the model part that was struck, bypassing the confirm step.

Behavior:

- Writes s_LastHitPart.

Parameters:

- `part`: Model part index.

### chrAddFloorMoveToPos

```c
void chrAddFloorMoveToPos(int index, float *pos, float *yaw);
```

Pointer hazard: The segment path divides by the previous segment length, which MUST NOT be zero.

Carries a character along with the moving floor it stands on.

Behavior:

- Does nothing without a floor. For a floor with id 310 whose stamp counter differs from the character's nonzero stamp, re-projects x and z from the floor's previous motion segment onto its current one and adds the segment turn to yaw. Otherwise adds the floor's x, z and yaw change since last frame. Height is unchanged.

Parameters:

- `index`: Character table index. Not range checked.
- `pos`: Position x, y, z. Only x and z change.
- `yaw`: Facing angle in degrees.

### findBestBonePos

```c
void findBestBonePos(BbOb *ob, int idx, float *p0, float *p1, float *outA, float *outB);
```

Pointer hazard: A part with no geometry leaves the box uninitialised, so the outputs are garbage. Vertex selector 0 or 1 needs a parent or child part.

Builds an axis line for a model part: parallel to a given bone direction and passing through the middle of the part's vertex box.

Behavior:

- Transforms the part's vertices by their bone matrices into a frame whose Y axis is p1 - p0, takes the bounding box, and writes the two points of its central Y line at local y 0 and 1 back in bone-matrix space. Only outA and outB are written.

Parameters:

- `ob`: Model and bone matrices.
- `idx`: Part index. Not range checked.
- `p0`: Start of the reference bone segment.
- `p1`: End of the reference bone segment. Only the direction p1 - p0 is used.
- `outA`: Point on the axis at local y 0.
- `outB`: Point on the axis at local y 1.

### findPartCenterPos

```c
void findPartCenterPos(FpOb *ob, int idx, float *out);
```

Pointer hazard: A part with no geometry leaves the box uninitialised. Vertex selector 0 or 1 needs a parent or child part.

Finds the middle of the bounding box of a model part as posed by its bones.

Behavior:

- Transforms every vertex of the part by its own, parent or child bone matrix and writes the box midpoint to out. No other side effects.

Parameters:

- `ob`: Model and bone matrices.
- `idx`: Part index. Not range checked.
- `out`: Midpoint in the space of the bone matrices.

### initialiseChrBoundingBoxData

```c
void initialiseChrBoundingBoxData(ChrBounds *chr);
```

Pointer hazard: Part types outside 0 to 3 leave the bone list uninitialised. Types 1 to 3 require both a parent and a child part.

Derives the hit shapes of every model part and the overall bounding cube of a character.

Behavior:

- For each part writes chr->parts: a sphere (kind 1) when no second bone is found, else a capsule (kind 2) along the tighter of up to two bone axes, stored in the space of the bone that owns most vertices. Then sets chr->min and chr->max to a cube around all vertices, half side the largest half extent plus 0.1.

Parameters:

- `chr`: Character record with its prop and model already set up.

Note: A part without geometry only gets its kind. Its bone, radius and points are left as they were.

### chrLineTestChr

```c
int chrLineTestChr(ChrHitProp *prop, float *start, float *direction, float *end, int mode, float *pos, float *normal, int flags);
```

Tests a ray against a character and reports the hit nearest to the ray start.

Behavior:

- Rejects by the character's bounding cube, then tests each part's sphere or capsule in character-local space. With flags bit 1 the parts that pass are tested triangle by triangle. On a hit writes pos, normal and s_PossibleLastHitPart.

Parameters:

- `prop`: Character prop.
- `start`: Ray start in world space.
- `direction`: Ray direction. The sphere test expects a unit vector.
- `end`: Far end of the segment, used only for the early reject when mode is 0.
- `mode`: 0 rejects when the whole segment lies outside the cube on one side. Nonzero skips that reject.
- `pos`: Hit position in world space. May be null.
- `normal`: Hit normal. May be null.
- `flags`: Bit 0 tests only an upright cylinder of height 1.8 and squared radius 0.09. Bit 1 requires a triangle hit.

Returns: 1 on a hit, otherwise 0. With flags bit 0, the hitTestLineCylinder result.

Note: The flags bit 0 path does not update s_PossibleLastHitPart. The cube center offset is added to the position without applying the character's yaw.

### chrSwipeTestChr

```c
int chrSwipeTestChr(ChrHitProp *prop, float *start, float *a, float *b, float *pos, float *normal);
```

Original bug: For spheres the projection onto the plane uses the unsigned plane distance, so a center behind the plane is moved away from it.
Original bug: For spheres the edge test squares an already squared distance before comparing it with radiusSq.

Pointer hazard: Parallel edges give a zero plane normal and divide by zero.

Tests the triangular area swept between two edges from one origin against a character's hit shapes.

Behavior:

- Works in character-local space. Keeps the part closest to the swipe plane whose contact point lies between the edges, writes it to s_PossibleLastHitPart, and on a hit writes pos and normal in world space.

Parameters:

- `prop`: Character prop.
- `start`: Shared origin of the two edges, world space.
- `a`: Far end of the first edge, world space.
- `b`: Far end of the second edge, world space.
- `pos`: Hit position. May be null.
- `normal`: Unit vector from the part toward the hit. May be null.

Returns: 1 on a hit, otherwise 0.

### chrNew

```c
CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle);
```

Spawns a character: creates its prop, fills its table slot and picks mode, team, colour and name.

Behavior:

- Writes chrnew_lastchrnum, creates a prop with propNew at the pad or the given position, links prop and chrinfo slot, calls chrRespawn, sets the scale and optionally builds the hit shapes.

Parameters:

- `type`: Character type, index into chrs. Not range checked.
- `head`: Head number. With the game settings it selects mode 1, 2 or 3.
- `alt`: Nonzero uses the second model of the type.
- `chrnum`: Slot in the character table. Not range checked.
- `pad`: Spawn pad index, or negative to use x, y, z and angle.
- `bbox`: Nonzero calls initialiseChrBoundingBoxData.
- `x`: Position x, used when pad is negative.
- `y`: Position y, used when pad is negative.
- `z`: Position z, used when pad is negative.
- `angle`: Facing angle, used when pad is negative.

Returns: The new prop.

### chrRespawn

```c
void chrRespawn(int *c);
```

Returns a character record to its freshly spawned state.

Behavior:

- Resets prop alpha and flag bits, per-life fields, timers, floor heights and mine slots, finds the nearest pad, clears parts of the prop's object, sets movement values by the character mode (0 and 1 randomised with newrnd) and picks the head prop.

Parameters:

- `c`: Character record as an int array, with mode, type, head and prop set.

Note: Mode 2 also sets the right hand item to 26. Mode 3 sets both hand items to 0. Mine slots are cleared without resetting the mines' owner.

### chrGetChrHeadPropUse

```c
int chrGetChrHeadPropUse(int body, int head);
```

Maps a body type to the number of its removable head prop.

Behavior:

- Table lookup with no side effects.

Parameters:

- `body`: Body type.
- `head`: Ignored. It is overwritten before use.

Returns: 431 to 496 for bodies 0-24, 26-38, 40-58, 60-64 and 69-72, otherwise -1.

### chrGetChrHeadProp

```c
int chrGetChrHeadProp(int body, int head);
```

Decides whether a character gets a separate head prop and which one.

Behavior:

- With cheat bit 0x4000 allowed, selected and unlocked, maps every body. Otherwise maps the body only for heads 40-49, 60, 61 and 64. No side effects.

Parameters:

- `body`: Body type that chooses the prop.
- `head`: Head number that gates the lookup when the cheat is off.

Returns: The head prop number, or -1 for none.

### chrSelectTeam

```c
void chrSelectTeam(ChrSelect *chr);
```

Assigns the team and colour of a character according to the level and game mode.

Behavior:

- Level 25 and modes 6 and 7 force team 5. Modes 1 to 5 use the configured team when teams are on, else team idx + 1 with a player colour. Other modes change nothing. Writes chr->team and chr->colour.

Parameters:

- `chr`: Character record. Its chrnum selects the configured team.

### chrPreload

```c
void chrPreload(int chr, int head);
```

Pointer hazard: Each sound loop reads the entry before checking the bound, so a full list is read one entry past its end.

Queues the assets a character type needs before the level starts.

Behavior:

- Calls propAddPreLoad for the model and any head prop, and soundAddPreLoad for up to 18 and 6 entries of the two zero terminated sound lists.

Parameters:

- `chr`: Character type, index into chrs. Not range checked.
- `head`: Head number passed to chrGetChrHeadProp.

### chrResetAmmo

```c
void chrResetAmmo(u8 *chr);
```

Empties the ammunition reserve of a character.

Behavior:

- Zeroes the 60 bytes at offset 620 of the record.

Parameters:

- `chr`: Character record.

### chrClearGuns

```c
void chrClearGuns(ChrGunClear *chr);
```

Strips a character of everything it carries, dropping the visible items into the world.

Behavior:

- Skips modes 2 and 3. Otherwise drops the flag (updating team flag state) and both hand props, zeroes the combo, hand types, clips and two flag bits, and disowns and forgets the 20 mines.

Parameters:

- `chr`: Character record.

### chrSelectDeathAnim

```c
void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front);
```

Picks and starts the death animation from the weapon, hit part, surroundings and facing.

Behavior:

- Calls setAnim on the prop, using newrnd for variants. Mode 1 characters play 577 or 579 unless already doing so. Others play 471 for weapon -1, a set for pad flag 2, weapons 8-18 from the front, parts 3-6, or a fall backward or forward. Skeleton mode 1 offsets the animation by 21.

Parameters:

- `prop`: Character prop.
- `weapon`: Weapon that killed, or -1.
- `pos`: Hit position.
- `dir`: Hit direction. A point 100 units back along it is used for the facing test.
- `hit`: Model part that was hit.
- `front`: 1 when hit from the front.

### updateTeamFlags

```c
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
```

Pointer hazard: A carrier team outside 0 to 4 matches no entry, so every entry gets the bit for other teams.

Keeps the per-team flag state bits in step with a flag being taken or let go.

Behavior:

- Sets or clears bits in teamflag[0..4]: bit 0 or 1 for the carrier's team (enemy or own flag), bit 2 or 3 for the other entries.

Parameters:

- `prop`: Prop of the carrying character.
- `bagprop`: Flag prop. Its flag record gives the home team.
- `pickedUp`: 1 sets the bits, 0 clears them. Other values do nothing.

### chrCountKills

```c
int chrCountKills(ChrLossEntry *c);
```

Scores a character's kills against other teams, optionally net of its own deaths.

Behavior:

- Sums the character's kill table over characters of other teams. With game flag 0x10 subtracts every death of the character. No side effects.

Parameters:

- `c`: Character record viewed as a loss table row. Its first word is its index.

Returns: The kill score. It can be negative with flag 0x10.

### chrCountLosses

```c
int chrCountLosses(int *c);
```

Counts how many times a character has been killed, by anyone including itself.

Behavior:

- Sums entry *c of every active character's kill table. No side effects.

Parameters:

- `c`: Pointer to the character index, the first word of its record.

Returns: The number of deaths.

### teamGetScore

```c
int teamGetScore(int team);
```

Totals the score of a team under the current game mode's scoring rule.

Behavior:

- Over all active characters on the team, adds chrCountKills in mode 3 or the stored score in modes 1, 2 and 4 to 7. No side effects.

Parameters:

- `team`: Team number.

Returns: The total, or 0 in other modes.

### chrGetScore

```c
int chrGetScore(int index);
```

Reports one character's score under the current game mode's scoring rule.

Behavior:

- Returns chrCountKills in mode 3 or the stored score in modes 1, 2 and 4 to 7. No side effects.

Parameters:

- `index`: Character table index. Not range checked.

Returns: The score, or 0 in other modes.

### chrGetScale

```c
float chrGetScale(int type);
```

Looks up how large the model of a character type is drawn.

Behavior:

- Reads the chrs table. No side effects.

Parameters:

- `type`: Character type. Not range checked.

Returns: The scale factor.

---

## Related

- Uses: [bullet_layout](../../include/bullet_layout.md), [include/chr](../../include/chr.md), [chr_layout](../../include/chr_layout.md)
- Used By: none
- Related Blobs: none
