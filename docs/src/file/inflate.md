<!-- cakeunbake:generated, do not edit by hand -->

[Prev](file.md) | [Up](../../Home.md) | [Next](preload.md)

# inflate

Source: `src/file/inflate.c`

## Data

### struct huft

```c
struct huft
```

One entry of a Huffman decoding table.

Behavior:

- huftBuild makes the tables and inflateCodes walks them.

## Functions

### allocMem

```c
void *allocMem(unsigned int size);
```

Takes a block from the scratchpad bump allocator used for Huffman tables.

Behavior:

- Advances spadalloc by size rounded up to 4 bytes. Calls exit(1) when the new end passes 0x70004000.

Parameters:

- `size`: Number of bytes.

Returns: Start of the block; freed only by allocReset.

### allocReset

```c
void allocReset(void);
```

Frees every scratchpad block at once.

Behavior:

- Sets spadalloc to the scratchpad base 0x70000000.

### huftBuild

```c
int huftBuild(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m);
```

Pointer hazard: Code lengths and n are not range checked against the fixed local arrays.

Builds multi level Huffman decoding tables from a list of code lengths.

Behavior:

- Counts the lengths, checks the code set and allocates linked tables with allocMem. Entry type e is 16 for a literal, 15 for end of block, 99 for an invalid code, above 16 for a sub table of e - 16 bits, else the extra bit count. When all lengths are 0 it stores a null table and 0 bits.

Parameters:

- `b`: Code length of each symbol, 0 to 16.
- `n`: Number of symbols, 1 to 288.
- `s`: Symbols below this value are stored directly.
- `d`: Base values for symbols from s upward; may be null when n equals s.
- `e`: Extra bit counts for those symbols; may be null when n equals s.
- `t`: Receives the root table.
- `m`: Requested root lookup bits; receives the number used.

Returns: 0 on success, 1 for an incomplete set, 2 for an over subscribed set, 3 if allocMem returns null.

### inflateCodes

```c
int inflateCodes(void *tlp, void *tdp, int bl, int bd);
```

Decodes the literals and back references of one compressed block.

Behavior:

- Reads bits from inbuf and writes into the 32 KB window slide, calling flushOut each time it fills. Stores bb, bk and outcnt at end of block. Past the end of input it feeds 1 bits.

Parameters:

- `tlp`: Literal and length table from huftBuild.
- `tdp`: Distance table.
- `bl`: Root lookup bits of the literal table.
- `bd`: Root lookup bits of the distance table.

Returns: 0 at end of block, 1 on an invalid code (bit state not saved).

### inflateStored

```c
int inflateStored(void);
```

Copies an uncompressed block into the window.

Behavior:

- Aligns to a byte, reads the 16 bit length and its complement, and moves that many bytes into slide, calling flushOut when full. Updates bb, bk, inptr and outcnt. Calls exit(1) when the complement does not match.

Returns: Always 0.

### inflateFixed

```c
int inflateFixed(void);
```

Decodes a block coded with the fixed Huffman tables.

Behavior:

- Builds the fixed literal and distance tables with huftBuild and runs inflateCodes on them; an incomplete distance set is accepted.

Returns: 0 on success, a huftBuild error code, or 1 when inflateCodes fails.

### inflateDynamic

```c
int inflateDynamic(void);
```

Decodes a block that carries its own Huffman tables.

Behavior:

- Reads the table sizes and code lengths from the stream, builds the three tables with huftBuild and runs inflateCodes. Calls exit(1) when the literal or distance set is incomplete.

Returns: 0 on success, 1 for bad counts, repeats or codes, or a huftBuild error code.

### inflateBlock

```c
int inflateBlock(int *last);
```

Reads one block header and decodes the block.

Behavior:

- Takes the final flag and 2 bit type from the stream, updates bb and bk, frees the tables with allocReset and dispatches to the stored, fixed or dynamic decoder. Calls exit(1) on type 3.

Parameters:

- `last`: Receives 1 for the final block, else 0.

Returns: The result of the block decoder, 0 on success.

### flushOut

```c
void flushOut(void);
```

Pointer hazard: The size of the output buffer is not checked.

Writes the pending window bytes to the output buffer.

Behavior:

- Copies outcnt bytes of slide to bufferout + bytes_out, adds them to bytes_out and clears outcnt. Does nothing when outcnt is 0.

### getHeader

```c
void getHeader(void);
```

Pointer hazard: Reads past the end give 0xff, so an unterminated file name loops forever.

Consumes and validates the gzip header.

Behavior:

- Advances inptr past the header, skipping the extra field and file name. Calls exit(1) on a wrong magic, a method other than 8, or flag bit 0x20, 0x02 or 0x10.

### inflateData

```c
int inflateData(void);
```

Decodes every block of the deflate stream.

Behavior:

- Clears outcnt, bk and bb, runs inflateBlock until the final block, rewinds inptr over unused whole bytes and calls flushOut. Calls exit(1) on a decoding error.

Returns: Always 0.

### fileInflate

```c
int fileInflate(unsigned char *in, int len, unsigned char *out);
```

Inflates a gzip image into a buffer.

Behavior:

- Sets the inflater globals, using scratchbuffer as the window, then calls getHeader and inflateData. The gzip trailer is not read or checked.

Parameters:

- `in`: Compressed gzip data.
- `len`: Number of compressed bytes.
- `out`: Destination, which MUST be large enough for the inflated data.

Returns: Number of bytes written to out.

---

## Related

- Uses: [game_libc](../../include/game_libc.md)
- Used By: none
- Related Blobs: none
