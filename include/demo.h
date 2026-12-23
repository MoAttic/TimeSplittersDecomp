#ifndef DEMO_H
#define DEMO_H

void demoMakeHeader(void);
char *demoFileName(int n);
void demoLoad(int n);
int *demoGetHeader(void);
void demoStart(int n);
void demoEnd(void);

extern int gamestate;
#endif
