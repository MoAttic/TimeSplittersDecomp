/* TimeSplitters (USA) v2.00, mcard/mcard.c. */
typedef struct {
	char Head[4];
	unsigned short Reserv1;
	unsigned short OffsLF;
	unsigned int Reserv2;
	unsigned int TransRate;
	int BgColor[4][4];
	float LightDir[3][4];
	float LightColor[3][4];
	float Ambient[4];
	unsigned char TitleName[68];
	unsigned char FNameView[64];
	unsigned char FNameCopy[64];
	unsigned char FNameDel[64];
	unsigned char Reserve3[512];
} sceMcIconSys;

extern void sceMcInit(void);
extern int sceMcUnformat(int port, int slot);
extern void sceMcSync(int mode, int *cmd, int *result);
extern void *fileLoad(const char *name, int flags, int *out_size);
extern void *memset(void *s, int c, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern char *strcpy(char *dst, const char *src);
extern void *memAlloc(int size);
extern unsigned int crcCalc(void *data, int size);
extern int crcCheck(void *data, int size, unsigned int crc);

extern char mcard_title0[];
extern char mcard_save_ico[];
extern char mcard_title1[];
extern char mcard_map_ico[];
extern char mcard_host_save_ico[];
extern char mcard_host_map_ico[];
extern char mcard_dir_opt[];
extern char mcard_dir_map[];
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
/* The icon header string has no label of its own here: it follows write_fd. */
extern char mcard_write_fd_area[] __asm__("write_fd") __attribute__((aligned(4)));
#define mcard_ps2d (mcard_write_fd_area + 8)
#else
extern char mcard_ps2d[] __attribute__((aligned(4)));
#endif

extern int mcardresult;
extern int mcardstate;
extern int port;
extern int slot;
extern int checkcards_port;
extern int checkcards_slot;
extern int checkcards_type;
extern int checkcards_free;
extern int checkcards_format;
extern int mkdir_overwriteok;
extern int mkdir_copyprotect;
extern int mkdir_fd;
extern void *read_buffer;
extern int request_read_len;
extern int read_fd;
extern void *write_buffer;
extern int write_len;
extern int write_overwriteok;
extern int write_fd;

extern void *checkcards_cards_array;
extern void *checkcards_free_array;
extern void *checkcards_state_array;
extern char *getentspace_path;
extern int *getentspace_retval;
extern int mkdir_gamedir;
extern char *iconfilename[2];
extern void *iconfiledata[2];
extern int iconfilesize[2];
extern int getdir_flags;
extern int result_read_len;
extern int read_seek;
extern int write_seek;

extern char mkdir_dirname[128];
extern sceMcIconSys mkdir_iconsys;
extern char mkdir_fileattr[64];
extern char getdir_table[448];
extern char read_filename[128];
extern char write_filename[128];
extern char delete_filename[128];
extern char exists_filename[128];

char mkdir_tmpbuf[512] = { 0 };

typedef struct { int v[16]; } Mat4i;
typedef struct { float v[12]; } Mat3x4f;
typedef struct { float v[4]; } Vec4f;

Mat4i bgcolor __attribute__((section(".data"))) = { {
	0, 0, 0, 0,
	0, 0, 0x20, 0,
	0x40, 0x40, 0x60, 0,
	0x40, 0x40, 0x80, 0
} };
Mat3x4f lightdir __attribute__((section(".data"))) = { {
	0.5f, 0.5f, 0.5f, 0.0f,
	0.0f, -0.4f, -0.1f, 0.0f,
	-0.5f, -0.5f, 0.5f, 0.0f
} };
Mat3x4f lightcol __attribute__((section(".data"))) = { {
	0.03f, 0.48f, 0.48f, 0.0f,
	0.33f, 0.5f, 0.33f, 0.0f,
	0.14f, 0.14f, 0.38f, 0.0f
} };
Vec4f ambient __attribute__((section(".data"))) = { { 0.2f, 0.1f, 0.1f, 0.0f } };

extern void makeIconSys(int type);

void makeIconSys(int type)
{
	int lf;
	char *title;
	char *ico;
	if (type == 0) {
		title = mcard_title0;
		ico = mcard_save_ico;
		lf = 26;
	} else {
		title = mcard_title1;
		ico = mcard_map_ico;
		lf = 26;
	}
	memset(&mkdir_iconsys, 0, sizeof(sceMcIconSys));
	memcpy(mkdir_iconsys.Head, mcard_ps2d, 5);
	strcpy((char *)mkdir_iconsys.TitleName, title);
	mkdir_iconsys.OffsLF = lf;
	mkdir_iconsys.TransRate = 48;
	memcpy(mkdir_iconsys.BgColor, &bgcolor, sizeof(mkdir_iconsys.BgColor));
	memcpy(mkdir_iconsys.LightDir, &lightdir, sizeof(mkdir_iconsys.LightDir));
	memcpy(mkdir_iconsys.LightColor, &lightcol, sizeof(mkdir_iconsys.LightColor));
	memcpy(mkdir_iconsys.Ambient, &ambient, sizeof(mkdir_iconsys.Ambient));
	strcpy((char *)mkdir_iconsys.FNameView, ico);
	strcpy((char *)mkdir_iconsys.FNameCopy, ico);
	strcpy((char *)mkdir_iconsys.FNameDel, ico);
}

int mcardIconClusters(int type) {
#ifdef VERSION_US_1_1
	int s = (iconfilesize[type] + 1023) & 0xfffffc00;
	int res = s + 1024;
	res += s;
	res += s;
	return res >> 10;
#else
	return (int)(((iconfilesize[type] + 1023) & 0xfffffc00) + 1024) >> 10;
#endif
}

void mcardMake(void) {
	sceMcInit();
}

void mcardReset(void) {
	iconfilename[0] = mcard_save_ico;
	iconfilename[1] = mcard_map_ico;
	iconfiledata[0] = fileLoad(mcard_host_save_ico, 1, &iconfilesize[0]);
	iconfiledata[1] = fileLoad(mcard_host_map_ico, 1, &iconfilesize[1]);
	mcardstate = 0;
}

void mcardEnd(void) {
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/mcardTick.s\"\n"
	"\t.popsection\n"
);

void mcunformat(void) {
	sceMcUnformat(port, slot);
	sceMcSync(0, 0, 0);
}

void mcardCheckCards(void *cards, void *frees, void *states) {
	checkcards_cards_array = cards;
	checkcards_free_array = frees;
	checkcards_state_array = states;
	mcardstate = 1;
	mcardresult = 0;
}

void mcardSelectCard(int p, int s) {
	port = p;
	slot = s;
}

void mcardFormat(void) {
	mcardresult = 0;
	mcardstate = 6;
}

void mcardGetEntSpace(char *path, int *ret) {
	getentspace_path = path;
	getentspace_retval = ret;
	mcardstate = 8;
	mcardresult = 0;
}

void mcardMkdir(int type, int overwrite, int copyprot) {
	const char *dir;
	if (type == 0) {
		dir = mcard_dir_opt;
	} else {
		dir = mcard_dir_map;
	}
	makeIconSys(type);
	strcpy(mkdir_dirname, dir);
	mkdir_gamedir = type;
	mkdir_overwriteok = overwrite;
	mkdir_copyprotect = copyprot;
	mcardstate = 14;
	getdir_flags = 0;
	mcardresult = 0;
}

void mcardCheckDir(int type) {
	const char *dir;
	if (type == 0) {
		dir = mcard_dir_opt;
	} else {
		dir = mcard_dir_map;
	}
	makeIconSys(type);
	strcpy(mkdir_dirname, dir);
	mkdir_gamedir = type;
	mcardstate = 16;
	getdir_flags = 0;
	mcardresult = 0;
}

void mcardFileExists(const char *name) {
	strcpy(exists_filename, name);
	mcardresult = 0;
	mcardstate = 10;
}

void mcardFileRead(const char *name, void *buf, int len, int seek) {
	strcpy(read_filename, name);
	read_buffer = buf;
	request_read_len = len;
	read_seek = seek;
	mcardstate = 32;
	mcardresult = 0;
}

void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek) {
	strcpy(write_filename, name);
	write_buffer = buf;
	write_len = len;
	write_overwriteok = overwrite;
	write_seek = seek;
	mcardstate = 40;
	mcardresult = 0;
}

