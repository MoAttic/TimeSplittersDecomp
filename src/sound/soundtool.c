#include "../../include/soundtool.h" /* TimeSplitters (USA) v2.00, sound/soundtool.c. */
#include "../../include/types.h"
#include "../../include/dl.h"







/**
 * Header of a scrolling list in a sound tool menu; its items follow it in memory.
 * @behavior menutick scrolls it for the player in focus and records the item selected with cross.
 */
typedef struct {
    /** Number of items in the list. */
    u16 w;
    /** Number of rows visible at once. */
    u16 h;
    /** Horizontal position of the list. */
    u16 x;
    /** Vertical position of the list. */
    u16 y;
    /** Bit 0 lets cross select an item. */
    u16 flags;
    /** Id of the item last selected with cross. */
    u16 id;
    /** Index of the first visible item, one byte per player. */
    u8 cur[4];
} MenuBox;






#include "../../include/soundtool_layout.h"



static char s_st_nums[16][4] __attribute__((section(".bss")));
u16 pitches[576] __attribute__((section(".bss")));
char msgbox_msg[1048] __attribute__((section(".bss")));
int (*msgbox_func)(void) __attribute__((section(".sbss")));
int msgbox_colour __attribute__((section(".sbss")));
#ifndef VERSION_US_1_1
int msgbox_colour2 __attribute__((section(".sbss")));
#endif

void *malloc(int size);
void free(void *ptr);
int sprintf(char *s, const char *fmt, ...);
int strlen(const char *s);
int fileSize(const char *name);
void fileCopy(const char *src, const char *dst);
void fileSave(const char *name, void *buf, int len);
double pow(double x, double y);
int dlSetBlend(int mode);
int joyNewBut(int pad);
int soundStart(int s, int flag);
SoundtoolMenuItem *menuitem(SoundtoolMenu *m, int id);
MenuBox *isinlist(SoundtoolMenu *m, int id);
void menuitemSelect(SoundtoolMenu *m, int id);
void gvSetValue(SoundtoolGvVal *gv, int val);
void frontPageSet(int idx, SoundtoolPageDef *p);
void calcPitches(void);
void zoomboxInit(int idx, int *coords, int flags);
void zoomboxGfx(int idx);
void zoomboxTick(int idx);
void textPrint(int *x, int *y, const char *s, u32 col);
void textSize(int *w, int *h, const char *s);
int textWidth(const char *s);
char *vafmt(const char *fmt, ...);
SoundtoolFrontBox *frontGetBox(SoundtoolPageInfo *p, int id);
void makebox(void *box, short x, short y, short w, short h, int col, int flag, void *fn);
int stdMenumake(void *boxes, SoundtoolMenu *m);

static void menutick(SoundtoolPageInfo *page, SoundtoolMenu *m);
void pagedrawbg(SoundtoolPageInfo *page, char *title);
void soundselectPageDraw(SoundtoolPageInfo *page);
void soundselectPageTick(SoundtoolPageInfo *page);
static void messagePageDraw(void);
static int defaultmessagetick(void);
static void messagePageTick(void);
void startMessage(char *msg, u32 col, int (*fn)(void));
void envelopeDraw(SoundtoolFrontBox *box);
void adsrvalueDraw(SoundtoolFrontBox *box);
void mainPageDraw(SoundtoolPageInfo *page);
static void mainPageTick(SoundtoolPageInfo *page);


#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/sound/soundtool.c.0/data.s\"");
__asm__("\t.pushsection .rodata,\"a\",@progbits\n_st_rodata_start:\n\t.popsection\n.include \"asm/data/sound/soundtool.c.0/rodata.0000_3438.s\"");
__asm__(".include \"asm/data/sound/soundtool.c.0/sdata.0000_0008.s\"");

/* "Sound:" sits 0x58 past first_sound in this version's sdata. */
#define st_s_sound (st_first_sound_area + 0x58)
#else

int envmax[6] __attribute__((section(".data"))) = {
    0x7f, 0x7f, 0x7f, 0x0f, 0x7f, 0
};

float lindectable[128] __attribute__((section(".data"))) = {
    3.9999998989515007e-05f, 4.999999873689376e-05f, 5.999999848427251e-05f, 7.000000186963007e-05f, 9.000000136438757e-05f, 9.999999747378752e-05f, 0.00011999999696854502f, 0.0001500000071246177f, 0.00018000000272877514f, 0.0002099999983329326f, 0.00023999999393709004f, 0.0002899999963119626f, 0.0003600000054575503f, 0.00041000000783242285f, 0.0004799999878741801f, 0.0005799999926239252f, 0.0007300000288523734f, 0.0008299999753944576f, 0.0009699999936856329f, 0.0012000000569969416f, 0.001500000013038516f, 0.0017000000225380063f, 0.0019000000320374966f, 0.002300000051036477f, 0.002899999963119626f, 0.0032999999821186066f, 0.0038999998942017555f, 0.004600000102072954f, 0.005799999926239252f, 0.006599999964237213f, 0.007699999958276749f, 0.00930000003427267f, 0.012000000104308128f, 0.013000000268220901f, 0.014999999664723873f, 0.01899999938905239f, 0.023000000044703484f, 0.027000000700354576f, 0.03099999949336052f, 0.03700000047683716f, 0.04600000008940697f, 0.05299999937415123f, 0.06199999898672104f, 0.07400000095367432f, 0.09300000220537186f, 0.10999999940395355f, 0.11999999731779099f, 0.15000000596046448f, 0.1899999976158142f, 0.20999999344348907f, 0.25f, 0.30000001192092896f, 0.3700000047683716f, 0.41999998688697815f, 0.5f, 0.5899999737739563f, 0.7400000095367432f, 0.8500000238418579f, 0.9900000095367432f, 1.2000000476837158f, 1.5f, 1.7000000476837158f, 2.0f, 2.4000000953674316f, 3.0f, 3.4000000953674316f, 4.0f, 4.800000190734863f, 5.900000095367432f, 6.800000190734863f, 7.900000095367432f, 9.5f, 12.0f, 14.0f, 16.0f, 19.0f, 24.0f, 27.0f, 32.0f, 38.0f, 48.0f, 54.0f, 63.0f, 76.0f, 95.0f, 109.0f, 127.0f, 152.0f, 190.0f, 218.0f, 254.0f, 304.0f, 380.0f, 436.0f, 508.0f, 608.0f, 760.0f, 872.0f, 1016.0f, 1216.0f, 1520.0f, 1744.0f, 2032.0f, 2432.0f, 3040.0f, 3488.0f, 4064.0f, 4864.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 999999.0f
};

