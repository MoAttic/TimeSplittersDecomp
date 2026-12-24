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

Pointer hazard: Modes 1 and 2 require memdbReset to have allocated memdbbuffer at least that large.

Selects the pair of per frame scratch buffers and rewinds allocation.

Behavior:

- Sets buflen, curbuf, lastbuf and curbufat. Modes 1 and 2 use the two halves of memdbbuffer, other values use the two 10240 byte halves of the static dbuf.

Parameters:

- `which`: 1 for 0x40000 bytes per buffer, 2 for 0x200000, anything else for the static buffer.

### memdbReset

```c
void memdbReset(int which);
```

Allocates the scratch buffers of a level and selects them.

Behavior:

- For modes 1 and 2 allocates twice the buffer size from the level pool into memdbbuffer. Then calls memdbRestart. Other values allocate nothing and select the static buffer.

Parameters:

- `which`: 1 for 0x40000 bytes per buffer, 2 for 0x200000, anything else for the static buffer.

### memdbTick

```c
void memdbTick(void);
```

Swaps the two scratch buffers once a frame.

Behavior:

- Exchanges curbuf and lastbuf, rewinds curbufat to the new current buffer and clears printfree.

### memdbAlloc

```c
char *memdbAlloc(int n);
```

Pointer hazard: There is no bounds check against buflen.

Takes scratch space from the current frame buffer.

Behavior:

- Advances curbufat and adds n to dballoc.

Parameters:

- `n`: Number of bytes.

Returns: Pointer to the space, valid until the buffer is reused two ticks later.

### memdbPrintFree

```c
void memdbPrintFree(void);
```

Requests a scratch memory report from the debug menu.

Behavior:

- Sets printfree.

Note: memdbTick only clears the flag, so nothing is printed.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
