#ifndef MMFILE_LAYOUT_H
#define MMFILE_LAYOUT_H

/**
 * One sample map shipped with the game: its display name and file.
 * @behavior builtinmaps is a static table of ten (plus an empty last entry on one version). The files are preloaded and
 * copied to the map buffer when chosen.
 */
typedef struct {
#ifdef VERSION_US_1_1
	/** Display name, US 1.1 version only. */
	const char *name;
#else
	/** Language table index of the name on the other versions. */
	short text_id;
#endif
	/** File to preload. */
	const char *filename;
} BuiltinMap;

/**
 * The map directory entry under the field names mmfile.c uses; the record is MapDirEntry.
 * @behavior mmfileEntryNew copies one of these into the directory and mmfileGetFreeBlock reads the block of each.
 * @note The field names do not match MapDirEntry: the word called size holds the save time, and the byte size is in
 * reserved26.
 */
typedef struct {
	/** Map name. */
	char name[32];
	/** Save time word (MapDirEntry.time). */
	int size;
	/** Data block index 0 to 99. */
	unsigned short block;
	/** Saved map size in bytes (MapDirEntry.size). */
	unsigned short reserved26;
} FileDirSlot;

/**
 * The map directory as mmfile.c manipulates it; the same memory as MapDir.
 * @behavior mapdir1 points to one allocated by mmfileReset for the level, with room for 800 KiB of block data after it
 * on level 103.
 * @note mmfileDirSize is 4016, four bytes more than the structure.
 * @hazard mmfileGetFreeBlock uses each entry's block as an index into a 100 byte array without checking it.
 */
typedef struct {
	/** Checksum word of the directory (MapDir.crc). */
	int count;
	/** Revision word (MapDir.revision); cleared by mmfileDirReset. */
	int used;
	/** Number of used entries. */
	int numentries;
	/** The directory entries; deletion shifts later ones down. */
	FileDirSlot entries[100];
} FileDirTable;

/**
 * The eight bytes that open a saved map image.
 * @behavior mmfileLoadBuiltinMap, mmfileGetInfo and mmfileGetItemCount reject an image unless both words match; the
 * built in loader clears magic when they do not.
 */
typedef struct {
	/** 0x1324626. */
	int magic;
	/** 114. */
	int version;
} FileMagicHeader;

/**
 * A whole saved map image of 8192 bytes, used to bound the walk over its chunks.
 * @behavior The chunk readers cast the map buffer to this type and stop when they reach tail. The buffer belongs to the
 * caller.
 */
typedef struct {
	/** Magic and version words. */
	FileMagicHeader header;
	/** Chunk data. */
	unsigned char body[8180];
	/** Chunk walking MUST stop here; offset 8188. */
	unsigned char tail[4];
} MapFile;

/**
 * Header of one tagged chunk in a saved map image.
 * @behavior The readers in mmfile.c step from chunk to chunk by size.
 * @hazard size comes from the file and is added to the read pointer without a range check other than the loop
 * condition.
 */
typedef struct {
	/** 0x1324627 map header, 0x1324628 tiles, 0x1324629 end. */
	int magic;
	/** Payload bytes after the header. */
	int size;
} FileMagicChunk;

/**
 * A 36-byte saved tile record, read only for its item count.
 * @behavior mmfileGetItemCount steps over the tile list with it; numitems item records follow each tile. The full
 * record is MapTile.
 */
typedef struct {
	/** Tile type, packed position and door seal words. */
	unsigned short fields[5];
	/** Number of MapFileItem records that follow. */
	unsigned short numitems;
	/** Light settings and position words. */
	unsigned short data[12];
} MapFileObject;

/**
 * A four-byte saved item record that follows its tile.
 * @behavior mmfileGetItemCount compares type with the wanted item type; the same record is MapItem when a map is saved
 * or loaded.
 */
typedef struct {
	/** Item definition index. */
	short type;
	/** Pad reference within the tile where the item sits. */
	short data;
} MapFileItem;

/**
 * View of a preload entry used to copy a built in map.
 * @behavior mmfileLoadBuiltinMap gets it from preloadGetFile and copies loaded bytes from arg into the map buffer; the
 * entry and data are owned by the preload system.
 * @hazard The copy length is not checked against the 8188 bytes of the map buffer that were cleared for it.
 */
typedef struct {
	/** Entry kind; 0 is a plain file. */
	int type;
	/** Next entry in load order. */
	void *next;
	/** Disc sector sort key. */
	int sector;
	/** File name. */
	void *name;
	/** Buffer holding the loaded file. */
	void *arg;
	/** Number of bytes loaded. */
	int loaded;
} FilePreloadReq;

#endif
