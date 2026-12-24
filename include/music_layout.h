#ifndef MUSIC_LAYOUT_H
#define MUSIC_LAYOUT_H

/**
 * View of a 40-byte game variable that exposes its current value.
 * @behavior Used for the music enable and music volume variables, which the front end owns and edits; the music code
 * only reads them.
 */
typedef struct {
	/** Current setting: non-zero enables music; the volume is scaled as val times 0x3fff divided by 16. */
	int val;
	/** Not accessed by the music code. */
	int pad[9];
} MusicGameVar;

#endif
