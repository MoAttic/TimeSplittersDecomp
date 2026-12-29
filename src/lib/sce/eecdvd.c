#include "../../../include/eecdvd.h"
#include "../../../include/sce_sif.h"
#include "../../../include/libc_stdio.h"

#include "../../../include/sifcmd.h"


/**
 * Kernel thread creation block passed to CreateThread.
 *
 * @behavior Built by sceCdInitEeCB for the callback thread.
 */
struct thread_params {
	/** Thread status; not set by this file. */
	int status;
	/** Thread entry function. */
	void (*entry)(void);
	/** Base of the stack memory. */
	void *stack;
	/** Stack size in bytes. */
	int size;
	/** Global pointer of the new thread. */
	void *gpReg;
	/** Initial priority. */
	int priority;
	/** Priority reported by the kernel; not set by this file. */
	int current_priority;
	/** Attribute word; not set by this file. */
	unsigned int attr;
	/** Option word; not set by this file. */
	unsigned int option;
};

/**
 * Unaligned head and tail bytes of a finished sceCdRead.
 *
 * @behavior The IOP writes this block into _rd_intr_data and cd_read_intr copies
 *   both pieces into the caller buffer.
 */
struct read_edges {
	/** Byte count of the head piece. */
	int first_size;
	/** Byte count of the tail piece. */
	int last_size;
	/** EE address of the head piece. */
	char *first_dest;
	/** EE address of the tail piece. */
	char *last_dest;
	/** Head bytes. */
	char first[64];
	/** Tail bytes. */
	char last[64];
};

/**
 * Kernel semaphore creation block passed to CreateSema.
 *
 * @behavior cmd_sem_init sets max, initial and option only.
 */
struct sema_params {
	/** Current count; not set by this file. */
	int count;
	/** Largest count. */
	int max;
	/** Starting count. */
	int initial;
	/** Waiting threads; not set by this file. */
	int threads;
	/** Attribute word; not set by this file. */
	int attr;
	/** Option word. */
	int option;
};

/**
 * Directory entry of one file found on the disc.
 *
 * @behavior Filled by sceCdSearchFile from the IOP reply.
 */
struct cd_file {
	/** First logical sector of the file. */
	unsigned int sector;
	/** File size in bytes. */
	unsigned int size;
	/** File name. */
	char name[16];
	/** Recording date stamp. */
	unsigned char date[8];
};

/**
 * Request block of the file search RPC.
 *
 * @behavior Its whole size is sent to the server, so its layout MUST stay.
 */
struct search_request {
	/** Entry the IOP writes. */
	struct cd_file file;
	/** NUL terminated path to look up. */
	char path[256];
	/** EE address the IOP copies the entry to. */
	struct cd_file *result;
};

/**
 * Drive settings of a sector read.
 *
 * @behavior Copied byte by byte into the read, chain and stream requests.
 */
struct read_mode {
	/** Retry count. */
	unsigned char tries;
	/** Spindle control code. */
	unsigned char speed;
	/** Sector format: 1 is 2328 bytes, 2 is 2340 bytes, anything else is 2048. */
	unsigned char pattern;
	/** Padding byte of the SDK block. */
	unsigned char pad;
};

/**
 * Request block of sceCdReadChain.
 *
 * @behavior Holds up to 64 records of sector, sector count and EE address.
 */
struct chain_request {
	/** Record words, ended by 0xffffffff. */
	unsigned int words[195];
	/** Drive settings for every record. */
	struct read_mode mode;
	/** EE word that receives the read position. */
	void *position;
};

/**
 * Request block of sceCdRead and sceCdReadIOPm.
 *
 * @behavior Its whole size is sent to the server.
 */
struct read_request {
	/** First sector. */
	unsigned int sector;
	/** Sector count. */
	unsigned int count;
	/** Destination address. */
	void *buffer;
	/** Drive settings. */
	struct read_mode mode;
	/** EE block for the unaligned head and tail bytes. */
	void *edges;
	/** EE word that receives the read position. */
	void *position;
};

/**
 * Request block of the disc streaming RPC.
 *
 * @behavior Filled by sceCdStream.
 */
struct stream_request {
	/** Start sector. */
	unsigned int sector;
	/** Sector count or buffer size, by command. */
	unsigned int size;
	/** Stream buffer address. */
	void *buffer;
	/** Stream operation number. */
	int command;
	/** Drive settings, kept from the previous call when none is given. */
	struct read_mode mode;
};

static char __ps2_libinfo__[16] __attribute__((section(".data"))) = "PsIIlibcdvd 1650";
int CD_debug __attribute__((section(".data"))) = 0;
int scmd_sema_keep_cmd __attribute__((section(".data"))) = 0;
int ncmd_sema_keep_cmd __attribute__((section(".data"))) = 0;
int cb_thid __attribute__((section(".data"))) = 0;
volatile int ncmd_semid __attribute__((section(".data"))) = -1;
volatile int scmd_semid __attribute__((section(".data"))) = -1;
volatile int cb_semid __attribute__((section(".data"))) = -1;
volatile int c_cb_sem __attribute__((section(".data"))) = 0;
volatile int Init_seq __attribute__((section(".data"))) = 0;
int _icmd_bind __attribute__((section(".data"))) = -1;
int _sf_bind __attribute__((section(".data"))) = -1;
int _rd_bind __attribute__((section(".data"))) = -1;
int _ncmd_bind __attribute__((section(".data"))) = -1;
int _scmd_bind __attribute__((section(".data"))) = -1;
int _scmd_dr_bind __attribute__((section(".data"))) = -1;
int _scmd_bk_bind __attribute__((section(".data"))) = -1;
int _it_bind __attribute__((section(".data"))) = -1;
int c_cnt __attribute__((section(".data"))) = 0;
int stm_status __attribute__((section(".data"))) = 0;
callback sceCdCbfunc __attribute__((section(".data"))) = 0;
volatile int sceCdCbfunc_num __attribute__((section(".data"))) = 0;
volatile int sceCdCbfunc_number __attribute__((section(".data"))) = 0;
struct read_mode dum_mode __attribute__((section(".data"))) = {0};

