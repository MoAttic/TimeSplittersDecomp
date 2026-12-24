<!-- cakeunbake:generated, do not edit by hand -->

[Prev](roomlight_layout.md) | [Up](../Home.md) | [Next](signon.md)

# sdr_main

Source: `include/sdr_main.h`

## Data

### struct sd_transfer

```c
struct sd_transfer
```

Pointer hazard: source is only borrowed; with wait other than 1 it MUST stay valid until the DMA finishes.

SIF DMA descriptor for copying sound data from the EE to IOP memory.

Behavior:

- The single static transData is filled by sceSdTransToIOP and handed to sceSifSetDma for each transfer.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
