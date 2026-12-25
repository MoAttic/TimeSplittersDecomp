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
 * @note Not hardware code. The assembly keeps a copy of an address high half in a second
 *   register. Plain C from ee-gcc 2.9 folds that copy away, so it did not match.
 */
void cd_callback(void *arg)
{
	unsigned int high;
	unsigned int tmp;
	register int number __asm__("$2");
	int *target;
	int init;
	register int *seq __asm__("$4");

	__asm__("lui %0,%%hi(sceCdCbfunc_num)" : "=r"(tmp));
	__asm__("lui %0,%%hi(sceCdCbfunc_number)" : "=r"(target));
	high = tmp;
	__asm__("" : "+r"(high));
	number = *(int *)arg;
	__asm__("lui %0,%%hi(Init_seq)" : "=r"(seq) : "r"(number));
	__asm__ volatile("sw %0,%%lo(sceCdCbfunc_num)(%1)" : : "r"(number), "r"(tmp) : "memory");
	__asm__ volatile("lw %0,%%lo(sceCdCbfunc_num)(%1)" : "=r"(number) : "r"(tmp) : "memory");
	__asm__ volatile("sw %0,%%lo(sceCdCbfunc_number)(%1)" : : "r"(number), "r"(target) : "memory");
	__asm__ volatile("lw %0,%%lo(Init_seq)(%1)" : "=r"(init) : "r"(seq) : "memory");
	if (init) {
		__asm__ volatile("lw %0,%%lo(sceCdCbfunc_num)(%1)" : "=r"(init) : "r"(high) : "memory");
		if (init != 11)
			goto signal;
		__asm__ volatile("sw $0,%%lo(sceCdCbfunc_num)(%0)" : : "r"(high) : "memory");
		c_cb_sem = 0;
		return;
	}
signal:
	iSignalSema(ncmd_semid);
	if (cb_thid && sceCdCbfunc)
		iSignalSema(cb_semid);
	else
		c_cb_sem = 0;
	__asm__ volatile("sw $0,%%lo(sceCdCbfunc_num)(%0)" : : "r"(high) : "memory");
}

/**
 * Runs user callbacks on their own thread.
 *
 * @behavior Waits on the callback semaphore, calls the user callback with the function
 *   number, runs PowerOffCB for function 11 and clears the busy flag.
 * @bug cdvd_exit asks the thread to stop with -1, but the loop exits only on 1.
 * @note Not hardware code. The assembly keeps address high halves in chosen registers across
 *   the loop. The plain C loop tried did not match.
 */
void _Cdvd_cbLoop(void)
{
	int exitCommand;
	register int debugPage __asm__("$23");
	int textPage;
	int logPage;
	register int powerCommand __asm__("$20");
	int busyPage;
	register int numberPage __asm__("$18");
	unsigned int page;

	exitCommand = 1;
	__asm__("lui %0,%%hi(CD_debug)" : "=r"(debugPage));
	__asm__("lui %0,%%hi(callbackText)" : "=r"(textPage));
	__asm__("lui %0,%%hi(sceCdCbfunc)" : "=r"(logPage));
	powerCommand = 11;
	__asm__("lui %0,%%hi(c_cb_sem)" : "=r"(busyPage));
	__asm__("lui %0,%%hi(sceCdCbfunc_number)" : "=r"(numberPage));
	__asm__ volatile("lui %0,%%hi(cb_semid)" : "=r"(page));
	for (;;) {
		callback func;
		unsigned int funcPage;
		unsigned int argPage;
		int sem;
		int command;
		int arg;
		register int number __asm__("$2");

		__asm__("lw %0,%%lo(cb_semid)(%1)" : "=r"(sem) : "r"(page) : "memory");
		__asm__ volatile("lui %0,%%hi(sceCdCbfunc)" : "=r"(funcPage));
		__asm__ volatile("lui %0,%%hi(sceCdCbfunc_number)" : "=r"(argPage));
		WaitSema(sem);
		__asm__ volatile("lui %0,%%hi(sceCdCbfunc_num)" : "=r"(page));
		__asm__("lw %0,%%lo(sceCdCbfunc_num)(%1)" : "=r"(command) : "r"(page) : "memory");
		__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(number) : "r"(debugPage) : "memory");
		if (command == exitCommand) {
			__asm__ volatile("sw $0,%%lo(c_cb_sem)(%0)" : : "r"(busyPage) : "memory");
			/* Complete the semaphore store before issuing the exit call. */
			__asm__ volatile("1:");
			ExitThread();
			__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(number) : "r"(debugPage) : "memory");
		}
		if (number > 0) {
			int value;
			register const char *format __asm__("$4");
			register callback logged __asm__("$5");

			__asm__("addiu %0,%1,%%lo(callbackText)" : "=r"(format) : "r"(textPage));
			__asm__("lw %0,%%lo(sceCdCbfunc)(%1)" : "=r"(logged) : "r"(logPage) : "memory");
			__asm__("lw %0,%%lo(sceCdCbfunc_number)(%1)" : "=r"(value) : "r"(numberPage) : "memory");
			printf(format, logged, value);
		}
		__asm__("lw %0,%%lo(sceCdCbfunc)(%1)" : "=r"(func) : "r"(funcPage) : "memory");
		if (func) {
			__asm__("lw %0,%%lo(sceCdCbfunc_number)(%1)" : "=r"(number) : "r"(numberPage) : "memory");
			if (number) {
				__asm__("lw %0,%%lo(sceCdCbfunc_number)(%1)" : "=r"(arg) : "r"(argPage) : "memory");
				func(arg);
			}
		}
		__asm__("lw %0,%%lo(sceCdCbfunc_number)(%1)" : "=r"(number) : "r"(numberPage) : "memory");
		if (number == powerCommand)
			PowerOffCB();
		__asm__ volatile("sw $0,%%lo(c_cb_sem)(%0)" : : "r"(busyPage) : "memory");
		__asm__ volatile("lui %0,%%hi(cb_semid)" : "=r"(page));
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
 * @note Not hardware code. The assembly keeps a copy of each source base and two branch delay
 *   slots. The plain C forms tried kept neither and did not match.
 */
