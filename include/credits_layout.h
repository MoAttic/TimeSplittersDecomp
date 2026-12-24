#ifndef CREDITS_LAYOUT_H
#define CREDITS_LAYOUT_H

/**
 * Texture coordinate quadword of one tunnel vertex.
 * @behavior Stored in TunnelData and sent to the vector unit by reference. creditsSetQuad sets q and w; creditsSetST
 * rewrites s and t every tick to scroll the layers.
 */
typedef struct { float s, t, q, w; /**< s and t are the texture coordinates (s includes the layer's scroll offset); q and w are always 1. */ } CreditST;

/**
 * One slice of the scrolling credits tunnel: vertices, texture coordinates and colours for 3 layers of 12 quads.
 * @behavior creditsReset allocates and zeroes an array of 40 slices. creditsRestartTunnel links them and builds their
 * geometry; creditsBgTick recycles the slice behind the camera to the head of the list. The draw code references xyzw,
 * st and col directly from the DMA list, so the array MUST stay valid until that list is consumed. creditsEnd only
 * drops currenttunneldata.
 * @invariant The list starting at tunnelDataHead is ordered from the farthest section to the nearest.
 */
typedef struct TunnelData {
    /**
     * Vertex positions indexed by layer, quad around the ring, vertex (0 and 1 on the first slice end, 2 and 3 on the
     * second) and component.
     */
    float xyzw[3][12][4][4];
    /** Texture coordinates indexed by layer, quad and vertex. */
    CreditST st[3][12][4];
    /**
     * Packed vertex colours indexed by layer, quad and vertex: red in the low byte, then green, blue and alpha. The
     * alpha is rewritten each tick to fade with distance.
     */
    unsigned int col[3][12][4];
    /** Next nearer slice, or null on the tail, which is the candidate for recycling. */
    struct TunnelData *next;
    /** Distance index of the slice along the tunnel; one section is 5 units of depth. */
    int section;
    /** Not accessed; pads the slice to a multiple of 16 bytes. */
    unsigned char pad2[8];
} TunnelData;

/**
 * One entry of the US 1.1 credits script: a text line, a vertical gap, a page break or the end marker.
 * @behavior The creditsText table is static data declared with this type in the US 1.1 build, whose id is a string
 * pointer. The text tick and draw functions only read it. Entries up to a page break form one page.
 */
typedef struct { int height; /**< For type 0 the vertical gap in pixels; for text lines the font number passed to textSelect. */ int fg; /**< Text colour. */ int bg; /**< Outline colour; 0 draws the line without an outline. */ int type; /**< 0 gap, 1 left aligned at x 64, 2 centred on x 320, 3 right aligned at x 580, 4 end of page, -1 end of script. */ int id; /**< Address of the line's string. */ float wait; /**< Seconds before the page starts to appear; read from the page-break entry. */ float time; /**< Seconds the page holds still; read from the page-break entry. */ } CreditsTextEntry;

/**
 * Control point of the credits tunnel path: centre offset, ring radius and one colour per layer.
 * @behavior The static table tunnel holds 54 points whose colours creditsBgReset randomises. getCreditTunnelSection
 * writes an interpolated point, with halved colours, into a caller-owned instance.
 */
typedef struct {
    /**
     * Elements 0 and 1 are the horizontal and vertical centre offsets; element 2 is the ring radius before the layer
     * multiplier.
     */
    float pos[3];
    /**
     * Layer colours of a tunnel point, addressable as nine words or as three RGB triples.
     * @behavior The interpolation and randomising code index data; the quad builder reads rgb. Both names cover the
     * same storage.
     */
    /** Three RGB colours, one per tunnel layer. */
    union {
        /** Flat view: red, green, blue for layer 0, then layers 1 and 2. */
        int data[9];
        /**
         * Red, green and blue components of one tunnel layer colour.
         * @behavior Read by creditsSetQuad, which packs the three components into a vertex colour word.
         */
        /** Per-layer view, indexed by layer. */
        struct { int red, green, blue; /**< Red, green and blue levels, each in the low byte. */ } rgb[3];
    } channels;
} TunnelPoint;

