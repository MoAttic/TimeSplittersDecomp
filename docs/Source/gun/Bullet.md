<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Unlock) | [Up](Home) | [Next](Cartridge)

# Bullet

Source: `src/gun/bullet.c`

## Data

### struct BulletOb

```c
struct BulletOb
```

No docblock yet.

### struct BulletPart

```c
struct BulletPart
```

No docblock yet.

### struct BulletRoomProp

```c
struct BulletRoomProp
```

No docblock yet.

### struct BulletOwnerProp

```c
struct BulletOwnerProp
```

No docblock yet.

### struct Bullet

```c
struct Bullet
```

No docblock yet.

### struct BulletPlayer

```c
struct BulletPlayer
```

No docblock yet.

### struct BulletChr

```c
struct BulletChr
```

No docblock yet.

## Functions

### bulletRestart

```c
void bulletRestart(void);
```

No docblock yet.

### bulletReset

```c
void bulletReset(void);
```

No docblock yet.

### disconnect

```c
void disconnect(int idx, int group);
```

No docblock yet.

### bulletGetGroupType

```c
int bulletGetGroupType(int type);
```

No docblock yet.

### bulletTypeExplosive

```c
int bulletTypeExplosive(int type);
```

No docblock yet.

### addhead

```c
void addhead(int idx, int group);
```

No docblock yet.

### addtail

```c
void addtail(int idx, int group);
```

No docblock yet.

### bulletNew

```c
Bullet *bulletNew(int type);
```

No docblock yet.

### bulletFree

```c
void bulletFree(Bullet *b);
```

No docblock yet.

### updateProximityProps

```c
void updateProximityProps(Bullet *b, void *owner);
```

No docblock yet.

### bulletInitialiseStraightLineTest

```c
void bulletInitialiseStraightLineTest(Bullet *b);
```

No docblock yet.

### bulletStraightLineTest

```c
void *bulletStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass);
```

No docblock yet.

### bulletNonStraightLineTest

```c
int bulletNonStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass);
```

No docblock yet.

### bulletExplodeMines

```c
void bulletExplodeMines(float *pos, float radius);
```

No docblock yet.

### bulletGetMinesAttachedToProp

```c
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c);
```

No docblock yet.

### bulletExplodeRemoteMine

```c
void bulletExplodeRemoteMine(Bullet *b);
```

No docblock yet.

### ricochetsfx

```c
void ricochetsfx(int type, float *pos);
```

No docblock yet.

### bulletGfx

```c
void bulletGfx(void);
```

No docblock yet.

### bulletEnd

```c
void bulletEnd(void);
```

No docblock yet.

### bulletGetBulletColour

```c
void bulletGetBulletColour(int type, float *rgb);
```

No docblock yet.

### bulletGetClosest

```c
Bullet *bulletGetClosest(float *pos, float *distance);
```

No docblock yet.

### bulletProcessGlasshits

```c
void bulletProcessGlasshits(Bullet *b, void *a1);
```

No docblock yet.

### bulletMakeAttachedMinesInvisible

```c
void bulletMakeAttachedMinesInvisible(void *prop);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
