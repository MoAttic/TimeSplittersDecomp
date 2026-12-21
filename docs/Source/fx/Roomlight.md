<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Particle) | [Up](Home) | [Next](Specialfx)

# Roomlight

Source: `src/fx/roomlight.c`

## Data

### struct RoomLight

```c
struct RoomLight
```

No docblock yet.

### struct RoomLightInitial

```c
struct RoomLightInitial
```

No docblock yet.

### struct Override

```c
struct Override
```

No docblock yet.

### struct RoomProp

```c
struct RoomProp
```

No docblock yet.

### struct LightPart

```c
struct LightPart
```

No docblock yet.

### struct LightBuffer

```c
struct LightBuffer
```

No docblock yet.

### struct LightInstance

```c
struct LightInstance
```

No docblock yet.

## Functions

### roomlightRestart

```c
void roomlightRestart(void);
```

No docblock yet.

### roomlightReset

```c
void roomlightReset(void);
```

No docblock yet.

### roomlightEnd

```c
void roomlightEnd(void);
```

No docblock yet.

### vtxlistcolour

```c
void vtxlistcolour(unsigned *src, unsigned *dst, int count, unsigned col, unsigned fac);
```

No docblock yet.

### obInstLight

```c
void obInstLight(void *object, RoomLight *light);
```

No docblock yet.

### roomlightGetRoomColourIntensity

```c
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity);
```

No docblock yet.

### roomlightTick

```c
void roomlightTick(void);
```

No docblock yet.

### roomlightSet

```c
void roomlightSet(int room, int mode, int col1, int col2, float speed, float phase);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
