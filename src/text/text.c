/* TimeSplitters (USA) v2.00, text/text.c. */
typedef struct {
	void *entries;
	void *extra;
	void *grid;
	int height;
	int texnum;
	int linesize;
} Font;

typedef struct {
	int unk00[5];
	int texnum;
} TexInfo;

typedef struct {
	unsigned short x1, y1, x2, y2;
	signed char yoff, pad;
} FontChar;

typedef struct {
	unsigned short w, h;
	unsigned int pad[9];
} TextTexBufEntry;

typedef struct {
	unsigned int pad0;
	TextTexBufEntry *entries;
} TextTexBuf;

extern int lvlevelnum;
extern void preloadAddTexName(const char *name, void *arg);
extern TexInfo *preloadGetTexName(const char *name);
extern int textSelect(int idx);
extern int dlSetDitherMatrix(int mode);
extern int dlSetZB(int mode);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, int rgba);
extern TextTexBuf *thistexbuf;
void textSize(int *w, int *h, const char *s);
void textPrint(int *px, int *py, const char *s, int col);
int GetXOffset(const char *s);

extern char h09font[];
extern char h07font[];
extern char newsfont[];
extern char squarefont[];
extern char itckabelfont[];
extern char defaultfontextra[];
extern char defaultgrid[];
extern char newsfontextra[];
extern char newsgrid[];
extern char squarefontextra[];
extern char squaregrid[];
extern char itckabelfontextra[];
extern char itckabelgrid[];

extern int h09fontentries;
extern int h07fontentries;
extern int newsfontentries;
extern int squarefontentries;
extern int itckabelfontentries;
extern unsigned char text_reset_done __asm__("done.96");
extern Font *curfont;
extern char *s_font07;
extern char *s_newsfont;
extern char *s_font09;
extern char *s_squarefont;
extern char *s_itckabelfont;
extern unsigned char fontflags;
extern int fontcaps_texnum;

Font fonts[5] = {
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
Font *curfont __attribute__((section(".sdata"))) = fonts;
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.globl done.96\n"
	"done.96:\n"
	"\t.byte 0x00\n"
	"\t.globl fontflags\n"
	"fontflags:\n"
	"\t.byte 0x00, 0x00, 0x00\n"
	"\t.popsection\n"
);
#else
int h09fontentries = 0x60;
int h07fontentries = 0x60;
Font *curfont __attribute__((section(".sdata"))) = 0;
char *s_font07 = "host0:textures/misc/font07.qpm";
char *s_newsfont = "host0:textures/misc/newsfont.qpm";
char *s_font09 = "host0:textures/misc/font09.qpm";
char *s_squarefont = "host0:textures/misc/squarefont.qpm";
char *s_itckabelfont = "host0:textures/misc/itckabelfont.qpm";

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.globl done.96\n"
	"done.96:\n"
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
 * Queues the font textures for loading.
 *
 * @note The set of fonts depends on the version and skips some fonts on level 104.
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
 * Binds the loaded font textures to the font table.
 */
void textRestart(void) {
#ifdef VERSION_US_1_1
	fonts[1].texnum = preloadGetTexName("host0:textures/misc/font07.qpm")->texnum;
	fonts[2].texnum = preloadGetTexName("host0:textures/misc/newsfont.qpm")->texnum;
	if (lvlevelnum != 104) {
		fonts[0].texnum = preloadGetTexName("host0:textures/misc/font09.qpm")->texnum;
		fonts[3].texnum = preloadGetTexName("host0:textures/misc/squarefont.qpm")->texnum;
		fonts[4].texnum = preloadGetTexName("host0:textures/misc/itckabelfont.qpm")->texnum;
	}
	fontflags = 0;
	textSelect(1);
#else
	fonts[1].texnum = preloadGetTexName(s_font07)->texnum;
	fonts[2].texnum = preloadGetTexName(s_newsfont)->texnum;
	fonts[3].texnum = preloadGetTexName(s_squarefont)->texnum;
	if (lvlevelnum != 104) {
		fonts[0].texnum = preloadGetTexName(s_font09)->texnum;
		fonts[4].texnum = preloadGetTexName(s_itckabelfont)->texnum;
	}
	fontcaps_texnum = fonts[3].texnum;
	fontflags = 0;
	textSelect(1);
	curfont = fonts;
#endif
}