float lininctable[128] __attribute__((section(".data"))) = {
    4.999999873689376e-05f, 5.999999848427251e-05f, 7.000000186963007e-05f, 9.000000136438757e-05f, 9.999999747378752e-05f, 0.00011999999696854502f, 0.0001500000071246177f, 0.00018000000272877514f, 0.0002099999983329326f, 0.00023999999393709004f, 0.0002899999963119626f, 0.0003600000054575503f, 0.00041000000783242285f, 0.0004799999878741801f, 0.0005799999926239252f, 0.0007300000288523734f, 0.0008299999753944576f, 0.0009699999936856329f, 0.0012000000569969416f, 0.001500000013038516f, 0.0017000000225380063f, 0.0019000000320374966f, 0.002300000051036477f, 0.002899999963119626f, 0.0032999999821186066f, 0.0038999998942017555f, 0.004600000102072954f, 0.005799999926239252f, 0.006599999964237213f, 0.007699999958276749f, 0.00930000003427267f, 0.012000000104308128f, 0.013000000268220901f, 0.014999999664723873f, 0.01899999938905239f, 0.023000000044703484f, 0.027000000700354576f, 0.03099999949336052f, 0.03700000047683716f, 0.04600000008940697f, 0.05299999937415123f, 0.06199999898672104f, 0.07400000095367432f, 0.09300000220537186f, 0.10999999940395355f, 0.11999999731779099f, 0.15000000596046448f, 0.1899999976158142f, 0.20999999344348907f, 0.25f, 0.30000001192092896f, 0.3700000047683716f, 0.41999998688697815f, 0.5f, 0.5899999737739563f, 0.7400000095367432f, 0.8500000238418579f, 0.9900000095367432f, 1.2000000476837158f, 1.5f, 1.7000000476837158f, 2.0f, 2.4000000953674316f, 3.0f, 3.4000000953674316f, 4.0f, 4.800000190734863f, 5.900000095367432f, 6.800000190734863f, 7.900000095367432f, 9.5f, 12.0f, 14.0f, 16.0f, 19.0f, 24.0f, 27.0f, 32.0f, 38.0f, 48.0f, 54.0f, 63.0f, 76.0f, 95.0f, 109.0f, 127.0f, 152.0f, 190.0f, 218.0f, 254.0f, 304.0f, 380.0f, 436.0f, 508.0f, 608.0f, 760.0f, 872.0f, 1016.0f, 1216.0f, 1520.0f, 1744.0f, 2032.0f, 2432.0f, 3040.0f, 3488.0f, 4064.0f, 4864.0f, 6080.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 999999.0f
};

float expdectable[128] __attribute__((section(".data"))) = {
    7.000000186963007e-05f, 9.000000136438757e-05f, 0.00011000000085914508f, 0.00014000000373926014f, 0.00018000000272877514f, 0.0002099999983329326f, 0.0002500000118743628f, 0.0003100000030826777f, 0.00039000000106170774f, 0.00044999999227002263f, 0.0005300000193528831f, 0.0006399999838322401f, 0.0008099999977275729f, 0.0009299999801442027f, 0.0010999999940395355f, 0.0013000000035390258f, 0.0015999999595806003f, 0.0019000000320374966f, 0.002199999988079071f, 0.0026000000070780516f, 0.0032999999821186066f, 0.003800000064074993f, 0.004399999976158142f, 0.0052999998442828655f, 0.0066999997943639755f, 0.007600000128149986f, 0.008899999782443047f, 0.010999999940395355f, 0.013000000268220901f, 0.014999999664723873f, 0.017999999225139618f, 0.020999999716877937f, 0.027000000700354576f, 0.03099999949336052f, 0.035999998450279236f, 0.0430000014603138f, 0.05299999937415123f, 0.061000000685453415f, 0.07100000232458115f, 0.0860000029206276f, 0.10999999940395355f, 0.11999999731779099f, 0.14000000059604645f, 0.17000000178813934f, 0.20999999344348907f, 0.23999999463558197f, 0.28999999165534973f, 0.3400000035762787f, 0.4300000071525574f, 0.49000000953674316f, 0.5699999928474426f, 0.6800000071525574f, 0.8600000143051147f, 0.9800000190734863f, 1.100000023841858f, 1.399999976158142f, 1.7000000476837158f, 2.0f, 2.299999952316284f, 2.700000047683716f, 3.4000000953674316f, 3.9000000953674316f, 4.599999904632568f, 5.5f, 6.800000190734863f, 7.800000190734863f, 9.100000381469727f, 11.0f, 14.0f, 16.0f, 18.0f, 22.0f, 27.0f, 31.0f, 36.0f, 44.0f, 55.0f, 63.0f, 73.0f, 88.0f, 109.0f, 125.0f, 146.0f, 175.0f, 219.0f, 250.0f, 292.0f, 350.0f, 438.0f, 500.0f, 584.0f, 700.0f, 876.0f, 1000.0f, 1168.0f, 1400.0f, 1752.0f, 2000.0f, 2336.0f, 2800.0f, 3504.0f, 4000.0f, 4672.0f, 5600.0f, 7008.0f, 8000.0f, 9344.0f, 11200.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 999999.0f
};


