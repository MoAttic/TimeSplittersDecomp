<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image_layout.md) | [Up](../Home.md) | [Next](ingame.md)

# impure_layout

Source: `include/impure_layout.h`

## Data

### struct ImpureGlue

```c
struct ImpureGlue
```

Head link of the stdio stream block chain as embedded in the static C library state.

Behavior:

- Exists only as the sglue member of impure_data, zero initialised there. The stream code accesses the same bytes through its own glue types and fills them in __sinit.

### struct reent

```c
struct reent
```

Layout used to define impure_data, the single static newlib reentrancy state of the program.

Behavior:

- impure.c initialises it statically and points _impure_ptr at it; it lives for the whole run. Other library units access it through their own partial views of the newlib structure.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