void mcardFileDelete(const char *name) {
	strcpy(delete_filename, name);
	mcardresult = 0;
	mcardstate = 48;
}

int mcardGetResult(void) {
	return mcardresult;
}

int memcardFileSize(int size) {
	return size + 8;
}

void *memcardFileAlloc(int size) {
	return memAlloc((int)((unsigned int)(size + 23) & ~15U));
}

void memcardFileMakeCRC(char *buf, int version, int size) {
	*(int *)buf = version;
	*(unsigned int *)(size + (unsigned int)buf + 4) = crcCalc(buf + 4, size);
}

int memcardFileCheck(char *buf, int version, int size) {
	if (*(int *)buf != version) {
		return 0;
	}
	return crcCheck(buf + 4, size, *(unsigned int *)(size + (unsigned int)buf + 4));
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"mcard_title0:\n"
	"\t.word 0x89827382, 0x85828d82, 0x90827282, 0x89828c82\n"
	"\t.word 0x94829482, 0x92828582, 0x69819382, 0x81826682\n"
	"\t.word 0x85828d82, 0x72824081, 0x94828582, 0x89829482\n"
	"\t.word 0x87828e82, 0x6a819382, 0x00000000, 0x00000000\n"
"mcard_save_ico:\n"
	"\t.word 0x61737374, 0x692e6576, 0x00006f63, 0x00000000\n"
"mcard_title1:\n"
	"\t.word 0x89827382, 0x85828d82, 0x90827282, 0x89828c82\n"
	"\t.word 0x94829482, 0x92828582, 0x69819382, 0x81827282\n"
	"\t.word 0x85829682, 0x40818482, 0x81826c82, 0x93829082\n"
	"\t.word 0x00006a81, 0x00000000\n"
"mcard_map_ico:\n"
	"\t.word 0x616d7374, 0x692e7370, 0x00006f63, 0x00000000\n"
"mcard_host_save_ico:\n"
	"\t.word 0x74736f68, 0x636d3a30, 0x2f647261, 0x61737374, 0x692e6576, 0x00006f63\n"
"mcard_host_map_ico:\n"
	"\t.word 0x74736f68, 0x636d3a30, 0x2f647261, 0x616d7374\n"
	"\t.word 0x692e7370, 0x00006f63, 0x6e6f6369, 0x7379732e\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.popsection\n"
);

