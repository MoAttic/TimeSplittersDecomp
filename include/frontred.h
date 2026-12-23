#ifndef FRONTRED_H
#define FRONTRED_H



typedef struct {
	const char *name;
	int lvl;
} LevelEntry;
void frontredReset(void);
void frontredEnd(void);
void frontredTick(void);
void frontredGfx(void);

extern int curselect;
extern const char frontred_dash[];
extern const char textbox_dash[];

extern int curselect;
extern int numlevels;
extern const char frontred_title[];

extern LevelEntry levels[6];

#endif
