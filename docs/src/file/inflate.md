<!-- cakeunbake:generated, do not edit by hand -->

[Prev](file.md) | [Up](../../Home.md) | [Next](preload.md)

# inflate

Source: `src/file/inflate.c`

## Data

### struct huft

```c
struct huft
```

No docblock yet.

## Functions

### AllocMem

```c
void *AllocMem(unsigned int size);
```

Hands out memory from the scratchpad, rounded up to 4 bytes. Quirk: exits when the scratchpad is full.

Parameters:

- `size`: Number of bytes.

Returns: The block.

### AllocReset

```c
void AllocReset(void);
```

Frees all scratchpad memory used by the inflater.

### huft_build

```c
int huft_build(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m);
```

Builds a Huffman decoding table from a list of code lengths.

Parameters:

- `b`: Code lengths.
- `n`: Number of codes.
- `s`: Number of simple codes.
- `d`: Base values for the non simple codes.
- `e`: Extra bits for the non simple codes.
- `t`: Receives the table.
- `m`: Lookup bits, updated to the value used.

Returns: 0 on success, 1 for an incomplete set and 2 for a bad one.

### inflate_codes

```c
int inflate_codes(void *tlp, void *tdp, int bl, int bd);
```

Decodes the literals and copies of one compressed block.

Parameters:

- `tlp`: Literal and length table.
- `tdp`: Distance table.
- `bl`: Bits looked up in the literal table.
- `bd`: Bits looked up in the distance table.

Returns: 0 on success.

### inflate_stored

```c
int inflate_stored(void);
```

Copies a stored block without compression.

Returns: 0 on success.

### inflate_fixed

```c
int inflate_fixed(void);
```

Decodes a block that uses the fixed Huffman tables.

Returns: 0 on success.

### inflate_dynamic

```c
int inflate_dynamic(void);
```

Decodes a block that carries its own Huffman tables.

Returns: 0 on success.

### inflate_block

```c
int inflate_block(int *last);
```

Decodes the next block and reads its type from the stream.

Parameters:

- `last`: Receives the last block flag.

Returns: 0 on success.

### FlushOut

```c
void FlushOut(void);
```

Copies the sliding window to the output buffer and empties it.

### GetHeader

```c
void GetHeader(void);
```

Reads and checks the gzip header. Quirk: exits when the magic bytes are wrong.

### Inflate

```c
int Inflate(void);
```

Decodes every block of the stream. Quirk: exits on a decoding error.

Returns: 0 on success.

### fileInflate

```c
int fileInflate(unsigned char *in, int len, unsigned char *out);
```

Inflates a gzip stream into a buffer using the scratch buffer as the window.

Parameters:

- `in`: Compressed bytes.
- `len`: Number of compressed bytes.
- `out`: Destination buffer.

Returns: The inflated size.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
