#include "../../include/mcseq.h" /* TimeSplitters (USA) v2.00, mcseqFront/mcseq.c. */
#include "../../include/mcseq_globals.h"
#include "../../include/mm_files.h"
#include "../../include/front.h"
#include "../../include/sound.h"
#include "../../include/menus.h"
#include "../../include/boss.h"
#include "../../include/game_libc.h"
#include "../../include/joy.h"
#include "../../include/mcseq_layout.h"
#include "../../include/mcard.h"
#include "../../include/signon.h"
#include "../../include/sprintf.h"
#include "../../include/window.h"



#include "../../include/zoombox.h"

/* File-local storage, defined with the rest of the data at the end of the file. */
#ifdef VERSION_US_1_1
static char mcseq_slotname[24];
#else
static char mcseq_slotname[32];
#endif
static char msg[128];
static char messageline1[256];
static char messageline2[256];

#ifdef VERSION_US_1_1
/**
 * Names a memory card slot the way the player knows it, by port number and multitap letter.
 *
 * @behavior Writes the localized slot wording, fixed English on US 1.1, then the port digit from
 *     1. With a multitap of two or more slots on that port it adds a dash and a slot letter from
 *     A.
 * @param card Card index 0 to 7: port in the upper bits, slot in the low two bits. It MUST NOT be
 *     -1.
 * @return The shared `mcseq_slotname` buffer, which the next call overwrites.
 */
char *mcseqSlotMakeName(int card) {
	int slot = card & 3;
	int port = card >> 2;
	int multi = joyMtapGetSlots(port) >= 2;
	mcseq_slotname[17] = port + '1';
	if (!multi) {
		mcseq_slotname[18] = 0;
	} else {
		mcseq_slotname[18] = '-';
		mcseq_slotname[19] = slot + 'A';
		mcseq_slotname[20] = 0;
	}
	return mcseq_slotname;
}
#else
/**
 * Names a memory card slot the way the player knows it, by port number and multitap letter.
 *
 * @behavior Writes the localized slot wording, fixed English on US 1.1, then the port digit from
 *     1. With a multitap of two or more slots on that port it adds a dash and a slot letter from
 *     A.
 * @param card Card index 0 to 7: port in the upper bits, slot in the low two bits. It MUST NOT be
 *     -1.
 * @return The shared `mcseq_slotname` buffer, which the next call overwrites.
 */
char *mcseqSlotMakeName(int card) {
	int slot = card & 3;
	int port = card >> 2;
	int multi = joyMtapGetSlots(port) >= 2;
	int len = strlen(languages[cur_language][1460 / 4]);
	int j;
	j = len + 1;
	sprintf(mcseq_slotname, mcseq_slotfmt, languages[cur_language][1460 / 4]);
	mcseq_slotname[j] = port + '1';
	j = len + 2;
	if (!multi) {
		mcseq_slotname[j] = 0;
	} else {
		mcseq_slotname[j] = '-';
		mcseq_slotname[len + 3] = slot + 'A';
		mcseq_slotname[len + 4] = 0;
	}
	return mcseq_slotname;
}
#endif

/**
 * Provides the full name of the card in use for on screen messages.
 *
 * @behavior Formats the name of `mcseq_curcard` when there is one.
 * @return The shared name buffer, or null when no card is chosen.
 */
char *mcseqSlotGetLongName(void) {
	if (mcseq_curcard == -1) {
		return 0;
	}
	return mcseqSlotMakeName(mcseq_curcard);
}

/**
 * Provides the card name for text that already supplies the slot wording itself.
 *
 * @behavior Formats the name of the current card and skips the leading localized wording.
 * @return A pointer into the shared name buffer. On US 1.1 it is the full name.
 * @hazard No current card is not checked. Callers MUST NOT call this while `mcseq_curcard` is -1.
 */