/**
 * The sound the editor is working on.
 * @behavior setcursound fills it; the page tick and draw functions read it.
 */
struct {
    /** Sound number, 0 to 1214. */
    int cursound;
    /** The five envelope values inside that sound table entry, edited in place. */
    short *adsr;
} snd __attribute__((section(".sdata"))) = {0, 0};
#endif

/**
 * Builds the sound tool's table of playback pitches.
 *
 * @behavior Fills pitches with 576 values in eighth-semitone steps over six octaves; index 288 is
 *   1877.
 */
void calcPitches(void)
{
	int oct, note, i;
	u16 *p = pitches;
	float f;
	for (oct = -3; oct < 3; oct++) {
		for (note = 0; note < 12; note++) {
			f = oct * 12 + note;
			for (i = 7; i >= 0; i--) {
				*p++ = pow(2.0, f / 12.0f) * 1877.0;
				f += 0.125f;
			}
		}
	}
}

/**
 * Finds the pitch table step that contains a pitch value.
 *
 * @behavior Scans for the index whose value is at most `pitch` and below the next one.
 * @param pitch pitch value
 * @return the matching index 0 to 574, or 288 when none matches
 * @note calcPitches MUST have filled the table.
 */
int getNote(u16 pitch) {
    int i;
    for (i = 0; i < 575; i++) {
        if (pitch >= pitches[i] && pitch < pitches[i + 1]) {
            return i;
        }
    }
    return 288;
}

/**
 * Makes a sound the one being edited in the sound tool.
 *
 * @behavior Stores the number and points snd.adsr at the sound's envelope, so edits change the
 *   live table.
 * @param s sound number, 0 to 1214; not range checked
 */
void setcursound(int s) {
    snd.cursound = s;
    snd.adsr = sounds[s].adsr;
}

/**
 * Exports all sound definitions as C source to the development host.
 *
 * @behavior Formats 1215 entries into a 1 MB heap buffer, copies an existing
 *   host0:sound/sounddata.c to a .bak file, writes the new file and frees the buffer. Does nothing
 *   if the allocation fails.
 * @hazard Writes are not bounded to the buffer size.
 */
void sounddataSave(void)
{
	char bak[1000];
	char *name = "host0:sound/sounddata.c";
	char *buf, *p;
	int i;
	SoundDef *s;
	short *a;
	buf = malloc(0x100000);
	if (!buf) {
		return;
	}
	sprintf(buf, "//THIS FILE CREATED BY IN-GAME TOOL\n\n#include \"common.h\"\n#include \"sound.h\"\n\nsound sounds[NUM_SOUNDS]=\n{\n");
	p = buf + strlen(buf);
	for (i = 0; i < 1215; i++) {
		s = &sounds[i];
		a = s->adsr;
		if (s->flags & 8) {
			sprintf(p, "    {\"%s\",\"%s\", {%d,%d,%d,%d,%d}, %d, %d, %sSOUNDFLAG_LEVEL(%d)},\n", s->name, s->fname, a[0], a[1], a[2], a[3], a[4], s->pitch, s->vol, (s->flags & 0x10) ? "SOUNDFLAG_SPECIAL|" : "", s->flags >> 8);
		} else if (s->flags & 0x10) {
			sprintf(p, "    {\"%s\",\"%s\", {%d,%d,%d,%d,%d}, %d, %d, SOUNDFLAG_SPECIAL},\n", s->name, s->fname, a[0], a[1], a[2], a[3], a[4], s->pitch, s->vol);
		} else if (s->flags & 4) {
			sprintf(p, "    {\"%s\",\"%s\", {%d,%d,%d,%d,%d}, %d, %d, SOUNDFLAG_FRONT},\n", s->name, s->fname, a[0], a[1], a[2], a[3], a[4], s->pitch, s->vol);
		} else if (s->flags & 1) {
			sprintf(p, "    {\"%s\",\"%s\", {%d,%d,%d,%d,%d}, %d, %d, SOUNDFLAG_GUN},\n", s->name, s->fname, a[0], a[1], a[2], a[3], a[4], s->pitch, s->vol);
		} else if (s->flags & 2) {
			sprintf(p, "    {\"%s\",\"%s\", {%d,%d,%d,%d,%d}, %d, %d, SOUNDFLAG_CHR},\n", s->name, s->fname, a[0], a[1], a[2], a[3], a[4], s->pitch, s->vol);
		} else {
			sprintf(p, "    {\"%s\",\"%s\", {%d,%d,%d,%d,%d}, %d, %d, 0},\n", s->name, s->fname, a[0], a[1], a[2], a[3], a[4], s->pitch, s->vol);
		}
		p += strlen(p);
	}
	sprintf(p, "};\n");
	p += strlen(p);
	sprintf(bak, "%s.bak", name);
	if (fileSize(name) > 0) {
		fileCopy(name, bak);
	}
	fileSave(name, buf, p - buf);
	free(buf);
}
#ifdef VERSION_US_1_1
/* The short strings above end this version's first sdata slice, and its rodata resumes after the long ones. */
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/sound/soundtool.c.0/rodata.3658_36d8.s\"\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/sound/soundtool.c.0/sdata.0020_00b0.s\""
);
#endif

