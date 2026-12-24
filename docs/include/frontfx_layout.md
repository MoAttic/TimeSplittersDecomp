<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front_mpg_layout.md) | [Up](../Home.md) | [Next](frontred.md)

# frontfx_layout

Source: `include/frontfx_layout.h`

## Data

### struct FrontTexInfo

```c
struct FrontTexInfo
```

Entry of the loaded texture table, giving a texture's width and height.

Behavior:

- Indexed by texture number from FrontTexBuf.texinfos. The front end effects read the size to build texture coordinates.

### struct FrontTexture

```c
struct FrontTexture
```

Pointer hazard: frontfxReset does not test the result for null, so each texture MUST have been queued by frontfxPreload.

View of a preload entry that yields the texture number of a queued texture.

Behavior:

- preloadGetTexName returns a pointer into the preload table; frontfxReset copies the number into the effect globals. The entry is owned by the preload system.

### struct FrontTexBuf

```c
struct FrontTexBuf
```

View of the texture buffer that exposes its table of texture sizes.

Behavior:

- The type of the thistexbuf global as the front end effects see it. The buffer is owned by the texture system.

### struct FrontFlares

```c
struct FrontFlares
```

Table of the lens flare sprites drawn around the front end logo.

Behavior:

- The static flares global, initialised data with five entries in use. frontfxGfx draws each with an intensity from flareintensity.

### struct LogoLayer

```c
struct LogoLayer
```

One keyframed animation segment of a front end logo layer, interpolating its size and colour over a time window.

Behavior:

- The static logolayers table holds 20 segments. frontfxLogoGfx draws every segment whose window contains frontfxtime, which loops over 3 seconds; a window that ends past 3.0 also wraps to the start.

Invariants:

- end is greater than start.

### struct WaveTag

```c
struct WaveTag
```

DMA source chain tag that links one quad of the wavy background into the display list.

Behavior:

- The gfxtag global points at the next free tag. drawWaveQuad fills the tag to reference a freshly allocated 224 byte packet and advances gfxtag by one tag.

## Functions

None.

---

## Related

- Uses: none
- Used By: [frontfx](../src/front/frontfx.md)
- Related Blobs: none
