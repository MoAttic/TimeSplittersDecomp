#ifndef FVWRITE_H
#define FVWRITE_H

#include "fvwrite_layout.h"

struct uio;

int __sfvwrite(FvwriteFILE *fp, struct uio *uio);

#endif