void cd_read_intr(void *arg)
{
	struct read_edges *edges = (struct read_edges *)((unsigned int)arg | 0x20000000);
	char *dst;
	int i;
	unsigned int high;
	register char *src __asm__("$8");
	register char *base __asm__("$2");
	int count;
	register void *callback_id __asm__("$4");

	count = edges->first_size;
	/* The two guards fill their delay slots with the two addresses. */
	__asm__(".macro blez size,target\n.purgem blez\nblez \\size,\\target\n"
		"lui %0,%%hi(sceCdCbfunc_num)\n"
		".macro addu dst,base,offset\n.purgem addu\n"
		".macro blez check,end\n.purgem blez\nblez \\check,\\end\n"
		"addu \\dst,\\base,\\offset\n.endm\n.endm\n.endm"
		: "=r"(high) : "r"(count));
	if (count > 0) {
		dst = edges->first_dest;
		base = edges->first;
		__asm__("" : "+r"(base));
		src = base;
		for (i = 0; i < edges->first_size; i++)
			dst[i] = src[i];
	}
	/* Keep the index reset in the second guard's delay slot. */
	__asm__ volatile(".macro daddu d,s,z\n.purgem daddu\n"
		".macro blez size,target\n.purgem blez\nblez \\size,\\target\n"
		"daddu \\d,\\s,\\z\n.endm\n.endm");
	count = edges->last_size;
	if (count > 0) {
		dst = edges->last_dest;
		base = edges->last;
		__asm__("" : "+r"(base));
		src = base;
		for (i = 0; i < edges->last_size; i++)
			dst[i] = src[i];
	}
	__asm__(".macro j dest\n.purgem j\n.set push\n.set noreorder\nj \\dest\n"
		"addiu %0,%1,%%lo(sceCdCbfunc_num)\n.set pop\n.endm"
		: "=r"(callback_id) : "r"(high));
	cd_callback(callback_id);
}



/**
 * Creates the library semaphores.
 *
 * @behavior Does nothing when both command semaphores exist.
 * @note Not hardware code. The assembly keeps the high half of the scmd_semid address in one
 *   register from before the first test. Plain C forms tried loaded it again and did not
 *   match.
 */
void cmd_sem_init(void)
{
	struct sema_params params;
	register unsigned int high;
	int next;
	register struct sema_params *arg __asm__("$4");
	int first = ncmd_semid;

	/* Keep the semaphore address high half across the creation calls. */
	__asm__("lui %0,%%hi(scmd_semid)" : "=r"(high));
	if (first != -1) {
		int second;
		__asm__("lw %0,%%lo(scmd_semid)(%1)" : "=r"(second) : "r"(high) : "memory");
		if (second != -1)
			return;
	}

	params.option = 0;
	params.initial = 1;
	params.max = 1;
	next = CreateSema(&params);
	arg = &params;
	__asm__("" : "+r"(arg));
	ncmd_semid = next;
	__asm__ volatile("sw %0,%%lo(scmd_semid)(%1)" : : "r"(CreateSema(arg)), "r"(high) : "memory");
	arg = &params;
	params.initial = 0;
	cb_semid = CreateSema(arg);
	c_cb_sem = 0;
}

/**
 * Releases the library semaphores.
 *
 * @behavior Signals the callback thread when one exists, then deletes all three
 *   semaphores.
 * @note Not hardware code. The assembly keeps one copy of the cb_semid address high half
 *   across both calls. Plain C loaded it in each branch and did not match.
 */
