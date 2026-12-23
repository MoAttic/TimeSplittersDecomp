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

#endif
