#ifndef SIFCMD_H
#define SIFCMD_H

struct command;
struct command_data;
struct handler;

void _set_sreg(struct command *packet, struct command_data *data);
void _change_addr(struct command *packet, struct command_data *data);
int sceSifGetSreg(int index);
int sceSifSetSreg(int index, int value);
struct command_data *sceSifGetDataTable(void);
void sceSifInitCmd(void);
void sceSifExitCmd(void);
struct handler *sceSifSetCmdBuffer(struct handler *handlers, int count);
struct handler *sceSifSetSysCmdBuffer(struct handler *handlers, int count);
void sceSifAddCmdHandler(int id, void (*func)(void *, void *), void *arg);
void sceSifRemoveCmdHandler(int id);
int _sceSifSendCmd(int id, int mode, void *packet, int size, void *src, void *dst, int len);
int sceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len);
int isceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len);
int _sceSifCmdIntrHdlr(void);
void sceSifWriteBackDCache(void *address, int size);

extern int RemoveDmacHandler(int channel, int id);
extern void sceSifSetDChain(void);
extern void isceSifSetDChain(void);

struct transfer;
extern int sifcmdSceSifSetReg(int reg, int value) __asm__("sceSifSetReg");
extern int sifcmdSceSifSetDma(struct transfer *list, int count) __asm__("sceSifSetDma");
extern int isceSifSetDma(struct transfer *list, int count);

#endif
