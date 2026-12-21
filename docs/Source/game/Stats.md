<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Signon) | [Up](Home) | [Next](Unlock)

# Stats

Source: `src/game/stats.c`

## Data

### struct PlayerStats

```c
struct PlayerStats
```

No docblock yet.

### struct StatsGameParms

```c
struct StatsGameParms
```

No docblock yet.

### struct LifeStats

```c
struct LifeStats
```

No docblock yet.

## Functions

### StatsReset

```c
void StatsReset(void);
```

No docblock yet.

### StatsResetStruct

```c
void StatsResetStruct(PlayerStats *s);
```

No docblock yet.

### StatsRestart

```c
void StatsRestart(void);
```

No docblock yet.

### StatsTick

```c
int StatsTick(void);
```

No docblock yet.

### StatsKillMade

```c
void StatsKillMade(int *from, int *to);
```

No docblock yet.

### StatsBodyPartHit

```c
void StatsBodyPartHit(int *chr_from, int *chr_to, int part);
```

No docblock yet.

### StatsGetMax

```c
int StatsGetMax(int stat, int count);
```

No docblock yet.

### StatsGetMin

```c
int StatsGetMin(int stat, int count);
```

No docblock yet.

### StatsGetAverage

```c
float StatsGetAverage(int stat, int count);
```

No docblock yet.

### StatsCalc

```c
void StatsCalc(void);
```

No docblock yet.

### StatsCalcMedals

```c
void StatsCalcMedals(void);
```

No docblock yet.

### StatsSet

```c
void StatsSet(int stat, int chr, float val);
```

No docblock yet.

### StatsAdd

```c
void StatsAdd(int stat, int chr, float val);
```

No docblock yet.

### StatsGet

```c
float StatsGet(int stat, int chr);
```

No docblock yet.

### StatsGetGun

```c
float StatsGetGun(int stat, int chr, int gun);
```

No docblock yet.

### StatsGetChar

```c
float StatsGetChar(int stat, int chr, int other);
```

No docblock yet.

### StatsSetGun

```c
void StatsSetGun(int stat, int chr, int gun, float val);
```

No docblock yet.

### StatsAddGun

```c
void StatsAddGun(int stat, int chr, int gun, float val);
```

No docblock yet.

### StatsSetChar

```c
void StatsSetChar(int stat, int chr, int chr2, float val);
```

No docblock yet.

### StatsAddChar

```c
void StatsAddChar(int stat, int chr, int chr2, float val);
```

No docblock yet.

### StatsLifeReset

```c
void StatsLifeReset(LifeStats *stats);
```

No docblock yet.

### StatsAddToLife

```c
void StatsAddToLife(LifeStats *life, int player);
```

No docblock yet.

### StatsGetOverallLifestats

```c
void StatsGetOverallLifestats(LifeStats *out, LifeStats *s1, LifeStats *s2, LifeStats *s3);
```

No docblock yet.

### StatsGetAward

```c
int StatsGetAward(int player, int slot);
```

No docblock yet.

### StatsGetNumAwards

```c
int StatsGetNumAwards(int player);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
