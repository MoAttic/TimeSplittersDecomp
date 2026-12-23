#include "../../include/rtc.h"
extern int sceCdReadClock(unsigned char *clock);
extern void sceScfGetLocalTimefromRTC(unsigned char *clock);
#include "../../include/sprintf.h"

/**
 * Converts a two digit BCD byte to an integer.
 *
 * @param n BCD value.
 * @return The integer.
 */
int bcd2int(int n)
{
	return (n >> 4) * 10 + (n & 15);
}

/**
 * Converts an integer below 100 to a two digit BCD byte.
 *
 * @param n Integer value.
 * @return The BCD value.
 */
int int2bcd(int n)
{
	int q = n / 10;

	return (q << 4) + (n - q * 10);
}

/**
 * Converts a BCD clock record to a count of seconds.
 *
 * @param c Clock record from the console.
 * @return The time in seconds.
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
 * Converts a count of seconds to a BCD clock record.
 *
 * @param c Receives the clock record.
 * @param t Time in seconds.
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
 * Reads the console clock and splits it into hours, minutes and seconds.
 *
 * @param h Receives the hours.
 * @param m Receives the minutes.
 * @param s Receives the seconds.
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
 * Calls the system call that reads the console OSD settings.
 *
 * @param param Receives the setting bytes.
 * @param size The number of bytes to read.
 * @param offset The offset of the first setting byte.
 */
void getOsdConfigParam2(unsigned char *param, int size, int offset)
{
	__asm__ volatile("li $3,111\n\tsyscall");
}
#endif

/**
 * Reads the console clock.
 *
 * @return The time in seconds.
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
 * Formats a time as text in a shared buffer.
 *
 * @param t Time in seconds.
 * @return The text buffer.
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
