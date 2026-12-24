<!-- cakeunbake:generated, do not edit by hand -->

[Prev](joy_layout.md) | [Up](../Home.md) | [Next](libdma_layout.md)

# libc_stdlib

Source: `include/libc_stdlib.h`

## Data

### struct vfscanfFILE

```c
struct vfscanfFILE
```

Leading fields of a newlib FILE, the only part of the stream that the input formatter reads directly.

Behavior:

- __svfscanf takes the stream through this view and passes it on to __srefill, ungetc and fread. The stream is owned by the C library and the fields MUST stay at the FILE offsets.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
