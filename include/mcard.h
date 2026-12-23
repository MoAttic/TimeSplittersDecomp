#ifndef MCARD_H
#define MCARD_H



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

typedef struct {
	char timestamps[16];
	int size;
	char attributes[12];
	char name[32];
} CardDirEntry;
void makeIconSys(int type);
int mcardIconClusters(int type);
void mcardMake(void);
void mcardReset(void);
void mcardEnd(void);
void mcardTick(void);
void mcunformat(void);
void mcardCheckCards(void *cards, void *frees, void *states);
void mcardSelectCard(int p, int s);
void mcardFormat(void);
void mcardGetEntSpace(char *path, int *ret);
void mcardMkdir(int type, int overwrite, int copyprot);
void mcardCheckDir(int type);
void mcardFileExists(const char *name);
void mcardFileRead(const char *name, void *buf, int len, int seek);
void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek);
void mcardFileDelete(const char *name);
int mcardGetResult(void);
int memcardFileSize(int size);
void *memcardFileAlloc(int size);
void memcardFileMakeCRC(char *buf, int version, int size);
int memcardFileCheck(char *buf, int version, int size);

extern int *checkcards_cards_array;
extern int checkcards_format;
extern int checkcards_free;
extern int *checkcards_free_array;
extern int checkcards_port;
extern int checkcards_slot;
extern int *checkcards_state_array;
extern int checkcards_type;
extern char delete_filename[128];
extern char exists_filename[128];
extern int getdir_flags;
extern char *getentspace_path;
extern int *getentspace_retval;
extern void *iconfiledata[2];
extern char *iconfilename[2];
extern int iconfilesize[2];
extern char mcard_dir_map[];
extern char mcard_dir_opt[];
extern char mcard_host_map_ico[];
extern char mcard_host_save_ico[];
extern char mcard_map_ico[];
extern char mcard_ps2d[] __attribute__((aligned(4)));
extern char mcard_save_ico[];
extern char mcard_title0[];
extern char mcard_title1[];
extern int mcardresult;
extern int mcardstate;
extern int mkdir_copyprotect;
extern char mkdir_dirname[128];
extern int mkdir_fd;
extern char mkdir_fileattr[64];
extern int mkdir_gamedir;
extern int mkdir_overwriteok;
extern void *read_buffer;
extern int read_fd;
extern char read_filename[128];
extern int read_seek;
extern int request_read_len;
extern int result_read_len;
extern void *write_buffer;
extern int write_fd;
extern char write_filename[128];
extern int write_len;
extern int write_overwriteok;
extern int write_seek;

extern int port;
extern int slot;
extern sceMcIconSys mkdir_iconsys;
extern CardDirEntry getdir_table[7];

extern void *mcardMemAlloc(int size) __asm__("memAlloc");
#if (defined(VERSION_US_1_1) || defined(VERSION_EU))
extern char mcard_write_fd_area[] __asm__("write_fd") __attribute__((aligned(4)));
#endif

#endif