/**
 * Handles controller input for a sound tool menu.
 *
 * @behavior Moves the highlight by direction, scrolls list boxes, adjusts value items with left
 *   and right, and on cross selects a list entry, opens a submenu or goes back. Triangle also
 *   closes the page.
 * @param page page whose highlighted item changes; nothing happens when its `cur` is 0
 * @param m menu shown on the page
 */
static void menutick(SoundtoolPageInfo *page, SoundtoolMenu *m) {
    SoundtoolMenuItem *mi;
    MenuBox *box;
    int dir;
    if (!page->cur) return;
    mi = menuitem(m, page->cur);
    if (!mi) return;
    for (dir = 0; dir < 4; dir++) {
        if (front->joyflags & (4 << dir)) {
            u16 *nxt = &mi->up;
            if (nxt[dir]) {
                page->cur = nxt[dir];
                break;
            }
        }
    }
    box = isinlist(m, page->cur);
    if (box) {
        u8 *curs = box->cur;
        SoundtoolMenuItem *items = (SoundtoolMenuItem *)(box + 1);
        int idx = mi - items;
        int diff = idx - curs[*currentplayer];
        if (diff < 2) {
            int nv = idx - 2;
            curs[*currentplayer] = (nv >= 0) ? nv : 0;
        } else if (diff >= box->h - 2) {
            curs[*currentplayer] = (idx - (u8)box->h) + 3;
        }
        if (idx >= box->w - 2) {
            curs[*currentplayer] = (u8)box->w - (u8)box->h;
        }
    }
    if (front->joyflags & 0x30) {
        if (((*(u32 *)&mi->id) & 0x440000) == 0x40000) {
            SoundtoolGvVal *gv = (SoundtoolGvVal *)mi->data;
            int step = front->joyhold;
            if (gv->step & 2) {
                step *= 655;
            }
            step >>= 5;
            if (step) {
                gvSetValue(gv, gv->cur + step);
                return;
            }
        }
    }
    if (!(mi->flags & 0x40) && (joyNewBut(menujoy) & 0x40)) {
        MenuBox *lb = isinlist(m, page->cur);
        if (lb && (lb->flags & 1)) {
            menuitemSelect(m, page->cur);
            lb->id = page->cur;
            return;
        }
    }
    if (!(mi->flags & 0x40) && (joyNewBut(menujoy) & 0x40) && (mi->flags & 1)) {
        if (mi->id == 0x8000) {
            front->numpages--;
            return;
        }
        frontPageSet(front->numpages, (SoundtoolPageDef *)mi->data);
        return;
    }
    if (joyNewBut(menujoy) & 0x10) {
        front->numpages--;
    }
}

int textSelect(int idx);
void frontGetPageSize(SoundtoolPageInfo *page, int *rect);
void textOutline(int x, int y, const char *s, u32 fg, u32 outline);
void menuitemHighlight(SoundtoolPageInfo *page);

/**
 * Draws the frame, title and highlight of a sound tool page.
 *
 * @behavior Draws a bordered background sized to the page and title, the menu highlight and a
 *   flashing bar under the current box.
 * @param page page being drawn
 * @param title title text centred above the page
 */
void pagedrawbg(SoundtoolPageInfo *page, char *title)
{
    int rect[4], w, h;
    int old;
    int left, top, right, bottom, tx, ty;
    SoundtoolFrontBox *box;
    old = textSelect(0);
    frontGetPageSize(page, rect);
    left = rect[0];
    top = rect[1];
    right = rect[2];
    bottom = rect[3];
    textSize(&w, &h, title);
    tx = (left + right - w) >> 1;
    ty = top - h - 4;
    if (tx < left)
        left = tx;
    if (tx + w > right)
        right = tx + w;
    left = window.x0 + left - 6;
    right = window.x0 + right + 6;
    top = window.y0 + top - 2;
    bottom = window.y0 + bottom + 6;
    tx += window.x0;
    ty += window.y0;
    dlFillRectangle(left + 1, ty + 1, right - 1, top - 1, 0x1e0080);
    dlFillRectangle(left + 1, top + 1, right - 1, bottom - 1, 0x1e0080);
    dlFillRectangle(left, ty, right, ty, 0x7f0080);
    dlFillRectangle(left, top, right, top, 0x7f0080);
    dlFillRectangle(left, bottom, right, bottom, 0x7f0080);
    dlFillRectangle(left, ty, left, bottom, 0x7f0080);
    dlFillRectangle(right, ty, right, bottom, 0x7f0080);
    textOutline(tx, ty, title, 0x7f0080, 0xa0080);
    textSelect(old);
    menuitemHighlight(page);
    box = frontGetBox(page, page->cur);
    if (box)
        dlFillRectangle(box->x, box->y + box->h, box->x + box->w,
                        box->y + box->h + 2, ((u32)flashalpha << 24) | 0x7f3f80);
}


