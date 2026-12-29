<!-- cakeunbake:generated, do not edit by hand -->

[Prev](music_layout.md) | [Up](../Home.md) | [Next](newlib_reent.md)

# newlib_layout

Source: `include/newlib_layout.h`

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

### struct __reent_streams

```c
struct __reent_streams
```

The members of _reent from _stdin to _current_locale.

Behavior:

- Lets a library unit that only reaches later members declare the earlier ones by name.

### struct __reent_conversion

```c
struct __reent_conversion
```

The number conversion members of _reent, from _result to _cvtbuf.

Behavior:

- Same order and size as in _reent.

### struct __reent_state

```c
struct __reent_state
```

The members of _reent from __sdidinit to _cvtbuf.

Behavior:

- Same order and size as in _reent.

### struct __reent_helpers

```c
struct __reent_helpers
```

Overlay of the helper function state and the unused allocator arrays.

Behavior:

- Part of _reent; no C source here accesses either member.

### struct _atexit

```c
struct _atexit
```

Block of registered exit functions in the Newlib reentrancy structure.

Behavior:

- _reent holds one block and a list pointer. No C source here registers or runs entries through this type.

### struct __reent_tail

```c
struct __reent_tail
```

The members of _reent from _new to _sig_func, which end just before the stream block list.

Behavior:

- Same order and size as in _reent.

### struct __sFILE_tail

```c
struct __sFILE_tail
```

The members of the stream structure from _seek to _offset.

Behavior:

- Same order and size as in __sFILE. A stream view that stops at _write carries the rest through this.

## Functions

None.

---

## Related

- Uses: none
- Used By: [dtoa_layout](dtoa_layout.md), [fflush_layout](fflush_layout.md), [findfp_layout](findfp_layout.md), [fvwrite_layout](fvwrite_layout.md), [fwalk_layout](fwalk_layout.md), [impure_layout](impure_layout.md), [makebuf_layout](makebuf_layout.md), [mprec_layout](mprec_layout.md), [newlib_reent](newlib_reent.md), [printf_layout](printf_layout.md), [refill_layout](refill_layout.md), [sprintf_layout](sprintf_layout.md), [ungetc_layout](ungetc_layout.md), [vfprintf_layout](vfprintf_layout.md), [vsprintf_layout](vsprintf_layout.md), [wsetup_layout](wsetup_layout.md)
- Related Blobs: none
