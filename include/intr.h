#ifndef INTR_H
#define INTR_H

int DisableIntc(int channel);
int EnableIntc(int channel);
int DisableDmac(int channel);
int EnableDmac(int channel);
int SetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg);
int ReleaseAlarm(int id);
int iEnableIntc(int channel);
int iDisableIntc(int channel);
int iEnableDmac(int channel);
int iDisableDmac(int channel);
int iSetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg);
int iReleaseAlarm(int id);

#endif
