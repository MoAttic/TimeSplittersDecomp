#ifndef ROOMLIGHT_LAYOUT_H
#define ROOMLIGHT_LAYOUT_H

typedef struct {
	int pad[8];
	int *unk20;
} RoomProp;

typedef struct { int word[12]; } LightBuffer;

typedef struct {
    int *model;
    int pad04[61];
    LightBuffer *buffers;
    void *data;
    int pad100[3];
    unsigned **colours[2][2];
    int pad11c;
    int index;
} LightInstance;

typedef struct {
	int mode;
	float speed;
	float phase;
	unsigned int mask;
	unsigned int col1;
	unsigned int col2;
	unsigned int cur;
} RoomLight;

typedef struct {
	int unk00;
	float unk04;
	float unk08;
	int unk0c;
	int unk10;
	int col;
} RoomLightInitial;

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int unk0c;
	int unk10;
	int unk14;
} Override;

typedef struct { int word[20]; } LightPart;

typedef struct {
    unsigned int *num;
    int pad[61];
    Override *list;
} RoomLightData;

#endif
