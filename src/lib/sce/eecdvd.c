extern int ncmd_prechk(int command);
extern volatile int ncmd_semid __attribute__((section(".data")));
extern volatile int c_cb_sem __attribute__((section(".data")));
extern int ncmdrdata[], _lbn_prm[];
extern char cdrd[];
extern int scmd_prechk(int command);
extern int SignalSema(int id);
extern int scmd_semid __attribute__((section(".data")));
extern int scmdrdata[], _mmode[], TrayReq[];
extern char cdrc[];
extern void sceSifWriteBackDCache(void *data, int size);
extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);
extern int printf(const char *format, ...);
extern int CD_debug __attribute__((section(".data")));

typedef void (*callback)(int);
struct read_mode;

extern callback sceCdCbfunc __attribute__((section(".data")));
extern volatile int sceCdCbfunc_num __attribute__((section(".data")));
extern int stm_status __attribute__((section(".data")));
extern struct read_mode dum_mode __attribute__((section(".data")));
extern unsigned int _Read_cur_pos[];
extern int sceCdSync(int mode);
extern int sceCdStream(unsigned int start, unsigned int size, void *buf, int cmd, struct read_mode *mode);

callback sceCdCallback(callback func)
{
	callback old;

	if (sceCdSync(1))
		return 0;
	old = sceCdCbfunc;
	sceCdCbfunc = func;
	return old;
}

#define SIGNAL_INTR(sem) do { \
	int id = (sem); \
	__asm__ volatile(".set push\n.set noreorder; .set pop" ::: "memory"); \
	iSignalSema(id); \
} while (0)

extern int iSignalSema(int id);
extern volatile int Init_seq __attribute__((section(".data")));
extern volatile int sceCdCbfunc_number __attribute__((section(".data")));
extern int cb_thid __attribute__((section(".data")));
extern int cb_semid __attribute__((section(".data")));

/* The EE enters the signal path one word before the aligned label.
   Use that word for the semaphore load instead of padding it. */
__asm__(".macro beq a,b,target\n.purgem beq\nbeq \\a,\\b,1f\n"
	".macro bne lhs,rhs,next\n.purgem bne\nbne \\lhs,\\rhs,1f\n"
	".macro ld reg,slot\n.purgem ld\nld \\reg,\\slot\n"
	"1: lw $4,%lo(ncmd_semid)($2)\n.macro lw dest,source\n.purgem lw\n"
	".endm\n.endm\n.endm\n.endm");

void cd_callback(void *arg)
{
	register unsigned int high __asm__("$16");
	register unsigned int tmp __asm__("$3");
	register int number __asm__("$2");
	register int *target __asm__("$5");
	register int init __asm__("$3");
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
	__asm__("" : "+r"(init));
	if (init) {
		__asm__ volatile("lw %0,%%lo(sceCdCbfunc_num)(%1)" : "=r"(init) : "r"(high) : "memory");
		if (init != 11)
			goto signal;
		__asm__ volatile("sw $0,%%lo(sceCdCbfunc_num)(%0)" : : "r"(high) : "memory");
		c_cb_sem = 0;
		return;
	}
signal:
	SIGNAL_INTR(ncmd_semid);
	if (cb_thid && sceCdCbfunc)
		SIGNAL_INTR(cb_semid);
	else
		c_cb_sem = 0;
	__asm__ volatile("sw $0,%%lo(sceCdCbfunc_num)(%0)" : : "r"(high) : "memory");
}

extern int WaitSema(int id);
extern void ExitThread(void);
extern int PowerOffCB(void);
extern const char callbackText[];
__asm__("callbackText = syncText - 408");

