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
	int size;
	unsigned short block;
	unsigned short reserved26;
} FileDirSlot;

typedef struct {
	int count;
	int used;
	int numentries;
	FileDirSlot entries[100];
} FileDirTable;

typedef struct {
	int magic;
	int version;
} FileMagicHeader;

typedef struct {
	FileMagicHeader header;
	unsigned char body[8180];
	unsigned char tail[4];
} MapFile;

typedef struct {
	int magic;
	int size;
} FileMagicChunk;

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
} FilePreloadReq;

#endif
