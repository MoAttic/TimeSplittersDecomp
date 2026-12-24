<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontfx_layout.md) | [Up](../Home.md) | [Next](fvwrite_layout.md)

# frontred

Source: `include/frontred.h`

## Data

### struct LevelEntry

```c
struct LevelEntry
```

One row of the temporary level selection menu: the label and the level it selects.

Behavior:

- The static levels array of six entries ends with a null name. frontredReset counts it, frontredGfx draws the labels and frontredTick reads the selected level.

Note: Only the US 1.1 data has real level names; the other versions use a placeholder label.

### struct frontredWindow2

```c
struct frontredWindow2
```

View of the screen window rectangle used to place the temporary level menu.

Behavior:

- The type given to the window global in frontred.h. The window is maintained elsewhere; the menu only reads its top left corner.

## Functions

None.

---

## Related

- Uses: [include/text](text.md)
- Used By: [src/front/frontred](../src/front/frontred.md)
- Related Blobs: none
