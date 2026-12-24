#ifndef PROPSETUP_H
#define PROPSETUP_H

#include "propsetup_layout.h"

char *propFileInName(void);
int propEditable(void);
void propEditMove(PropsetupProp *prop);
void propEditChange(PropsetupProp *prop, int dir);
void propEditGfx(void);

#ifndef CAM_H
/* cam.c sees the player through the CamPlayer declaration of cam.h instead. */
extern PropsetupPlayer *currentplayer;
#endif
extern PropType proptable[];
/** Up vector constants of the editor; us-2.0 also links the camera up vector to them. */
extern const float propeditaxis[4];


#endif
