#ifndef CARTRIDGE_LAYOUT_H
#define CARTRIDGE_LAYOUT_H

typedef struct {
    int pad[3], room;
    unsigned int flags;
    int pad14[3];
    struct { void *model; float *matrix; } *ob;
    int pad24[3];
    float pos[3], vel[3], rx, ry, pad50[2], rz;
} CartridgeProp;

typedef struct {
    float matrix[16];
    CartridgeProp *prop;
    float spin[3];
    int age;
    float floor;
    int flags, pad;
} Cartridge;

typedef struct {
    Cartridge items[10];
    int next;
    int num;
    int pad[2];
} CartridgeGroup;

typedef union { float f; void *p; } MatrixValue;

typedef enum { Stopped = 0, Moving = 1 } Motion;

typedef struct { int type; int pad[20]; float a[3], b[3]; } CaseHand;

typedef struct { int pad[3]; CartridgeProp *model; int more[3]; float a[3], b[3]; } CaseModelState;

typedef struct { int pad[81]; float spread[3], scale; } CaseGun;

typedef struct { int pad[755]; CartridgeProp *prop; } CaseChr;

typedef struct {
    int pad[96];
    CartridgeProp *prop;
} CartridgePlayer;

#endif
