<!-- cakeunbake:generated, do not edit by hand -->

[Prev](music_layout.md) | [Up](../Home.md) | [Next](ob_layout.md)

# newlib_reent

Source: `include/newlib_reent.h`

## Data

### struct __sbuf

```c
struct __sbuf
```

Base and size of a stream buffer in the Newlib file structure.

Behavior:

- Member type of __sFILE. The C sources here use their own FILE declarations with separate base and size words.

### struct __tm

```c
struct __tm
```

Broken down calendar time as stored in the Newlib reentrancy structure.

Behavior:

- Member type of the localtime buffer. No C source here reads or writes its members.

### struct _rand48

```c
struct _rand48
```

State of the 48 bit random generator family in the Newlib reentrancy structure.

Behavior:

- Member type of _reent; no C source here uses it.

### struct _mbstate_t

```c
struct _mbstate_t
```

Conversion state of the multibyte character functions.

Behavior:

- Member type of the reentrancy structure. No C source here reads its members through this type.

### struct __sFILE

```c
struct __sFILE
```

The Newlib 1.8.2 stream structure, declared here so that the reentrancy structure has its full size.

Behavior:

- Only used for the __sf array and pointers inside _reent. The stdio sources operate on streams through their own FILE declarations with the same layout.

### struct _atexit

```c
struct _atexit
```

Block of registered exit functions in the Newlib reentrancy structure.

Behavior:

- _reent holds one block and a list pointer. No C source here registers or runs entries through this type.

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

- Uses: none
- Used By: [mprec](mprec.md)
- Related Blobs: none
