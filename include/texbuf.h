#ifndef TEXBUF_H
#define TEXBUF_H

#include "types.h"

/**
 * One loaded texture record of a texture buffer: the EmImage record with its draw packet named for drawing code.
 * @behavior Elements of TexBuf::entries, the 40-byte records that emLoadTexture fills. Drawing code chains kick into
 * the display list to bind the texture and reads no other member through this type.
 */
typedef struct {
    /** width: Image width in pixels. height: Image height in pixels. */
    u16 width, height;
    /** Width rounded up to a power of two, used for upload and halved per mip level. */
    u32 stride;
    /** clampS: Nonzero clamps the texture horizontally. clampT: Nonzero clamps the texture vertically. */
    int clampS, clampT;
    /** GS memory address of a level in blocks, 0 when the texture could not be placed. */
    u32 address;
    /** Source pixel data during upload. */
    u8 *pixels;
    /** GS memory address of the palette in blocks. */
    u32 palette;
    /** Source palette data during upload. */
    void *colors;
    /**
     * Address of the 8 quadword packet that selects the texture (EmImage::commands). It points into the buffer's packet
     * memory, which the buffer owns.
     */
    void *kick;
    /** flags: Bit 0 paletted, bit 1 has mip levels. levels: Number of mip levels uploaded. */
    u8 flags, levels;
} TexBufEntry;

/**
 * The first two words of a TexCache, which reach its packet memory and texture records.
 * @behavior thistexbuf points at it in the display list and prop code; the texture system creates and owns the buffer
 * and records.
 */
typedef struct {
    /** Command packet memory, 128 bytes per slot (TexCache::entries); not read through this type. */
    void *commands;
    /** Array of texture records, indexed by texture slot (TexCache::texs). */
    TexBufEntry *entries;
} TexBuf;

#endif