#ifndef VERSION_US_1_1
int first_sound __attribute__((section(".sdata"))) = 0;

SoundtoolMenu soundselect_menu __attribute__((section(".data"))) = {
    21, 0x0080, 0x0016, 0, 0
};

SoundtoolPageDef main_page;

SoundtoolMenuItem soundselect_menuitems[21] __attribute__((section(".data"))) = {
    {"Press Left & Right to change page\nPress START to play sound\n", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 30, 0, 0, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 0, 0, 0, 32, 0, 0, 2, 0, 0, 0, 0},
    {0, 44, 30, 1, 0, &main_page, 10, 2, 0, 0, 0, 0},
    {0, 44, 0, 2, 32, &main_page, 1, 3, 0, 0, 0, 0},
    {0, 44, 0, 3, 32, &main_page, 2, 4, 0, 0, 0, 0},
    {0, 44, 0, 4, 32, &main_page, 3, 5, 0, 0, 0, 0},
    {0, 44, 0, 5, 32, &main_page, 4, 6, 0, 0, 0, 0},
    {0, 44, 0, 6, 32, &main_page, 5, 7, 0, 0, 0, 0},
    {0, 44, 0, 7, 32, &main_page, 6, 8, 0, 0, 0, 0},
    {0, 44, 0, 8, 32, &main_page, 7, 9, 0, 0, 0, 0},
    {0, 44, 0, 9, 32, &main_page, 8, 10, 0, 0, 0, 0},
    {0, 44, 0, 10, 32, &main_page, 9, 1, 0, 0, 0, 0},
};

SoundtoolPageDef soundselect_page __attribute__((section(".data"))) = {
    soundselectPageTick, soundselectPageDraw, 1, 0
};

/**
 * Draws the sound selection page.
 *
 * @behavior Sets the blend mode and draws the page frame titled for sound selection.
 * @param page page being drawn
 */
void soundselectPageDraw(SoundtoolPageInfo *page) {
    dlSetBlend(1);
    pagedrawbg(page, "SOUND SELECT");
}
#else
/**
 * Draws the sound selection page.
 *
 * @behavior Sets the blend mode and draws the page frame titled for sound selection.
 * @param page page being drawn
 */
void soundselectPageDraw(SoundtoolPageInfo *page) {
    dlSetBlend(2);
    pagedrawbg(page, (char *)(_st_rodata_start + 0x3698));
}
#endif

/* The "%d" format string has no label of its own: it is the sdata string eight bytes past first_sound. */
#define st_s_num (st_first_sound_area + 8)
/**
 * Runs input and list filling for the sound selection page.
 *
 * @behavior Scrolls in pages of ten, previews with START, picks with cross and closes the page,
 *   then handles the menu and rebuilds the ten visible number and name rows.
 * @param page page being ticked
 * @note first_sound set to 0x80000000 makes the next tick jump to the current sound.
 */
void soundselectPageTick(SoundtoolPageInfo *page)
{
	int i, n;
	if (first_sound == 0x80000000) {
		page->cur = snd.cursound % 10 + 1;
		first_sound = snd.cursound - snd.cursound % 10;
	}
	if ((joyNewBut(0) & 0x800) && page->cur - 1 + first_sound < 1215) {
		soundStart(page->cur - 1 + first_sound, 0);
	}
	if (joyNewBut(0) & 0x8000) {
	up:
		first_sound -= 10;
		if (first_sound < 0) {
			first_sound = 1210;
			page->cur = 6;
		} else if (first_sound + page->cur - 1 >= 1215) {
			page->cur = 6;
		}
	} else if (joyNewBut(0) & 0x2000) {
	down:
		first_sound += 10;
		if (first_sound >= 1215) {
			first_sound = 0;
		} else if (first_sound + page->cur - 1 >= 1215) {
			page->cur = 6;
		}
	} else if (front->joyflags & 8) {
		if (first_sound + 10 < 1215) {
			if (page->cur == 10) {
				front->joyflags &= ~8;
				page->cur = 1;
				goto down;
			}
		} else if (first_sound + page->cur >= 1215) {
			first_sound = 0;
			front->joyflags &= ~8;
			page->cur = 1;
		}
	} else if (front->joyflags & 4) {
		if (page->cur == 1) {
			front->joyflags &= ~4;
			page->cur = 10;
			goto up;
		}
	}
	if ((joyNewBut(0) & 0x40) && page->cur - 1 + first_sound < 1215) {
		setcursound(page->cur - 1 + first_sound);
		front->numpages--;
		return;
	}
	menutick(page, &soundselect_menu);
	for (i = 0; i < 10; i++) {
		n = first_sound + i;
		if (n < 1215) {
			soundselect_menuitems[i + 11].text = sounds[n].name;
			sprintf(s_st_nums[i], st_s_num, n);
			soundselect_menuitems[i + 1].text = s_st_nums[i];
		} else {
			soundselect_menuitems[i + 11].text = 0;
			soundselect_menuitems[i + 1].text = 0;
		}
	}
	page->numboxes = stdMenumake(page->boxes, &soundselect_menu);
}

#ifdef VERSION_US_1_1
#else
SoundtoolPageDef message_page __attribute__((section(".data"))) = {
    (void (*)(SoundtoolPageInfo *))messagePageTick, (void (*)(SoundtoolPageInfo *))messagePageDraw, 0, 0
};
#endif

