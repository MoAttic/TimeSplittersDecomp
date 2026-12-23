#ifndef CHEATS_LAYOUT_H
#define CHEATS_LAYOUT_H

typedef struct {
	int pad[18];
	int mode;
	int pad2;
	int flags;
} CheatsGameParms;

typedef struct {
	int cheatId;
	int nameStr;
	int descStr;
	int reserved0c;
	int sortKey;
} cheatsUnlockDef;

#endif