char *mcseqSlotGetShortName(void) {
#ifdef VERSION_US_1_1
	return mcseqSlotMakeName(mcseq_curcard);
#else
	int skip = strlen(languages[cur_language][1460 / 4]) + 1;
	return mcseqSlotMakeName(mcseq_curcard) + skip;
#endif
}














#include "../../include/misc.h"

#ifdef VERSION_US_1_1
/** Question asked about an unformatted card. It takes the full card name. */
static const char cardText[] = "MEMORY CARD (PS2) in\n%s is unformatted.\nDo you want to format ?";
/** Button legend under the format question. */
static const char formatChoice[] = "^1 Yes   ^3 No";
#else
/** Layout of the question about an unformatted card: the card name between three localized parts. */
static const char cardText[] = "%s\n%s %s\n%s";
#endif
/** Path of the options file. A save to it takes the options icon and the sign on file size. */
static const char optionPath[32] =
#ifdef VERSION_EU
	"/BESLES-50078-TS1-OPT";
#else
	"/BASLUS-20090-TS1-OPT";
#endif

/**
 * Parks the sequencer until the card command that was just started reports back.
 *
 * @behavior Stores the two follow up states and sets the state to 0, which polls `mcardGetResult`.
 * @param success State to enter when the command succeeds.
 * @param failure State to enter for any error result.
 */
static inline void mcseqAwait(int success, int failure)
{
	mcseq_statesuccess = success;
	mcseq_statefailure = failure;
	mcseq_state = 0;
}


/**
 * Drives a memory card load or save one step per call, from finding a card to moving the data.
 *
 * @behavior Runs the `mcseq_state` machine: scan the cards, choose one, offer to format it, create
 *     the save folder if there is room, then read or write the file. It starts the `mcard`
 *     commands, reads `mcseq_controller` at the format prompt, and sets `mcseq_result` on failure
 *     or success. States 23 and 24 recheck the chosen card about once a second.
 * @return The `user` tag once finished (states 1 and 2), 0 at a message, 3 or 5 to 8 from a card
 *     recheck, and -1 otherwise.
 * @note Result 6 means a load found an unformatted card and 7 means there is not enough free
 *     space. A recheck returns 5 for an unchanged card, 6 for a newly seen one, 7 for unformatted,
 *     8 otherwise and 3 when it fails.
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
		strcpy(msg, vafmt((char *)cardText, mcseqSlotGetLongName()));
		mcseq_msg = msg;
		mcseq_msg2 = formatChoice;
#else
		strcpy(msg, vafmt((char *)cardText, languages[cur_language][366], mcseqSlotGetLongName(),
			languages[cur_language][367], languages[cur_language][368]));
		mcseq_msg = msg;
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

/**
 * Sizes the memory card window to the current screen.
 *
 * @behavior Sets zoom box 0, without animation, to the screen inset by an eighth of its width and
 *     a quarter of its height.
 */
void mcseqWindowSet(void) {
	int rect[4];
	int dx = ((McseqWindow *)&window)->w / 8;
	int dy = ((McseqWindow *)&window)->h / 4;
	rect[0] = dx;
	rect[1] = dy;
	rect[2] = ((McseqWindow *)&window)->x1 - dx;
	rect[3] = ((McseqWindow *)&window)->y1 - dy;
	zoomboxSet(0, rect, 10368);
}

/**
 * Rectangle prefix of a menu box, as the memory card window reads it.
 *
 * @behavior `mcseq_pageDraw` takes `y` and `h` of the focused box to place the highlight bar.
 */
typedef struct {
	/** `x`, `y`: top left corner relative to the window. `w`, `h`: size. All are in pixels. */
	unsigned short x, y, w, h;
} McBox;
/**
 * Head of the page record, as the memory card painter reads it.
 *
 * @behavior `mcseq_pageDraw` reads the focused box id to decide which row to highlight.
 */
typedef struct {
	/** Page definition of the window. This painter does not read it. */
	void *def;
	/** Id of the focused box, or 0 when nothing is focused. */
	unsigned short curbox;
} McPage;

#include "../../include/dl.h"

