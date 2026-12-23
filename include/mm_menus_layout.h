#ifndef MM_MENUS_LAYOUT_H
#define MM_MENUS_LAYOUT_H

#include "types.h"

typedef struct {
    u8 pad0[20];
    int x, y, w, h, closing;
} ZoomBox;

typedef struct {
    u16 text;
    u16 kind;
    u16 flags;
    u16 pad6;
    u16 id;
    u16 itemflags;
    void *data;
    u16 dir[4];
    u32 arg;
    u32 reserved1c;
} EditorMenuEntry;

typedef struct {
    u16 *pageptr;
    u16 cur;
    u16 selected;
    int boxes;
    int boxCount;
} EditorPage;

typedef struct {
    int curpage_idx;
    EditorPage *pages;
    int cursor;
    u32 flags;
    int joyhold;
    int numpages;
    int pad18[4];
    void (*cursor_fn)(void);
} EditorFrontCtl;

typedef struct {
    int x;
    int pad4, center_x, padc[2];
    int y_or_pad;
    int pad18, center_y;
    int pad20[14], shift;
} EditorWinGeom;

typedef struct {
    u8 pad0[32];
    int accepted;
    int cancelled;
    unsigned char pad28[16];
    char *text;
} MmTextBox;

typedef struct {
    u16 x, y, w, h;
    int pad[2];
    EditorMenuEntry *item;
    char *label;
} TextBox;

typedef struct {
    int value;
    char *label;
} MenuChoice;

typedef struct {
    int value, min, max, flags;
    MenuChoice *choices;
    int pad[2];
    int right, leftOffset, rightOffset;
} MenuValue;

typedef struct {
    u16 x, y, w, h;
} FrontBox;

typedef struct {
    u16 w;
    u16 h;
    u16 id;
    u16 flags;
    u32 item;
    u8 cur[4];
} MenuBox;

typedef struct {
    int step;
    int min;
    int max;
    u32 flags;
} GvVal;

typedef struct { short x, y, w, h; unsigned short id, flags; void (*gfx)(void *); void *item; char *text; } IBx;

typedef struct { char *text; u16 ox, oy; u16 id, fl; void *data; int pad[4]; } IIt;

typedef struct { short x, y; } IPt;

typedef struct {
    u16 count, visible;
    u16 x, y;
    int entryCount;
    u8 cur[4];
} EditorMenuBlock;

typedef struct {
    int count;
    u16 x, y;
    int entryCount, reservedc;
} MenuLayout;

typedef struct { char c[12]; } MmStr12;

typedef struct { int count; short x, y; int pad[2]; } MapFileMenu;

typedef struct { u16 x, y, w, h; int pad[4]; } FileBox;

typedef struct PadObject {
    int fields[13];
    void *items;
    struct PadObject *next;
} PadObject;

typedef struct {
    u16 pad, type;
} PadItem;

typedef struct {
    int *id;
} EditorPadSlot;

typedef struct {
    int id, group, flags, cost;
} ItemDef;

typedef struct {
    int pad0[16];
    int level;
    int pad44[11];
} MapResetParms;

#endif
