#include "../../include/text.h" /* TimeSplitters (USA) v2.00, text/text.c. */
#include "../../include/text_globals.h"
#include "../../include/boss.h"
#include "../../include/text_layout.h"
#include "../../include/dl.h"
typedef struct {
	unsigned short x1, y1, x2, y2;
	signed char yoff, pad;
} FontChar;
#include "../../include/lv.h"
#include "../../include/preload.h"








void textSize(int *w, int *h, const char *s);
void textPrint(int *px, int *py, const char *s, int col);
int getXOffset(const char *s);




















textFont fonts[5] = {
	{ h09font, defaultfontextra, defaultgrid, 16, -1, 16 },
	{ h07font, defaultfontextra, defaultgrid, 12, -1, 13 },
	{ newsfont, newsfontextra, newsgrid, 16, -1, 20 },
	{ squarefont, squarefontextra, squaregrid, 14, -1, 15 },
	{ itckabelfont, itckabelfontextra, itckabelgrid, 17, -1, 12 },
};

#ifndef VERSION_US_1_1
__asm__(
	".pushsection .data,\"aw\",@progbits\n"
	"\t.globl ascii8to7\n"
	"ascii8to7:\n"
	"\t.word 0x5f5f215f, 0x5f5f5f5f, 0x5f615f5f, 0x5f5f2d5f\n"
	"\t.word 0x5f5f215f, 0x5f5f5f5f, 0x5f615f5f, 0x5f5f2d5f\n"
	"\t.word 0x5f5f205f, 0x5f5f5f5f, 0x5f615f5f, 0x5f5f2d5f\n"
	"\t.word 0x5f5f5f20, 0x5f5f5f5f, 0x5f205fb8, 0x205f5f5f\n"
	"\t.word 0x41414141, 0x43414141, 0x45454545, 0x49494949\n"
	"\t.word 0x4f4f4e44, 0x584f4f4f, 0x55555530, 0x20505955\n"
	"\t.word 0x61616161, 0x63616161, 0x65656565, 0x69696969\n"
	"\t.word 0x6f6f6e5f, 0x5f6f6f6f, 0x75757530, 0x79707975\n"
	"\t.globl asciicaps\n"
	"asciicaps:\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word 0x00000600, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word 0x00000008, 0x00000000, 0x00080000, 0x07000000\n"
	"\t.word 0x05030102, 0x00000004, 0x04030102, 0x04030102\n"
	"\t.word 0x01020400, 0x00040503, 0x03010200, 0x09000104\n"
	"\t.word 0x05030102, 0x00000004, 0x04030102, 0x04030102\n"
	"\t.word 0x01020505, 0x00040503, 0x03010200, 0x04000104\n"
	"\t.globl capsinfo\n"
	"capsinfo:\n"
	"\t.word 0x00030600, 0x0003060a, 0x00030512, 0x00020519\n"
	"\t.word 0x00020820, 0x21080328, 0x3f0a0830, 0x6f060639\n"
	"\t.word 0x530c0f41, 0x00000000\n"
	"\t.popsection\n"
);
#endif

int texnum_text_gfx[10] = { 0 };

#ifdef VERSION_EU
__asm__(".include \"asm/data/text/text.c.0/sdata.s\"");
__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl fontcaps_texnum\n"
	"fontcaps_texnum:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);
#elif defined(VERSION_US_1_1)
int h09fontentries = 0x60;
int h07fontentries = 0x60;
textFont *curfont __attribute__((section(".sdata"))) = fonts;
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"done:\n"
	"\t.byte 0x00\n"
	"\t.globl fontflags\n"
	"fontflags:\n"
	"\t.byte 0x00, 0x00, 0x00\n"
	"\t.popsection\n"
);
#else
int h09fontentries = 0x60;
int h07fontentries = 0x60;
textFont *curfont __attribute__((section(".sdata"))) = 0;
char *s_font07 = "host0:textures/misc/font07.qpm";
char *s_newsfont = "host0:textures/misc/newsfont.qpm";
char *s_font09 = "host0:textures/misc/font09.qpm";
char *s_squarefont = "host0:textures/misc/squarefont.qpm";
char *s_itckabelfont = "host0:textures/misc/itckabelfont.qpm";

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"done:\n"
	"\t.byte 0x00\n"
	"\t.globl fontflags\n"
	"fontflags:\n"
	"\t.byte 0x00, 0x00, 0x00\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl fontcaps_texnum\n"
	"fontcaps_texnum:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);
