<!-- cakeunbake:generated, do not edit by hand -->

[Prev](weather_layout.md) | [Up](../Home.md) | [Next](zbtest_layout.md)

# wsetup_layout

Source: `include/wsetup_layout.h`

## Data

### struct WsetupReent

```c
struct WsetupReent
```

View of the newlib reentrancy record that exposes the stdio initialised flag.

Behavior:

- Reached from a stream or _impure_ptr; __swsetup calls __sinit when the flag is clear.

### struct wsetupFILE

```c
struct wsetupFILE
```

View of the newlib stdio stream object as used to prepare a stream for writing.

Behavior:

- __swsetup receives a library-owned stream, releases any pushback buffer and allocates the stream buffer when there is none. The layout MUST match the library stream object.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
