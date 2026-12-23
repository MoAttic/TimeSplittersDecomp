#ifndef PAD_H
#define PAD_H

#include "pad_layout.h"

void padAddTilePads(int *data, float *matrix, PadTile *tile);
char *padFileInName(void);
char *padFileOutName(void);
void padMake(void);
void padPreload(void);
void padRestart(void);
void padReset(void);
void padEnd(void);
void padOnePadLabelGfx(void);
void padOnePadLabelExtrefGfx(void);
void padPadExtrefGfx(void);
void padOnePadGfx(void);
void padDrawLineGfx(void);
void padOneLinkGfx(void);
void createpad(void);
int padGetLinkNum(int extref1, int extref2);
int findpadslinked2pad(int pad, int *out, int max);
int counthallpads(int hall);
char *padFlagsToString(int flags, int n, char *buf);
void padDisplayPads(void);
void padGfx(void);
int padNumFromExtref(int extref);
void linkEnable(int idx);
void linkDisable(int idx);
int findTwinPlugPad(float *pos, int flags, int hall);
void padLinkTileSetPads(void);
void padLoad(char *name);
void padSetRoomNums(void);
void padCheckLinks(void);
void padSave(void);
void editTranslate(float *v);
void editRotate(float *rot);
void hr_initroutes(void);
void hr_addroute(int parent, int pad, int dest, float g, float f);
int hr_findroute(int *head, int dest);
int hr_findroutetohall(int *head, int hall);
void hr_deleteroute(int *head, int r);
float hr_calcestcost(int from, int to);
float hr_calclinkcost(int *link);
int hr_addnewroutes(int parent, int pad, float cost);
int hallrouteCalc(int from, int to, int *out, int max);
void r_initroutes(void);
void r_addroute(int parent, int pad, int dest, float g, float f);
int r_findroute(int *head, int dest);
void r_deleteroute(int *head, int r);
float r_calcestcost(int from, int to);
float r_calclinkcost(int *link);
int r_addnewroutes(int parent, int pad, float cost);
int routeCalc(int from, int to, int *out, int max);
int closestpad(float *pos, float mindist);
int closestpadinlist(float *pos, int n, int *list);

extern float lastroutecost;
extern char linkList[];
extern char linkRecord[];
extern int numpads;
extern char padBackupFmt[];
extern float padClosestMaxDist[];
extern char padCounts[];
extern char padFlagOneFmt[];
extern char padFlagZeroFmt[];
extern char padHeader[];
extern char padInfoFmt[];
extern char padList[];
extern float padListMaxDist[];
extern char padRecord[];
extern float padTwinMaxDist[];

#endif