int my_thid __attribute__((section(".bss"))) = 0;
char my_th_info[48] __attribute__((section(".bss"), aligned(8))) = {0};
struct thread_params cb_tp __attribute__((section(".bss"), aligned(8))) = {0};
int ncmdrdata[24] __attribute__((section(".bss"), aligned(64))) = {0};
char icmdcd[40] __attribute__((section(".bss"), aligned(32))) = {0};
int func_num __attribute__((section(".bss"), aligned(8))) = 0;
int icmdrdata[16] __attribute__((section(".bss"), aligned(64))) = {0};
struct search_request _sf_data __attribute__((section(".bss"), aligned(64))) = {{0}};
int sfrdata[16] __attribute__((section(".bss"), aligned(64))) = {0};
char cdrd[40] __attribute__((section(".bss"), aligned(64))) = {0};
char cdrdsf[40] __attribute__((section(".bss"), aligned(8))) = {0};
char _rd_intr_data[192] __attribute__((section(".bss"), aligned(64))) = {0};
struct read_request _rd_data __attribute__((section(".bss"), aligned(64))) = {0};
struct chain_request _rdc_data __attribute__((section(".bss"), aligned(64))) = {0};
unsigned int _Read_cur_pos[4] __attribute__((section(".bss"), aligned(64))) = {0};
void *_gt_data[3] __attribute__((section(".bss"), aligned(16))) = {0};
unsigned char tocbf[2064] __attribute__((section(".bss"), aligned(64))) = {0};
int _lbn_prm[12] __attribute__((section(".bss"), aligned(16))) = {0};
int scmdrdata[264] __attribute__((section(".bss"), aligned(64))) = {0};
char cdrc[40] __attribute__((section(".bss"), aligned(32))) = {0};
char cdit[40] __attribute__((section(".bss"), aligned(8))) = {0};
char cddr[40] __attribute__((section(".bss"), aligned(8))) = {0};
char cddr1[40] __attribute__((section(".bss"), aligned(8))) = {0};
char cdbk[40] __attribute__((section(".bss"), aligned(8))) = {0};
char cddr2[40] __attribute__((section(".bss"), aligned(8))) = {0};
int _i_mode __attribute__((section(".bss"), aligned(16))) = 0;
int _dr_mode __attribute__((section(".bss"), aligned(16))) = 0;
int _mmode[4] __attribute__((section(".bss"), aligned(16))) = {0};
int TrayReq[4] __attribute__((section(".bss"), aligned(16))) = {0};
struct stream_request _rs_data __attribute__((section(".bss"), aligned(16))) = {0};

#ifdef VERSION_EU
const char callbackText[] = "sceCdCbfunc= %d sceCdCbfunc_num= %d\n";
#endif
#ifndef VERSION_US_1_1
const char powerError[] = "Libcdvd bind err PowerOffCB\n";
const char searchError[] = "Libcdvd bind err CdSearchFile\n";
const char searchPath[] = "ee call cmd search %s\n";
const char searchName[] = "search name %s\n";
const char searchSize[] = "search size %d\n";
const char searchSector[] = "search loc lbn %d\n";
const char nBusy[] = "Ncmd fail sema cur_cmd:%d keep_cmd:%d\n";
const char nError[] = "Libcdvd bind err N CMD\n";
const char chainStart[] = "call CdReadChain cmd 0\n";
const char chainData[] = "call CdReadChain cmd 1\n";
const char chainBlock[] = "sceSifWriteBackDCache addr= 0x%08x size= %d\n";
const char chainSend[] = "call CdReadChain cmd 2\n";
const char iopText[] = "cdread end\n";
const char readStart[] = "call cdread cmd\n";
const char syncText[] = "N cmd wait\n";
const char syncSText[] = "S cmd wait\n";
const char sBusy[] = "Scmd fail sema cur_cmd:%d keep_cmd:%d\n";
const char sError[] = "Libcdvd bind err S cmd\n";
const char initError[] = "Libcdvd bind err %d CD_Init %d\n";
const char initExit[] = "Libcdvd Exit\n";
const char readyStart[] = "DiskReady 0\n";
const char readyError[] = "Libcdvd bind err CdDiskReady\n";
const char readyEnd[] = "DiskReady ended\n";
const char statusText[] = "status called\n";
const char readClockText[] = "Libcdvd call Clock read 1\n";
const char clockResultText[] = "Libcdvd call Clock read 2\n";
const char stReadStart[] = "sceCdStRead call read size= %d mode= %d\n";
const char stReadError[] = "sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n";
#endif
const char stReadEnd[] = "sceCdStRead BLK Read Ended\n";

/**
 * Sets the user callback for finished disc commands.
 *
 * @behavior MUST leave the callback unchanged while the drive is busy.
 * @param func new callback, or null to remove it
 * @return the previous callback, or 0 when the drive is busy
 */
callback sceCdCallback(callback func)
{
	callback old;

	if (sceCdSync(1))
		return 0;
	old = sceCdCbfunc;
	sceCdCbfunc = func;
	return old;
}

/**
 * Completes a disc command when the IOP answers.
 *
 * @behavior RPC end function. MUST record the function number, release the N command
 *   semaphore and wake the callback thread, or clear the busy flag when no
 *   callback is set. While Init_seq is set, function 11 only clears the state.
 * @param arg word holding the finished function number
 */
void cd_callback(void *arg)
{
	sceCdCbfunc_num = *(int *)arg;
	sceCdCbfunc_number = sceCdCbfunc_num;
	if (Init_seq && sceCdCbfunc_num == 11) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		return;
	}
	iSignalSema(ncmd_semid);
	if (cb_thid && sceCdCbfunc)
		iSignalSema(cb_semid);
	else
		c_cb_sem = 0;
	sceCdCbfunc_num = 0;
}

/**
 * Runs user callbacks on their own thread.
 *
 * @behavior Waits on the callback semaphore, calls the user callback with the function
 *   number, runs PowerOffCB for function 11 and clears the busy flag.
 * @bug cdvd_exit asks the thread to stop with -1, but the loop exits only on 1.
 */
void _Cdvd_cbLoop(void)
{
	for (;;) {
		WaitSema(cb_semid);
		if (sceCdCbfunc_num == 1) {
			c_cb_sem = 0;
			ExitThread();
		}
		if (CD_debug > 0)
			printf(callbackText, sceCdCbfunc, sceCdCbfunc_number);
		if (sceCdCbfunc && sceCdCbfunc_number)
			sceCdCbfunc(sceCdCbfunc_number);
		if (sceCdCbfunc_number == 11)
			PowerOffCB();
		c_cb_sem = 0;
	}
}

/**
 * Creates the callback thread or changes its priority.
 *
 * @behavior MUST create the thread on the first call only.
 * @param priority thread priority
 * @param stack stack memory
 * @param size stack size in bytes
 * @return 1 when the thread was created, 0 when only the priority changed
 */
int sceCdInitEeCB(int priority, void *stack, int size)
{
	int created = 1;

	if (!cb_thid) {
		my_thid = GetThreadId();
		ReferThreadStatus(my_thid, my_th_info);
		cb_tp.size = size;
		cb_tp.gpReg = _gp;
		cb_tp.entry = _Cdvd_cbLoop;
		cb_tp.stack = stack;
		cb_tp.priority = priority;
		cb_thid = CreateThread(&cb_tp);
		StartThread(cb_thid, 0);
	} else {
		ChangeThreadPriority(cb_thid, priority);
		created = 0;
	}
	return created;
}


