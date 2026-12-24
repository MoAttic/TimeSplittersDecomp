#include "../../../include/intr.h"
#include "include/syscall.h"

/**
 * Disables one interrupt controller channel.
 *
 * @behavior MUST call _DisableIntc with interrupts off, issue a memory sync, then restore the
 *   interrupt state.
 * @param channel interrupt cause number
 * @return the kernel result
 */
int DisableIntc(int channel)
{
	int enabled = suspendInterrupts();
	int result = _DisableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

/**
 * Enables one interrupt controller channel.
 *
 * @behavior MUST call _EnableIntc with interrupts off, issue a memory sync, then restore the
 *   interrupt state.
 * @param channel interrupt cause number
 * @return the kernel result
 */
int EnableIntc(int channel)
{
	int enabled = suspendInterrupts();
	int result = _EnableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

/**
 * Disables the interrupt of one DMA channel.
 *
 * @behavior MUST call _DisableDmac with interrupts off, issue a memory sync, then restore the
 *   interrupt state.
 * @param channel DMA channel number
 * @return the kernel result
 */
int DisableDmac(int channel)
{
	int enabled = suspendInterrupts();
	int result = _DisableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

/**
 * Enables the interrupt of one DMA channel.
 *
 * @behavior MUST call _EnableDmac with interrupts off, issue a memory sync, then restore the
 *   interrupt state.
 * @param channel DMA channel number
 * @return the kernel result
 */
int EnableDmac(int channel)
{
	int enabled = suspendInterrupts();
	int result = _EnableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

/**
 * Schedules a one time alarm callback.
 *
 * @behavior MUST call _SetAlarm with interrupts off, issue a memory sync, then restore the
 *   interrupt state.
 * @param ticks delay in kernel alarm ticks
 * @param handler function the kernel calls when the alarm expires
 * @param arg value passed to the handler
 * @return the alarm id or a negative kernel error
 */
int SetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg)
{
	int enabled = suspendInterrupts();
	int result = _SetAlarm(ticks, handler, arg);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

/**
 * Cancels a pending alarm.
 *
 * @behavior MUST call _ReleaseAlarm with interrupts off, issue a memory sync, then restore the
 *   interrupt state.
 * @param id alarm id returned by SetAlarm
 * @return the kernel result
 */
int ReleaseAlarm(int id)
{
	int enabled = suspendInterrupts();
	int result = _ReleaseAlarm(id);

	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(enabled);
	return result;
}

/**
 * Enables an interrupt controller channel from interrupt context.
 *
 * @behavior MUST call _iEnableIntc and issue a memory sync.
 * @param channel interrupt cause number
 * @return the kernel result
 */
int iEnableIntc(int channel)
{
	int result = _iEnableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

/**
 * Disables an interrupt controller channel from interrupt context.
 *
 * @behavior MUST call _iDisableIntc and issue a memory sync.
 * @param channel interrupt cause number
 * @return the kernel result
 */
int iDisableIntc(int channel)
{
	int result = _iDisableIntc(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

/**
 * Enables a DMA channel interrupt from interrupt context.
 *
 * @behavior MUST call _iEnableDmac and issue a memory sync.
 * @param channel DMA channel number
 * @return the kernel result
 */
int iEnableDmac(int channel)
{
	int result = _iEnableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

/**
 * Disables a DMA channel interrupt from interrupt context.
 *
 * @behavior MUST call _iDisableDmac and issue a memory sync.
 * @param channel DMA channel number
 * @return the kernel result
 */
int iDisableDmac(int channel)
{
	int result = _iDisableDmac(channel);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

/**
 * Schedules a one time alarm from interrupt context.
 *
 * @behavior MUST call _iSetAlarm and issue a memory sync.
 * @param ticks delay in kernel alarm ticks
 * @param handler function the kernel calls when the alarm expires
 * @param arg value passed to the handler
 * @return the alarm id or a negative kernel error
 */
int iSetAlarm(unsigned short ticks, void (*handler)(int, unsigned short, void *), void *arg)
{
	int result = _iSetAlarm(ticks, handler, arg);

	__asm__ volatile("sync" ::: "memory");
	return result;
}

/**
 * Cancels a pending alarm from interrupt context.
 *
 * @behavior MUST call _iReleaseAlarm and issue a memory sync.
 * @param id alarm id returned by iSetAlarm
 * @return the kernel result
 */
int iReleaseAlarm(int id)
{
	int result = _iReleaseAlarm(id);

	__asm__ volatile("sync" ::: "memory");
	return result;
}
