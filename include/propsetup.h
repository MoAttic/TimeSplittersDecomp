#ifndef PROPSETUP_H
#define PROPSETUP_H

#include "propsetup_layout.h"

char *propFileInName(void);
int propEditable(void);
void propEditMove(PropsetupProp *prop);
void propEditChange(PropsetupProp *prop, int dir);
void propEditGfx(void);

extern PropsetupPlayer *currentplayer;
extern PropType proptable[];

extern PropsetupProp *propsetupPropNew(int num, float x, float y, float z, float angle) __asm__("propNew");
extern int propsetupPropGetNewExtref(void) __asm__("propGetNewExtref");
extern void propsetupPropDelete(PropsetupProp *prop) __asm__("propDelete");

#endif
