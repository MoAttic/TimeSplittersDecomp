<!-- cakeunbake:generated, do not edit by hand -->

[Prev](matrix.md) | [Up](../../Home.md) | [Next](profile.md)

# misc

Source: `src/util/misc.c`

## Data

### struct SortItem

```c
struct SortItem
```

No docblock yet.

## Functions

### vafmt

```c
char *vafmt(char *fmt, ...);
```

Formats a message with printf rules into one shared buffer. Quirk: the result is overwritten by the next call and holds at most 1024 characters.

Parameters:

- `fmt`: Format string, followed by the format arguments.

Returns: The shared buffer.

### PowerOf2

```c
int PowerOf2(int n);
```

Gets the exponent of the smallest power of two that holds a value.

Parameters:

- `n`: Value to fit.

Returns: The exponent.

### bubbleSort

```c
void bubbleSort(SortItem *items, SortItem **out, int n);
```

Sorts items by key from highest to lowest. Writes pointers to the items and leaves the items in place.

Parameters:

- `items`: Items to sort.
- `out`: Receives pointers to the items in order.
- `n`: Number of items.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
