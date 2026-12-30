#ifndef MM_FILES_H
#define MM_FILES_H

/**
 * One saved map in the memory card map directory: its name, save time and data block.
 * @behavior Entries live in MapDir.entries and are copied into the static entryinfo while a map is loaded or saved. The
 * front end reads them as MapEntry and mmfile.c as FileDirSlot.
 */
typedef struct {
    /** Map name, at most 31 characters and a terminator. */
    char name[32];
    /** Save time from rtcGetTime. */
    int time;
    /**
     * block: Data block index 0 to 99; its file offset is given by mmfileOffset. size: Bytes of the saved map including
     * the trailing checksum word.
     */
    unsigned short block, size;
} MapDirEntry;
/**
 * Directory at the start of the map save file on the memory card.
 * @behavior mapdir1 points to it; mmfileReset allocates it each level and the file pages load it from the card and
 * write it back. mmfile.c sees the same memory as FileDirTable.
 * @invariant numentries does not exceed 100.
 */
typedef struct {
    /** Checksum of the bytes from revision to the end of the directory. */
    int crc;
    /**
     * 0 until a directory has been read; 1 for a new one, -666 when the front end could not use the card; increased on
     * updates.
     */
    unsigned int revision;
    /** Number of used entries. */
    int numentries;
    /** The saved maps, kept without gaps. */
    MapDirEntry entries[100];
} MapDir;
extern MapDir *mapdir1;
extern void *mmtempbuffer;
int mmfileDirSize(void);
int mmSaveMapFile(void *buffer, int flag);

/* The directory page appends file rows directly after its menu header. */
/**
 * One row of the map editor's load and save page, in menu item form.
 * @behavior mapfilePageTick builds the rows directly after the mapfile_menu header by copying static template items
 * (new file, map, back and so on) and editing the copy.
 */
typedef struct {
    /** Label of the row; map rows point into dispfiles. */
    char *text;
    /**
     * Horizontal position; y, id and flags, declared with it, hold the row's vertical position, its number from 1 and
     * item flags (64 disables it).
     */
    unsigned short x, y, id, flags;
    /** Item data pointer, copied from the template. */
    void *data;
    /** Item ids reached with the directions; the first two are set to the rows above and below, 0 for none. */
    unsigned short dir[4];
    /** The extra words of MenusMenuItem, which no code reads or writes. */
    int extra[2];
} FileItem;

extern FileItem mi_dirnew, mi_dirdelback;
extern unsigned char newmap, mapnameedit_page[];
extern int mcseq_flags;
extern FileItem mi_dirtop, mi_dirfile, mi_dirempty, mi_dirback;
extern int entrynum;
extern char titletop[], dispfiles[][34];
extern MapDirEntry entryinfo;

void mmfileDirReset(void);
void mmfileDirBuiltinMaps(void);
int mmfileOffset(int block);
int mmfileLoadBuiltinMap(int n);
int mmfileMaxSize(void);
void mmfileEntryDelete(int index);
int mmfileEntryNew(MapDirEntry *entry);
int mmfileGetFreeBlock(void);
int mmLoadMapFile(void *buffer, int flag);
void mmCenterMap(void);
int crcCheck(void *data, int size, unsigned int crc);
void mcseqPollLoop(void);
char *mcseqSlotGetShortName(void);
char *mcseqSlotGetLongName(void);
void mcseqUnvalidateCards(void);
void mcseqLoad(int user, char *title, char *activeTitle, const char *filename,
               void *buffer, int length, int seek);
void mcseqAddOption(int option);
int mcseqGetState(void);
int mcseqGetResult(void);
void mcseqWindowClose(void);
char *mcseqGetMsg(int);
unsigned int rtcGetTime(void);
unsigned int strlen(const char *);
int strcmp(const char *, const char *);

#ifdef VERSION_US_1_1
extern char loadTitle[];
extern char saveTitle[];
extern char sampleMaps[];
extern char dirError[];
extern char cardError[];
extern char retryFmt[];
extern char slotFmt[];
extern char deleteFmt[];
extern char versionError[];
extern char overwriteFmt[];
extern char savedText[];
extern char crcFmt[];
extern char loadedText[];
extern char outdatedText[];
extern char loadingText[];
extern char emptyName[];
#define FILE_TEXT(index, name) name
#else
#define retryFmt (mmMapsPath + 48)
#define deleteFmt (mmMapsPath + 64)
#define versionError (mmMapsPath + 88)
#define crcFmt (mmMapsPath + 128)
extern char slotFmt[], emptyName[];
#define FILE_TEXT(index, name) languages[cur_language][index]
#endif

#endif
