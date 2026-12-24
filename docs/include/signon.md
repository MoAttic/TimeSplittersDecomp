<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sdr_main.md) | [Up](../Home.md) | [Next](signon_layout.md)

# signon

Source: `include/signon.h`

## Data

### struct SignonInfo

```c
struct SignonInfo
```

Where one player profile of the main list is stored: its memory card slot and save file id.

Behavior:

- The static table signoninfo parallels signonarray by index; signonDelete shifts both together. signonNew marks a new profile as unsaved, and the sign on screens update the entry when a file is loaded or saved.

Note: signonDelete does not clear the last signoninfo entry after shifting.

## Functions

None.

---

## Related

- Uses: [signon_layout](signon_layout.md)
- Used By: [mcseq](../src/front/mcseq.md), [src/game/signon](../src/game/signon.md), [unlock](../src/game/unlock.md)
- Related Blobs: none