void cdvd_exit(void)
{
	unsigned int high;
	int thread = cb_thid;

	__asm__("lui %0,%%hi(cb_semid)" : "=r"(high));
	if (thread) {
		int id;

		sceCdCbfunc_num = -1;
		__asm__("lw %0,%%lo(cb_semid)(%1)" : "=r"(id) : "r"(high) : "memory");
		SignalSema(id);
	}
	DeleteSema(ncmd_semid);
	DeleteSema(scmd_semid);
	__asm__("lw %0,%%lo(cb_semid)(%1)" : "=r"(thread) : "r"(high) : "memory");
	DeleteSema(thread);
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

/* Save the return address after the bind registers and load the client
   page before RPC initialization. The branch slot then saves the bind page. */
__asm__(".macro sd link,slot\n.purgem sd\n"
	".macro sd high,where\n.purgem sd\nsd \\high,\\where\n"
	".macro sd base,offset\n.purgem sd\nsd \\base,\\offset\nsd \\link,\\slot\n"
	"lui \\base,%hi(icmdcd)\n.endm\n.endm\n.endm\n"
	".macro bgez test,label\n.purgem bgez\nbgez \\test,\\label\n"
	".macro lui base,high\n.purgem lui\n.endm\n.endm");

/* Increment the retry count before loading the delay sentinel. */
__asm__(".macro li reg,value\n.purgem li\n"
	".macro addu dst,src,step\n.purgem addu\n"
	"addiu \\dst,\\src,\\step\nli \\reg,\\value\n.endm\n.endm");

/* Keep the retry exit beside its test. The successful bind falls through. */
__asm__(".macro beq test,z,failed\n.purgem beq\nbne \\test,\\z,1f\n"
	".macro daddu dst,src,zero\n.purgem daddu\ndaddu \\dst,\\src,\\zero\n"
	"b 2f\ndaddu $2,$0,$0\n1:\n.endm\n"
	".macro sw val,addr\n.purgem sw\nsw \\val,\\addr\n"
	".macro b next\n.purgem b\n"
	".macro b exit\n.purgem b\n"
	".macro daddu out,src,z\n.purgem daddu\n"
	".macro ld link,slot\n.purgem ld\n2: ld \\link,\\slot\n"
	".endm\n.endm\n.endm\n.endm\n.endm\n.endm");

/**
 * Registers for the power off notice of the IOP.
 *
 * @behavior Binds the server once, then sends function 11 without waiting.
 * @return 1 when the request was sent, 0 when the bind or call fails
 * @note Not hardware code. The assembly keeps a copy of the _icmd_bind address high half and
 *   the second delay loop. Plain C forms tried did not match.
 */
int PowerOffCB(void)
{
	register int delay __asm__("$2");
	int retries;
	char *client;
	int result;
	unsigned int high;
	unsigned int tmp;
	int bound;

	sceSifInitRpc(0);
	__asm__("lui %0,%%hi(_icmd_bind)" : "=r"(tmp));
	__asm__("lw %0,%%lo(_icmd_bind)(%1)" : "=r"(bound) : "r"(tmp) : "memory");
	if (bound < 0) {
		high = tmp;
		retries = 0;
		for (;;) {
			client = icmdcd;
			if (sceSifBindRpc(client, 0x80000596, 0) < 0) {
				if (CD_debug > 0)
					printf(powerError);
				delay = 0x100000;
				while (delay--)
					;
				continue;
			}
			if (*(int *)(client + 36))
				break;
			delay = 0x100000;
			RPC_BIND_DELAY(delay);
			if (retries++ > 16)
				return 0;
		}
		__asm__ volatile("sw $0,%%lo(_icmd_bind)(%0)" : : "r"(high) : "memory");
	}
	__asm__ volatile("" ::: "memory");
	func_num = 11;
	result = sceSifCallRpc(icmdcd, 1, 1, 0, 0, 0, 0, cd_callback, &func_num);
	{
		int failed = -1;
		return failed < result;
	}
}




/* Interleave the semaphore page setup with the saved registers.
   The last save belongs to the semaphore initialization call. */
__asm__(".macro save_search\n.macro sd reg,slot\n.purgem sd\n"
	".ifc \\reg,$23\n"
	".macro sd next,at\n.purgem sd\n"
	".macro sd client,where\n.purgem sd\n"
	".macro sd debug,offset\n.purgem sd\n"
	".macro sd request,address\n.purgem sd\n"
	".macro jal call\n.purgem jal\nsd \\reg,\\slot\n"
	".macro daddu dest,src,z\n.purgem daddu\ndaddu \\dest,\\src,\\z\n"
	"sd \\next,\\at\nsd \\client,\\where\nsd \\debug,\\offset\n"
	"jal \\call\nsd \\request,\\address\n"
	".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n"
	".else\nsd \\reg,\\slot\nsave_search\n.endif\n.endm\n.endm\nsave_search");

/**
 * Looks up a file on the disc by path.
 *
 * @behavior MUST hold the N command semaphore for the whole lookup. Paths are cut to
 *   255 characters.
 * @param out entry to fill
 * @param name NUL terminated path
 * @return nonzero when found, 0 when not found, busy or on RPC failure
 * @note Not hardware code. The assembly keeps copied address high halves and a filled branch
 *   delay slot layout. The plain C tried did not match.
 */
int sceCdSearchFile(struct cd_file *out, const char *name)
{
	int delay;
	int result;
	int i;
	char *chars;
	register struct search_request *dest __asm__("$4");
	struct search_request *last;
	unsigned int clientPage;
	unsigned int requestPage;
	register struct search_request *request __asm__("$16");
	register char *rpc __asm__("$4");
	unsigned int debugPage;
	unsigned int resultPage;
	register int *reply __asm__("$9");
	int debug;
	register int *data __asm__("$2");
	register struct cd_file *file __asm__("$21") = out;
	register const char *path __asm__("$18") = name;
	register unsigned int semBase __asm__("$16");
	unsigned int semPage;
	unsigned int bindPage;
	int id;
	int current;
	unsigned int page;
	register char *client __asm__("$16");

	__asm__("lui %0,%%hi(ncmd_semid)" : "=r"(semBase));
	semPage = semBase;

	cmd_sem_init();
	__asm__("lw %0,%%lo(ncmd_semid)(%1)" : "=r"(id) : "r"(semBase) : "memory");
	__asm__ volatile("1:");
	result = PollSema(id);
	__asm__("lw %0,%%lo(ncmd_semid)(%1)" : "=r"(current) : "r"(semBase) : "memory");
	if (current != result)
		return 0;
	ncmd_sema_keep_cmd = 1;
	ReferThreadStatus(my_thid, my_th_info);
	if (sceCdSync(1))
		goto failed;
	id = 0;
	__asm__ volatile(".macro jal call\n.purgem jal\njal \\call\nlui $20,%%hi(cdrdsf)\n.endm"
		: "+r"(id));
	sceSifInitRpc(id);
	__asm__("" : "=r"(clientPage));
	__asm__ volatile("lui %0,%%hi(CD_debug)" : "=r"(debugPage));
	__asm__ volatile("lui %0,%%hi(_sf_bind)" : "=r"(page));
	__asm__ volatile("lui %0,%%hi(_sf_data)" : "=r"(requestPage));
	__asm__("lw %0,%%lo(_sf_bind)(%1)" : "=r"(current) : "r"(page) : "memory");

	__asm__("daddu %0,%1,$0" : "=r"(bindPage) : "r"(page), "r"(current));
	__asm__ volatile("lui %0,%%hi(sfrdata)\n"
		".macro b retry\naddiu $16,$20,%%lo(cdrdsf)\n"
		".purgem b\nb 3f\n.endm" : "=r"(resultPage) : "r"(bindPage));
	if (current < 0) {
		for (;;) {
			__asm__("addiu %0,%1,%%lo(cdrdsf)\n3:" : "=r"(client) : "r"(clientPage));
			if (sceSifBindRpc(client, 0x80000597, 0) < 0) {
				__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(debug) : "r"(debugPage) : "memory");
				if (debug > 0) {
					const char *msg;
					__asm__ volatile("lui %0,%%hi(searchError)" : "=r"(msg));
					__asm__("addiu %0,%1,%%lo(searchError)" : "=r"(msg) : "r"(msg));
					printf(msg);
				}
				delay = 0x100000;
				__asm__ volatile(".macro bne x,y,loop\n.purgem bne\nbne \\x,\\y,\\loop\n"
					".macro addu dst,src,step\n.purgem addu\naddiu \\dst,\\src,\\step\n"
					"b 3b\naddiu $16,$20,%%lo(cdrdsf)\n"
					".macro b retry\n.purgem b\n.endm\n.endm\n.endm" ::: "memory");
				while (delay--)
				;
				continue;
			}
			if (*(int *)(client + 36))
				break;
			delay = 0x100000;
			while (delay--)
				;
		}
		__asm__ volatile("sw $0,%%lo(_sf_bind)(%0)" : : "r"(bindPage) : "memory");
	}
	__asm__ volatile("" ::: "memory");
	__asm__("addiu %0,%1,%%lo(_sf_data)" : "=r"(dest) : "r"(requestPage));
	i = 0;
	if ((dest->path[0] = path[0])) {
		chars = dest->path;
		__asm__ volatile(".macro path_add\n.macro addu dst,a,b\n.purgem addu\n.ifc \\dst,$4\naddu \\dst,\\b,\\a\n"
			".else\naddu \\dst,\\a,\\b\npath_add\n.endif\n.endm\n.endm\npath_add");
		do {
			i++;
		} while (i < 256 && (*(i + chars) = path[i]));
	}
	__asm__(".macro bne lhs,rhs,label\n.purgem bne\naddiu %0,%1,%%lo(_sf_data)\nbne \\lhs,\\rhs,\\label\n.endm" : "=r"(request) : "r"(requestPage));
	if (i == 256) {
		__asm__ volatile("addiu %0,%1,%%lo(_sf_data)" : "=r"(last) : "r"(requestPage));
		last->path[255] = 0;
	}
	__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(debug) : "r"(debugPage) : "memory");
	request->result = &request->file;
	if (debug > 0)
		printf(searchPath, request->path);
	sceSifWriteBackDCache(request, sizeof(*request));
	__asm__("addiu %0,%1,%%lo(cdrdsf)" : "=r"(rpc) : "r"(clientPage));
	__asm__(".macro li reg,size\n.purgem li\nli \\reg,\\size\naddiu %0,%1,%%lo(sfrdata)\n.endm" : "=r"(reply) : "r"(resultPage));
	if (sceSifCallRpc(rpc, 0, 0, request, sizeof(_sf_data), reply, 4, 0, 0) < 0) {
	failed:
		__asm__("lw %0,%%lo(ncmd_semid)(%1)" : "=r"(id) : "r"(semPage) : "memory");
		SignalSema(id);
		return 0;
	}
	data = (int *)((unsigned int)request | 0x20000000);
	__asm__("" : "+r"(data));
	__builtin_memcpy(file, data, sizeof(*file));
	__asm__("" : "+r"(file));
	__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(current) : "r"(debugPage) : "memory");
	if (current <= 0)
		goto finish;
	printf(searchName, file->name);
	__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(current) : "r"(debugPage) : "memory");
	if (current <= 0)
		goto finish;
	printf(searchSize, file->size);
	__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(current) : "r"(debugPage) : "memory");
	if (current <= 0)
		goto finish;
	printf(searchSector, file->sector);
