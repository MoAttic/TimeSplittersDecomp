#include "../../include/mcard.h" /* TimeSplitters (USA) v2.00, mcard/mcard.c. */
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
	unsigned char FNameNormal[64];
	unsigned char FNameCopy[64];
	unsigned char FNameDel[64];
	unsigned char Reserve3[512];
} sceMcIconSys;

extern void sceMcInit(void);
extern int sceMcUnformat(int port, int slot);
extern int sceMcSync(int mode, int *cmd, int *result);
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

extern int *checkcards_cards_array;
extern int *checkcards_free_array;
extern int *checkcards_state_array;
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
typedef struct {
	char timestamps[16];
	int size;
	char attributes[12];
	char name[32];
} CardDirEntry;
extern CardDirEntry getdir_table[7];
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

/**
 * Builds the icon.sys record for a save type. Type 0 is the options save, any other the map save.
 *
 * @param type Save type.
 */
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
	strcpy((char *)mkdir_iconsys.FNameNormal, ico);
	strcpy((char *)mkdir_iconsys.FNameCopy, ico);
	strcpy((char *)mkdir_iconsys.FNameDel, ico);
}

/**
 * Counts the memory card clusters that the icon files of a save take. The 1.1 build counts one
 * extra copy of the icon data.
 *
 * @param type Save type.
 * @return Number of 1 KiB clusters.
 */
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

/**
 * Initialises the memory card library.
 */
void mcardMake(void) {
	sceMcInit();
}

/**
 * Loads the icon files and returns the card state machine to idle.
 */
void mcardReset(void) {
	iconfilename[0] = mcard_save_ico;
	iconfilename[1] = mcard_map_ico;
	iconfiledata[0] = fileLoad(mcard_host_save_ico, 1, &iconfilesize[0]);
	iconfiledata[1] = fileLoad(mcard_host_map_ico, 1, &iconfilesize[1]);
	mcardstate = 0;
}

/**
 * Ends the memory card module. Does nothing.
 */
void mcardEnd(void) {
}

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

extern int sceMcGetInfo(int, int, int *, int *, int *);
extern int sceMcFormat(int, int);
extern int sceMcGetEntSpace(int, int, const char *);
extern int sceMcOpen(int, int, const char *, int);
extern int sceMcClose(int);
extern int sceMcMkdir(int, int, const char *);
extern int sceMcGetDir(int, int, const char *, int, int, void *);
extern int sceMcWrite(int, const void *, int);
extern int sceMcRead(int, void *, int);
extern int sceMcSeek(int, int, int);
extern int sceMcSetFileInfo(int, int, const char *, void *, int);
extern int sceMcDelete(int, int, const char *);
extern int sprintf(char *, const char *, ...);
extern int strcmp(const char *, const char *);

#define CARD_INDEX (checkcards_port * 4 + checkcards_slot)
#define FINISH(code) (mcardstate = 0, mcardresult = (code))
#define SUBMIT(call, next) if ((call) != 0) FINISH(3); else mcardstate = (next)

/**
 * Runs one step of the memory card state machine and posts the result of a finished command.
 */
