#ifndef PAD_H
#define PAD_H

#include "pad_layout.h"
#include "types.h"

/**
 * Connection point of a map tile: which tile pad it is and which doors it belongs to.
 * @behavior Static lists reached through tileplugpads by tile number; read by padAddTilePads. A list ends with an
 * extref of 0 or less.
 */
typedef struct {
    /** External pad number inside the tile. */
    short extref;
    /** Tile door bits; if none of them is sealed the pad gets a twin link direction flag. */
    u16 mask;
} Plug;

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
void hrInitroutes(void);
void hrAddroute(int parent, int pad, int dest, float g, float f);
int hrFindroute(int *head, int dest);
int hrFindroutetohall(int *head, int hall);
void hrDeleteroute(int *head, int r);
float hrCalcestcost(int from, int to);
float hrCalclinkcost(int *link);
int hrAddnewroutes(int parent, int pad, float cost);
int hallrouteCalc(int from, int to, int *out, int max);
void rInitroutes(void);
void rAddroute(int parent, int pad, int dest, float g, float f);
int rFindroute(int *head, int dest);
void rDeleteroute(int *head, int r);
float rCalcestcost(int from, int to);
float rCalclinkcost(int *link);
int rAddnewroutes(int parent, int pad, float cost);
int routeCalc(int from, int to, int *out, int max);
int closestpad(float *pos, float mindist);
int closestpadinlist(float *pos, int n, int *list);

/*
 * The three pad...MaxDist values are single floats. Retail reads each by its full address, which the compiler
 * emits only for an array of unknown size, so the reads go through the pad...MaxDistLoad names of the same symbols.
 */
extern float lastroutecost;
extern char linkList[];
extern char linkRecord[];
extern int numpads;
extern char padBackupFmt[];
extern float padClosestMaxDist;
extern float padClosestMaxDistLoad[] __asm__("padClosestMaxDist");
extern char padCounts[];
extern char padFlagOneFmt[];
extern char padFlagZeroFmt[];
extern char padHeader[];
extern char padInfoFmt[];
extern char padList[];
extern float padListMaxDist;
extern float padListMaxDistLoad[] __asm__("padListMaxDist");
extern char padRecord[];
extern float padTwinMaxDist;
extern float padTwinMaxDistLoad[] __asm__("padTwinMaxDist");

extern float lastfloorheight;

extern Plug *tileplugpads[];


#endif
