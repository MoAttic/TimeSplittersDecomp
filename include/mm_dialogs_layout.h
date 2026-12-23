#ifndef MM_DIALOGS_LAYOUT_H
#define MM_DIALOGS_LAYOUT_H

typedef struct {
    int pad0;
    int pages;
    int pad8;
    int joyflags;
    int pad10;
    int numpages;
    int pad18[2];
    int mouse_x;
    int mouse_y;
} DialogFrontState;

typedef struct {
    unsigned char pad0[32];
    void **slot;
} MmPadIcon;

typedef struct {
    int pad[4];
    unsigned int flags;
    int pad14[3];
    unsigned short *inst;
    int pad24[3];
    float pos[3];
    int pad3c[4];
    float rot;
    int pad50[15];
    int active;
} ZoomProp;

typedef struct {
    unsigned char pad[1760];
    float (*projection)[4];
    float (*view)[4];
} ZoomPlayer;

typedef enum { CursorDefault = 16 } CursorType;

typedef struct {
    CursorType type;
    int x;
    int y;
} CursorPos;

typedef struct {
    int w, h, d;
    unsigned char *rows[4];
    int numdoors;
    unsigned char doors[80];
    void *rot;
} Tile;

typedef struct {
    int c[16];
} MmPalette;

typedef struct { int flags; int col; int bgcol; } NtInfo;

typedef struct { unsigned short x, y, w, h; int unk8, unkc; char *text; NtInfo *info; } NtBox;

typedef struct { int unk0[3]; int h; } NtFont;

typedef struct { int x0, x1, xc, w, hw, y0, y1, yc, h, hh; } NtWindow;

typedef struct {
    unsigned short x, y, w, h, id, flags;
    void (*draw)(NtBox *);
} CursorBox;

typedef struct {
    int *pad;
    void *prop;
    int state;
    float pos[3];
} PadInfo;

typedef struct { int unk0; void *ob; int unk8; char *name; int pad[3]; } ZtPropDef;

typedef struct { int unk0[4]; void *data; } ZtPreload;

typedef struct { unsigned short unk0; unsigned short type; } SpiItem;

typedef struct { unsigned int col; int x, y; } GuiVtx;

typedef struct {
    int unk;
    unsigned short id, pad;
    NtBox *boxes;
    int count;
} ColourPage;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned short id;
} ColourBox;

typedef struct {
    int prefix[5];
    int level;
    int tail[10];
} Brick;

#ifdef VERSION_US_1_1
typedef struct { char *name; unsigned char type, pad[3]; } LightType;
#else
typedef struct { short name; unsigned char type, pad; } LightType;
#endif

#ifdef VERSION_US_1_1
typedef struct { char *name; int group; int pad2[2]; } ZtItemDef;
#else
typedef struct { short name_id; short pad; int group; int pad2[2]; } ZtItemDef;
#endif

typedef struct { int value; char *text; } StartLabel;

typedef struct ZPI {
    unsigned short *pageptr;
    unsigned short cur;
    unsigned short unk6;
    int unk8;
    int unkc;
} ZPage;

typedef struct { int type; int pad4[5]; int rot; int pad1c[2]; Tile *tile; } ZtObj;

#endif
