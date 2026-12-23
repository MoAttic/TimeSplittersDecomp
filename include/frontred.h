#ifndef FRONTRED_H
#define FRONTRED_H

void frontredReset(void);
void frontredEnd(void);
void frontredTick(void);
void frontredGfx(void);

extern int curselect;
extern const char frontred_dash[];
extern const char textbox_dash[];

#endif
