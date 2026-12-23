#include "../../include/mcseq.h" /* TimeSplitters (USA) v2.00, front/mcseq.c. */
typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} Window;

typedef struct {
	int index;
	void *pages;
	void *boxes;
	unsigned int flags;
	int repeat_timer;
	int numpages;
	int nextpage_idx;
	void *nextpage;
} FrontDef;

typedef struct {
	void (*tick)(void *);
	void (*draw)(void *);
	int unk08;
	int unk0c;
} PageDef;

#include "../../include/mcseq_layout.h"

extern Window window;
extern FrontDef *front;
extern int cur_language;
extern char **languages[];

extern int joyMtapGetSlots(int port);
extern int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern char *strcpy(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern void zoomboxSet(int id, int *rect, int speed);
extern void frontPageSet(int idx, void *page);
extern char *mcseqSlotMakeName(int card);
extern int mcseqTick(void);
extern void mcseq_pageDraw(void *);
extern void mcseq_pageTick(void *);

extern int mcseq_state;
extern unsigned int mcseq_flags;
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

extern char mcseq_slotname[32];
extern char messageline1[256] __asm__("messageline1.161");
extern char messageline2[256] __asm__("messageline2.162");
extern char mcseq_filename[128];
extern int mcseq_pollcards[8];
extern int mcseq_cards[8];
extern int mcseq_free[8];
extern int mcseq_states[8];
extern MenuItem mi_msgs[12];
#ifdef VERSION_US_1_1
extern char slotnames[8][21];
#else
extern char slotnames[8][32];
#endif
extern PageDef mcseq_page;

extern char mcseq_slotbuf[] __asm__("mcseq_slotname.90");
#ifdef VERSION_US_1_1
/**
 * Builds the display name of a memory card slot.
 *
 * @param card Card index, with the port in the high bits and the slot in the low two bits.
 * @return Name in a shared buffer.
 */
char *mcseqSlotMakeName(int card) {
	int slot = card & 3;
	int port = card >> 2;
	int multi = joyMtapGetSlots(port) >= 2;
	mcseq_slotbuf[17] = port + '1';
	if (!multi) {
		mcseq_slotbuf[18] = 0;
	} else {
		mcseq_slotbuf[18] = '-';
		mcseq_slotbuf[19] = slot + 'A';
		mcseq_slotbuf[20] = 0;
	}
	return mcseq_slotbuf;
}
#else
extern char mcseq_slotfmt[] __asm__("mcseq_state+8");
/**
 * Builds the display name of a memory card slot.
 *
 * @param card Card index, with the port in the high bits and the slot in the low two bits.
 * @return Name in a shared buffer.
 */
char *mcseqSlotMakeName(int card) {
	int slot = card & 3;
	int port = card >> 2;
	int multi = joyMtapGetSlots(port) >= 2;
	int len = strlen(languages[cur_language][1460 / 4]);
	int j;
	j = len + 1;
	sprintf(mcseq_slotbuf, mcseq_slotfmt, languages[cur_language][1460 / 4]);
	mcseq_slotbuf[j] = port + '1';
	j = len + 2;
	if (!multi) {
		mcseq_slotbuf[j] = 0;
	} else {
		mcseq_slotbuf[j] = '-';
		mcseq_slotbuf[len + 3] = slot + 'A';
		mcseq_slotbuf[len + 4] = 0;
	}
	return mcseq_slotbuf;
}
#endif

/**
 * Gets the long name of the current memory card slot.
 *
 * @return Name text, or null when no card is chosen.
 */
char *mcseqSlotGetLongName(void) {
	if (mcseq_curcard == -1) {
		return 0;
	}
	return mcseqSlotMakeName(mcseq_curcard);
}

/**
 * Gets the short name of the current memory card slot.
 *
 * @return Name text without the prefix word.
 */
char *mcseqSlotGetShortName(void) {
#ifdef VERSION_US_1_1
	return mcseqSlotMakeName(mcseq_curcard);
#else
	int skip = strlen(languages[cur_language][1460 / 4]) + 1;
	return mcseqSlotMakeName(mcseq_curcard) + skip;
#endif
}

extern int mcardGetResult(void);
extern void mcardCheckCards(void *, void *, void *);
extern void mcardSelectCard(int, int);
extern void mcardFormat(void);
extern void mcardFileExists(const char *);
extern void mcardGetEntSpace(char *, int *);
extern void mcardMkdir(int, int, int);
extern void mcardCheckDir(int);
extern void mcardFileRead(const char *, void *, int, int);
extern void mcardFileWrite(const char *, void *, int, int, int);
extern int mcardIconClusters(int);
extern int signonFileSize(void);
extern int mmfileMaxSize(void);
extern int strncmp(const char *, const char *, unsigned int);
extern char *vafmt(const char *, ...);
extern int joyNewBut(int);
extern int soundStart(int, int);
extern char formatMessage[128] __asm__("msg.100");
extern char cardText[], optionPath[], formatChoice[];
__asm__(".pushsection .rodata,\"a\",@progbits\n.set cardText, .\n"
#ifdef VERSION_US_1_1
	".set formatChoice, . + 0x40\n.set optionPath, . + 0x50\n"
#else
	".set optionPath, . + 0x10\n"
#endif
	".popsection");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/mcseq.c.0/rodata.0000_0070.s\"");
