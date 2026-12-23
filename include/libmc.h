#ifndef LIBMC_H
#define LIBMC_H

struct file_info;

int sceMcInit(void);
void *_lmcGetClientPtr(int **result, int **command);
int sceMcOpen(int port, int slot, const char *path, int flags);
int sceMcMkdir(int port, int slot, const char *path);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int origin);
void mceIntrReadFixAlign(void *arg);
int sceMcRead(int fd, void *buffer, int size);
int sceMcWrite(int fd, const char *buffer, int size);
int sceMcSync(int wait, int *cmd, int *out);
void mceGetInfoApdx(void *arg);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *path, int flags, int count, void *entries);
void mceStorePwd(void *arg);
int sceMcChdir(int port, int slot, const char *path, char *directory);
int sceMcFormat(int port, int slot);
int sceMcDelete(int port, int slot, const char *path);
int sceMcFlush(int fd);
int sceMcSetFileInfo(int port, int slot, const char *path, const struct file_info *input, int mask);
int sceMcRename(int port, int slot, const char *path, const char *name);
int sceMcUnformat(int port, int slot);
int sceMcGetEntSpace(int port, int slot, const char *path);
struct client;
struct file_command;
struct path_command;

extern int retval[];
extern struct file_info buffFileInfo;
extern char currentDir[];
extern struct client mcClientID;
extern struct file_command sifParamOrd;
extern struct path_command sifParamFname;
extern const char mcBindError[], mcVersionError[], mcServerError[];
extern char sifParamNext[192];

extern int mcRunCmdNo __attribute__((section(".data")));
extern int *typeAddr __attribute__((section(".bss")));
extern int *freeAddr __attribute__((section(".bss")));
extern int *formAddr __attribute__((section(".bss")));

#endif
