<!-- cakeunbake:generated, do not edit by hand -->

[Prev](findfp_layout.md) | [Up](../Home.md) | [Next](front_layout.md)

# fp_bit

Source: `include/fp_bit.h`

## Data

### struct fpBitParts

```c
struct fpBitParts
```

Pointer hazard: A returned pointer MAY alias an input operand, so it MUST NOT outlive the operands.

Unpacked single precision value used by the software floating point routines.

Behavior:

- Callers build it on the stack, fill it with __unpack_f or by hand, do arithmetic on the parts and repack with __pack_f. The multiply, divide and add helpers MAY modify an operand in place and return a pointer to it, to the result, or to the shared static not_number.

Note: __unpack_f leaves some members unset: exponent is written only for finite nonzero values, and fraction only for finite nonzero and NaN values.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
