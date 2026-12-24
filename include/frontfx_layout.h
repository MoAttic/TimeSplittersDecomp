#ifndef FRONTFX_LAYOUT_H
#define FRONTFX_LAYOUT_H

/**
 * Entry of the loaded texture table, giving a texture's width and height.
 * @behavior Indexed by texture number from FrontTexBuf.texinfos. The front end effects read the size to build texture
 * coordinates.
 */
typedef struct {
	/** Texture width in texels. */
	unsigned short w;
	/** Texture height in texels. */
	unsigned short h;
	/** Rest of the 40 byte entry; not accessed by the front end effects. */
	unsigned char pad[36];
} FrontTexInfo;

/**
 * View of a preload entry that yields the texture number of a queued texture.
 * @behavior preloadGetTexName returns a pointer into the preload table; frontfxReset copies the number into the effect
 * globals. The entry is owned by the preload system.
 * @hazard frontfxReset does not test the result for null, so each texture MUST have been queued by frontfxPreload.
 */
typedef struct {
	/** The first five words of the preload entry; not accessed through this view. */
	int pad[5];
	/** Texture number, the word the preload system calls loaded. */
	int id;
} FrontTexture;

/**
 * View of the texture buffer that exposes its table of texture sizes.
 * @behavior The type of the thistexbuf global as the front end effects see it. The buffer is owned by the texture
 * system.
 */
typedef struct {
	/** Not accessed by the front end effects. */
	int pad;
	/** Table of FrontTexInfo entries indexed by texture number. */
	FrontTexInfo *texinfos;
} FrontTexBuf;
/**
 * Table of the lens flare sprites drawn around the front end logo.
 * @behavior The static flares global, initialised data with five entries in use. frontfxGfx draws each with an
 * intensity from flareintensity.
 */
typedef struct {
	/** Number of flares drawn. */
	int count;
	/**
	 * Position of each flare along the animated flare axis, as a factor of half the window size from the logo position.
	 * Negative values lie on the opposite side.
	 */
	float offset[6];
	/** Size of each flare; the half width is scale times 256 and the half height half of that. */
	float scale[6];
	/** Index of each flare's texture into flareTextureNum. */
	int tex[6];
	/** Red, green and blue of each flare, where 1.0 maps to 127. */
	float colour[6][3];
} FrontFlares;
/**
 * One keyframed animation segment of a front end logo layer, interpolating its size and colour over a time window.
 * @behavior The static logolayers table holds 20 segments. frontfxLogoGfx draws every segment whose window contains
 * frontfxtime, which loops over 3 seconds; a window that ends past 3.0 also wraps to the start.
 * @invariant end is greater than start.
 */
typedef struct {
	/**
	 * Layer passed to frontfxRenderLayer, an index into logolayerstexnum. Layer 2 is drawn fainter than the others outside
	 * state 1.
	 */
	int id;
	/**
	 * start: Start of the window in seconds of effect time. end: End of the window in seconds; the segment is inactive at
	 * this time.
	 */
	float start, end;
	/**
	 * x: Horizontal size factor at start, further multiplied by globalscalex. y: Vertical size factor at start, further
	 * multiplied by globalscaley. tx: Horizontal size factor at end. ty: Vertical size factor at end.
	 */
	float x, y, tx, ty;
	/**
	 * rgba: Red, green, blue and alpha at start, where 1.0 maps to 127. Alpha is reduced outside state 1. target: Red,
	 * green, blue and alpha at end.
	 */
	float rgba[4], target[4];
} LogoLayer;
/**
 * DMA source chain tag that links one quad of the wavy background into the display list.
 * @behavior The gfxtag global points at the next free tag. drawWaveQuad fills the tag to reference a freshly allocated
 * 224 byte packet and advances gfxtag by one tag.
 */
typedef struct {
	/** Length of the referenced packet in quadwords (14). */
	unsigned short qwc;
	/** pad: Not written by drawWaveQuad. id: DMA tag id byte; 0x30 marks a reference tag. */
	unsigned char pad, id;
	/** next: Address of the referenced packet data. reserved: Not written; completes the 16 byte tag. */
	unsigned int next, reserved[2];
} WaveTag;

#endif
