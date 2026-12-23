#ifndef RTC_H
#define RTC_H

extern char rtcTimeText[];

int bcd2int(int n);
int int2bcd(int n);
unsigned int clock2u32(unsigned char *c);
void u322clock(unsigned char *c, unsigned int t);
void getHoursMinutesSeconds(int *h, int *m, int *s);
#ifndef VERSION_US_1_1
void getOsdConfigParam2(unsigned char *param, int size, int offset);
#endif
char *rtcFormatTime(unsigned int t);

#endif
