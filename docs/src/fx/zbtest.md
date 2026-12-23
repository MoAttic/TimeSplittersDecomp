<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weather.md) | [Up](../../Home.md) | [Next](../game/challenge.md)

# zbtest

Source: `src/fx/zbtest.c`

## Data

### struct ZBPoint

```c
struct ZBPoint
```

No docblock yet.

### struct Glow

```c
struct Glow
```

No docblock yet.

### struct FlareFx

```c
struct FlareFx
```

No docblock yet.

### struct Torch

```c
struct Torch
```

No docblock yet.

### struct ImagePacket

```c
struct ImagePacket
```

No docblock yet.

### struct FlareData

```c
struct FlareData
```

No docblock yet.

### struct GlowTexInfo

```c
struct GlowTexInfo
```

No docblock yet.

### struct GlowTexBuffer

```c
struct GlowTexBuffer
```

No docblock yet.

## Functions

### sjeStoreImage

```c
void sjeStoreImage(void *buf, int base, int stride, int format, int u, int v, int w, int h, int dest);
```

Stores an image rectangle from the frame buffer into memory.

Parameters:

- `buf`: Destination buffer.
- `base`: Frame buffer base.
- `stride`: Row stride.
- `format`: Pixel format.
- `u`: Left edge.
- `v`: Top edge.
- `w`: Width.
- `h`: Height.
- `dest`: Destination address.

### zbtestPreload

```c
void zbtestPreload(void);
```

Preloads the textures used by flares and torches.

### zbtestRestart

```c
void zbtestRestart(void);
```

Restarts the depth test system.

### zbtestReset

```c
void zbtestReset(void);
```

Resets the depth test system for a new level.

### zbtestRestartAfter

```c
void zbtestRestartAfter(void);
```

Runs the depth test restart work that must follow other restarts.

### zbtestResetAfter

```c
void zbtestResetAfter(void);
```

Runs the depth test reset work that must follow other resets.

### zbtestEnd

```c
void zbtestEnd(void);
```

Ends the depth test system.

### flareGfx

```c
void flareGfx(FlareFx *f);
```

Draws a lens flare.

Parameters:

- `f`: Flare to draw.

### torchGfx

```c
void torchGfx(Torch *t);
```

Draws a torch glow.

Parameters:

- `t`: Torch to draw.

Note: Quirk: two build variants exist and differ in their arguments.

### torchGfx

```c
void torchGfx(void);
```

Draws a torch glow.

Note: Quirk: this variant takes no torch argument and draws nothing.

### zbtestGfx

```c
void zbtestGfx(void);
```

Draws the depth tested glows for the frame.

### zbtestStartAddGlow

```c
void zbtestStartAddGlow(void);
```

Starts adding glow points for the frame.

Note: Quirk: two build variants exist and one returns a value.

### zbtestEndAddGlow

```c
void zbtestEndAddGlow(void);
```

Finishes adding glow points for the frame.

Note: Quirk: two build variants exist and share this name.

### zbtestStartAddGlow

```c
int zbtestStartAddGlow(void);
```

Starts adding glow points for the frame.

Returns: Result of the setup pass.

Note: Quirk: two build variants exist and one returns a value.

### zbtestAddPoint

```c
void zbtestAddPoint(int a, int b, int c, int x, int y, int depth, int flag);
```

Adds one glow test point.

Parameters:

- `a`: First tag.
- `b`: Second tag.
- `c`: Third tag.
- `x`: Screen x.
- `y`: Screen y.
- `depth`: Depth to test against.
- `flag`: Behaviour flag.

### zbtestDrawGlow

```c
void zbtestDrawGlow(int u0, int u1, float x, float y, int sz, unsigned int col);
```

Draws one glow sprite.

Parameters:

- `u0`: First tag.
- `u1`: Second tag.
- `x`: Screen x.
- `y`: Screen y.
- `sz`: Sprite size.
- `col`: Packed colour.

### zbtestDrawFlareFx

```c
void zbtestDrawFlareFx(int u0, int u1, float *pos, int u2);
```

Draws a flare effect at a position.

Parameters:

- `u0`: First tag.
- `u1`: Second tag.
- `pos`: World position.
- `u2`: Third tag.

### zbtestDrawTorch

```c
void zbtestDrawTorch(int u0, int u1, float *p1, float *p2);
```

Draws a torch beam between two points.

Parameters:

- `u0`: First tag.
- `u1`: Second tag.
- `p1`: Start point.
- `p2`: End point.

### zbtestAdvanceAddPtr

```c
void zbtestAdvanceAddPtr(void);
```

Moves the add pointer to the next test slot.

### zbtestAdvanceTestPtr

```c
void zbtestAdvanceTestPtr(void);
```

Moves the test pointer to the next test slot.

### zbtestAdvanceDrawPtr

```c
void zbtestAdvanceDrawPtr(void);
```

Moves the draw pointer to the next test slot.

### zbtestCopyZB

```c
void zbtestCopyZB(void);
```

Copies the depth buffer so glow points can be tested against it.

### zbtestDoTest

```c
void zbtestDoTest(void);
```

Runs the depth test over the queued glow points.

### zbtestGetVisibleBias

```c
int zbtestGetVisibleBias(int id, int second, int c);
```

Gets how visible a glow is after the depth test.

Parameters:

- `id`: Glow id.
- `second`: Nonzero to read the second sample.
- `c`: Extra argument.

Returns: The visibility bias.

---

## Related

- Uses: [ps2regs](../../include/ps2regs.md), [zbtest_layout](../../include/zbtest_layout.md)
- Used By: none
- Related Blobs: none
