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

Computes the standard reflected CRC-32 of a byte buffer.

Behavior:

- Starts from all ones, folds each byte through crc_32_tab and inverts the result. No side effects.

Parameters:

- `data`: Bytes to check.
- `len`: Number of bytes. It MUST NOT be negative.

Returns: The CRC value, 0 for an empty buffer.

### crcCheck

```c
int crcCheck(unsigned char *data, int len, unsigned int crc);
```

Tests a buffer against an expected CRC.

Behavior:

- Calls crcCalc and compares. No side effects.

Parameters:

- `data`: Bytes to check.
- `len`: Number of bytes.
- `crc`: Expected CRC.

Returns: 1 when the CRC matches, else 0.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
