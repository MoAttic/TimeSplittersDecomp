#include "../../../include/intr.h"
#include "include/syscall.h"

extern int _DisableIntc(int channel);
extern int _EnableIntc(int channel);
extern int _DisableDmac(int channel);
extern int _EnableDmac(int channel);
extern int _SetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg);
extern int _ReleaseAlarm(int id);
extern int _iEnableIntc(int channel);
extern int _iDisableIntc(int channel);
extern int _iEnableDmac(int channel);
extern int _iDisableDmac(int channel);
extern int _iSetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg);
extern int _iReleaseAlarm(int id);

int DisableIntc(int channel)
{
	int enabled = suspendInterrupts();
	int result = _DisableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

int EnableIntc(int channel)
{
	int enabled = suspendInterrupts();
	int result = _EnableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

int DisableDmac(int channel)
{
	int enabled = suspendInterrupts();
	int result = _DisableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

int EnableDmac(int channel)
{
	int enabled = suspendInterrupts();
	int result = _EnableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

int SetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg)
{
	int enabled = suspendInterrupts();
	int result = _SetAlarm(ticks, handler, arg);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

int ReleaseAlarm(int id)
{
	int enabled = suspendInterrupts();
	int result = _ReleaseAlarm(id);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

int iEnableIntc(int channel)
{
	int result = _iEnableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

int iDisableIntc(int channel)
{
	int result = _iDisableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

int iEnableDmac(int channel)
{
	int result = _iEnableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

int iDisableDmac(int channel)
{
	int result = _iDisableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

int iSetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg)
{
	int result = _iSetAlarm(ticks, handler, arg);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

int iReleaseAlarm(int id)
{
	int result = _iReleaseAlarm(id);

	__asm__ volatile("sync" ::: "memory");
	return result;
}
