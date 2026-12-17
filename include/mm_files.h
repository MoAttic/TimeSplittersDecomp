#ifndef MM_FILES_H
#define MM_FILES_H

typedef struct {
    char name[32];
    int time;
    unsigned short block, size;
} MapDirEntry;
typedef struct {
    int crc;
    unsigned int revision;
    int numentries;
    MapDirEntry entries[100];
} MapDir;
extern MapDir *mapdir1;
extern void *mmtempbuffer;
int mmfileDirSize(void);
int mmSaveMapFile(void *buffer, int flag);

/* The directory page appends file rows directly after its menu header. */
typedef struct {
    char *text;
    unsigned short x, y, id, flags;
    void *data;
    unsigned short dir[4];
    int pad[2];
} FileItem;

extern FileItem mi_dirnew, mi_dirdelback;
extern unsigned char newmap, mapnameedit_page[];
extern int mcseq_flags;
#ifdef VERSION_EU
#define mi_dirtop mi_dirtop__00356e80
#define mi_dirfile mi_dirfile__00356ea0
#define mi_dirempty mi_dirempty__00356ee0
#define mi_dirback mi_dirback__00356f00
#define entrynum entrynum__003ca250
#define titletop titletop__01fc0900
#define dispfiles dispfiles__01fc0940
#define entryinfo entryinfo__01fc0a98
#elif defined(VERSION_US_1_1)
#define mi_dirtop mi_dirtop__0034b900
#define mi_dirfile mi_dirfile__0034b920
#define mi_dirempty mi_dirempty__0034b960
#define mi_dirback mi_dirback__0034b980
#define entrynum entrynum__003a4740
#define titletop titletop__01fbc4b8
#define dispfiles dispfiles__01fbc4d8
#define entryinfo entryinfo__01fbc630
#else
#define mi_dirtop mi_dirtop__00356ae8
#define mi_dirfile mi_dirfile__00356b08
#define mi_dirempty mi_dirempty__00356b48
#define mi_dirback mi_dirback__00356b68
#define entrynum entrynum__003b0048
#define titletop titletop__01fc3e80
#define dispfiles dispfiles__01fc3ec0
#define entryinfo entryinfo__01fc4018
#endif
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