finish:
	__asm__("addiu %0,%1,%%lo(sfrdata)" : "=r"(data) : "r"(resultPage));
	current = 0x20000000;
	__asm__("" : "+r"(current));
	__asm__("or %0,%0,%1" : "+r"(data) : "r"(current));
	__asm__ volatile("lw %0,%%lo(ncmd_semid)(%1)" : "=r"(id) : "r"(semPage), "r"(data) : "memory");
	result = *data;
	SignalSema(id);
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
 * @note Not hardware code. The assembly keeps a copy of the _rd_bind address high half for the
 *   final store. No plain C loop form or inline helper tried made ee-gcc emit that copy.
 */
int ncmd_prechk(int command)
{
	int delay;
	int poll;
	unsigned int high;
	unsigned int temp;
	int bound;

	cmd_sem_init();
	poll = PollSema(ncmd_semid);
	if (ncmd_semid != poll) {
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
	__asm__("lui %0,%%hi(_rd_bind)" : "=r"(temp));
	__asm__("lw %0,%%lo(_rd_bind)(%1)" : "=r"(bound) : "r"(temp) : "memory");
	if (bound < 0) {
		high = temp;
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
		__asm__ volatile("sw $0,%%lo(_rd_bind)(%0)" : : "r"(high) : "memory");
	}
	__asm__ volatile(".set push\n.set pop");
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




/* Save the return address before copying the input pointer.
   The precheck shares the zero return at the end of the RPC failure path. */
__asm__(".macro daddu mode,a,z\n.purgem daddu\ndaddu \\mode,\\a,\\z\n"
	".macro daddu input,b,zero\n.purgem daddu\n.macro sd reg,slot\n.purgem sd\n"
	"sd \\reg,\\slot\ndaddu \\input,\\b,\\zero\n.endm\n.endm\n.endm\n"
	".macro beq state,busy,exit\n.purgem beq\nbeq \\state,\\busy,\\exit\n"
	".macro beq ok,z,end\n.purgem beq\nbeq \\ok,\\z,9f\n.macro daddu d,s,zero\n"
	".purgem daddu\n.endm\n.endm\n.endm");

/**
 * Reads a list of sector runs into EE memory.
 *
 * @behavior Takes at most 64 records and writes back the data cache of every EE
 *   destination first. An address with bit 0 set is skipped by the cache pass.
 * @param blocks records of sector, sector count and address, ended by 0xffffffff
 * @param source drive settings
 * @return 1 when the request was sent, else 0
 * @note Not hardware code. The assembly keeps copied address high halves and the order of the
 *   record terminators. The plain C tried did not match.
 */
int sceCdReadChain(unsigned int *blocks, struct read_mode *source)
{
	register unsigned int next __asm__("$2");
	int groups;
	unsigned int *first;
	unsigned int *second;
	unsigned int *third;
	unsigned int stop;
	unsigned int addr;
	register int i __asm__("$17");
	int end;
	int bytes;
	register struct read_mode *mode __asm__("$18") = source;
	unsigned int *entry;
	unsigned int debugPage;
	register unsigned int page __asm__("$3");
	int debug;
	register unsigned int *input __asm__("$16") = blocks;
	register unsigned int *dest __asm__("$5");
	register unsigned int word __asm__("$4");
	unsigned int requestPage;
	unsigned int positionPage;
	unsigned int callbackPage;
	register struct chain_request *args __asm__("$5");
	register struct chain_request *send __asm__("$16");
	register unsigned int *position __asm__("$7");

	unsigned int semPage;
	char *client;
	void (*callback)(void *);
	void *arg;

	__asm__("" : "+r"(input));
	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(3))
		goto failed;
	__asm__("lui %0,%%hi(CD_debug)" : "=r"(page));
	__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(debug) : "r"(page) : "memory");
	/* Copy the debug page in the first branch slot. */
	__asm__ volatile(".macro blez flag,skip\n.purgem blez\nblez \\flag,\\skip\ndaddu %0,%1,$0\n.endm"
			 : "=r"(debugPage) : "r"(page) : "memory");
	if (debug > 0)
		printf(chainStart);
	word = *input;
	i = 0;
	__asm__("" : "+r"(word));
	__asm__("lui %0,%%hi(_rdc_data)" : "=r"(requestPage));
	__asm__("lui %0,%%hi(_Read_cur_pos)" : "=r"(positionPage));
	__asm__("lui %0,%%hi(sceCdCbfunc_num)" : "=r"(callbackPage));
	next = 0xffffffffU;
	__asm__("" : "+r"(next), "+r"(i));
	if (word != next) {
		__asm__("addiu %0,%1,%%lo(_rdc_data)" : "=r"(dest) : "r"(requestPage));
		do {
			*dest++ = word;
			i++;
			input++;
			if (i >= 192)
				break;
			next = *input;
			word = next;
		} while (next != 0xffffffffU);
	}
	/* Materialize the request pointer while starting the division.
	   Keep the first pattern comparison constant across the stores. */
	__asm__(".macro li d,n\n.purgem li\nli \\d,\\n\n.macro li reg,upper\n.purgem li\n"
		"addiu $5,$22,%lo(_rdc_data)\n.macro addiu dst,base,low\n.purgem addiu\n"
		"li \\reg,\\upper\n.endm\n.endm\n.endm\n.macro mflo q\n.purgem mflo\nli $8,1\n"
		"mflo \\q\n.macro li test,one\n.purgem li\n.macro beq value,reg,label\n"
		".purgem beq\nbeq \\value,$8,\\label\n.endm\n.endm\n.endm");
	groups = i / 3;
	__asm__("" : "+r"(groups));
	next = groups << 1;
	end = next + groups;
	__asm__("addiu %0,%1,%%lo(_rdc_data)" : "=r"(args) : "r"(requestPage));
	__asm__("addiu %0,%1,%%lo(_Read_cur_pos)" : "=r"(position) : "r"(positionPage));
	stop = 0xffffffffU;
	/* Terminate the chain at the last complete three-word record. */
	word = end * 4;
	groups = end + 1;
	__asm__ volatile("" : "+r"(groups));
	first = (unsigned int *)(word + (unsigned int)args);
	groups *= 4;
	next = end + 2;
	*first = stop;
	__asm__ volatile("" ::: "memory");
	second = (unsigned int *)(groups + (unsigned int)args);
	next *= 4;
	*second = stop;
	third = (unsigned int *)(next + (unsigned int)args);
	*third = stop;
	groups = mode->tries;
	args->mode.tries = groups;
	args->mode.speed = mode->speed;
	args->mode.pattern = mode->pattern;
	args->position = position;
	/* Apply the low relocations to both switch exits and the position reset. */
	__asm__(".macro lw d,addr\n.purgem lw\nlw \\d,%lo(CD_debug)($21)\n.macro lw out,src\n"
		".purgem lw\nlw \\out,%lo(CD_debug)($21)\n.macro nop\n.purgem nop\n.endm\n"
		".endm\n.endm\n.macro sw zero,ptr\n.purgem sw\n"
		"sw \\zero,%lo(_Read_cur_pos)($23)\n.endm");
	switch (mode->pattern) {
	case 0:
	default:
		bytes = 2048;
		break;
	case 1:
		bytes = 2328;
		break;
	case 2:
		bytes = 2340;
		break;
	}
	debug = *(int *)debugPage;
	*(int *)positionPage = 0;
	if (debug > 0)
		printf(chainData);
	__asm__("" ::: "$20");
	/* Each record contains a sector, a length and a tagged address. */
	i = 1;
	if (i < end) {
		next = (unsigned int)&_rdc_data;
		entry = (unsigned int *)next + 2;

		do {
			addr = entry[0];
			if (!(addr & 1)) {
				__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(debug) : "r"(debugPage) : "memory");
				if (debug > 0) {
					int length;
					length = *(int *)((char *)entry + -4);
					printf(chainBlock, addr, length * bytes);
				}
				sceSifWriteBackDCache((void *)entry[0], *(unsigned int *)((int)entry - (int)sizeof(*entry)) * bytes);
			}

			i += 3;
			entry += 3;
		} while (i < end);
	}
	__asm__("addiu %0,%1,%%lo(_rdc_data)" : "=r"(send) : "r"(requestPage));
	sceSifWriteBackDCache(send, 24);
	__asm__("addiu %0,%1,%%lo(_Read_cur_pos)" : "=r"(word) : "r"(positionPage));
	sceSifWriteBackDCache((void *)word, 4);
	__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(debug) : "r"(debugPage) : "memory");
	if (debug > 0)
		printf(chainSend);
	next = 1;
	__asm__ volatile("lui %0,%%hi(c_cb_sem)" : "=r"(semPage));
	__asm__ volatile("sw %0,%%lo(sceCdCbfunc_num)(%1)" : : "r"(next), "r"(callbackPage) : "memory");
	__asm__ volatile("addiu %0,%1,%%lo(sceCdCbfunc_num)" : "=r"(arg) : "r"(callbackPage));
	__asm__ volatile("lui %0,%%hi(cdrd)" : "=r"(client));
	__asm__ volatile("sw %0,%%lo(c_cb_sem)(%1)" : : "r"(next), "r"(semPage) : "memory");
	__asm__ volatile("lui %0,%%hi(cd_callback)" : "=r"(callback));
	__asm__ volatile("addiu %0,%0,%%lo(cdrd)" : "+r"(client));
	/* Finish the callback address after spilling the ninth argument. */
	__asm__ volatile(".macro sw value,slot\n.purgem sw\n"
		".macro daddu d,s,z\n.purgem daddu\ndaddu \\d,\\s,\\z\nsw \\value,\\slot\n"
		"addiu %0,%0,%%lo(cd_callback)\n.endm\n.endm" : "+r"(callback));
	__asm__(".macro bgezl r,target\n.purgem bgezl\nbgezl \\r,\\target\n.macro lw d,src\n"
		".purgem lw\nlw \\d,%lo(CD_debug)($21)\n.endm\n.endm");
	if (sceSifCallRpc(client, 15, 1, send, sizeof(_rdc_data), 0, 0, callback, arg) < 0) {
		__asm__ volatile("sw $0,%%lo(sceCdCbfunc_num)(%0)" : : "r"(callbackPage) : "memory");
		c_cb_sem = 0;
		__asm__ volatile("lui %0,%%hi(ncmd_semid)" : "=r"(semPage) : : "memory");
		__asm__("lw %0,%%lo(ncmd_semid)(%1)" : "=r"(word) : "r"(semPage) : "memory");
		__asm__(".macro b exit\n.purgem b\n9: b \\exit\n.endm");
		SignalSema(word);
	failed:
		return 0;
	}
	debug = *(int *)debugPage;
	if (debug > 0)
		printf(iopText);
	SignalSema(ncmd_semid);
	return 1;
}



