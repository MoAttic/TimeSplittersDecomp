#include "../../include/file.h"
typedef struct {
	int unk00;
	int sector;
	int size;
	int count;
	unsigned char *mem;
	void *entries;
} PackFile;

typedef struct {
	char name[48];
	int off;
	int size;
	int inflated;
} PackEntry;

extern void *malloc(unsigned int size);
extern void *memAllocAlign64(int size, int flags);
extern void exit(int code);
extern int sceOpen(const char *name, int flags);
extern int sceLseek(int fd, int off, int whence);
extern int sceClose(int fd);
extern int sceWrite(int fd, void *buf, int size);
extern int fileInflate(void *src, int dst_off, void *dst);
extern void *memcpy(void *dst, const void *src, unsigned int n);

extern int displayallfileops;
extern int lvlevelnum;
extern int restart;

static const char rodata_err[] __attribute__((section(".rodata"))) = "read failed - error=%08x\n";
static const char rodata_r1[] __attribute__((section(".rodata"))) = "Read retry 1\n";
static const char rodata_r2[] __attribute__((section(".rodata"))) = "Read retry 2\n";

void *remember __attribute__((section(".sdata"))) = 0;
static const char sdata_host0[] __attribute__((section(".sdata"))) = "host0:";

static void *copybuffer __attribute__((section(".sbss")));
unsigned char rmode[4] __attribute__((section(".sbss"), aligned(16)));
int cdfp[2] __attribute__((section(".sbss"), aligned(16)));
int numpackfiles __attribute__((section(".sbss")));
int numlevelpackfiles __attribute__((section(".sbss")));
PackFile *pakfilefound __attribute__((section(".sbss")));

unsigned char oneblockbuffer[2048] __attribute__((section(".bss")));
PackFile *packfiles[8] __attribute__((section(".bss")));

void fileLoadCD(int sector, void *dst, int size);
void packfileLoad(const char *name, int level, int flags);
PackEntry *packfileSeek(const char *name);
int fileLoadTo(const char *name, void *dst, int size);
void pause(void);

extern void FlushCache(int mode);
extern int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, void *mode);
extern int sceCdSync(int mode);
extern int sceCdGetError(void);
extern int scePrintf(const char *fmt, ...);
extern void bcopy(const void *src, void *dst, int n);
extern void sceSifWriteBackDCache(void *addr, int size);
/**
 * Reads bytes from the disc by sector into memory, retrying on errors. Reads whole 2048 byte
 * sectors first, then the remainder.
 *
 * @param sector First sector to read.
 * @param dst Destination buffer.
 * @param size Number of bytes to read.
 */
void fileLoadCD(int sector, void *dst, int size)
{
	int nsect = size >> 11;
	int rem = size & 0x7ff;
	int n, retry, retry2, r, i;
	rmode[1] = 1;
	rmode[0] = 0;
	rmode[2] = 0;
	FlushCache(0);
	while (nsect) {
		n = nsect;
		if (n > 10240) {
			n = 10240;
		}
		retry = 1;
		do {
			while (!sceCdRead(sector, n, dst, rmode)) {
				scePrintf(rodata_err, sceCdGetError());
			}
			do {
				r = sceCdSync(0);
				if (r) {
					i = 0x100000;
					do {
						i--;
						__asm__ __volatile__("nop");
						__asm__ __volatile__("nop");
						__asm__ __volatile__("nop");
						__asm__ __volatile__("nop");
					} while (i != 0);
				}
			} while (r);
			if (sceCdGetError() == 0) {
				retry = 0;
			} else {
				scePrintf(rodata_r1);
			}
		} while (retry);
		dst = (unsigned char *)dst + (n << 11);
		nsect -= n;
		sector += n;
	}
	if (rem) {
		retry2 = 1;
		do {
			while (!sceCdRead(sector, 1, oneblockbuffer, rmode)) {
				scePrintf(rodata_err, sceCdGetError());
			}
			do {
				r = sceCdSync(0);
				if (r) {
					i = 0x100000;
					do {
						i--;
						__asm__ __volatile__("nop");
						__asm__ __volatile__("nop");
						__asm__ __volatile__("nop");
						__asm__ __volatile__("nop");
					} while (i != 0);
				}
			} while (r);
			if (sceCdGetError() == 0) {
				retry2 = 0;
			} else {
				scePrintf(rodata_r2);
			}
		} while (retry2);
		bcopy(oneblockbuffer, dst, rem);
		sceSifWriteBackDCache(dst, rem);
	}
}