#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(
	".include \"asm/data/mcard/mcard.c.0/rodata.00e0_04b0.s\"\n"
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
"mcard_dir_opt:\n"
#ifdef VERSION_EU
	"\t.asciz \"/BESLES-50078-TS1-OPT\"\n"
#else
	"\t.asciz \"/BASLUS-20090-TS1-OPT\"\n"
#endif
	"\t.align 3\n"
"mcard_dir_map:\n"
#ifdef VERSION_EU
	"\t.asciz \"/BESLES-50078-TS1-MAP\"\n"
#else
	"\t.asciz \"/BASLUS-20090-TS1-MAP\"\n"
#endif
	"\t.align 3\n"
	"\t.popsection\n"
	".include \"asm/data/mcard/mcard.c.0/rodata.04e0_04e8.s\"\n"
	".include \"asm/data/mcard/mcard.c.0/sdata.s\"\n"
	".include \"asm/data/mcard/mcard.c.0/sbss.s\"\n"
	".include \"asm/data/mcard/mcard.c.0/bss.s\"\n"
);
#else
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word (mcardTick + 0x10f4), (mcardTick + 0x48), (mcardTick + 0xbc), (mcardTick + 0xe0)\n"
	"\t.word (mcardTick + 0x124), (mcardTick + 0x268), (mcardTick + 0x2cc), (mcardTick + 0x2ec)\n"
	"\t.word (mcardTick + 0x320), (mcardTick + 0x344), (mcardTick + 0x378), (mcardTick + 0x3a4)\n"
	"\t.word (mcardTick + 0x430), (mcardTick + 0x44c), (mcardTick + 0x4c0), (mcardTick + 0x4e8)\n"
	"\t.word (mcardTick + 0x56c), (mcardTick + 0x5c0), (mcardTick + 0x70c), (mcardTick + 0x77c)\n"
	"\t.word (mcardTick + 0x7dc), (mcardTick + 0x804), (mcardTick + 0x868), (mcardTick + 0x884)\n"
	"\t.word (mcardTick + 0x8d8), (mcardTick + 0x944), (mcardTick + 0x9a8), (mcardTick + 0x9e4)\n"
	"\t.word (mcardTick + 0xa58), (mcardTick + 0xa74), (mcardTick + 0xac8), (mcardTick + 0xb34)\n"
	"\t.word (mcardTick + 0xb8c), (mcardTick + 0xbb8), (mcardTick + 0xc4c), (mcardTick + 0xc70)\n"
	"\t.word (mcardTick + 0xccc), (mcardTick + 0xcf0), (mcardTick + 0xd6c), (mcardTick + 0xd88)\n"
	"\t.word (mcardTick + 0xe18), (mcardTick + 0xe50), (mcardTick + 0xecc), (mcardTick + 0xef0)\n"
	"\t.word (mcardTick + 0xf4c), (mcardTick + 0xf70), (mcardTick + 0xfe4), (mcardTick + 0x1000)\n"
	"\t.word (mcardTick + 0x1058), (mcardTick + 0x1080), 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0x414), (mcardTick + 0x414), (mcardTick + 0x414), (mcardTick + 0x414)\n"
	"\t.word (mcardTick + 0x414), (mcardTick + 0x414), (mcardTick + 0x404), (mcardTick + 0x414)\n"
	"\t.word (mcardTick + 0x40c), 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0x4a4), (mcardTick + 0x4a4), (mcardTick + 0x4a4), (mcardTick + 0x4a4)\n"
	"\t.word (mcardTick + 0x4a4), (mcardTick + 0x4a4), (mcardTick + 0x4a4), (mcardTick + 0x4a4)\n"
	"\t.word (mcardTick + 0x49c), (mcardTick + 0x49c), (mcardTick + 0x494), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x548), (mcardTick + 0x564)\n"
	"\t.word (mcardTick + 0x55c), (mcardTick + 0x10e8), (mcardTick + 0x530), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x704), 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x7d4)\n"
	"\t.word (mcardTick + 0x7cc), 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x860)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x8cc), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x9a0)\n"
	"\t.word (mcardTick + 0x10e8), 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0xa50)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0xabc), 0x00000000\n"
	"\t.word (mcardTick + 0xc28), (mcardTick + 0xc28), (mcardTick + 0xc28), (mcardTick + 0xc28)\n"
	"\t.word (mcardTick + 0xc28), (mcardTick + 0xc28), (mcardTick + 0xc28), (mcardTick + 0xc28)\n"
	"\t.word (mcardTick + 0xc20), 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0xdfc), (mcardTick + 0xdfc), (mcardTick + 0xdfc), (mcardTick + 0xdfc)\n"
	"\t.word (mcardTick + 0xdfc), (mcardTick + 0xdfc), (mcardTick + 0xdfc), (mcardTick + 0xdfc)\n"
	"\t.word (mcardTick + 0xdf4), (mcardTick + 0xdf4), (mcardTick + 0xdd0), 0x00000000\n"
	"\t.word (mcardTick + 0xec4), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0xebc)\n"
	"\t.word (mcardTick + 0xeb4), 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word (mcardTick + 0xfdc), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0xfd4)\n"
	"\t.word (mcardTick + 0xfcc), (mcardTick + 0x10e8), (mcardTick + 0x10e8), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x1050), (mcardTick + 0x1050), (mcardTick + 0x1048), 0x00000000\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10d0), (mcardTick + 0x10e8)\n"
	"\t.word (mcardTick + 0x10e8), (mcardTick + 0x10e8), (mcardTick + 0x10c8), 0x00000000\n"
