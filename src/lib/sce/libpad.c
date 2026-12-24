#include "../../../include/libpad.h"
#include "include/syscall.h"
#include "../../../include/sce_sif.h"
#include "../../../include/fx.h"
#include "../../../include/game_libc.h"
#include "../../../include/libc_stdio.h"

typedef int quad __attribute__((mode(TI)));

/**
 * Controller state that the IOP writes into EE memory by DMA.
 *
 * @behavior Two frames alternate; the one with the higher counter MUST be read.
 */
struct pad_frame {
	/** Controller report. */
	char data[48];
	/** Four bytes of information per actuator. */
	unsigned char actuator[4][4];
	/** Four bytes per actuator combination. */
	unsigned char combination[4][4];
	/** Mode ids the controller offers. */
	unsigned short modes[4];
	/** Frame counter. */
	int frame;
	/** Not read by this file. */
	int find_retries;
	/** Valid byte count of data. */
	int length;
	/** Above 1 once actuator data is usable; 1 hides mode data. */
	unsigned char mode;
	/** Controller id byte, type in the high nibble. */
	unsigned char id;
	/** Not read by this file. */
	unsigned char model;
	/** Cleared when the port opens. */
	unsigned char data_ready;
	/** Entries used in modes. */
	unsigned char mode_count;
	/** Current entry of modes. */
	unsigned char mode_index;
	/** Actuator count. */
	unsigned char actuator_count;
	/** Combination count. */
	unsigned char combination_count;
	/** Not read by this file. */
	char status[4];
	/** Connection state code. */
	unsigned char state;
	/** Request state: 0 complete, 1 failed, 2 busy. */
	unsigned char request;
	/** 1 once the information fields are valid. */
	unsigned char ready;
	/** Not read by this file. */
	unsigned char task;
	/** Not read by this file. */
	unsigned char stat70bit[6];
	/** Not read by this file. */
	unsigned char stat70bit_last[6];
};



/**
 * One SIF DMA request.
 *
 * @behavior Passed to sceSifSetDma.
 */
struct dma_transfer {
	/** EE source address. */
	void *source;
	/** IOP destination address. */
	void *destination;
	/** Byte count. */
	int size;
	/** SIF DMA tag flags. */
	int flags;
};

char padsif[80] __attribute__((section(".bss"))) = {0};
struct pad_data PadData[2][8] __attribute__((section(".bss"))) = {0};
int buffer[32] __attribute__((section(".bss"), aligned(64))) = {0};

#define RODATA_STRING __attribute__((section(".rodata"), aligned(8)))

const char padStrings[] RODATA_STRING = "libpad: sceSifSetDma faild\n";
const char padStructError[] RODATA_STRING = "libpad : tPadDma Structure Invalid\n";
const char versionError[] RODATA_STRING = "libpad: Module version mismatch\n";
const char alignmentError[] RODATA_STRING = "libpad: buffer addr is not 64 byte align. %08x\n";
static const char errorState[] RODATA_STRING = "ERROR";
static const char stableState[] RODATA_STRING = "STABLE";
static const char commandState[] RODATA_STRING = "EXECCMD";
static const char findState[] RODATA_STRING = "FINDCTP1";
static const char emptyState[] RODATA_STRING = "";
static const char disconnectState[] RODATA_STRING = "DISCONNECT";
static const char busyState[] RODATA_STRING = "BUSY";
static const char failedState[] RODATA_STRING = "FAILED";
static const char completeState[] RODATA_STRING = "COMPLETE";

/* The library stamp has no terminator. */
static char __ps2_libinfo__[16] __attribute__((section(".data"))) = "PsIIlibpad  1630";
int isInit __attribute__((section(".data"))) = 0;
const char *PadStateStr[8] __attribute__((section(".data"), aligned(8))) = {
	disconnectState, emptyState, findState, emptyState,
	emptyState, commandState, stableState, errorState
};
const char *ReqStateStr[4] __attribute__((section(".data"))) = {
	completeState, failedState, busyState, 0
};

/**
 * Pushes the command block of one pad to the IOP.
 *
 * @behavior MUST advance the command sequence word and queue a 20 byte SIF DMA.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 */
void _send_to_iop(int port, int slot)
{
	struct dma_transfer transfer[16];
	struct pad_data *pad = &PadData[port][slot];

	pad->command[0]++;
	transfer->source = pad->command;
	transfer->destination = ((struct pad_data *)((char *)PadData +
		(port * sizeof(PadData[0]) + slot * sizeof(*pad))))->destination;
	transfer->size = 20;
	transfer->flags = 0;
	if (!sceSifSetDma(transfer, 1))
		printf(padStrings);
}