/**
 * Rebuilds the glyph rectangles of the first font once.
 */
void textReset(void) {
	if (!text_reset_done) {
		typedef struct {
			unsigned short x1, y1, x2, y2, unk08;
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
		text_reset_done = 1;
	}
	textRestart();
}

/**
 * Empty hook called when the level ends.
 */
void textEnd(void) {
}

/**
 * Selects the current font.
 *
 * @param idx Font index.
 * @return Index of the previously selected font.
 */
int textSelect(int idx) {
	int prev = curfont - fonts;
	curfont = &fonts[idx];
	return prev;
}

typedef struct {
	int unk00;
	int unk04;
	int unk08;
} FontExtra;

#ifndef VERSION_US_1_1
typedef struct {
	unsigned char x;
	unsigned char w;
	unsigned char h;
	unsigned char ch;
} CapsInfo;

extern unsigned char ascii8to7[];
extern unsigned char asciicaps[];
extern CapsInfo capsinfo[];
#endif

/**
 * Gets the kerning adjustment of the font for the first characters of a string.
 *
 * @param s Text to measure.
 * @return Pixel offset to apply.
 * @note Characters with the high bit set are mapped through a table of seven bit equivalents
 *   outside us-1.1.
 */
int GetXOffset(const char *s)
{
	int c0, c1, row, col;
	int offset = 0;
	Font *f = curfont;
	FontExtra *extra = (FontExtra *)f->extra;
#ifndef VERSION_US_1_1
	if ((unsigned char)s[0] & 0x80)
		c0 = ascii8to7[s[0] & 0x7f] - 32;
	else
#endif
		c0 = (unsigned char)s[0] - 32;
	if ((unsigned int)c0 < 96) {
		offset = extra ? extra[c0].unk08 : 0;
		if (extra && f->grid) {
			c1 = (unsigned char)s[1];
			row = extra[c0].unk04;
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
					col = extra[next].unk00;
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

extern int dlSetDitherMatrix(int mode);

/**
 * Prints text with a four way dark outline under it.
 *
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param s Text to print.
 * @param fg Packed fill color.
 * @param outline Packed outline color.
 * @note Uses dither matrix 2 while drawing and restores the old one.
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

extern int cur_language;

/**
 * Prints text at a position with the current font and advances the cursor.
 *
 * @param px Cursor x, updated to the end of the text.
 * @param py Cursor y, updated to the final line.
 * @param str Text to print, with embedded control codes.
 * @param col Packed color.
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
			int w = thistexbuf->entries[tex].w;
			int h = thistexbuf->entries[tex].h;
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
					advance = (glyph->x2 + GetXOffset((const char *)s)) >> shift;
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
 * Measures the width of a text string in the current font.
 *
 * @param s Text to measure.
 * @return Width in pixels.
 */
int textWidth(const char *s) {
	int w, h;
	textSize(&w, &h, s);
	return w;
}

/**
 * Measures the height of a text string in the current font.
 *
 * @param s Text to measure.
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
 * Measures the width and height of a text string in the current font.
 *
 * @param w Receives the width in pixels.
 * @param h Receives the height in pixels.
 * @param str Text to measure.
 */
void textSize(int *w, int *h, const char *str)
{
	const unsigned char *s = (const unsigned char *)str;
	register int width __asm__("$21") = 0, height __asm__("$20") = 0;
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
				x += thistexbuf->entries[tex].w >> shift;
				bottom = y + extra + ((thistexbuf->entries[tex].h >> 1) >> shift);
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
					x += (glyph->x2 + GetXOffset((const char *)s)) >> shift;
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
