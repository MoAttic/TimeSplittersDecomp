<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Cam) | [Up](Home) | [Next](Dl)

# Chr

Source: `src/chr/chr.c`

## Data

### struct ChrDef

```c
struct ChrDef
```

No docblock yet.

### struct ChrLossEntry

```c
struct ChrLossEntry
```

No docblock yet.

### struct ChrFlag

```c
struct ChrFlag
```

No docblock yet.

### struct ChrTeamProp

```c
struct ChrTeamProp
```

No docblock yet.

### struct ChrFlagProp

```c
struct ChrFlagProp
```

No docblock yet.

### struct ChrMine

```c
struct ChrMine
```

No docblock yet.

### struct ChrGunClear

```c
struct ChrGunClear
```

No docblock yet.

### struct FloorMotion

```c
struct FloorMotion
```

No docblock yet.

### struct MovingFloor

```c
struct MovingFloor
```

No docblock yet.

### struct FloorChr

```c
struct FloorChr
```

No docblock yet.

### struct BbSub

```c
struct BbSub
```

No docblock yet.

### struct BbPart

```c
struct BbPart
```

No docblock yet.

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

### struct FpSub

```c
struct FpSub
```

No docblock yet.

### struct FpPart

```c
struct FpPart
```

No docblock yet.

### struct FpGeom

```c
struct FpGeom
```

No docblock yet.

### struct FpModel

```c
struct FpModel
```

No docblock yet.

### struct FpOb

```c
struct FpOb
```

No docblock yet.

### struct ChrHitShape

```c
struct ChrHitShape
```

No docblock yet.

### struct ChrBounds

```c
struct ChrBounds
```

No docblock yet.

### struct ChrHitOb

```c
struct ChrHitOb
```

No docblock yet.

### struct ChrHitProp

```c
struct ChrHitProp
```

No docblock yet.

### struct CnObj

```c
struct CnObj
```

No docblock yet.

### struct CnPad

```c
struct CnPad
```

No docblock yet.

### struct CnProp

```c
struct CnProp
```

No docblock yet.

### struct CnChr

```c
struct CnChr
```

No docblock yet.

### struct CnTeam

```c
struct CnTeam
```

No docblock yet.

### struct RespawnProp

```c
struct RespawnProp
```

No docblock yet.

### struct RespawnObject

```c
struct RespawnObject
```

No docblock yet.

### struct ChrSelect

```c
struct ChrSelect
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

### struct SdPad

```c
struct SdPad
```

No docblock yet.

### struct SdSkel

```c
struct SdSkel
```

No docblock yet.

### struct SdModel

```c
struct SdModel
```

No docblock yet.

### struct SdChr

```c
struct SdChr
```

No docblock yet.

### struct SdProp

```c
struct SdProp
```

No docblock yet.

### struct ChrScoreEntry

```c
struct ChrScoreEntry
```

No docblock yet.

## Functions

### chrRestart

```c
void chrRestart(void);
```

No docblock yet.

### chrReset

```c
void chrReset(void);
```

No docblock yet.

### chrEnd

```c
void chrEnd(void);
```

No docblock yet.

### chrConfirmLastHitPart

```c
void chrConfirmLastHitPart(void);
```

No docblock yet.

### chrGetLastHitPart

```c
int chrGetLastHitPart(void);
```

No docblock yet.

### chrSetLastHitPart

```c
void chrSetLastHitPart(int part);
```

No docblock yet.

### chrAddFloorMoveToPos

```c
void chrAddFloorMoveToPos(int index, float *pos, float *yaw);
```

No docblock yet.

### FindBestBonePos

```c
void FindBestBonePos(BbOb *ob, int idx, float *p0, float *p1, float *outA, float *outB);
```

No docblock yet.

### FindPartCenterPos

```c
void FindPartCenterPos(FpOb *ob, int idx, float *out);
```

No docblock yet.

### InitialiseChrBoundingBoxData

```c
void InitialiseChrBoundingBoxData(ChrBounds *chr);
```

No docblock yet.

### chrLineTestChr

```c
int chrLineTestChr(ChrHitProp *prop, float *start, float *direction, float *end, int mode, float *pos, float *normal, int flags);
```

No docblock yet.

### chrSwipeTestChr

```c
int chrSwipeTestChr(ChrHitProp *prop, float *start, float *a, float *b, float *pos, float *normal);
```

No docblock yet.

### chrNew

```c
CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle);
```

No docblock yet.

### chrRespawn

```c
void chrRespawn(int *c);
```

No docblock yet.

### chrGetChrHeadPropUse

```c
int chrGetChrHeadPropUse(int body, int head);
```

No docblock yet.

### chrGetChrHeadProp

```c
int chrGetChrHeadProp(int body, int head);
```

No docblock yet.

### chrSelectTeam

```c
void chrSelectTeam(ChrSelect *chr);
```

No docblock yet.

### chrPreload

```c
void chrPreload(int chr, int head);
```

No docblock yet.

### chrResetAmmo

```c
void chrResetAmmo(u8 *chr);
```

No docblock yet.

### chrClearGuns

```c
void chrClearGuns(ChrGunClear *chr);
```

No docblock yet.

### chrSelectDeathAnim

```c
void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front);
```

No docblock yet.

### updateTeamFlags

```c
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
```

No docblock yet.

### chrCountKills

```c
int chrCountKills(ChrLossEntry *c);
```

No docblock yet.

### chrCountLosses

```c
int chrCountLosses(int *c);
```

No docblock yet.

### teamGetScore

```c
int teamGetScore(int team);
```

No docblock yet.

### chrGetScore

```c
int chrGetScore(int index);
```

No docblock yet.

### chrGetScale

```c
float chrGetScale(int type);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
