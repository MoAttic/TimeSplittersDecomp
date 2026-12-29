<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lvsetup_layout.md) | [Up](../Home.md) | [Next](mcard.md)

# makebuf_layout

Source: `include/makebuf_layout.h`

## Data

### struct MakebufReent

```c
struct MakebufReent
```

View of the C library reentrancy structure that reaches its exit cleanup hook.

Behavior:

- Reached through a stream's data pointer in __smakebuf.

### struct MakebufStat

```c
struct MakebufStat
```

File status block as stream buffer setup needs it: only the file mode.

Behavior:

- Stack buffer filled by _fstat_r in __smakebuf.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