#endif

/**
 * Queues the font textures of the level for preloading.
 * @behavior Calls preloadAddTexName for each font texture file. Loading level 104 skips three fonts
 *   in us-1.1 (font09, squarefont, itckabelfont) and two in other versions (font09, itckabelfont).
 * @note textRestart binds the same set after preloadExec has run.
 */
void textPreload(void) {
#ifdef VERSION_US_1_1
	preloadAddTexName("host0:textures/misc/font07.qpm", 0);
	preloadAddTexName("host0:textures/misc/newsfont.qpm", 0);
	if (lvlevelnum != 104) {
		preloadAddTexName("host0:textures/misc/font09.qpm", 0);
		preloadAddTexName("host0:textures/misc/squarefont.qpm", 0);
		preloadAddTexName("host0:textures/misc/itckabelfont.qpm", 0);
	}
#else
	preloadAddTexName(s_font07, 0);
	preloadAddTexName(s_newsfont, 0);
	preloadAddTexName(s_squarefont, 0);
	if (lvlevelnum != 104) {
		preloadAddTexName(s_font09, 0);
		preloadAddTexName(s_itckabelfont, 0);
	}
#endif
}

/**
 * Binds the preloaded font textures to the font table and resets the text state.
 * @behavior Writes the texture slot of each queued font into fonts, clears fontflags and calls
 *   textSelect(1). Outside us-1.1 it also sets fontcaps_texnum to the squarefont slot and then
 *   points curfont at font 0. Level 104 leaves the fonts that textPreload skipped unbound.
 * @note Outside us-1.1 the final curfont write overrides textSelect(1), so font 0 is current.
 * @hazard Dereferences the preloadGetTexName results unchecked. textPreload and preloadExec MUST
 *   have run first.
 */
void textRestart(void) {
#ifdef VERSION_US_1_1
	fonts[1].texnum = preloadGetTexName("host0:textures/misc/font07.qpm")->loaded;
	fonts[2].texnum = preloadGetTexName("host0:textures/misc/newsfont.qpm")->loaded;
	if (lvlevelnum != 104) {
		fonts[0].texnum = preloadGetTexName("host0:textures/misc/font09.qpm")->loaded;
		fonts[3].texnum = preloadGetTexName("host0:textures/misc/squarefont.qpm")->loaded;
		fonts[4].texnum = preloadGetTexName("host0:textures/misc/itckabelfont.qpm")->loaded;
	}
	fontflags = 0;
	textSelect(1);
#else
	fonts[1].texnum = preloadGetTexName(s_font07)->loaded;
	fonts[2].texnum = preloadGetTexName(s_newsfont)->loaded;
	fonts[3].texnum = preloadGetTexName(s_squarefont)->loaded;
	if (lvlevelnum != 104) {
		fonts[0].texnum = preloadGetTexName(s_font09)->loaded;
		fonts[4].texnum = preloadGetTexName(s_itckabelfont)->loaded;
	}
	fontcaps_texnum = fonts[3].texnum;
	fontflags = 0;
	textSelect(1);
	curfont = fonts;
#endif
}

/**
 * Converts the glyph tables to width and height form once, then binds the fonts.
 * @behavior While done is 0, rewrites x2 and y2 of every glyph in all five font tables from
 *   inclusive corner coordinates to width and height, then sets done to 1. Always calls
 *   textRestart.
 */
