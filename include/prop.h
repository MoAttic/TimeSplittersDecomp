#ifndef PROP_H
#define PROP_H

#include "prop_layout.h"

int propControlPanelActivated(void);
void propRestart(void);
void propReset(void);
void propEnd(void);
void propSetOb(int type, void *ob);
int getPropType(int type);
void propAddPreLoad(int type);
Prop *propNew(int propId, float xArg, float yArg, float zArg, float yaw);
int getPropViewportDrawFlags(void);
int propGetNewExtref(void);
void propDelete(Prop *p);
void remoteGetPivotePos(Prop *p, float *result);
Prop *remotePropNew(int id, float *positionArg, float yaw, float *originArg, int flagsArg, float range, float yawMinArg, float yawMax, float angle, float velocity, int ownerArg, int teamArg);
Prop *doorNewInVolume(int id, int volumeId, int direction);
Prop *gunNew(int id, float x, float y, float z, float yaw);
void propCalcRooms(Prop *p);
void propUpdateRooms(void);
void doorLock(int idx);
void doorUnlock(int idx);
void doorOpen(int idx);
void doorClose(int idx);
void propDrop(Prop *p, PdChr *chrArg, int *thrown);
void propTickBefore(void);
void propTickAfter(void);
void propTickPlayer(void);
void propGfxRoomPreproc(void);
void propGfxRoom(int room, int renderPass);
void propSetAttached(Prop *p, Prop *parent, int param2, int param3);
void propSetMtxRoll(Prop *p, ObInstance *ob, const float pos[3], float roll, float yaw);
Prop *propGetNext(Prop *p, int type);
Prop *propGetNum(int id);
Prop *propLineTestRoom(int room, float *start, float *dir, int mode, float *outPos, float *outNormal, int mask, int flags);
int propMoveTestRoom(int chrnum, int room, float *box, float *pos, float radius, float height, float *dir, float *outFrac, float *outNormal, float *outRadius, float *outRadiusNormal, int canPush);
float propFindFloorHeightRoom(int room, float *position, int *flags, void **floorProp);
int propSwipeTest(Prop *p, float *pos, float *a, float *b, float *hitPos, float *hitNormal);
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int type, int hitType, const float *hitDir, int extra, int flags);

#endif
