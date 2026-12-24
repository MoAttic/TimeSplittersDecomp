<!-- cakeunbake:generated, do not edit by hand -->

[Prev](libscf.md) | [Up](../Home.md) | [Next](lv_layout.md)

# loading_layout

Source: `include/loading_layout.h`

## Data

### struct LoadingDemoStart

```c
struct LoadingDemoStart
```

A zeroed game setup block used by the loading screen to start the attract demo, with only the level filled in.

Behavior:

- Built on the stack by loadingTick and passed to gameDeferedReset. It is 112 bytes, the game setup block size.

### struct LoadingPlayer

```c
struct LoadingPlayer
```

View of the current player record that gives the viewport rectangle for the loading screen.

Behavior:

- The type of the currentplayer global in loading.h; only read, by loadingGfx.

### struct LoadRect

```c
struct LoadRect
```

View of the screen window used to centre and anchor the loading screen text.

Behavior:

- The type of the window global in loading.h; windowSet and windowGfx maintain it and the loading screen reads it.

### struct TexName

```c
struct TexName
```

Pointer hazard: The lookup result is not tested for null, so the images MUST have been queued by loadingPreload.

View of a preload entry that yields the texture number of a loading screen image.

Behavior:

- preloadGetTexName returns an entry owned by the preload system; loadingGfx reads it each frame.

### struct MenuFont

```c
struct MenuFont
```

View of the current font that exposes its line height.

Behavior:

- The type of curfont in loading.h, declared for the EU build only and read by the language menu.

## Functions

None.

---

## Related

- Uses: none
- Used By: [loading](../src/front/loading.md)
- Related Blobs: none
