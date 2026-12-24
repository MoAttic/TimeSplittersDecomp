#ifndef TEXT_LAYOUT_H
#define TEXT_LAYOUT_H

#include "em_layout.h"

/**
 * The current texture buffer, whose texs table of EmImage records gives the size of the inline button icons.
 * @behavior Cast from thistexbuf while text is measured or printed; read only.
 */
typedef TexCache TextTexBuf;
/**
 * One font of the text system: glyph table, kerning data, line metrics and texture.
 * @behavior The static fonts table holds five. textRestart fills in texnum from the preloaded textures, textSelect
 * points curfont at one, and textReset converts glyph rectangles in place once.
 */
typedef struct {
	/** Glyph table starting at the space character; each glyph has its texture rectangle and vertical offset. */
	void *entries;
	/** Per-character kerning records (column, row, offset), or null. */
	void *extra;
	/** 11 by 11 integer kerning table indexed by the row of one character and the column of the next, or null. */
	void *grid;
	/** Line height in pixels. */
	int height;
	/** Texture number of the font; -1 until textRestart binds it. */
	int texnum;
	/** Fixed character advance in pixels used when fontflags bit 2 is set. */
	int linesize;
} textFont;

#endif
