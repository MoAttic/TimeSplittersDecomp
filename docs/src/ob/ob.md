<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../move/move.md) | [Up](../../Home.md) | [Next](../pad/pad.md)

# ob

Source: `src/ob/ob.c`

## Data

### struct ObModel

```c
struct ObModel
```

No docblock yet.

### struct ObInst

```c
struct ObInst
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

## Functions

### v3Normalize

```c
void v3Normalize(float *dst, const float *src);
```

Normalizes a 3D vector by dividing by its length.

Parameters:

- `dst`: Output vector.
- `src`: Input vector.

Note: Quirk: a zero vector gives NaN values because there is no length check. The sqrt.s macro emits the R5900 encoding.

### v3NormalizeFaster

```c
void v3NormalizeFaster(float *dst, const float *src);
```

Normalizes a 3D vector using one reciprocal and three multiplies.

Parameters:

- `dst`: Output vector.
- `src`: Input vector.

### bglightRestart

```c
void bglightRestart(void);
```

Restarts the background light list. It does nothing.

### bglightReset

```c
void bglightReset(void);
```

Clears the background light list and restarts it.

### bglightAdd

```c
void bglightAdd(ObModel **ob);
```

Adds every light of every part of a model to the background light list. The list holds at most 300 lights and further lights are dropped.

Parameters:

- `ob`: Pointer to the model pointer.

### bglightGet

```c
void bglightGet(LitInst *inst, float *pos, LightTest **first, LightTest **second);
```

Finds the two nearest background lights for an instance. It reuses the cached pair for seven of every eight frames per instance and refreshes when a cached light is 20 units away or more. Directional lights facing away are ignored.

Parameters:

- `inst`: Lit instance that stores the cached light indices.
- `pos`: World position of the point to light.
- `first`: Receives the nearest light test.
- `second`: Receives the second nearest light test.

### bgBulletGetClosest

```c
ObBullet *bgBulletGetClosest(ObInst *inst, float *pos, float *strength);
```

Finds the bullet or explosion that lights an instance most strongly. Player instances 201 to 204 first use their gun muzzle flash. Otherwise it takes the closest bullet or explosion and writes the strength.

Parameters:

- `inst`: Lit instance.
- `pos`: World position of the point to light.
- `strength`: Receives the light strength.

Returns: The closest bullet, or null when only an explosion lights the point.

Note: Quirk: US 1.1 and later versions differ. Later versions refresh the explosion search once per four frames per instance.

---

## Related

- Uses: [ob_layout](../../include/ob_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
