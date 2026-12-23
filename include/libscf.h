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

struct config {
	short zone;
	unsigned char aspect;
	unsigned char date_format;
	unsigned char language;
	unsigned char spdif;
	unsigned char summer;
	unsigned char time_format;
};

struct config;
extern struct config gConfig __attribute__((section(".data")));

#endif
