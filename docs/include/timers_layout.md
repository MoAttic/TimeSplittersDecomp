<!-- cakeunbake:generated, do not edit by hand -->

[Prev](thread.md) | [Up](../Home.md) | [Next](ungetc_layout.md)

# timers_layout

Source: `include/timers_layout.h`

## Data

### struct TimerBytes

```c
struct TimerBytes
```

A 24 byte block the size of a timer record, used to copy a whole record at once.

Behavior:

- timerRelease casts the timers array to this type to move the last timer into the freed slot. The byte alignment keeps the copy the unaligned one of the original.

## Functions

None.

---

## Related

- Uses: none
- Used By: [timers](../src/timer/timers.md)
- Related Blobs: none