#else
__asm__(".include \"asm/data/front/mcseq.c.0/rodata.0000_0030.s\"");
#endif
#ifdef VERSION_US_1_1
extern char cardRoot[] __asm__("mcseq_state+8");
#else
extern char cardRoot[] __asm__("mcseq_state+16");
#endif

/**
 * Sets the states to go to when the pending card call succeeds or fails.
 *
 * @param success State to enter on success.
 * @param failure State to enter on failure.
 */
static inline void mcseqAwait(int success, int failure)
{
	mcseq_statesuccess = success;
	mcseq_statefailure = failure;
	mcseq_state = 0;
}


/**
 * Steps the memory card sequencer state machine.
 *
 * @return Result of the current step, or the user choice while a prompt is up.
 */
int mcseqTick(void)
{
	int i, count, result;
	switch (mcseq_state) {
	case 1:
		return mcseq_user;
	case 2:
		mcseq_flags &= ~24U;
		return mcseq_user;
	case 3:
		return 0;
	case 0:
		mcseq_result = mcardGetResult();
		switch (mcseq_result) {
		case 0: break;
		case 1: mcseq_state = mcseq_statesuccess; break;
		/* Separate cases keep the result jump table in the EE build. */
		case 2: mcseq_state = mcseq_statefailure; break;
		case 3: mcseq_state = mcseq_statefailure; break;
		case 4: mcseq_state = mcseq_statefailure; break;
		case 5: mcseq_state = mcseq_statefailure; break;
		case 6: mcseq_state = mcseq_statefailure; break;
		case 7: mcseq_state = mcseq_statefailure; break;
		default: mcseq_state = mcseq_statefailure; break;
		}
		break;
	case 4:
		if (mcseq_curcard != -1 && mcseq_cards[mcseq_curcard] != 1) {
			mcseq_state = 9;
			break;
		}
		for (i = joyMtapGetSlots(0); i < 4; i++)
			mcseq_cards[i] = 0;
		for (i = joyMtapGetSlots(1) + 4; i < 8; i++)
			mcseq_cards[i] = 0;
		mcardCheckCards(mcseq_cards, mcseq_free, mcseq_states);
		mcseq_flags |= 16;
		mcseqAwait(mcseq_curcard != -1 ? 9 : 5, 2);
		break;
	case 5:
		count = 0;
		for (i = 0; i < 8; i++)
			if (mcseq_cards[i] >= 4)
				count++;
		if (!mcseq_extras && count == 1) {
			for (i = 0; i < 8; i++)
				if (mcseq_cards[i] >= 4)
					break;
			mcseq_curcard = i;
			mcseq_state = 9;
		} else {
			mcseq_state = 6;
		}
		break;
	case 6:
		mcseq_flags &= ~16U;
		for (i = 0; i < 8; i++)
			mcseq_pollcards[i] = mcseq_cards[i] >= 4;
		pollcard = -1;
		mcseq_state = 7;
		pollcounter = 0;
		/* fall through */
	case 7:
		for (i = 0; i < 8; i++)
			mcseq_pollcards[i] = 2;
		for (i = joyMtapGetSlots(0); i < 4; i++)
			mcseq_pollcards[i] = 0;
		for (i = joyMtapGetSlots(1) + 4; i < 8; i++)
			mcseq_pollcards[i] = 0;
		for (count = 0; count < 8; count++) {
			if (++pollcard >= 8)
				pollcard = 0;
			if (mcseq_pollcards[pollcard])
				break;
		}
		if (mcseq_pollcards[pollcard]) {
			mcseq_pollcards[pollcard] = 1;
			mcardCheckCards(mcseq_pollcards, mcseq_free, mcseq_states);
			mcseq_statesuccess = 7;
			mcseq_state = 8;
		}
		break;
	case 8:
		result = mcardGetResult();
		if (result) {
			if (result == 1)
				mcseq_cards[pollcard] = mcseq_pollcards[pollcard];
			pollcounter++;
			mcseq_state = mcseq_statesuccess;
		}
		break;
	case 9:
		mcardSelectCard(mcseq_curcard >> 2, mcseq_curcard & 3);
		if (mcseq_cards[mcseq_curcard] == 5) {
			if (!mcseq_action && !(mcseq_flags & 32)) {
				mcseq_state = 2;
				mcseq_result = 6;
			} else {
				mcseq_state = 10;
			}
		} else {
			mcseq_flags &= ~16U;
			if (mcseq_flags & 6) {
				mcseq_state = 16;
				break;
			}
			mcseq_state = 12;
		}
		break;
	case 10:
#ifdef VERSION_US_1_1
		strcpy(formatMessage, vafmt(cardText, mcseqSlotGetLongName()));
		mcseq_msg = formatMessage;
		mcseq_msg2 = formatChoice;
#else
		strcpy(formatMessage, vafmt(cardText, languages[cur_language][366], mcseqSlotGetLongName(),
			languages[cur_language][367], languages[cur_language][368]));
		mcseq_msg = formatMessage;
		mcseq_msg2 = languages[cur_language][369];
#endif
		if (joyNewBut(mcseq_controller) & 0x20) {
			soundStart(140, 0);
			mcseq_flags |= 8;
			mcardFormat();
			mcseq_cards[mcseq_curcard] = 1;
			mcseqAwait(11, 2);
		} else if (joyNewBut(mcseq_controller) & 0x10) {
			mcseq_state = 6;
		}
		break;
	case 11:
		mcseq_flags &= ~8U;
		mcseq_flags &= ~16U;
		mcardCheckCards(mcseq_cards, mcseq_free, mcseq_states);
		mcseqAwait(9, 2);
		break;
	case 12: {
		char path[128];
		strcpy(path, mcseq_filename);
		strcpy(path + 21, mcseq_filename);
		path[42] = 0;
		mcardFileExists(path);
		mcseqAwait(16, 13);
		break;
	}
	case 13:
		if (mcseq_result == 5 && mcseq_action) {
			mcardGetEntSpace(cardRoot, &availentries);
			mcseqAwait(14, 2);
		} else {
			mcseq_state = 2;
		}
		break;
	case 14: {
		char path[128];
		int type, protect;
#ifdef VERSION_US_1_1
		useclusters = 0;
		if (!availentries)
			useclusters++;
		useclusters += 4;
#else
		useclusters = 3;
#endif
		__builtin_memcpy(path, mcseq_filename, 21);
		path[21] = 0;
		if (!strncmp(path, optionPath, 21)) {
			type = 0;
			protect = 1;
			useclusters += mcardIconClusters(0);
			useclusters += (signonFileSize() + 1023U) >> 10;
		} else {
			type = 1;
			protect = 0;
			useclusters += mcardIconClusters(1);
			useclusters += (mmfileMaxSize() + 1023U) >> 10;
		}
		if (mcseq_free[mcseq_curcard] >= useclusters) {
			mcardMkdir(type, 1, protect);
			mcseqAwait(15, 2);
		} else {
			mcseq_state = 2;
			mcseq_result = 7;
		}
		break;
	}
	case 15:
		mcseq_flags |= 4;
		mcseq_state = 4;
		mcseq_cards[mcseq_curcard] = 1;
		break;
	case 16:
		if (!mcseq_action) {
			mcseq_state = 17;
		} else {
			char path[128];
			int type;
			__builtin_memcpy(path, mcseq_filename, 21);
			path[21] = 0;
			if (!strncmp(path, optionPath, 21)) {
				type = 0;
				useclusters = (signonFileSize() + 1023U) >> 10;
			} else {
				type = 1;
				useclusters = (mmfileMaxSize() + 1023U) >> 10;
			}
			mcardCheckDir(type);
			mcseqAwait(17, 2);
		}
		break;
	case 17:
		mcseq_flags |= 2;
		switch (mcseq_action) {
		case 0:
			mcardFileRead(mcseq_filename, mcseq_buffer, mcseq_length, mcseq_seek);
			mcseqAwait(1, 2);
			break;
		case 1:
			mcardFileExists(mcseq_filename);
			mcseqAwait(20, 19);
			break;
		default:
			mcseq_state = 2;
		}
		break;
	case 19:
		mcseq_overwrite = 0;
		mcseq_state = 21;
		break;
	case 20:
		mcseq_overwrite = 1;
		mcseq_state = 21;
		break;
	case 21:
		mcardFileWrite(mcseq_filename, mcseq_buffer, mcseq_length, mcseq_overwrite, mcseq_seek);
		mcseqAwait(22, 2);
		break;
	case 22:
		mcseq_state = 1;
		mcseq_cards[mcseq_curcard] = 1;
		break;
	case 23:
#ifdef VERSION_EU
		if (pollcounter == 50) {
#else
		if (pollcounter == 60) {
#endif
			mcseq_cards[mcseq_curcard] = 1;
			mcardCheckCards(mcseq_cards, 0, mcseq_states);
			pollcounter = 0;
			mcseq_state = 24;
		}
		pollcounter++;
		break;
	case 24:
		mcseq_result = mcardGetResult();
		if (!mcseq_result)
			break;
		if (mcseq_result == 1) {
			mcseq_state = 23;
			mcseq_pollcount = 1;
			switch (mcseq_states[mcseq_curcard]) {
			case 0: return 5;
			case 1: return 6;
			case 2: return 7;
			case 3: return 8;
			}
		}
		mcseq_pollcount = 1;
		mcseq_state = 23;
		return 3;
	}
	return -1;
}

void mcseqWindowSet(void) {
	int rect[4];
	int dx = window.w / 8;
	int dy = window.h / 4;
	rect[0] = dx;
	rect[1] = dy;
	rect[2] = window.x1 - dx;
	rect[3] = window.y1 - dy;
	zoomboxSet(0, rect, 10368);
}

typedef struct {
	unsigned short x, y, w, h;
} McBox;
typedef struct {
	void *def;
	unsigned short curbox;
} McPage;
typedef struct {
	int rect[4];
	int fill;
	int x, y, w, h;
	int timer;
} McZoomBox;
extern McZoomBox zoomboxes[];
extern unsigned int menuitem_fgcol;
extern unsigned int menuitem_bgcol;
extern unsigned char flashalpha;
extern void windowSet(int x, int y, int w, int h);
extern void dlSetClip(int x0, int y0, int x1, int y1);
extern void windowGfx(void);
extern void zoomboxGfx(int n);
extern int textHeight(char *s);
extern void guiDrawFormattedText(char *text, int unused, int y, int font, unsigned int col1, unsigned int col2);
extern McBox *frontGetBox(McPage *page, int id);
extern void menuitemHighlight(McPage *page);
extern void dlFillRectangle(int x0, int y0, int x1, int y1, unsigned int col);
void mcseq_pageDraw(void *pagev)
{
	McPage *page = pagev;
#ifdef VERSION_EU
	windowSet(0, 0, 639, 255);
#else
	windowSet(0, 0, 639, 223);
#endif
	dlSetClip(window.x0, window.y0, window.x1, window.y1);
	windowGfx();
	zoomboxGfx(0);
	if (mcseq_state == 3 || mcseq_state == 10) {
		int h1 = 0;
		int h2 = 0;
		short pos[2];
		if (mcseq_msg) {
			h1 = textHeight(mcseq_msg);
		}
		if (mcseq_msg2) {
			h2 = textHeight(mcseq_msg2);
		}
		pos[0] = 0;
		{
			int t = h1;
			int u = h2 + 8;
			t += u;
			pos[1] = zoomboxes[0].y + (zoomboxes[0].h - t) / 2;
		}
		if (mcseq_msg) {
			guiDrawFormattedText(mcseq_msg, 0, pos[1], 1, menuitem_fgcol, menuitem_bgcol);
			pos[1] += h1 + 8;
		}
		if (mcseq_msg2) {
			guiDrawFormattedText(mcseq_msg2, 0, pos[1], 1, menuitem_fgcol, menuitem_bgcol);
			pos[1] += h2 + 20;
		}
	} else {
		if (page->curbox) {
			McBox *b = frontGetBox(page, page->curbox);
			if (b) {
				int r[4];
				r[0] = zoomboxes[0].x + 2;
				r[1] = window.y0 + b->y + 1;
				r[2] = r[0] + zoomboxes[0].w - 4;
				r[3] = window.y0 + b->y + b->h - 1;
				dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
			}
		}
		menuitemHighlight(page);
	}
}
typedef struct {
	int words[6];
} McMenuBox;

typedef struct {
	void *def;
	unsigned short current;
	McMenuBox *boxes;
	int count;
} McMenuPage;

extern MenuItem mi_msg, mi_card;
extern void std_menuitemmake(McMenuBox *, short *, MenuItem *);
extern int joyNewBut(int);
extern void joyClearAll(int);
extern int soundStart(int, int);
extern int textWidth(char *);

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/mcseq.c.0/rodata.0100_0200.s\"");
extern char noCard[] __asm__("cardText+256");
extern char insertCard[] __asm__("cardText+288");
extern char selectCard[] __asm__("cardText+352");
extern char acceptCard[] __asm__("cardText+384");
extern char cancelCard[] __asm__("cardText+408");
extern char cardCancelled[] __asm__("cardText+424");
extern char cardFormatting[] __asm__("cardText+448");
extern char cardWaiting[] __asm__("cardText+464");
extern char cardWarning[] __asm__("cardText+480");
#define MC_TEXT(id, label) label
#else
#define MC_TEXT(id, label) languages[cur_language][id]
#endif