void _Cdvd_cbLoop(void)
{
	register int exitCommand __asm__("$30");
	register int debugPage __asm__("$23");
	register int textPage __asm__("$22");
	register int logPage __asm__("$21");
	register int powerCommand __asm__("$20");
	register int busyPage __asm__("$19");
	register int numberPage __asm__("$18");
	register unsigned int page __asm__("$2");

	exitCommand = 1;
	__asm__("lui %0,%%hi(CD_debug)" : "=r"(debugPage));
	__asm__("lui %0,%%hi(callbackText)" : "=r"(textPage));
	__asm__("lui %0,%%hi(sceCdCbfunc)" : "=r"(logPage));
	powerCommand = 11;
	__asm__("lui %0,%%hi(c_cb_sem)" : "=r"(busyPage));
	__asm__("lui %0,%%hi(sceCdCbfunc_number)" : "=r"(numberPage));
	__asm__ volatile("lui %0,%%hi(cb_semid)" : "=r"(page));
	for (;;) {
		register callback func __asm__("$3");
		register unsigned int funcPage __asm__("$16");
		register unsigned int argPage __asm__("$17");
		register int sem __asm__("$4");
		register int command __asm__("$3");
		register int arg __asm__("$4");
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
			register int value __asm__("$6");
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

struct thread_params {
	int status;
	void (*entry)(void);
	void *stack;
	int size;
	void *gp;
	int priority;
	int reserved[12];
};

extern int my_thid __attribute__((section(".bss")));
extern char my_th_info[];
extern struct thread_params cb_tp;
extern char _gp[];
extern void _Cdvd_cbLoop(void);
extern int GetThreadId(void);
extern int ReferThreadStatus(int id, void *info);
extern int CreateThread(struct thread_params *params);
extern int StartThread(int id, void *arg);
extern int ChangeThreadPriority(int id, int priority);

int sceCdInitEeCB(int priority, void *stack, int size)
{
	int created = 1;

	if (!cb_thid) {
		my_thid = GetThreadId();
		ReferThreadStatus(my_thid, my_th_info);
		cb_tp.size = size;
		cb_tp.gp = _gp;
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

struct read_edges {
	int first_size, last_size;
	char *first_dest, *last_dest;
	char first[64], last[64];
};

void cd_read_intr(void *arg)
{
	struct read_edges *edges = (struct read_edges *)((unsigned int)arg | 0x20000000);
	register char *dst __asm__("$7");
	int i;
	register unsigned int high __asm__("$9");
	register char *src __asm__("$8");
	register char *base __asm__("$2");
	register int count __asm__("$3");
	register void *callback_id __asm__("$4");

	count = edges->first_size;
	/* The two guards fill their delay slots with the two addresses. */
	__asm__(".macro blez size,target\n.purgem blez\nblez \\size,\\target\n"
		"lui %0,%%hi(sceCdCbfunc_num)\n"
		".macro addu dst,base,offset\n.purgem addu\n"
		".macro blez check,end\n.purgem blez\nblez \\check,\\end\n"
		"addu \\dst,\\base,\\offset\n.endm\n.endm\n.endm"
		: "=r"(high) : "r"(count));
	__asm__("" : : "r"(count));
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
	__asm__("" : : "r"(count));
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

struct sema_params {
	int count, max, initial, threads, attr, option;
};

extern int CreateSema(struct sema_params *params);
extern int DeleteSema(int id);

void cmd_sem_init(void)
{
	struct sema_params params;
	register unsigned int high __asm__("$16");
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
	__asm__ volatile("" ::: "memory");
	c_cb_sem = 0;
}

void cdvd_exit(void)
{
	register unsigned int high __asm__("$16");
	int thread = *(volatile int *)&cb_thid;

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

static inline int toBcd(int value)
{
	return (value / 10 << 4) + value % 10;
}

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

static inline int fromBcd(unsigned char value)
{
	return (value >> 4) * 10 + (value & 15);
}

int sceCdPosToInt(const unsigned char *pos)
{
	return (fromBcd(pos[0]) * 60 + fromBcd(pos[1])) * 75 + fromBcd(pos[2]) - 150;
}

#include "include/syscall.h"
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *client, int id, int mode);
extern int _icmd_bind __attribute__((section(".data")));
extern char icmdcd[];
extern int func_num __attribute__((section(".bss")));
extern const char powerError[];
__asm__("powerError = syncText - 368");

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

/* Enter the aligned delay loop with the sentinel already set. */
__asm__(".macro blez value,label\n.purgem blez\nblez \\value,3f\n"
	".macro jal call\n.purgem jal\njal \\call\n"
	".macro li dst,count\n.purgem li\nli \\dst,\\count\n3: li $3,-1\n"
	".macro li sentinel,end\n.purgem li\n.endm\n.endm\n.endm\n.endm");

int PowerOffCB(void)
{
	register int delay __asm__("$2");
	int retries;
	register char *client __asm__("$16");
	int result;
	register unsigned int high __asm__("$19");
	register unsigned int tmp __asm__("$3");
	register int bound __asm__("$2");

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
				RPC_BIND_DELAY(delay);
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
		register int failed __asm__("$3") = -1;
		__asm__("" : "+r"(failed));
		return failed < result;
	}
}
extern int PollSema(int id);
extern int ncmd_sema_keep_cmd __attribute__((section(".data")));

struct cd_file {
	unsigned int sector, size;
	char name[16];
	unsigned char date[8];
};

struct search_request {
	struct cd_file file;
	char path[256];
	struct cd_file *result;
};

extern int _sf_bind __attribute__((section(".data")));
extern char cdrdsf[];
extern struct search_request _sf_data;
extern int sfrdata[];
extern const char searchError[], searchPath[], searchName[], searchSize[], searchSector[];
__asm__("searchError = syncText - 336");
__asm__("searchPath = syncText - 304");
__asm__("searchName = syncText - 280");
__asm__("searchSize = syncText - 264");
__asm__("searchSector = syncText - 248");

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

int sceCdSearchFile(struct cd_file *out, const char *name)
{
	register int delay __asm__("$2");
	int result;
	register int i __asm__("$5");
	register char *chars __asm__("$6");
	register struct search_request *dest __asm__("$4");
	register struct search_request *last __asm__("$2");
	register unsigned int clientPage __asm__("$20");
	register unsigned int requestPage __asm__("$17");
	register struct search_request *request __asm__("$16");
	register char *rpc __asm__("$4");
	register unsigned int debugPage __asm__("$19");
	register unsigned int resultPage __asm__("$23");
	register int *reply __asm__("$9");
	register int debug __asm__("$2");
	register int *data __asm__("$2");
	register struct cd_file *file __asm__("$21") = out;
	register const char *path __asm__("$18") = name;
	register unsigned int semBase __asm__("$16");
	register unsigned int semPage __asm__("$30");
	register unsigned int bindPage __asm__("$22");
	register int id __asm__("$4");
	register int current __asm__("$3");
	register unsigned int page __asm__("$2");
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
					register const char *msg __asm__("$4");
					__asm__ volatile("lui %0,%%hi(searchError)" : "=r"(msg));
					__asm__("addiu %0,%1,%%lo(searchError)" : "=r"(msg) : "r"(msg));
					printf(msg);
				}
				delay = 0x100000;
				__asm__ volatile(".macro bne x,y,loop\n.purgem bne\nbne \\x,\\y,\\loop\n"
					".macro addu dst,src,step\n.purgem addu\naddiu \\dst,\\src,\\step\n"
					"b 3b\naddiu $16,$20,%%lo(cdrdsf)\n"
					".macro b retry\n.purgem b\n.endm\n.endm\n.endm" ::: "memory");
				RPC_BIND_DELAY(delay);
				continue;
			}
			if (*(int *)(client + 36))
				break;
			delay = 0x100000;
			RPC_BIND_DELAY(delay);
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
		__asm__("" : "+r"(chars));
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
		__asm__ volatile("1:");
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

__asm__(".purgem save_search\n.purgem path_add");
#include "include/syscall.h"

extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *client, int id, int mode);
extern int PollSema(int id);
extern const char nBusy[], nError[], sBusy[], sError[], iopText[];
__asm__("nBusy = syncText - 224");
__asm__("nError = syncText - 184");
__asm__("sBusy = syncText + 32");
__asm__("sError = syncText + 72");
__asm__("iopText = syncText - 40");

extern int ncmd_sema_keep_cmd __attribute__((section(".data")));
extern int _rd_bind __attribute__((section(".data")));

/* The EE saves the bind register in the semaphore setup call's delay slot. */
#define SAVE_BIND_REGISTER \
	__asm__(".macro sd first,slot\n.purgem sd\nsd \\first,\\slot\n" \
	".macro sd late,offset\n.purgem sd\n" \
	".macro daddu dst,a,z\n.purgem daddu\n" \
	".macro sd early,addr\n.purgem sd\nsd \\early,\\addr\ndaddu \\dst,\\a,\\z\n" \
	".macro jal call\n.purgem jal\n" \
	".macro lui reg,hi\n.purgem lui\nlui \\reg,\\hi\njal \\call\nsd \\late,\\offset\n" \
	".endm\n.endm\n.endm\n.endm\n.endm\n.endm")

/* The debug branch joins the retry delay just before the aligned label.
   Fill that word with the loop sentinel on both paths. */
#define BIND_DELAY_ENTRY \
	__asm__(".macro blez reg,target\n.purgem blez\nblez \\reg,\\target\n" \
	".macro blez value,label\n.purgem blez\nblez \\value,1f\n" \
	".macro jal call\n.purgem jal\njal \\call\n" \
	".macro li dst,count\n.purgem li\nli \\dst,\\count\n1: li $3,-1\n" \
	".macro li sentinel,end\n.purgem li\n.endm\n.endm\n.endm\n.endm\n.endm")

SAVE_BIND_REGISTER;
BIND_DELAY_ENTRY;
int ncmd_prechk(int command)
{
	register int delay __asm__("$2");
	int poll;
	unsigned int high;
	register unsigned int temp __asm__("$3");
	register int bound __asm__("$2");

	cmd_sem_init();
	{
		int id = ncmd_semid;
		__asm__ volatile(".set push\n.set noreorder; .set pop" ::: "memory");
		poll = PollSema(id);
	}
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
	__asm__ volatile("" ::: "memory");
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
				RPC_BIND_DELAY(delay);
				continue;
			}
			if (*(int *)(cdrd + 36))
				break;
			delay = 0x100000;
			RPC_BIND_DELAY(delay);
		}
		__asm__ volatile("sw $0,%%lo(_rd_bind)(%0)" : : "r"(high) : "memory");
	}
	__asm__ volatile(".set push\n.set pop");
	return 1;
}

