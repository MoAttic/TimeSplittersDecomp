#ifndef TEXBUF_H
#define TEXBUF_H

#include "types.h"

/**
 * One loaded texture record of a texture buffer, seen for the DMA data that selects it.
 * @behavior Elements of TexBuf::entries, the 40-byte image records the texture system allocates and fills. Drawing code
 * chains kick into the display list to bind the texture.
 */
typedef struct {
    /** Image description before the packet pointer; not accessed through this type. */
    u32 pad[8];
    /**
     * Address of the 8 quadword packet that selects the texture. The record owns the packet memory's address only; the
     * buffer owns the memory.
     */
    void *kick;
    /** Trailing word of the record; keeps the stride at 40 bytes. */
    u32 pad24;
} TexBufEntry;

/**
 * View of the current texture buffer that reaches its texture records.
 * @behavior thistexbuf points at it in the display list and prop code; the texture system (TexCache) creates and owns
 * the buffer and records.
 */
typedef struct {
    /** The buffer's packet memory pointer; not read through this type. */
    u32 pad0;
    /** Array of texture records, indexed by texture slot. */
    TexBufEntry *entries;
} TexBuf;

#endif
