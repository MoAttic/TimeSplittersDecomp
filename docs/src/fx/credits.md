<!-- cakeunbake:generated, do not edit by hand -->

[Prev](blastring.md) | [Up](../../Home.md) | [Next](decal.md)

# credits

Source: `src/fx/credits.c`

## Data

None.

## Functions

### creditsPreload

```c
void creditsPreload(void);
```

Preloads the tunnel textures of the credits background.

Behavior:

- Queues the three names of tunneltexturename.

### creditsReset

```c
void creditsReset(void);
```

Sets up the credits screen.

Behavior:

- Allocates and zeroes 40 tunnel slices, resets the background and the text, and zeroes the credits clock.

### creditsEnd

```c
void creditsEnd(void);
```

Ends the credits screen.

Behavior:

- Drops the pointer to the tunnel slices.

### creditsTick

```c
void creditsTick(void);
```

Advances the credits by one frame.

Behavior:

- Adds the frame time in seconds to creditstime (50 frames per second on EU, else 60), then ticks the background and the text.

### creditsGfx

```c
void creditsGfx(void);
```

Draws the credits screen.

Behavior:

- Clips to the window, draws tunnel and text and applies a motion blur of strength 88. During the first 1.9 seconds also fills the screen with a blended rectangle.

### creditsRestartTunnel

```c
void creditsRestartTunnel(void);
```

Rebuilds the whole tunnel from its start.

Behavior:

- Links the 40 slices, numbers them so the tail is section 0 and the head section 39, builds their quads and clears currenttunnelsection.

### creditsBgReset

```c
void creditsBgReset(void);
```

Resets the tunnel background.

Behavior:

- Looks up the textures, rebuilds the tunnel, fills the constant DMA packets, randomises the colours of the path points and clears the wave state.

### creditsBgTick

```c
void creditsBgTick(void);
```

Advances the tunnel background by one frame.

Behavior:

- Flies the camera along the path, wrapping at 270000 units, recycles at most one passed slice to the far end and rescrolls every slice.

### getCreditTunnelPos

```c
void getCreditTunnelPos(float dist, float *x, float *y);
```

Gets the tunnel centre line position at a distance.

Behavior:

- Cosine eases between the path points, which are 50 units apart and repeat after 54.

Parameters:

- `dist`: Distance along the tunnel.
- `x`: Receives the horizontal offset.
- `y`: Receives the vertical offset.

### getCreditTunnelSection

```c
void getCreditTunnelSection(TunnelPoint *out, int dist);
```

Interpolates the path point of a tunnel section.

Behavior:

- Cosine eases position, radius and layer colours between two path points, ten sections apart, and halves the colours.

Parameters:

- `out`: Receives the section point.
- `dist`: Section number; repeats every 540.

### creditsSetQuad

```c
void creditsSetQuad(TunnelData *td, int sliceA, int sliceB, int quad);
```

Builds one quad of a tunnel slice for all three layers.

Behavior:

- Writes vertex positions, the fixed q and w coordinates and vertex colours.

Parameters:

- `td`: Slice to write.
- `sliceA`: Section number of the first end.
- `sliceB`: Section number of the second end.
- `quad`: Quad index around the ring, 0 to 11.

### creditsSetST

```c
void creditsSetST(TunnelData *td, int a, int b);
```

Scrolls the texture coordinates and fades a tunnel slice.

Behavior:

- Sets s and t of every vertex with the layer scroll and sets the vertex alpha from the distance to the camera.

Parameters:

- `td`: Slice to write.
- `a`: Section number of the first end.
- `b`: Section number of the second end.

### creditRef

```c
static __inline__ void creditRef(void *addr, int count);
```

Appends a DMA reference tag to the display list.

Behavior:

- Writes a ref tag at gfxtag and advances the cursor. The data MUST stay valid until the DMA has read it.

Parameters:

- `addr`: Packet data.
- `count`: Length in quadwords.

### creditsBgGfx

```c
void creditsBgGfx(void);
```

Draws the tunnel background.

Behavior:

- Builds the camera matrix and queues the three layers of every live slice by reference.

### creditsTextReset

```c
void creditsTextReset(void);
```

Restarts the credits text and camera.

Behavior:

- Returns to the first script entry, clears the page time and roll and places the camera at z -10.

### creditsTextTick

```c
void creditsTextTick(void);
```

Advances the credits text by one frame.

Behavior:

- Moves to the next page after its wait and hold times plus 8 seconds, wrapping at the end, and centres the page vertically.

### creditsCalcTextWave

```c
int creditsCalcTextWave(int y);
```

Calculates the horizontal offset of a text line.

Behavior:

- Lines slide in from 700 along a damped wave and leave to the left, lower lines up to 2 seconds later; returns 0 while the page holds still.

Parameters:

- `y`: Screen height of the line.

Returns: The x offset in pixels.

Note: The search returns from inside the while, whose body runs once. Every for or do search tried gives other code, because the compiler then walks the two tables with pointers.

### creditsTextGfx

```c
void creditsTextGfx(void);
```

Draws the current page of credits text.

Behavior:

- Aligns each line left, centred or right, adds the wave offset and outlines lines that have an outline colour. Draws nothing before the page wait time.

---

## Related

- Uses: [credits_layout](../../include/credits_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
