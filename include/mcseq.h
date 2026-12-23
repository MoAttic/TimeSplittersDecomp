#ifndef MCSEQ_H
#define MCSEQ_H

#include "types.h"

#ifdef VERSION_US_1_1
char *mcseqSlotMakeName(int card);
#endif
#ifndef VERSION_US_1_1
char *mcseqSlotMakeName(int card);
#endif
int mcseqTick(void);

extern int availentries;
extern char cardText[];
extern int mcseq_action;
extern void *mcseq_buffer;
extern int mcseq_cards[8];
extern int mcseq_controller;
extern int mcseq_curcard;
extern int mcseq_extra[2];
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
extern char mcseq_slotname[32];
extern int mcseq_state;
extern int mcseq_statefailure;
extern int mcseq_states[8];
extern int mcseq_statesuccess;
extern char *mcseq_title;
extern char *mcseq_titleact;
extern int mcseq_user;
extern int mcseq_windowopened;
extern char messageText[];
extern int pollcard;
extern int pollcounter;
extern int useclusters;

#endif
