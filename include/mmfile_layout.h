#ifndef MMFILE_LAYOUT_H
#define MMFILE_LAYOUT_H

typedef struct {
#ifdef VERSION_US_1_1
	const char *name;
#else
	short text_id;
#endif
	const char *filename;
} BuiltinMap;

typedef struct {
	char name[32];
	int unk20;
	unsigned short block;
	unsigned short unk26;
} MapDirEntry;

typedef struct {
	int unk0;
	int unk4;
	int numentries;
	MapDirEntry entries[100];
} MapDir;

typedef struct {
	int magic;
	int version;
} MapHeader;

typedef struct {
	MapHeader header;
	unsigned char body[8180];
	unsigned char tail[4];
} MapFile;

typedef struct {
	int magic;
	int size;
} MapChunk;

typedef struct {
	unsigned short fields[5];
	unsigned short numitems;
	unsigned short data[12];
} MapFileObject;

typedef struct {
	short type;
	short data;
} MapFileItem;

typedef struct {
	int type;
	void *next;
	int sector;
	void *name;
	void *arg;
	int loaded;
} Preload;

#endif
