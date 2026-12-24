#ifndef LV_LAYOUT_H
#define LV_LAYOUT_H

#include "types.h"

/**
 * Start of the header chunk of a loaded user map, read for the map's music choice.
 * @behavior lvGetTuneNum gets it from mmfileGetInfo on mmtempbuffer when level 100 is loaded; it points into that
 * buffer and owns nothing. The same bytes are written by the map maker through MapHeader.
 * @note The member names are shifted against MapHeader: tune lies on the tileset and lock on the chosen tune number.
 * @hazard mmfileGetInfo returns null for a buffer that is not a valid map, and lvGetTuneNum does not check for it.
 */
typedef struct {
    /** The mode flags and item count words of the header; not read through this type. */
    int pad0[2];
    /** Tileset number of the map (0 to 4); gives the default music track when lock is 0. */
    u16 tune;
    /** Music track saved with the map; nonzero is used as the track number. */
    u16 lock;
} MmFileInfo;

/**
 * Player object as the level loop sees it: screen window, state, prop and view matrix.
 * @behavior The type of currentplayer in lv.c, an overlay on the player record owned by the player system. lv.c reads
 * it each frame to set up and draw that player's view.
 */
typedef struct {
    /** Player number; also the controller number. Player 0 drives the GUI flash. */
    int playernum;
    /** Left edge of the player's screen window in pixels. */
    int x1;
    /** Top edge of the window. */
    int y1;
    /** Right edge of the window. */
    int x2;
    /** Bottom edge of the window. */
    int y2;
    /** Player data not used here. */
    char pad14[276];
    /** Player state code; 4 stops the first person weapon from being drawn. */
    int state;
    /** Player data not used here. */
    char pad12c[84];
    /** The player's own prop in the world. */
    struct LvProp *prop;
    /** Player data not used here. */
    char pad184[1376];
    /** Pointer to the player's 16-word view matrix, copied into the VIF packet after the world is drawn. */
    u32 *matrix;
} LvPlayer;

/**
 * Prop attached to a character, such as a held item, seen only for its flag word.
 * @behavior lvGfx clears bit 0 on the player's own attachments while the world is drawn so that they do not appear in
 * first person, then sets it again. The objects belong to the prop system.
 */
typedef struct {
    /** Object data not used here. */
    int pad[4];
    /** Bit 0 enables drawing; lvGfx saves, clears and restores it. */
    u32 flags;
} LvAttachment;

/**
 * Character record seen only for the three props attached to it.
 * @behavior Reached through LvProp::character; lvGfx reads the pointers to hide the player's own items. Owned by the
 * character system.
 * @note lvGfx restores the right and left flag words it saved, but afterwards sets bit 0 of extra unconditionally,
 * whatever its earlier value was.
 */
typedef struct {
    /** Character data not used here. */
    char pad[332];
    /** Attachment in the right hand, or null. */
    LvAttachment *right;
    /** Character data not used here. */
    char pad150[104];
    /** Attachment in the left hand, or null. */
    LvAttachment *left;
    /** Character data not used here. */
    char pad1bc[40];
    /** Third attachment, or null. */
    LvAttachment *extra;
} LvCharacter;

/**
 * Player prop seen only for its link to the character record.
 * @behavior LvPlayer::prop points at it; lvGfx passes it to bulletMakeAttachedMinesInvisible and follows character. Not
 * owned by the level code.
 */
struct LvProp {
    /** Prop data not used here. */
    char pad[352];
    /** Character record of this prop; dereferenced without a null check. */
    LvCharacter *character;
};

/**
 * DMA tag written at gfxtag to chain a packet into the frame's display list.
 * @behavior lv.c types gfxtag as a pointer to this; it fills the current tag, then advances the pointer. The display
 * list buffer belongs to the display system.
 */
typedef struct {
    /** Length of the referenced packet in quadwords. */
    u16 qwc;
    /** pad: Unused tag byte. id: DMA tag id byte; lv.c writes 0x30, a reference to another address. */
    u8 pad, id;
    /** Address of the referenced packet. */
    void *next;
    /** Upper half of the quadword tag; not written here. */
    int reserved[2];
} LvTag;

#ifdef VERSION_US_1_1
/**
 * Texture preload entry seen for the assigned texture number (US 1.1 only).
 * @behavior lvGfx casts the result of preloadGetTexName to it for the three loading screen images. The entry belongs to
 * the preload list.
 * @hazard The lookup result is not checked for null.
 */
typedef struct {
    /** Preload entry data not used here. */
    int pad[5];
    /** Texture number to select for drawing. */
    int tex;
} LvTexture;

/**
 * View of the global screen window used to lay out the US 1.1 loading screen text.
 * @behavior The type lv_globals.h gives the global window, which window.c defines and fills. Read only.
 */
typedef struct {
    /** Left and right edges; not read here. */
    int pad[2];
    /** Horizontal centre of the window in pixels. */
    int centrex;
    /** Width, half width and top edge; not read here. */
    int reserved[3];
    /** bottom: Bottom edge of the window. centrey: Vertical centre of the window. */
    int bottom, centrey;
    /** Remaining window.c members; not accessed here. */
    int rest[16];
} LvWindow;

#endif

/**
 * World position of a looping ambient sound of a level.
 * @behavior The level11Ambient, level21Ambient and level17Ambient objects are constants of this type; lv.c copies one
 * to the stack and passes it to soundStartLoopRange.
 */
typedef struct {
    /** x, y and z in world units. */
    float coords[3];
} LvSoundPosition;

#endif