/**
 * Finishes an EE read by copying its unaligned bytes.
 *
 * @behavior RPC end function of sceCdRead. MUST copy the head and tail pieces through
 *   the uncached segment, then complete the command with cd_callback.
 * @param arg address of the read_edges block
 */
void cd_read_intr(void *arg)
{
	struct read_edges *edges = (struct read_edges *)((unsigned int)arg | 0x20000000);
	char *dst;
	int i;

	if (edges->first_size > 0) {
		dst = edges->first_dest;
		for (i = 0; i < edges->first_size; i++)
			dst[i] = edges->first[i];
	}
	if (edges->last_size > 0) {
		dst = edges->last_dest;
		for (i = 0; i < edges->last_size; i++)
			dst[i] = edges->last[i];
	}
	cd_callback((void *)&sceCdCbfunc_num);
}

/**
 * Creates the library semaphores.
 *
 * @behavior Does nothing when both command semaphores exist.
 */
void cmd_sem_init(void)
{
	struct sema_params params;

	if (ncmd_semid != -1 && scmd_semid != -1)
		return;
	params.option = 0;
	params.initial = 1;
	params.max = 1;
	ncmd_semid = CreateSema(&params);
	scmd_semid = CreateSema(&params);
	params.initial = 0;
	cb_semid = CreateSema(&params);
	c_cb_sem = 0;
}

/**
 * Releases the library semaphores.
 *
 * @behavior Signals the callback thread when one exists, then deletes all three
 *   semaphores.
 */
void cdvd_exit(void)
{
	if (cb_thid) {
		sceCdCbfunc_num = -1;
		SignalSema(cb_semid);
	}
	DeleteSema(ncmd_semid);
	DeleteSema(scmd_semid);
	DeleteSema(cb_semid);
}

/**
 * Packs a value below 100 as binary coded decimal.
 *
 * @behavior The tens go in the high nibble.
 * @param value number from 0 to 99
 * @return the packed byte value
 */
static inline int toBcd(int value)
{
	return (value / 10 << 4) + value % 10;
}

/**
 * Converts a logical sector to disc time.
 *
 * @behavior MUST add the 150 sector lead-in and write minute, second and frame as BCD.
 * @param sector logical sector number
 * @param pos three byte position to fill
 * @return pos
 */
unsigned char *sceCdIntToPos(int sector, unsigned char *pos)
{
	int seconds;
	sector += 150;
	pos[2] = ((sector % 75 / 10) << 4) + sector % 75 % 10;
	seconds = sector / 75;
	pos[1] = ((seconds % 60 / 10) << 4) + seconds % 60 % 10;
	pos[0] = toBcd(seconds / 60);
	return pos;
}

/**
 * Unpacks a binary coded decimal byte.
 *
 * @behavior The high nibble counts tens.
 * @param value BCD byte
 * @return the decimal value
 */
static inline int fromBcd(unsigned char value)
{
	return (value >> 4) * 10 + (value & 15);
}

/**
 * Converts a disc time to a logical sector.
 *
 * @behavior MUST subtract the 150 sector lead-in.
 * @param pos BCD minute, second and frame
 * @return the logical sector number
 */
int sceCdPosToInt(const unsigned char *pos)
{
	return (fromBcd(pos[0]) * 60 + fromBcd(pos[1])) * 75 + fromBcd(pos[2]) - 150;
}

#include "include/syscall.h"
#include "../../../include/sifrpc.h"

/**
 * Registers for the power off notice of the IOP.
 *
 * @behavior Binds the server once, then sends function 11 without waiting.
 * @return 1 when the request was sent, 0 when the bind or call fails
 */
int PowerOffCB(void)
{
	int retries;
	int delay;

	sceSifInitRpc(0);
	if (_icmd_bind < 0) {
		retries = 0;
		for (;;) {
			if (sceSifBindRpc(icmdcd, 0x80000596, 0) < 0) {
				if (CD_debug > 0)
					printf(powerError);
				delay = 0x100000;
				while (delay--)
					;
				continue;
			}
			if (*(int *)(icmdcd + 36))
				break;
			delay = 0x100000;
			while (delay--)
				;
			if (retries++ > 16)
				return 0;
		}
		_icmd_bind = 0;
	}
	func_num = 11;
	if (sceSifCallRpc(icmdcd, 1, 1, 0, 0, 0, 0, cd_callback, &func_num) < 0)
		return 0;
	return 1;
}

/**
 * Looks up a file on the disc by path.
 *
 * @behavior MUST hold the N command semaphore for the whole lookup. Paths are cut to
 *   255 characters.
 * @param out entry to fill
 * @param name NUL terminated path
 * @return nonzero when found, 0 when not found, busy or on RPC failure
 */
int sceCdSearchFile(struct cd_file *out, const char *name)
{
	int delay;
	int poll;
	int result;
	int i;

	cmd_sem_init();
	poll = PollSema(ncmd_semid);
	if (ncmd_semid != poll)
		return 0;
	ncmd_sema_keep_cmd = 1;
	ReferThreadStatus(my_thid, my_th_info);
	if (sceCdSync(1))
		goto failed;
	sceSifInitRpc(0);
	if (_sf_bind < 0) {
		for (;;) {
			if (sceSifBindRpc(cdrdsf, 0x80000597, 0) < 0) {
				if (CD_debug > 0)
					printf(searchError);
				delay = 0x100000;
				while (delay--)
					;
				continue;
			}
			if (*(int *)(cdrdsf + 36)) {
				_sf_bind = 0;
				break;
			}
			delay = 0x100000;
			while (delay--)
				;
		}
	}
	for (i = 0; i < 256; i++)
		if (!(_sf_data.path[i] = name[i]))
			break;
	if (i == 256)
		_sf_data.path[255] = 0;
	_sf_data.result = &_sf_data.file;
	if (CD_debug > 0)
		printf(searchPath, _sf_data.path);
	sceSifWriteBackDCache(&_sf_data, sizeof(_sf_data));
	if (sceSifCallRpc(cdrdsf, 0, 0, &_sf_data, sizeof(_sf_data), sfrdata, 4, 0, 0) < 0) {
	failed:
		SignalSema(ncmd_semid);
		return 0;
	}
	__builtin_memcpy(out, (void *)((unsigned int)&_sf_data | 0x20000000), sizeof(*out));
	if (CD_debug > 0)
		printf(searchName, out->name);
	if (CD_debug > 0)
		printf(searchSize, out->size);
	if (CD_debug > 0)
		printf(searchSector, out->sector);
	result = *(int *)((unsigned int)sfrdata | 0x20000000);
	SignalSema(ncmd_semid);
	return result;
}

#include "include/syscall.h"