#include "../../include/text.h"
#include "../../include/gui.h"
/**
 * Paints the memory card window beneath its menu rows.
 *
 * @behavior Sets a full screen window and clip and draws zoom box 0. At a message it centers the
 *     one or two message texts in the box. Otherwise it draws a flashing bar behind the focused
 *     row and records it as highlighted.
 * @param pagev The `Page` of the window.
 * @note The full screen window and clip are left set.
 */
void mcseq_pageDraw(void *pagev)
{
	McPage *page = pagev;
#ifdef VERSION_EU
	windowSet(0, 0, 639, 255);
#else
	windowSet(0, 0, 639, 223);
#endif
	dlSetClip(((McseqWindow *)&window)->x0, ((McseqWindow *)&window)->y0, ((McseqWindow *)&window)->x1, ((McseqWindow *)&window)->y1);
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
				r[1] = ((McseqWindow *)&window)->y0 + b->y + 1;
				r[2] = r[0] + zoomboxes[0].w - 4;
				r[3] = ((McseqWindow *)&window)->y0 + b->y + b->h - 1;
				dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
			}
		}
		menuitemHighlight(page);
	}
}
/**
 * Storage of one menu box, used by the memory card page only as a stride.
 *
 * @behavior `mcseq_pageTick` passes each element to `stdMenuitemmake`, which fills it, and
 *     counts the elements used.
 */
typedef struct {
	/** The 24 bytes of one menu box. This unit does not read them. */
	int words[6];
} McMenuBox;

/**
 * Page record of the memory card window, as its tick rewrites it.
 *
 * @behavior `mcseq_pageTick` moves the focus through `current`, rebuilds `boxes` and stores
 *     their number in `count`.
 */
typedef struct {
	/** Page definition of the window. This tick does not read it. */
	void *def;
	/**
	 * Id of the focused box. In the card chooser it is 1 based, and busy states store 666 so that
	 * no row has focus.
	 */
	unsigned short current;
	/** Box array that the tick fills from the start on every call. */
	McMenuBox *boxes;
	/** Number of boxes filled by the last tick. */
	int count;
} McMenuPage;




#ifdef VERSION_US_1_1
/** Chooser prompt when no card is in but another choice is offered. */
static const char mcseqNoCard[] = "No MEMORY CARD (PS2) inserted";
/** Chooser prompt when there is nothing to choose. */
static const char insertCard[] = "No MEMORY CARD (PS2) inserted\nPlease insert MEMORY CARD (PS2)";
/** Chooser prompt when at least one card is listed. */
static const char selectCard[] = "Select MEMORY CARD (PS2)";
/** Chooser button legend when there is something to accept. */
static const char acceptCard[] = "^2 Accept   ^3 Cancel";
/** Chooser button legend when there is nothing to accept. */
static const char cancelCard[] = "^3 Cancel";
/** Message left behind when the player backs out of the chooser. */
static const char cardCancelled[] = "Operation cancelled";
/** Busy title while a card is formatted. */
static const char cardFormatting[] = "Formatting";
/** Busy line of the card window. */
static const char cardWaiting[] = "Please Wait...";
/** Warning line of the busy card window. */
static const char cardWarning[] = "DO NOT REMOVE MEMORY CARD!";
#define MC_TEXT(id, label) label
#else
#define MC_TEXT(id, label) languages[cur_language][id]
#endif

