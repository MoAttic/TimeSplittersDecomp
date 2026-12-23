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

### allocMem

```c
void *allocMem(unsigned int size);
```

Hands out memory from the scratchpad, rounded up to 4 bytes. Quirk: exits when the scratchpad is full.

Parameters:

- `size`: Number of bytes.

Returns: The block.

### allocReset

```c
void allocReset(void);
```

Frees all scratchpad memory used by the inflater.

### huftBuild

```c
int huftBuild(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m);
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

### inflateCodes

```c
int inflateCodes(void *tlp, void *tdp, int bl, int bd);
```

Decodes the literals and copies of one compressed block.

Parameters:

- `tlp`: Literal and length table.
- `tdp`: Distance table.
- `bl`: Bits looked up in the literal table.
- `bd`: Bits looked up in the distance table.

Returns: 0 on success.

### inflateStored

```c
int inflateStored(void);
```

Copies a stored block without compression.

Returns: 0 on success.

### inflateFixed

```c
int inflateFixed(void);
```

Decodes a block that uses the fixed Huffman tables.

Returns: 0 on success.

### inflateDynamic

```c
int inflateDynamic(void);
```

Decodes a block that carries its own Huffman tables.

Returns: 0 on success.

### inflateBlock

```c
int inflateBlock(int *last);
```

Decodes the next block and reads its type from the stream.

Parameters:

- `last`: Receives the last block flag.

Returns: 0 on success.

### flushOut

```c
void flushOut(void);
```

Copies the sliding window to the output buffer and empties it.

### getHeader

```c
void getHeader(void);
```

Reads and checks the gzip header. Quirk: exits when the magic bytes are wrong.

### inflateData

```c
int inflateData(void);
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

- Uses: [game_libc](../../include/game_libc.md)
- Used By: none
- Related Blobs: none
