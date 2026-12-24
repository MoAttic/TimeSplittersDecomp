<!-- cakeunbake:generated, do not edit by hand -->

[Prev](bg_layout.md) | [Up](../Home.md) | [Next](boss_layout.md)

# blastring_layout

Source: `include/blastring_layout.h`

## Data

### struct BlastRing

```c
struct BlastRing
```

Original bug: blastringNew always initialises br[0] but still increments numrings, so further calls expose unfilled slots and more than 5 calls in one ring lifetime index past br. No caller of blastringNew was found.

One expanding blast ring: its radii, age, rotation and the axis it is turned about.

Behavior:

- Entries of the static br array. blastringNew initialises one and blastringGfx ages, rotates and draws the first numrings entries; the effect ends once an age passes 1 second.

### struct RingTag

```c
struct RingTag
```

DMA tag written to the display list to chain in the packet of one blast ring.

Behavior:

- blastringGfx fills the tag at gfxtag and advances it; the packet it points to comes from memdbAlloc for the current frame.

### struct BlastRingPlayer

```c
struct BlastRingPlayer
```

View of a player record giving the position the blast ring is centred on.

Behavior:

- The players pointer is read through this type by blastringGfx only.

## Functions

None.

---

## Related

- Uses: none
- Used By: [blastring](../src/fx/blastring.md)
- Related Blobs: none
