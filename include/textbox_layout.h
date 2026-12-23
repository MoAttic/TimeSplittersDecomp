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

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} textboxWindow2;

#endif