/**
 * Draws the sound tool's message box.
 *
 * @behavior Draws zoom box 0 and, once its state is 0, prints msgbox_msg inside it.
 */
static void messagePageDraw(void) {
    zoomboxGfx(0);
    if (zoomboxes[0].state == 0) {
        int x = zoomboxes[0].x + 8;
        int y = zoomboxes[0].y + 3;
        textPrint(&x, &y, msgbox_msg, msgbox_colour);
    }
}

/**
 * Checks for the button that dismisses a message box.
 *
 * @behavior Reads newly pressed buttons of pad 0.
 * @return 1 when cross or triangle was just pressed, else 0
 */
static int defaultmessagetick(void) {
    return (joyNewBut(0) & 0x50) != 0;
}


/**
 * Closes the message page once it is dismissed.
 *
 * @behavior Pops the page when msgbox_func returns non-zero or cross or triangle is pressed;
 *   otherwise animates zoom box 0.
 */
static void messagePageTick(void) {
    if ((msgbox_func && msgbox_func()) || defaultmessagetick()) {
        front->numpages--;
    } else {
        zoomboxTick(0);
    }
}

/**
 * Pushes a message box page over the sound tool.
 *
 * @behavior Copies the text to msgbox_msg, stores color and wait function, sizes and starts zoom
 *   box 0 at the window centre and pushes the message page.
 * @param msg NUL terminated text; only the first 1023 characters are kept
 * @param col packed text color
 * @param fn called every tick, non-zero closes the box; null to wait for a button only
 * @hazard The box is measured from `msg` itself, not from the truncated copy.
 */
void startMessage(char *msg, u32 col, int (*fn)(void)) {
    unsigned char *s = (unsigned char *)msg;
    int i = 0;
    int w, h;
    int box[4];
    int x, y;
    while (s[i] && i < 1023) {
        msgbox_msg[i] = s[i];
        i++;
    }
    msgbox_func = fn;
    msgbox_colour = col;
    msgbox_msg[i] = 0;
    textSize(&w, &h, msg);
    x = window.xc - (w / 2);
    y = window.yc - (h / 2);
    box[0] = x;
    box[1] = y;
    box[2] = x + w + 16;
    box[3] = y + h + 6;
    zoomboxInit(0, box, 10368);
    frontPageSet(front->numpages, &message_page);
}

#ifndef VERSION_US_1_1
DispVal disp_vol __attribute__((section(".data"))) = {
    100, 0x485, 0, 0
};

SoundtoolGvVal gv_volume __attribute__((section(".data"))) = {
    0, 0, 100, 1, &disp_vol, 0, 0, 0, 0, 0
};

SoundtoolMenu main_menu __attribute__((section(".data"))) = {
    12, 0x0040, 0x002c, 0, 0
};

SoundtoolMenuItem i0000[12] __attribute__((section(".data"))) = {
    {st_s_sound, 0, 0, 1, 128, 0, 0, 0, 0, 0, 0, 0},
    {0, 96, 0, 2, 1, &soundselect_page, 0, 5, 0, 0, 0, 0},
    {"(L1/R1: prev/next, START: play)", 96, 0, 3, 32, 0, 0, 0, 0, 0, 0, 0},
    {"Envelope:", 0, 0, 4, 160, 0, 0, 0, 0, 0, 0, 0},
    {st_s_ar, 10, 30, 5, 32, 0, 2, 6, 0, 0, 0, 0},
    {st_s_dr, 10, 0, 6, 32, 0, 5, 7, 0, 0, 0, 0},
    {st_s_sr, 10, 0, 7, 32, 0, 6, 8, 0, 0, 0, 0},
    {st_s_sl, 10, 0, 8, 32, 0, 7, 9, 0, 0, 0, 0},
    {st_s_rr, 10, 0, 9, 32, 0, 8, 10, 0, 0, 0, 0},
    {st_s_pitch, 0, 0, 10, 160, 0, 9, 11, 0, 0, 0, 0},
    {st_s_vol, 0, 0, 11, 164, &gv_volume, 10, 12, 0, 0, 0, 0},
    {st_s_save, 0, 0, 12, 32, 0, 11, 0, 0, 0, 0, 0},
};

SoundtoolPageDef main_page __attribute__((section(".data"))) = {
    mainPageTick, mainPageDraw, 2, 0
};
#endif


/**
 * Draws the envelope panel with the current sustain level line.
 *
 * @behavior Fills and outlines the box and draws one horizontal line at the height of the sustain
 *   level out of 15. No attack, decay or release curve is drawn.
 * @param box screen rectangle to fill
 */
void envelopeDraw(SoundtoolFrontBox *box)
{
    int width = box->w;
    int x1;
    int x0 = box->x;
    int height = box->h;
    int y1;
    int y0 = box->y;
    int innerLeft, innerRight;

    x1 = x0 + width;
    y1 = y0 + height;
    dlFillRectangle(x0, y0, x1, y1, 0x3480);
    innerLeft = x0 + 1;
    innerRight = x1 - 1;
    dlFillRectangle(x0, y0, x0, y1, 0x385c80);
    dlFillRectangle(x1, y0, x1, y1, 0x385c80);
    dlFillRectangle(innerLeft, y0, innerRight, y0, 0x385c80);
    dlFillRectangle(innerLeft, y1, innerRight, y1, 0x385c80);
    y0 = box->y + box->h - box->h * snd.adsr[3] / 15;
    dlDrawLine(x0, y0, x1, y0, 0x64501e80);
}

