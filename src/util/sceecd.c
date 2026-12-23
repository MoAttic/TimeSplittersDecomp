#include "../../include/sceecd.h" /* TimeSplitters (USA) v2.00, util/sceecd.c. */
typedef struct {
	unsigned char trycount;
	unsigned char spindlctrl;
	unsigned char datapattern;
	unsigned char pad;
} sceCdRMode;

unsigned char loadbuf[0x5800] __attribute__((section(".data"))) = {0};
static int readrootdir __attribute__((section(".sdata"))) = 0;
sceCdRMode CDmode __attribute__((section(".sdata"))) = {0};

int makeInt(int sector, int offset);
void cd_read(long long sectors, long long lsn, void *buf);
extern int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, sceCdRMode *mode);
extern int sceCdSync(int mode);

/**
 * Reads sectors from the disc into a buffer, with 20 retries. Spin control is set to 1.
 *
 * @param sectors Number of sectors.
 * @param lsn First sector.
 * @param buf Destination buffer.
 */
void cd_read(long long sectors, long long lsn, void *buf)
{
	CDmode.trycount = 20;
	CDmode.spindlctrl = 1;
	CDmode.datapattern = 0;
	sceCdRead((int)lsn, (int)sectors, buf, &CDmode);
	sceCdSync(0);
}

/**
 * Gets the location of the disc root directory. Reads it from the volume descriptor on the first
 * call and caches it.
 *
 * @param lba Receives the first sector.
 * @param sectors Receives the length in sectors.
 */
void GetRootDirDetails(int *lba, int *sectors)
{
	if (!readrootdir) {
		cd_read(11, 16, loadbuf);
		readrootdir = 1;
	}
	*lba = makeInt(16, 158);
	*sectors = makeInt(16, 166) / 2048;
}

extern int IsFileInDir(int *lba, int *sectors, const char *name);

/**
 * Looks up a path on the disc one component at a time.
 *
 * @param result Receives the first sector and the size.
 * @param path Path on the disc.
 * @return Nonzero when the file is found.
 */
int SCEECdSearchFile(int result[2], const char *path)
{
	char component[16];
	int lba, sectors;
	int depth;

	if (*path != '\\') {
		return 0;
	}
	GetRootDirDetails(&lba, &sectors);
	for (depth = 0; depth < 8; depth++) {
		char *end;
		int bytes;
		component[0] = 0;
		path++;
		end = component;
		while (*path != '\\' && *path != '\0') {
			*end++ = *path++;
		}
		*end = 0;
		if (*path == '\0') {
			bytes = IsFileInDir(&lba, &sectors, component);
			if (bytes) {
				result[1] = bytes;
				result[0] = lba;
				return 1;
			}
			return -1;
		}
		if (!IsFileInDir(&lba, &sectors, component)) {
			return -2;
		}
	}
	return -3;
}
extern int strcmp(const char *a, const char *b);
/* Directory records use the full EE return register before narrowing. */
extern long long readDirectoryInt(int sector, int offset) __asm__("makeInt");

/**
 * Searches one directory for a file name.
 *
 * @param lba First sector of the directory, updated to the entry found.
 * @param sectors Length in sectors, updated to the entry size.
 * @param name Name to look for.
 * @return Nonzero when found.
 */
int IsFileInDir(int *lba, int *sectors, const char *name)
{
	int offset;
	for (offset = 0; offset < *sectors; offset++) {
		int sector = *lba + offset;
		const unsigned char *data = loadbuf + (sector - 16) * 2048;
		int entry = 0;
		while (data[entry]) {
			char filename[16];
			int end = entry + 32 + data[entry + 32];
			int character = entry + 33;
			int length = 0;
			while (character <= end) {
				filename[length++] = data[character++];
			}
			filename[length] = 0;
			if (strcmp(filename, name) == 0) {
				long long start = readDirectoryInt(sector, entry + 2);
				long long bytes = readDirectoryInt(sector, entry + 10);
				*lba = (int)start;
				*sectors = bytes >> 11;
				return (int)bytes;
			}
			entry += data[entry];
		}
	}
	return 0;
}

/**
 * Reads an integer from a byte offset in the loaded sector buffer. Sectors outside the 12 sector
 * window starting at 16 are read from disc first.
 *
 * @param sector Sector number.
 * @param offset Byte offset in the sector.
 * @return The integer.
 */
int makeInt(int sector, int offset)
{
	sector -= 16;
	if ((unsigned int)sector >= 12) {
		return -1;
	}
	offset += sector << 11;
	return loadbuf[offset] + (loadbuf[offset + 1] << 8) + (loadbuf[offset + 2] << 16) + (loadbuf[offset + 3] << 24);
}
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .sdata,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
