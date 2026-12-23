#ifndef MMFILE_H
#define MMFILE_H

void mmfilePreloadBuiltinMaps(void);
void *mmfileGetInfo(void *buf);
int mmfileGetItemCount(void *buf, int type);
void mmfileReset(void);

extern int **languages[];
extern unsigned char *mmtempbuffer;
#endif
