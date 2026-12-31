#ifndef ROOMLIGHT_H
#define ROOMLIGHT_H

#include "roomlight_layout.h"

void roomlightRestart(void);
void roomlightReset(void);
void roomlightEnd(void);
void roomlightTick(void);
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity);

extern RoomProp **roomprops;
#endif