/**
 * Prints one envelope value of the current sound in real units.
 *
 * @behavior Picks the value by box id (5 to 9). Sustain level prints as a fraction of 15; rates
 *   print as time from their lookup tables, or "Reserved" or "Infinity".
 * @param box menu box of the value; null does nothing
 * @note The box id MUST be 5 to 9.
 */
void adsrvalueDraw(SoundtoolFrontBox *box)
{
	char buf[16];
	int x, y;
	int i, v;
	float t;

	if (!box) {
		return;
	}
	i = box->id - 5;
	v = snd.adsr[i];
	if (i == 3) {
		sprintf(buf, st_s_sound + 8, (float)v / 15.0f);
	} else {
		if (i == 0) {
			t = lininctable[v];
		} else if (i == 1) {
			t = expdectable[v];
		} else if (i == 2) {
			t = lindectable[v];
		} else {
			t = lindectable[v];
		}
		if (t < 0.0f) {
			sprintf(buf, "Reserved");
		} else if (t < 0.1f) {
			sprintf(buf, "%.2f (msec)", t * 1000.0f);
		} else if (t >= 999999.0f) {
			sprintf(buf, "Infinity");
		} else {
			sprintf(buf, "%.2f (sec)", t);
		}
	}
	x = textWidth(buf) - 224;
	x = box->x - x;
	y = box->y;
	textPrint(&x, &y, buf, 0x64646480);
}

#ifdef VERSION_US_1_1
/* These sdata strings follow "%d" past first_sound in this order. */
#define st_s_orig (st_first_sound_area + 0x68)
#define st_s_nplus (st_first_sound_area + 0x70)
#define st_s_n (st_first_sound_area + 0x78)
#define st_s_oplus (st_first_sound_area + 0x80)
#define st_s_o (st_first_sound_area + 0x88)
#define ST_MAIN_BLEND 2
#else
/* These sdata strings follow "%d" past first_sound in this order. */
#define st_s_orig (st_first_sound_area + 0x60)
#define st_s_nplus (st_first_sound_area + 0x68)
#define st_s_n (st_first_sound_area + 0x70)
#define st_s_oplus (st_first_sound_area + 0x78)
#define st_s_o (st_first_sound_area + 0x80)
#define ST_MAIN_BLEND 1
#endif
/**
 * Draws the sound editor page with details of the current sound.
 *
 * @behavior Draws the frame and, once the menu boxes exist, the envelope values, pitch offset from
 *   the original in fine steps, semitones and octaves, volume percent and duration.
 * @param page page being drawn
 */
void mainPageDraw(SoundtoolPageInfo *page)
{
	int x, y;
	int i, note, fine, n, oct;
	char *s;
	SoundtoolFrontBox *b;
	dlSetBlend(ST_MAIN_BLEND);
	pagedrawbg(page, vafmt("SOUND EDIT (%s)", sounds[snd.cursound].name));
	if (frontGetBox(page, 5) == 0) {
		return;
	}
	for (i = 0; i < 5; i++) {
		adsrvalueDraw(frontGetBox(page, (u16)(i + 5)));
	}
	note = getNote(sounds[snd.cursound].pitch);
	b = frontGetBox(page, 10);
	x = b->x + 224;
	y = b->y;
	if (note == 288) {
		s = st_s_orig;
		x -= textWidth(s);
		textPrint(&x, &y, s, 0x64646480);
	} else {
		fine = note % 8;
		n = note - 288;
		oct = n / 8;
		if (n < 0 && fine) {
			oct--;
		}
		s = vafmt("fine %d/8", fine);
		x -= textWidth(s);
		textPrint(&x, &y, s, 0x64646480);
		if (oct > 0) {
			s = vafmt(st_s_nplus, oct);
		} else if (oct < 0) {
			s = vafmt(st_s_n, oct);
		}
		if (oct != 0) {
			x = textWidth(s) - 324;
			x = b->x - x;
			textPrint(&x, &y, s, 0x64646480);
		}
		oct = n / 96;
		if (n < 0 && note % 96) {
			oct--;
		}
		if (oct > 0) {
			s = vafmt(st_s_oplus, oct);
		} else if (oct < 0) {
			s = vafmt(st_s_o, oct);
		}
		if (oct != 0) {
			x = textWidth(s) - 424;
			x = b->x - x;
			textPrint(&x, &y, s, 0x64646480);
		}
	}
	b = frontGetBox(page, 11);
	s = vafmt("(%d pct)", gv_volume.cur);
	x = b->x + b->w + 32;
	y = b->y;
	textPrint(&x, &y, s, 0x64646480);
	b = frontGetBox(page, 4);
	s = vafmt("Dur. %d msec", sounds[snd.cursound].len * 1000 / 22528);
	x = b->x;
	y = b->y + 20;
	textPrint(&x, &y, s, 0x64646480);
}
#ifdef VERSION_US_1_1
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".include \"asm/data/sound/soundtool.c.0/rodata.3758_3770.s\""
);
#endif

/**
 * Runs the sound editor page and applies edits to the current sound.
 *
 * @behavior Changes sound, previews, saves, opens the selector or closes the tool by button; left
 *   and right edit envelope values with wrap-around or step pitch. Writes pitch and volume back
 *   and rebuilds the page boxes.
 * @param page page being ticked
 */
