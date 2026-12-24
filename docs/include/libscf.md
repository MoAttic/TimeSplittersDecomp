<!-- cakeunbake:generated, do not edit by hand -->

[Prev](libpad.md) | [Up](../Home.md) | [Next](loading_layout.md)

# libscf

Source: `include/libscf.h`

## Data

### struct config

```c
struct config
```

System configuration values that a T10K development unit uses in place of the console's OSD settings.

Behavior:

- The single instance gConfig is returned by the sceScf getters when the ROM name marks a T10K unit. sceScfSetT10kConfig copies a caller's structure into it; no caller of that function exists in the sources.

## Functions

None.

---

## Related

- Uses: none
- Used By: [loading](../src/front/loading.md), [rtc](../src/util/rtc.md)
- Related Blobs: none