/**
 * Advances the card sequencer and rebuilds the window rows that describe its state.
 *
 * @behavior Calls `mcseqTick` and lays out rows for the state: a card chooser, or a title with
 *     wait and do not remove warnings. In the chooser up and down move, Cross picks a card or
 *     extra option and Triangle cancels with result 8. At a message it records the enabled buttons
 *     in `mcseq_msgflags` and swallows the pad input.
 * @param pagev The `Page` of the window. Its boxes and count are rewritten.
 * @note Picking an extra option finishes with result 9 and no current card.
 */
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
		item->labels[0] = (int)mcseq_title;
		((unsigned short *)item)[5] |= 0x100;
		stdMenuitemmake(box++, pos, item);
		pos[1] += 15;
		if (!total)
			pos[1] += 20;
		*++item = mi_msg;
		item->labels[0] = (int)(n ? MC_TEXT(471, selectCard) :
			mcseq_extras ? MC_TEXT(470, mcseqNoCard) : MC_TEXT(477, insertCard));
		stdMenuitemmake(box++, pos, item);
		pos[1] += 20;
		for (i = 0; i < total; i++) {
			*++item = mi_card;
			if (i < n) {
				strcpy(slotnames[i], mcseqSlotMakeName(cards[i]));
				item->labels[0] = (int)slotnames[i];
			} else {
				item->labels[0] = mcseq_extra[i - n];
			}
			((unsigned short *)item)[4] = i + 1;
			stdMenuitemmake(box++, pos, item);
			pos[1] += 10;
		}
		pos[1] = zoomboxes[0].y + zoomboxes[0].h - 30;
		*++item = mi_msg;
		item->labels[0] = (int)(total ? MC_TEXT(370, acceptCard) : MC_TEXT(371, cancelCard));
		stdMenuitemmake(box++, pos, item);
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
			if (w > zoomboxes[0].w && w < ((McseqWindow *)&window)->w) {
				zoomboxes[0].x -= (w - zoomboxes[0].w) / 2;
				zoomboxes[0].w = w;
			}
		}
#endif
		break;
	case 0: case 1: case 2: case 4: case 5: case 9:
	default:
		pos[0] = 0;
		pos[1] = zoomboxes[0].y + 10;
		*item = mi_msg;
		if (mcseq_flags & 16)
			item->labels[0] = (int)mcseq_title;
		else if (mcseq_flags & 8)
			item->labels[0] = (int)MC_TEXT(476, cardFormatting);
		else
			item->labels[0] = (int)mcseq_titleact;
		((unsigned short *)item)[5] |= 0x100;
		stdMenuitemmake(box++, pos, item);
		item++;
		pos[1] = zoomboxes[0].y + 45;
		*item = mi_msg;
		item->labels[0] = (int)MC_TEXT(373, cardWaiting);
		stdMenuitemmake(box++, pos, item);
		item++;
		*item = mi_msg;
		item->labels[0] = (int)MC_TEXT(478, cardWarning);
		pos[1] = zoomboxes[0].y + zoomboxes[0].h - 30;
		stdMenuitemmake(box++, pos, item);
		page->current = 666;
	}
	page->count = box - page->boxes;
}
#undef MC_TEXT

/**
 * Brings up the memory card window.
 *
 * @behavior Sizes zoom box 0 and marks the window open. It does not add the page itself.
 */
void mcseqWindowOpen(void) {
	mcseqWindowSet();
	*(unsigned char *)&mcseq_windowopened = 1;
}

/**
 * Takes the memory card window off the screen when an operation is done.
 *
 * @behavior If the window is marked open, drops the top page of `front` and clears the mark.
 *     Otherwise it does nothing.
 * @invariant `front` MUST be the player that opened the window, with the card page on top.
 */
void mcseqWindowClose(void) {
	if (*(unsigned char *)&mcseq_windowopened) {
		((McseqFrontDef *)front)->numpages--;
	}
	*(unsigned char *)&mcseq_windowopened = 0;
}

/**
 * Reports the space the last save check asked for, for the card full message.
 *
 * @behavior Returns `useclusters`. It has no side effects.
 * @return Required space in KB clusters.
 */
int mcseqGetRequiredSpace(void) {
	return useclusters;
}

/**
 * Tells why the last card operation ended.
 *
 * @behavior Returns `mcseq_result`. It has no side effects.
 * @return 1 success, 2 to 5 the card layer errors, 6 unformatted card, 7 not enough space, 8
 *     cancelled, 9 extra option chosen.
 */
int mcseqGetResult(void) {
	return mcseq_result;
}

