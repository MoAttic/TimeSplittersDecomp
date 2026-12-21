<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Player) | [Up](Home) | [Next](Prop)

# Car

Source: `src/prop/car.c`

## Data

### struct CarData

```c
struct CarData
```

No docblock yet.

### struct Prop

```c
struct Prop
```

No docblock yet.

### struct PathNode

```c
struct PathNode
```

No docblock yet.

### struct PathRelNode

```c
struct PathRelNode
```

No docblock yet.

### struct CarNode

```c
struct CarNode
```

No docblock yet.

### struct CarPathData

```c
struct CarPathData
```

No docblock yet.

### struct CarPair

```c
struct CarPair
```

No docblock yet.

### struct CarTickData

```c
struct CarTickData
```

No docblock yet.

### struct CarPart

```c
struct CarPart
```

No docblock yet.

### struct CarModel

```c
struct CarModel
```

No docblock yet.

### struct CarObInst

```c
struct CarObInst
```

No docblock yet.

### struct VehicleVector

```c
struct VehicleVector
```

No docblock yet.

## Functions

### pathPosUpdateAbs

```c
void pathPosUpdateAbs(Prop *p, float dist);
```

No docblock yet.

### pathPosUpdateRel

```c
void pathPosUpdateRel(Prop *p, float dist);
```

No docblock yet.

### updateData

```c
void updateData(Prop *p);
```

No docblock yet.

### carPropNew

```c
Prop *carPropNew(int a0, int a1, float *a2, int a3, int a4, int a5, int a6);
```

No docblock yet.

### carPropTick

```c
void carPropTick(Prop *p);
```

No docblock yet.

### vehicleDamage

```c
static __inline__ void vehicleDamage(Prop *p, const float direction[3], float damage, const float *piConstant, float turnScale);
```

No docblock yet.

### taxiDamage

```c
void taxiDamage(Prop *p, int source, int hit, int effect, int flags, const float direction[3], float damage);
```

No docblock yet.

### copterDamage

```c
void copterDamage(Prop *p, int source, int hit, int effect, int flags, const float direction[3], float damage);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
