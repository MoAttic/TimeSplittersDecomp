#ifndef EELOADFILE_H
#define EELOADFILE_H

#include "game_libc.h"

struct exec_data;

int _lf_bind(void);
int sceSifLoadFileReset(void);
int _sceSifLoadModule(const char *path, int arg_len, const char *args, int mode);
int sceSifLoadModule(const char *path, int arg_len, const char *args);
int _sceSifLoadElfPart(const char *path, const char *part, struct exec_data *data, int mode);
int sceSifLoadElfPart(const char *path, const char *part, struct exec_data *data);
int sceSifLoadElf(const char *path, struct exec_data *data);
int sceSifGetIopAddr(unsigned int address, void *data, int size);
int sceSifSetIopAddr(unsigned int address, const void *data, int size);

extern int _bind_check __attribute__((section(".data")));

#endif
