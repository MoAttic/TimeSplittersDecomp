<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_layout.md) | [Up](../Home.md) | [Next](printf_layout.md)

# preload_layout

Source: `include/preload_layout.h`

## Data

### struct Preload

```c
struct Preload
```

Original bug: preloadAddFile sorts its entry by sector without ever setting it, and preloadReset does not clear sector, so plain files are ordered by a leftover value.

Pointer hazard: The preloadAdd functions do not check for more than 500 entries.

One queued file, object or texture load for the level preload pass.

Behavior:

- preload is a static array of 500; the preloadAdd functions append entries and link them in sector order, preloadExec runs them and preloadReset empties the queue. Lookups search by type and name.

## Functions

None.

---

## Related

- Uses: none
- Used By: [bg_layout](bg_layout.md), [frontfx_layout](frontfx_layout.md), [hud_layout](hud_layout.md), [loading_layout](loading_layout.md), [mm_dialogs_layout](mm_dialogs_layout.md), [ob_layout](ob_layout.md), [pad_layout](pad_layout.md), [particle_layout](particle_layout.md), [sound_layout](sound_layout.md), [specialfx_layout](specialfx_layout.md), [zoombox_layout](zoombox_layout.md), [lv](../src/lv/lv.md)
- Related Blobs: none
