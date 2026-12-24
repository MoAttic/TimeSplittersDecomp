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

Steps the 64 bit random generator and returns the new value.

Behavior:

- Updates newrndseedval with a shift and xor step, written in inline assembly, without counting the call.

Returns: The low 32 bits of the new state.

### newrnd

```c
unsigned int newrnd(void);
```

Draws the next random number and counts the draw.

Behavior:

- Adds 1 to rndcount and calls newrnd2.

Returns: A 32 bit value.

### newrndseed

```c
void newrndseed(unsigned int seed);
```

Seeds the random generator.

Behavior:

- Zeroes rndcount and sets the state to seed + 1.

Parameters:

- `seed`: Seed value.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