void mcseq_pageTick(void *pagev)
{
#ifdef VERSION_US_1_1
	register McMenuPage *page __asm__("$21") = pagev;
#else
	McMenuPage *page = pagev;
#endif
	McMenuBox *box = page->boxes;
	MenuItem *item = mi_msgs;
	short pos[2];
	int cards[10];
	int i, n, total;
	mcseqTick();
	mcseqWindowSet();
	switch (mcseq_state) {
	case 0: case 1: case 2: case 4: case 5: case 9: goto busy;
	case 6:
		page->current = 1;
		break;
	case 7:
	case 8:
		n = 0;
		for (i = 0; i < 8; i++) {
			if (mcseq_cards[i] >= 4)
				cards[n++] = i;
		}
		total = n + mcseq_extras;
		if ((unsigned)(page->current - 1) >= total)
			page->current = 1;
		if (total > 3) {
			int height = (total - 3) * 10;
			zoomboxes[0].y -= height >> 1;
			zoomboxes[0].h += height;
		}
		pos[0] = 0;
		pos[1] = zoomboxes[0].y + 10;
		*item = mi_msg;
		item->unk00[0] = (int)mcseq_title;
		((unsigned short *)item)[5] |= 0x100;
		std_menuitemmake(box++, pos, item);
		pos[1] += 15;
		if (!total)
			pos[1] += 20;
		*++item = mi_msg;
		item->unk00[0] = (int)(n ? MC_TEXT(471, selectCard) :
			mcseq_extras ? MC_TEXT(470, noCard) : MC_TEXT(477, insertCard));
		std_menuitemmake(box++, pos, item);
		pos[1] += 20;
		for (i = 0; i < total; i++) {
			*++item = mi_card;
			if (i < n) {
				strcpy(slotnames[i], mcseqSlotMakeName(cards[i]));
				item->unk00[0] = (int)slotnames[i];
			} else {
				item->unk00[0] = mcseq_extra[i - n];
			}
			((unsigned short *)item)[4] = i + 1;
			std_menuitemmake(box++, pos, item);
			pos[1] += 10;
		}
		pos[1] = zoomboxes[0].y + zoomboxes[0].h - 30;
		*++item = mi_msg;
		item->unk00[0] = (int)(total ? MC_TEXT(370, acceptCard) : MC_TEXT(371, cancelCard));
		std_menuitemmake(box++, pos, item);
		if ((joyNewBut(mcseq_controller) & 0x1000) && page->current > 1) {
			page->current--;
			soundStart(141, 0);
		} else if ((joyNewBut(mcseq_controller) & 0x4000) && page->current < total) {
			page->current++;
			soundStart(141, 0);
		} else if (joyNewBut(mcseq_controller) & 0x40) {
			if (n && (unsigned)(page->current - 1) < n) {
				soundStart(140, 0);
				mcseq_statesuccess = 9;
				mcseq_state = 8;
				mcseq_curcard = cards[page->current - 1];
			} else if (mcseq_extras > 0) {
				int first = n + 1;
				__asm__("" : "+r"(first));
				if ((unsigned)(page->current - first) >= mcseq_extras)
					break;
				soundStart(140, 0);
				mcseq_curcard = -1;
				mcseq_state = 1;
				mcseq_result = 9;
			}
		} else if (joyNewBut(mcseq_controller) & 0x10) {
			mcseq_state = 2;
			mcseq_msg = MC_TEXT(372, cardCancelled);
			mcseq_result = 8;
		}
		break;
	case 3:
	case 10:
		if ((mcseq_msgflags & 1) && (joyNewBut(mcseq_controller) & 0x20))
			mcseq_msgflags |= 0x10;
		if ((mcseq_msgflags & 2) && (joyNewBut(mcseq_controller) & 0x40))
			mcseq_msgflags |= 0x20;
		if ((mcseq_msgflags & 4) && (joyNewBut(mcseq_controller) & 0x10))
			mcseq_msgflags |= 0x40;
		if ((mcseq_msgflags & 8) && (joyNewBut(mcseq_controller) & 0x80))
			mcseq_msgflags |= 0x80;
		joyClearAll(mcseq_controller);
#ifndef VERSION_US_1_1
		if (mcseq_msg) {
			int w = textWidth(mcseq_msg) + 8;
			if (w > zoomboxes[0].w && w < window.w) {
				zoomboxes[0].x -= (w - zoomboxes[0].w) / 2;
				zoomboxes[0].w = w;
			}
		}
#endif
		break;
	default:
	busy:
		pos[0] = 0;
		pos[1] = zoomboxes[0].y + 10;
		*item = mi_msg;
		if (mcseq_flags & 16)
			item->unk00[0] = (int)mcseq_title;
		else if (mcseq_flags & 8)
			item->unk00[0] = (int)MC_TEXT(476, cardFormatting);
		else
			item->unk00[0] = (int)mcseq_titleact;
		((unsigned short *)item)[5] |= 0x100;
		std_menuitemmake(box++, pos, item);
		item++;
		pos[1] = zoomboxes[0].y + 45;
		*item = mi_msg;
		item->unk00[0] = (int)MC_TEXT(373, cardWaiting);
		std_menuitemmake(box++, pos, item);
		item++;
		*item = mi_msg;
		item->unk00[0] = (int)MC_TEXT(478, cardWarning);
		pos[1] = zoomboxes[0].y + zoomboxes[0].h - 30;
		std_menuitemmake(box++, pos, item);
		page->current = 666;
	}
	page->count = box - page->boxes;
}
#undef MC_TEXT