/**
 * Lets a menu poll whether a card operation or message is finished.
 *
 * @behavior Reports the finished tag, the answer to a message, or during a recheck steps the
 *     sequencer through `mcseqTick`.
 * @return The `user` tag when finished. At a message 1 Circle, 2 Cross, 3 Triangle, 4 Square or 0.
 *     The `mcseqTick` value while rechecking, else -1.
 */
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

/**
 * Starts reading a file from a memory card, letting the player pick the card.
 *
 * @behavior Stores the request, clears the extra options and controller, and restarts the
 *     sequencer at the card scan. With a title it also opens the card window as a new page unless
 *     one is open.
 * @param user Tag from 1 up that `mcseqGetState` returns when the load is finished.
 * @param title Window title, or null to leave the window and titles alone.
 * @param activeTitle Title while transferring, or null to reuse `title`.
 * @param filename Card path of the file. It is copied.
 * @param buffer Destination of `length` bytes. It MUST stay valid until finished.
 * @param length Number of bytes to read.
 * @param seek Offset in the file in bytes.
 * @invariant The sequencer advances only while the window page ticks or a caller calls
 *     `mcseqTick`.
 */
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
			frontPageSet(((McseqFrontDef *)front)->numpages, &mcseq_page);
		}
	}
}

/**
 * Starts writing a file to a memory card, creating the save folder first when needed.
 *
 * @behavior Does the same setup as `mcseqLoad` but for writing. The card is modified as the
 *     sequencer runs.
 * @param user Tag from 1 up that `mcseqGetState` returns when the save is finished.
 * @param title Window title, or null to leave the window and titles alone.
 * @param activeTitle Title while transferring, or null to reuse `title`.
 * @param filename Card path of the file. It is copied.
 * @param buffer Data of `length` bytes. It MUST stay valid until finished.
 * @param length Number of bytes to write.
 * @param seek Offset in the file in bytes.
 */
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
			frontPageSet(((McseqFrontDef *)front)->numpages, &mcseq_page);
		}
	}
}

/**
 * Gives one player's pad control of the card prompts.
 *
 * @behavior Sets `mcseq_controller`.
 * @param c Player index. Call this after `mcseqLoad` or `mcseqSave`, which reset it to 0.
 */
void mcseqController(int c) {
	mcseq_controller = c;
}

/**
 * Adds a choice to the card chooser that is not a card, such as skipping.
 *
 * @behavior Appends the label to `mcseq_extra` and counts it.
 * @param opt Address of the label text. Call this after `mcseqLoad` or `mcseqSave`, which clear
 *     the options.
 * @hazard Nothing checks the count. On US 2.0 the storage holds one entry, so a second overwrites
 *     `mcseq_controller`.
 */
void mcseqAddOption(int opt) {
	mcseq_extra[mcseq_extras++] = opt;
}

/**
 * Starts watching the chosen card so a menu notices when it is swapped or removed.
 *
 * @behavior Clears the poll count and, with a current card, puts the sequencer in the recheck
 *     state with the first check due at once. Without one it marks the poll as done.
 */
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

/**
 * Says whether the first card recheck has completed.
 *
 * @behavior Returns `mcseq_pollcount`. It has no side effects.
 * @return 0 until a recheck finished after `mcseqPollLoop`, then 1.
 */
int mcseqPollCount(void) {
	return mcseq_pollcount;
}

/**
 * Forgets what is known about the cards so the next operation looks again.
 *
 * @behavior Marks all 8 cards as needing a check, clears the current card and the flags that say
 *     its save folder was verified.
 */
void mcseqUnvalidateCards(void) {
	int i;
	for (i = 0; i < 8; i++) {
		mcseq_cards[i] = 1;
	}
	mcseq_curcard = -1;
	mcseq_flags &= ~6U;
}

/**
 * Reports which card the last operation used.
 *
 * @behavior Returns `mcseq_curcard`. It has no side effects.
 * @return Card index 0 to 7, or -1 for none.
 */
