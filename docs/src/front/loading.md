<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gui.md) | [Up](../../Home.md) | [Next](mcseq.md)

# loading

Source: `src/front/loading.c`

## Data

None.

## Functions

### loadingReset

```c
void loadingReset(void);
```

Resets the loading screen state.

### loadingPreload

```c
void loadingPreload(void);
```

Queues the loading screen textures.

### loadingTick

```c
void loadingTick(void);
```

Per frame update of the loading screen, which picks the language art and starts the attract demo.

### loadingGfx

```c
void loadingGfx(void);
```

Draws the loading screen.

---

## Related

- Uses: [include/game](../../include/game.md), [libscf](../../include/libscf.md), [loading_layout](../../include/loading_layout.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
