<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_libc.md) | [Up](../Home.md) | [Next](graphdev.md)

# glue_layout

Source: `include/glue_layout.h`

## Data

### struct stat

```c
struct stat
```

C library file status record filled by the system call stubs.

Behavior:

- Supplied by the caller of fstat or stat; glue.c has no file system behind it. stat always fails and leaves the record untouched.

## Functions

None.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
