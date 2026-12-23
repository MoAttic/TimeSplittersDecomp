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

#endif
