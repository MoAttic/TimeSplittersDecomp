<!-- cakeunbake:generated, do not edit by hand -->

[Prev](quaternion.md) | [Up](../../Home.md) | [Next](rtc.md)

# rnd

Source: `src/util/rnd.c`

## Data

None.

## Functions

### newrnd2

```c
unsigned int newrnd2(void);
```

Advances the 64 bit generator and returns the next value. Uses inline assembly for the multiply.

Returns: The next random value.

### newrnd

```c
unsigned int newrnd(void);
```

Gets the next random number and counts the call.

Returns: The next random value.

### newrndseed

```c
void newrndseed(unsigned int seed);
```

Seeds the random generator and resets the call count.

Parameters:

- `seed`: Seed value.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
