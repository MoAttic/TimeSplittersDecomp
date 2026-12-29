<!-- cakeunbake:generated, do not edit by hand -->

[Prev](timers_layout.md) | [Up](../Home.md) | [Next](unlock_layout.md)

# ungetc_layout

Source: `include/ungetc_layout.h`

## Data

### struct UngetcReent

```c
struct UngetcReent
```

Newlib reentrancy structure seen for the stdio initialised flag.

Behavior:

- ungetc reaches it through a stream's data pointer or _impure_ptr and calls __sinit on it when needed. Owned by the C library.

### struct ungetcFILE

```c
struct ungetcFILE
```

Newlib stdio stream record as used to push characters back onto an input stream.

Behavior:

- Stream records belong to the stdio library. ungetc either steps the read pointer back or switches to a separate pushback buffer, first ubuf and then a heap block grown by __submore.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