void mcardTick(void)
{
	int result, cmd;
	int i;
	register int status;

	switch (mcardstate) {
	case 0:
		break;
	case 1:
		checkcards_slot = checkcards_port = 0;
		while (checkcards_cards_array[CARD_INDEX] != 1) {
			if (++checkcards_slot == 4) {
				checkcards_slot = 0;
				if (++checkcards_port == 2) {
					FINISH(1);
					return;
				}
			}
		}
		mcardstate = 3;
		break;
	case 2:
		if (sceMcSync(1, 0, &result) == 1)
			mcardstate = 3;
		break;
	case 3:
		status = sceMcGetInfo(checkcards_port, checkcards_slot, &checkcards_type,
			checkcards_free_array ? &checkcards_free : 0, &checkcards_format);
		
		if (status == 0)
			mcardstate = 4;
		else if (status > 0)
			mcardstate = 2;
		else
			FINISH(3);
		break;
	case 4:
		status = sceMcSync(1, 0, &result);
		if (status != 1)
			break;
		if (checkcards_state_array) {
			int *state = &checkcards_state_array[CARD_INDEX];
			switch (result) {
			case 0: *state = 0; break;
			case -1: *state = 1; break;
			case -2: *state = 2; break;
			default: *state = 3; break;
			}
		}
		switch (result) {
		case 0:
		case -1:
		case -2:
			if (checkcards_type == 2) {
				if (checkcards_format) {
					checkcards_cards_array[CARD_INDEX] = 4;
					if (checkcards_free_array)
						checkcards_free_array[CARD_INDEX] = checkcards_free;
				} else {
					checkcards_cards_array[CARD_INDEX] = 5;
				}
			} else {
				checkcards_cards_array[CARD_INDEX] = 3;
			}
			break;
		case -10:
		default:
			checkcards_cards_array[CARD_INDEX] = 1;
			break;
		}
		mcardstate = 5;
		break;
	case 5:
		do {
			if (++checkcards_slot == 4) {
				checkcards_slot = 0;
				if (++checkcards_port == 2) {
					FINISH(1);
					return;
				}
			}
		} while (checkcards_cards_array[CARD_INDEX] != 1);
		mcardstate = 3;
		break;
	case 6:
		SUBMIT(sceMcFormat(port, slot), 7);
		break;
	case 7:
		status = sceMcSync(1, 0, &result);
		if (status == 1) {
			if (result == 0)
				(mcardresult = 1, mcardstate = 0);
			else
				FINISH(3);
		}
		break;
	case 8:
		SUBMIT(sceMcGetEntSpace(port, slot, getentspace_path), 9);
		break;
	case 9:
		status = sceMcSync(1, 0, &result);
		if (status == 1) {
			if (result >= 0) {
				*getentspace_retval = result;
				(mcardresult = 1, mcardstate = 0);
			} else {
				FINISH(3);
			}
		}
		break;
	case 10:
		SUBMIT(sceMcOpen(port, slot, exists_filename, 1), 11);
		break;
	case 11:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result >= 0) {
			mkdir_fd = result;
			mcardstate = 12;
		} else {
			switch (result) {
			case -4: FINISH(5); break;
			case -2: FINISH(6); break;
			case -10: case -7: case -5: case -3:
			default:
				mcardstate = 0;
				if (result <= -10)
					mcardresult = 4;
				else
					mcardresult = 3;
				break;
			}
		}
		break;
	case 12:
		SUBMIT(sceMcClose(mkdir_fd), 13);
		break;
	case 13:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0: FINISH(1); break;
		case -1: case -2: FINISH(6); break;
		case -10: case -7: case -4:
		default:
			mcardstate = 0;
			if (result <= -10)
				mcardresult = 4;
			else
				mcardresult = 3;
			break;
		}
		break;
	case 14:
		SUBMIT(sceMcMkdir(port, slot, mkdir_dirname), 15);
		break;
	case 15:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0:
			getdir_flags |= 0x100;
			mcardstate = 18;
			break;
		case -4:
			if (mkdir_overwriteok)
				mcardstate = 16;
			else
				FINISH(3);
			break;
		case -2: FINISH(6); break;
		case -3: FINISH(7); break;
		case -10: case -7: default: FINISH(3); break;
		}
		break;
	case 16:
		sprintf(mkdir_tmpbuf, mcard_ps2d + 8, mkdir_dirname);
		SUBMIT(sceMcGetDir(port, slot, mkdir_tmpbuf, 0, 7, getdir_table), 17);
		break;
	case 17:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result >= 0) {
			for (i = 0; i < result; i++) {
			}
			for (i = 0; i < 7 && i < result; i++) {
				char *name = getdir_table[i].name;
				if (!strcmp(name, mcard_host_map_ico + 24)) {
					getdir_flags |= 1;
					if (getdir_table[i].size != sizeof(mkdir_iconsys))
						getdir_flags |= 0x10;
				} else if (!strcmp(name, iconfilename[mkdir_gamedir])) {
					getdir_flags |= 2;
					if (getdir_table[i].size != iconfilesize[mkdir_gamedir])
						getdir_flags |= 0x20;
				}
			}
			mcardstate = 18;
		} else {
			switch (result) {
			case -2: FINISH(6); break;
			case -10: case -7: case -5: case -4: case -3: default: FINISH(3); break;
			}
		}
		break;
	case 18:
		if ((getdir_flags & 0x11) == 1) {
			mcardstate = 24;
			break;
		}
		sprintf(mkdir_tmpbuf, mcard_ps2d + 16, mkdir_dirname, mcard_host_map_ico + 24);
		SUBMIT(sceMcOpen(port, slot, mkdir_tmpbuf, (getdir_flags & 1) ? 2 : 514), 19);
		break;
	case 19:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result >= 0) {
			mkdir_fd = result;
			mcardstate = 20;
		} else {
			switch (result) {
			case -2: FINISH(6); break;
			case -3: FINISH(7); break;
			case -10: case -7: case -5: case -4: default: FINISH(3); break;
			}
		}
		break;
	case 20:
		SUBMIT(sceMcWrite(mkdir_fd, &mkdir_iconsys, sizeof(mkdir_iconsys)), 21);
		break;
	case 21:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result == sizeof(mkdir_iconsys))
			mcardstate = 22;
		else {
			switch (result) {
			case -3: FINISH(7); break;
			case -10: case -7: case -4: case -2: case 0: default: FINISH(3); break;
			}
		}
		break;
	case 22:
		SUBMIT(sceMcClose(mkdir_fd), 23);
		break;
	case 23:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0: mcardstate = 24; break;
		case -10: case -7: case -4: case -2: default: FINISH(3); break;
		}
		break;
	case 24:
		if ((getdir_flags & 0x22) == 2) {
			mcardstate = 30;
			break;
		}
		sprintf(mkdir_tmpbuf, mcard_ps2d + 16, mkdir_dirname, mkdir_iconsys.FNameNormal);
		SUBMIT(sceMcOpen(port, slot, mkdir_tmpbuf, (getdir_flags & 2) ? 2 : 514), 25);
		break;
	case 25:
		if (sceMcSync(1, &cmd, &result) != 1)
			break;
		if (result >= 0) {
			mkdir_fd = result;
			mcardstate = 26;
		} else {
			switch (result) {
			case -3: FINISH(7); break;
			case -10: case -7: case -5: case -4: case -2: default: FINISH(3); break;
			}
		}
		break;
	case 26:
		SUBMIT(sceMcWrite(mkdir_fd, iconfiledata[mkdir_gamedir], iconfilesize[mkdir_gamedir]), 27);
		break;
	case 27:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result == iconfilesize[mkdir_gamedir])
			mcardstate = 28;
		else {
			switch (result) {
			case -3: FINISH(7); break;
			case -10: case -7: case -4: case -2: case 0: default: FINISH(3); break;
			}
		}
		break;
	case 28:
		SUBMIT(sceMcClose(mkdir_fd), 29);
		break;
	case 29:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0: mcardstate = 30; break;
		case -10: case -7: case -4: case -2: default: FINISH(3); break;
		}
		break;
	case 30:
		if (!(getdir_flags & 0x100) || !mkdir_copyprotect) {
			FINISH(1);
			break;
		}
		memset(mkdir_fileattr, 0, sizeof(mkdir_fileattr));
		*(unsigned short *)(mkdir_fileattr + 20) = 47;
		SUBMIT(sceMcSetFileInfo(port, slot, mkdir_dirname, mkdir_fileattr, 4), 31);
		break;
	case 31:
		status = sceMcSync(1, 0, &result);
		if (status != 1)
			break;
		switch (result) {
		case 0: (mcardresult = status, mcardstate = 0); break;
		case -2: FINISH(6); break;
		case -7: case -4: default: FINISH(3); break;
		}
		break;
	case 32:
		SUBMIT(sceMcOpen(port, slot, read_filename, 1), 33);
		break;
	case 33:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result >= 0) {
			read_fd = result;
			if (read_seek > 0)
				mcardstate = 34;
			else
				mcardstate = 36;
		} else {
			switch (result) {
			case -2: FINISH(6); break;
			case -10: case -7: case -5: case -4: case -3:
			default:
				if (result == -4)
					mcardresult = 5;
				else if (result <= -10)
					mcardresult = 4;
				else
					mcardresult = 3;
				mcardstate = 0;
				break;
			}
		}
		break;
	case 34:
		SUBMIT(sceMcSeek(read_fd, read_seek, 0), 35);
		break;
	case 35:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result == read_seek)
			mcardstate = 36;
		else {
			switch (result) {
			case -2: FINISH(6); break;
			case -7: case -4: default: FINISH(3); break;
			}
		}
		break;
	case 36:
		SUBMIT(sceMcRead(read_fd, read_buffer, request_read_len), 37);
		break;
	case 37:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result >= 0) {
			result_read_len = result;
			mcardstate = 38;
		} else {
			switch (result) {
			case -1: case -2: FINISH(6); break;
			case -7: case -4: default:
				if (result <= -10)
					mcardresult = 4;
				else
					mcardresult = 3;
				mcardstate = 0;
				break;
			}
		}
		break;
	case 38:
		SUBMIT(sceMcClose(read_fd), 39);
		break;
	case 39:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0: FINISH(result_read_len == request_read_len ? 1 : 2); break;
		case -1: case -2: FINISH(6); break;
		case -10: case -7: case -4:
		default:
			if (result <= -10)
				mcardresult = 4;
			else
				mcardresult = 3;
			mcardstate = 0;
			break;
		}
		break;
	case 40:
		SUBMIT(sceMcOpen(port, slot, write_filename, write_overwriteok ? 2 : 514), 41);
		break;
	case 41:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result >= 0) {
			write_fd = result;
			if (write_seek > 0)
				mcardstate = 42;
			else
				mcardstate = 44;
		} else {
			switch (result) {
			case -2: FINISH(6); break;
			case -3: FINISH(7); break;
			case -10: FINISH(4); break;
			case -7: case -4: default: FINISH(3); break;
			}
		}
		break;
	case 42:
		SUBMIT(sceMcSeek(write_fd, write_seek, 0), 43);
		break;
	case 43:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result == write_seek)
			mcardstate = 44;
		else {
			switch (result) {
			case -2: FINISH(6); break;
			case -7: case -4: default: FINISH(3); break;
			}
		}
		break;
	case 44:
		SUBMIT(sceMcWrite(write_fd, write_buffer, write_len), 45);
		break;
	case 45:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		if (result == write_len) {
			mcardstate = 46;
		} else {
			switch (result) {
			case -2: FINISH(6); break;
			case -3: FINISH(7); break;
			case -10: FINISH(4); break;
			case -7: case -4: case 0: default: FINISH(3); break;
			}
		}
		break;
	case 46:
		SUBMIT(sceMcClose(write_fd), 47);
		break;
	case 47:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0: FINISH(1); break;
		case -1: case -2: FINISH(6); break;
		case -10: case -7: case -4:
		default:
			FINISH(3);
			break;
		}
		break;
	case 48:
		SUBMIT(sceMcDelete(port, slot, delete_filename), 49);
		break;
	case 49:
		if (sceMcSync(1, 0, &result) != 1)
			break;
		switch (result) {
		case 0: FINISH(1); break;
		case -4: FINISH(5); break;
		case -10: case -7: case -2: default: FINISH(3); break;
		}
		break;
	}
}

