#ifndef CHR_H
#define CHR_H

#include "chr_layout.h"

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
void FindPartCenterPos(FpOb *ob, int idx, float *out);
void InitialiseChrBoundingBoxData(ChrBounds *chr);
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

#endif
