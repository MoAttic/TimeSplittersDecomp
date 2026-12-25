#include "../../../include/libscf.h"
#include "../../../include/filestub.h"
#include "../../../include/libc_stdio.h"

/**
 * Reads bytes of the console system settings through the kernel.
 *
 * @behavior MUST copy size bytes, starting at offset, into param.
 * @param param receives the setting bytes
 * @param size number of bytes to read
 * @param offset offset of the first byte in the settings
 * @return the value the kernel leaves in the result register, which this file does not read
 */
int getOsdConfigParam2(unsigned char *param, int size, int offset);

/**
 * Real time clock reading.
 *
 * @behavior Fields hold BCD outside the date arithmetic helpers, which need binary.
 */
struct clock_data {
	/** Clock status. */
	unsigned char status;
	/** Seconds. */
	unsigned char second;
	/** Minutes. */
	unsigned char minute;
	/** Hours, 0 to 23. */
	unsigned char hour;
	/** Not used by this file. */
	unsigned char reserved;
	/** Day of month from 1. */
	unsigned char day;
	/** Month, 1 to 12. */
	unsigned char month;
	/** Years after 2000. */
	unsigned char year;
};

#include "../../../include/assert.h"

#define RODATA_STRING __attribute__((section(".rodata"), aligned(8)))

const char scfStrings[] RODATA_STRING = "rom0:ROMVER";
const char openError[] RODATA_STRING = "Can't open rom0:ROMVER\n";
const char readError[] RODATA_STRING = "Can't read rom error\n";
static const char timeZoneFormat[] RODATA_STRING = "Timezone=%d\n";
static const char dateNotationFormat[] RODATA_STRING = "DateNotation=%d\n";
static const char summerTimeFormat[] RODATA_STRING = "SummerTime=%d\n";
static const char timeNotationFormat[] RODATA_STRING = "TimeNotation=%d\n";
const char scfFile[] RODATA_STRING = "libscf.c";
const char decimalCheck[] RODATA_STRING = "c <=99";
const char bcdCheck[] RODATA_STRING = "c <= 0x99";
const char clockCheck[] RODATA_STRING = "prtc != NULL";

/* The library stamp has no terminator. */
static char __ps2_libinfo__[16] __attribute__((section(".data"))) = "PsIIlibscf  2000";
struct config gConfig __attribute__((section(".data"))) = { 540 };
char gRomName[16] __attribute__((section(".data"))) = {0};

/**
 * Reads and caches the ROM version text.
 *
 * @behavior MUST read 14 bytes of rom0:ROMVER only while the cache is empty.
 * @return the cached text
 * @note Open and read errors are printed and otherwise ignored.
 */
char *GetRomName(void)
{
	int fd;

	if (!gRomName[0]) {
		fd = sceOpen(scfStrings, 1);
		if (fd == -1)
			printf(openError);
		if (sceRead(fd, gRomName, 14) == -1)
			printf(readError);
		sceClose(fd);
	}
	return gRomName;
}

/**
 * Tests for a development tool console.
 *
 * @behavior MUST check the fifth ROM version character for T.
 * @return 1 on a T10000, else 0
 */
int IsT10K(void)
{
	if (!gRomName[0])
		GetRomName();
	return gRomName[4] == 'T';
}

/**
 * Reads the system language.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameter word.
 * @return the language code
 */
int sceScfGetLanguage(void)
{
	unsigned int param;
	int language;

	GetOsdConfigParam(&param);
	if (IsT10K())
		language = gConfig.language;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			language = (param >> 4) & 1;
		else
			language = (param >> 16) & 31;
	}
	return language;
}

/**
 * Replaces the settings used on a development tool.
 *
 * @behavior MUST copy the whole record.
 * @param config settings to store
 */
void sceScfSetT10kConfig(const struct config *config)
{
	gConfig = *config;
}

/**
 * Reads the screen aspect setting.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameters.
 * @return the aspect code, 0 to 3 from the OSD
 */
int sceScfGetAspect(void)
{
	unsigned int param;

	if (IsT10K())
		return gConfig.aspect;
	GetOsdConfigParam(&param);
	return (param >> 1) & 3;
}

