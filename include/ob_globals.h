#ifndef OB_GLOBALS_H
#define OB_GLOBALS_H

#include "roomlight_layout.h"

/* The program globals of the background that ob.c reads, with the types it reads them through. */
extern int bgNumRooms;
extern RoomLightInitial *roomlightinitial;
extern RoomProp **roomprops;
/* The largest float. obinstCalcAmbientLight starts its search for the nearest triangle with it. */
extern const float obMaxDistance[];

#endif

#ifdef OB_NAMES_MAX_DISTANCE
/**
 * Names the scalar storage of ob.c as the array obMaxDistance. Only ob.c asks for this, after its last use, so that every
 * use addresses an array of unknown size.
 */
extern const float obMaxDistance[1] __attribute__((alias("s_maxFloat")));
#endif
