#ifndef MM_OBJS_LAYOUT_H
#define MM_OBJS_LAYOUT_H

typedef struct TileDef {
	int pad[6];
	int cost;
	int pad2[21];
	struct TileDef *unk70;
} TileDef;

typedef struct {
#ifdef VERSION_US_1_1
	char *name;
#else
	short name_id;
	short pad;
#endif
	int group;
	int pad2[2];
} ItemDef;

#endif