typedef struct {
	int magic;
	int unk;
	unsigned int size;
} PackHdr;
extern int SCEECdSearchFile(void *fp, const char *name);
extern void *memAlloc(int size, int flags);
/**
 * Opens a pack file from disc, reads its table and registers it for lookups.
 *
 * @param name Disc path of the pack file.
 * @param level Nonzero when the pack belongs to the level and is dropped at level end.
 * @param flags Memory allocation flags for the table.
 */
void packfileLoad(const char *name, int level, int flags)
{
	PackHdr hdr;
	int found = 0;
	int sector = -1;
	int size = -1;
	unsigned char *mem;
	int memsize;
	int unk;
	PackFile *pf;

	if ((!level || flags == 2) && numlevelpackfiles) {
		exit(-1);
	}
	while (!found) {
		if (SCEECdSearchFile(cdfp, name + 7) == 1) {
			sector = cdfp[0];
			found = 1;
			size = cdfp[1];
		}
	}
	if (numpackfiles >= 8) {
		return;
	}
	mem = 0;
	memsize = 0;
	if (level) {
		memsize = cdfp[1];
		if (memsize <= 0) {
			return;
		}
		mem = memAllocAlign64((memsize + 15) & 0xfffffff0, flags);
		fileLoadCD(sector, mem, memsize);
		memcpy(&hdr, mem, 12);
	} else {
		fileLoadCD(sector, &hdr, 12);
	}
	if (hdr.magic != 0x4b433450) {
		return;
	}
	if (hdr.size > 0x3c000) {
		return;
	}
	pf = memAlloc(32, flags);
	if (mem) {
		pf->entries = mem + memsize - hdr.size;
		pf->sector = sector;
		pf->size = size;
		pf->unk00 = -1;
		pf->mem = mem;
	} else {
		pf->entries = memAllocAlign64((hdr.size + 15) & 0xfffffff0, 2);
		fileLoadCD(sector + ((int)(size - hdr.size) >> 11), pf->entries, hdr.size);
		pf->sector = sector;
		pf->size = size;
		pf->unk00 = unk;
		pf->mem = 0;
	}
	packfiles[numpackfiles++] = pf;
	pf->count = hdr.size / 60;
	if (level && flags == 1) {
		numlevelpackfiles++;
	}
}

extern int strcmp(const char *left, const char *right);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern const char packHostPrefix[];

/**
 * Looks up a file name in the loaded packs. Names that start with the host prefix are not searched
 * in the packs.
 *
 * @param name File name.
 * @return The pack entry, or null when absent.
 */
PackEntry *packfileSeek(const char *name)
{
	union {
		char text[48];
		unsigned int words[12];
	} key;
	int i;

	if (strcmp(name, packHostPrefix) >= 0) {
		name += 6;
	}
	if (remember && strcmp(name, remember) == 0) {
		return remember;
	}
	strncpy(key.text, name, sizeof(key.text));

	for (i = 0; i < numpackfiles; i++) {
		PackFile *file = packfiles[i];
		PackEntry *entry = file->entries;
		int j;
		for (j = 0; j < file->count; j++, entry++) {
			const unsigned int *words = (const unsigned int *)entry;
			int matches = 1;
			int word = 0;
			while (word < 12 && *(const unsigned int *)((unsigned int)words + (word << 2))) {
				if (*(const unsigned int *)((unsigned int)words + (word << 2)) != key.words[word]) {
					matches = 0;
					break;
				}
				word++;
			}
			if (matches) {
				remember = entry;
				pakfilefound = packfiles[i];
				return entry;
			}
		}
	}
	return 0;
}

/**
 * Gets the address of a file that is already resident in a pack. Null for a file that is
 * compressed or not aligned to 16.
 *
 * @param name File name.
 * @return The address, or null.
 */
void *fileGetMem(const char *name)
{
	if (numpackfiles) {
		PackEntry *e = packfileSeek(name);
		if (e && pakfilefound->mem && !e->inflated && !(e->off & 0xf)) {
			return pakfilefound->mem + e->off;
		}
	}
	return 0;
}

/**
 * Pauses. Does nothing.
 */
void pause(void)
{
}

/**
 * Gets the disc sector where a pack file starts.
 *
 * @param name File name.
 * @return The sector, or 0 when the file is not in a pack.
 */
int fileGetSector(const char *name)
{
	PackEntry *e = packfileSeek(name);
	if (e) {
		return pakfilefound->sector + (e->off >> 11);
	}
	return 0;
}

/**
 * Gets the size of a file, from the pack table or from the host. A compressed pack entry reports
 * its inflated size plus 256.
 *
 * @param name File name.
 * @return The size in bytes, or a negative value when absent.
 */