void mcseqWindowOpen(void) {
	mcseqWindowSet();
	*(unsigned char *)&mcseq_windowopened = 1;
}

void mcseqWindowClose(void) {
	if (*(unsigned char *)&mcseq_windowopened) {
		front->numpages--;
	}
	*(unsigned char *)&mcseq_windowopened = 0;
}

int mcseqGetRequiredSpace(void) {
	return useclusters;
}

int mcseqGetResult(void) {
	return mcseq_result;
}

int mcseqGetState(void)
{
	switch (mcseq_state) {
	case 1:
	case 2:
		return mcseq_user;
	case 3:
		if (mcseq_msgflags & 0x10) {
			return 1;
		}
		if (mcseq_msgflags & 0x20) {
			return 2;
		}
		if (mcseq_msgflags & 0x40) {
			return 3;
		}
		return mcseq_msgflags & 0x80 ? 4 : 0;
	case 23:
	case 24:
		return mcseqTick();
	default:
		return -1;
	}
}

#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata\n.set messageText, .\n.popsection");
__asm__(".include \"asm/data/front/mcseq.c.0/rodata.0290_0520.s\"");
#else
__asm__(".pushsection .rodata\n.set messageText, .\n.popsection");
__asm__(".include \"asm/data/front/mcseq.c.0/rodata.0150_01c0.s\"");
#endif

