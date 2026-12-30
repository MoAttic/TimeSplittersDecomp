<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mprec.md) | [Up](../Home.md) | [Next](newlib_layout.md)

# mprec_layout

Source: `include/mprec_layout.h`

## Data

### struct MprecBigint

```c
struct MprecBigint
```

Pointer hazard: _multadd replaces the block when it outgrows maxwds and does not check the new allocation for null; its argument MUST NOT be used after the call.

The variable length big number block that mprec.c allocates, computes with and recycles.

Behavior:

- _Balloc takes a block from the free list of size class k or calloc's one, with sign and wds cleared; _Bfree pushes it back. Blocks are never returned to the heap by these routines. dtoa.c also rebuilds k and maxwds on its result string buffer to free it.

### struct MprecReent

```c
struct MprecReent
```

Pointer hazard: The free list array has 16 entries and _Balloc and _Bfree do not check k against it.

View of the C library reentrancy structure exposing the two caches of the big number routines.

Behavior:

- Overlays struct _reent; the pointer is passed in by the conversion functions. mprec.c creates both caches on first use and they persist with the reentrancy structure.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
