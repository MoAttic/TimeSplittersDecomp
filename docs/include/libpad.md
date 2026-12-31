<!-- cakeunbake:generated, do not edit by hand -->

[Prev](libdma_layout.md) | [Up](../Home.md) | [Next](libscf.md)

# libpad

Source: `include/libpad.h`

## Data

### struct pad_data

```c
struct pad_data
```

Pointer hazard: frames is written by the IOP by DMA; it MUST be 64 byte aligned, hold two frames and stay valid while the port is open.

EE side bookkeeping for one controller port and slot of the pad library.

Behavior:

- The entries live in the static table PadData, indexed by port then slot. scePadInit2 clears the header words, scePadPortOpen records the DMA areas, and _send_to_iop sends the command block to the IOP. The frame buffers are supplied by the caller of scePadPortOpen and remain owned by it.

## Functions

None.

---

## Related

- Uses: [sifrpc](sifrpc.md)
- Used By: none
- Related Blobs: none