void mcseqLoad(int user, char *title, char *activeTitle, const char *filename,
	       void *buffer, int length, int seek)
{
	mcseq_user = user;
	mcseq_extras = 0;
	mcseq_controller = 0;
	mcseq_action = 0;
	strcpy(mcseq_filename, filename);
	mcseq_buffer = buffer;
	mcseq_length = length;
	mcseq_flags &= 6;
	mcseq_seek = seek;
	mcseq_state = 4;
	if (title) {
		mcseq_title = title;
		if (activeTitle) {
			title = activeTitle;
		}
		mcseq_titleact = title;
		if (!*(unsigned char *)&mcseq_windowopened) {
			mcseqWindowOpen();
			frontPageSet(front->numpages, &mcseq_page);
		}
	}
}

void mcseqSave(int user, char *title, char *activeTitle, const char *filename,
	       void *buffer, int length, int seek)
{
	mcseq_user = user;
	mcseq_action = 1;
	mcseq_extras = 0;
	mcseq_controller = 0;
	strcpy(mcseq_filename, filename);
	mcseq_buffer = buffer;
	mcseq_length = length;
	mcseq_flags &= 6;
	mcseq_seek = seek;
	mcseq_state = 4;
	if (title) {
		mcseq_title = title;
		if (activeTitle) {
			title = activeTitle;
		}
		mcseq_titleact = title;
		if (!*(unsigned char *)&mcseq_windowopened) {
			mcseqWindowOpen();
			frontPageSet(front->numpages, &mcseq_page);
		}
	}
}