/**
 * Reads the digital audio output setting.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameters.
 * @return the SPDIF flag
 */
int sceScfGetSpdif(void)
{
	unsigned int param;

	if (IsT10K())
		return gConfig.spdif;
	GetOsdConfigParam(&param);
	return param & 1;
}

/**
 * Reads the time zone offset.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameters. Old parameter
 *   versions MUST give 540.
 * @return minutes east of UTC
 */
int sceScfGetTimeZone(void)
{
	unsigned int param;
	int zone;

	if (IsT10K())
		zone = gConfig.zone;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			zone = 540;
		else {
			zone = (int)param >> 21;
			printf(timeZoneFormat, zone);
		}
	}
	return zone;
}

/**
 * Reads the date layout setting.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameters. Old parameter
 *   versions MUST give 0.
 * @return the date format code, 0 to 3 from the OSD
 */
int sceScfGetDateNotation(void)
{
	unsigned int param;
	unsigned int extra;
	int value;

	if (IsT10K())
		value = gConfig.date_format;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			value = 0;
		else {
			getOsdConfigParam2((unsigned char *)&extra, 1, 1);
			value = *(unsigned char *)&extra >> 6;
			printf(dateNotationFormat, value);
		}
	}
	return value;
}

/**
 * Reads the daylight saving setting.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameters. Old parameter
 *   versions MUST give 0.
 * @return 1 when daylight saving is on, else 0
 */
int sceScfGetSummerTime(void)
{
	unsigned int param;
	unsigned int extra;
	int value;

	if (IsT10K())
		value = gConfig.summer;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			value = 0;
		else {
			getOsdConfigParam2((unsigned char *)&extra, 1, 1);
			value = (*(unsigned char *)&extra >> 4) & 1;
			printf(summerTimeFormat, value);
		}
	}
	return value;
}

/**
 * Reads the clock layout setting.
 *
 * @behavior MUST use the stored settings on a T10000, else the OSD parameters. Old parameter
 *   versions MUST give 0.
 * @return the time format bit
 */
int sceScfGetTimeNotation(void)
{
	unsigned int param;
	unsigned int extra;
	int value;

	if (IsT10K())
		value = gConfig.time_format;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			value = 0;
		else {
			getOsdConfigParam2((unsigned char *)&extra, 1, 1);
			value = (*(unsigned char *)&extra >> 5) & 1;
			printf(timeNotationFormat, value);
		}
	}
	return value;
}

/**
 * Converts a binary value to packed BCD.
 *
 * @behavior MUST assert that value is at most 99.
 * @param value 0 to 99
 * @return the BCD byte
 */
unsigned char tobcd(unsigned char value)
{
	if (value >= 100)
		__assert(scfFile, 283, decimalCheck);
	return value + value / 10U * 6;
}

/**
 * Converts packed BCD to binary.
 *
 * @behavior MUST assert that value is at most 0x99.
 * @param value BCD byte, 0x00 to 0x99
 * @return the binary value
 */
unsigned char frombcd(unsigned char value)
{
	unsigned char correction;

	if (value >= 0x9a)
		__assert(scfFile, 296, bcdCheck);
	correction = (value >> 4) * 6;
	return value - correction;
}

/**
 * Turns every date and time field of a clock into binary.
 *
 * @behavior MUST convert year through second.
 * @param clock clock to change in place, MUST NOT be NULL
 */
void convertfrombcd(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 308, clockCheck);
	clock->year = frombcd(clock->year);
	clock->month = frombcd(clock->month);
	clock->day = frombcd(clock->day);
	clock->hour = frombcd(clock->hour);
	clock->minute = frombcd(clock->minute);
	clock->second = frombcd(clock->second);
}

/**
 * Turns every date and time field of a clock into BCD.
 *
 * @behavior MUST convert year through second.
 * @param clock clock to change in place, MUST NOT be NULL
 */
void converttobcd(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 323, clockCheck);
	clock->year = tobcd(clock->year);
	clock->month = tobcd(clock->month);
	clock->day = tobcd(clock->day);
	clock->hour = tobcd(clock->hour);
	clock->minute = tobcd(clock->minute);
	clock->second = tobcd(clock->second);
}

