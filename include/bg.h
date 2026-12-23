#ifndef BG_H
#define BG_H


#include "bg_layout.h"
/* The background collision tests of bg.c. */

int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit,
               float *normal, int *last, int mask, void *ignore, int *panes);
int isroomvisible(int room);
int isRoomVisibleByAnyPlayer(int room);
int bgRoomBBIntersectionNumRooms(float *bb);
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz);
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player);
void bgPreload(void);
void bgPreloadTextures(void);
void bgRestart(void);
void bgReset(void);
void bgEnd(void);
void bgGfx(void);
void bgGetRoomsTick(void);
int bgRoomGetLevel(int room);
int bgRoomBBIntersection(float *bb, int *rooms, int max);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
int bgWallBBIntersection(float *bb, int *rooms, int max);
void *bgGetFloors(int room);
void *bgGetWalls(int room);
BgVolume *bgGetVolume(int id);
void bgPortalDisable(int portal);
void bgPortalDisableFromRooms(int r1, int r2);
void bgPortalEnableFromRooms(int r1, int r2);
void bgPortalTick(void);
void bgPortalGfx(void);
void bgPortalRectGfx(void);
void bgVolumeGfx(void);
void bgFloorGfx(void);
void bgWallGfx(void);
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar);
void bgGlassSwipeTestRoom(int room, BgSwipeProp *prop, const float origin[3], const float middle[3], const float end[3]);
void bgGlassMoveTestRoom(int chrnum, int room, const float pos[3], const float dest[3], float height, float radius);
void bgProcessGlasshits(void *prop, int numhits, float *tint, float damage);
int bgAmountGlassLeft(void);
void bgTick(void);

#endif
