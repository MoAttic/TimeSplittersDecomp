<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weather.md) | [Up](../../Home.md) | [Next](../game/challenge.md)

# zbtest

Source: `src/fx/zbtest.c`

## Data

None.

## Functions

### sjeStoreImage

```c
void sjeStoreImage(void *buf, int base, int stride, int format, int u, int v, int w, int h, int dest);
```

Stores an image rectangle from the frame buffer into memory.

Behavior:

- Transfers the rectangle from video memory through the VIF FIFO, giving up and resetting the GS and VIF after about a million polls.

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

Behavior:

- Preloads the seven flare textures and, on US 1.1, the torch texture and prop.

### zbtestRestart

```c
void zbtestRestart(void);
```

Restarts the depth test system.

Behavior:

- Resets the ring indices and empties the glow, flare and torch queues.

### zbtestReset

```c
void zbtestReset(void);
```

Resets the depth test system for a new level.

Behavior:

- Allocates the depth copy and test point buffers, loads the glow texture and restarts.

### zbtestRestartAfter

```c
void zbtestRestartAfter(void);
```

Runs the depth test restart work that must follow other restarts.

Behavior:

- Does nothing.

### zbtestResetAfter

```c
void zbtestResetAfter(void);
```

Runs the depth test reset work that must follow other resets.

Behavior:

- Looks up the flare texture numbers and calls zbtestRestartAfter.

### zbtestEnd

```c
void zbtestEnd(void);
```

Ends the depth test system.

Behavior:

- Drops the buffer pointers unless the level is restarting.

### flareGfx

```c
void flareGfx(FlareFx *f);
```

Draws a lens flare.

Behavior:

- Projects the flare and, when on screen, draws its sprites along the line through the screen centre.

Parameters:

- `f`: Flare to draw.

### torchGfx

```c
void torchGfx(Torch *t);
```

Draws a torch glow.

Behavior:

- US 1.1 moves the shared torch prop to the torch and draws it; other builds do nothing.

Parameters:

- `t`: Torch to draw.

Note: Quirk: two build variants exist and differ in their arguments.

### zbtestGfx

```c
void zbtestGfx(void);
```

Draws the depth tested glows for the frame.

Behavior:

- Draws the queued glows, flares and torches that belong to the current player.

### zbtestStartAddGlow

```c
void zbtestStartAddGlow(void);
```

Starts adding glow points for the frame.

Behavior:

- Marks the test points of the next glow slot empty when the queue has room.

Note: Quirk: two build variants exist and one returns a value.

### zbtestEndAddGlow

```c
void zbtestEndAddGlow(void);
```

Finishes adding glow points for the frame.

Behavior:

- Counts the glow being added when the queue has room.

Note: Quirk: two build variants exist and share this name.

### zbtestStartAddGlow

```c
int zbtestStartAddGlow(void);
```

Starts adding glow points for the frame.

Behavior:

- Marks the test points of the next glow slot empty when the queue has room.

Returns: Result of the setup pass.

Note: Quirk: two build variants exist and one returns a value.

### zbtestAddPoint

```c
void zbtestAddPoint(int a, int b, int c, int x, int y, int depth, int flag);
```

Adds one glow test point.

Behavior:

- Appends a test point to the current glow, at most nine per glow.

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

Behavior:

- Queues a glow sprite; drops it when 60 are queued.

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

Behavior:

- Queues a flare; drops it when 12 are queued.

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

Behavior:

- Queues a torch; only US 1.1 has room for any.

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

Behavior:

- Steps addptr through the three test slots.

### zbtestAdvanceTestPtr

```c
void zbtestAdvanceTestPtr(void);
```

Moves the test pointer to the next test slot.

Behavior:

- Steps testptr through the three test slots.

### zbtestAdvanceDrawPtr

```c
void zbtestAdvanceDrawPtr(void);
```

Moves the draw pointer to the next test slot.

Behavior:

- Empties the queues of the draw slot and steps drawptr.

### zbtestCopyZB

```c
void zbtestCopyZB(void);
```

Copies the depth buffer so glow points can be tested against it.

Behavior:

- Stores the depth buffer into the current half of the copy buffer and swaps halves.

### zbtestDoTest

```c
void zbtestDoTest(void);
```

Runs the depth test over the queued glow points.

Behavior:

- Reads the copied depth under each queued point of the test slot.

### zbtestAddVisible

```c
static inline int zbtestAddVisible(ZBPoint *p, int *visible);
```

Adds the weight of one sample when its depth test passed.

Behavior:

- A sample passes when its depth rose by less than the squared depth divided by 65536.

Parameters:

- `p`: Sample to test.
- `visible`: Sum that receives the weight.

Returns: Always 1, so that a walk over the samples can use it as its condition.

### zbtestGetVisibleBias

```c
int zbtestGetVisibleBias(int id, int second, int c);
```

Gets how visible a glow is after the depth test.

Behavior:

- Sums the weights of the matching points whose depth test passed.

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
