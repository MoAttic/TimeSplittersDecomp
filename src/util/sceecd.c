#include "../../include/sceecd.h" /* TimeSplitters (USA) v2.00, util/sceecd.c. */
/**
 * The read mode handed to the CD drive for a sector read.
 *
 * @behavior cdRead fills CDmode, the one instance, before each sceCdRead call.
 * @invariant `trycount` is the number of attempts allowed for the read. cdRead sets 20.
 * @invariant `spindlctrl` is the spindle speed control. cdRead sets 1.
 * @invariant `datapattern` selects the sector data layout. cdRead sets 0.
 * @invariant `pad` fills the fourth byte. It is never set after the initial 0.
 */
typedef struct {
	/** Read attempts allowed. */
	unsigned char trycount;
	/** Spindle speed control. */
	unsigned char spindlctrl;
	/** Sector data layout. */
	unsigned char datapattern;
	/** Fills the fourth byte. */
	unsigned char pad;
} sceCdRMode;
#include "../../include/mm_files.h"
unsigned char loadbuf[0x5800] __attribute__((section(".data"))) = {0};
static int readrootdir __attribute__((section(".sdata"))) = 0;
sceCdRMode CDmode __attribute__((section(".sdata"))) = {0};

int makeInt(int sector, int offset);
void cdRead(long long sectors, long long lsn, void *buf);
#include "../../include/eecdvd.h"

/**
 * Reads disc sectors into memory and waits for the transfer to finish.
 *
 * @behavior Sets CDmode to 20 retries, spindle control 1 and data pattern 0, calls sceCdRead,
 *   then blocks in sceCdSync.
 * @param sectors Number of sectors to read.
 * @param lsn First logical sector.
 * @param buf Destination. It MUST hold all the sectors.
 * @note The result of sceCdRead is not checked.
 */
void cdRead(long long sectors, long long lsn, void *buf)
{
	CDmode.trycount = 20;
	CDmode.spindlctrl = 1;
	CDmode.datapattern = 0;
	sceCdRead((int)lsn, (int)sectors, buf, &CDmode);
	sceCdSync(0);
}

/**
 * Gets where the root directory of the disc is and how long it is.
 *
 * @behavior On the first call reads 11 sectors from sector 16 into loadbuf. Each call takes both
 *   values from the root record of the volume descriptor there.
 * @param lba Receives the first sector of the root directory.
 * @param sectors Receives its length in sectors.
 */
void getRootDirDetails(int *lba, int *sectors)
{
	if (!readrootdir) {
		cdRead(11, 16, loadbuf);
		readrootdir = 1;
	}
	*lba = makeInt(16, 158);
	*sectors = makeInt(16, 166) / 2048;
}



/**
 * Looks up an absolute disc path one component at a time.
 *
 * @behavior Walks from the root directory through at most 8 backslash separated components, using
 *   the sectors held in loadbuf.
 * @param result Receives the first sector in result[0] and the byte size in result[1]. It is
 *   written only on success.
 * @param path Path that starts with a backslash. Each component MUST be shorter than 16
 *   characters and match the disc record name exactly.
 * @return 1 when found, 0 when path does not start with a backslash, -1 when the last component
 *   is missing or empty sized, -2 when an earlier one is missing, -3 when there are more than 8
 *   components.
 * @hazard Component length is not checked, so a longer name overruns a 16 byte stack buffer.
 */
int sceeCdSearchFile(int result[2], const char *path)
{
	char component[16];
	int lba, sectors;
	int depth;

	if (*path != '\\') {
		return 0;
	}
	getRootDirDetails(&lba, &sectors);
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
			bytes = isFileInDir(&lba, &sectors, component);
			if (bytes) {
				result[1] = bytes;
				result[0] = lba;
				return 1;
			}
			return -1;
		}
		if (!isFileInDir(&lba, &sectors, component)) {
			return -2;
		}
	}
	return -3;
}

/* Directory records use the full EE return register before narrowing. */

/**
 * Searches one directory held in loadbuf for a name.
 *
 * @behavior Walks the records of each sector of the directory and, on a match, replaces the
 *   directory location with the location of the entry. No disc access of its own.
 * @param lba First sector of the directory. Receives the first sector of the entry found.
 * @param sectors Directory length in sectors. Receives the entry size in bytes divided by 2048.
 * @param name Record name to match exactly.
 * @return The entry size in bytes, or 0 when not found.
 * @hazard The directory MUST lie in the sectors loaded from 16 on, or the walk reads outside
 *   loadbuf. Record names are copied into a 16 byte buffer without a length check.
 */
int isFileInDir(int *lba, int *sectors, const char *name)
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
 * Reads a little endian 32 bit integer from the volume sectors held in loadbuf.
 *
 * @behavior Indexes loadbuf, which starts at disc sector 16. No disc access.
 * @param sector Disc sector, 16 through 27.
 * @param offset Byte offset from the start of that sector.
 * @return The integer, or -1 when the sector is below 16 or above 27.
 * @bug loadbuf holds 11 sectors but sector 27, the twelfth, passes the check and reads past its
 *   end.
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
