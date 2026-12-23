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
int _DisableIntc(int channel);
int _EnableIntc(int channel);
int _DisableDmac(int channel);
int _EnableDmac(int channel);
int _SetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg);
int _ReleaseAlarm(int id);
int _iEnableIntc(int channel);
int _iDisableIntc(int channel);
int _iEnableDmac(int channel);
int _iDisableDmac(int channel);
int _iSetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg);
int _iReleaseAlarm(int id);

#endif
