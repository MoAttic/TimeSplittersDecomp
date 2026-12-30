<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_libc.md) | [Up](../Home.md) | [Next](graphdev.md)

# glue_layout

Source: `include/glue_layout.h`

## Data

### struct stat

```c
struct stat
```

File status record of the C library, 104 bytes.

Behavior:

- Supplied by the caller of fstat or stat; glue.c has no file system behind it. stat always fails and leaves the record untouched. __smakebuf reads the mode of a stream's file from it.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
