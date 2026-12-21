<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Weather) | [Up](Home) | [Next](Challenge)

# Zbtest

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

### struct TorchProp

```c
struct TorchProp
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

No docblock yet.

### zbtestPreload

```c
void zbtestPreload(void);
```

No docblock yet.

### zbtestRestart

```c
void zbtestRestart(void);
```

No docblock yet.

### zbtestReset

```c
void zbtestReset(void);
```

No docblock yet.

### zbtestRestartAfter

```c
void zbtestRestartAfter(void);
```

No docblock yet.

### zbtestResetAfter

```c
void zbtestResetAfter(void);
```

No docblock yet.

### zbtestEnd

```c
void zbtestEnd(void);
```

No docblock yet.

### flareGfx

```c
void flareGfx(FlareFx *f);
```

No docblock yet.

### torchGfx

```c
void torchGfx(Torch *t);
```

No docblock yet.

### torchGfx

```c
void torchGfx(void);
```

No docblock yet.

### zbtestGfx

```c
void zbtestGfx(void);
```

No docblock yet.

### zbtestStartAddGlow

```c
void zbtestStartAddGlow(void);
```

No docblock yet.

### zbtestEndAddGlow

```c
void zbtestEndAddGlow(void);
```

No docblock yet.

### zbtestStartAddGlow

```c
int zbtestStartAddGlow(void);
```

No docblock yet.

### zbtestAddPoint

```c
void zbtestAddPoint(int a, int b, int c, int x, int y, int depth, int flag);
```

No docblock yet.

### zbtestDrawGlow

```c
void zbtestDrawGlow(int u0, int u1, float x, float y, int sz, unsigned int col);
```

No docblock yet.

### zbtestDrawFlareFx

```c
void zbtestDrawFlareFx(int u0, int u1, float *pos, int u2);
```

No docblock yet.

### zbtestDrawTorch

```c
void zbtestDrawTorch(int u0, int u1, float *p1, float *p2);
```

No docblock yet.

### zbtestAdvanceAddPtr

```c
void zbtestAdvanceAddPtr(void);
```

No docblock yet.

### zbtestAdvanceTestPtr

```c
void zbtestAdvanceTestPtr(void);
```

No docblock yet.

### zbtestAdvanceDrawPtr

```c
void zbtestAdvanceDrawPtr(void);
```

No docblock yet.

### zbtestCopyZB

```c
void zbtestCopyZB(void);
```

No docblock yet.

### zbtestDoTest

```c
void zbtestDoTest(void);
```

No docblock yet.

### zbtestGetVisibleBias

```c
int zbtestGetVisibleBias(int id, int second, int c);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
