<!-- cakeunbake:generated, do not edit by hand -->

[Prev](textbox_layout.md) | [Up](../Home.md) | [Next](timers_layout.md)

# thread

Source: `include/thread.h`

## Data

### struct thread_status

```c
struct thread_status
```

Kernel thread status block, seen only for the thread priority.

Behavior:

- iWakeupThread puts one on its stack, has iReferThreadStatus fill it and reads priority.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
