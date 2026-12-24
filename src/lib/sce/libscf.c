#include "../../../include/libscf.h"
#include "../../../include/filestub.h"
#include "../../../include/libc_stdio.h"
#include "../../../include/rtc.h"

struct clock_data {
	unsigned char status, second, minute, hour, reserved, day, month, year;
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

int IsT10K(void)
{
	if (!gRomName[0])
		GetRomName();
	return gRomName[4] == 'T';
}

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

void sceScfSetT10kConfig(const struct config *config)
{
	gConfig = *config;
}

int sceScfGetAspect(void)
{
	unsigned int param;

	if (IsT10K())
		return gConfig.aspect;
	GetOsdConfigParam(&param);
	return (param >> 1) & 3;
}

int sceScfGetSpdif(void)
{
	unsigned int param;

	if (IsT10K())
		return gConfig.spdif;
	GetOsdConfigParam(&param);
	return param & 1;
}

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

int sceScfGetDateNotation(void)
{
	unsigned int param;
	unsigned int extra;
	register unsigned int bits __asm__("$3");
	int value;

	if (IsT10K())
		value = gConfig.date_format;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			value = 0;
		else {
			getOsdConfigParam2((unsigned char *)&extra, 1, 1);
			bits = *(unsigned char *)&extra;
			__asm__("" : "+r"(bits));
			value = bits >> 6;
			printf(dateNotationFormat, value);
		}
	}
	return value;
}

int sceScfGetSummerTime(void)
{
	unsigned int param;
	unsigned int extra;
	register unsigned int bits __asm__("$3");
	int value;

	if (IsT10K())
		value = gConfig.summer;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			value = 0;
		else {
			getOsdConfigParam2((unsigned char *)&extra, 1, 1);
			bits = *(unsigned char *)&extra;
			__asm__("" : "+r"(bits));
			value = (bits >> 4) & 1;
			printf(summerTimeFormat, value);
		}
	}
	return value;
}

int sceScfGetTimeNotation(void)
{
	unsigned int param;
	unsigned int extra;
	register unsigned int bits __asm__("$3");
	int value;

	if (IsT10K())
		value = gConfig.time_format;
	else {
		GetOsdConfigParam(&param);
		if (!((param >> 13) & 7))
			value = 0;
		else {
			getOsdConfigParam2((unsigned char *)&extra, 1, 1);
			bits = *(unsigned char *)&extra;
			__asm__("" : "+r"(bits));
			value = (bits >> 5) & 1;
			printf(timeNotationFormat, value);
		}
	}
	return value;
}

unsigned char tobcd(unsigned char value)
{
	if (value >= 100)
		__assert(scfFile, 283, decimalCheck);
	return value + value / 10U * 6;
}

unsigned char frombcd(unsigned char value)
{
	int correction;

	if (value >= 0x9a)
		__assert(scfFile, 296, bcdCheck);
	__asm__("mult %1,%2" : "=l"(correction) : "r"(value >> 4), "r"(6) : "hi");
	return value - correction;
}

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

void adddate(struct clock_data *clock)
{
	char days[12];

	__builtin_memcpy(days, monthLengths, sizeof(days));
	if (!clock)
		__assert(scfFile, 338, clockCheck);
	clock->day++;
	if (!(clock->year & 3))
		days[1] = 29;
	if (clock->day > days[clock->month - 1]) {
		clock->day = 1;
		if (++clock->month == 13) {
			__asm__ volatile("" ::: "memory");
			if (clock->year == 99)
				clock->year = 0;
			else
				clock->year++;
			clock->month = 1;
		}
	}
}

void subdate(struct clock_data *clock)
{
	char days[12];

	__builtin_memcpy(days, monthLengths, sizeof(days));
	if (!clock)
		__assert(scfFile, 362, clockCheck);
	clock->day--;
	if (!(clock->year & 3))
		days[1] = 29;
	if (!clock->day) {
		if (!--clock->month) {
			__asm__ volatile("" ::: "memory");
			if (!clock->year)
				clock->year = 99;
			else
				clock->year--;
			clock->month = 12;
		}
		clock->day = days[clock->month - 1];
	}
}

void addhour(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 387, clockCheck);
	if (++clock->hour == 24) {
		clock->hour = 0;
		adddate(clock);
	}
}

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

void AdjustTime(struct clock_data *clock, int minutes)
{
	if (!clock)
		__assert(scfFile, 418, clockCheck);
	if (minutes < -1440 || minutes > 1440)
		__assert(scfFile, 419, minuteCheck);
	convertfrombcd(clock);
	__asm__("addu %0,%1,%0" : "+r"(minutes) : "r"(clock->minute));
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

void sceScfGetGMTfromRTC(struct clock_data *clock)
{
	if (!clock)
		__assert(scfFile, 446, clockCheck);
	AdjustTime(clock, -540);
}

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
