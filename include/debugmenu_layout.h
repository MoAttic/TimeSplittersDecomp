#ifndef DEBUGMENU_LAYOUT_H
#define DEBUGMENU_LAYOUT_H

#include "menu_layout.h"

/**
 * Static definition of one debug menu entry, run by the menu code as a MenuMenuItem.
 * @behavior Defined as initialised globals directly after their DebugmenuMenu header, which the menu code indexes as an
 * array. menuStart lays each item out and overwrites its position and alignment in place.
 */
typedef MenuMenuItem DebugmenuMenuItem;

/**
 * Static header of one debug menu, run by the menu code as a Menu.
 * @behavior Defined as an initialised global and passed to menuStart, directly or through an item with flag 0x40. Its
 * items are the DebugmenuMenuItem globals that follow it in memory.
 * @invariant The numitems items MUST be contiguous immediately after the header.
 */
typedef Menu DebugmenuMenu;

#endif
