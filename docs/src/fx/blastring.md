<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../front/zoombox.md) | [Up](../../Home.md) | [Next](credits.md)

# blastring

Source: `src/fx/blastring.c`

## Data

None.

## Functions

### blastringReset

```c
void blastringReset(void);
```

Resets the blast ring effect.

Behavior:

- Does nothing.

### blastringNew

```c
void blastringNew(void);
```

Original bug: Always fills br[0]; further calls count slots that were never filled.

Starts a blast ring.

Behavior:

- Initialises br[0] with radii 1 and 2 about the X axis at 90 degrees and increments numrings.

Note: Two register pins and two barriers hold the original instruction order.

### blastringGfx

```c
void blastringGfx(void);
```

Original bug: Twenty segments of 22.5 degrees cover 450 degrees, so a quarter of each ring is drawn twice.

Ages and draws the active blast rings around the first player.

Behavior:

- Spins and widens each ring and queues its 20 quads. All rings end once one is older than 1 second.

### blastringEnd

```c
void blastringEnd(void);
```

Ends the blast ring effect.

Behavior:

- Does nothing.

---

## Related

- Uses: [blastring_layout](../../include/blastring_layout.md)
- Used By: none
- Related Blobs: none
