<!-- cakeunbake:generated, do not edit by hand -->

[Prev](unlock_layout.md) | [Up](../Home.md) | [Next](vsprintf_layout.md)

# vfprintf_layout

Source: `include/vfprintf_layout.h`

## Data

### struct VfprintfFILE

```c
struct VfprintfFILE
```

Pointer hazard: The temporary stream sets only the members __sbprintf needs; its read pointer and the words past write are left uninitialised.

The leading members of a C library stream as the formatted output code uses them.

Behavior:

- A view of a stream owned by stdio. __sbprintf also builds a temporary one on the stack with a 1024 byte buffer to format into an unbuffered stream.

### struct VfprintfReent

```c
struct VfprintfReent
```

View of the reentrancy structure that shows whether stdio has been initialised.

Behavior:

- Reached through a stream's data pointer by vfprintf, which calls __sinit when the flag is clear.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
