#ifndef ZBTEST_LAYOUT_H
#define ZBTEST_LAYOUT_H

/**
 * View of the shared torch prop whose instance is repositioned and drawn once per queued torch.
 * @behavior torchprop is only read by torchGfx on US 1.1.
 * @hazard Nothing in the sources or listed assembly assigns torchprop, so torchGfx would dereference null; no caller of
 * zbtestDrawTorch was found to queue a torch.
 */
typedef struct {
	/** Prop words ahead of the instance. */
	int pad[8];
	/** Model instance drawn with obInstGfx. */
	void *inst;
	/** Prop words ahead of the position. */
	int pad2[3];
	/** Start point, declared with y and z. */
	float x, y, z;
	/** Prop words ahead of the end values. */
	int pad3[3];
	/** End point x and y of the torch, copied from Torch. */
	float dx, dy;
	/** Prop words ahead of the third end value. */
	int pad4[2];
	/** End point z. */
	float dz;
} TorchProp;

/**
 * One depth test sample of a glow: the screen depth buffer position to read, the expected depth and its weight.
 * @behavior zbval holds three rotating buffers of groups of nine samples, allocated at level reset. They are added one
 * frame, filled from the copied depth buffer later and read when visibility is queried.
 * @invariant player is -1 in unused samples.
 */
typedef struct {
	/** Player number of the view, or -1 when unused. */
	int player;
	/** First identifier of the glow, matched by zbtestGetVisibleBias. */
	int tagA;
	/** Second identifier of the glow. */
	int tagB;
	/** Byte offset of the pixel in the 16 bit depth buffer copy. */
	int vram;
	/** Despite the name, the expected depth of the glow given when the point was added. */
	unsigned short prevDepth;
	/** Depth read from the buffer copy; the sample passes when z minus the expected depth is below z squared / 65536. */
	unsigned short z;
	/** Amount added to the visibility when the sample passes. */
	int weight;
} ZBPoint;

/**
 * One queued screen space glow sprite for the current frame.
 * @behavior Appended by zbtestDrawGlow to the static glows array (at most 60), drawn by zbtestGfx for the matching
 * player and dropped when the draw pointer advances.
 */
typedef struct {
	/** Player number whose view shows it. */
	int player;
	/** Never written or read; keeps the later fields in place. */
	int tagA;
	/** Second argument of zbtestDrawGlow; stored but not read. */
	int tagB;
	/** Screen x of the centre. */
	float x;
	/** Screen y of the centre. */
	float y;
	/** Half width in pixels; the height is scaled by the aspect factor. */
	int size;
	/** Packed RGBA colour; unless its colour part is 0x7f7f7f a smaller white glow with the same alpha is drawn on top. */
	unsigned int col;
} Glow;

/**
 * One queued lens flare for the current frame.
 * @behavior Appended by zbtestDrawFlareFx to the static flares array (at most 12) and drawn by zbtestGfx through
 * flareGfx.
 */
typedef struct {
	/** Player number whose view shows it. */
	int player;
	/** Flare type, an index into flaredata; level 13 forces type 2. */
	int tagA;
	/** World x. */
	float x;
	/** World y. */
	float y;
	/** World z. */
	float z;
	/** Peak alpha, scaled by how close the flare is to the screen centre. */
	int weight;
} FlareFx;

/**
 * One queued torch given by two world points.
 * @behavior Appended by zbtestDrawTorch to torches and drawn by zbtestGfx. The capacity is 40 on US 1.1 and 0
 * elsewhere; on the other builds the array storage holds the depth copy packets instead.
 */
typedef struct {
	/** Player number whose view shows it. */
	int player;
	/** Second argument of zbtestDrawTorch; stored but not read. */
	int tagA;
	/** First point, declared with y and z. */
	float x, y, z;
	/** Second point, declared with dy and dz. */
	float dx, dy, dz;
} Torch;

typedef unsigned long GSWord;

/**
 * DMA packet that makes the GS send a frame or depth buffer rectangle back to memory.
 * @behavior Built by sjeStoreImage in one of two 112 byte buffers that zbtestCopyZB alternates, then sent over the VIF1
 * channel.
 * @hazard The buffer is read by DMA after FlushCache, so it MUST NOT be reused before the transfer ends.
 */
typedef struct {
    /** VIF codes of the first quadword, ending in a direct transfer of 6 quadwords. */
    unsigned int tag[4];
    /**
     * GIF tag and address and data pairs setting the source buffer, position, size, a signal and the local to host
     * transfer direction.
     */
    GSWord data[12];
} ImagePacket;

typedef unsigned int ImageQuad __attribute__((mode(TI)));

/**
 * Static description of one lens flare type as a chain of up to ten textured sprites.
 * @behavior The flaredata table has three types; flareGfx reads it.
 * @invariant count MUST NOT exceed 10.
 */
typedef struct {
	/** Number of sprites. */
	int count;
	/**
	 * offset: Position of each sprite along the line from screen centre to the light, as a multiple of the light position.
	 * scale: Size factor of each sprite (times 256 pixels, adjusted for field of view).
	 */
	float offset[10], scale[10];
	/** Index into flareTextureNum for each sprite. */
	int tex[10];
	/** Colour of each sprite as red, green, blue from 0 to 1. */
	float rgb[10][3];
} FlareData;

/**
 * View of a texture table entry giving the size of the glow texture.
 * @behavior Entry of the current texture buffer, selected by the glow texture number; read only.
 */
typedef struct {
    /** Texture width in texels; declared with h, the height. */
    unsigned short w, h;
    /** Rest of the entry; keeps the 40 byte stride. */
    int pad[9];
} GlowTexInfo;

/**
 * View of the current texture buffer exposing its table of texture entries.
 * @behavior Reached through thistexbuf, owned by the texture system.
 */
typedef struct {
    /** Leading word, not accessed through this type. */
    int pad;
    /** Array of 40 byte texture entries indexed by texture number. */
    GlowTexInfo *texinfos;
} GlowTexBuffer;

#endif
