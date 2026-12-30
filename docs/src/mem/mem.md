<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../mcard/mcard.md) | [Up](../../Home.md) | [Next](memdb.md)

# mem

Source: `src/mem/mem.c`

## Data

None.

## Functions

### memMark

```c
void memMark(unsigned char *from, unsigned char *to);
```

Pointer hazard: A length that is not a multiple of 8 writes up to 7 bytes past to.

Fills a region with the eight byte memory guard pattern.

Behavior:

- Writes 8 bytes at a time from from until to is reached. us-1.1 writes zeros, other versions write the text mem_mark.

Parameters:

- `from`: Start of the region.
- `to`: End of the region, exclusive.

### memCheck

```c
int memCheck(unsigned char *from);
```

Checks whether the guard pattern is intact at an address.

Behavior:

- Reads 8 bytes and compares them with the memMark pattern. Has no side effects.

Parameters:

- `from`: Address of the pattern to test.

Returns: 1 when the pattern is intact, else 0.

### memMake

```c
void memMake(unsigned char *buf, int size);
```

Splits one buffer into the eternal pool and the level pool.

Behavior:

- Stores the buffer and size, gives the first 0x72B000 bytes to the eternal pool and the rest to the level pool, sets the local stack top to the buffer end and marks both pools with memMark.

Parameters:

- `buf`: Start of the buffer.
- `size`: Buffer size in bytes. MUST exceed 0x72B000.

### memRestart

```c
void memRestart(void);
```

Restarts the memory module.

Behavior:

- Does nothing.

### memReset

```c
void memReset(void);
```

Empties the level pool for a new level.

Behavior:

- Resets the level cursor, end and free count and the local stack top, zeroes the pool, marks it with memMark and calls memRestart. The eternal pool is kept.

### memEnd

```c
void memEnd(void);
```

Drops the level pool at level end.

Behavior:

- Unless restart is set, zeroes the level pool cursor, end, free count and local stack top.

### memAlloc

```c
void *memAlloc(int size, int type);
```

Allocates a block from the local stack, the level pool or the eternal pool.

Behavior:

- Level and eternal blocks advance the pool cursor. A local block is taken from the top of the level region behind a 16 byte header. Updates the free count and calls exit(1) when space runs out.

Parameters:

- `size`: Size in bytes. No alignment rounding is applied.
- `type`: Pool, 0 local, 1 level or 2 eternal.

Returns: The block, or null when type is not 0, 1 or 2.

Note: Local blocks MUST be released in reverse order with memFree, or all at once with memLocalFree.

### memAllocAlign64

```c
void *memAllocAlign64(int size, int type);
```

Allocates a pool block that starts on a 64 byte boundary.

Behavior:

- Pads the level or eternal cursor to a multiple of 64, charging the padding to the free count, then calls memAlloc. Type 0 is not aligned.

Parameters:

- `size`: Size in bytes.
- `type`: Pool, 1 level or 2 eternal.

Returns: The memAlloc result.

### memFree

```c
void memFree(void *ptr);
```

Pointer hazard: A null or foreign pointer is read 16 bytes below before the tag check.

Frees the newest local block.

Behavior:

- Checks the header tag and that the block is on top of the local stack, then pops it, returns its bytes to the level free count and marks it with memMark. Calls exit(1) when either check fails.

Parameters:

- `ptr`: Pointer returned by memAlloc for the local pool.

### memLocalFree

```c
void memLocalFree(void);
```

Releases the whole local stack.

Behavior:

- Moves the local stack top back to the level end and returns the bytes to the level free count.

### memGetFreeLevel

```c
int memGetFreeLevel(void);
```

Gets the space between the level cursor and the level end.

Behavior:

- Reads the level pool bounds. Has no side effects.

Returns: Bytes.

Note: Live local blocks are counted as free.

### memGetFreeEter

```c
int memGetFreeEter(void);
```

Gets the space left in the eternal pool.

Behavior:

- Reads the eternal pool bounds. Has no side effects.

Returns: Free bytes.

### memPrintFree

```c
void memPrintFree(void);
```

Prints the pool usage for the debug menu.

Behavior:

- Does nothing.

---

## Related

- Uses: [mem_layout](../../include/mem_layout.md)
- Used By: none
- Related Blobs: none
