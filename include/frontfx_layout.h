#ifndef FRONTFX_LAYOUT_H
#define FRONTFX_LAYOUT_H

#include "dmatag.h"
#include "em_layout.h"
#include "preload_layout.h"

/**
 * One 40-byte record of the loaded texture table, as the front end effects read it for the texture size.
 * @behavior Indexed by texture number from FrontTexBuf.texs. The front end effects read width and height to build
 * texture coordinates.
 */
typedef EmImage FrontTexInfo;

/**
 * A queued texture's preload entry, from which the front end effects read the texture slot.
 * @behavior preloadGetTexName returns a pointer into the preload table; frontfxReset copies loaded, the texture slot,
 * into the effect globals. The entry is owned by the preload system.
 * @hazard frontfxReset does not test the result for null, so each texture MUST have been queued by frontfxPreload.
 */
typedef Preload FrontTexture;

/**
 * View of the texture buffer that exposes its table of texture records.
 * @behavior The type of the thistexbuf global as the front end effects see it. The buffer is owned by the texture
 * system.
 */
typedef struct {
	/** Command packet memory of the buffer (TexCache.entries); not accessed by the front end effects. */
	void *entries;
	/** Table of FrontTexInfo records indexed by texture number (TexCache.texs). */
	FrontTexInfo *texs;
} FrontTexBuf;

/**
 * Table of the lens flare sprites drawn around the front end logo.
 * @behavior The type of the static frontFlares table in front/frontfx.c, with five entries in use. frontfxGfx draws each with an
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
 * @behavior The gfxtag global points at the next free tag. drawWaveQuad sets qwc (14), id (48, a reference tag) and
 * next to reference a freshly allocated 224 byte packet, then advances gfxtag by one tag.
 */
typedef DmaTag WaveTag;

#endif