/* Keep the semaphore load ahead of the call delay slot. */
#define SIGNAL_COMMAND(sem) { \
	int id = (sem); \
	__asm__ volatile(".set push\n.set noreorder; .set pop" ::: "memory"); \
	SignalSema(id); \
}

int sceCdNcmdDiskReady(void)
{
	if (!ncmd_prechk(2))
		return 0;
	if (sceSifCallRpc(cdrd, 14, 0, 0, 0, ncmdrdata, 4, 0, 0) < 0) {
		SIGNAL_COMMAND(ncmd_semid);
		return 0;
	}
	SIGNAL_COMMAND(ncmd_semid);
	return *(int *)((unsigned int)ncmdrdata | 0x20000000);
}

unsigned int sceCdGetReadPos(void)
{
	if (sceCdCbfunc_num == 1)
		return *(volatile unsigned int *)((unsigned int)_Read_cur_pos | 0x20000000);
	return 0;
}

struct read_mode {
	unsigned char tries, speed, pattern, pad;
};

struct chain_request {
	unsigned int words[195];
	struct read_mode mode;
	void *position;
};

extern struct chain_request _rdc_data;
extern const char chainStart[], chainData[], chainBlock[], chainSend[];
__asm__("chainStart = syncText - 160");
__asm__("chainData = syncText - 136");
__asm__("chainBlock = syncText - 112");
__asm__("chainSend = syncText - 64");