#undef CARD_INDEX
#undef FINISH
#undef SUBMIT

/**
 * Unformats the selected card and waits for it.
 */
void mcunformat(void) {
	sceMcUnformat(port, slot);
	sceMcSync(0, 0, 0);
}

/**
 * Starts a scan of all cards.
 *
 * @param cards Receives the card types.
 * @param frees Receives the free space of each card.
 * @param states Receives the state of each card.
 */
void mcardCheckCards(void *cards, void *frees, void *states) {
	checkcards_cards_array = cards;
	checkcards_free_array = frees;
	checkcards_state_array = states;
	mcardstate = 1;
	mcardresult = 0;
}

/**
 * Selects the card that later commands use.
 *
 * @param p Port number.
 * @param s Slot number.
 */
void mcardSelectCard(int p, int s) {
	port = p;
	slot = s;
}

/**
 * Starts a format of the selected card.
 */
void mcardFormat(void) {
	mcardresult = 0;
	mcardstate = 6;
}

/**
 * Starts a query of the space an entry needs.
 *
 * @param path Entry path.
 * @param ret Receives the space.
 */
void mcardGetEntSpace(char *path, int *ret) {
	getentspace_path = path;
	getentspace_retval = ret;
	mcardstate = 8;
	mcardresult = 0;
}