void mcseqController(int c) {
	mcseq_controller = c;
}

void mcseqAddOption(int opt) {
	mcseq_extra[mcseq_extras++] = opt;
}

void mcseqPollLoop(void) {
	mcseq_pollcount = 0;
	if (mcseq_curcard != -1) {
		mcseq_state = 23;
#ifdef VERSION_EU
		pollcounter = 50;
#else
		pollcounter = 60;
#endif
	} else {
		mcseq_pollcount = 1;
	}
}

int mcseqPollCount(void) {
	return mcseq_pollcount;
}

void mcseqUnvalidateCards(void) {
	int i;
	for (i = 0; i < 8; i++) {
		mcseq_cards[i] = 1;
	}
	mcseq_curcard = -1;
	mcseq_flags &= ~6U;
}

int mcseqGetCurCard(void) {
	return mcseq_curcard;
}

void mcseqSetCurCard(int card) {
	mcseq_cards[card] = 1;
	mcseq_flags &= ~6U;
	mcseq_curcard = card;
}

int mcseqGetNumCards(void) {
	int count = 0;
	int i;
	for (i = 0; i < 8; i++) {
		if (mcseq_cards[i] >= 4) {
			count++;
		}
	}
	return count;
}

void mcseqMake(void) {
	mcseqUnvalidateCards();
	*(unsigned char *)&mcseq_windowopened = 0;
	mcseq_controller = 0;
	mcseq_extras = 0;
}

