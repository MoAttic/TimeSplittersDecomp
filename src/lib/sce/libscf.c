#include "../../../include/libscf.h"
struct config {
	short zone;
	unsigned char aspect;
	unsigned char date_format;
	unsigned char language;
	unsigned char spdif;
	unsigned char summer;
	unsigned char time_format;
};

struct clock_data {
	unsigned char status, second, minute, hour, reserved, day, month, year;
};

extern struct config gConfig __attribute__((section(".data")));
extern char gRomName[16];
extern int sceOpen(const char *path, int mode);
extern int sceRead(int fd, void *dest, int size);
extern int sceClose(int fd);
extern void GetOsdConfigParam(unsigned int *param);
extern void GetOsdConfigParam2(unsigned char *param, int size, int offset);
extern int printf(const char *format, ...);
extern void __assert(const char *file, int line, const char *test);
extern const char scfStrings[], openError[], readError[];
extern const char clockCheck[], bcdCheck[], minuteCheck[];
extern const char decimalCheck[];
extern const char scfFile[];
extern void adddate(struct clock_data *clock);
extern void subdate(struct clock_data *clock);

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
			printf(scfStrings + 64, zone);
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
			GetOsdConfigParam2((unsigned char *)&extra, 1, 1);
			bits = *(unsigned char *)&extra;
			__asm__("" : "+r"(bits));
			value = bits >> 6;
			printf(scfStrings + 80, value);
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
			GetOsdConfigParam2((unsigned char *)&extra, 1, 1);
			bits = *(unsigned char *)&extra;
			__asm__("" : "+r"(bits));
			value = (bits >> 4) & 1;
			printf(scfStrings + 104, value);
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
			GetOsdConfigParam2((unsigned char *)&extra, 1, 1);
			bits = *(unsigned char *)&extra;
			__asm__("" : "+r"(bits));
			value = (bits >> 5) & 1;
			printf(scfStrings + 120, value);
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

extern const char monthLengths[12];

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

	__asm__("" : "+r"(offset));
	minutes += offset;

	if (!clock)
		__assert(scfFile, 457, clockCheck);
	AdjustTime(clock, minutes);
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/libscf.c.0/data.s\"");
__asm__(".pushsection .rodata\nscfStrings:\n.popsection");
__asm__(".include \"asm/data/lib/sce/libscf.c.0/rodata.s\"");
__asm__("scfFile = scfStrings + 144");
__asm__("decimalCheck = scfStrings + 160");
__asm__("bcdCheck = scfStrings + 168");
__asm__("clockCheck = scfStrings + 184");
__asm__("minuteCheck = scfStrings + 216");
__asm__("monthLengths = scfStrings + 200");
__asm__("openError = scfStrings + 16");
__asm__("readError = scfStrings + 40");
