<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../cam/cam.md) | [Up](../../Home.md) | [Next](../em/dl.md)

# chr

Source: `src/chr/chr.c`

## Data

### struct BbGeom

```c
struct BbGeom
```

No docblock yet.

### struct BbModel

```c
struct BbModel
```

No docblock yet.

### struct BbOb

```c
struct BbOb
```

No docblock yet.

### struct FpGeom

```c
struct FpGeom
```

No docblock yet.

### struct CnTeam

```c
struct CnTeam
```

No docblock yet.

### struct RespawnObject

```c
struct RespawnObject
```

No docblock yet.

### struct ChrTeamCol

```c
struct ChrTeamCol
```

No docblock yet.

### struct CpSounds

```c
struct CpSounds
```

No docblock yet.

## Functions

### chrRestart

```c
void chrRestart(void);
```

Clears the character table. Holds 4 characters in the front end level 102 and 108 otherwise.

### chrReset

```c
void chrReset(void);
```

Allocates the character table and clears it.

### chrEnd

```c
void chrEnd(void);
```

Drops the character table unless the level is only restarting.

### chrConfirmLastHitPart

```c
void chrConfirmLastHitPart(void);
```

Commits the body part that was possibly hit as the last hit part.

### chrGetLastHitPart

```c
int chrGetLastHitPart(void);
```

Gets the body part that was hit last.

Returns: The part index.

### chrSetLastHitPart

```c
void chrSetLastHitPart(int part);
```

Sets the body part that was hit last.

Parameters:

- `part`: Part index.

### chrAddFloorMoveToPos

```c
void chrAddFloorMoveToPos(int index, float *pos, float *yaw);
```

Carries a character with the moving floor it stands on. Applies the floor move and turn since the last stamp to the position and the yaw.

Parameters:

- `index`: Character index.
- `pos`: Position, updated.
- `yaw`: Yaw, updated.

### FindBestBonePos

```c
void FindBestBonePos(BbOb *ob, int idx, float *p0, float *p1, float *outA, float *outB);
```

Finds the pair of points on a bone box that is nearest to a segment.

Parameters:

- `ob`: Model holding the part.
- `idx`: Part index.
- `p0`: Segment start.
- `p1`: Segment end.
- `outA`: Receives the point on the segment.
- `outB`: Receives the point on the bone.

### FindPartCenterPos

```c
void FindPartCenterPos(FpOb *ob, int idx, float *out);
```

Finds the center of a model part in world space.

Parameters:

- `ob`: Model holding the part.
- `idx`: Part index.
- `out`: Receives the center.

### InitialiseChrBoundingBoxData

```c
void InitialiseChrBoundingBoxData(ChrBounds *chr);
```

Builds the bounding box and radius of a character from the parts of its model.

Parameters:

- `chr`: Character whose bounds are filled.

### chrLineTestChr

```c
int chrLineTestChr(ChrHitProp *prop, float *start, float *direction, float *end, int mode, float *pos, float *normal, int flags);
```

Tests a line against the hit boxes of a character. Takes the nearest hit within the line limit.

Parameters:

- `prop`: Character prop.
- `start`: Line start.
- `direction`: Line direction.
- `end`: Line end.
- `mode`: Test mode.
- `pos`: Receives the hit position.
- `normal`: Receives the hit normal.
- `flags`: Test flags.

Returns: Nonzero when the line hit.

### chrSwipeTestChr

```c
int chrSwipeTestChr(ChrHitProp *prop, float *start, float *a, float *b, float *pos, float *normal);
```

Tests a swipe, the area between two edges moving through the world, against the hit boxes of a character.

Parameters:

- `prop`: Character prop.
- `start`: Swipe origin.
- `a`: First swipe edge.
- `b`: Second swipe edge.
- `pos`: Receives the hit position.
- `normal`: Receives the hit normal.

Returns: Nonzero when the swipe hit.

### chrNew

```c
CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle);
```

Creates a character prop of a type at a position and sets up its model, heads and bounds.

Parameters:

- `type`: Character type.
- `head`: Head to use.
- `alt`: Nonzero to use the second model.
- `chrnum`: Slot in the character table.
- `pad`: Spawn pad.
- `bbox`: Bounding box setting.
- `x`: Position x.
- `y`: Position y.
- `z`: Position z.
- `angle`: Facing angle.

Returns: The new prop.

### chrRespawn

```c
void chrRespawn(int *c);
```

Brings a dead character back with full state and clears its transient values. Sets the flag bits that a living character has.

Parameters:

- `c`: Character record.

### chrGetChrHeadPropUse

```c
int chrGetChrHeadPropUse(int body, int head);
```

Maps a body to its head prop number. Gives 431 and up for the first bodies.

Parameters:

- `body`: Body type.
- `head`: Ignored, the head is chosen from the body.

Returns: The head prop number.

### chrGetChrHeadProp

```c
int chrGetChrHeadProp(int body, int head);
```

Gets the head prop to use for a body and a head. Uses the body head table when the head swap cheat is on.

Parameters:

- `body`: Body type.
- `head`: Head type.

Returns: The head prop number.

### chrSelectTeam

```c
void chrSelectTeam(ChrSelect *chr);
```

Picks the team and color of a character for the level. Level 25 forces team 5.

Parameters:

- `chr`: Character select record.

### chrPreload

```c
void chrPreload(int chr, int head);
```

Queues the model and sounds that a character type needs.

Parameters:

- `chr`: Character type.
- `head`: Head type.

### chrResetAmmo

```c
void chrResetAmmo(u8 *chr);
```

Clears the ammo counts of a character.

Parameters:

- `chr`: Character record.

### chrClearGuns

```c
void chrClearGuns(ChrGunClear *chr);
```

Drops the held items and clears the guns and mines of a character. Does nothing for a character of mode 2 or 3.

Parameters:

- `chr`: Character record.

### chrSelectDeathAnim

```c
void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front);
```

Chooses the death animation from the weapon, the hit position and the facing.

Parameters:

- `prop`: Character prop.
- `weapon`: Weapon that killed, or -1.
- `pos`: Hit position.
- `dir`: Hit direction.
- `hit`: Body part that was hit.
- `front`: Nonzero when hit from the front.

### updateTeamFlags

```c
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
```

Updates the flag carry state of a team when a flag is picked up or dropped.

Parameters:

- `prop`: Character prop.
- `bagprop`: Flag prop.
- `pickedUp`: Nonzero when picked up, 0 when dropped.

### chrCountKills

```c
int chrCountKills(ChrLossEntry *c);
```

Counts the kills of a character from the losses of the other teams.

Parameters:

- `c`: Loss table row of the character.

Returns: Number of kills.

### chrCountLosses

```c
int chrCountLosses(int *c);
```

Counts how often a character was killed by all the others.

Parameters:

- `c`: Index of the character.

Returns: Number of losses.

### teamGetScore

```c
int teamGetScore(int team);
```

Totals the score of a team by the scoring rule of the game.

Parameters:

- `team`: Team number.

Returns: The score.

### chrGetScore

```c
int chrGetScore(int index);
```

Gets the score of a character by the scoring rule of the game.

Parameters:

- `index`: Character index.

Returns: The score.

### chrGetScale

```c
float chrGetScale(int type);
```

Gets the model scale of a character type.

Parameters:

- `type`: Character type.

Returns: The scale.

---

## Related

- Uses: [chr_layout](../../include/chr_layout.md)
- Used By: none
- Related Blobs: none