/**
 * Screen window record used by the credits to set its clip rectangle and centre its pages.
 * @behavior The window module owns and updates the single global instance; the credits code only reads it. The layout
 * MUST match the window module's definition.
 */
typedef struct { int x0, x1, xc, w, hw; /**< Active window left, right, centre, width and half width in pixels. */ int y0, y1, yc, h, hh; /**< Active window top, bottom, centre, height and half height in pixels. */ int sx0, sx1, sxc, sw, shw; /**< Full screen left, right, centre, width and half width. */ int sy0, sy1, syc, sh, shh; /**< Full screen top, bottom, centre, height and half height. */ float xscale, yscale; /**< Active width and height as fractions of the full screen (xscale, yscale). */ int xwide, ywide; /**< xwide and ywide are set to 1 by windowSet when there are two or more local players, and cleared by a restart. */ } Window;

/**
 * View of a preload queue entry that exposes the texture number assigned to a queued credits texture.
 * @behavior creditsBgReset obtains the entry with preloadGetTexName and reads texnum. The preload module owns the
 * entry. The offset matches the loaded word of Preload, which the texture loader writes.
 * @invariant The three tunnel textures MUST have been queued by creditsPreload first, since the lookup result is not
 * checked.
 */
typedef struct { unsigned char pad0[20]; /**< Not accessed; covers the earlier words of the preload entry. */ int texnum; /**< Texture number, used as the index into the credits texture buffer. */ } CreditsPreloadTex;

#ifndef VERSION_US_1_1
/**
 * One entry of the localised credits script, naming its line by language string index.
 * @behavior The creditsText table of the US 2.0 and EU builds is static data of this type, read by the text tick and
 * draw functions. Entries up to a page break form one page.
 */
typedef struct { int height; /**< For type 0 the vertical gap in pixels; for text lines the font number passed to textSelect. */ int fg; /**< Text colour. */ int bg; /**< Outline colour; 0 draws the line without an outline. */ int type; /**< 0 gap, 1 left aligned at x 64, 2 centred on x 320, 3 right aligned at x 580, 4 end of page, -1 end of script. */ short id; /**< Index into the current language string table. */ short pad12; /**< Not read; initialised to 0 in the table. */ float wait; /**< Seconds before the page starts to appear; read from the page-break entry. */ float time; /**< Seconds the page holds still; read from the page-break entry. */ } LocalizedCreditsTextEntry;
#endif

/**
 * DMA source-chain tag written by the credits tunnel renderer to reference a block of data.
 * @behavior creditRef fills the tag at gfxtag and advances the pointer. The referenced data is not copied and MUST stay
 * unchanged until the DMA list has been sent.
 */
typedef struct { unsigned short qwc; /**< Number of quadwords to transfer. */ unsigned char pad, id; /**< Not written by the credits code. */ void *addr; /**< Address of the referenced data. */ int rest[2]; /**< Not written; completes the 16-byte tag. */ } CreditTag;

/**
 * One 40-byte slot of the texture buffer, of which the credits use only the kick packet pointer.
 * @behavior Indexed by texture number from the current frame's buffer. The buffer is owned by the display system.
 */
typedef struct { int pad[8]; /**< Not accessed through this type. */ void *kick; /**< DMA data of 8 quadwords that selects the texture. */ int end; /**< Not accessed through this type; fixes the slot stride. */ } CreditTexture;

/**
 * View of the current texture buffer that exposes its table of texture slots.
 * @behavior Reached through thistexbuf while the tunnel is drawn. The credits neither allocate nor free it.
 */
typedef struct { int pad; /**< Not accessed through this type. */ CreditTexture *tex; /**< Texture slot table indexed by texture number. */ } CreditBuffer;

#endif