/**
 * Advances a clock by one day.
 *
 * @behavior MUST carry into month and year, treating every fourth year as leap and wrapping
 *   year 99 to 0.
 * @param clock clock with binary fields, MUST NOT be NULL
 */
void adddate(struct clock_data *clock)
{
	char days[12];

	__builtin_memcpy(days, monthLengths, sizeof(days));
	if (!clock)
		__assert(scfFile, 338, clockCheck);
	clock->day++;
	if (clock->year % 4 == 0)
		days[1] = 29;
	if (clock->day > days[clock->month - 1]) {
		clock->day = 1;
		if (++clock->month == 13) {
			if (clock->year == 99)
				clock->year = 0;
			else
				clock->year++;
			clock->month = 1;
		}
	}
}

/**
 * Moves a clock back by one day.
 *
 * @behavior MUST borrow from month and year, treating every fourth year as leap and wrapping
 *   year 0 to 99.
 * @param clock clock with binary fields, MUST NOT be NULL
 */
void subdate(struct clock_data *clock)
{
	char days[12];

	__builtin_memcpy(days, monthLengths, sizeof(days));
	if (!clock)
		__assert(scfFile, 362, clockCheck);
	clock->day--;
	if (clock->year % 4 == 0)
		days[1] = 29;
	if (!clock->day) {
		if (!--clock->month) {
			if (!clock->year)
				clock->year = 99;
			else
				clock->year--;
			clock->month = 12;
		}
		clock->day = days[clock->month - 1];
	}
}

/**
 * Advances a clock by one hour.
 *
 * @behavior MUST call adddate when the hour wraps.
 * @param clock clock with binary fields, MUST NOT be NULL
 */
void addhour(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 387, clockCheck);
	if (++clock->hour == 24) {
		clock->hour = 0;
		adddate(clock);
	}
}

/**
 * Moves a clock back by one hour.
 *
 * @behavior MUST call subdate when the hour wraps.
 * @param clock clock with binary fields, MUST NOT be NULL
 */
void subhour(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 400, clockCheck);
	if (!clock->hour) {
		clock->hour = 23;
		subdate(clock);
	} else
		clock->hour--;
}

/**
 * Shifts a BCD clock by a signed number of minutes.
 *
 * @behavior MUST assert the range and keep the result in BCD.
 * @param clock clock with BCD fields, MUST NOT be NULL
 * @param minutes offset from -1440 to 1440
 * @bug A forward shift can leave 60 in the minute field.
 */
void AdjustTime(struct clock_data *clock, int minutes)
{
	int total;

	if (!clock)
		__assert(scfFile, 418, clockCheck);
	if (minutes < -1440 || minutes > 1440)
		__assert(scfFile, 419, minuteCheck);
	convertfrombcd(clock);
	total = clock->minute;
	total += minutes;
	minutes = total;
	/* The original leaves exactly 60 minutes in the minute field. */
	if (minutes >= 0) {
		while (minutes > 60) {
			minutes -= 60;
			addhour(clock);
		}
	} else {
		while (minutes < 0) {
			minutes += 60;
			subhour(clock);
		}
	}
	clock->minute = minutes;
	converttobcd(clock);
}

/**
 * Converts a real time clock reading to GMT.
 *
 * @behavior MUST subtract 540 minutes, the offset of the clock.
 * @param clock BCD clock reading, changed in place
 */
void sceScfGetGMTfromRTC(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 446, clockCheck);
	AdjustTime(clock, -540);
}

/**
 * Converts a real time clock reading to local time.
 *
 * @behavior MUST apply the configured time zone and daylight saving relative to the 540 minute
 *   clock offset.
 * @param clock BCD clock reading, changed in place
 */
void sceScfGetLocalTimefromRTC(struct clock_data *clock)
{
	int minutes = sceScfGetTimeZone();
	int offset = sceScfGetSummerTime() * 60 - 540;

	minutes += offset;

	if (!clock)
		__assert(scfFile, 457, clockCheck);
	AdjustTime(clock, minutes);
}

/* Defined after their users so the month copy assumes no alignment. */
const char monthLengths[12] RODATA_STRING = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
const char minuteCheck[] RODATA_STRING = "-60*24<=diff && diff <= 60*24";
