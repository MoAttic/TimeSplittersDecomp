<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Move) | [Up](Home) | [Next](Pad)

# Ob

Source: `src/ob/ob.c`

## Data

### struct ObModel

```c
struct ObModel
```

No docblock yet.

### struct ObBgLight

```c
struct ObBgLight
```

No docblock yet.

### struct ObPart

```c
struct ObPart
```

No docblock yet.

### struct ObTexInfo

```c
struct ObTexInfo
```

No docblock yet.

### struct ObLightOwner

```c
struct ObLightOwner
```

No docblock yet.

### struct ObInst

```c
struct ObInst
```

No docblock yet.

### struct ObInstDel

```c
struct ObInstDel
```

No docblock yet.

### struct ObTex

```c
struct ObTex
```

No docblock yet.

### struct ObPreloadInfo

```c
struct ObPreloadInfo
```

No docblock yet.

### struct ObPreloadTail

```c
struct ObPreloadTail
```

No docblock yet.

### struct Light

```c
struct Light
```

No docblock yet.

### struct LightTest

```c
struct LightTest
```

No docblock yet.

### struct Lighting

```c
struct Lighting
```

No docblock yet.

### struct LitInst

```c
struct LitInst
```

No docblock yet.

### struct ObFlashState

```c
struct ObFlashState
```

No docblock yet.

### struct ObFlash

```c
struct ObFlash
```

No docblock yet.

### struct ObHand

```c
struct ObHand
```

No docblock yet.

### struct ObPlayer

```c
struct ObPlayer
```

No docblock yet.

### struct ObBullet

```c
struct ObBullet
```

No docblock yet.

## Functions

### v3Normalize

```c
void v3Normalize(float *dst, const float *src);
```

No docblock yet.

### v3NormalizeFaster

```c
void v3NormalizeFaster(float *dst, const float *src);
```

No docblock yet.

### bglightRestart

```c
void bglightRestart(void);
```

No docblock yet.

### bglightReset

```c
void bglightReset(void);
```

No docblock yet.

### bglightAdd

```c
void bglightAdd(ObModel **ob);
```

No docblock yet.

### bglightGet

```c
void bglightGet(LitInst *inst, float *pos, LightTest **first, LightTest **second);
```

No docblock yet.

### bgBulletGetClosest

```c
ObBullet *bgBulletGetClosest(ObInst *inst, float *pos, float *strength);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
