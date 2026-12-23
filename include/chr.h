#ifndef CHR_H
#define CHR_H

#include "types.h"

#include "chr_layout.h"

typedef struct {
    int team;
    int colour;
} CnTeam;

typedef struct {
    int team;
    unsigned int col;
} ChrTeamCol;

extern float fbbMax[], fbbMin[];
extern float fpcMax[], fpcMin[];
extern float boundsMinT[], boundsMaxT[];

void chrResetAmmo(u8 *chr);
void chrRestart(void);
void chrReset(void);
void chrEnd(void);
void chrConfirmLastHitPart(void);
int chrGetLastHitPart(void);
void chrSetLastHitPart(int part);
void chrAddFloorMoveToPos(int index, float *pos, float *yaw);
void findPartCenterPos(FpOb *ob, int idx, float *out);
void initialiseChrBoundingBoxData(ChrBounds *chr);
int chrLineTestChr(ChrHitProp *prop, float *start, float *direction, float *end, int mode, float *pos, float *normal, int flags);
int chrSwipeTestChr(ChrHitProp *prop, float *start, float *a, float *b, float *pos, float *normal);
CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle);
void chrRespawn(int *c);
int chrGetChrHeadPropUse(int body, int head);
int chrGetChrHeadProp(int body, int head);
void chrSelectTeam(ChrSelect *chr);
void chrPreload(int chr, int head);
void chrClearGuns(ChrGunClear *chr);
void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front);
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
int chrCountKills(ChrLossEntry *c);
int chrCountLosses(int *c);
int teamGetScore(int team);
int chrGetScore(int index);
float chrGetScale(int type);

extern int chrnew_lastchrnum;
extern int flinchsfx[];
extern float lineLimit[];
extern const float respawnMax[];
extern int s_LastHitPart__003a40f8;
extern int s_LastHitPart__003afa2c;
extern int s_LastHitPart__003c9c94;
extern int s_PossibleLastHitPart__003a40fc;
extern int s_PossibleLastHitPart__003afa30;
extern int s_PossibleLastHitPart__003c9c98;
extern float swipeLimit[];

extern int teamflag[5];
extern ChrDef chrs[];
#if !defined(VERSION_US_1_1)
extern char **languages[];
#endif
extern unsigned int charcolours[];
extern unsigned int allowedcheats;
extern unsigned int selectedcheats;
extern unsigned int unlockedcheats;
extern unsigned int charcolours[];

extern void *chrChrinfo __asm__("chrinfo");
extern int chrCurgameparms[] __asm__("curgameparms");
extern CnPad *chrLevelpads __asm__("levelpads");
extern CnTeam teamNames[];
extern ChrTeamCol teamdata[];

#endif
