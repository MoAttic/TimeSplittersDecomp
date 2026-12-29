<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dp_bit_layout.md) | [Up](../Home.md) | [Next](em_layout.md)

# dtoa_layout

Source: `include/dtoa_layout.h`

## Data

### struct DtoaBigint

```c
struct DtoaBigint
```

Pointer hazard: The returned digit string overwrites this header. _dtoa_r restores k and maxwds from DtoaReent.result_k before freeing the block on its next call.

Arbitrary-precision integer of the floating-point to string conversion, with a variable-length word array.

Behavior:

- Allocated by _Balloc from the reentrancy structure's free lists and returned with _Bfree. _dtoa_r also uses one such block as the buffer of the string it returns.

### struct DtoaReent

```c
struct DtoaReent
```

Pointer hazard: For infinity, NaN and zero, _dtoa_r returns a constant string instead of the buffer; callers MUST NOT write to or free the result.

View of the newlib reentrancy structure giving the string buffer kept between _dtoa_r calls.

Behavior:

- _dtoa_r frees the previous buffer on entry, then allocates a new one sized for the requested digits. The returned string stays valid only until the next call with the same structure.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
