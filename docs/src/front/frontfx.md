<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front_mpg.md) | [Up](../../Home.md) | [Next](frontred.md)

# frontfx

Source: `src/front/frontfx.c`

## Data

### struct WavePoint

```c
struct WavePoint
```

One grid point of the rippling background.

Behavior:

- `frontfxWaveyTexture` computes a grid of points each call and emits its cells with the displacement added to the rest position.

## Functions

### frontfxPreload

```c
void frontfxPreload(void);
```

Makes the logo, lens flare and background art part of the front end preload.

Behavior:

- Queues 3 logo layers, the 2 logo halves, 5 flare textures and 2 glow textures with the preload system.

### frontfxReset

```c
void frontfxReset(void);
```

Pointer hazard: Texture lookups are not checked, so the preload pass MUST have finished.

Returns the front end backdrop and logo animation to the very start.

Behavior:

- Stores the texture slot of every queued effect texture, zeroes the clocks, flare strengths and background scroll, sets `frontstate` to -1 and calls `frontfxGoodiesReset`.

### frontfxFinished

```c
int frontfxFinished(int layer);
```

Lets a menu wait for an animation before reacting.

Behavior:

- Reads `fronttime` for the logo intro. It has no side effects.

Parameters:

- `layer`: Effect to ask about. 1 is the logo intro, any other value counts as finished.

Returns: 1 when finished, 0 while the logo intro is younger than 2.3 seconds.

### frontfxTick

```c
void frontfxTick(int state);
```

Animates the backdrop and logo to suit the menu page being shown.

Behavior:

- Scrolls the background, loops the logo clock every 3 seconds and, in state 4, advances the sweep over the goodies logo. State 1 centers the logo and plays its flare intro. Other states park a small logo at the top right with its flares off.

Parameters:

- `state`: 1 for the title screen, 4 for the goodies screen, any other value for ordinary pages.

Note: Returning to state 1 from another state skips the intro. Entering state 4 restarts its sweep.

### frontfxGfx

```c
void frontfxGfx(int state);
```

Paints the animated backdrop and logo behind a menu page.

Behavior:

- Clips to the window, then draws the wavy background, the logo and, additively, the lens flares. State 4 adds the goodies sweep. The blend and dither modes are restored.

Parameters:

- `state`: 2 draws no background or logo, 5 draws only the background, 4 adds the goodies effect, and others draw background and logo.

### frontfxLogoGfx

```c
void frontfxLogoGfx(int state);
```

Composes the logo from its moving color layers and its two halves.

Behavior:

- Draws each of the 20 keyframed layers active at the logo clock, interpolating position, color and alpha, then the base layer and the halves. Away from state 1 the keyframed layers are dimmed. In state 1 two tinted copies pulse with `gameframe`.

Parameters:

- `state`: Effect state, as for `frontfxTick`.

Note: The blend mode is left changed.

### frontfxRenderLayer

```c
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r);
```

Places one piece of the logo, scaled about the logo position, with a tint.

Behavior:

- Queues one layer texture 640 by 112 pixels at scale 1, or for -1 the left and right halves, 512 pixels wide together.

Parameters:

- `layer`: Layer texture 0 to 2, or -1 for the two logo halves.
- `sx`: Horizontal scale.
- `sy`: Vertical scale.
- `a`: Red, 0.0 to 1.0.
- `b`: Green, 0.0 to 1.0.
- `g`: Blue, 0.0 to 1.0.
- `r`: Alpha, 0.0 to 1.0.

Note: The parameter names do not match their channels.

### frontfxPageIn

```c
void frontfxPageIn(void);
```

Serves as the page open hook of the backdrop, which only US 1.1 makes use of.

Behavior:

- On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.

### frontfxPageOut

```c
void frontfxPageOut(void);
```

Serves as the page close hook of the backdrop, which only US 1.1 makes use of.

Behavior:

- On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.

### frontfxBgTick

```c
void frontfxBgTick(void);
```

Moves the background on by one frame.

Behavior:

- Scrolls both wavy layers downward with wrapping, advances `frontbgtime` by one frame time, sets the first layer's horizontal offset to 0.2 and updates the third offsets, which fall to -1 except on US 1.1, where they keep rising. On US 1.1, button bit 0x8 of pad 0 also calls `frontfxPageIn`.

### drawWaveStrip

```c
static inline void drawWaveStrip(int *v, int count);
```

Sends a textured strip of the warped background to the graphics hardware.

Behavior:

- Builds a triangle strip packet and appends it to the display list, adding the screen origin to each position. It is dlDrawTriangleStrip for textured vertices that are already in sixteenths of a pixel.

Parameters:

- `v`: Vertices of five words each: color, x and y in sixteenths of a pixel, then u and v.
- `count`: Number of vertices, at most 85.

Note: Outside US 1.1 the texture coordinates are shifted by half a texel.

### frontfxWaveyTexture

```c
void frontfxWaveyTexture(int tex, unsigned int colour, int repeatX, int repeatY, float xx, float xy, float yx, float yy, float tx, float ty, float ux, float uy, float ampX, float ampY, float scrollX, float scrollY);
```

Covers the screen with a tiled texture that ripples like water.

Behavior:

- Displaces a 16 by 8 grid with sums of two sine waves driven by `frontbgtime`, then draws its 15 by 7 cells. It selects the texture and restores the dither mode afterwards.

Parameters:

- `tex`: Texture slot.
- `colour`: RGBA color of every vertex.
- `repeatX`: Grid cells that one texture copy spans across. It MUST NOT be 0.
- `repeatY`: Grid cells that one texture copy spans down. It MUST NOT be 0.
- `xx`: Radians per pixel of x in the horizontal displacement.
- `xy`: Radians per pixel of x in the vertical displacement.
- `yx`: Radians per pixel of y in the horizontal displacement.
- `yy`: Radians per pixel of y in the vertical displacement.
- `tx`: Time speed of the x wave in the horizontal displacement.
- `ty`: Time speed of the x wave in the vertical displacement.
- `ux`: Time speed of the y wave in the horizontal displacement.
- `uy`: Time speed of the y wave in the vertical displacement.
- `ampX`: Horizontal amplitude of each wave in pixels.
- `ampY`: Vertical amplitude of each wave in pixels.
- `scrollX`: Texture offset across, in texture widths.
- `scrollY`: Texture offset down, in texture heights.

### frontfxBgGfx

```c
void frontfxBgGfx(void);
```

Draws the two layer rippling backdrop of the front end.

Behavior:

- Draws both glow textures with different tiling and wave settings at their scroll offsets, then sets the blend mode to 2 on US 1.1 and 1 elsewhere.

### frontfxGoodiesReset

```c
void frontfxGoodiesReset(void);
```

Restarts the sweep across the logo on the goodies screen.

Behavior:

- Zeroes the 512 column alphas and the sweep clock and moves the sweep to column -64.

### frontfxGoodiesTick

```c
void frontfxGoodiesTick(void);
```

Moves the goodies sweep along the logo.

Behavior:

- Advances the sweep by 3 columns, wrapping from 596 to -64, and fills `frontfxalpha` with a squared falloff that peaks at 80 and reaches 35 columns to each side.

### frontfxGoodiesGfx

```c
void frontfxGoodiesGfx(void);
```

Draws the sweeping band over the logo on the goodies screen.

Behavior:

- Draws both logo halves as 512 one pixel columns, each in black with its alpha taken from `frontfxalpha`.

Note: The red channel is reloaded from the blue one after every column; both stay 0.

---

## Related

- Uses: [frontfx_layout](../../include/frontfx_layout.md), [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
