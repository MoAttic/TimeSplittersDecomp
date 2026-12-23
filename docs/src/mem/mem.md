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

Writes the eight byte memory guard pattern across a region.

Parameters:

- `from`: Start of the region.
- `to`: End of the region, exclusive.

Note: us-1.1 uses zero bytes and the other versions use the text mem_mark.

### memCheck

```c
int memCheck(unsigned char *from);
```

Checks whether the guard pattern is still present at a place.

Parameters:

- `from`: Address of the pattern to test.

Returns: 1 when the pattern is intact, else 0.

### memMake

```c
void memMake(unsigned char *buf, int size);
```

Sets up the memory pools in one buffer, a fixed eternal area first and the level area after it.

Parameters:

- `buf`: Start of the buffer.
- `size`: Size of the buffer in bytes.

Note: The eternal area is a fixed size and the remainder is the level area.

### memRestart

```c
void memRestart(void);
```

Empty hook called when the level pool is reset.

### memReset

```c
void memReset(void);
```

Clears the level pool and resets its free counters and the local allocation cursor.

### memEnd

```c
void memEnd(void);
```

Drops the level pool bookkeeping unless a restart is pending.

### memAlloc

```c
void *memAlloc(int size, int type);
```

Allocates a block from the level pool, the eternal pool or the local stack.

Parameters:

- `size`: Size in bytes.
- `type`: Pool selector, 0 for local, 1 for level and 2 for eternal.

Returns: Pointer to the block.

Note: Calls exit(1) when the pool is out of space, so the result is never null.

### memAllocAlign64

```c
void *memAllocAlign64(int size, int type);
```

Allocates from a pool after rounding its cursor up to a 64 byte boundary.

Parameters:

- `size`: Size in bytes.
- `type`: Pool selector, 1 for level and 2 for eternal.

Returns: Pointer to the aligned block.

### memFree

```c
void memFree(void *ptr);
```

Frees the most recent local allocation after checking its header.

Parameters:

- `ptr`: Pointer returned by memAlloc for the local pool.

Note: Exits when the header tag is bad or the block is not the newest, since locals are freed in stack order.

### memLocalFree

```c
void memLocalFree(void);
```

Releases the whole local allocation stack.

### memGetFreeLevel

```c
int memGetFreeLevel(void);
```

Reports the space left in the level pool.

Returns: Free bytes.

### memGetFreeEter

```c
int memGetFreeEter(void);
```

Reports the space left in the eternal pool.

Returns: Free bytes.

### memPrintFree

```c
void memPrintFree(void);
```

Empty stub of the free space printout.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
