#ifndef ILINK_H
#define ILINK_H

void ilinkMake(void);
void ilinkConnect(void);
void ilinkTick(void);
int ilinkOKToTick(void);
int ilinkGetNumLocalPlayers(void);
void ilinkSetNumLocalPlayers(int n);
int ilinkGetStartLocalPlayerNum(void);
int ilinkIsILinkGame(void);
void ilinkSetFramesi(int n);
void textDataSplit(void);

#endif
