<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front_mpg_layout.md) | [Up](../Home.md) | [Next](frontred.md)

# frontfx_layout

Source: `include/frontfx_layout.h`

## Data

### struct FrontTexBuf

```c
struct FrontTexBuf
```

View of the texture buffer that exposes its table of texture records.

Behavior:

- The type of the thistexbuf global as the front end effects see it. The buffer is owned by the texture system.

### struct FrontFlares

```c
struct FrontFlares
```

Table of the lens flare sprites drawn around the front end logo.

Behavior:

- The type of the static frontFlares table in front/frontfx.c, with five entries in use. frontfxGfx draws each with an intensity from flareintensity.

### struct LogoLayer

```c
struct LogoLayer
```

One keyframed animation segment of a front end logo layer, interpolating its size and colour over a time window.

Behavior:

- The static logolayers table holds 20 segments. frontfxLogoGfx draws every segment whose window contains frontfxtime, which loops over 3 seconds; a window that ends past 3.0 also wraps to the start.

Invariants:

- end is greater than start.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [em_layout](em_layout.md), [preload_layout](preload_layout.md)
- Used By: [frontfx](../src/front/frontfx.md)
- Related Blobs: none
