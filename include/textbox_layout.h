#ifndef TEXTBOX_LAYOUT_H
#define TEXTBOX_LAYOUT_H

struct TextboxFrontState {
    int pad[3];
    int flags;
};

struct EditFont {
    int pad[3], height;
};

extern struct TextboxFrontState *front;
extern struct EditFont *curfont;

#endif