static void mainPageTick(SoundtoolPageInfo *page) {
    int note;
    u16 pitch;
    SoundtoolFrontBox *b;
    if (((front->joyflags & 0x10) && page->cur == 2) || (joyNewBut(0) & 4)) {
        snd.cursound--;
        if (snd.cursound < 0) snd.cursound = 1214;
        setcursound(snd.cursound);
    } else if (((front->joyflags & 0x20) && page->cur == 2) || (joyNewBut(0) & 8)) {
        snd.cursound++;
        if (snd.cursound >= 1215) snd.cursound = 0;
        setcursound(snd.cursound);
    }
    pitch = sounds[snd.cursound].pitch;
    note = getNote(pitch);
    gvSetValue(&gv_volume, sounds[snd.cursound].vol);
    if (joyNewBut(0) & 0x100) {
        front->numpages = 0;
        front->joyflags = 0;
        return;
    }
    if (joyNewBut(0) & 0x800) {
        soundStart(snd.cursound, 0);
    } else if (joyNewBut(0) & 0x40) {
        if (page->cur == 12) {
            sounddataSave();
#ifdef VERSION_US_1_1
            startMessage((char *)(_st_rodata_start + 0x3758), 0x7f7f7f80U, 0);
#else
            startMessage("Sound data saved.", 0x7f7f7f80U, 0);
#endif
        } else if (page->cur == 2) {
            first_sound = 0x80000000;
        }
    } else if (front->joyflags & 0x10) {
        int idx = page->cur - 5;
        if ((u32)idx < 5) {
            snd.adsr[idx]--;
            if (snd.adsr[idx] < 0) snd.adsr[idx] = envmax[idx];
        } else if (page->cur == 10) {
            note--;
        }
    } else if (front->joyflags & 0x20) {
        int idx = page->cur - 5;
        if ((u32)idx < 5) {
            snd.adsr[idx]++;
            if (snd.adsr[idx] > envmax[idx]) snd.adsr[idx] = 0;
        } else if (page->cur == 10) {
            note++;
        }
    }
    if (note != getNote(pitch)) {
        if (note >= 576) note = 575;
        else if (note < 0) note = 0;
        sounds[snd.cursound].pitch = pitches[note];
    }
    menutick(page, &main_menu);
    sounds[snd.cursound].vol = gv_volume.cur;
    b = page->boxes + page->numboxes;
    makebox(b, 300, (short)(main_menu.y + 30), 200, 50, 0, 1, envelopeDraw);
    b++;
    page->numboxes = b - page->boxes;
    i0000[1].text = sounds[snd.cursound].fname;
    page->numboxes += stdMenumake(page->boxes + page->numboxes, &main_menu);
}

#ifdef VERSION_EU
__asm__(
    "\t.pushsection .sdata,\"aw\",@progbits\n"
    "\t.p2align 3\n"
    "\t.asciz \"%d\"\n"
    "\t.p2align 3\n"
    "st_s_save:\n"
    "\t.asciz \"SAVE!\"\n"
    "\t.p2align 3\n"
    "st_s_vol:\n"
    "\t.asciz \"Volume\"\n"
    "\t.p2align 3\n"
    "st_s_pitch:\n"
    "\t.asciz \"Pitch\"\n"
    "\t.p2align 3\n"
    "st_s_rr:\n"
    "\t.asciz \"RR\"\n"
    "\t.p2align 3\n"
    "st_s_sl:\n"
    "\t.asciz \"SL\"\n"
    "\t.p2align 3\n"
    "st_s_sr:\n"
    "\t.asciz \"SR\"\n"
    "\t.p2align 3\n"
    "st_s_dr:\n"
    "\t.asciz \"DR\"\n"
    "\t.p2align 3\n"
    "st_s_ar:\n"
    "\t.asciz \"AR\"\n"
    "\t.p2align 3\n"
    "st_s_sound:\n"
    "\t.asciz \"Sound:\"\n"
    "\t.p2align 3\n"
    "\t.asciz \"%.2f\"\n"
    "\t.p2align 3\n"
    "\t.asciz \"Orig.\"\n"
    "\t.p2align 3\n"
    "\t.asciz \"N +%d\"\n"
    "\t.p2align 3\n"
    "\t.asciz \"N %d\"\n"
    "\t.p2align 3\n"
    "\t.asciz \"O +%d\"\n"
    "\t.p2align 3\n"
    "\t.asciz \"O %d\"\n"
    "\t.p2align 3\n"
    "\t.popsection\n"
);
#elif !defined(VERSION_US_1_1)
__asm__(
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.0000_000c.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_save:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.000c_0014.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_vol:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.0014_001c.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_pitch:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.001c_0024.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_rr:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.0024_002c.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_sl:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.002c_0034.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_sr:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.0034_003c.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_dr:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.003c_0044.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_ar:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.0044_004c.s\"\n"
    "\t.pushsection .sdata.p1,\"aw\",@progbits\nst_s_sound:\n\t.popsection\n"
    ".include \"asm/data/sound/soundtool.c.0/sdata.p1.004c_0084.s\""
);
#endif

/**
 * Opens the in-game sound editor.
 *
 * @behavior Builds the pitch table, clears the page stack and pad flags, shows the main page and
 *   reloads the current sound.
 */
void soundtoolStart(void) {
    calcPitches();
    front->numpages = 0;
    front->joyflags = 0;
    frontPageSet(0, &main_page);
    front->closing = 0;
    front->joyflags = 0;
    setcursound(snd.cursound);
}
