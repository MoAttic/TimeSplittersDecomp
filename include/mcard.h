#ifndef MCARD_H
#define MCARD_H



/**
 * Contents of the icon.sys file that tells the PS2 browser how to title, light and animate a memory card save.
 * @behavior The single instance mkdir_iconsys is rebuilt by makeIconSys and written to the save directory by the card
 * state machine, which also compares an existing file's size against this structure.
 * @note makeIconSys copies 5 bytes into Head, so the string terminator lands in Reserv1, which is already 0.
 */
typedef struct {
	/** File magic, PS2D without terminator. */
	char Head[4];
	/** Reserved; left 0. */
	unsigned short Reserv1;
	/** Byte offset in TitleName where the browser breaks the title into a second line; set to 26. */
	unsigned short OffsLF;
	/** Reserved; left 0. */
	unsigned int Reserv2;
	/** Background transparency; set to 48. */
	unsigned int TransRate;
	/** Background colour of the four screen corners, one RGBA word quadruple each. */
	int BgColor[4][4];
	/** Direction vectors of the three icon lights. */
	float LightDir[3][4];
	/** Colour of each of the three lights. */
	float LightColor[3][4];
	/** Ambient light colour. */
	float Ambient[4];
	/** Save title as a Shift JIS string. */
	unsigned char TitleName[68];
	/** File name of the icon shown for the save; also used to name the icon file written beside it. */
	unsigned char FNameNormal[64];
	/** Icon file name shown while copying; same as FNameNormal here. */
	unsigned char FNameCopy[64];
	/** Icon file name shown while deleting; same as FNameNormal here. */
	unsigned char FNameDel[64];
	/**
	 * Reserved; left 0.
	 * @readers makeIconSys
	 */
	unsigned char Reserve3[512];
} sceMcIconSys;

/**
 * Time of a memory card directory entry, as sceMcGetDir returns it.
 * @behavior Member type of CardDirEntry.
 */
typedef struct {
	/** Reserved byte of the SDK layout. */
	unsigned char reserve;
	/** Seconds. */
	unsigned char sec;
	/** Minutes. */
	unsigned char min;
	/** Hours. */
	unsigned char hour;
	/** Day of month. */
	unsigned char day;
	/** Month. */
	unsigned char month;
	/** Year. */
	unsigned short year;
} CardDateTime;

/**
 * One memory card directory entry as returned by sceMcGetDir.
 * @behavior The static getdir_table of seven entries is filled when a save directory already exists; the state machine
 * then checks which icon files are present with the right size. Only the first result count entries are valid.
 */
typedef struct {
	/** Creation time. */
	CardDateTime create;
	/** Last modification time. */
	CardDateTime modify;
	/** File size in bytes. */
	int size;
	/** Attribute bits. */
	unsigned short attribute;
	/** First reserved word of the SDK layout. */
	unsigned short reserve1;
	/** Second reserved word. */
	unsigned int reserve2;
	/** PDA application number. */
	unsigned int pdaAplNo;
	/** File name as a terminated string. */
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

#endif
