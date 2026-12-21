<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Prop) | [Up](Home) | [Next](Propsetup)

# Special

Source: `src/prop/special.c`

## Data

### struct SpecialObModel

```c
struct SpecialObModel
```

No docblock yet.

### struct SpecialOb

```c
struct SpecialOb
```

No docblock yet.

### struct SpecialProp

```c
struct SpecialProp
```

No docblock yet.

### struct WaterGroup

```c
struct WaterGroup
```

No docblock yet.

### struct WaterPart

```c
struct WaterPart
```

No docblock yet.

### struct WaterParameters

```c
struct WaterParameters
```

No docblock yet.

### struct WaterPreloadTexture

```c
struct WaterPreloadTexture
```

No docblock yet.

### struct WaterTextureInfo

```c
struct WaterTextureInfo
```

No docblock yet.

### struct SpecialModelPart

```c
struct SpecialModelPart
```

No docblock yet.

### struct SwingVector

```c
struct SwingVector
```

No docblock yet.

### struct SwingData

```c
struct SwingData
```

No docblock yet.

### struct Spaceship1Part

```c
struct Spaceship1Part
```

No docblock yet.

### struct HologramChr

```c
struct HologramChr
```

No docblock yet.

### struct LiftData

```c
struct LiftData
```

No docblock yet.

### struct PlanetSpawnData

```c
struct PlanetSpawnData
```

No docblock yet.

## Functions

### specialPreload

```c
void specialPreload(void);
```

No docblock yet.

### specialRestart

```c
void specialRestart(void);
```

No docblock yet.

### specialReset

```c
void specialReset(void);
```

No docblock yet.

### specialEnd

```c
void specialEnd(void);
```

No docblock yet.

### specialPropNew

```c
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle);
```

No docblock yet.

### specialPropDelete

```c
void specialPropDelete(SpecialProp *p);
```

No docblock yet.

### vtxlistWaterxyzPre

```c
void vtxlistWaterxyzPre(int index, SpecialProp *p);
```

No docblock yet.

### vtxlistWaterxyz

```c
void vtxlistWaterxyz(const float source[][3], float destination[][3], int count, int mode, SpecialProp *p);
```

No docblock yet.

### vtxlistWaterst

```c
void vtxlistWaterst(const float source[][4], float destination[][4], int count);
```

No docblock yet.

### waterPropNew

```c
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle);
```

No docblock yet.

### waterPropTick

```c
void waterPropTick(SpecialProp *p);
```

No docblock yet.

### streamersPropTick

```c
void streamersPropTick(SpecialProp *p);
```

No docblock yet.

### reflectionsPropTick

```c
void reflectionsPropTick(SpecialProp *p);
```

No docblock yet.

### scannerPropTick

```c
void scannerPropTick(SpecialProp *p);
```

No docblock yet.

### fanPropTick

```c
void fanPropTick(SpecialProp *p);
```

No docblock yet.

### fanshadowPropTick

```c
void fanshadowPropTick(SpecialProp *p);
```

No docblock yet.

### fanscifiPropTick

```c
void fanscifiPropTick(SpecialProp *p);
```

No docblock yet.

### fanChinesePropTick

```c
void fanChinesePropTick(SpecialProp *p);
```

No docblock yet.

### mallfan1PropTick

```c
void mallfan1PropTick(SpecialProp *p);
```

No docblock yet.

### mallfan2PropTick

```c
void mallfan2PropTick(SpecialProp *p);
```

No docblock yet.

### calculateClockTime

```c
void calculateClockTime(void);
```

No docblock yet.

### clockPropTick

```c
void clockPropTick(SpecialProp *p);
```

No docblock yet.

### mallclockPropTick

```c
static void mallclockPropTick(SpecialProp *p);
```

No docblock yet.

### getSwingDirectionMultiplier

```c
float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle);
```

No docblock yet.

### pubsignDamage

```c
void pubsignDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

No docblock yet.

### boatsignDamage

```c
void boatsignDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

No docblock yet.

### gongDamage

```c
void gongDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

No docblock yet.

### bannerDamage

```c
void bannerDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

No docblock yet.

### lanternDamage

```c
void lanternDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

No docblock yet.

### chandelierDamage

```c
void chandelierDamage(SpecialProp *p, float damage, void *source, const float *pos, int hitPart, int hitType, const float *direction);
```

No docblock yet.

### pubsignPropTick

```c
void pubsignPropTick(SpecialProp *p);
```

No docblock yet.

### boatsignPropTick

```c
void boatsignPropTick(SpecialProp *p);
```

No docblock yet.

### gongPropTick

```c
void gongPropTick(SpecialProp *p);
```

No docblock yet.

### bannerPropTick

```c
void bannerPropTick(SpecialProp *p);
```

No docblock yet.

### lanternPropTick

```c
void lanternPropTick(SpecialProp *p);
```

No docblock yet.

### chandelierPropTick

```c
void chandelierPropTick(SpecialProp *p);
```

No docblock yet.

### swingProp

```c
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit);
```

No docblock yet.

### polePropTick

```c
void polePropTick(SpecialProp *p);
```

No docblock yet.

### electricityPropTick

```c
void electricityPropTick(SpecialProp *p);
```

No docblock yet.

### outerwheelsPropTick

```c
void outerwheelsPropTick(SpecialProp *p);
```

No docblock yet.

### innerwheelsPropTick

```c
void innerwheelsPropTick(SpecialProp *p);
```

No docblock yet.

### spaceship1PropTick

```c
void spaceship1PropTick(SpecialProp *p);
```

No docblock yet.

### spaceship2PropTick

```c
void spaceship2PropTick(SpecialProp *p);
```

No docblock yet.

### spaceship3PropTick

```c
void spaceship3PropTick(SpecialProp *p);
```

No docblock yet.

### bigshipPropTick

```c
void bigshipPropTick(SpecialProp *p);
```

No docblock yet.

### greenthingPropTick

```c
void greenthingPropTick(SpecialProp *p);
```

No docblock yet.

### waterfallPropTick

```c
void waterfallPropTick(SpecialProp *p, int mode);
```

No docblock yet.

### hologramPropTick

```c
void hologramPropTick(SpecialProp *p);
```

No docblock yet.

### laserPropTick

```c
void laserPropTick(SpecialProp *p);
```

No docblock yet.

### liftPropTick

```c
void liftPropTick(SpecialProp *p);
```

No docblock yet.

### planetspawnPropTick

```c
void planetspawnPropTick(SpecialProp *p);
```

No docblock yet.

### planetspawn2PropTick

```c
void planetspawn2PropTick(SpecialProp *p);
```

No docblock yet.

### rotatespawnPropTick

```c
void rotatespawnPropTick(SpecialProp *p);
```

No docblock yet.

### blastspawnPropTick

```c
void blastspawnPropTick(SpecialProp *p);
```

No docblock yet.

### ringspawnPropTick

```c
void ringspawnPropTick(SpecialProp *p);
```

No docblock yet.

### splitterdomePropTick

```c
void splitterdomePropTick(SpecialProp *p);
```

No docblock yet.

### tombtorchPropTick

```c
void tombtorchPropTick(SpecialProp *p);
```

No docblock yet.

### specialPropTick

```c
void specialPropTick(SpecialProp *p);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
