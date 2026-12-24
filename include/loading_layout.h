#ifndef LOADING_LAYOUT_H
#define LOADING_LAYOUT_H

#include "challenge_layout.h"
#include "credits_layout.h"
#include "preload_layout.h"
#ifdef VERSION_EU
#include "text_layout.h"
#endif

/** The game setup block loadingTick zeroes, sets levelnum in and passes to gameDeferedReset to start the demo. */
typedef GameGameParms LoadingDemoStart;

/**
 * View of the current player record that gives the viewport rectangle for the loading screen.
 * @behavior The type of the currentplayer global in loading.h; only read, by loadingGfx.
 */
typedef struct {
	/** Player number. */
	int index;
	/** x: Viewport left edge passed to windowSet. y: Viewport top edge. w: Viewport width. h: Viewport height. */
	int x, y, w, h;
} LoadingPlayer;

/** The global screen window record, whose centre and bottom edge place the loading screen text. */
typedef Window LoadRect;

/**
 * The preload record of a loading screen image, returned by preloadGetTexName; loaded is its texture number.
 * @hazard The lookup result is not tested for null, so the images MUST have been queued by loadingPreload.
 */
typedef Preload TexName;

#ifdef VERSION_EU
/** The current font record, whose line height the language menu reads; declared for the EU build only. */
typedef textFont MenuFont;
#endif

#endif
