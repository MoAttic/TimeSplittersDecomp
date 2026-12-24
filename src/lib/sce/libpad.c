#include "../../../include/libpad.h"
#include "include/syscall.h"
#include "../../../include/sce_sif.h"
#include "../../../include/fx.h"
#include "../../../include/game_libc.h"
#include "../../../include/libc_stdio.h"

typedef int quad __attribute__((mode(TI)));

struct pad_frame {
	char data[48];
	unsigned char actuator[4][4];
	unsigned char combination[4][4];
	unsigned short modes[4];
	int frame;
	int find_retries;
	int length;
	unsigned char mode;
	unsigned char id;
	unsigned char model, data_ready;
	unsigned char mode_count;
	unsigned char mode_index;
	unsigned char actuator_count;
	unsigned char combination_count;
	char status[4];
	unsigned char state;
	unsigned char request;
	unsigned char ready;
	unsigned char task, stat70bit[6], stat70bit_last[6];
};



struct dma_transfer {
	void *source;
	void *destination;
	int size;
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

int scePadGetFrameCount(int port, int slot)
{
	return scePadGetDmaStr(port, slot)->frame;
}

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


void scePadStateIntToStr(int state, char *text)
{
	if ((unsigned int)state < 8)
		strcpy(text, PadStateStr[state]);
	else
		*text = *emptyState;
}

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

void scePadReqIntToStr(int state, char *text)
{
	if ((unsigned int)state < 4)
		strcpy(text, ReqStateStr[state]);
	else
		*text = *emptyState;
}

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

int scePadGetButtonMask(int port, int slot)
{
	buffer[0] = 9;
	buffer[1] = port;
	buffer[2] = slot;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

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

int scePadInfoPressMode(int port, int slot)
{
	return scePadGetButtonMask(port, slot) == 0x3ffff;
}

int scePadEnterPressMode(int port, int slot)
{
	return scePadSetButtonInfo(port, slot, 0xfff);
}

int scePadExitPressMode(int port, int slot)
{
	return scePadSetButtonInfo(port, slot, 0);
}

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

int scePadGetPortMax(void)
{
	buffer[0] = 12;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

int scePadGetSlotMax(int port)
{
	buffer[0] = 13;
	buffer[1] = port;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

int scePadGetConnection(int port, int slot)
{
	buffer[0] = 17;
	buffer[1] = port;
	buffer[2] = slot;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}

int scePadGetModVersion(void)
{
	buffer[0] = 18;
	if (sceSifCallRpc(padsif, 1, 0, buffer, 128, buffer, 128, 0, 0) < 0)
		return 0;
	return buffer[3];
}
