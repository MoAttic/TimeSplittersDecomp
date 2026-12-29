<!-- cakeunbake:generated, do not edit by hand -->

[Prev](specialfx_layout.md) | [Up](../Home.md) | [Next](sscanf_layout.md)

# sprintf_layout

Source: `include/sprintf_layout.h`

## Data

### struct SprintfFILE

```c
struct SprintfFILE
```

Pointer hazard: No length limit is applied (w and size are 0x7fffffff), so the destination MUST be large enough for the whole result.

A temporary string output stream that lets sprintf drive vfprintf into a caller's buffer.

Behavior:

- A stack local of the two functions in sprintf.c, passed to vfprintf as its file argument and discarded on return. Only the members that string output needs are set; the terminator is written at p afterwards.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
