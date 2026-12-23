#ifndef BG_H
#define BG_H

/* The background collision tests of bg.c. */

int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit,
               float *normal, int *last, int mask, void *ignore, int *panes);

#endif
