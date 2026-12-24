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

Parameters:

- `page`: Screen page index.

### ipSetCurScreenAsTexture

```c
void ipSetCurScreenAsTexture(void);
```

Uses the current screen buffer as the texture.

### ipSetLastScreenAsTexture

```c
void ipSetLastScreenAsTexture(void);
```

Uses the previous frame screen buffer as the texture.

### ipSetZBAsTexture

```c
void ipSetZBAsTexture(void);
```

Uses the depth buffer as the texture.

### ipDefocus

```c
void ipDefocus(void);
```

Applies a defocus blur by drawing the screen over itself.

### ipMotionBlur

```c
void ipMotionBlur(int alpha);
```

Applies a motion blur by blending the previous frame over the screen.

Parameters:

- `alpha`: Blend alpha of the old frame.

### ipViewZB

```c
void ipViewZB(void);
```

Draws the depth buffer to the screen for debugging.

### ipInvertScreen

```c
void ipInvertScreen(void);
```

No docblock yet.

### ipFishEye

```c
void ipFishEye(float p1, float p2);
```

No docblock yet.

### ipIsFisheyeOn

```c
int ipIsFisheyeOn(void);
```

No docblock yet.

### ipTick

```c
void ipTick(void);
```

No docblock yet.

### ipGfx

```c
void ipGfx(void);
```

No docblock yet.

---

## Related

- Uses: [include/game](../../include/game.md), [imageproc_layout](../../include/imageproc_layout.md)
- Used By: none
- Related Blobs: none
