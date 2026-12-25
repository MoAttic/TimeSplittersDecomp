#ifndef DMATAG_H
#define DMATAG_H

#include "types.h"

/**
 * One 16 byte source chain DMA tag of the graphics display list, with the address held as an integer.
 * @behavior Tags are written in place at the global gfxtag cursor, which is advanced by one tag per packet. The list
 * memory is not owned by the tag. Packet data named by next is typically memdbAlloc scratch or a prebuilt static packet
 * and MUST stay valid until the DMA has consumed it.
 * @hazard Nothing checks the cursor against the end of the list. dlPushDmaTag keeps only one saved cursor, so
 * redirections MUST NOT be nested.
 */
typedef struct {
    /** Number of quadwords (16 bytes) the DMA transfers for this tag. */
    u16 qwc;
    /** Bits 16 to 23 of the tag, which the DMA controller reserves; not written through this type. */
    u8 pad2;
    /**
     * Byte holding the DMA tag ID. The display list code writes 48 (0x30, ref) to send data at next, and 96 (0x60, ret)
     * to end a redirected list.
     */
    u8 id;
    /** EE address of the data or packet the tag refers to; 0 in the ret tag. */
    u32 next;
    /**
     * Upper two words of the quadword tag. The DMA controller ignores them unless tag transfer is on, which would send
     * them to the VIF; bossMake turns it off on the VIF1 channel. Not read or written through this type.
     */
    u32 pad8[2];
} DmaTag;

/**
 * The 16 byte DMA tag with its address field typed as a pointer, for code that stores packet pointers directly.
 * @behavior Same layout as DmaTag and written at the same gfxtag cursor, mainly by the particle code. The tag only
 * borrows the packet it points to, which MUST stay valid until the DMA has consumed it.
 */
typedef struct {
    /** Quadword count of the packet at next. */
    u16 qwc;
    /** Bits 16 to 23 of the tag, reserved by the DMA controller as in DmaTag; not written through this type. */
    u8 pad2;
    /** DMA tag ID byte, at the same place as DmaTag id (48 is a ref tag). */
    u8 id;
    /** Pointer to the packet data, normally a memdbAlloc block. */
    void *next;
    /** Upper two words of the quadword tag, as in DmaTag; not read or written through this type. */
    u32 pad8[2];
} DmaTagPtr;

#endif