"mcard_dir_opt:\n"
	"\t.word 0x5341422f, 0x2d53554c, 0x39303032, 0x53542d30, 0x504f2d31, 0x00000054\n"
"mcard_dir_map:\n"
	"\t.word 0x5341422f, 0x2d53554c, 0x39303032, 0x53542d30, 0x414d2d31, 0x00000050\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl mcardresult\n"
"mcardresult:\n"
	"\t.word 0x00000001\n"
	"\t.globl mcardstate\n"
"mcardstate:\n"
	"\t.word 0x00000000\n"
	"\t.globl port\n"
"port:\n"
	"\t.word 0xffffffff\n"
	"\t.globl slot\n"
"slot:\n"
	"\t.word 0xffffffff\n"
	"\t.globl checkcards_port\n"
"checkcards_port:\n"
	"\t.word 0xffffffff\n"
	"\t.globl checkcards_slot\n"
"checkcards_slot:\n"
	"\t.word 0xffffffff\n"
	"\t.globl checkcards_type\n"
"checkcards_type:\n"
	"\t.word 0xffffffff\n"
	"\t.globl checkcards_free\n"
"checkcards_free:\n"
	"\t.word 0xffffffff\n"
	"\t.globl checkcards_format\n"
"checkcards_format:\n"
	"\t.word 0xffffffff\n"
	"\t.globl mkdir_overwriteok\n"
