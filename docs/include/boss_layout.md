<!-- cakeunbake:generated, do not edit by hand -->

[Prev](blastring_layout.md) | [Up](../Home.md) | [Next](bullet_layout.md)

# boss_layout

Source: `include/boss_layout.h`

## Data

### struct DmaChan

```c
struct DmaChan
```

View of an EE DMA channel register block that exposes the register at offset 0x80.

Behavior:

- dmaSpr and dmaVif1 are hardware channel pointers obtained from sceDmaGetChan; nothing is allocated. bossDmaFromSpr writes the scratchpad source address before starting a transfer.

Note: Despite the name, offset 0x80 is where the channel block keeps the scratchpad address register, not the memory address register at 0x10.

### struct BossProp

```c
struct BossProp
```

View of a player's prop with just its flag word, for per-viewport visibility.

Behavior:

- bossMainLoop reaches it through BossPlayer.prop and sets or clears the bit of that player before ticking the player.

### struct BossPlayer

```c
struct BossPlayer
```

View of a player record with the viewport, body prop and matrix the frame loop needs.

Behavior:

- players is an array with 1820 bytes per player, allocated by the player module; currentplayer points at the one being ticked or drawn. bossMainLoop walks it once to tick and once to draw.

### struct BossTag

```c
struct BossTag
```

A source chain DMA tag as the frame loop writes it into the display list.

Behavior:

- gfxtag is set to the start of the current list buffer each frame and advanced tag by tag; an end tag (id 112) closes the list that the GS thread sends on VIF1.

### struct BossDbInfo

```c
struct BossDbInfo
```

Hand-over state of one of the two display list buffers between the CPU and GS threads.

Behavior:

- dbinfo holds one per buffer. The CPU loop marks a buffer busy while it builds the list, the vertical blank handler picks an idle buffer that is old enough, and the GS thread counts how often it drew it.

### struct BossParms

```c
struct BossParms
```

Settings of the next game as built from the command line at boot.

Behavior:

- bossgameparms is a static block that main fills and passes to gameDeferedReset, which copies it. It is the same block as GameGameParms, with some words under other names.

## Functions

None.

---

## Related

- Uses: none
- Used By: [boss](../src/boss/boss.md)
- Related Blobs: none
