#ifndef SPECIAL_H
#define SPECIAL_H

#include "special_layout.h"

void specialPreload(void);
void specialRestart(void);
void specialReset(void);
void specialEnd(void);
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle);
void specialPropDelete(SpecialProp *p);
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle);
void waterPropTick(SpecialProp *p);
void specialPropTick(SpecialProp *p);

#endif
