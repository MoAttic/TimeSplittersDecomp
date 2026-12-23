<!-- cakeunbake:generated, do not edit by hand -->

[Prev](blastring.md) | [Up](../../Home.md) | [Next](decal.md)

# credits

Source: `src/fx/credits.c`

## Data

### struct CreditsTextEntry

```c
struct CreditsTextEntry
```

No docblock yet.

### struct TunnelPoint

```c
struct TunnelPoint
```

No docblock yet.

### struct Window

```c
struct Window
```

No docblock yet.

### struct CreditsPreloadTex

```c
struct CreditsPreloadTex
```

No docblock yet.

### struct LocalizedCreditsTextEntry

```c
struct LocalizedCreditsTextEntry
```

No docblock yet.

### struct CreditTag

```c
struct CreditTag
```

No docblock yet.

### struct CreditTexture

```c
struct CreditTexture
```

No docblock yet.

### struct CreditBuffer

```c
struct CreditBuffer
```

No docblock yet.

## Functions

### creditsPreload

```c
void creditsPreload(void);
```

Preloads the tunnel textures used by the credits background.

### creditsReset

```c
void creditsReset(void);
```

Allocates and clears the tunnel slice data, resets the background and text, and zeroes the credits clock.

### creditsEnd

```c
void creditsEnd(void);
```

Drops the pointer to the tunnel slice data.

### creditsTick

```c
void creditsTick(void);
```

Advances the credits clock by one frame and ticks the background and the text.

Note: Quirk: the EU build divides by 50 per second and the other builds by 60.

### creditsGfx

```c
void creditsGfx(void);
```

Draws the credits. Sets the clip to the window, then draws the tunnel background and the scrolling text.

Note: Quirk: the 1.1 build references a renamed blur symbol while the others use a local static.

### creditsRestartTunnel

```c
void creditsRestartTunnel(void);
```

Rebuilds the linked list of tunnel slices so every slice points at the next one and the head returns to the first slice.

### creditsBgReset

```c
void creditsBgReset(void);
```

Resets the tunnel background state and builds the first tunnel slices.

### creditsBgTick

```c
void creditsBgTick(void);
```

Advances the tunnel by one frame. Recycles slices that passed the camera and generates new ones ahead.

### getCreditTunnelPos

```c
void getCreditTunnelPos(float dist, float *x, float *y);
```

Gets the tunnel centre line position at a distance along the tunnel.

Parameters:

- `dist`: Distance along the tunnel.
- `x`: Receives the horizontal offset.
- `y`: Receives the vertical offset.

### getCreditTunnelSection

```c
void getCreditTunnelSection(TunnelPoint *out, int dist);
```

Gets the tunnel section point for a distance along the tunnel.

Parameters:

- `out`: Receives the section point.
- `dist`: Distance along the tunnel in whole units.

### creditsSetQuad

```c
void creditsSetQuad(TunnelData *td, int sliceA, int sliceB, int quad);
```

Fills the vertices of one tunnel quad between two slices.

Parameters:

- `td`: Tunnel slice data to write.
- `sliceA`: First slice index.
- `sliceB`: Second slice index.
- `quad`: Quad index around the ring.

### creditsSetST

```c
void creditsSetST(TunnelData *td, int a, int b);
```

Sets the texture coordinates of a tunnel slice pair.

Parameters:

- `td`: Tunnel slice data to write.
- `a`: First slice index.
- `b`: Second slice index.

### creditRef

```c
static __inline__ void creditRef(void *addr, int count);
```

Keeps a block of memory referenced so the compiler does not drop or reorder it.

Parameters:

- `addr`: Address of the block.
- `count`: Number of items.

### creditsBgGfx

```c
void creditsBgGfx(void);
```

Draws the tunnel background by walking the live slices and emitting their quads.

### creditsTextReset

```c
void creditsTextReset(void);
```

Resets the credits text scroll state.

### creditsTextTick

```c
void creditsTextTick(void);
```

Advances the credits text scroll by one frame.

### creditsCalcTextWave

```c
int creditsCalcTextWave(int y);
```

Calculates the horizontal wave offset for a text line at a screen height.

Parameters:

- `y`: Screen height of the line.

Returns: The offset to apply to the line.

### creditsTextGfx

```c
void creditsTextGfx(void);
```

Draws the credits text lines with the wave offset and fade applied.

---

## Related

- Uses: [credits_layout](../../include/credits_layout.md)
- Used By: none
- Related Blobs: none
