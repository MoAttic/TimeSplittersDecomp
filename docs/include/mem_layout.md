<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mcseq_layout.md) | [Up](../Home.md) | [Next](menu_layout.md)

# mem_layout

Source: `include/mem_layout.h`

## Data

### struct MemLocalHeader

```c
struct MemLocalHeader
```

Header in front of each block of the local stack.

Behavior:

- memAlloc writes it for pool 0 and returns the address behind it. memFree checks both tags and that the block is the newest one before it pops it.

## Functions

None.

---

## Related

- Uses: none
- Used By: [mem](../src/mem/mem.md)
- Related Blobs: none