/**
 * Takes the N command channel before a disc command.
 *
 * @behavior MUST be paired with a SignalSema of ncmd_semid when it returns 1. Binds the
 *   N command server on first use.
 * @param command number recorded for the busy message
 * @return 1 with the semaphore held, 0 when busy
 */
int ncmd_prechk(int command)
{
	int delay;

	cmd_sem_init();
	if (ncmd_semid != PollSema(ncmd_semid)) {
		if (CD_debug > 0)
			printf(nBusy, command, ncmd_sema_keep_cmd);
		return 0;
	}
	ncmd_sema_keep_cmd = command;
	ReferThreadStatus(my_thid, my_th_info);
	if (sceCdSync(1)) {
		SignalSema(ncmd_semid);
		return 0;
	}
	sceSifInitRpc(0);
	if (_rd_bind < 0) {
		for (;;) {
			if (sceSifBindRpc(cdrd, 0x80000595, 0) < 0) {
				if (CD_debug > 0)
					printf(nError);
				delay = 0x100000;
				while (delay--)
					;
				continue;
			}
			if (*(int *)(cdrd + 36))
				break;
			delay = 0x100000;
			while (delay--)
				;
		}
		_rd_bind = 0;
	}
	return 1;
}

/**
 * Asks the drive whether it can take an N command.
 *
 * @behavior Sends N command function 14.
 * @return the drive state, or 0 when busy or on RPC failure
 */
int sceCdNcmdDiskReady(void)
{
	if (!ncmd_prechk(2))
		return 0;
	if (sceSifCallRpc(cdrd, 14, 0, 0, 0, ncmdrdata, 4, 0, 0) < 0) {
		SignalSema(ncmd_semid);
		return 0;
	}
	SignalSema(ncmd_semid);
	return *(int *)((unsigned int)ncmdrdata | 0x20000000);
}

/**
 * Reads how far the current EE read has got.
 *
 * @behavior Reports only while a sceCdRead is pending.
 * @return the position word written by the IOP, or 0
 */
unsigned int sceCdGetReadPos(void)
{
	if (sceCdCbfunc_num == 1)
		return *(volatile unsigned int *)((unsigned int)_Read_cur_pos | 0x20000000);
	return 0;
}

/**
 * Reads a list of sector runs into EE memory.
 *
 * @behavior Takes at most 64 records and writes back the data cache of every EE
 *   destination first. An address with bit 0 set is skipped by the cache pass.
 * @param blocks records of sector, sector count and address, ended by 0xffffffff
 * @param source drive settings
 * @return 1 when the request was sent, else 0
 */
int sceCdReadChain(unsigned int *blocks, struct read_mode *source)
{
	int i;
	int end;
	int bytes;

	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(3))
		return 0;
	if (CD_debug > 0)
		printf(chainStart);
	for (i = 0; i < 192; i++, blocks++) {
		if (*blocks == 0xffffffff)
			break;
		_rdc_data.words[i] = *blocks;
	}
	end = i / 3 * 3;
	_rdc_data.words[end] = 0xffffffff;
	_rdc_data.words[end + 1] = 0xffffffff;
	_rdc_data.words[end + 2] = 0xffffffff;
	_rdc_data.mode.tries = source->tries;
	_rdc_data.mode.speed = source->speed;
	_rdc_data.mode.pattern = source->pattern;
	_rdc_data.position = _Read_cur_pos;
	switch (source->pattern) {
	case 0:
		bytes = 2048;
		break;
	case 1:
		bytes = 2328;
		break;
	case 2:
		bytes = 2340;
		break;
	default:
		bytes = 2048;
		break;
	}
	_Read_cur_pos[0] = 0;
	if (CD_debug > 0)
		printf(chainData);
	for (i = 1; i < end; i += 3) {
		if (!(_rdc_data.words[i + 1] & 1)) {
			unsigned int address;

			if (CD_debug > 0)
				printf(chainBlock, _rdc_data.words[i + 1], _rdc_data.words[i] * bytes);
			address = _rdc_data.words[i + 1];
			sceSifWriteBackDCache((void *)address, _rdc_data.words[i] * bytes);
		}
	}
	sceSifWriteBackDCache(&_rdc_data, 24);
	sceSifWriteBackDCache(_Read_cur_pos, 4);
	if (CD_debug > 0)
		printf(chainSend);
	sceCdCbfunc_num = 1;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 15, 1, &_rdc_data, sizeof(_rdc_data), 0, 0, cd_callback,
			  (void *)&sceCdCbfunc_num) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	if (CD_debug > 0)
		printf(iopText);
	SignalSema(ncmd_semid);
	return 1;
}

/**
 * Starts an asynchronous sector read into EE memory.
 *
 * @behavior Returns before the data arrives; callers MUST use sceCdSync or a callback.
 * @param sector first sector
 * @param count sector count
 * @param destination EE buffer
 * @param mode drive settings
 * @return 1 when the request was sent, else 0
 */
int sceCdRead(unsigned int sector, unsigned int count, void *destination, struct read_mode *mode)
{
	unsigned int bytes;

	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(4))
		return 0;
	_rd_data.sector = sector;
	_rd_data.count = count;
	_rd_data.buffer = destination;
	_rd_data.mode.tries = mode->tries;
	_rd_data.mode.speed = mode->speed;
	_rd_data.mode.pattern = mode->pattern;
	_rd_data.edges = _rd_intr_data;
	_rd_data.position = _Read_cur_pos;
	switch (mode->pattern) {
	case 0:
		bytes = count * 2048;
		break;
	case 1:
		bytes = count * 2328;
		break;
	case 2:
		bytes = count * 2340;
		break;
	default:
		bytes = count * 2048;
		break;
	}
	_Read_cur_pos[0] = 0;
	sceSifWriteBackDCache(destination, bytes);
	sceSifWriteBackDCache(_rd_intr_data, 144);
	sceSifWriteBackDCache(&_rd_data, sizeof(_rd_data));
	sceSifWriteBackDCache(_Read_cur_pos, 4);
	if (CD_debug > 0)
		printf(readStart);
	sceCdCbfunc_num = 1;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 1, 1, &_rd_data, sizeof(_rd_data), 0, 0, cd_read_intr, _rd_intr_data) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	if (CD_debug > 0)
		printf(iopText);
	SignalSema(ncmd_semid);
	return 1;
}

/* The EE issues the first store before finishing the request address. */
__asm__(".macro addiu reg,base,imm\n.purgem addiu\n"
	".ifc \\reg,$16\n.macro sw value,location\n.purgem sw\n"
	"sw \\value,\\location\naddiu \\reg,\\base,\\imm\n.endm\n"
	".else\naddiu \\reg,\\base,\\imm\n.endif\n.endm");

