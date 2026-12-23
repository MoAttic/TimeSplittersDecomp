#ifndef MOVE_H
#define MOVE_H

#include "move_layout.h"

float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor);
float calcfloorheight(float *a, float *b, float *c, float x, float z);
float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop);
int moveFindRoom(float *pos, float height, float rad);
float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad);
float distFromWallSq(float *pos, float *wall, float height, float *normal, float limit);
void moveTestWall(float **walls, int mask, float *bounds, float *pos, float radius, float height, float *move, float *fraction, float *normal, float *distance, float *nearest);
int moveTest(int id, float *from, float *to, float height, float radius, float *out, int *room, int update);
int moveTestDoSlide(int id, float *from, float *to, int *room, int mask, float radius, float height);
void moveCylGfx(float x, float y, float z, float height, float radius);

extern float moveFloorConsts[3];
extern float moveFloorMin[];

extern RoomRef **roomprops;
extern float lastfloorheight_s __asm__("lastfloorheight");
extern SlideChr *chrinfo;
extern MoveTag *gfxtag;

extern float moveLastfloorheight[4] __asm__("lastfloorheight");

#endif
