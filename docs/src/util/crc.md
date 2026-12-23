<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../timer/timers.md) | [Up](../../Home.md) | [Next](matrix.md)

# crc

Source: `src/util/crc.c`

## Data

None.

## Functions

### crcCalc

```c
unsigned int crcCalc(unsigned char *data, int len);
```

Computes the CRC of a byte buffer, starting from an all ones value.

Parameters:

- `data`: Bytes to check.
- `len`: Number of bytes.

Returns: The CRC value.

### crcCheck

```c
int crcCheck(unsigned char *data, int len, unsigned int crc);
```

Tests a buffer against a stored CRC.

Parameters:

- `data`: Bytes to check.
- `len`: Number of bytes.
- `crc`: Expected CRC.

Returns: Nonzero when the CRC matches.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
