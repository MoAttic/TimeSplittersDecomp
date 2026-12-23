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
} ObjItemRec;

typedef struct MMItem {
	unsigned short unk00;
	unsigned short type;
	struct MMItem *next;
} MMItem;

typedef struct MMObj {
	enum { TileType = 1 } type;
	int unk04;
	int cost;
	int x;
	int y;
	int z;
	int rot;
	int unk1c;
	int unk20;
	void *tile;
	void *unk28;
	void *unk2c;
	void *unk30;
	MMItem *items;
	struct MMObj *next;
} MMObj;

#endif
