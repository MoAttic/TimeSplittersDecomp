#ifndef DEBUGMENU_GLOBALS_H
#define DEBUGMENU_GLOBALS_H

#include "debugmenu.h"

/* The program globals debugmenu.c reads, with the types it reads them through. */
extern int in_message;
extern int debugmode;
extern void (*in_message_ticker)(void);

#endif
