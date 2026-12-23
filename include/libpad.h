#ifndef LIBPAD_H
#define LIBPAD_H

struct pad_frame;

void _send_to_iop(int port, int slot);
int scePadInit(int mode);
int scePadInit2(int mode);
int scePadEnd(void);
int scePadPortOpen(int port, int slot, struct pad_frame *frames);
int scePadPortClose(int port, int slot);
struct pad_frame *scePadGetDmaStr(int port, int slot);
int scePadGetFrameCount(int port, int slot);
int scePadRead(int port, int slot, void *data);
int scePadGetState(int port, int slot);
void scePadStateIntToStr(int state, char *text);
int scePadSetReqState(int port, int slot, int state);
int scePadGetReqState(int port, int slot);
void scePadReqIntToStr(int state, char *text);
int scePadInfoAct(int port, int slot, int index, int term);
int scePadInfoComb(int port, int slot, int index, int term);
int scePadInfoMode(int port, int slot, int term, int index);
int scePadSetMainMode(int port, int slot, int mode, int lock);
int scePadSetActDirect(int port, int slot, const unsigned char *values);
int scePadSetActAlign(int port, int slot, const unsigned char *values);
int scePadGetButtonMask(int port, int slot);
int scePadSetButtonInfo(int port, int slot, int buttons);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);
int scePadSetVrefParam(int port, int slot, const unsigned char *values);
int scePadGetPortMax(void);
int scePadGetSlotMax(int port);
int scePadGetConnection(int port, int slot);
int scePadGetModVersion(void);

extern char padsif[];
extern int buffer[32];

extern const char padStrings[];
extern const char alignmentError[];
extern const char *PadStateStr[], *ReqStateStr[];

struct pad_data {
	int header[3];
	struct pad_frame *frames;
	void *destination;
	char reserved[12];
	int command[16];
};

struct pad_data;
struct pad_frame;
struct dma_transfer;
extern struct pad_data PadData[][8];
extern void libpadSyncDCache(void *start, void *end) __asm__("SyncDCache");
extern void libpadSceSifWriteBackDCache(void *start, int size) __asm__("sceSifWriteBackDCache");
extern int isInit __attribute__((section(".data")));
extern int libpadSceSifSetDma(struct dma_transfer *transfers, int count) __asm__("sceSifSetDma");
extern int libpadSceSifBindRpc(void *client, int id, int mode) __asm__("sceSifBindRpc");
extern const char libpadVersionError[] __asm__("versionError");

#endif
