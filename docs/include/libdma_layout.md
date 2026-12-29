<!-- cakeunbake:generated, do not edit by hand -->

[Prev](libc_stdlib.md) | [Up](../Home.md) | [Next](libpad.md)

# libdma_layout

Source: `include/libdma_layout.h`

## Data

### struct channel

```c
struct channel
```

Original bug: sceDmaRestart clears the start bit 0x100 exactly as sceDmaPause does, so it does not restart a paused channel.

Register block of one Emotion Engine DMA channel, with each register on a 16-byte boundary. The hardware maps CHCR, MADR, QWC and TADR at offsets 0x00, 0x10, 0x20 and 0x30; the alignment of the members places them there.

Behavior:

- sceDmaGetChan returns one of ten hardware register addresses; the caller does not own or free it. Transfer functions wait for bit 0x100 of control before writing the other registers.

### struct environment

```c
struct environment
```

Global DMA controller settings applied with sceDmaPutEnv.

Behavior:

- The caller fills one and passes it in; the library keeps a copy returned by sceDmaGetEnv. sceDmaReset applies an all-zero one.

### struct channel_control

```c
struct channel_control
```

The control word of a DMA channel, D_CHCR.

Behavior:

- start is set to begin a transfer and reads 0 when the channel is idle.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
