<!-- cakeunbake:generated, do not edit by hand -->

[Prev](glue_layout.md) | [Up](../Home.md) | [Next](gui_layout.md)

# graphdev

Source: `include/graphdev.h`

## Data

### struct gs_params

```c
struct gs_params
```

Video mode settings of the Graphics Synthesizer as last reset, plus the state of its vertical sync handler.

Behavior:

- One static record returned by sceGsGetGParam. sceGsResetGraph with reset 0 writes it; display setup, buffer sizing and vertical sync read it.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