void textReset(void) {
	if (!done) {
		typedef struct {
			unsigned short x1, y1, x2, y2, advance;
		} FontChar;
		FontChar *c;
		int i;
		c = (FontChar *)h09font;
		for (i = 0; i < h09fontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)h07font;
		for (i = 0; i < h07fontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)newsfont;
		for (i = 0; i < newsfontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)squarefont;
		for (i = 0; i < squarefontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)itckabelfont;
		for (i = 0; i < itckabelfontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		done = 1;
	}
	textRestart();
}

/**
 * Ends the text module for a level.
 * @behavior Does nothing.
 */
void textEnd(void) {
}

/**
 * Selects the current font.
 * @behavior Points curfont at the given fonts entry.
 * @param idx Font index, 0 to 4.
 * @return Index of the previously selected font.
 * @hazard idx is not range checked.
 */
int textSelect(int idx) {
	int prev = curfont - fonts;
	curfont = &fonts[idx];
	return prev;
}

typedef struct {
	int col;
	int row;
	int offset;
} FontExtra;


/**
 * Gets the kerning adjustment for the first character of a string against the second.
 * @behavior Reads curfont. Returns the per glyph offset of the first character, plus a kerning grid
 *   value when the font has a grid and a printable second character follows. Has no side effects.
 * @param s Text at the character to measure. MUST hold at least one byte past a printable first
 *   character.
 * @return Pixel offset to add to the glyph width, or 0 for a font without extra data or a character
 *   outside 32 to 127.
 * @note Outside us-1.1 bytes with the high bit set are first mapped through ascii8to7, and a grid
 *   index of 121 or more is ignored.
 * @hazard us-1.1 does not bounds check the 11 by 11 grid index.
 */
int getXOffset(const char *s)
{
	int c0, c1, row, col;
	int offset = 0;
	textFont *f = curfont;
	FontExtra *extra = (FontExtra *)f->extra;
#ifndef VERSION_US_1_1
	if ((unsigned char)s[0] & 0x80)
		c0 = ascii8to7[s[0] & 0x7f] - 32;
	else
#endif
		c0 = (unsigned char)s[0] - 32;
	if ((unsigned int)c0 < 96) {
		offset = extra ? extra[c0].offset : 0;
		if (extra && f->grid) {
			c1 = (unsigned char)s[1];
			row = extra[c0].row;
			if (c1 != 0 && c1 != '\n') {
#ifndef VERSION_US_1_1
				int next;
				if (c1 & 0x80)
					next = ascii8to7[c1 & 0x7f] - 32;
				else
					next = c1 - 32;
#else
				int next = c1 - 32;
#endif
				if ((unsigned int)next < 96) {
#ifndef VERSION_US_1_1
					int index;
					int *grid;
#endif
					col = extra[next].col;
#ifndef VERSION_US_1_1
					index = row * 11 + col;
					grid = (int *)curfont->grid;
					if ((unsigned int)index < 121)
						offset += grid[index];
#else
					offset += ((int *)f->grid)[row * 11 + col];
#endif
				}
			}
		}
	}
	return offset;
}



/**
 * Prints text with a four way outline under it.
 * @behavior Calls textPrint four times in the outline color, offset 2 pixels left and right and 1
 *   pixel up and down, then once in the fill color. Sets dither matrix 2 while drawing and restores
 *   the old one. Leaves fontflags bits 4 and 8 clear.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param s Text to print.
 * @param fg Packed fill color.
 * @param outline Packed outline color.
 * @note fontflags bit 4 suppresses inline icons during the outline passes, so only the fill pass
 *   draws them.
 */
void textOutline(int x, int y, const char *s, unsigned int fg, unsigned int outline) {
	int tx = x;
	int ty = y;
	int old = dlSetDitherMatrix(2);
	fontflags |= 0xc;
	tx = x - 2;
	ty = y;
	textPrint(&tx, &ty, s, outline);
	tx = x;
	ty = y - 1;
	textPrint(&tx, &ty, s, outline);
	tx = x + 2;
	ty = y;
	textPrint(&tx, &ty, s, outline);
	tx = x;
	ty = y + 1;
	textPrint(&tx, &ty, s, outline);
	fontflags &= ~4;
	tx = x;
	ty = y;
	textPrint(&tx, &ty, s, fg);
	dlSetDitherMatrix(old);
	fontflags &= ~8;
}



/**
 * Prints text at a cursor with the current font and advances the cursor.
 * @behavior Queues one textured rectangle per glyph. A newline returns to the starting x and moves
 *   down one line. A caret followed by a digit draws an inline icon from texnum_text_gfx. Stops at
 *   x 640 or the screen height (256 EU, 224 otherwise). Restores the depth and dither modes, and
 *   leaves a font or accent texture selected.
 * @param px Cursor x in pixels, updated to the end of the text.
 * @param py Cursor y in pixels, updated to the last line.
 * @param str Text to print. A null pointer prints nothing.
 * @param col Packed color.
 * @note fontflags bit 1 halves the size, bit 2 uses fixed pitch, bit 4 hides icons and bit 8 leaves
 *   the dither mode alone. Outside us-1.1, bytes with the high bit set draw a base letter through
 *   ascii8to7, with an accent overlay when cur_language is nonzero.
 * @hazard The character after a caret MUST be 1 to 9 or a colon, since the icon index is unchecked.
 *   Glyph indexes are not range checked, so control bytes (and high bytes in us-1.1) read outside
 *   the glyph table.
 */
void textPrint(int *px, int *py, const char *str, int col)
{
	const unsigned char *s = (const unsigned char *)str;
	int x = *px, y = *py;
	FontChar *entries = curfont->entries;
	int shift = fontflags & 1;
	int zb, dither;
#ifdef VERSION_EU
	enum { screenHeight = 256 };
#else
	enum { screenHeight = 224 };
#endif
#ifndef VERSION_US_1_1
	int raw, code;
#endif

	if (!s)
		return;
	if (!(fontflags & 8))
		dither = dlSetDitherMatrix(2);
	zb = dlSetZB(0);
	dlSelectTextureKick(curfont->texnum);

#ifdef VERSION_US_1_1
#define PRINT_BYTE (*s)
#define PRINT_GLYPH (*s)
	while (*s) {
#else
#define PRINT_BYTE ((unsigned char)code)
#define PRINT_GLYPH ch
	/* Keep the first byte in its own for accent lookup. */
	raw = *s;
	__asm__("" : : "r"(raw));
	code = raw;
	if (code) do {
#endif
		int ch, advance;
		FontChar *glyph;

		if (PRINT_BYTE == '\n') {
			x = *px;
			y += curfont->height >> shift;
			s++;
#ifdef VERSION_US_1_1
			continue;
#else
			goto nextByte;
#endif
		}
#ifdef VERSION_US_1_1
		ch = *s;
		glyph = &entries[ch - 32];
#endif
		if (x >= 640 || y >= screenHeight)
#ifdef VERSION_US_1_1
			goto end;
#else
			break;
#endif
		if (PRINT_BYTE == '^') {
			int tex = texnum_text_gfx[*++s - '1'];
			int w = ((TextTexBuf *)thistexbuf)->entries[tex].w;
			int h = ((TextTexBuf *)thistexbuf)->entries[tex].h;
			int top = curfont->height > 12 ? y + 2 : y;
			if (!(fontflags & 4)) {
				dlSelectTextureKick(tex);
				dlTextureRectangle(x, top, x + (w >> shift), top + (h >> (shift + 1)),
					0, 0, w << 4, h << 4, 0x7f7f7f7f);
				dlSelectTextureKick(curfont->texnum);
			}
			x += w >> shift;
		} else {
#ifndef VERSION_US_1_1
			if (code & 0x80)
				ch = ascii8to7[code & 0x7f];
			else
				ch = *s;
			glyph = &entries[ch - 32];
#endif
			if (PRINT_GLYPH != ' ') {
				if (fontflags & 2) {
					switch (PRINT_GLYPH) {
					case '.':
					case ':':
						advance = 5;
						break;
					case '/':
						x--;
						advance = 7;
						break;
					case '1':
						x += 4;
						advance = (curfont->linesize >> shift) - 4;
						break;
					default:
						advance = curfont->linesize >> shift;
						break;
					}
				} else {
					advance = (glyph->x2 + getXOffset((const char *)s)) >> shift;
				}
				dlTextureRectangle(x, y + (glyph->yoff >> shift),
					x + (glyph->x2 >> shift), y + ((glyph->yoff + glyph->y2) >> shift),
					glyph->x1 << 4, glyph->y1 << 4, (glyph->x1 + glyph->x2) << 4,
					(glyph->y1 + glyph->y2 - 1) << 4, col);
#ifndef VERSION_US_1_1
			} else if (raw & 0x80) {
				advance = entries[capsinfo[asciicaps[raw & 0x7f] - 1].ch - 32].x2 >> shift;
#else
				x += advance;
#endif
			} else if (fontflags & 2) {
#ifdef VERSION_US_1_1
				x += curfont->linesize >> shift;
			} else {
				x += glyph->x2 >> shift;
#else
				advance = curfont->linesize >> shift;
			} else {
				advance = glyph->x2 >> shift;
#endif
			}
#ifndef VERSION_US_1_1
			if (cur_language && (*s & 0x80) && asciicaps[*s & 0x7f]) {
				int idx = asciicaps[*s & 0x7f] - 1;
				int u = capsinfo[idx].x;
				int v = curfont->height > 12 ? 77 : 61;
				int dy = (ch >= 'A' && ch <= 'Z') ? -1 : (1 >> shift);
				int dx;
				if (idx == 5 || idx == 6)
					dy = 2;
				dx = (advance - capsinfo[idx].w) / 2;
				if (curfont->texnum != fontcaps_texnum)
					dlSelectTextureKick(fontcaps_texnum);
				dlTextureRectangle(x + dx, y + dy, x + dx + (capsinfo[idx].w >> shift),
					y + dy + (capsinfo[idx].h >> shift), u << 4, v << 4,
					(u + capsinfo[idx].w) << 4, (v + capsinfo[idx].h) << 4, col);
				if (curfont->texnum != fontcaps_texnum)
					dlSelectTextureKick(curfont->texnum);
			}
			x += advance;
#endif
		}
		s++;
#ifdef VERSION_US_1_1
	}
end:
#else
nextByte:
		code = *s;
		raw = *s;
	} while (code);
#endif
#undef PRINT_BYTE
#undef PRINT_GLYPH
	*px = x;
	*py = y;
	if (!(fontflags & 8))
		dlSetDitherMatrix(dither);
	dlSetZB(zb);
}

void textSize(int *w, int *h, const char *s);

/**
 * Measures the width of a string in the current font.
 * @behavior Calls textSize and discards the height.
 * @param s Text to measure. A null pointer measures 0.
 * @return Width in pixels.
 */
int textWidth(const char *s) {
	int w, h;
	textSize(&w, &h, s);
	return w;
}

/**
 * Measures the height of a string in the current font.
 * @behavior Calls textSize and discards the width.
 * @param s Text to measure. A null pointer measures 0.
 * @return Height in pixels.
 */
int textHeight(const char *s) {
	int w, h;
	textSize(&w, &h, s);
	return h;
}

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
#ifdef VERSION_US_1_1
	"\t.p2align 3\n"
#else
	"\t.p2align 4\n"
#endif
	"\t.popsection\n"
);

