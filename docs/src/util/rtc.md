<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rnd.md) | [Up](../../Home.md) | [Next](sceecd.md)

# rtc

Source: `src/util/rtc.c`

## Data

None.

## Functions

### bcd2int

```c
int bcd2int(int n);
```

Converts a two digit BCD byte to an integer.

Parameters:

- `n`: BCD value.

Returns: The integer.

### int2bcd

```c
int int2bcd(int n);
```

Converts an integer below 100 to a two digit BCD byte.

Parameters:

- `n`: Integer value.

Returns: The BCD value.

### clock2u32

```c
unsigned int clock2u32(unsigned char *c);
```

Converts a BCD clock record to a count of seconds.

Parameters:

- `c`: Clock record from the console.

Returns: The time in seconds.

### u322clock

```c
void u322clock(unsigned char *c, unsigned int t);
```

Converts a count of seconds to a BCD clock record.

Parameters:

- `c`: Receives the clock record.
- `t`: Time in seconds.

### getHoursMinutesSeconds

```c
void getHoursMinutesSeconds(int *h, int *m, int *s);
```

Reads the console clock and splits it into hours, minutes and seconds.

Parameters:

- `h`: Receives the hours.
- `m`: Receives the minutes.
- `s`: Receives the seconds.

### getOsdConfigParam2

```c
void getOsdConfigParam2(unsigned char *param, int size, int offset);
```

Calls the system call that reads the console OSD settings.

Parameters:

- `param`: Receives the setting bytes.
- `size`: The number of bytes to read.
- `offset`: The offset of the first setting byte.

### rtcGetTime

```c
unsigned int rtcGetTime(void);
```

Reads the console clock.

Returns: The time in seconds.

### rtcFormatTime

```c
char *rtcFormatTime(unsigned int t);
```

Formats a time as text in a shared buffer.

Parameters:

- `t`: Time in seconds.

Returns: The text buffer.

---

## Related

- Uses: [libscf](../../include/libscf.md)
- Used By: none
- Related Blobs: none
