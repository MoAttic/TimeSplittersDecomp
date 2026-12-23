#ifndef MCSEQ_H
#define MCSEQ_H

#include "types.h"
#include "mcseq_layout.h"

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

extern char **languages[];
extern unsigned int mcseqMcseqFlags __asm__("mcseq_flags");
extern int mcseq_msgflags;
extern int mcseq_windowopened;
extern char *mcseq_title;
extern char *mcseq_titleact;
extern char *mcseq_msg;
extern char *mcseq_msg2;
extern int mcseq_pollcount;
extern int pollcounter;
extern int mcseq_extras;
extern int mcseq_extra[2];
extern int mcseq_controller;
extern int mcseq_user;
extern int mcseq_action;
extern void *mcseq_buffer;
extern int mcseq_length;
extern int mcseq_seek;
extern int mcseq_overwrite;
extern int mcseq_result;
extern int mcseq_statesuccess;
extern int mcseq_statefailure;
extern int pollcard;
extern int mcseq_curcard;
extern int availentries;
extern int useclusters;
extern char messageline1[256] __asm__("messageline1.161");
extern char messageline2[256] __asm__("messageline2.162");
extern char mcseq_filename[128];
extern int mcseq_pollcards[8];
extern int mcseq_cards[8];
extern int mcseq_free[8];
extern int mcseq_states[8];
#if defined(VERSION_US_1_1)
extern char slotnames[8][21];
#endif
#if !(defined(VERSION_US_1_1))
extern char slotnames[8][32];
#endif
extern char mcseq_slotbuf[] __asm__("mcseq_slotname.90");
#if !(defined(VERSION_US_1_1))
extern char mcseq_slotfmt[] __asm__("mcseq_state+8");
#endif
extern char formatMessage[128] __asm__("msg.100");
#if defined(VERSION_US_1_1)
extern char cardRoot[] __asm__("mcseq_state+8");
#endif
#if !(defined(VERSION_US_1_1))
extern char cardRoot[] __asm__("mcseq_state+16");
#endif

extern McseqWindow mcseqWindow __asm__("window");
extern McseqFrontDef *mcseqFront __asm__("front");
extern MenuItem mi_msgs[12];
extern McseqPageDef mcseq_page;
extern char optionPath[];
extern char formatChoice[];
extern McZoomBox mcseqZoomboxes[] __asm__("zoomboxes");
extern unsigned int mcseqMenuitem_fgcol __asm__("menuitem_fgcol");
extern unsigned int mcseqMenuitem_bgcol __asm__("menuitem_bgcol");
extern unsigned char mcseqFlashalpha __asm__("flashalpha");
extern MenuItem mi_msg;
extern MenuItem mi_card;
#if defined(VERSION_US_1_1)
extern char mcseqNoCard[] __asm__("cardText+256");
#endif
#if defined(VERSION_US_1_1)
extern char insertCard[] __asm__("cardText+288");
#endif
#if defined(VERSION_US_1_1)
extern char selectCard[] __asm__("cardText+352");
#endif
#if defined(VERSION_US_1_1)
extern char acceptCard[] __asm__("cardText+384");
#endif
#if defined(VERSION_US_1_1)
extern char cancelCard[] __asm__("cardText+408");
#endif
#if defined(VERSION_US_1_1)
extern char cardCancelled[] __asm__("cardText+424");
#endif
#if defined(VERSION_US_1_1)
extern char cardFormatting[] __asm__("cardText+448");
#endif
#if defined(VERSION_US_1_1)
extern char cardWaiting[] __asm__("cardText+464");
#endif
#if defined(VERSION_US_1_1)
extern char cardWarning[] __asm__("cardText+480");
#endif
#if !defined(VERSION_US_1_1)
extern char messagePair[] __asm__("mcseq_state+24");
#endif

#endif
