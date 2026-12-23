<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mem.md) | [Up](../../Home.md) | [Next](../menu/debugmenu.md)

# memdb

Source: `src/mem/memdb.c`

## Data

None.

## Functions

### memdbRestart

```c
void memdbRestart(int which);
```

Points the debug text buffers back at the start of their storage and sizes them.

Parameters:

- `which`: Debug memory mode, 1 for small, 2 for large and anything else for the default size.

### memdbReset

```c
void memdbReset(int which);
```

Allocates the double debug text buffer for a mode and restarts it.

Parameters:

- `which`: Debug memory mode, 1 for small, 2 for large and anything else keeps the old buffer.

### memdbTick

```c
void memdbTick(void);
```

Flips the two debug buffers once a frame and clears the pending free print request.

### memdbAlloc

```c
char *memdbAlloc(int n);
```

Hands out debug text space from the current buffer.

Parameters:

- `n`: Number of bytes wanted.

Returns: Pointer to the reserved space.

Note: There is no bounds check, the buffer length is trusted.

### memdbPrintFree

```c
void memdbPrintFree(void);
```

Asks for the free memory listing to be printed on the next tick.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
