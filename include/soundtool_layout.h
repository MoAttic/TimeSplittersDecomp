#ifndef SOUNDTOOL_LAYOUT_H
#define SOUNDTOOL_LAYOUT_H

typedef struct {
    int curPage;
    int curItem;
    int curRow;
    int joyflags;
    int joyhold;
    int numpages;
    int pad18[4];
    int closing;
} SoundtoolFrontState;

typedef struct {
    int count;
    u16 x;
    u16 y;
    int selected;
    int reserved0c;
} SoundtoolMenu;

typedef struct {
    char *text;
    u16 x;
    u16 y;
    u16 id;
    u16 flags;
    void *data;
    u16 up;
    u16 down;
    u16 left;
    u16 right;
    int arg;
    int reserved1c;
} SoundtoolMenuItem;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 id;
    u16 flags;
    int reserved0c;
    int item;
    int text;
} SoundtoolFrontBox;

typedef struct {
    int id;
    u16 cur;
    u16 selected;
    SoundtoolFrontBox *boxes;
    int numboxes;
    int extra;
} SoundtoolPageInfo;

typedef struct {
    void (*tick)(SoundtoolPageInfo *);
    void (*draw)(SoundtoolPageInfo *);
    int flags;
    int reserved0c;
} SoundtoolPageDef;

typedef struct {
    int min;
    int max;
    int cur;
    int step;
} DispVal;

typedef struct {
    int cur;
    int min;
    int max;
    int step;
    DispVal *disp;
    int flags;
    int label;
    int reserved1c;
    int fmt;
    int unit;
} SoundtoolGvVal;

typedef struct {
    int kind;
    int flags;
    int id;
    int reserved0c;
    int cursor;
    int x;
    int y;
    int w;
    int h;
    int state;
} SoundtoolZoomBox;

typedef struct {
    int x0, x1, xc, w, hw, y0, y1, yc;
} StWindow;

#if defined(VERSION_US_1_1)
typedef struct {
    int cursound;
    short *adsr;
} SndToolState;
#endif

#endif
