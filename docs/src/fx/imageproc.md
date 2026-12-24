<!-- cakeunbake:generated, do not edit by hand -->

[Prev](decal.md) | [Up](../../Home.md) | [Next](particle.md)

# imageproc

Source: `src/fx/imageproc.c`

## Data

None.

## Functions

### ipSetScreenAsTexture

```c
void ipSetScreenAsTexture(int page);
```

Points texture state at a screen buffer page so it can be sampled.

Behavior:

- Queues one 112 byte VIF packet from memdbAlloc that selects a 16 bit texture, 640 pixels wide, at the page and kicks it through the gfxtag cursor.

Parameters:

- `page`: GS page of the buffer: 0 and 40 are the frame buffers, 80 is the depth buffer.

### ipSetCurScreenAsTexture

```c
void ipSetCurScreenAsTexture(void);
```

Uses the current screen buffer as the texture.

Behavior:

- Selects page 0 when lastfrbuf is odd, else page 40.

### ipSetLastScreenAsTexture

```c
void ipSetLastScreenAsTexture(void);
```

Uses the previous frame screen buffer as the texture.

Behavior:

- Selects page 40 when lastfrbuf is odd, else page 0.

### ipSetZBAsTexture

```c
void ipSetZBAsTexture(void);
```

Uses the depth buffer as the texture.

Behavior:

- Selects page 80.

### ipDefocus

```c
void ipDefocus(void);
```

Blurs the screen window by drawing it over itself with a one pixel offset.

Behavior:

- Draws three blended copies of the current screen inside window: shifted right, shifted down, then shifted right again.

### ipMotionBlur

```c
void ipMotionBlur(int alpha);
```

Applies a motion blur by blending the previous frame over the window.

Behavior:

- Draws the previous screen buffer over window with a grey vertex colour.

Parameters:

- `alpha`: Blend alpha of the old frame; only the low 8 bits are used.

### ipViewZB

```c
void ipViewZB(void);
```

Draws the depth buffer to the screen for debugging.

Behavior:

- Copies the depth page in 32 pixel tiles, 20 wide and 7 high (8 on EU), swapping each pair of neighbouring tiles on both axes.

### ipInvertScreen

```c
void ipInvertScreen(void);
```

Inverts the colours of the window.

Behavior:

- Queues a packet that sets the blend equation to the source minus the frame colour, then fills window with white.

### ipFishEye

```c
void ipFishEye(float p1, float p2);
```

Original bug: The vertical warp is centred on window.hh, half the height, and ignores window.y0, so the effect is misplaced in a window whose top edge is not 0.

Warps the screen window into a fish eye lens.

Behavior:

- Redraws every row squeezed by a sine profile, then every column shortened towards the sides, using the last row and column of the window as scratch. The squeeze is halved with three or more players.

Parameters:

- `p1`: Row warp phase; the squeeze scale is (1 - p1) * 650 + 1300.
- `p2`: Column warp strength, scaling the normalised distance from the horizontal centre.

### ipIsFisheyeOn

```c
int ipIsFisheyeOn(void);
```

Tells whether the fish eye effect is on for the current player.

Behavior:

- Reads the ipfisheye slot of the current player.

Returns: The flag value; nonzero means on.

### ipTick

```c
void ipTick(void);
```

Turns every screen effect off for all four players.

Behavior:

- Clears the defocus, invert, blur, fish eye and depth view flags. lv.c calls it from its tick.

### ipGfx

```c
void ipGfx(void);
```

Draws the screen effects enabled for the current player.

Behavior:

- Runs defocus, invert, motion blur, fish eye and depth view in that order for each nonzero flag. The fish eye parameters follow sine waves of gameframe.

---

## Related

- Uses: [include/game](../../include/game.md)
- Used By: none
- Related Blobs: none