int mcseqGetCurCard(void) {
	return mcseq_curcard;
}

/**
 * Preselects a card so the next operation skips the chooser.
 *
 * @behavior Makes the card current, marks it for a fresh check and clears the verified folder
 *     flags.
 * @param card Card index 0 to 7. It MUST NOT be -1.
 */
void mcseqSetCurCard(int card) {
	mcseq_cards[card] = 1;
	mcseq_flags &= ~6U;
	mcseq_curcard = card;
}

/**
 * Counts the usable cards, to decide whether offering another choice makes sense.
 *
 * @behavior Counts cards last seen as PS2 memory cards, formatted or not. It has no side effects.
 * @return Number of such cards, 0 to 8.
 */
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

/**
 * Prepares the sequencer once at program start.
 *
 * @behavior Forgets all cards, marks the window closed and clears the controller and extra
 *     options.
 */
void mcseqMake(void) {
	mcseqUnvalidateCards();
	*(unsigned char *)&mcseq_windowopened = 0;
	mcseq_controller = 0;
	mcseq_extras = 0;
}

/**
 * Turns the card window into a message box that waits for a button.
 *
 * @behavior Copies up to 255 characters of each line, points the message texts at the copies and
 *     enters the message state, which `mcseqGetState` reports.
 * @param flags Accepted buttons: 1 Circle, 2 Cross, 4 Triangle, 8 Square.
 * @param line1 First text, or null to keep the previous one.
 * @param line2 Second text, or null to keep the previous one.
 * @invariant The card window SHOULD be open, or the message is not shown and no button is read.
 */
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

#ifndef VERSION_US_1_1
#define MESSAGE_LINE(index) languages[cur_language][index]
#endif

/**
 * Supplies the standard wording for a card outcome.
 *
 * @behavior Picks the text and fills in the current card name and required space where the message
 *     needs them. Text is localized except on US 1.1.
 * @param message 0 no card, 1 no card in slot, 2 unformatted, 3 load failed, 4 loaded, 5 or 6 save
 *     failed, 7 saved, 8 delete failed, 9 deleted, 10 corrupt sign ons, 11 no space for sign ons,
 *     12 no space for maps. Anything else gives a general failure.
 * @return The message. Formatted messages share the `vafmt` buffer.
 */