/**
 * Starts an asynchronous sector read into IOP memory.
 *
 * @behavior Same request as sceCdRead with no EE cache work.
 * @param sector first sector
 * @param count sector count
 * @param buffer IOP destination address
 * @param mode drive settings
 * @return 1 when the request was sent, else 0
 * @note The file scope assembler macro above this function, not hardware code, puts the first
 *   request store before the request address is finished. Plain C stores tried kept the
 *   other order.
 */
int sceCdReadIOPm(unsigned int sector, unsigned int count, void *buffer, struct read_mode *mode)
{
	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(5))
		return 0;
	_rd_data.sector = sector;
	_rd_data.count = count;
	_rd_data.buffer = buffer;
	_rd_data.mode.tries = mode->tries;
	_rd_data.mode.speed = mode->speed;
	_rd_data.mode.pattern = mode->pattern;
	_rd_data.edges = _rd_intr_data;
	_rd_data.position = _Read_cur_pos;
	sceSifWriteBackDCache(&_rd_data, sizeof(_rd_data));
	sceCdCbfunc_num = 1;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 13, 1, &_rd_data, sizeof(_rd_data), 0, 0,
			  cd_callback, (void *)&sceCdCbfunc_num) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	if (CD_debug > 0)
		printf(iopText);
	SignalSema(ncmd_semid);
	return 1;
}

/**
 * Reads the table of contents of the disc.
 *
 * @behavior Copies 1024 bytes, or 2064 when the IOP reports the longer table.
 * @param output buffer of at least 2064 bytes
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int sceCdGetToc(void *output)
{
	int result;

	if (!ncmd_prechk(8))
		return 0;
	_gt_data[0] = tocbf;
	sceSifWriteBackDCache(tocbf, 2064);
	sceSifWriteBackDCache(_gt_data, 12);
	sceCdCbfunc_num = 3;
	if (sceSifCallRpc(cdrd, 4, 0, _gt_data, 12, ncmdrdata, 8, 0, 0) < 0) {
		sceCdCbfunc_num = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	sceCdCbfunc_num = 0;
	result = ncmdrdata[0];
	if (!ncmdrdata[1])
		__builtin_memcpy(output, (void *)((unsigned int)tocbf | 0x20000000), 1024);
	else
		__builtin_memcpy(output, (void *)((unsigned int)tocbf | 0x20000000), 2064);
	SignalSema(ncmd_semid);
	return result;
}

/**
 * Moves the pickup to a sector.
 *
 * @behavior Completes asynchronously as function 4.
 * @param sector target sector
 * @return 1 when the request was sent, else 0
 */
int sceCdSeek(unsigned int sector)
{
	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(9))
		return 0;
	_lbn_prm[0] = sector;
	sceSifWriteBackDCache(_lbn_prm, 4);
	sceCdCbfunc_num = 4;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 5, 1, _lbn_prm, 4, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	SignalSema(ncmd_semid);
	return 1;
}

/**
 * Spins the disc up.
 *
 * @behavior Completes asynchronously as function 5.
 * @return 1 when the request was sent, else 0
 */
int sceCdStandby(void)
{
	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(10))
		return 0;
	sceCdCbfunc_num = 5;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 6, 1, 0, 0, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	SignalSema(ncmd_semid);
	return 1;
}

/**
 * Stops the disc.
 *
 * @behavior Completes asynchronously as function 6.
 * @return 1 when the request was sent, else 0
 */
int sceCdStop(void)
{
	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(11))
		return 0;
	sceCdCbfunc_num = 6;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 7, 1, 0, 0, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	SignalSema(ncmd_semid);
	return 1;
}

/**
 * Pauses the drive.
 *
 * @behavior Completes asynchronously as function 7.
 * @return 1 when the request was sent, else 0
 */
int sceCdPause(void)
{
	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(12))
		return 0;
	sceCdCbfunc_num = 7;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 8, 1, 0, 0, 0, 0, cd_callback, (void *)&sceCdCbfunc_num) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
		return 0;
	}
	SignalSema(ncmd_semid);
	return 1;
}


/**
 * Waits for or polls the pending N command.
 *
 * @behavior Mode 0 MUST block until it finishes.
 * @param mode 0 to wait, nonzero to poll
 * @return 1 when polling and still busy, else 0
 */
int sceCdSync(int mode)
{
	if (!mode) {
		if (CD_debug > 0)
			printf(syncText);
		while (c_cb_sem || sceSifCheckStatRpc(cdrd))
			;
		return 0;
	}
	if (c_cb_sem || sceSifCheckStatRpc(cdrd))
		return 1;
	return 0;
}

/**
 * Waits for or polls the pending S command.
 *
 * @behavior Mode 0 MUST block until it finishes.
 * @param mode 0 to wait, nonzero to poll
 * @return the busy state when polling, else 0
 */
int sceCdSyncS(int mode)
{
	if (!mode) {
		if (CD_debug > 0)
			printf(syncSText);
		while (sceSifCheckStatRpc(cdrc))
			;
		return 0;
	}
	return sceSifCheckStatRpc(cdrc);
}


/**
 * Takes the S command channel before a drive request.
 *
 * @behavior MUST be paired with a SignalSema of scmd_semid when it returns 1. Binds the
 *   S command server on first use.
 * @param command number recorded for the busy message
 * @return 1 with the semaphore held, 0 when busy
 */
int scmd_prechk(int command)
{
	int delay;

	cmd_sem_init();
	if (scmd_semid != PollSema(scmd_semid)) {
		if (CD_debug > 0)
			printf(sBusy, command, scmd_sema_keep_cmd);
		return 0;
	}
	scmd_sema_keep_cmd = command;
	ReferThreadStatus(my_thid, my_th_info);
	if (sceCdSyncS(1)) {
		SignalSema(scmd_semid);
		return 0;
	}
	sceSifInitRpc(0);
	if (_scmd_bind < 0) {
		for (;;) {
			if (sceSifBindRpc(cdrc, 0x80000593, 0) < 0) {
				if (CD_debug > 0)
					printf(sError);
				delay = 0x100000;
				while (delay--)
					;
				continue;
			}
			if (*(int *)(cdrc + 36))
				break;
			delay = 0x100000;
			while (delay--)
				;
		}
		_scmd_bind = 0;
	}
	return 1;
}


/**
 * Initializes or shuts down the disc library.
 *
 * @behavior Binds the init server, forgets every other binding and sends the mode.
 *   Mode 5 releases the semaphores; every other mode creates them and
 *   registers for power off.
 * @param requested init mode
 * @return 1 on success, 0 when busy or on RPC failure
 * @note Not hardware code. The assembly keeps copied address high halves and the order of the
 *   binding resets. The plain C tried did not match.
 */
