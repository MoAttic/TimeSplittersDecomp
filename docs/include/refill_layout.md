<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ps2regs.md) | [Up](../Home.md) | [Next](roomlight_layout.md)

# refill_layout

Source: `include/refill_layout.h`

## Data

### struct RefillReent

```c
struct RefillReent
```

View of the newlib reentrancy structure exposing whether standard I/O has been initialised.

Behavior:

- A stream's data member points to it, defaulting to _impure_ptr; __srefill calls __sinit when needed. Streams do not own it.

### struct refillFILE

```c
struct refillFILE
```

The newlib stdio stream structure as __srefill uses it to refill the read buffer.

Behavior:

- Streams are created and freed by the rest of the stdio library. __srefill updates the buffer state in place, allocating the buffer with __smakebuf on first use and freeing a heap ungetc buffer.

Invariants:

- While an ungetc buffer is active, up and ur keep the position and count of the normal buffer.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
