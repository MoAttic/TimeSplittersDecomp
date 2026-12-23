#ifndef MM_OBJS_H
#define MM_OBJS_H

#include "mm_objs_layout.h"

void mmDebugObjects(void);
void mmClearObjects(void);
MMObj *mmAllocObject(void);
void mmFreeSingleObject(MMObj *obj);
void mmFreeObject(MMObj *obj);
int mmPlaceObject(MMObj *obj);
MMObj *mmNewTile(int type, int x, int y, int z, int rot);
void mmFreeItem(MMObj *obj, MMItem *item);
void mmDuplicateItems(MMObj *src, MMObj *dst);
MMItem *mmNewItem(MMObj *obj, unsigned short a, int b);
MMItem *objFindItem(MMObj *obj, int slot, int type);
int mmObjCount(int type);
int mmMapCost(void);
int mmItemListCount(MMItem *list, int type);
int mmItemCount(int type);
void mmItemGroupCount(MMItem *list, int *counts);
char *mmItemGroupName(int group);

extern char mmItemGroupStrings[];
extern int numfreeobjs;
extern int nummapobjects;

extern TileDef *tiles[];
extern ObjItemRec itemdefs[];
extern MMObj *mapobjects;
extern MMObj *objects;
extern MMItem *itemspool;
extern MMObj *highlightobj;
extern int usedobj;
extern char **languages[];
#endif