int sceCdInit(int requested)
{
	int *send;
	register int delay __asm__("$2");
	int mode = requested;
	int result;
	int code;
	int *response;
	char *client;
	register unsigned int modePage __asm__("$20");
	register int *input __asm__("$19");
	unsigned int bindPage;
	unsigned int countPage;
	unsigned int tmp;
	unsigned int bind;
	register int debugPage __asm__("$22");
	int reset;
	int current;
	unsigned int thread;
	register unsigned int threadPage __asm__("$7");
	register unsigned int seqPage __asm__("$8");
	unsigned int initial;
	unsigned int sf;
	unsigned int rd;
	unsigned int ncmd;
	unsigned int scmd;
	unsigned int dr;
	unsigned int bk;
	unsigned int icmd;
	unsigned int errorPage;
	unsigned int clientPage;
	unsigned int responsePage;
	unsigned int ptr;
	int flag;
	unsigned int seq;
	unsigned int format;

	if (sceCdSyncS(1))
		return 0;
	__asm__ volatile(".macro jal call\n.purgem jal\n"
		".macro daddu d,a,z\n.purgem daddu\ndaddu \\d,\\a,\\z\njal \\call\n.endm\n.endm");
	sceSifInitRpc(0);
	__asm__ volatile("lui %0,%%hi(_i_mode)" : "=r"(modePage));
	__asm__ volatile("addiu %0,%1,%%lo(_i_mode)" : "=r"(input) : "r"(modePage));
	/* Reset every RPC binding before asking the IOP for the init client. */
	thread = GetThreadId();
	__asm__ volatile("lui %0,%%hi(CD_debug)" : "=r"(debugPage));
	__asm__ volatile("lui %0,%%hi(c_cnt)" : "=r"(tmp));
	__asm__ volatile("lui %0,%%hi(my_thid)" : "=r"(threadPage));
	__asm__ volatile("lw %0,%%lo(c_cnt)(%1)" : "=r"(current) : "r"(tmp) : "memory");
	reset = -1;
	__asm__ volatile("lui %0,%%hi(_it_bind)" : "=r"(bind));
	__asm__ volatile("lui %0,%%hi(Init_seq)" : "=r"(seqPage));
	current++;
	initial = 1;
	__asm__ volatile("lui %0,%%hi(_sf_bind)" : "=r"(sf));
	__asm__ volatile("lui %0,%%hi(_rd_bind)" : "=r"(rd));
	__asm__ volatile("lui %0,%%hi(_ncmd_bind)" : "=r"(ncmd));
	__asm__ volatile("lui %0,%%hi(_scmd_bind)" : "=r"(scmd));
	__asm__ volatile("lui %0,%%hi(_scmd_dr_bind)" : "=r"(dr));
	__asm__ volatile("lui %0,%%hi(_scmd_bk_bind)" : "=r"(bk));
	__asm__ volatile("lui %0,%%hi(_icmd_bind)" : "=r"(icmd));
	__asm__ volatile("sw %0,%%lo(my_thid)(%1)" : : "r"(thread), "r"(threadPage) : "memory");
	__asm__ volatile("lui %0,%%hi(cdit)" : "=r"(clientPage));
	__asm__ volatile("sw %0,%%lo(_icmd_bind)(%1)" : : "r"(reset), "r"(icmd) : "memory");
	__asm__ volatile("sw %0,%%lo(Init_seq)(%1)" : : "r"(initial), "r"(seqPage) : "memory");
	__asm__ volatile("daddu %0,%1,$0" : "=r"(countPage) : "r"(tmp));
	__asm__ volatile("sw %0,%%lo(_sf_bind)(%1)" : : "r"(reset), "r"(sf) : "memory");
	__asm__ volatile("daddu %0,%1,$0" : "=r"(bindPage) : "r"(bind));
	__asm__ volatile("sw %0,%%lo(_rd_bind)(%1)" : : "r"(reset), "r"(rd) : "memory");
	__asm__ volatile("addiu %0,%1,%%lo(cdit)" : "=r"(client) : "r"(clientPage));
	__asm__ volatile("sw %0,%%lo(_ncmd_bind)(%1)" : : "r"(reset), "r"(ncmd) : "memory");
	__asm__ volatile("lui %0,%%hi(initError)" : "=r"(errorPage));
	__asm__ volatile("sw %0,%%lo(_scmd_bind)(%1)" : : "r"(reset), "r"(scmd) : "memory");
	__asm__ volatile("sw %0,%%lo(_scmd_dr_bind)(%1)" : : "r"(reset), "r"(dr) : "memory");
	__asm__ volatile("sw %0,%%lo(_scmd_bk_bind)(%1)" : : "r"(reset), "r"(bk) : "memory");
	__asm__ volatile("sw %0,%%lo(c_cnt)(%1)" : : "r"(current), "r"(tmp) : "memory");
	__asm__ volatile("sw %0,%%lo(_it_bind)(%1)" : : "r"(reset), "r"(bind) : "memory");
	__asm__ volatile(".p2align 3");
bind_client:
	{
		result = sceSifBindRpc(client, 0x80000592, 0);
		if (result < 0) {
			int count;
			__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(delay) : "r"(debugPage) : "memory");
			__asm__("lw %0,%%lo(c_cnt)(%1)" : "=r"(count) : "r"(countPage) : "memory");
			if (delay > 0) {
				__asm__ volatile("addiu %0,%1,%%lo(initError)" : "=r"(format) : "r"(errorPage));
				printf((const char *)format, result, count);
			}
			__asm__ volatile("" ::: "memory");
			delay = 0x100000;
			RPC_BIND_DELAY(delay);
			goto bind_client;
		}
		if (!*(int *)(client + 36))
			goto retry;
		{
			send = input;
			__asm__("" : "+r"(send));
			__asm__ volatile("sw $0,%%lo(_it_bind)(%0)" : : "r"(bindPage) : "memory");
			__asm__ volatile("sw %0,%%lo(_i_mode)(%1)" : : "r"(mode), "r"(modePage) : "memory");
			sceSifWriteBackDCache(send, 4);
			__asm__ volatile("lui %0,%%hi(scmdrdata)" : "=r"(responsePage));
			__asm__ volatile(".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,\\src,\\z\n"
				"addiu %0,%1,%%lo(scmdrdata)\n.endm" : "=r"(response) : "r"(responsePage));
			/* Load the sequence page in the RPC success branch slot. */
			__asm__(".macro jal rpc\n.purgem jal\njal \\rpc\n"
				".macro daddu d,s,z\n.purgem daddu\ndaddu \\d,\\s,\\z\n"
				"bgez $2,9f\nlui $2,%hi(Init_seq)\n"
				".macro bgez r,target\n.purgem bgez\n.endm\n"
				".macro lui d,h\n.purgem lui\n.endm\n.endm\n.endm");
			if (sceSifCallRpc(client, 0, 0, input, 4, response, 16, 0, 0) < 0) {
				__asm__ volatile("lui %0,%%hi(Init_seq)" : "=r"(seq));
				__asm__ volatile("sw $0,%%lo(Init_seq)(%0)" : : "r"(seq) : "memory");
				return 0;
			}
			goto response_ready;
		}
	retry:
		delay = 0x100000;
		while (delay--)
			;
		goto bind_client;
	}
