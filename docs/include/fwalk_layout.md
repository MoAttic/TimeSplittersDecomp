<!-- cakeunbake:generated, do not edit by hand -->

[Prev](fvwrite_layout.md) | [Up](../Home.md) | [Next](game.md)

# fwalk_layout

Source: `include/fwalk_layout.h`

## Data

### struct FwalkFILE

```c
struct FwalkFILE
```

Stdio stream record as the stream walker sees it: only the flag word, with the full record size preserved.

Behavior:

- _fwalk steps through arrays of these inside each FwalkGlue block and passes every stream in use to its callback. The records belong to the stdio library.

Invariants:

- The size MUST stay equal to the full newlib FILE record, because _fwalk indexes arrays by it.

### struct FwalkGlue

```c
struct FwalkGlue
```

Link in the chain of stdio stream blocks walked by _fwalk.

Behavior:

- The first link is embedded in the reentrancy structure (set up by __sinit for the three standard streams); further blocks are heap allocated by __sfmoreglue. _fwalk only reads them.

### struct FwalkReent

```c
struct FwalkReent
```

View of the newlib reentrancy structure that reaches only its stream block chain.

Behavior:

- The argument type of _fwalk, called by the stdio flush and cleanup routines. Owns nothing.

## Functions

None.

---

## Related

- Uses: [newlib_layout](newlib_layout.md)
- Used By: none
- Related Blobs: none
