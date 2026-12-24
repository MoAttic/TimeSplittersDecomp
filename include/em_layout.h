#ifndef EM_LAYOUT_H
#define EM_LAYOUT_H

#include "types.h"

/**
 * View of a texture record that exposes its format flags byte.
 * @behavior emGetNextPos and gsBufferWidth cast the int array view of an EmImage to this type.
 */
typedef struct {
    /** The image fields before the flags. */
    u8 pad0[36];
    /**
     * EmImage.flags; bit 0 marks a paletted texture, which changes the block footprint and the minimum buffer width.
     */
    u8 flags;
} EmTex;

/**
 * How textures of one size are packed into GS memory pages.
 * @behavior tsizes is a fixed table of 28 sizes that emGetNextPos searches by exact width and height; an unlisted size
 * gets address 0.
 */
typedef struct {
    /** width: Width of the footprint being matched. height: Height of the footprint being matched. */
    int width, height;
    /** Bits of a page's used word that one texture of this size occupies, before shifting. */
    u32 mask;
    /** Candidate block offsets within a page, tried in this order. */
    u8 order[32];
} TexSize;

/**
 * Allocation state of one GS memory page inside a texture cache.
 * @behavior TexCache.map has one per page; emGetNextPos claims room in them and emResetTexBuffer clears them all. A
 * page holds either palettes or pixels of one size.
 */
typedef struct {
    /** Palette page: number of palettes placed (at most 8). Pixel page: bit set of occupied blocks. */
    u32 used;
    /** 1 for a palette page, 2 for a pixel page, 0 when free. */
    int flags;
    /** TexSize a pixel page is split for; points into tsizes. */
    TexSize *layout;
} TexPage;

/**
 * One texture cache: a range of GS pages with the records and draw packets of the textures loaded into it.
 * @behavior texbuf holds five and thistexbuf selects the current one. emCreateTexBuffer allocates entries and texs from
 * the level heap; slots are handed out from maxtex - 1 downwards and are only freed by resetting the whole cache.
 * @hazard Slot allocation does not check that nextid stays at 0 or above.
 */
typedef struct {
    /** Command packet memory, 128 bytes per slot; EmImage.commands points into it. */
    void *entries;
    /** maxtex records of 40 bytes each (EmImage). */
    void *texs;
    /** Allocation state of each GS page, indexed from start. */
    TexPage map[512];
    /**
     * Surface type byte of each slot, taken from the texture options; bulletTick reads it to choose ricochet sounds.
     */
    u8 flags[512];
    /** Next free slot, counting down. */
    int nextid;
    /** First GS page of the cache. */
    int start;
    /** Number of GS pages available. */
    int count;
    /** Number of texture slots. */
    int maxtex;
} TexCache;

typedef unsigned long long EmWord;

/**
 * Record of one loaded texture: its size, where it sits in GS memory and the packet that selects it.
 * @behavior emLoadTexture fills it in a slot of TexCache.texs; imageLoad or imageLoadFromMem writes the size, pixel and
 * palette fields through the matching Image layout. pixels and colors point into image loader buffers that the next
 * load reuses.
 */
typedef struct {
    /** width: Image width in pixels. height: Image height in pixels. */
    u16 width, height;
    /** Width rounded up to a power of two, used for upload and halved per mip level. */
    u32 stride;
    /** clampS: Nonzero clamps the texture horizontally. clampT: Nonzero clamps the texture vertically. */
    int clampS, clampT;
    /** GS memory address of a level in blocks, set by emGetNextPos; 0 when it could not be placed. */
    u32 address;
    /** Source pixel data during upload. */
    u8 *pixels;
    /** GS memory address of the palette in blocks. */
    u32 palette;
    /** Source palette data during upload. */
    void *colors;
    /** The slot's prebuilt draw packet in TexCache.entries. */
    u32 *commands;
    /** flags: Bit 0 paletted, bit 1 has mip levels. levels: Number of mip levels uploaded. */
    u8 flags, levels;
    /** Not used by the loader. */
    u16 pad;
} EmImage;

#endif