/**
 * Starts the creation of a save folder and writes its icon files.
 *
 * @param type Save type.
 * @param overwrite Nonzero to allow replacing an existing folder.
 * @param copyprot Nonzero to mark the save copy protected.
 */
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

/**
 * Starts a check of a save folder.
 *
 * @param type Save type.
 */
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

/**
 * Starts a check that a file exists on the card.
 *
 * @param name File name.
 */
void mcardFileExists(const char *name) {
	strcpy(exists_filename, name);
	mcardresult = 0;
	mcardstate = 10;
}

/**
 * Starts a read of a file on the card.
 *
 * @param name File name.
 * @param buf Destination buffer.
 * @param len Number of bytes.
 * @param seek Offset in the file.
 */
void mcardFileRead(const char *name, void *buf, int len, int seek) {
	strcpy(read_filename, name);
	read_buffer = buf;
	request_read_len = len;
	read_seek = seek;
	mcardstate = 32;
	mcardresult = 0;
}

/**
 * Starts a write of a file on the card.
 *
 * @param name File name.
 * @param buf Data to write.
 * @param len Number of bytes.
 * @param overwrite Nonzero to allow replacing the file.
 * @param seek Offset in the file.
 */
void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek) {
	strcpy(write_filename, name);
	write_buffer = buf;
	write_len = len;
	write_overwriteok = overwrite;
	write_seek = seek;
	mcardstate = 40;
	mcardresult = 0;
}

