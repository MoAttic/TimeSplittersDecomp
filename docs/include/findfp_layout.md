<!-- cakeunbake:generated, do not edit by hand -->

[Prev](fflush_layout.md) | [Up](../Home.md) | [Next](fp_bit.md)

# findfp_layout

Source: `include/findfp_layout.h`

## Data

### struct FindfpFILE

```c
struct FindfpFILE
```

newlib stdio stream record as initialised and allocated by findfp.c.

Behavior:

- The three standard streams live in the reentrancy structure and further ones in glue blocks. std and __sfp initialise a record; a record with flags 0 is free.

### struct glue

```c
struct glue
```

Link in the list of stdio stream arrays of a reentrancy structure.

Behavior:

- The first link is embedded in FindfpReent and describes the three standard streams. __sfp appends 4 more streams with __sfmoreglue when none is free; each added block holds the link and its records in one allocation that findfp.c never frees.

### struct FindfpReent

```c
struct FindfpReent
```

View of the newlib reentrancy structure covering stdio initialisation and its streams.

Behavior:

- __sinit fills the standard streams and the first glue link; __sfp calls it on first use while sdidinit is 0.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
