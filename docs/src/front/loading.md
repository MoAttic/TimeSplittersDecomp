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

Puts the boot loading screen back at its first frame.

Behavior:

- Clears the frame counter. On NTSC it marks language selection as done. On PAL it restarts language detection and moves the language cursor to the first entry.

### loadingPreload

```c
void loadingPreload(void);
```

Makes the three strips of the loading picture part of the level preload.

Behavior:

- Builds the file names `loading1b.qpm` to `loading3b.qpm` and queues each with the preload system.

### loadingTick

```c
void loadingTick(void);
```

Settles the display language and then hands the boot screen over to the front end.

Behavior:

- On the first frame it maps the console language to `cur_language` for English, French, Italian, German and Spanish. Any other console language opens a manual menu, where up and down move `curitem` and a face button or Start picks the entry. After the language is set, the tenth frame calls `gameDeferedReset` for level 102.

### loadingGfx

```c
void loadingGfx(void);
```

Pointer hazard: Text 854 is used as a `sprintf` format into a 2000 byte stack buffer with no length check.

Draws what the player sees while the game boots.

Behavior:

- Sets the window to the current player view. On PAL, while the language is being chosen, it draws only the five language names with the selected one outlined over a flashing highlight, and calls `guiFlashAlpha`. Otherwise it draws the three loading picture strips and the localized text 854 centered at the bottom.

Invariants:

- The textures queued by `loadingPreload` MUST be loaded before the picture is drawn.

---

## Related

- Uses: [include/game](../../include/game.md), [libscf](../../include/libscf.md), [loading_layout](../../include/loading_layout.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