/* Save the return address before copying the input pointer.
   The precheck shares the zero return at the end of the RPC failure path. */
__asm__(".macro daddu mode,a,z\n.purgem daddu\ndaddu \\mode,\\a,\\z\n"
	".macro daddu input,b,zero\n.purgem daddu\n.macro sd reg,slot\n.purgem sd\n"
	"sd \\reg,\\slot\ndaddu \\input,\\b,\\zero\n.endm\n.endm\n.endm\n"
	".macro beq state,busy,exit\n.purgem beq\nbeq \\state,\\busy,\\exit\n"
	".macro beq ok,z,end\n.purgem beq\nbeq \\ok,\\z,9f\n.macro daddu d,s,zero\n"
	".purgem daddu\n.endm\n.endm\n.endm");

int sceCdReadChain(unsigned int *blocks, struct read_mode *source)
{
	register unsigned int next __asm__("$2");
	register int groups __asm__("$3");
	register unsigned int *first __asm__("$4");
	register unsigned int *second __asm__("$3");
	register unsigned int *third __asm__("$2");
	register unsigned int stop __asm__("$6");
	register unsigned int addr __asm__("$5");
	register int i __asm__("$17");
	register int end __asm__("$19");
	register int bytes __asm__("$18");
	register struct read_mode *mode __asm__("$18") = source;
	register unsigned int *entry __asm__("$16");
	register unsigned int debugPage __asm__("$21");
	register unsigned int page __asm__("$3");
	register int debug __asm__("$2");
	register unsigned int *input __asm__("$16") = blocks;
	register unsigned int *dest __asm__("$5");
	register unsigned int word __asm__("$4");
	register unsigned int requestPage __asm__("$22");
	register unsigned int positionPage __asm__("$23");
	register unsigned int callbackPage __asm__("$30");
	register struct chain_request *args __asm__("$5");
	register struct chain_request *send __asm__("$16");
	register unsigned int *position __asm__("$7");

	register unsigned int semPage __asm__("$5");
	register char *client __asm__("$4");
	register void (*callback)(void *) __asm__("$11");
	register void *arg __asm__("$3");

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
			__asm__("" : "+r"(next));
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
	__asm__ volatile("" ::: "memory");
	groups = i / 3;
	__asm__("" : "+r"(groups));
	next = groups << 1;
	__asm__("" : "+r"(next));
	end = next + groups;
	__asm__("addiu %0,%1,%%lo(_rdc_data)" : "=r"(args) : "r"(requestPage));
	__asm__("addiu %0,%1,%%lo(_Read_cur_pos)" : "=r"(position) : "r"(positionPage));
	stop = 0xffffffffU;
	__asm__("" : "+r"(stop), "+r"(args), "+r"(position));
	/* Terminate the chain at the last complete three-word record. */
	word = end * 4;
	__asm__ volatile("" : "+r"(word));
	groups = end + 1;
	__asm__ volatile("" : "+r"(groups));
	first = (unsigned int *)(word + (unsigned int)args);
	__asm__ volatile("" : "+r"(first));
	groups *= 4;
	__asm__ volatile("" : "+r"(groups));
	next = end + 2;
	__asm__ volatile("" : "+r"(next) : : "memory");
	*first = stop;
	__asm__ volatile("" ::: "memory");
	second = (unsigned int *)(groups + (unsigned int)args);
	__asm__ volatile("" : "+r"(second));
	next *= 4;
	__asm__ volatile("" : "+r"(next) : : "memory");
	*second = stop;
	__asm__ volatile("" ::: "memory");
	third = (unsigned int *)(next + (unsigned int)args);
	__asm__ volatile("" : "+r"(third));
	*third = stop;
	groups = mode->tries;
	__asm__("" : "+r"(groups));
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
	__asm__ volatile("" ::: "memory");
	__asm__("" ::: "$20");
	/* Each record contains a sector, a length and a tagged address. */
	i = 1;
	__asm__("" : "+r"(i));
	if (i < end) {
		next = (unsigned int)&_rdc_data;
		entry = (unsigned int *)next + 2;

		do {
			addr = entry[0];
			__asm__("" : "+r"(addr));
			if (!(addr & 1)) {
				__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(debug) : "r"(debugPage) : "memory");
				if (debug > 0) {
					register int length __asm__("$6");
					__asm__("lw %0,-4(%1)" : "=r"(length) : "r"(entry) : "memory");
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
	__asm__("" : "+r"(next));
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

struct read_request {
	unsigned int sector, count;
	void *buffer;
	struct read_mode mode;
	void *edges, *position;
};

extern struct read_request _rd_data;
extern char _rd_intr_data[];

extern const char readStart[];
__asm__("readStart = syncText - 24");

/* Share the failure return and use the request page in the precheck slot.
   Only a successful RPC reads the debug flag. */
__asm__(".macro beq result,ready,exit\n.purgem beq\nbeq \\result,\\ready,\\exit\n"
	".macro beq ok,z,end\n.purgem beq\nbeq \\ok,\\z,1f\n"
	".macro daddu dst,src,zero\n.purgem daddu\n.endm\n.endm\n.endm\n"
	".macro bgez value,label\n.purgem bgez\nbgezl \\value,\\label\n"
	".macro b done\n.purgem b\n1: b \\done\n.endm\n.endm");

int sceCdRead(unsigned int sector, unsigned int count, void *destination, struct read_mode *mode)
{
	register void *buffer __asm__("$19") = destination;
	register unsigned int factor __asm__("$2");
	register unsigned int bytes __asm__("$5");
	register unsigned int base __asm__("$2");
	register unsigned int requestPage __asm__("$20");
	register unsigned int edgePage __asm__("$18");
	register unsigned int posPage __asm__("$8");
	register unsigned int edge __asm__("$6");
	register unsigned int pos __asm__("$5");
	register struct read_request *request __asm__("$3");
	register void *dest __asm__("$4");
	register int pattern __asm__("$4");
	register unsigned int *position __asm__("$16");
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
	__asm__ volatile("" ::: "memory");
	pattern = mode->tries;
	__asm__("" : "+r"(pattern));
	__asm__("addiu %0,%1,%%lo(_rd_intr_data)" : "=r"(edge) : "r"(edge));
	__asm__("addiu %0,%1,%%lo(_Read_cur_pos)" : "=r"(pos) : "r"(pos));
	__asm__("" : "+r"(pattern), "+r"(pos), "+r"(edge));
	/* Load the first pattern constant ahead of the mode stores. */
	__asm__ volatile("li $7,1\n.macro li reg,value\n.purgem li\n.endm\n"
		".macro beq test,one,label\n.purgem beq\nbeq \\test,$7,\\label\n.endm"
		: : : "$7", "memory");
	request->mode.tries = pattern;
	request->mode.speed = mode->speed;
	pattern = mode->pattern;
	request->position = (void *)pos;
	__asm__ volatile("" ::: "memory");
	request->mode.pattern = pattern;
	__asm__ volatile("" ::: "memory");
	request->edges = (void *)edge;
	pattern = mode->pattern;
	__asm__("" : "+r"(pattern));
	switch (pattern) {
	case 0:
	default:
		bytes = count << 11;
		break;
	case 1:
		factor = 2328;
		__asm__("" : "+r"(factor));
		bytes = count * factor;
		__asm__("" : "+r"(bytes));
		break;
	case 2:
		factor = 2340;
		__asm__("" : "+r"(factor));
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

extern unsigned char tocbf[];
extern void *_gt_data[3];

/* Let the assembler fill each copy loop delay slot with the destination increment. */
__asm__(".macro addu dest,src,step\n"
	".ifc \\dest,$5\n.ifc \\step,32\n"
	".macro bne lhs,rhs,loop\n.purgem bne\n"
	"addiu \\dest,\\src,\\step\nbne \\lhs,\\rhs,\\loop\n.endm\n"
	".else\naddiu \\dest,\\src,\\step\n.endif\n"
	".else\naddiu \\dest,\\src,\\step\n.endif\n.endm");
__asm__(".macro nop\n.endm");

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

__asm__(".purgem nop\n.purgem addu");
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
	SIGNAL_COMMAND(ncmd_semid);
	return 1;
}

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
	SIGNAL_COMMAND(ncmd_semid);
	return 1;
}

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
	SIGNAL_COMMAND(ncmd_semid);
	return 1;
}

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
	SIGNAL_COMMAND(ncmd_semid);
	return 1;
}

extern int sceSifCheckStatRpc(void *client);
extern const char syncText[], syncSText[], statusText[], readClockText[], clockResultText[];

#ifdef VERSION_EU
__asm__("syncText = cdStrings + 408");
#elif defined(VERSION_US_1_1)
/* This version places debug strings before the local table. */
__asm__("syncText = cdStrings - 416");
#else
__asm__("syncText = cdStrings + 368");
#endif
__asm__("syncSText = syncText + 16");
__asm__("statusText = syncText + 216");
__asm__("readClockText = syncText + 232");
__asm__("clockResultText = syncText + 264");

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

extern int scmd_sema_keep_cmd __attribute__((section(".data")));
extern int _scmd_bind __attribute__((section(".data")));

SAVE_BIND_REGISTER;
BIND_DELAY_ENTRY;
int scmd_prechk(int command)
{
	register int delay __asm__("$2");
	int poll;
	unsigned int high;
	register unsigned int temp __asm__("$3");
	register int bound __asm__("$2");

	cmd_sem_init();
	{
		int id = scmd_semid;
		__asm__ volatile(".set push\n.set noreorder; .set pop" ::: "memory");
		poll = PollSema(id);
	}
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
	__asm__ volatile("" ::: "memory");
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
				RPC_BIND_DELAY(delay);
				continue;
			}
			if (*(int *)(cdrc + 36))
				break;
			delay = 0x100000;
			RPC_BIND_DELAY(delay);
		}
		__asm__ volatile("sw $0,%%lo(_scmd_bind)(%0)" : : "r"(high) : "memory");
	}
	__asm__ volatile(".set push\n.set pop");
	return 1;
}