/* The EE loads the glyph stride before clearing the two vertical offsets.
   Keep the US 1.1 half-line spill between the load and the clears. */
__asm__(".macro textOffsets\n"
	".macro daddu dst,src,zero\n.purgem daddu\n"
	".ifc \\dst,$23\n"
#ifdef VERSION_US_1_1
	".macro sw half,slot\n.purgem sw\n"
#endif
	".macro daddu row,base,z\n.purgem daddu\n"
	".macro li stride,size\n.purgem li\n"
	"li \\stride,\\size\n"
#ifdef VERSION_US_1_1
	"sw \\half,\\slot\n"
#endif
	"daddu \\dst,\\src,\\zero\n"
	"daddu \\row,\\base,\\z\n"
	".endm\n.endm\n"
#ifdef VERSION_US_1_1
	".endm\n"
#endif
	".else\ndaddu \\dst,\\src,\\zero\ntextOffsets\n.endif\n"
	".endm\n.endm\ntextOffsets");

/* Icon heights are unsigned halfwords. The original halves them with sra. */
__asm__(".macro srl dst,src,bits\n.purgem srl\nsra \\dst,\\src,\\bits\n.endm");

/**
 * Measures the width and height of a string in the current font.
 * @behavior Walks the text with the metrics of curfont and fontflags and writes the extents to w
 *   and h. Handles newlines and caret icons. A backquote lowers the measured bottom of what follows
 *   by half a line. Draws nothing.
 * @param w Receives the width in pixels, the widest line less 1.
 * @param h Receives the height in pixels, the lowest glyph or icon bottom.
 * @param str Text to measure. A null or empty string gives 0 by 0.
 * @note Spaces are kerned here through getXOffset, while textPrint advances a space by its glyph
 *   width alone.
 * @hazard The character after a caret indexes texnum_text_gfx unchecked.
 */