"mkdir_overwriteok:\n"
	"\t.word 0x00000000\n"
	"\t.globl mkdir_copyprotect\n"
"mkdir_copyprotect:\n"
	"\t.word 0x00000000\n"
	"\t.globl mkdir_fd\n"
"mkdir_fd:\n"
	"\t.word 0xffffffff\n"
	"\t.globl read_buffer\n"
"read_buffer:\n"
	"\t.word 0x00000000\n"
	"\t.globl request_read_len\n"
"request_read_len:\n"
	"\t.word 0xffffffff\n"
	"\t.globl read_fd\n"
"read_fd:\n"
	"\t.word 0xffffffff\n"
	"\t.globl write_buffer\n"
"write_buffer:\n"
	"\t.word 0x00000000\n"
	"\t.globl write_len\n"
"write_len:\n"
	"\t.word 0xffffffff\n"
	"\t.globl write_overwriteok\n"
"write_overwriteok:\n"
	"\t.word 0x00000000\n"
	"\t.globl write_fd\n"
"write_fd:\n"
	"\t.word 0xffffffff\n"
	"\t.popsection\n"
	".pushsection .sdata.p1,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x00000000\n"
"mcard_ps2d:\n"
	"\t.word 0x44325350, 0x00000000, 0x2a2f7325\n"
	"\t.word 0x00000000, 0x252f7325, 0x00000073\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl checkcards_cards_array\n"
"checkcards_cards_array:\n"
	"\t.space 4\n"
	"\t.globl checkcards_free_array\n"
"checkcards_free_array:\n"
	"\t.space 4\n"
	"\t.globl checkcards_state_array\n"
"checkcards_state_array:\n"
	"\t.space 4\n"
	"\t.globl getentspace_path\n"
"getentspace_path:\n"
	"\t.space 4\n"
	"\t.globl getentspace_retval\n"
"getentspace_retval:\n"
	"\t.space 4\n"
	"\t.globl mkdir_gamedir\n"
"mkdir_gamedir:\n"
	"\t.space 4\n"
	"\t.globl iconfilename\n"
"iconfilename:\n"
	"\t.space 8\n"
	"\t.globl iconfiledata\n"
"iconfiledata:\n"
	"\t.space 8\n"
	"\t.globl iconfilesize\n"
"iconfilesize:\n"
	"\t.space 8\n"
	"\t.globl getdir_flags\n"
"getdir_flags:\n"
	"\t.space 4\n"
	"\t.globl result_read_len\n"
"result_read_len:\n"
	"\t.space 4\n"
	"\t.globl read_seek\n"
"read_seek:\n"
	"\t.space 4\n"
	"\t.globl write_seek\n"
"write_seek:\n"
	"\t.space 4\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl mkdir_dirname\n"
"mkdir_dirname:\n"
	"\t.space 128\n"
	"\t.globl mkdir_iconsys\n"
"mkdir_iconsys:\n"
	"\t.space 1024\n"
	"\t.globl mkdir_fileattr\n"
"mkdir_fileattr:\n"
	"\t.space 64\n"
	"\t.globl getdir_table\n"
"getdir_table:\n"
	"\t.space 448\n"
	"\t.globl read_filename\n"
"read_filename:\n"
	"\t.space 128\n"
	"\t.globl write_filename\n"
"write_filename:\n"
	"\t.space 128\n"
	"\t.globl delete_filename\n"
"delete_filename:\n"
	"\t.space 128\n"
	"\t.globl exists_filename\n"
"exists_filename:\n"
	"\t.space 128\n"
	"\t.popsection\n"
);
#endif