char *mcseqGetMsg(int message) {
	switch (message) {
#ifdef VERSION_US_1_1
	case 0: return "No MEMORY CARD (PS2) inserted.";
	case 1: return vafmt("No MEMORY CARD (PS2) inserted\ninto %s.", mcseqSlotGetLongName());
	case 2: return vafmt("MEMORY CARD (PS2) in\n%s\nis unformatted.\n", mcseqSlotGetLongName());
	case 3: return "Load failed.";
	case 4: return "Load completed.";
	case 5: return "Save failed.";
	case 6: return "Save failed.\n\n`^2 Ok   ^3 Back";
	case 7: return "Save completed.";
	case 8: return "Delete failed.";
	case 9: return "Delete completed.";
	case 10: return vafmt("TimeSplitters Sign Ons on\nMEMORY CARD (PS2) in\n%s\nmay be corrupted.\nWould you like to overwrite ?", mcseqSlotGetLongName());
	case 11: return vafmt("Insufficient free space on\nMEMORY CARD (PS2) in\n%s.\nTimeSplitters Sign Ons require %d KB of\nfree space on the MEMORY CARD (PS2).", mcseqSlotGetLongName(), mcseqGetRequiredSpace());
	case 12: return vafmt("Insufficient free space on\nMEMORY CARD (PS2) in\n%s.\nTimeSplitters Maps require %d KB of\nfree space on the MEMORY CARD (PS2).\n`^2 OK", mcseqSlotGetLongName(), mcseqGetRequiredSpace());
	default: return "Operation failed.";
#else
	case 0: return MESSAGE_LINE(374);
	case 1: return vafmt("%s\n%s %s.", MESSAGE_LINE(375), MESSAGE_LINE(376), mcseqSlotGetLongName());
	case 2: return vafmt("%s\n%s\n%s\n", MESSAGE_LINE(377), mcseqSlotGetLongName(), MESSAGE_LINE(378));
	case 3: return MESSAGE_LINE(379);
	case 4: return MESSAGE_LINE(380);
	case 5: return MESSAGE_LINE(381);
	case 6: return vafmt(messagePair, MESSAGE_LINE(382), MESSAGE_LINE(383));
	case 7: return MESSAGE_LINE(384);
	case 8: return MESSAGE_LINE(385);
	case 9: return MESSAGE_LINE(386);
	case 10:
		return vafmt("%s\n%s\n%s\n%s\n%s", MESSAGE_LINE(387), MESSAGE_LINE(388),
			mcseqSlotGetLongName(), MESSAGE_LINE(389), MESSAGE_LINE(390));
	case 11:
		return vafmt("%s\n%s\n%s.\n%s %d %s\n%s", MESSAGE_LINE(391), MESSAGE_LINE(392),
			mcseqSlotGetLongName(), MESSAGE_LINE(393), mcseqGetRequiredSpace(),
			MESSAGE_LINE(394), MESSAGE_LINE(395));
	case 12: {
		char *slot = mcseqSlotGetLongName();
		int space = mcseqGetRequiredSpace();
		return vafmt("%s\n%s\n%s.\n%s %d %s\n%s\n%s", MESSAGE_LINE(396), MESSAGE_LINE(397),
			slot, MESSAGE_LINE(398), space, MESSAGE_LINE(399), MESSAGE_LINE(400), MESSAGE_LINE(401));
	}
	default: return MESSAGE_LINE(402);
#endif
	}
}

/** State of the card sequencer that mcseqTick runs. It starts finished. */
int mcseq_state = 1;
#ifndef VERSION_US_1_1
/** Layout of a card name: the localized slot wording and room for the port and slot. */
char mcseq_slotfmt[] = "%s ???";
#endif
/** Root folder of a card, asked for its free directory entries. */
char cardRoot[] = "/";
#ifndef VERSION_US_1_1
/** Layout of a message made of two localized paragraphs. */
char messagePair[] = "%s\n\n%s";
#endif
/** Progress bits of the sequencer: folder verified (2, 4), formatting (8) and scanning (16). */
int mcseq_flags = 0;
/** Accepted buttons of the current message in the low nibble and pressed ones in the high nibble. */
int mcseq_msgflags = 0;

/** Colour of each card slot name. */
unsigned int mcseq_slotcolours[10] __attribute__((section(".data"))) = {
	0x0a0a2080, 0x002a2a80, 0x180a2080, 0x2a0a0a80,
	0x180a2080, 0x0a0a2080, 0x002a2a80, 0x2d002a80,
	0x20202040, 0x00000000
};
#ifdef VERSION_US_1_1
/** Name of the card last asked for. mcseqSlotMakeName fills in the port and slot over the marks. */
static char mcseq_slotname[24] __attribute__((section(".data"))) = "MEMORY CARD slot ???";
#endif
/** Template of a text row of the card window. */
MenuItem mi_msg __attribute__((section(".data"))) = { { 0, 0, 0x00100000, 0, 0, 0, 0, 0 } };
/** Template of a selectable row of the card chooser. */
MenuItem mi_card __attribute__((section(".data"))) = { { 0, 0, 0x00100000, 0, 0, 0, 0, 0 } };
/** The card window page: its tick and its painter. */
McseqPageDef mcseq_page __attribute__((section(".data"))) = { mcseq_pageTick, mcseq_pageDraw, 0, 0 };

