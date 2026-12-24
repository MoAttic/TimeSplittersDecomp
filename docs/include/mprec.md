<!-- cakeunbake:generated, do not edit by hand -->

[Prev](move_layout.md) | [Up](../Home.md) | [Next](mprec_layout.md)

# mprec

Source: `include/mprec.h`

## Data

### struct bigint

```c
struct bigint
```

Pointer hazard: _Balloc may return null, and growing a number can replace its block, so callers MUST use the pointer returned by the mprec routine.

An unsigned multiple precision integer with a separate sign, used for exact decimal and binary floating point conversion.

Behavior:

- Declared for dtoa.c and strtod.c; same layout as MprecBigint, which mprec.c implements. _Balloc creates it with room for 1 << k words and _Bfree returns it to the per thread free list; the holder of the pointer owns it until then.

## Functions

None.

---

## Related

- Uses: [newlib_reent](newlib_reent.md)
- Used By: none
- Related Blobs: none