/* Share the failure return and use the request page in the precheck slot.
   Only a successful RPC reads the debug flag. */
__asm__(".macro beq result,ready,exit\n.purgem beq\nbeq \\result,\\ready,\\exit\n"
	".macro beq ok,z,end\n.purgem beq\nbeq \\ok,\\z,1f\n"
	".macro daddu dst,src,zero\n.purgem daddu\n.endm\n.endm\n.endm\n"
	".macro bgez value,label\n.purgem bgez\nbgezl \\value,\\label\n"
	".macro b done\n.purgem b\n1: b \\done\n.endm\n.endm");

/**
 * Starts an asynchronous sector read into EE memory.
 *
 * @behavior Returns before the data arrives; callers MUST use sceCdSync or a callback.
 * @param sector first sector
 * @param count sector count
 * @param destination EE buffer
 * @param mode drive settings
 * @return 1 when the request was sent, else 0
 * @note Not hardware code. The assembly keeps copied address high halves and the order of the
 *   request stores. The plain C tried did not match.
 */
int sceCdRead(unsigned int sector, unsigned int count, void *destination, struct read_mode *mode)
{
	register void *buffer __asm__("$19") = destination;
	register unsigned int factor __asm__("$2");
	unsigned int bytes;
	register unsigned int base __asm__("$2");
	register unsigned int requestPage __asm__("$20");
	unsigned int edgePage;
	unsigned int posPage;
	unsigned int edge;
	unsigned int pos;
	struct read_request *request;
	void *dest;
	register int pattern __asm__("$4");
	unsigned int *position;
	register void *edges __asm__("$19");
	register struct read_request *send __asm__("$18");

	if (sceCdNcmdDiskReady() == 6)
		return 0;
	if (!ncmd_prechk(4))
		goto failed;
	__asm__("lui %0,%%hi(_rd_data)" : "=r"(base));
	__asm__ volatile("lui %0,%%hi(_rd_intr_data)" : "=r"(edge));
	__asm__ volatile("sw %0,%%lo(_rd_data)(%1)" : : "r"(sector), "r"(base) : "memory");
	__asm__("addiu %0,%1,%%lo(_rd_data)" : "=r"(request) : "r"(base));
	request->count = count;
	__asm__ volatile("daddu %0,%1,$0" : "=r"(requestPage) : "r"(base) : "memory");
	request->buffer = buffer;
	__asm__ volatile("lui %0,%%hi(_Read_cur_pos)" : "=r"(pos));
	edgePage = edge;
	posPage = pos;
	__asm__("" : "+r"(edgePage), "+r"(posPage), "+r"(requestPage));
	pattern = mode->tries;
	__asm__("addiu %0,%1,%%lo(_rd_intr_data)" : "=r"(edge) : "r"(edge));
	__asm__("addiu %0,%1,%%lo(_Read_cur_pos)" : "=r"(pos) : "r"(pos));
	/* Load the first pattern constant ahead of the mode stores. */
	__asm__ volatile("li $7,1\n.macro li reg,value\n.purgem li\n.endm\n"
		".macro beq test,one,label\n.purgem beq\nbeq \\test,$7,\\label\n.endm"
		: : : "$7", "memory");
	request->mode.tries = pattern;
	request->mode.speed = mode->speed;
	pattern = mode->pattern;
	request->position = (void *)pos;
	request->mode.pattern = pattern;
	__asm__ volatile("" ::: "memory");
	request->edges = (void *)edge;
	pattern = mode->pattern;
	switch (pattern) {
	case 0:
	default:
		bytes = count << 11;
		break;
	case 1:
		factor = 2328;
		__asm__("" : "+r"(factor));
		bytes = count * factor;
		break;
	case 2:
		factor = 2340;
		bytes = count * factor;
		break;
	}
	__asm__ volatile("daddu %0,%1,$0" : "=r"(dest) : "r"(buffer));
	__asm__("addiu %0,%1,%%lo(_Read_cur_pos)" : "=r"(position) : "r"(posPage));
	__asm__ volatile("sw $0,%%lo(_Read_cur_pos)(%0)" : : "r"(posPage) : "memory");
	sceSifWriteBackDCache(dest, bytes);
	__asm__("addiu %0,%1,%%lo(_rd_intr_data)" : "=r"(edges) : "r"(edgePage));
	__asm__ volatile("addiu %0,%1,%%lo(_rd_data)" : "=r"(send) : "r"(requestPage));
	sceSifWriteBackDCache(edges, 144);
	sceSifWriteBackDCache(send, sizeof(*send));
	sceSifWriteBackDCache(position, 4);
	if (CD_debug > 0)
		printf(readStart);
	sceCdCbfunc_num = 1;
	c_cb_sem = 1;
	if (sceSifCallRpc(cdrd, 1, 1, send, sizeof(*send), 0, 0, cd_read_intr, edges) < 0) {
		sceCdCbfunc_num = 0;
		c_cb_sem = 0;
		SignalSema(ncmd_semid);
	failed:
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
 * @note Not hardware code. The assembly keeps a copy of the _scmd_bind address high half for
 *   the final store, as in ncmd_prechk. Plain C does not emit that copy.
 */
int scmd_prechk(int command)
{
	int delay;
	int poll;
	unsigned int high;
	unsigned int temp;
	int bound;

	cmd_sem_init();
	poll = PollSema(scmd_semid);
	if (scmd_semid != poll) {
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
	__asm__("lui %0,%%hi(_scmd_bind)" : "=r"(temp));
	__asm__("lw %0,%%lo(_scmd_bind)(%1)" : "=r"(bound) : "r"(temp) : "memory");
	if (bound < 0) {
		high = temp;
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
		__asm__ volatile("sw $0,%%lo(_scmd_bind)(%0)" : : "r"(high) : "memory");
	}
	__asm__ volatile(".set push\n.set pop");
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
 * @note Not hardware code. The assembly keeps copied address high halves and shared branch
 *   delay slots. The plain C tried did not match.
 */
int sceCdDiskReady(int requested)
{
	int delay;
	char *client;
	int id;
	unsigned int modePage;
	register unsigned int responsePage __asm__("$20");
	register int *input __asm__("$16");
	register int *response __asm__("$19");
	char *target;
	register int mode __asm__("$18") = requested;
	unsigned int page;
	register unsigned int debugPage __asm__("$22");
	register unsigned int semPage __asm__("$21");
	unsigned int semBase;
	unsigned int bindPage;
	int value;
	register int sem __asm__("$4");
	register int current __asm__("$3");

	__asm__("lui %0,%%hi(CD_debug)" : "=r"(page));
	__asm__("daddu %0,%2,$0\n\tlw %1,%%lo(CD_debug)(%2)"
		: "=r"(debugPage), "=r"(value) : "r"(page));
	__asm__("" : "+r"(mode), "+r"(debugPage));

	if (value > 0)
		printf(readyStart);
	cmd_sem_init();
	__asm__("lui %0,%%hi(scmd_semid)" : "=r"(semBase));
	__asm__("lw %0,%%lo(scmd_semid)(%1)" : "=r"(sem) : "r"(semBase) : "memory");
	__asm__("" : "+r"(semBase) : "r"(sem));
	semPage = semBase;
	id = PollSema(sem);
	__asm__("lw %0,%%lo(scmd_semid)(%1)" : "=r"(current) : "r"(semBase) : "memory");
	if (current != id)
		return 6;
	id = sceCdSyncS(1);
__asm__ volatile(".macro bne lhs,rhs,fail\n.purgem bne\nbne \\lhs,\\rhs,\\fail\n"
		".macro daddu arg,a,b\n.purgem daddu\ndaddu \\arg,\\a,\\b\n"
		"jal sceSifInitRpc\nlui $17,%%hi(cddr)\n.macro jal call\n.purgem jal\n.endm\n"
		".macro bgez reg,label\n.purgem bgez\nbgez \\reg,\\label\n"
		".macro lui base,hi\n.purgem lui\n"
		".macro b retry\n.purgem b\n"
		".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,\\src,\\z\n"
		"b 3f\naddiu $16,\\base,%%lo(cddr)\n"
		".macro addiu out,source,lo\n.purgem addiu\naddiu \\out,\\source,\\lo\n3:\n"
		".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm" : : : "memory");
	if (id)
		goto failed;
	/* Start the client page in the RPC call slot. The retry branch
	   skips the client address calculation that fills its own slot. */
	sem = 0;
	__asm__("" : "+r"(sem));
	sceSifInitRpc(sem);
	__asm__ volatile("lui %0,%%hi(_dr_mode)" : "=r"(modePage));
	__asm__ volatile("lui %0,%%hi(_scmd_dr_bind)" : "=r"(page));
	__asm__("lw %0,%%lo(_scmd_dr_bind)(%1)" : "=r"(value) : "r"(page) : "memory");
	__asm__("lui %0,%%hi(scmdrdata)" : "=r"(responsePage));
	if (value < 0) {
		bindPage = page;
		for (;;) {
			client = cddr;
			if (sceSifBindRpc(client, 0x8000059a, 0) < 0) {
				__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(value) : "r"(debugPage) : "memory");
				if (value > 0)
					printf(readyError);
				delay = 0x100000;
				while (delay--)
				;
				continue;
			}
			if (*(int *)(client + 36))
				break;
			delay = 0x100000;
			while (delay--)
				;
		}
		__asm__ volatile("sw $0,%%lo(_scmd_dr_bind)(%0)" : : "r"(bindPage) : "memory");
	}
	__asm__("addiu %0,%1,%%lo(_dr_mode)" : "=r"(input) : "r"(modePage));
	__asm__ volatile("sw %0,%%lo(_dr_mode)(%1)" : : "r"(mode), "r"(modePage) : "memory");
	sceSifWriteBackDCache(input, 4);
	__asm__("addiu %0,%1,%%lo(scmdrdata)" : "=r"(response) : "r"(responsePage));
	target = cddr;
	/* The success branch reads the debug flag in its delay slot. */
	__asm__ volatile(".macro jal call\n.purgem jal\njal \\call\n"
		".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,\\src,\\z\n"
		"bgezl $2,2f\nlw $2,%%lo(CD_debug)(%0)\n"
		".macro bgez reg,label\n.purgem bgez\n.endm\n.endm\n.endm" : : "r"(debugPage));
	if (sceSifCallRpc(target, 0, 0, input, 4, response, 4, 0, 0) < 0) {
	failed:
		__asm__("lw %0,%%lo(scmd_semid)(%1)" : "=r"(sem) : "r"(semPage) : "memory");
		SignalSema(sem);
		sem = mode ^ 8;
		__asm__("" : "+r"(sem));
		return sem ? 6 : -1;
	}
	__asm__("2:" : "=r"(value));
	if (value > 0)
		printf(readyEnd);
	__asm__("lw %0,%%lo(scmd_semid)(%1)" : "=r"(sem) : "r"(semPage) : "memory");
	__asm__ volatile("1:");
	SignalSema(sem);
	current = (unsigned int)response | 0x20000000;
	__asm__("" : "+r"(current));
	return *(int *)current;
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


/* The debug page is loaded before its saved register is available.
 * Save it after copying the sector count, then keep the page across calls. */
__asm__(".macro sd page,slot\n.purgem sd\nlui $2,%hi(CD_debug)\n"
	".macro lui reg,imm\n.purgem lui\n"
	".macro sd saved,stack\n.purgem sd\nsd \\saved,\\stack\n"
	".macro sd buffer,where\n.purgem sd\nsd \\page,\\slot\n"
	".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,\\src,\\z\n"
	"sd \\buffer,\\where\ndaddu \\reg,$2,$0\n"
	".macro lw out,offset\n.purgem lw\nlw \\out,%lo(CD_debug)($2)\n"
	".endm\n.endm\n.endm\n.endm\n.endm\n.endm");

/* The loop exit uses the debug load in the branch delay slot directly. */
__asm__(".macro nop\n.endm");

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
	register int debug __asm__("$3") = CD_debug;

	if (debug > 0)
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
