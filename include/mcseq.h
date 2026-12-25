#ifndef MCSEQ_H
#define MCSEQ_H

#include "types.h"
#include "mcseq_layout.h"

char *mcseqSlotMakeName(int card);
int mcseqTick(void);
void mcseqSave(int user, char *title, char *activeTitle, const char *filename,
	       void *buffer, int length, int seek);
void mcseqController(int c);
int mcseqPollCount(void);
int mcseqGetCurCard(void);
void mcseqSetCurCard(int card);
int mcseqGetNumCards(void);
void mcseqMake(void);
void mcseqMessage(int flags, const char *line1, const char *line2);

extern int availentries;
extern int mcseq_action;
extern void *mcseq_buffer;
extern int mcseq_controller;
extern int mcseq_curcard;
extern int mcseq_extra[1];
extern int mcseq_extras;
extern char mcseq_filename[128];
extern int mcseq_free[8];
extern int mcseq_length;
extern char *mcseq_msg;
extern char *mcseq_msg2;
extern int mcseq_msgflags;
extern int mcseq_overwrite;
extern void mcseq_pageDraw(void *);
extern void mcseq_pageTick(void *);
extern int mcseq_pollcards[8];
extern int mcseq_pollcount;
extern int mcseq_result;
extern int mcseq_seek;
extern u32 mcseq_slotcolours[];
extern int mcseq_state;
extern int mcseq_statefailure;
extern int mcseq_states[8];
extern int mcseq_statesuccess;
extern char *mcseq_title;
extern char *mcseq_titleact;
extern int mcseq_user;
extern int mcseq_windowopened;
extern int pollcard;
extern int pollcounter;
extern int useclusters;

extern char **languages[];
#ifndef VERSION_US_1_1
extern char mcseq_slotfmt[];
#endif
extern char cardRoot[];
#ifndef VERSION_US_1_1
extern char messagePair[];
#endif

extern MenuItem mi_msgs[12];
extern McseqPageDef mcseq_page;
extern unsigned char flashalpha;
extern MenuItem mi_msg;
extern MenuItem mi_card;
#ifdef VERSION_US_1_1
extern char slotnames[8][21];
#else
extern char slotnames[8][32];
#endif

#endif