void mcseqMessage(int flags, const char *line1, const char *line2) {
	if (line1) {
		strncpy(messageline1, line1, 255);
	}
	messageline1[255] = '\0';
	if (line2) {
		strncpy(messageline2, line2, 255);
	}
	messageline2[255] = '\0';
	mcseq_msg = messageline1;
	mcseq_msg2 = messageline2;
	mcseq_msgflags = flags;
	mcseq_state = 3;
}

extern char *vafmt(const char *fmt, ...);
extern char messageText[];
#ifndef VERSION_US_1_1
extern char messagePair[] __asm__("mcseq_state+24");
#define MESSAGE_LINE(index) languages[cur_language][index]
#endif

char *mcseqGetMsg(int message) {
	switch (message) {
#ifdef VERSION_US_1_1
	case 0: return messageText + 0;
	case 1: return vafmt(messageText + 32, mcseqSlotGetLongName());
	case 2: return vafmt(messageText + 72, mcseqSlotGetLongName());
	case 3: return messageText + 120;
	case 4: return messageText + 136;
	case 5: return messageText + 152;
	case 6: return messageText + 168;
	case 7: return messageText + 200;
	case 8: return messageText + 216;
	case 9: return messageText + 232;
	case 10: return vafmt(messageText + 256, mcseqSlotGetLongName());
	case 11: return vafmt(messageText + 360, mcseqSlotGetLongName(), mcseqGetRequiredSpace());
	case 12: return vafmt(messageText + 496, mcseqSlotGetLongName(), mcseqGetRequiredSpace());
	default: return messageText + 632;
#else
	case 0: return MESSAGE_LINE(374);
	case 1: return vafmt(messageText, MESSAGE_LINE(375), MESSAGE_LINE(376), mcseqSlotGetLongName());
	case 2: return vafmt(messageText + 16, MESSAGE_LINE(377), mcseqSlotGetLongName(), MESSAGE_LINE(378));
	case 3: return MESSAGE_LINE(379);
	case 4: return MESSAGE_LINE(380);
	case 5: return MESSAGE_LINE(381);
	case 6: return vafmt(messagePair, MESSAGE_LINE(382), MESSAGE_LINE(383));
	case 7: return MESSAGE_LINE(384);
	case 8: return MESSAGE_LINE(385);
	case 9: return MESSAGE_LINE(386);
	case 10:
		return vafmt(messageText + 32, MESSAGE_LINE(387), MESSAGE_LINE(388),
			mcseqSlotGetLongName(), MESSAGE_LINE(389), MESSAGE_LINE(390));
	case 11:
		return vafmt(messageText + 48, MESSAGE_LINE(391), MESSAGE_LINE(392),
			mcseqSlotGetLongName(), MESSAGE_LINE(393), mcseqGetRequiredSpace(),
			MESSAGE_LINE(394), MESSAGE_LINE(395));
	case 12: {
		char *slot = mcseqSlotGetLongName();
		int space = mcseqGetRequiredSpace();
		return vafmt(messageText + 72, MESSAGE_LINE(396), MESSAGE_LINE(397),
			slot, MESSAGE_LINE(398), space, MESSAGE_LINE(399), MESSAGE_LINE(400), MESSAGE_LINE(401));
	}
	default: return MESSAGE_LINE(402);
#endif
	}
}

#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(
	".include \"asm/data/front/mcseq.c.0/data.s\"\n"
	".include \"asm/data/front/mcseq.c.0/sdata.s\"\n"
	".include \"asm/data/front/mcseq.c.0/sbss.s\"\n"
	".include \"asm/data/front/mcseq.c.0/bss.s\"\n"
);
#else
unsigned int mcseq_slotcolours[10] = {
	0x0a0a2080, 0x002a2a80, 0x180a2080, 0x2a0a0a80,
	0x180a2080, 0x0a0a2080, 0x002a2a80, 0x2d002a80,
	0x20202040, 0x00000000
};

