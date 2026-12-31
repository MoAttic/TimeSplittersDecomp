#include "../../include/rtc.h"
#include "../../include/eecdvd.h"
#include "../../include/libscf.h"
#include "../../include/sprintf.h"

/**
 * Converts a two digit BCD byte to binary.
 *
 * @behavior Returns ten times the high nibble plus the low nibble. No side effects.
 * @param n BCD byte, 0x00 through 0x99.
 * @return The value, 0 through 99.
 */
int bcd2int(int n)
{
	return (n >> 4) * 10 + (n & 15);
}

/**
 * Converts a binary value to a two digit BCD byte.
 *
 * @behavior Puts the tens digit in the high nibble and the units in the low one. No side effects.
 * @param n Value, 0 through 99.
 * @return The BCD byte.
 */
int int2bcd(int n)
{
	int q = n / 10;

	return (q << 4) + (n - q * 10);
}

/**
 * Packs a console clock record into one count of seconds that sorts by date.
 *
 * @behavior Weighs each BCD field, counting every month as 31 days and every year as 12 months.
 *   No side effects.
 * @param c 8 byte sceCdCLOCK record: second in c[1], minute c[2], hour c[3], day c[5], month
 *   c[6], year c[7].
 * @return The packed time in seconds.
 */
unsigned int clock2u32(unsigned char *c)
{
	unsigned int year, month, day, hour, min, sec;

	year = bcd2int(c[7]) * 32140800;
	month = bcd2int(c[6]) * 2678400;
	day = bcd2int(c[5]) * 86400;
	hour = bcd2int(c[3]) * 3600;
	min = bcd2int(c[2]) * 60;
	sec = bcd2int(c[1]);
	return year + month + day + hour + min + sec;
}

/**
 * Unpacks a packed time into the BCD fields of a clock record.
 *
 * @behavior Writes c[1], c[2], c[3], c[5], c[6] and c[7], and leaves c[0] and c[4] as they were.
 * @param c Receives the 8 byte clock record.
 * @param t Packed time as clock2u32 makes it.
 * @bug Days and months count from 1 but unpack by plain remainder, so a day of 31 comes back as
 *   day 0 of the next month, and a month of 12 as month 0 of the next year.
 */
void u322clock(unsigned char *c, unsigned int t)
{
	unsigned int a, b, d, e, f;

	a = t / 60;
	c[1] = int2bcd(t - a * 60);
	b = a / 60;
	c[2] = int2bcd(a - b * 60);
	d = b / 24;
	c[3] = int2bcd(b - d * 24);
	e = d / 31;
	c[5] = int2bcd(d - e * 31);
	f = e / 12;
	c[6] = int2bcd(e - f * 12);
	c[7] = int2bcd(f);
}

/**
 * Reads the time of day from the console clock.
 *
 * @behavior Calls sceCdReadClock and converts the BCD fields, with no time zone adjustment.
 * @param h Receives the hour, 0 through 23.
 * @param m Receives the minute, 0 through 59.
 * @param s Receives the second, 0 through 59.
 * @note All three are 0 when the clock cannot be read.
 */
void getHoursMinutesSeconds(int *h, int *m, int *s)
{
	unsigned char c[8];

	*h = 0;
	*m = 0;
	*s = 0;
	if (sceCdReadClock(c)) {
		*h = bcd2int(c[3]) % 24;
		*m = bcd2int(c[2]) % 60;
		*s = bcd2int(c[1]) % 60;
	}
}

#ifndef VERSION_US_1_1
/**
 * Reads bytes of the console system settings through the kernel.
 *
 * @behavior Issues system call 111 with the arguments still in their registers.
 * @param param Receives the setting bytes.
 * @param size Number of bytes to read.
 * @param offset Offset of the first byte in the settings.
 */
void getOsdConfigParam2(unsigned char *param, int size, int offset)
{
	/* Hand-written assembly: system call 111 takes its number in $3 and the arguments where they arrived. */
	__asm__ volatile("li $3,111\n\tsyscall");
}
#endif

/**
 * Reads the console clock as one packed count of seconds.
 *
 * @behavior Calls sceCdReadClock and packs the record with clock2u32. Versions other than us-1.1
 *   first convert it to local time.
 * @return The packed time, or 0xffffffff when the clock cannot be read.
 */
unsigned int rtcGetTime(void)
{
	unsigned char c[8];

	if (sceCdReadClock(c)) {
#ifndef VERSION_US_1_1
		sceScfGetLocalTimefromRTC(c);
#endif
		return clock2u32(c);
	}
	return 0xffffffff;
}

#ifdef VERSION_US_2_0
static char *rettime = "xx/xx/xx xx:xx:xx";
#else
static char *rettime = rtcTimeText;


#endif


/**
 * Formats a packed time as "dd/mm/yy hh:mm:ss" text.
 *
 * @behavior Unpacks t and overwrites the shared text buffer.
 * @param t Packed time from rtcGetTime, or 0xffffffff.
 * @return The shared buffer, holding "Invalid" for 0xffffffff. It is valid until the next call.
 */
char *rtcFormatTime(unsigned int t)
{
	unsigned char c[8];

	if (t != 0xffffffff) {
		u322clock(c, t);
		sprintf(rettime, "%02x/%02x/%02x %02x:%02x:%02x", c[5], c[6], c[7], c[3], c[2], c[1]);
	} else {
		sprintf(rettime, "Invalid");
	}
	return rettime;
}

#ifdef VERSION_US_2_0
/* The next-axis table of matrixToQuaternion follows the format string in the program. */
const int matrix_rodata_pad[4] = { 1, 2, 0, 0 };
#endif
