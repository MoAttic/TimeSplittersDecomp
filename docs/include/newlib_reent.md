<!-- cakeunbake:generated, do not edit by hand -->

[Prev](newlib_layout.md) | [Up](../Home.md) | [Next](ob_layout.md)

# newlib_reent

Source: `include/newlib_reent.h`

## Data

### struct __sFILE

```c
struct __sFILE
```

The Newlib 1.8.2 stream structure, declared here so that the reentrancy structure has its full size.

Behavior:

- Only used for the __sf array and pointers inside _reent. The stdio sources operate on streams through their own FILE declarations with the same layout.

### struct _glue

```c
struct _glue
```

Link in the list of stream arrays.

Behavior:

- _reent.__sglue heads the list. findfp.c manages it through its own struct glue of the same layout, allocating further blocks with _malloc_r.

### struct _reent

```c
struct _reent
```

The per context state of the C library: error number, standard streams, locale, conversion caches, signal handlers and streams.

Behavior:

- The static instance is reached through _impure_ptr and passed to the reentrant functions. locale.c and signal.c use this declaration; other library sources view the same memory through smaller structs.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: [mprec](mprec.md)
- Related Blobs: none
