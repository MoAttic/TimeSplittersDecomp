<!-- cakeunbake:generated, do not edit by hand -->

[Prev](matrix.md) | [Up](../../Home.md) | [Next](profile.md)

# misc

Source: `src/util/misc.c`

## Data

None.

## Functions

### vafmt

```c
char *vafmt(char *fmt, ...);
```

Pointer hazard: The length is not checked, so a longer result writes past the buffer.

Formats a printf-style message into one shared static buffer.

Behavior:

- Runs vsprintf on the variadic arguments and overwrites the 1024 byte buffer.

Parameters:

- `fmt`: printf format string. The formatted result MUST fit in 1024 bytes with its terminator.

Returns: The shared buffer. Its text is valid until the next call.

### powerOf2

```c
int powerOf2(int n);
```

Pointer hazard: An n of 0 or less makes n - 1 negative, which never shifts down to 0, so the loop does not end.

Finds the exponent of the smallest power of two that is not below a value.

Behavior:

- Counts the right shifts needed to clear n - 1. No side effects.

Parameters:

- `n`: Value to cover. It MUST be 1 or more.

Returns: The exponent e with (1 << e) >= n, so 0 for an n of 1.

### bubbleSort

```c
void bubbleSort(SortItem *items, SortItem **out, int n);
```

Ranks items by key from highest to lowest without moving them.

Behavior:

- Picks the largest unused key n times and writes pointers to out. Equal keys keep their input order. The items are not changed.

Parameters:

- `items`: Array of n items to rank.
- `out`: Receives n pointers into items in rank order. It MUST have room for n pointers.
- `n`: Number of items. It sizes a stack array.

Note: A key equal to the smallest int is never picked, and items[0] is written in its place.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