response_ready:
	__asm__ volatile("9:");
	ptr = (unsigned int)(response + 3);
	ptr |= 0x20000000;
	__asm__ volatile("" : "+r"(ptr));
	flag = 255;
	/* The non-debug case skips the second load of the sequence page. */
	__asm__(".macro bne value,test,end\n.purgem bne\nbne \\value,\\test,8f\n"
		"lui $2,%hi(Init_seq)\n.endm");
	code = *(int *)ptr;
	if (code != flag) {
		if (code == 254)
			CD_debug = 1;
	}
	__asm__ volatile("lui %0,%%hi(Init_seq)" : "=r"(seq));
	__asm__ volatile("8: sw $0,%%lo(Init_seq)(%0)" : : "r"(seq) : "memory");
	if (mode < 0)
		goto start;
	if (mode < 2)
		goto start;
	switch (mode) {
	case 5:
		if (CD_debug > 0)
			printf(initExit);
		cdvd_exit();
		flag = -1;
		ncmd_semid = flag;
		scmd_semid = flag;
		__asm__ volatile("lui %0,%%hi(cb_semid)" : "=r"(seq));
		__asm__ volatile("sw %0,%%lo(cb_semid)(%1)" : : "r"(flag), "r"(seq) : "memory");
		return 1;
	start:
	default:
		cmd_sem_init();
		PowerOffCB();
	}
	return 1;
}

/**
 * Asks the disk ready server for the drive state.
 *
 * @behavior Sends the mode to the server, binding it on first use.
 * @param requested mode passed to the server
 * @return the server result, or 6 when busy or on failure; -1 when a busy or failed call used mode 8
 */
