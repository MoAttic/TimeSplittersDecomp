<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Lv) | [Up](Home) | [Next](MmDialogs)

# Lvsetup

Source: `src/lv/lvsetup.c`

## Data

### struct LvChunk

```c
struct LvChunk
```

No docblock yet.

### struct LvItemDef

```c
struct LvItemDef
```

No docblock yet.

### struct LvTsParms

```c
struct LvTsParms
```

No docblock yet.

### struct LvTileSetSetup

```c
struct LvTileSetSetup
```

No docblock yet.

### struct TilePads

```c
struct TilePads
```

No docblock yet.

### struct TileRef

```c
struct TileRef
```

No docblock yet.

### struct TileProp

```c
struct TileProp
```

No docblock yet.

### struct LvGunCombo

```c
struct LvGunCombo
```

No docblock yet.

### struct LvGun

```c
struct LvGun
```

No docblock yet.

### struct LastStandSpawn

```c
struct LastStandSpawn
```

No docblock yet.

### struct LastStandLevel

```c
struct LastStandLevel
```

No docblock yet.

### struct LastStandCharacter

```c
struct LastStandCharacter
```

No docblock yet.

### struct SpawnPad

```c
struct SpawnPad
```

No docblock yet.

### struct SpawnLevel

```c
struct SpawnLevel
```

No docblock yet.

### struct LvPad

```c
struct LvPad
```

No docblock yet.

### struct LvPlayer

```c
struct LvPlayer
```

No docblock yet.

### struct LvSetupProp

```c
struct LvSetupProp
```

No docblock yet.

### struct LvSetupExtref

```c
struct LvSetupExtref
```

No docblock yet.

### struct LvSetup

```c
struct LvSetup
```

No docblock yet.

### struct LvEffect

```c
struct LvEffect
```

No docblock yet.

### struct LvPreA

```c
struct LvPreA
```

No docblock yet.

### struct LvPreB

```c
struct LvPreB
```

No docblock yet.

### struct LvPreC

```c
struct LvPreC
```

No docblock yet.

### struct LvPreD

```c
struct LvPreD
```

No docblock yet.

### struct LvPreE

```c
struct LvPreE
```

No docblock yet.

### struct LvPreSetup

```c
struct LvPreSetup
```

No docblock yet.

### struct LvPreParms

```c
struct LvPreParms
```

No docblock yet.

## Functions

### lvTileSetLevelPreload

```c
void lvTileSetLevelPreload(void);
```

No docblock yet.

### lvAllocTileSetSetup

```c
void lvAllocTileSetSetup(LvTileSetSetup *s);
```

No docblock yet.

### lvCreateTileSetSetup

```c
void lvCreateTileSetSetup(LvTileSetSetup *s);
```

No docblock yet.

### lvGetLevelChrTypeNums

```c
int *lvGetLevelChrTypeNums(int level);
```

No docblock yet.

### lvGetChrTypeNumFromSetup

```c
void lvGetChrTypeNumFromSetup(int slot, int *selected, int *levelDefault);
```

No docblock yet.

### lvGetGunComboNums

```c
int lvGetGunComboNums(int a0);
```

No docblock yet.

### lvIsValidGunCombo

```c
int lvIsValidGunCombo(int combo, int a1);
```

No docblock yet.

### lvGetARCADESetup

```c
void *lvGetARCADESetup(int level);
```

No docblock yet.

### lvGetSTORYSetup

```c
void *lvGetSTORYSetup(int level);
```

No docblock yet.

### lvGetLevelSetup

```c
void *lvGetLevelSetup(int level);
```

No docblock yet.

### lvGetPropNum

```c
int lvGetPropNum(int propid);
```

No docblock yet.

### lvGetRandomLastStandNPC

```c
LastStandSpawn *lvGetRandomLastStandNPC(int group);
```

No docblock yet.

### lvGetRandomPad

```c
int lvGetRandomPad(int chr, int input);
```

No docblock yet.

### lvGetRandomPlayerSpawn

```c
int lvGetRandomPlayerSpawn(int a0);
```

No docblock yet.

### lvGetRandomAiSpawn

```c
int lvGetRandomAiSpawn(int a0);
```

No docblock yet.

### lvGetRandomPadExtref

```c
int lvGetRandomPadExtref(int flags, float *pos);
```

No docblock yet.

### lvGetPseudoRandomPadExtref

```c
int lvGetPseudoRandomPadExtref(int flags);
```

No docblock yet.

### lvGetPadExtrefFromData

```c
int lvGetPadExtrefFromData(int data);
```

No docblock yet.

### lvLevelSetPadNumbers

```c
void lvLevelSetPadNumbers(void);
```

No docblock yet.

### setupProp

```c
void setupProp(LvSetupProp *p);
```

No docblock yet.

### lvCheckCreateFlags

```c
int lvCheckCreateFlags(unsigned int flags);
```

No docblock yet.

### lvCheckCreateFlagsChallenge

```c
int lvCheckCreateFlagsChallenge(unsigned int flags);
```

No docblock yet.

### lvLevelSetupPreload

```c
void lvLevelSetupPreload(void);
```

No docblock yet.

### lvLevelSetup

```c
void lvLevelSetup(void);
```

No docblock yet.

### lvGetOverseerState

```c
int lvGetOverseerState(void);
```

No docblock yet.

### lvGetOverseerBackSleepTime

```c
float lvGetOverseerBackSleepTime(void);
```

No docblock yet.

### lvInitStoryState

```c
void lvInitStoryState(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