MenuItem mi_msg = { { 0, 0, 0x00100000, 0, 0, 0, 0, 0 } };
MenuItem mi_card = { { 0, 0, 0x00100000, 0, 0, 0, 0, 0 } };
PageDef mcseq_page = { mcseq_pageTick, mcseq_pageDraw, 0, 0 };

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl mcseq_state\n"
"mcseq_state:\n"
	"\t.word 0x00000001, 0x00000000, 0x3f207325, 0x00003f3f\n"
	"\t.word 0x0000002f, 0x00000000, 0x0a0a7325, 0x00007325\n"
	"\t.globl mcseq_flags\n"
"mcseq_flags:\n"
	"\t.word 0x00000000\n"
	"\t.globl mcseq_msgflags\n"
"mcseq_msgflags:\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl mcseq_windowopened\n"
"mcseq_windowopened:\n"
	"\t.space 4\n"
	"\t.globl mcseq_title\n"
"mcseq_title:\n"
	"\t.space 4\n"
	"\t.globl mcseq_titleact\n"
"mcseq_titleact:\n"
	"\t.space 4\n"
	"\t.globl mcseq_msg\n"
"mcseq_msg:\n"
	"\t.space 4\n"
	"\t.globl mcseq_msg2\n"
"mcseq_msg2:\n"
	"\t.space 4\n"
	"\t.globl mcseq_pollcount\n"
"mcseq_pollcount:\n"
	"\t.space 4\n"
	"\t.globl pollcounter\n"
"pollcounter:\n"
	"\t.space 4\n"
	"\t.globl mcseq_extras\n"
"mcseq_extras:\n"
	"\t.space 4\n"
	"\t.globl mcseq_extra\n"
"mcseq_extra:\n"
	"\t.space 4\n"
	"\t.globl mcseq_controller\n"
"mcseq_controller:\n"
	"\t.space 4\n"
	"\t.globl mcseq_user\n"
"mcseq_user:\n"
	"\t.space 4\n"
	"\t.globl mcseq_action\n"
"mcseq_action:\n"
	"\t.space 4\n"
	"\t.globl mcseq_buffer\n"
"mcseq_buffer:\n"
	"\t.space 4\n"
	"\t.globl mcseq_length\n"
"mcseq_length:\n"
	"\t.space 4\n"
	"\t.globl mcseq_seek\n"
"mcseq_seek:\n"
	"\t.space 4\n"
	"\t.globl mcseq_overwrite\n"
"mcseq_overwrite:\n"
	"\t.space 4\n"
	"\t.globl mcseq_result\n"
"mcseq_result:\n"
	"\t.space 4\n"
	"\t.globl mcseq_statesuccess\n"
"mcseq_statesuccess:\n"
	"\t.space 4\n"
	"\t.globl mcseq_statefailure\n"
"mcseq_statefailure:\n"
	"\t.space 4\n"
	"\t.globl pollcard\n"
"pollcard:\n"
	"\t.space 4\n"
	"\t.globl mcseq_curcard\n"
"mcseq_curcard:\n"
	"\t.space 4\n"
	"\t.globl availentries\n"
"availentries:\n"
	"\t.space 4\n"
	"\t.globl useclusters\n"
"useclusters:\n"
	"\t.space 4\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl mcseq_slotname.90\n"
"mcseq_slotname.90:\n"
	"\t.space 32\n"
	"\t.globl msg.100\n"
"msg.100:\n"
	"\t.space 128\n"
	"\t.globl messageline1.161\n"
"messageline1.161:\n"
	"\t.space 256\n"
	"\t.globl messageline2.162\n"
"messageline2.162:\n"
	"\t.space 256\n"
	"\t.globl mcseq_filename\n"
"mcseq_filename:\n"
	"\t.space 128\n"
	"\t.globl mcseq_pollcards\n"
"mcseq_pollcards:\n"
	"\t.space 32\n"
	"\t.globl mcseq_cards\n"
"mcseq_cards:\n"
	"\t.space 32\n"
	"\t.globl mcseq_free\n"
"mcseq_free:\n"
	"\t.space 32\n"
	"\t.globl mcseq_states\n"
"mcseq_states:\n"
	"\t.space 32\n"
	"\t.globl mi_msgs\n"
"mi_msgs:\n"
	"\t.space 384\n"
	"\t.globl slotnames\n"
"slotnames:\n"
	"\t.space 256\n"
	"\t.popsection\n"
);
#endif
