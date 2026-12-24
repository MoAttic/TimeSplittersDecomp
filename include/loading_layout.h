#ifndef LOADING_LAYOUT_H
#define LOADING_LAYOUT_H

/**
 * A zeroed game setup block used by the loading screen to start the attract demo, with only the level filled in.
 * @behavior Built on the stack by loadingTick and passed to gameDeferedReset. It is 112 bytes, the game setup block
 * size.
 */
typedef struct {
	/** Not set individually; cleared to zero with the block. */
	int pad0[16];
	/** Level number, 102 for the demo. */
	int level;
	/** Cleared to zero. */
	int pad1[3];
	/** Cleared to zero. */
	int pad2[8];
} LoadingDemoStart;

/**
 * View of the current player record that gives the viewport rectangle for the loading screen.
 * @behavior The type of the currentplayer global in loading.h; only read, by loadingGfx.
 */
typedef struct {
	/** Not accessed through this view. */
	int pad0;
	/** x: Viewport left edge passed to windowSet. y: Viewport top edge. w: Viewport width. h: Viewport height. */
	int x, y, w, h;
} LoadingPlayer;

/**
 * View of the screen window used to centre and anchor the loading screen text.
 * @behavior The type of the window global in loading.h; windowSet and windowGfx maintain it and the loading screen
 * reads it.
 */
typedef struct {
	/** Not accessed through this view. */
	int pad0[2];
	/** Horizontal centre of the window. */
	int centrex;
	/** Not accessed through this view. */
	int pad1[3];
	/** Bottom edge; the loading text is placed 10 above it. */
	int bottom;
	/** Vertical centre, used by the EU language menu. */
	int centrey;
} LoadRect;

/**
 * View of a preload entry that yields the texture number of a loading screen image.
 * @behavior preloadGetTexName returns an entry owned by the preload system; loadingGfx reads it each frame.
 * @hazard The lookup result is not tested for null, so the images MUST have been queued by loadingPreload.
 */
typedef struct {
	/** Not accessed through this view. */
	int pad0[5];
	/** Texture number, the word the preload system calls loaded. */
	int tex;
} TexName;

#ifdef VERSION_EU
/**
 * View of the current font that exposes its line height.
 * @behavior The type of curfont in loading.h, declared for the EU build only and read by the language menu.
 */
typedef struct {
	/** Not accessed through this view. */
	int pad[3];
	/** Font height in pixels, halved when fontflags bit 0 is set. */
	int h;
} MenuFont;
#endif

#endif