/**
 * Initialises the pad library.
 *
 * @behavior MUST bind both pad RPC servers and refuse a module older than version 0x204.
 * @param mode passed on to scePadInit2
 * @return the scePadInit2 result, or 0 for an old module
 */
int scePadInit(int mode)
{
	int i;
	register char *client;
	register char *first;

	isInit = 1;
	for (;;) {
		first = padsif;
		sceSifBindRpc((struct rpc_client *)first, 0x80000100, 0);
		i = 0x10000;
		if (*(int *)(first + 36))
			break;
		while (i--)
			;
	}
	client = first;
	__asm__("" : "+r"(client), "+r"(first));
	for (;;) {
		sceSifBindRpc((struct rpc_client *)(first + 40), 0x80000101, 0);
		i = 0x10000;
		if (*(int *)(client + 76))
			break;
		while (i--)
			;
	}
	if (scePadGetModVersion() < 0x204) {
		printf(versionError);
		return 0;
	}
	return scePadInit2(mode);
}

/**
 * Resets the pad records and starts the IOP pad service.
 *
 * @behavior MUST clear the header of all 16 records and send command 16.
 * @param mode ignored
 * @return the server reply, or 0 when the RPC fails
 */
int scePadInit2(int mode)
{
	int i;

	for (i = 0; i < 8; i++) {
		PadData[0][i].header[0] = 0;
		PadData[0][i].header[2] = 0;
		PadData[0][i].header[1] = 0;
		PadData[1][i].header[0] = 0;
		PadData[1][i].header[2] = 0;
		PadData[1][i].header[1] = 0;
	}
	buffer[0] = 16;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

/**
 * Shuts down the IOP pad service.
 *
 * @behavior MUST clear isInit only when the server reports 1.
 * @return the server reply, or 0 when the RPC fails
 */
int scePadEnd(void)
{
	int result;

	buffer[0] = 15;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	result = buffer[3];
	if (result == 1)
		isInit = 0;
	return result;
}


/**
 * Opens a controller and registers its DMA area.
 *
 * @behavior MUST refuse an area that is not 64 byte aligned and initialise both frames before
 *   the RPC.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param frames two pad frames, 64 byte aligned, kept until the port closes
 * @return the server reply, or 0 on bad alignment or a failed RPC
 * @hazard The IOP keeps writing to frames by DMA.
 */
int scePadPortOpen(int port, int slot, struct pad_frame *frames)
{
	struct pad_data *pad;
	int i;
	struct pad_frame *frame;

	if ((unsigned int)frames & 63) {
		printf(alignmentError, frames);
		return 0;
	}
	for (i = 0, frame = frames; i < 2; i++, frame++) {
		frame->frame = 0;
		frame->state = 5;
		frame->request = 2;
		frame->data_ready = 0;
		memset(frame->data, 255, 32);
		frame->length = 0;
	}
	buffer[0] = 1;
	buffer[1] = port;
	buffer[2] = slot;
	buffer[4] = (int)frames;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	pad = (struct pad_data *)((char *)PadData +
		(slot * sizeof(*pad) + port * sizeof(PadData[0])));
	pad->header[0] = 1;
	pad->frames = frames;
	pad->destination = (void *)buffer[5];
	*(quad *)PadData[port][slot].command = 0;
	return buffer[3];
}

/**
 * Closes a controller.
 *
 * @behavior MUST send command 14.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the server reply, or 0 when the RPC fails
 */
int scePadPortClose(int port, int slot)
{
	buffer[0] = 14;
	buffer[1] = port;
	buffer[2] = slot;
	buffer[4] = 1;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

/**
 * Selects the newer of the two frames of a pad.
 *
 * @behavior MUST flush the frames from the data cache and pick the higher frame counter.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the newest frame
 * @hazard The port MUST be open.
 */
struct pad_frame *scePadGetDmaStr(int port, int slot)
{
	struct pad_frame *frames;
	struct pad_data *pad;
	int index;

	pad = (struct pad_data *)((char *)PadData +
		(slot * sizeof(*pad) + port * sizeof(PadData[0])));
	frames = pad->frames;

	SyncDCache(frames, frames + 2);
	index = 0;
	if (frames[0].frame < frames[1].frame)
		index = 1;
	return &frames[index];
}

/**
 * Reads the frame counter of a pad.
 *
 * @behavior MUST use the newest frame.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the frame counter
 */
int scePadGetFrameCount(int port, int slot)
{
	return scePadGetDmaStr(port, slot)->frame;
}

/**
 * Copies the newest controller data.
 *
 * @behavior MUST copy as many bytes as the frame reports.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param data buffer large enough for the reported length, at least 32 bytes
 * @return the byte count copied
 * @hazard The port MUST be open.
 */
int scePadRead(int port, int slot, void *data)
{
	register struct pad_frame *frames;
	int *length;
	struct pad_data *pad;
	int index;

	pad = (struct pad_data *)((char *)PadData +
		(slot * sizeof(*pad) + port * sizeof(PadData[0])));
	frames = pad->frames;

	sceSifWriteBackDCache(frames, 256);
	__asm__("" : "+r"(frames));
	index = 0;
	if (frames[0].frame < frames[1].frame)
		index = 1;
	length = &frames->length;
	length = (int *)((char *)length + index * sizeof(*frames));
	memcpy(data, frames[index].data, *length);
	return *length;
}


/**
 * Reads the connection state of a pad.
 *
 * @behavior MUST report 5 while a stable pad still has a busy request.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return a state code that scePadStateIntToStr names
 * @hazard The port MUST be open.
 */
int scePadGetState(int port, int slot)
{
	struct pad_frame *frames;
	struct pad_data *pad;
	int index;
	int second;
	register int first __asm__("$4");

	pad = (struct pad_data *)((char *)PadData +
		(slot * sizeof(*pad) + port * sizeof(PadData[0])));
	frames = pad->frames;

	sceSifWriteBackDCache(frames, 256);
	second = frames[1].frame;
	first = frames[0].frame;
	__asm__("" : "+r"(second), "+r"(first), "+r"(frames));
	index = first < second;
	/* The request query can change the selected frame state. */
	{
		struct pad_frame *p =
			(struct pad_frame *)((unsigned int)frames + (index << 7));
		register int state __asm__("$3");

		state = p->state;
		__asm__("" : "+r"(state), "+r"(index));
		if (state == 6 && scePadGetReqState(port, slot) == 2)
			return 5;
	}
	{
		struct pad_frame *p =
			(struct pad_frame *)((unsigned int)frames + (index << 7));
		return p->state;
	}
}


/**
 * Names a pad state code.
 *
 * @behavior MUST write an empty string for codes of 8 or more.
 * @param state state code
 * @param text buffer of at least 11 bytes
 */
void scePadStateIntToStr(int state, char *text)
{
	if ((unsigned int)state < 8)
		strcpy(text, PadStateStr[state]);
	else
		*text = *emptyState;
}

/**
 * Sets the request state of the newest frame.
 *
 * @behavior MUST store the low byte of the state.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param state request code: 0 complete, 1 failed, 2 busy
 * @return always 1
 */
int scePadSetReqState(int port, int slot, int state)
{
	struct pad_frame *frames;
	struct pad_data *pad;
	int index;

	pad = (struct pad_data *)((char *)PadData +
		(slot * sizeof(*pad) + port * sizeof(PadData[0])));
	frames = pad->frames;

	sceSifWriteBackDCache(frames, 256);
	index = 0;
	if (frames[0].frame < frames[1].frame)
		index = 1;
	frames += index;
	frames->request = state;
	return 1;
}

/**
 * Reads the request state of the newest frame.
 *
 * @behavior MUST read the request byte after flushing the cache.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return 0 complete, 1 failed, 2 busy
 */
int scePadGetReqState(int port, int slot)
{
	struct pad_frame *frames;
	struct pad_data *pad;
	int index;

	pad = (struct pad_data *)((char *)PadData +
		(slot * sizeof(*pad) + port * sizeof(PadData[0])));
	frames = pad->frames;

	sceSifWriteBackDCache(frames, 256);
	index = 0;
	if (frames[0].frame < frames[1].frame)
		index = 1;
	frames += index;
	return frames->request;
}

/**
 * Names a request state code.
 *
 * @behavior MUST write an empty string for codes of 4 or more.
 * @param state request code, 0 to 2
 * @param text buffer of at least 9 bytes
 * @hazard Code 3 selects a NULL table entry and passes it to strcpy.
 */
void scePadReqIntToStr(int state, char *text)
{
	if ((unsigned int)state < 4)
		strcpy(text, ReqStateStr[state]);
	else
		*text = *emptyState;
}

/**
 * Queries an actuator of a pad.
 *
 * @behavior MUST report nothing until the pad is ready and its mode is above 1.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param index actuator index, or -1 for the count
 * @param term 1 to 4 selects a byte of the actuator entry
 * @return the count or byte, or 0 when unavailable
 * @hazard An index below -1 reads outside the table.
 */
int scePadInfoAct(int port, int slot, int index, int term)
{
	struct pad_frame *frame = scePadGetDmaStr(port, slot);

	if (frame->ready != 1 || frame->mode <= 1)
		return 0;
	if (index >= frame->actuator_count)
		return 0;
	if (index == -1)
		return frame->actuator_count;
	switch (term) {
	case 1:
		return frame->actuator[index][0];
	case 2:
		return frame->actuator[index][1];
	case 3:
		return frame->actuator[index][2];
	case 4:
		return frame->actuator[index][3];
	default:
		return 0;
	}
}

/**
 * Queries an actuator combination of a pad.
 *
 * @behavior MUST report nothing until the pad is ready and its mode is above 1.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param index combination index, or -1 for the count
 * @param term -1 to 2 selects a byte of the entry
 * @return the count or byte, or 0 when unavailable
 * @hazard An index below -1 reads outside the table.
 */
int scePadInfoComb(int port, int slot, int index, int term)
{
	struct pad_frame *frame = scePadGetDmaStr(port, slot);

	if (frame->ready != 1 || frame->mode <= 1)
		return 0;
	if (index == -1)
		return frame->combination_count;
	if (index >= frame->combination_count)
		return 0;
	switch (term) {
	case -1:
		return frame->combination[index][0];
	case 0:
		return frame->combination[index][1];
	case 1:
		return frame->combination[index][2];
	case 2:
		return frame->combination[index][3];
	default:
		return 0;
	}
}

/**
 * Queries the controller modes of a pad.
 *
 * @behavior MUST report nothing until the pad is ready and no request is busy.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param term 1 current id type, 2 current mode id, 3 current mode index, 4 mode table
 * @param index table index for term 4, or -1 for the count
 * @return the requested value, or 0 when unavailable
 * @hazard An index below -1 reads outside the table.
 */
int scePadInfoMode(int port, int slot, int term, int index)
{
	struct pad_frame *frame = scePadGetDmaStr(port, slot);

	if (frame->ready != 1 || frame->request == 2)
		return 0;
	switch (term) {
	case 1:
		if (frame->id != 0xf3)
			return frame->id >> 4;
		break;
	case 2:
		if (frame->mode != 1)
			return frame->modes[frame->mode_index];
		break;
	case 3:
		if (frame->mode != 1)
			return frame->mode_index;
		break;
	case 4:
		if (frame->mode == 1)
			break;
		if (index == -1)
			return frame->mode_count;
		if (index < frame->mode_count)
			return frame->modes[index];
		break;
	}
	return 0;
}

/**
 * Changes the main mode of a pad.
 *
 * @behavior MUST send command 6 and mark the request busy when the server accepts it.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param mode mode index to select
 * @param lock lock flag passed to the IOP
 * @return the server reply, or 0 when the RPC fails
 */
int scePadSetMainMode(int port, int slot, int mode, int lock)
{
	int result;

	buffer[0] = 6;
	buffer[1] = port;
	buffer[2] = slot;
	buffer[3] = mode;
	buffer[4] = lock;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	result = buffer[5];
	__asm__ volatile("" ::: "memory");
	if (result == 1)
		scePadSetReqState(port, slot, 2);
	return buffer[5];
}

/**
 * Drives the actuators of a pad.
 *
 * @behavior MUST send six actuator values with command 7.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param values six actuator values
 * @return the server reply, or 0 when the RPC fails
 */
int scePadSetActDirect(int port, int slot, const unsigned char *values)
{
	int *buf = buffer;
	int i;
	unsigned char *dest;

	buf[0] = 7;
	buf[1] = port;
	buf[2] = slot;
	dest = (unsigned char *)&buf[3];
	/* Keep the store in the branch delay slot. */
	for (i = 0; i < 6; i++) {
		__asm__ volatile("");
		dest[i] = values[i];
	}
	if (sceSifCallRpc(padsif, 1, 0, buf, 128, buf, 128, 0, 0) < 0)
		return 0;
	return buf[5];
}

/**
 * Maps direct values to actuators.
 *
 * @behavior MUST send six bytes with command 8 and mark the request busy when accepted.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param values six alignment bytes
 * @return the server reply, or 0 when the RPC fails
 */
int scePadSetActAlign(int port, int slot, const unsigned char *values)
{
	int *buf = buffer;
	int i;
	unsigned char *dest;
	int result;

	buf[0] = 8;
	buf[1] = port;
	buf[2] = slot;
	dest = (unsigned char *)&buf[3];
	/* Keep the store in the branch delay slot. */
	for (i = 0; i < 6; i++) {
		__asm__ volatile("");
		dest[i] = values[i];
	}
	if (sceSifCallRpc(padsif, 1, 0, buf, 128, buf, 128, 0, 0) < 0)
		return 0;
	result = buf[5];
	__asm__ volatile("" ::: "memory");
	if (result == 1)
		scePadSetReqState(port, slot, 2);
	return buf[5];
}

/**
 * Reads the pressure capable button mask.
 *
 * @behavior MUST send command 9.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the server reply, or 0 when the RPC fails
 */
int scePadGetButtonMask(int port, int slot)
{
	buffer[0] = 9;
	buffer[1] = port;
	buffer[2] = slot;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

/**
 * Selects which buttons report pressure.
 *
 * @behavior MUST send command 10 and mark the request busy when accepted.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param buttons button bit mask
 * @return the server reply, or 0 when the RPC fails
 */
int scePadSetButtonInfo(int port, int slot, int buttons)
{
	int result;

	buffer[0] = 10;
	buffer[1] = port;
	buffer[2] = slot;
	buffer[3] = buttons;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	result = buffer[4];
	__asm__ volatile("" ::: "memory");
	if (result == 1)
		scePadSetReqState(port, slot, 2);
	return buffer[4];
}

/**
 * Tests for full pressure support.
 *
 * @behavior MUST compare the button mask with 0x3ffff.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return 1 when all 18 bits are set, else 0
 */
int scePadInfoPressMode(int port, int slot)
{
	return scePadGetButtonMask(port, slot) == 0x3ffff;
}

/**
 * Turns on pressure reporting.
 *
 * @behavior MUST request button mask 0xfff.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the server reply, or 0 when the RPC fails
 */
int scePadEnterPressMode(int port, int slot)
{
	return scePadSetButtonInfo(port, slot, 0xfff);
}

/**
 * Turns off pressure reporting.
 *
 * @behavior MUST request button mask 0.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the server reply, or 0 when the RPC fails
 */
int scePadExitPressMode(int port, int slot)
{
	return scePadSetButtonInfo(port, slot, 0);
}

/**
 * Sets the voltage reference parameters.
 *
 * @behavior MUST send 12 bytes with command 11 and mark the request busy when accepted.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @param values 12 bytes of parameters
 * @return the server reply, or 0 when the RPC fails
 */
int scePadSetVrefParam(int port, int slot, const unsigned char *values)
{
	int result;

	buffer[0] = 11;
	buffer[1] = port;
	buffer[2] = slot;
	memcpy(&buffer[3], values, 12);
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	result = buffer[7];
	__asm__ volatile("" ::: "memory");
	if (result == 1)
		scePadSetReqState(port, slot, 2);
	return buffer[7];
}

/**
 * Reads the number of controller ports.
 *
 * @behavior MUST send command 12.
 * @return the server reply, or 0 when the RPC fails
 */
int scePadGetPortMax(void)
{
	buffer[0] = 12;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

/**
 * Reads the number of slots on a port.
 *
 * @behavior MUST send command 13.
 * @param port controller port number
 * @return the server reply, or 0 when the RPC fails
 */
int scePadGetSlotMax(int port)
{
	buffer[0] = 13;
	buffer[1] = port;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

/**
 * Asks whether a controller is connected.
 *
 * @behavior MUST send command 17.
 * @param port controller port number, 0 or 1
 * @param slot slot on the port, 0 to 7
 * @return the server reply, or 0 when the RPC fails
 */
int scePadGetConnection(int port, int slot)
{
	buffer[0] = 17;
	buffer[1] = port;
	buffer[2] = slot;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

/**
 * Reads the IOP pad module version.
 *
 * @behavior MUST send command 18.
 * @return the server reply, or 0 when the RPC fails
 */
int scePadGetModVersion(void)
{
	buffer[0] = 18;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}
