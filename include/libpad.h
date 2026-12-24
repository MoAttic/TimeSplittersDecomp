#ifndef LIBPAD_H
#define LIBPAD_H
#include "cache.h"
#include "sifrpc.h"
#include "sifcmd.h"
#include "iopreset.h"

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

/**
 * EE side bookkeeping for one controller port and slot of the pad library.
 * @behavior The entries live in the static table PadData, indexed by port then slot. scePadInit2 clears the header
 * words, scePadPortOpen records the DMA areas, and _send_to_iop sends the command block to the IOP. The frame buffers
 * are supplied by the caller of scePadPortOpen and remain owned by it.
 * @hazard frames is written by the IOP by DMA; it MUST be 64 byte aligned, hold two frames and stay valid while the
 * port is open.
 */
struct pad_data {
	/** Status words. scePadInit2 zeroes all three; scePadPortOpen sets the first to 1. */
	int header[3];
	/** Caller's pair of pad_frame buffers; readers pick the one with the higher frame counter. */
	struct pad_frame *frames;
	/** IOP address returned by the open call; _send_to_iop copies the command block there. */
	void *destination;
	/** Not read or written through this type; places command at byte offset 32. */
	char reserved[12];
	/**
	 * Command block. scePadPortOpen clears its first 16 bytes, and _send_to_iop increments word 0 and transfers 20 bytes.
	 */
	int command[16];
};

struct pad_data;
struct pad_frame;
struct dma_transfer;
extern struct pad_data PadData[][8];
extern int isInit __attribute__((section(".data")));
extern const char versionError[];

#endif
