#include "../../include/file.h"
/**
 * One registered pack file.
 * @behavior packfileLoad fills it; packfileSeek searches the directory of each.
 */
typedef struct {
	/** -1 for a pack held in memory; a disc only pack stores an uninitialized value. */
	int handle;
	/** First disc sector of the pack. */
	int sector;
	/** Size of the pack file in bytes. */
	int size;
	/** Number of directory entries. */
	int count;
	/** The whole pack in memory, or null for a disc only pack. */
	unsigned char *mem;
	/** Directory, an array of PackEntry. */
	void *entries;
} PackFile;
#include "../../include/boss.h"
/**
 * One file in a pack directory.
 * @behavior A 60 byte directory record, matched by name.
 */
typedef struct {
	/** File name. */
	char name[48];
	/** Byte offset of the data from the start of the pack. */
	int off;
	/** Size of the file once unpacked. */
	int size;
	/** Stored compressed size, or 0 when the file is stored uncompressed. */
	int inflated;
} PackEntry;
#include "../../include/filestub.h"
#include "../../include/game_libc.h"
#include "../../include/kprintf.h"
#include "../../include/libgcc2.h"
#include "../../include/lv.h"
#include "../../include/mem.h"
#include "../../include/mm_files.h"
#include "../../include/sifcmd.h"
#include "../../include/inflate.h"
#include "../../include/sceecd.h"
void bcopy(const void *src, void *dst, int n);
void *malloc(unsigned int size);





static const char rodata_err[] __attribute__((section(".rodata"))) = "read failed - error=%08x\n";
static const char rodata_r1[] __attribute__((section(".rodata"))) = "Read retry 1\n";
static const char rodata_r2[] __attribute__((section(".rodata"))) = "Read retry 2\n";

void *remember __attribute__((section(".sdata"))) = 0;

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




/**
 * Reads bytes from the disc into memory, starting at a sector and retrying until it succeeds.
 * @behavior Flushes the data cache, reads whole 2048 byte sectors into dst in runs of up to 10240,
 *   then reads the tail through oneblockbuffer, copies it and writes back the data cache for it.
 *   Sets rmode. Blocks until done and prints each error.
 * @param sector First disc sector to read.
 * @param dst Destination buffer of at least size bytes.
 * @param size Number of bytes to read.
 * @note A read that keeps failing retries forever.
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
			while (!sceCdRead(sector, n, dst, (struct read_mode *)rmode)) {
				scePrintf(rodata_err, sceCdGetError());
			}
			do {
				r = sceCdSync(0);
				if (r) {
					i = 0x100000;
					do {
					} while (--i != 0);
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
			while (!sceCdRead(sector, 1, oneblockbuffer, (struct read_mode *)rmode)) {
				scePrintf(rodata_err, sceCdGetError());
			}
			do {
				r = sceCdSync(0);
				if (r) {
					i = 0x100000;
					do {
					} while (--i != 0);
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

/**
 * The first 12 bytes of a pack file.
 * @behavior packfileLoad checks the magic and takes the directory size from it.
 */
typedef struct {
	/** The text P4CK. */
	int magic;
	/** Not used. */
	int unk;
	/** Size of the directory at the end of the pack, in bytes. */
	unsigned int size;
} PackHdr;

/**
 * Opens a pack file on disc and registers its directory for name lookups.
 * @behavior Searches the disc until the file is found and checks the P4CK header. A level pack is
 *   read whole into the pool flags, else only the directory is read into the eternal pool. Appends
 *   to packfiles and counts level pool packs in numlevelpackfiles. Exits when a permanent pack is
 *   loaded after a level pool pack.
 * @param name Disc path such as cdrom0:\PAK\MISC.PAK;1. The first 7 characters are skipped for the
 *   disc search.
 * @param level Nonzero to keep the whole pack in memory.
 * @param flags Memory pool, 1 for level or 2 for eternal.
 * @note Returns silently when 8 packs are registered, the header is bad or the directory exceeds
 *   0x3C000 bytes. A missing file loops forever.
 * @note A disc-only pack stores an uninitialized value in its handle field.
 * @hazard The directory of a disc-only pack is read from the sector holding its start, so it MUST
 *   be sector aligned.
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
		if (sceeCdSearchFile(cdfp, name + 7) == 1) {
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
		pf->handle = -1;
		pf->mem = mem;
	} else {
		pf->entries = memAllocAlign64((hdr.size + 15) & 0xfffffff0, 2);
		fileLoadCD(sector + ((int)(size - hdr.size) >> 11), pf->entries, hdr.size);
		pf->sector = sector;
		pf->size = size;
		pf->handle = unk;
		pf->mem = 0;
	}
	packfiles[numpackfiles++] = pf;
	pf->count = hdr.size / 60;
	if (level && flags == 1) {
		numlevelpackfiles++;
	}
}





/**
 * Looks up a file name in the registered packs.
 * @behavior Checks the last found entry first, then every pack directory in load order. On a match
 *   stores the entry in remember and its pack in pakfilefound.
 * @param name File name. A name that compares at or above "host0:" has its first 6 characters
 *   skipped.
 * @return The pack entry, or null when absent.
 * @bug Names are compared word by word and the compare stops at a zero word of the entry, so an
 *   entry whose name length is a multiple of 4 also matches any longer name that begins with it.
 * @note The 6 character skip is an ordering test, not a prefix test.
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
 * Gets the address of a file that is already resident in a memory pack.
 * @behavior Looks the name up with packfileSeek and returns a pointer into the pack. Loads nothing.
 * @param name File name.
 * @return The address, or null when the file is absent, compressed, not at a 16 byte aligned offset
 *   or in a pack that is not held in memory.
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
 * Marks a point after a file operation when displayallfileops is set.
 * @behavior Does nothing.
 */