int fileSize(const char *name)
{
	int fd;
	int size;

	if (numpackfiles) {
		PackEntry *entry = packfileSeek(name);
		if (entry) {
			return entry->inflated ? entry->size + 256 : entry->size;
		}
	}
	if (displayallfileops) {
		pause();
	}
	fd = sceOpen(name, 1);
	if (fd >= 0) {
		size = sceLseek(fd, 0, 2);
		if (displayallfileops) {
			pause();
		}
		sceClose(fd);
		return size;
	}
	return -1;
}

/**
 * Allocates a buffer for a file and loads it.
 *
 * @param name File name.
 * @param flags Memory allocation flags.
 * @param psize Receives the size when not null.
 * @return The buffer, or null when the file is empty or absent.
 */
void *fileLoad(const char *name, int flags, int *psize)
{
	void *buf = 0;
	int size = fileSize(name);
	if (size > 0) {
		buf = memAllocAlign64((size + 15) & 0xfffffff0U, flags);
		fileLoadTo(name, buf, size);
	}
	if (psize) {
		*psize = size;
	}
	return buf;
}

/**
 * Loads a file into a buffer, inflating it when the pack entry is compressed.
 *
 * @param name File name.
 * @param dst Destination buffer.
 * @param size Size of the destination buffer.
 * @return The number of bytes loaded, or 0 when the file is absent.
 */
int fileLoadTo(const char *name, void *dst, int size)
{
	if (numpackfiles != 0) {
		PackEntry *e = packfileSeek(name);
		int ret;
		if (e == 0) {
			return 0;
		}
		ret = e->size;
		if (e->inflated == 0) {
			fileLoadCD(pakfilefound->sector + (e->off >> 11), dst, ret);
			if (displayallfileops != 0) {
				pause();
			}
		} else {
			int sec = pakfilefound->sector + (e->off >> 11);
			void *tmp = (unsigned char *)dst + (size & 0xfffffff0U) - ((e->inflated + 15) & 0xfffffff0U);
			fileLoadCD(sec, tmp, e->inflated);
			if (displayallfileops != 0) {
				pause();
			}
			ret = fileInflate(tmp, e->inflated, dst);
		}
		return ret;
	}
	return 0;
}

/**
 * Writes a buffer to a host file. Quirk: exits the program when the file cannot be opened.
 *
 * @param name File name.
 * @param src Data to write.
 * @param size Number of bytes.
 */
void fileSave(const char *name, void *src, int size)
{
	int fd = sceOpen(name, 1538);
	if (fd < 0) {
		exit(0);
	}
	sceWrite(fd, src, size);
	sceClose(fd);
}

/**
 * Copies a file through a 4 MiB buffer allocated on first use.
 *
 * @param src Source file name.
 * @param dst Destination file name.
 */
void fileCopy(const char *src, const char *dst)
{
	int size = fileSize(src);
	if (!copybuffer) {
		copybuffer = malloc(0x400000);
	}
	if (size > 0) {
		fileLoadTo(src, copybuffer, size);
		fileSave(dst, copybuffer, size);
	}
}

/**
 * Loads the four always resident packs, MISC, BG, OB and SFX.
 */
void packfileMake(void)
{
	numpackfiles = 0;
	packfileLoad("cdrom0:\\PAK\\MISC.PAK;1", 0, 2);
	packfileLoad("cdrom0:\\PAK\\BG.PAK;1", 0, 2);
	packfileLoad("cdrom0:\\PAK\\OB.PAK;1", 0, 2);
	packfileLoad("cdrom0:\\PAK\\SFX.PAK;1", 0, 2);
}

/**
 * Restarts the pack module. Does nothing.
 */
void packfileRestart(void)
{
}

/**
 * Loads the front end pack when the level is the front end level 102.
 */
void packfileReset(void)
{
	numlevelpackfiles = 0;
	if (lvlevelnum == 102) {
		packfileLoad("cdrom0:\\PAK\\FRONTEND.PAK;1", 1, 1);
	}
}

/**
 * Drops the packs of the level unless the level is only restarting.
 */
void packfileEnd(void)
{
	if (!restart) {
		remember = 0;
		numpackfiles -= numlevelpackfiles;
	}
}

__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .rodata,\"a\",@progbits\n\t.p2align 3\n\t.quad 0\n\t.popsection");
__asm__(".pushsection .sdata,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
/* Preserve the absolute address load for the packfile prefix. */
__asm__(".set packHostPrefix,sdata_host0");
