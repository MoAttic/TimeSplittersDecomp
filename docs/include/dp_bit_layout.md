<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dmatag.md) | [Up](../Home.md) | [Next](dtoa_layout.md)

# dp_bit_layout

Source: `include/dp_bit_layout.h`

## Data

### struct parts

```c
struct parts
```

Unpacked double-precision number used by the software floating point routines.

Behavior:

- __unpack_d fills one from a double, the arithmetic helpers combine them, and __pack_d converts back. Instances are stack locals apart from the static not_number result.

Note: exponent and fraction are not written when unpacking zero or infinity. A zero exponent field is unpacked as zero, so denormal inputs are flushed.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
