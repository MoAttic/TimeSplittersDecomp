<!-- cakeunbake:generated, do not edit by hand -->

[Prev](vfprintf_layout.md) | [Up](../Home.md) | [Next](weather_layout.md)

# vsprintf_layout

Source: `include/vsprintf_layout.h`

## Data

### struct VsprintfFILE

```c
struct VsprintfFILE
```

Pointer hazard: No output bound is applied (space is 0x7fffffff), so the destination MUST be large enough.

Stack stream that makes vfprintf write into a caller's string.

Behavior:

- vsprintf builds it, runs vfprintf and terminates the string at p. It exists only for that call.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
