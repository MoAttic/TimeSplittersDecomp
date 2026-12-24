#ifndef LIBSCF_H
#define LIBSCF_H

struct clock_data;
struct config;

char *GetRomName(void);
int IsT10K(void);
int sceScfGetLanguage(void);
void sceScfSetT10kConfig(const struct config *config);
int sceScfGetAspect(void);
int sceScfGetSpdif(void);
int sceScfGetTimeZone(void);
int sceScfGetDateNotation(void);
int sceScfGetSummerTime(void);
int sceScfGetTimeNotation(void);
unsigned char tobcd(unsigned char value);
unsigned char frombcd(unsigned char value);
void convertfrombcd(struct clock_data *clock);
void converttobcd(struct clock_data *clock);
void adddate(struct clock_data *clock);
void subdate(struct clock_data *clock);
void addhour(struct clock_data *clock);
void subhour(struct clock_data *clock);
void AdjustTime(struct clock_data *clock, int minutes);
void sceScfGetGMTfromRTC(struct clock_data *clock);
void sceScfGetLocalTimefromRTC(struct clock_data *clock);
extern char gRomName[16];
void GetOsdConfigParam(unsigned int *param);
extern const char scfStrings[], openError[], readError[];
extern const char clockCheck[], bcdCheck[], minuteCheck[];
extern const char decimalCheck[];
extern const char scfFile[];
extern const char monthLengths[12];

/**
 * System configuration values that a T10K development unit uses in place of the console's OSD settings.
 * @behavior The single instance gConfig is returned by the sceScf getters when the ROM name marks a T10K unit.
 * sceScfSetT10kConfig copies a caller's structure into it; no caller of that function exists in the sources.
 */
struct config {
	/** Time zone offset from GMT in minutes, added when converting the clock to local time. */
	short zone;
	/** Value returned by sceScfGetAspect. */
	unsigned char aspect;
	/** Date notation returned by sceScfGetDateNotation. */
	unsigned char date_format;
	/** Language number returned by sceScfGetLanguage. */
	unsigned char language;
	/** Value returned by sceScfGetSpdif. */
	unsigned char spdif;
	/** Summer time flag; 1 adds 60 minutes to local time. */
	unsigned char summer;
	/** Time notation returned by sceScfGetTimeNotation. */
	unsigned char time_format;
};

struct config;
extern struct config gConfig __attribute__((section(".data")));

#endif
