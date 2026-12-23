#ifndef ROOMLIGHT_LAYOUT_H
#define ROOMLIGHT_LAYOUT_H

typedef struct {
	int pad[8];
	int *lightList;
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
} RoomLightSet;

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
	int mode;
	float speed;
	float phase;
	int unk0c;
	int col2;
	int col;
} RoomLightInitial;

typedef struct {
	int mode;
	int speed;
	int phase;
	int unk0c;
	int col2;
	int col3;
} Override;

typedef struct { int word[20]; } LightPart;

typedef struct {
    unsigned int *num;
    int pad[61];
    Override *list;
} RoomLightData;

#endif