void pause(void)
{
}

/**
 * Gets the disc sector where a packed file starts.
 * @behavior Looks the name up with packfileSeek, which updates remember and pakfilefound.
 * @param name File name.
 * @return The disc sector, or 0 when the file is not in a pack.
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
 * Gets the size of a file from the pack directories or else from the host.
 * @behavior Looks up the packs first. Otherwise opens the file read only, seeks to its end and
 *   closes it.
 * @param name File name.
 * @return Size in bytes, or -1 when the file cannot be opened. A compressed pack entry reports its
 *   inflated size plus 256.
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
 * @behavior Sizes the file with fileSize, allocates that rounded up to 16 with memAllocAlign64 and
 *   fills it with fileLoadTo.
 * @param name File name.
 * @param flags Memory pool, 0 local, 1 level or 2 eternal.
 * @param psize Receives the fileSize result when not null.
 * @return The buffer, or null when the size is 0 or negative.
 * @note For a compressed entry *psize includes the 256 bytes of slack.
 * @hazard A file that exists only on the host gets a buffer that fileLoadTo does not fill.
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
 * Loads a packed file into a buffer, inflating it when it is compressed.
 * @behavior Reads the entry from disc with fileLoadCD. A compressed entry is staged at the end of
 *   dst and inflated to its start with fileInflate. Only packs are searched, not the host.
 * @param name File name.
 * @param dst Destination buffer.
 * @param size Capacity of dst in bytes. Used only to place the staging data of a compressed entry.
 * @return Bytes loaded, or 0 when no pack holds the file.
 * @hazard A stored entry is copied at its full size whatever size says. Disc reads drop the low 11
 *   bits of the entry offset.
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
 * Writes a buffer to a host file.
 * @behavior Opens the file for writing with create and truncate, writes and closes it. Calls
 *   exit(0) when the open fails.
 * @param name File name.
 * @param src Data to write.
 * @param size Number of bytes.
 * @note The write result is not checked.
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
 * Copies a file through a shared 4 MiB buffer.
 * @behavior Allocates copybuffer with malloc on first use, loads src with fileLoadTo and writes it
 *   to dst with fileSave. Does nothing more when the size of src is 0 or negative.
 * @param src Source file name.
 * @param dst Destination file name.
 * @bug fileSize finds host files but fileLoadTo reads only packs, so copying a host-only file
 *   writes stale buffer bytes to dst.
 * @hazard Neither the malloc result nor the 4 MiB limit is checked.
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
 * Registers the four always resident packs.
 * @behavior Resets numpackfiles and loads the directories of MISC, BG, OB and SFX into the eternal
 *   pool with packfileLoad.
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
 * Restarts the pack module.
 * @behavior Does nothing.
 */
void packfileRestart(void)
{
}

/**
 * Loads the packs of a new level.
 * @behavior Clears numlevelpackfiles and, on the front end level 102, loads FRONTEND.PAK into the
 *   level pool.
 */
void packfileReset(void)
{
	numlevelpackfiles = 0;
	if (lvlevelnum == 102) {
		packfileLoad("cdrom0:\\PAK\\FRONTEND.PAK;1", 1, 1);
	}
}

/**
 * Drops the level pool packs.
 * @behavior Unless restart is set, clears the remember lookup cache and removes numlevelpackfiles
 *   entries from the end of the pack list.
 */
void packfileEnd(void)
{
	if (!restart) {
		remember = 0;
		numpackfiles -= numlevelpackfiles;
	}
}

/* Defined after its use, so the compiler loads it by absolute address. */
const char packHostPrefix[] __attribute__((section(".sdata"))) = "host0:";