extern char cdit[];
extern int _i_mode __attribute__((section(".bss")));
extern int _ncmd_bind, _scmd_bk_bind, _it_bind __attribute__((section(".data")));
extern int initCount __asm__("c_cnt.78") __attribute__((section(".data")));
extern const char initError[], initExit[];
__asm__("initError = syncText + 96");
__asm__("initExit = syncText + 128");

int sceCdInit(int requested)
{
	register int *send __asm__("$4");
	register int delay __asm__("$2");
	register int mode __asm__("$18") = requested;
	register int result __asm__("$5");
	register int code __asm__("$9");
	register int *response __asm__("$16");
	register char *client __asm__("$17");
	register unsigned int modePage __asm__("$20");
	register int *input __asm__("$19");
	register unsigned int bindPage __asm__("$23");
	register unsigned int countPage __asm__("$30");
	register unsigned int tmp __asm__("$6");
	register unsigned int bind __asm__("$16");
	register int debugPage __asm__("$22");
	register int reset __asm__("$3");
	register int current __asm__("$5");
	register unsigned int thread __asm__("$2");
	register unsigned int threadPage __asm__("$7");
	register unsigned int seqPage __asm__("$8");
	register unsigned int initial __asm__("$9");
	register unsigned int sf __asm__("$10");
	register unsigned int rd __asm__("$11");
	register unsigned int ncmd __asm__("$12");
	register unsigned int scmd __asm__("$13");
	register unsigned int dr __asm__("$14");
	register unsigned int bk __asm__("$15");
	register unsigned int icmd __asm__("$4");
	register unsigned int errorPage __asm__("$21");
	register unsigned int clientPage __asm__("$2");
	register unsigned int responsePage __asm__("$2");
	register unsigned int ptr __asm__("$2");
	register int flag __asm__("$4");
	register unsigned int seq __asm__("$2");
	register unsigned int other __asm__("$3");
	register unsigned int format __asm__("$4");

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
	__asm__ volatile("lui %0,%%hi(c_cnt.78)" : "=r"(tmp));
	__asm__ volatile("lui %0,%%hi(my_thid)" : "=r"(threadPage));
	__asm__ volatile("lw %0,%%lo(c_cnt.78)(%1)" : "=r"(current) : "r"(tmp) : "memory");
	reset = -1;
	__asm__ volatile("" : "+r"(reset));
	__asm__ volatile("lui %0,%%hi(_it_bind)" : "=r"(bind));
	__asm__ volatile("lui %0,%%hi(Init_seq)" : "=r"(seqPage));
	current++;
	__asm__ volatile("" : "+r"(current));
	initial = 1;
	__asm__ volatile("" : "+r"(initial));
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
	__asm__ volatile("sw %0,%%lo(c_cnt.78)(%1)" : : "r"(current), "r"(tmp) : "memory");
	__asm__ volatile("sw %0,%%lo(_it_bind)(%1)" : : "r"(reset), "r"(bind) : "memory");
	__asm__ volatile(".p2align 3");
bind_client:
	{
		result = sceSifBindRpc(client, 0x80000592, 0);
		if (result < 0) {
			register int count __asm__("$6");
			__asm__("lw %0,%%lo(CD_debug)(%1)" : "=r"(delay) : "r"(debugPage) : "memory");
			__asm__("lw %0,%%lo(c_cnt.78)(%1)" : "=r"(count) : "r"(countPage) : "memory");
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
		__asm__ volatile("" ::: "memory");
		delay = 0x100000;
		RPC_BIND_DELAY(delay);
		goto bind_client;
	}
response_ready:
	__asm__ volatile("9:");
	__asm__ volatile("" ::: "memory");
	ptr = (unsigned int)(response + 3);
	__asm__("" : "+r"(ptr));
	ptr |= 0x20000000;
	__asm__("" : "+r"(ptr));
	__asm__ volatile("" : "+r"(ptr));
	flag = 255;
	__asm__ volatile("" : "+r"(flag));
	/* The non-debug case skips the second load of the sequence page. */
	__asm__(".macro bne value,test,end\n.purgem bne\nbne \\value,\\test,8f\n"
		"lui $2,%hi(Init_seq)\n.endm");
	code = *(int *)ptr;
	__asm__("" : "+r"(code));
	if (code != flag) {
		if (code == 254)
			CD_debug = 1;
	}
	__asm__ volatile("lui %0,%%hi(Init_seq)" : "=r"(seq));
	__asm__ volatile("8: sw $0,%%lo(Init_seq)(%0)" : : "r"(seq) : "memory");
	__asm__ volatile("" : "+r"(mode) : : "memory");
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
		__asm__ volatile("" : "+r"(flag));
		__asm__ volatile("lui %0,%%hi(ncmd_semid)" : "=r"(seq));
		__asm__ volatile("sw %0,%%lo(ncmd_semid)(%1)" : : "r"(flag), "r"(seq) : "memory");
		__asm__ volatile("lui %0,%%hi(scmd_semid)" : "=r"(other));
		__asm__ volatile("sw %0,%%lo(scmd_semid)(%1)" : : "r"(flag), "r"(other) : "memory");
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
extern char cddr[];
extern int _dr_mode __attribute__((section(".bss")));
extern int _scmd_dr_bind __attribute__((section(".data")));
extern const char readyStart[], readyError[], readyEnd[];
__asm__("readyStart = syncText + 144");
__asm__("readyError = syncText + 160");
__asm__("readyEnd = syncText + 192");

int sceCdDiskReady(int requested)
{
	register int delay __asm__("$2");
	register char *client __asm__("$16");
	int id;
	register unsigned int modePage __asm__("$19");
	register unsigned int responsePage __asm__("$20");
	register int *input __asm__("$16");
	register int *response __asm__("$19");
	register char *target __asm__("$4");
	register int mode __asm__("$18") = requested;
	register unsigned int page __asm__("$3");
	register unsigned int debugPage __asm__("$22");
	register unsigned int semPage __asm__("$21");
	register unsigned int semBase __asm__("$16");
	register unsigned int bindPage __asm__("$23");
	register int value __asm__("$2");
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
				RPC_BIND_DELAY(delay);
				continue;
			}
			if (*(int *)(client + 36))
				break;
			delay = 0x100000;
			RPC_BIND_DELAY(delay);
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
		__asm__ volatile("1:");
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
int sceCdBreak(void)
{
	if (!scmd_prechk(30))
		return 0;
	sceCdCbfunc_num = 8;
	if (sceSifCallRpc(cdrc, 22, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SIGNAL_COMMAND(scmd_semid);
		sceCdCbfunc_num = 0;
		return 0;
	}
	sceCdCbfunc_num = 0;
	__asm__ volatile("" ::: "memory");
	SignalSema(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}

int sceCdGetDiskType(void)
{
	if (!scmd_prechk(1))
		return 0;
	if (sceSifCallRpc(cdrc, 3, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SIGNAL_COMMAND(scmd_semid);
		return 0;
	}
	SIGNAL_COMMAND(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}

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

int sceCdGetError(void)
{
	if (!scmd_prechk(3))
		return -1;
	if (sceSifCallRpc(cdrc, 4, 0, 0, 0, scmdrdata, 4, 0, 0) < 0) {
		SIGNAL_COMMAND(scmd_semid);
		return -1;
	}
	SIGNAL_COMMAND(scmd_semid);
	return *(int *)((unsigned int)scmdrdata | 0x20000000);
}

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

int sceCdTrayReq(int mode, unsigned int *count)
{
	int result;

	if (!scmd_prechk(26))
		return -1;
	TrayReq[0] = mode;
	sceSifWriteBackDCache(TrayReq, 4);
	if (sceSifCallRpc(cdrc, 5, 0, TrayReq, 4, scmdrdata, 8, 0, 0) < 0) {
		SIGNAL_COMMAND(scmd_semid);
		return -1;
	}
	if (count)
		*count = *(unsigned int *)((unsigned int)&scmdrdata[1] | 0x20000000);
	result = *(int *)((unsigned int)scmdrdata | 0x20000000);
	SignalSema(scmd_semid);
	return result;
}

int sceCdStInit(unsigned int size, unsigned int banks, void *buf)
{
	stm_status = 0;
	return sceCdStream(size, banks, buf, 5, &dum_mode);
}

int sceCdStStart(unsigned int sector, struct read_mode *mode)
{
	stm_status = 1;
	return sceCdStream(sector, 0, 0, 1, mode);
}

int sceCdStSeek(unsigned int sector)
{
	return sceCdStream(sector, 0, 0, 4, &dum_mode);
}

int sceCdStStop(void)
{
	stm_status = 0;
	return sceCdStream(0, 0, 0, 3, &dum_mode);
}

extern const char stReadStart[], stReadError[], stReadEnd[];
__asm__("stReadStart = syncText + 296");
__asm__("stReadError = syncText + 344");
__asm__("stReadEnd = syncText + 416");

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

unsigned int sceCdStRead(unsigned int wanted, unsigned char *buffer, int mode, unsigned int *error)
{
	register unsigned int sectors __asm__("$16") = wanted;
	register int blocking __asm__("$17") = mode;
	register unsigned int total __asm__("$19") = sectors;
	register unsigned int count __asm__("$18");
	register unsigned int last __asm__("$22");
	unsigned int result;
	register int debug __asm__("$3") = CD_debug;

	__asm__("" : "+r"(debug));

	if (debug > 0)
		printf(stReadStart, sectors);
	if (!stm_status)
		return 0;
	last = 0;
	count = 0;
	sceSifWriteBackDCache(buffer, sectors << 11);
	if (blocking) {
		do {
			result = sceCdStream(0, total - count, buffer + (count << 11), 2, &dum_mode);
			blocking = result & 0xffff;
			sectors = result >> 16;
			count += blocking;
			if (sectors) {
				last = sectors;
				if (CD_debug > 0)
					printf(stReadError, count, blocking, total, sectors);
			}
		} while (count != total && (!sectors || blocking));
		if (CD_debug > 0)
			printf(stReadEnd);
		*error = last;
	} else {
		__asm__("" : "+r"(blocking), "+r"(last), "+r"(count));
		result = sceCdStream(0, sectors, buffer, 2, &dum_mode);
		count = result & 0xffff;
		sectors = result >> 16;
		__asm__("" : "+r"(count), "+r"(sectors));
		*error = sectors;
	}
	return count;
}

__asm__(".purgem nop");
__asm__(".pushsection .rodata\ncdStrings:\n.popsection");
/* The linker pools the sound diagnostics immediately before the CD strings. */
__asm__(".globl sdBindError");
#if defined(VERSION_EU)
__asm__("sdBindError = cdStrings - 120");
#elif defined(VERSION_US_1_1)
__asm__("sdBindError = cdStrings - 944");
#else
__asm__("sdBindError = cdStrings - 160");
#endif
/* The memory card diagnostics precede the sound binding error in every edition. */
__asm__(".globl mcBindError\nmcBindError = sdBindError - 104");
__asm__(".globl mcVersionError\nmcVersionError = sdBindError - 80");
__asm__(".globl mcServerError\nmcServerError = sdBindError - 40");
__asm__(".globl sdThreadError\nsdThreadError = sdBindError + 16");
#ifdef VERSION_EU
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/rodata.0000_0358.s\"");
#elif defined(VERSION_US_1_1)
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/rodata.0000_0020.s\"");
#else
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/rodata.0000_0330.s\"");
#endif

int sceCdStPause(void)
{
	stm_status = 0;
	if (CD_debug > 0)
		printf("sceCdStPause call\n");
	return sceCdStream(0, 0, 0, 7, &dum_mode);
}

int sceCdStResume(void)
{
	stm_status = 1;
	if (CD_debug > 0)
		printf("sceCdStResume call\n");
	return sceCdStream(0, 0, 0, 8, &dum_mode);
}

int sceCdStStat(void)
{
	if (CD_debug > 0)
		printf("sceCdStStat call\n");
	return sceCdStream(0, 0, 0, 6, &dum_mode);
}

struct stream_request {
	unsigned int sector, size;
	void *buffer;
	int command;
	struct read_mode mode;
};

extern struct stream_request _rs_data;
extern const char streamStart[], streamSend[];
__asm__("streamStart = syncText + 520");
__asm__("streamSend = syncText + 544");

int sceCdStream(unsigned int start, unsigned int size, void *buf, int cmd, struct read_mode *mode)
{
	int result;

	if (!ncmd_prechk(15))
		return 0;
	if (*(volatile int *)&CD_debug > 0)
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
__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/data.s\"");
__asm__(".section .rodata\n.align 3\n.previous");
#ifdef VERSION_EU
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/rodata.03a0_03d0.s\"");
#elif defined(VERSION_US_1_1)
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/rodata.0068_0098.s\"");
#else
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/rodata.0378_03a8.s\"");
#endif
__asm__(".include \"asm/data/lib/sce/eecdvd.c.0/bss.s\"");
