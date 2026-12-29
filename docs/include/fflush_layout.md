<!-- cakeunbake:generated, do not edit by hand -->

[Prev](enemy_layout.md) | [Up](../Home.md) | [Next](findfp_layout.md)

# fflush_layout

Source: `include/fflush_layout.h`

## Data

### struct FILE

```c
struct FILE
```

Newlib stdio stream as fflush sees it: buffer position, mode flags, buffer extent and the write callback that drains it.

Behavior:

- fflush recovers the pending byte count as p minus base, rewinds p, resets the free space and calls write until the buffer is drained. This repo only reads and updates existing streams through this type; it never creates one. The buffer and cookie are not owned by fflush.

Note: The layout MUST match the other views of the same stream, notably PrintfFILE, whose data member aliases the one here.

### struct FflushReent

```c
struct FflushReent
```

The part of newlib's reentrancy structure that fflush needs: whether stdio has been initialised for it.

Behavior:

- The single instance is reached through fflush_impure_ptr (the symbol _impure_ptr). fflush passes it to _fwalk to flush every stream and to __sinit on first use. It is never allocated or freed through this type.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