void textSize(int *w, int *h, const char *str)
{
	const unsigned char *s = (const unsigned char *)str;
	register int width __asm__("$21") = 0, height = 0;
	int x = 0;
#ifdef VERSION_US_1_1
	int y, extra;
#else
	register int y __asm__("$22"), extra __asm__("$23");
#endif
	FontChar *entries = curfont->entries;
	int shift = fontflags & 1;
	int line = curfont->height >> shift, half;

	if (!s) {
		*w = 0;
		*h = 0;
		return;
	}
	if (*s) {
		y = extra = 0;
		half = line >> 1;
		do {
			FontChar *glyph;
			int c = *s;
#ifndef VERSION_US_1_1
			int ch;
#endif
			int bottom;

			switch ((unsigned char)*s) {
			case '\n':
#ifndef VERSION_US_1_1
				__asm__("" : : "r"(sizeof(FontChar)));
#endif
				x = 0;
				y += line;
				break;
			case '`':
				extra += half;
				break;
			case '^': {
				int tex = texnum_text_gfx[(unsigned char)*++s - '1'];
				x += ((TextTexBuf *)thistexbuf)->entries[tex].w >> shift;
				bottom = y + extra + ((((TextTexBuf *)thistexbuf)->entries[tex].h >> 1) >> shift);
				if (bottom > height)
					height = bottom;
				if (x - 1 > width)
					width = x - 1;
				break;
			}
			default:
#ifndef VERSION_US_1_1
				if (*s & 0x80)
					ch = ascii8to7[*s & 0x7f];
				else
					ch = c;
				if ((*s & 0x80) && ch == ' ')
					glyph = &entries[capsinfo[asciicaps[*s & 0x7f] - 1].ch - 32];
				else
					glyph = &entries[ch - 32];
#else
				glyph = &entries[*s - 32];
#endif
				if (fontflags & 2) {
					switch ((unsigned char)*s) {
					case '.':
					case ':':
						x += 5;
						break;
					case '/':
						x += 6;
						break;
					default:
						x += curfont->linesize >> shift;
						break;
					}
				} else {
					x += (glyph->x2 + getXOffset((const char *)s)) >> shift;
				}
				if (x - 1 > width)
					width = x - 1;
				bottom = y + extra + ((glyph->yoff + glyph->y2) >> shift);
				if (bottom > height)
					height = bottom;
				break;
			}
		} while (*++s);
	}
	*w = width;
	*h = height;
}
__asm__(".purgem textOffsets");
