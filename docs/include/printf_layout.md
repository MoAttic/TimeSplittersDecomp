<!-- cakeunbake:generated, do not edit by hand -->

[Prev](preload_layout.md) | [Up](../Home.md) | [Next](prop_layout.md)

# printf_layout

Source: `include/printf_layout.h`

## Data

### struct PrintfFILE

```c
struct PrintfFILE
```

The printf front end's view of a stdio stream, exposing only its owning reentrancy pointer.

Behavior:

- printf stores _impure_ptr into the standard output stream before calling vfprintf; _printf_r only passes the stream on. The stream is owned by the C library.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
