#ifndef DL_LAYOUT_H
#define DL_LAYOUT_H

#include "texbuf.h"

#include "dmatag.h"

#include "types.h"

/**
 * One prebuilt 48-byte clip-state packet of the display list.
 * @behavior The two entries of cliptagvifpackets are linked into the list by dlSetClipTag, which takes the entry index;
 * the data is referenced in place, so it MUST stay valid until the list is sent.
 */
typedef struct {
    /** The packet as 12 words (3 quadwords). */
    u32 w[12];
} ClipTagVif;

/**
 * One prebuilt 80-byte packet that sets a GS blend mode.
 * @behavior The dlSetBlendVif table holds three. Outside US 1.1, dlSetBlend links the entry for modes 0 to 2 into the
 * display list by reference instead of building a packet.
 */
typedef struct {
    /** The packet as 20 words (5 quadwords). */
    u32 w[20];
} BlendVif;

/**
 * The 64-bit GS FRAME register value split so that the frame buffer write mask can be replaced.
 * @behavior dlSetFBMSK copies the current draw buffer's value from the display setup, changes FBMSK and sends the copy
 * in a new packet; the source is not modified.
 */
typedef struct {
    /** Lower 32 bits (buffer address, width and pixel format), passed through unchanged. */
    unsigned long lo : 32;
    /** Write mask; set bits protect the corresponding frame buffer bits. */
    unsigned long FBMSK : 32;
} DlGsFrame;

#endif
