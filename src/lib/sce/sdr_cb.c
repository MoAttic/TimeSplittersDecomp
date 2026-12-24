#include "../../../include/sdr_cb.h"
#include "../../../include/sce_sif.h"
#include "../../../include/eecdvd.h"
#include "../../../include/libc_stdio.h"

/**
 * Parameter block for CreateThread.
 * @behavior Only entry, stack, size, gpReg and priority are set before the
 * call.
 */
struct thread_params {
	int status; /**< thread state. */
	void (*entry)(void); /**< thread entry point. */
	void *stack; /**< stack base. */
	int size; /**< stack bytes. */
	void *gpReg; /**< global pointer of the thread. */
	int priority; /**< initial priority. */
	int current_priority; /**< current priority. */
	unsigned int attr; /**< attributes. */
	unsigned int option; /**< user option; reused here to hold the thread id. */
};
#include "../../../include/sdr_main.h"

void (*_sce_sdr_gDMA0CB)(void) __attribute__((section(".data"))) = 0;
void (*_sce_sdr_gDMA1CB)(void) __attribute__((section(".data"))) = 0;
void (*_sce_sdr_gIRQCB)(void) __attribute__((section(".data"))) = 0;
void (*_sce_sdr_transIntr0Hdr)(int, void *) __attribute__((section(".data"))) = 0;
void (*_sce_sdr_transIntr1Hdr)(int, void *) __attribute__((section(".data"))) = 0;
void (*_sce_sdr_spu2IntrHdr)(int, void *) __attribute__((section(".data"))) = 0;
void *_sce_sdr_transIntr0Arg __attribute__((section(".data"))) = 0;
void *_sce_sdr_transIntr1Arg __attribute__((section(".data"))) = 0;
void *_sce_sdr_spu2IntrArg __attribute__((section(".data"))) = 0;


/**
 * Starts the thread that runs EE sound callbacks.
 * @behavior Clears all callback pointers and arguments, sends blocking command
 * 0xe620 to the sound driver, then creates and starts _sdrCBThread on a static
 * 4096-byte stack.
 * @param priority thread priority.
 * @return the thread id, or -1 after printing an error if it cannot start.
 * @hazard sceSdRemoteInit SHOULD have bound the driver first. A second call
 * reuses the same stack.
 */
int sceSdRemoteCallbackInit(int priority)
{
	static char stack[4096] __attribute__((section(".bss"))) = {0};
	struct thread_params params;

	_sce_sdr_gDMA0CB = 0;
	_sce_sdr_gDMA1CB = 0;
	_sce_sdr_gIRQCB = 0;
	_sce_sdr_transIntr0Hdr = 0;
	_sce_sdr_transIntr1Hdr = 0;
	_sce_sdr_spu2IntrHdr = 0;
	_sce_sdr_transIntr0Arg = 0;
	_sce_sdr_transIntr1Arg = 0;
	_sce_sdr_spu2IntrArg = 0;
	sceSdRemote(1, 0xe620);
	params.entry = _sdrCBThread;
	params.stack = stack;
	params.size = 4096;
	params.priority = priority;
	params.gpReg = _gp;
	params.option = CreateThread(&params);
	if (StartThread(params.option, 0) < 0) {
		printf(sdThreadError);
		return -1;
	}
	return params.option;
}

#include "../../../include/sifrpc.h"

static char threadStack[256] __attribute__((section(".bss"))) = {0};
int gEECBData[16] __attribute__((section(".bss"))) = {0};

/**
 * Thread that serves callback requests from the IOP sound driver.
 * @behavior Initialises RPC, registers _sdrCB as server 0x80000704 with
 * gEECBData as its argument buffer and runs the RPC loop. Never returns.
 */
void _sdrCBThread(void)
{
	int queue[8];
	int server[20];

	sceSifInitRpc(0);
	sceSifSetRpcQueue(queue, GetThreadId());
	sceSifRegisterRpc(server, 0x80000704, _sdrCB, gEECBData, 0, 0, queue);
	sceSifRpcLoop(queue);
}

#ifdef VERSION_US_1_1
/* This release places the callback table in the startup object, just
 * after the thread error string. Omit the duplicate local table. */
__asm__(".pushsection .rodata,\"e\"\n.popsection\n"
	".macro lui reg,hi\n.purgem lui\nlui \\reg,%hi(sdThreadError+48)\n"
	".macro addiu d,b,lo\n.purgem addiu\naddiu \\d,\\b,%lo(sdThreadError+48)\n.endm\n.endm");
#else
const char sdThreadError[48] = "Can't start thread for streaming.\n";
#endif

/**
 * RPC handler that forwards a sound event to the registered EE callback.
 * @behavior Event 1 and 2 run the DMA channel 0 and 1 callbacks, 3 the IRQ
 * callback, 11 and 12 the transfer handlers of channel 0 and 1, and 13 the
 * SPU2 handler with data word 1. A null callback or unknown event does
 * nothing. Callbacks run on the callback thread.
 * @param function RPC function number, unused.
 * @param data words; word 0 is the event code.
 * @param size argument bytes, unused.
 * @return always null, so no result data is sent back.
 */
void *_sdrCB(int function, void *data, int size)
{
	int *event = data;

	switch (event[0]) {
	case 1:
		if (_sce_sdr_gDMA0CB)
			_sce_sdr_gDMA0CB();
		break;
	case 2:
		if (_sce_sdr_gDMA1CB)
			_sce_sdr_gDMA1CB();
		break;
	case 3:
		if (_sce_sdr_gIRQCB)
			_sce_sdr_gIRQCB();
		break;
	case 11:
		if (_sce_sdr_transIntr0Hdr)
			_sce_sdr_transIntr0Hdr(0, _sce_sdr_transIntr0Arg);
		break;
	case 12:
		if (_sce_sdr_transIntr1Hdr)
			_sce_sdr_transIntr1Hdr(1, _sce_sdr_transIntr1Arg);
		break;
	case 13:
		if (_sce_sdr_spu2IntrHdr)
			_sce_sdr_spu2IntrHdr(event[1], _sce_sdr_spu2IntrArg);
		break;
	}
	return 0;
}

#ifdef VERSION_US_2_0
const char callbackText[40] __attribute__((aligned(8))) = "sceCdCbfunc= %d sceCdCbfunc_num= %d\n";
#endif
