<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../front/zoombox.md) | [Up](../../Home.md) | [Next](credits.md)

# blastring

Source: `src/fx/blastring.c`

## Data

### struct BlastRing

```c
struct BlastRing
```

No docblock yet.

### struct RingTag

```c
struct RingTag
```

No docblock yet.

## Functions

### blastringReset

```c
void blastringReset(void);
```

Resets the blast ring effect. Nothing needs clearing, so the body is empty.

### blastringNew

```c
void blastringNew(void);
```

Starts a new set of blast rings. Fills the ring slots from the shared ring table.

Note: Quirk: the angle and two constants are pinned to float registers and a barrier keeps the compiler from moving them.

### blastringGfx

```c
void blastringGfx(void);
```

Draws every active blast ring around the first player. Builds each ring from inner and outer rim points and queues the quads.

### blastringEnd

```c
void blastringEnd(void);
```

Ends the blast ring effect. Nothing needs freeing, so the body is empty.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