int sceCdDiskReady(int requested)
{
	int delay;
	int poll;

	if (CD_debug > 0)
		printf(readyStart);
	cmd_sem_init();
	poll = PollSema(scmd_semid);
	if (scmd_semid != poll)
		return 6;
	if (sceCdSyncS(1)) {
		SignalSema(scmd_semid);
		return requested != 8 ? 6 : -1;
	}
	sceSifInitRpc(0);
	if (_scmd_dr_bind < 0) {
		for (;;) {
			if (sceSifBindRpc(cddr, 0x8000059a, 0) < 0) {
				if (CD_debug > 0)
					printf(readyError);
				delay = 0x100000;
				while (delay--)
					;
				continue;
			}
			if (*(int *)(cddr + 36))
				break;
			delay = 0x100000;
			while (delay--)
				;
		}
		_scmd_dr_bind = 0;
	}
	_dr_mode = requested;
	sceSifWriteBackDCache(&_dr_mode, 4);
	if (sceSifCallRpc(cddr, 0, 0, &_dr_mode, 4, scmdrdata, 4, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return requested != 8 ? 6 : -1;
	}
	if (CD_debug > 0)
		printf(readyEnd);
	SignalSema(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}
/**
 * Aborts the pending N command.
 *
 * @behavior Sends S command function 22.
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int sceCdBreak(void)
{
	if (!scmd_prechk(30))
		return 0;
	sceCdCbfunc_num = 8;
	if (sceSifCallRpc(cdrc, 22, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SignalSema(scmd_semid);
		sceCdCbfunc_num = 0;
		return 0;
	}
	sceCdCbfunc_num = 0;
	SignalSema(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}

/**
 * Reads the type of the inserted disc.
 *
 * @behavior Sends S command function 3.
 * @return the disc type code, or 0 when busy or on RPC failure
 */
int sceCdGetDiskType(void)
{
	if (!scmd_prechk(1))
		return 0;
	if (sceSifCallRpc(cdrc, 3, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return 0;
	}
	SignalSema(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}

/**
 * Reads the drive status.
 *
 * @behavior Sends S command function 12.
 * @return the status code, or -1 when busy or on RPC failure
 */
int sceCdStatus(void)
{
	int result;

	if (!scmd_prechk(2))
		return -1;
	if (sceSifCallRpc(cdrc, 12, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return -1;
	}
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	if (CD_debug > 1)
		printf(statusText);
	return result;
}

/**
 * Reads the last drive error.
 *
 * @behavior Sends S command function 4.
 * @return the error code, or -1 when busy or on RPC failure
 */
int sceCdGetError(void)
{
	if (!scmd_prechk(3))
		return -1;
	if (sceSifCallRpc(cdrc, 4, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return -1;
	}
	SignalSema(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}

/**
 * Reads the console ID block.
 *
 * @behavior Sends S command function 6 and copies 8 bytes.
 * @param data buffer of at least 8 bytes
 * @param status receives the drive status word
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int _sceCdRI(void *data, int *status)
{
	int result;

	if (!scmd_prechk(4))
		return 0;
	if (sceSifCallRpc(cdrc, 6, 0, 0, 0, scmdrdata, 16, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return 0;
	}
	__builtin_memcpy(data, (void *)((unsigned int)&scmdrdata[2] | 0x20000000), 8);
	*status = *(int *)((unsigned int)&scmdrdata[1] | 0x20000000);
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	return result;
}

/**
 * Reads the console model name block.
 *
 * @behavior Sends S command function 26 and copies 16 bytes.
 * @param data buffer of at least 16 bytes
 * @param status receives the drive status word
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int _sceCdRM(void *data, int *status)
{
	int result;

	if (!scmd_prechk(5))
		return 0;
	if (sceSifCallRpc(cdrc, 26, 0, 0, 0, scmdrdata, 24, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return 0;
	}
	__builtin_memcpy(data, (void *)((unsigned int)&scmdrdata[2] | 0x20000000), 16);
	*status = *(int *)((unsigned int)&scmdrdata[1] | 0x20000000);
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	return result;
}

/**
 * Tells the drive which media kind is used.
 *
 * @behavior Sends S command function 34.
 * @param mode media mode
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int sceCdMmode(int mode)
{
	int result;

	if (!scmd_prechk(34))
		return 0;
	_mmode[0] = mode;
	sceSifWriteBackDCache(_mmode, 4);
	if (sceSifCallRpc(cdrc, 34, 0, _mmode, 4, scmdrdata, 4, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return 0;
	}
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	return result;
}

/**
 * Reads the real time clock.
 *
 * @behavior Sends S command function 1 and copies 8 bytes.
 * @param clock buffer of at least 8 bytes
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int sceCdReadClock(void *clock)
{
	int result;

	if (!scmd_prechk(15))
		return 0;
	if (CD_debug > 0)
		printf(readClockText);
	if (sceSifCallRpc(cdrc, 1, 0, 0, 0, scmdrdata, 16, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return 0;
	}
	__builtin_memcpy(clock, (void *)((unsigned int)&scmdrdata[1] | 0x20000000), 8);
	if (CD_debug > 0)
		printf(clockResultText);
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	return result;
}

/**
 * Sends a tray request to the drive.
 *
 * @behavior Sends S command function 5.
 * @param mode tray operation
 * @param count receives the tray count, may be null
 * @return the IOP result, or -1 when busy or on RPC failure
 */
int sceCdTrayReq(int mode, unsigned int *count)
{
	int result;

	if (!scmd_prechk(26))
		return -1;
	TrayReq[0] = mode;
	sceSifWriteBackDCache(TrayReq, 4);
	if (sceSifCallRpc(cdrc, 5, 0, TrayReq, 4, scmdrdata, 8, 0, 0) < 0) {
		SignalSema(scmd_semid);
		return -1;
	}
	if (count)
		*count = *(unsigned int *)((unsigned int)&scmdrdata[1] | 0x20000000);
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	return result;
}

/**
 * Sets up a disc stream buffer.
 *
 * @behavior Stream command 5.
 * @param size buffer size in sectors
 * @param banks bank count
 * @param buf IOP buffer address
 * @return the sceCdStream result
 */
int sceCdStInit(unsigned int size, unsigned int banks, void *buf)
{
	stm_status = 0;
	return sceCdStream(size, banks, buf, 5, &dum_mode);
}

/**
 * Starts streaming from a sector.
 *
 * @behavior Stream command 1.
 * @param sector start sector
 * @param mode drive settings
 * @return the sceCdStream result
 */
int sceCdStStart(unsigned int sector, struct read_mode *mode)
{
	stm_status = 1;
	return sceCdStream(sector, 0, 0, 1, mode);
}

/**
 * Moves the stream to a sector.
 *
 * @behavior Stream command 4.
 * @param sector target sector
 * @return the sceCdStream result
 */
int sceCdStSeek(unsigned int sector)
{
	return sceCdStream(sector, 0, 0, 4, &dum_mode);
}

/**
 * Stops the stream.
 *
 * @behavior Stream command 3.
 * @return the sceCdStream result
 */
int sceCdStStop(void)
{
	stm_status = 0;
	return sceCdStream(0, 0, 0, 3, &dum_mode);
}


/**
 * Reads streamed sectors into EE memory.
 *
 * @behavior A nonzero mode MUST loop until all sectors arrive or an error leaves none;
 *   mode 0 takes only what is buffered.
 * @param wanted sector count
 * @param buffer EE buffer of wanted * 2048 bytes
 * @param mode 0 to poll, nonzero to block
 * @param error receives the last error code, 0 for none; not written when there is no stream
 * @return the sector count read, or 0 with no stream
 * @hazard error is written without a null check once a stream is active.
 * @note The arguments are reused after each request: wanted holds its error code, and in the
 *   blocking loop mode holds the sectors it returned.
 * @note Not hardware code. The first debug flag read stays pinned to $3, because plain C loaded
 *   it into $2. Removing the two file scope macros above also broke the match.
 */
unsigned int sceCdStRead(unsigned int wanted, unsigned char *buffer, int mode, unsigned int *error)
{
	unsigned int total = wanted;
	unsigned int count;
	unsigned int last;
	unsigned int result;

	if (CD_debug > 0)
		printf(stReadStart, wanted);
	if (!stm_status)
		return 0;
	last = 0;
	count = 0;
	sceSifWriteBackDCache(buffer, wanted << 11);
	if (mode) {
		do {
			result = sceCdStream(0, total - count, buffer + (count << 11), 2, &dum_mode);
			mode = result & 0xffff;
			wanted = result >> 16;
			count += mode;
			if (wanted) {
				last = wanted;
				if (CD_debug > 0)
					printf(stReadError, count, mode, total, wanted);
			}
		} while (count != total && (!wanted || mode));
		if (CD_debug > 0)
			printf(stReadEnd);
		*error = last;
	} else {
		result = sceCdStream(0, wanted, buffer, 2, &dum_mode);
		count = result & 0xffff;
		wanted = result >> 16;
		*error = wanted;
	}
	return count;
}

/**
 * Pauses the stream.
 *
 * @behavior Stream command 7.
 * @return the sceCdStream result
 */
int sceCdStPause(void)
{
	stm_status = 0;
	if (CD_debug > 0)
		printf("sceCdStPause call\n");
	return sceCdStream(0, 0, 0, 7, &dum_mode);
}

/**
 * Resumes a paused stream.
 *
 * @behavior Stream command 8.
 * @return the sceCdStream result
 */
int sceCdStResume(void)
{
	stm_status = 1;
	if (CD_debug > 0)
		printf("sceCdStResume call\n");
	return sceCdStream(0, 0, 0, 8, &dum_mode);
}

/**
 * Reads how many sectors the stream holds.
 *
 * @behavior Stream command 6.
 * @return the sceCdStream result
 */
int sceCdStStat(void)
{
	if (CD_debug > 0)
		printf("sceCdStStat call\n");
	return sceCdStream(0, 0, 0, 6, &dum_mode);
}

/**
 * Sends one streaming command to the IOP.
 *
 * @behavior Sends N command function 9 with the stream request.
 * @param start start sector
 * @param size sector count or size, by command
 * @param buf buffer address
 * @param cmd stream operation number
 * @param mode drive settings, or null to keep the last ones
 * @return the IOP result, or 0 when busy or on RPC failure
 */
int sceCdStream(unsigned int start, unsigned int size, void *buf, int cmd, struct read_mode *mode)
{
	int result;

	if (!ncmd_prechk(15))
		return 0;
	if (CD_debug > 0)
		printf(streamStart);
	_rs_data.sector = start;
	_rs_data.size = size;
	_rs_data.buffer = buf;
	_rs_data.command = cmd;
	if (mode) {
		_rs_data.mode.tries = mode->tries;
		_rs_data.mode.speed = mode->speed;
		_rs_data.mode.pattern = mode->pattern;
	}
	if (*(volatile int *)&CD_debug > 0)
		printf(streamSend);
	sceSifWriteBackDCache(&_rs_data, sizeof(_rs_data));
	if (sceSifCallRpc(cdrd, 9, 0, &_rs_data, sizeof(_rs_data), ncmdrdata, 4, 0, 0) < 0) {
		SignalSema(ncmd_semid);
		return 0;
	}
	if (CD_debug > 0)
		printf(iopText);
	{
		int sem = ncmd_semid;

		result = *(int *)((unsigned int)ncmdrdata | 0x20000000);
		SignalSema(sem);
	}
	return result;
}
const char streamStart[] = "call cdreadstm call\n";
const char streamSend[] = "call cdreadstm cmd\n";
