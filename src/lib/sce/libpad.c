#include "include/syscall.h"

typedef int quad __attribute__((mode(TI)));

struct pad_frame {
	char data[48];
	unsigned char actuator[4][4];
	unsigned char combination[4][4];
	unsigned short modes[4];
	int frame;
	int reserved_word;
	int length;
	unsigned char mode;
	unsigned char id;
	char reserved_mode[2];
	unsigned char mode_count;
	unsigned char mode_index;
	unsigned char actuator_count;
	unsigned char combination_count;
	char status[4];
	unsigned char state;
	unsigned char request;
	unsigned char ready;
	char reserved[13];
};

struct pad_data {
	int header[3];
	struct pad_frame *frames;
	void *destination;
	char reserved[12];
	int command[16];
};

extern struct pad_data PadData[][8];
extern void SyncDCache(void *start, void *end);
extern void sceSifWriteBackDCache(void *start, int size);
extern int scePadSetButtonInfo(int port, int slot, int buttons);
extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);
extern char padsif[];
extern int buffer[32];
extern int isInit __attribute__((section(".data")));
extern void *memcpy(void *dst, const void *src, unsigned int len);

struct dma_transfer {
	void *source;
	void *destination;
	int size;
	int flags;
};

extern int sceSifSetDma(struct dma_transfer *transfers, int count);
extern int printf(const char *format, ...);
extern const char padStrings[];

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

extern int sceSifBindRpc(void *client, int id, int mode);
extern int scePadGetModVersion(void);
extern int scePadInit2(int mode);
extern const char versionError[];
__asm__("versionError = padStrings + 72");

int scePadInit(int mode)
{
	register int i __asm__("$2");
	register char *client __asm__("$17");
	register char *first __asm__("$16");

	isInit = 1;
	for (;;) {
		first = padsif;
		sceSifBindRpc(first, 0x80000100, 0);
		i = 0x10000;
		if (*(int *)(first + 36))
			break;
		RPC_BIND_DELAY(i);
	}
	client = first;
	__asm__("" : "+r"(client), "+r"(first));
	for (;;) {
		sceSifBindRpc(first + 40, 0x80000101, 0);
		i = 0x10000;
		if (*(int *)(client + 76))
			break;
		RPC_BIND_DELAY(i);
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

extern void *memset(void *dest, int value, unsigned int size);
extern const char alignmentError[];
__asm__("alignmentError = padStrings + 112");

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
		frame->reserved_mode[1] = 0;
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
	register struct pad_frame *frames __asm__("$16");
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
	__asm__("" : "+r"(length));
	length = (int *)((char *)length + index * sizeof(*frames));
	memcpy(data, frames[index].data, *length);
	return *length;
}

extern int scePadGetReqState(int port, int slot);

int scePadGetState(int port, int slot)
{
	register struct pad_frame *frames __asm__("$16");
	struct pad_data *pad;
	int index;
	register int second __asm__("$3");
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
		register struct pad_frame *p __asm__("$2") =
			(struct pad_frame *)((unsigned int)frames + (index << 7));
		register int state __asm__("$3");

		__asm__("" : "+r"(p));
		state = p->state;
		__asm__("" : "+r"(state), "+r"(index));
		if (state == 6 && scePadGetReqState(port, slot) == 2)
			return 5;
	}
	{
		register struct pad_frame *p __asm__("$3") =
			(struct pad_frame *)((unsigned int)frames + (index << 7));
		__asm__("" : "+r"(p));
		return p->state;
	}
}

extern char *strcpy(char *dest, const char *src);
extern const char *PadStateStr[], *ReqStateStr[];

__asm__(".pushsection .rodata\npadStrings:\n.popsection");
__asm__(".include \"asm/data/lib/sce/libpad.c.0/rodata.0000_00c8.s\"");
const char emptyState[8] __attribute__((section(".rodata"), aligned(8))) = "";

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

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/libpad.c.0/data.s\"");
__asm__(".include \"asm/data/lib/sce/libpad.c.0/rodata.00d0_0100.s\"");
__asm__(".include \"asm/data/lib/sce/libpad.c.0/bss.s\"");