/**
 * Starts the deletion of a file on the card.
 *
 * @param name File name.
 */
void mcardFileDelete(const char *name) {
	strcpy(delete_filename, name);
	mcardresult = 0;
	mcardstate = 48;
}

/**
 * Gets the result of the last command.
 *
 * @return The result, 0 while it runs.
 */
int mcardGetResult(void) {
	return mcardresult;
}

/**
 * Gets the size of a save file with its version and CRC words.
 *
 * @param size Size of the payload.
 * @return The size plus 8.
 */
int memcardFileSize(int size) {
	return size + 8;
}

/**
 * Allocates a buffer for a save file, rounded to 16 bytes.
 *
 * @param size Size of the payload.
 * @return The buffer.
 */
void *memcardFileAlloc(int size) {
	return memAlloc((int)((unsigned int)(size + 23) & ~15U));
}

/**
 * Stamps a save buffer with its version and the CRC of its payload.
 *
 * @param buf Save buffer.
 * @param version Version word.
 * @param size Size of the payload.
 */
void memcardFileMakeCRC(char *buf, int version, int size) {
	*(int *)buf = version;
	*(unsigned int *)(size + (unsigned int)buf + 4) = crcCalc(buf + 4, size);
}

/**
 * Checks a save buffer for the right version and CRC.
 *
 * @param buf Save buffer.
 * @param version Expected version.
 * @param size Size of the payload.
 * @return Nonzero when the save is valid.
 */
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

#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(
	"\t.pushsection .rodata,\"a\",@progbits\n"
	"\t.align 3\n"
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
	"\t.align 3\n"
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
