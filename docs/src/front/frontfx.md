<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front_mpg.md) | [Up](../../Home.md) | [Next](frontred.md)

# frontfx

Source: `src/front/frontfx.c`

## Data

### struct FrontTexBuf

```c
struct FrontTexBuf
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

Queues the logo and background textures of the front end effects.

### frontfxReset

```c
void frontfxReset(void);
```

Resolves the loaded effect textures and resets the effect state.

### frontfxFinished

```c
int frontfxFinished(int layer);
```

Tells whether an effect layer has finished its animation.

Parameters:

- `layer`: Layer number.

Returns: 1 when finished, else 0.

### frontfxTick

```c
void frontfxTick(int state);
```

Advances the front end effects and handles a change of their state.

Parameters:

- `state`: Effect state to be in, such as the logo or menu state.

### frontfxGfx

```c
void frontfxGfx(int state);
```

Draws the front end effect layers.

Parameters:

- `state`: Effect state to draw.

### frontfxLogoGfx

```c
void frontfxLogoGfx(int state);
```

Draws the animated logo layers.

Parameters:

- `state`: Effect state to draw.

### frontfxRenderLayer

```c
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r);
```

Draws one logo layer with a scale and color.

Parameters:

- `layer`: Layer number.
- `sx`: Horizontal scale.
- `sy`: Vertical scale.
- `a`: Alpha, from 0 to 1.
- `b`: Blue, from 0 to 1.
- `g`: Green, from 0 to 1.
- `r`: Red, from 0 to 1.

### frontfxPageIn

```c
void frontfxPageIn(void);
```

Hook called when a page opens.

Note: Empty in most versions, and resets the background scroll in one.

### frontfxPageOut

```c
void frontfxPageOut(void);
```

Hook called when a page closes.

Note: Empty in most versions, and resets the background scroll in one.

### frontfxBgTick

```c
void frontfxBgTick(void);
```

Advances the scrolling of the background layers.

### drawWaveQuad

```c
static inline void drawWaveQuad(int *v);
```

Emits one wavy quad of the background into the display list.

Parameters:

- `v`: Vertex data of the quad.

### frontfxWaveyTexture

```c
void frontfxWaveyTexture(int tex, unsigned int colour, int repeatX, int repeatY, float xx, float xy, float yx, float yy, float tx, float ty, float ux, float uy, float ampX, float ampY, float scrollX, float scrollY);
```

Draws a texture warped by sine waves across a grid.

Parameters:

- `tex`: Texture number.
- `colour`: Packed color.
- `repeatX`: Horizontal repeat count.
- `repeatY`: Vertical repeat count.
- `xx`: Horizontal axis x component.
- `xy`: Horizontal axis y component.
- `yx`: Vertical axis x component.
- `yy`: Vertical axis y component.
- `tx`: Horizontal offset.
- `ty`: Vertical offset.
- `ux`: Horizontal size.
- `uy`: Vertical size.
- `ampX`: Wave amplitude in x.
- `ampY`: Wave amplitude in y.
- `scrollX`: Horizontal scroll.
- `scrollY`: Vertical scroll.

### frontfxBgGfx

```c
void frontfxBgGfx(void);
```

Draws the two wavy background layers of the front end.

### frontfxGoodiesReset

```c
void frontfxGoodiesReset(void);
```

Clears the unlock announcement effect.

### frontfxGoodiesTick

```c
void frontfxGoodiesTick(void);
```

Advances the unlock announcement effect.

### frontfxGoodiesGfx

```c
void frontfxGoodiesGfx(void);
```

Draws the unlock announcement effect.

---

## Related

- Uses: [frontfx_layout](../../include/frontfx_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
