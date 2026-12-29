<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontred.md) | [Up](../Home.md) | [Next](fwalk_layout.md)

# fvwrite_layout

Source: `include/fvwrite_layout.h`

## Data

### struct FvwriteFILE

```c
struct FvwriteFILE
```

View of the newlib stdio stream object as the buffered vector write routine uses it.

Behavior:

- __sfvwrite receives a caller-owned stream, usually the FILE behind vfprintf, and updates its buffer position and error flag. The layout MUST match the library stream object.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
