#ifndef PRELOAD_H
#define PRELOAD_H

void preloadReset(void);
void preloadAddFile(void *name, void *arg);
void preloadAddOb(void *name, void *arg);
void preloadAddTexName(void *name, void *arg);
void preloadAddTexNum(int num, void *arg);
void preloadExec(void);
void preloadPass2AddTexNum(int texnum, int param1, int param2);
void preloadPass2Exec(void);

#endif
