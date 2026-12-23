#ifndef FWALK_H
#define FWALK_H

#include "fwalk_layout.h"

struct FwalkReent;

int _fwalk(struct FwalkReent *ptr, int (*function)(FwalkFILE *));

#endif
