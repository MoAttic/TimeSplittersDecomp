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

Converts a two digit BCD byte to binary.

Behavior:

- Returns ten times the high nibble plus the low nibble. No side effects.

Parameters:

- `n`: BCD byte, 0x00 through 0x99.

Returns: The value, 0 through 99.

### int2bcd

```c
int int2bcd(int n);
```

Converts a binary value to a two digit BCD byte.

Behavior:

- Puts the tens digit in the high nibble and the units in the low one. No side effects.

Parameters:

- `n`: Value, 0 through 99.

Returns: The BCD byte.

### clock2u32

```c
unsigned int clock2u32(unsigned char *c);
```

Packs a console clock record into one count of seconds that sorts by date.

Behavior:

- Weighs each BCD field, counting every month as 31 days and every year as 12 months. No side effects.

Parameters:

- `c`: 8 byte sceCdCLOCK record: second in c[1], minute c[2], hour c[3], day c[5], month c[6], year c[7].

Returns: The packed time in seconds.

### u322clock

```c
void u322clock(unsigned char *c, unsigned int t);
```

Original bug: Days and months count from 1 but unpack by plain remainder, so a day of 31 comes back as day 0 of the next month, and a month of 12 as month 0 of the next year.

Unpacks a packed time into the BCD fields of a clock record.

Behavior:

- Writes c[1], c[2], c[3], c[5], c[6] and c[7], and leaves c[0] and c[4] as they were.

Parameters:

- `c`: Receives the 8 byte clock record.
- `t`: Packed time as clock2u32 makes it.

### getHoursMinutesSeconds

```c
void getHoursMinutesSeconds(int *h, int *m, int *s);
```

Reads the time of day from the console clock.

Behavior:

- Calls sceCdReadClock and converts the BCD fields, with no time zone adjustment.

Parameters:

- `h`: Receives the hour, 0 through 23.
- `m`: Receives the minute, 0 through 59.
- `s`: Receives the second, 0 through 59.

Note: All three are 0 when the clock cannot be read.

### getOsdConfigParam2

```c
void getOsdConfigParam2(unsigned char *param, int size, int offset);
```

Reads bytes of the console system settings through the kernel.

Behavior:

- Issues system call 111 with the arguments still in their registers.

Parameters:

- `param`: Receives the setting bytes.
- `size`: Number of bytes to read.
- `offset`: Offset of the first byte in the settings.

### rtcGetTime

```c
unsigned int rtcGetTime(void);
```

Reads the console clock as one packed count of seconds.

Behavior:

- Calls sceCdReadClock and packs the record with clock2u32. Versions other than us-1.1 first convert it to local time.

Returns: The packed time, or 0xffffffff when the clock cannot be read.

### rtcFormatTime

```c
char *rtcFormatTime(unsigned int t);
```

Formats a packed time as "dd/mm/yy hh:mm:ss" text.

Behavior:

- Unpacks t and overwrites the shared text buffer.

Parameters:

- `t`: Packed time from rtcGetTime, or 0xffffffff.

Returns: The shared buffer, holding "Invalid" for 0xffffffff. It is valid until the next call.

---

## Related

- Uses: [libscf](../../include/libscf.md)
- Used By: none
- Related Blobs: none
