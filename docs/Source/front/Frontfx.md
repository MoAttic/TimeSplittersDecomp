<!-- cakeunbake:generated, do not edit by hand -->

[Prev](FrontMpg) | [Up](Home) | [Next](Frontred)

# Frontfx

Source: `src/front/frontfx.c`

## Data

### struct FrontTexInfo

```c
struct FrontTexInfo
```

No docblock yet.

### struct FrontTexBuf

```c
struct FrontTexBuf
```

No docblock yet.

### struct FrontTexture

```c
struct FrontTexture
```

No docblock yet.

### struct FrontFlares

```c
struct FrontFlares
```

No docblock yet.

### struct LogoLayer

```c
struct LogoLayer
```

No docblock yet.

### struct WavePoint

```c
struct WavePoint
```

No docblock yet.

### struct WaveTag

```c
struct WaveTag
```

No docblock yet.

## Functions

### frontfxPreload

```c
void frontfxPreload(void);
```

No docblock yet.

### frontfxReset

```c
void frontfxReset(void);
```

No docblock yet.

### frontfxFinished

```c
int frontfxFinished(int layer);
```

No docblock yet.

### frontfxTick

```c
void frontfxTick(int state);
```

No docblock yet.

### frontfxGfx

```c
void frontfxGfx(int state);
```

No docblock yet.

### frontfxLogoGfx

```c
void frontfxLogoGfx(int state);
```

No docblock yet.

### frontfxRenderLayer

```c
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r);
```

No docblock yet.

### frontfxPageIn

```c
void frontfxPageIn(void);
```

No docblock yet.

### frontfxPageOut

```c
void frontfxPageOut(void);
```

No docblock yet.

### frontfxBgTick

```c
void frontfxBgTick(void);
```

No docblock yet.

### drawWaveQuad

```c
static inline void drawWaveQuad(int *v);
```

No docblock yet.

### frontfxWaveyTexture

```c
void frontfxWaveyTexture(int tex, unsigned int colour, int repeatX, int repeatY, float xx, float xy, float yx, float yy, float tx, float ty, float ux, float uy, float ampX, float ampY, float scrollX, float scrollY);
```

No docblock yet.

### frontfxBgGfx

```c
void frontfxBgGfx(void);
```

No docblock yet.

### frontfxGoodiesReset

```c
void frontfxGoodiesReset(void);
```

No docblock yet.

### frontfxGoodiesTick

```c
void frontfxGoodiesTick(void);
```

No docblock yet.

### frontfxGoodiesGfx

```c
void frontfxGoodiesGfx(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
