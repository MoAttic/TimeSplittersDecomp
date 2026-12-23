#ifndef CAM_LAYOUT_H
#define CAM_LAYOUT_H

typedef struct {
    float x, y, z;
} CamVec;

typedef struct {
    int pad[2], type, reserved;
    unsigned int flags;
    char pad14[28];
    CamVec pos;
} CamProp;

typedef struct {
    int index;
    char pad04[112];
    float height;
    char pad78[12];
    float radius;
    char pad88[16];
    CamVec eye, up, look, dir;
    char padc8[52];
    float tanY, tanX, fov;
    char pad108[120];
    CamProp *prop;
    char pad184[408];
    int room;
    char pad320[84];
    CamVec camera;
    int cameraRoom, previousRoom;
    CamProp *target;
    char pad38c[852];
    float *projection, *view, *combined, *inverse;
} CamPlayer;

typedef struct {
    int pad[3], width;
    int reserved[4], height;
    int rest[15];
} CamWindow;

extern CamWindow window;

#endif
