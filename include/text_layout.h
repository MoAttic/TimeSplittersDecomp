#ifndef TEXT_LAYOUT_H
#define TEXT_LAYOUT_H

/**
 * View of a preload entry exposing a texture number.
 * @behavior Not used by any code in src; the text code reads the loaded word of Preload directly.
 */
typedef struct {
	/** Not accessed. */
	int hdr[5];
	/** Not accessed; lies at the offset of the preload entry's loaded word. */
	int texnum;
} TexInfo;

/**
 * One 40-byte texture buffer slot, of which the text code reads the dimensions.
 * @behavior Used for inline button icons selected by the ^ control code; owned by the display system.
 */
typedef struct {
	/** Width and height of the icon texture in texels. */
	unsigned short w, h;
	/** Not accessed; fixes the slot stride. */
	unsigned int pad[9];
} TextTexBufEntry;

/**
 * View of the current texture buffer that exposes its slot table.
 * @behavior Cast from thistexbuf while text is measured or printed; read only.
 */
typedef struct {
	/** Not accessed through this type. */
	unsigned int pad0;
	/** Array of texture slots indexed by texture number. */
	TextTexBufEntry *entries;
} TextTexBuf;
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