/** Nonzero while the card window is a page of `front`. */
int mcseq_windowopened __attribute__((section(".sbss"))) = 0;
/** Window title while cards are chosen. */
char *mcseq_title __attribute__((section(".sbss"))) = 0;
/** Window title while data moves. */
char *mcseq_titleact __attribute__((section(".sbss"))) = 0;
/** First text of the current message. */
char *mcseq_msg __attribute__((section(".sbss"))) = 0;
/** Second text of the current message. */
char *mcseq_msg2 __attribute__((section(".sbss"))) = 0;
/** Set once a card recheck has completed. */
int mcseq_pollcount __attribute__((section(".sbss"))) = 0;
/** Ticks since the last card recheck, or polls made while the chooser is up. */
int pollcounter __attribute__((section(".sbss"))) = 0;
/** Number of choices offered besides the cards. */
int mcseq_extras __attribute__((section(".sbss"))) = 0;
/** Label addresses of the choices offered besides the cards. */
int mcseq_extra[1] __attribute__((section(".sbss"))) = { 0 };
/** Player whose pad answers the card prompts. */
int mcseq_controller __attribute__((section(".sbss"))) = 0;
/** Tag the caller gets back when the operation is finished. */
int mcseq_user __attribute__((section(".sbss"))) = 0;
/** Requested operation: 0 load, 1 save. */
int mcseq_action __attribute__((section(".sbss"))) = 0;
/** Data to save, or destination of a load. */
void *mcseq_buffer __attribute__((section(".sbss"))) = 0;
/** Number of bytes to move. */
int mcseq_length __attribute__((section(".sbss"))) = 0;
/** Offset in the file, in bytes. */
int mcseq_seek __attribute__((section(".sbss"))) = 0;
/** Nonzero when the file being saved already exists. */
int mcseq_overwrite __attribute__((section(".sbss"))) = 0;
/** Outcome of the last card command or operation. */
int mcseq_result __attribute__((section(".sbss"))) = 0;
/** State that follows a successful card command. */
int mcseq_statesuccess __attribute__((section(".sbss"))) = 0;
/** State that follows a failed card command. */
int mcseq_statefailure __attribute__((section(".sbss"))) = 0;
/** Card checked last by the chooser. */
int pollcard __attribute__((section(".sbss"))) = 0;
/** Card in use, 0 to 7, or -1 for none. */
int mcseq_curcard __attribute__((section(".sbss"))) = 0;
/** Free directory entries of the card. */
int availentries __attribute__((section(".sbss"))) = 0;
/** Clusters the pending save or load needs. */
int useclusters __attribute__((section(".sbss"))) = 0;

#ifndef VERSION_US_1_1
/** Name of the card last asked for. */
static char mcseq_slotname[32] __attribute__((section(".bss"))) = { 0 };
#endif
/** Copy of the format question. */
static char msg[128] __attribute__((section(".bss"))) = { 0 };
/** Copy of the first text given to mcseqMessage. */
static char messageline1[256] __attribute__((section(".bss"))) = { 0 };
/** Copy of the second text given to mcseqMessage. */
static char messageline2[256] __attribute__((section(".bss"))) = { 0 };
/** Card path of the file. */
char mcseq_filename[128] __attribute__((section(".bss"))) = { 0 };
/** Cards to check in the chooser poll, one at a time. */
int mcseq_pollcards[8] __attribute__((section(".bss"))) = { 0 };
/** What is known about each card. */
int mcseq_cards[8] __attribute__((section(".bss"))) = { 0 };
/** Free space of each card in clusters. */
int mcseq_free[8] __attribute__((section(".bss"))) = { 0 };
/** State the card layer reports for each card. */
int mcseq_states[8] __attribute__((section(".bss"))) = { 0 };
/** Working rows of the card window. */
MenuItem mi_msgs[12] __attribute__((section(".bss"))) = { { { 0 } } };
#ifdef VERSION_US_1_1
/** Card names listed by the chooser. */
char slotnames[8][21] __attribute__((section(".bss"))) = { { 0 } };
#else
/** Card names listed by the chooser. */
char slotnames[8][32] __attribute__((section(".bss"))) = { { 0 } };
#endif
