#ifndef BOSS_LAYOUT_H
#define BOSS_LAYOUT_H


typedef unsigned int BossWord;
/**
 * View of an EE DMA channel register block that exposes the register at offset 0x80.
 * @behavior dmaSpr and dmaVif1 are hardware channel pointers obtained from sceDmaGetChan; nothing is allocated.
 * bossDmaFromSpr writes the scratchpad source address before starting a transfer.
 * @note Despite the name, offset 0x80 is where the channel block keeps the scratchpad address register, not the memory
 * address register at 0x10.
 */
typedef struct {
    /** The other channel registers, not accessed through this view. */
    unsigned char pad0[128];
    /** Scratchpad address the SPR channel reads from, masked to 28 bits. */
    unsigned int madr;
} DmaChan;

/**
 * View of a player's prop with just its flag word, for per-viewport visibility.
 * @behavior bossMainLoop reaches it through BossPlayer.prop and sets or clears the bit of that player before ticking
 * the player.
 */
typedef struct {
    /**
     * pad: Prop words before the flags. flags: Offset of Prop.flags10; bit 0x1000000 shifted by the player number is
     * cleared in normal views and set in camera mode 2 and on level 6.
     */
    int pad[4], flags;
} BossProp;

/**
 * View of a player record with the viewport, body prop and matrix the frame loop needs.
 * @behavior players is an array with 1820 bytes per player, allocated by the player module; currentplayer points at the
 * one being ticked or drawn. bossMainLoop walks it once to tick and once to draw.
 */
typedef struct {
    /**
     * index: Player number; forced to 3 to set up the blank fourth quarter of a three player screen. left: Viewport
     * left edge in pixels. top: Viewport top edge in pixels. right: Viewport right edge in pixels. bottom: Viewport
     * bottom edge in pixels.
     */
    int index, left, top, right, bottom;
    /** Player data not accessed through this view. */
    unsigned char pad14[364];
    /** The player's prop, or null. */
    BossProp *prop;
    /** Player data not accessed through this view. */
    unsigned char pad184[1372];
    /** Sixteen words copied into the draw list as the view's vector unit matrix. */
    BossWord *matrix;
    /** Rest of the record; keeps the stride at 1820 bytes. */
    unsigned char pad6e4[56];
} BossPlayer;

/**
 * A source chain DMA tag as the frame loop writes it into the display list.
 * @behavior gfxtag is set to the start of the current list buffer each frame and advanced tag by tag; an end tag (id
 * 112) closes the list that the GS thread sends on VIF1.
 */
typedef struct {
    /** Quadwords transferred by the tag. */
    unsigned short qwc;
    /** pad: Not written. id: Tag id byte: 48 references data elsewhere, 112 ends the chain. */
    unsigned char pad, id;
    /** next: Address of the referenced data. reserved: Rest of the quadword; not written. */
    BossWord next, reserved[2];
} BossTag;

/**
 * Hand-over state of one of the two display list buffers between the CPU and GS threads.
 * @behavior dbinfo holds one per buffer. The CPU loop marks a buffer busy while it builds the list, the vertical blank
 * handler picks an idle buffer that is old enough, and the GS thread counts how often it drew it.
 */
typedef struct {
    /** 1 while the CPU is building the list in this buffer, 0 when it may be drawn. */
    int busy;
    /** Frame number at which building started; the older ready buffer is drawn first. */
    int frame;
    /** Times the GS thread has drawn the list, reset to 0 when rebuilt; it stops being drawn from the third time. */
    int count;
} BossDbInfo;

/**
 * Settings of the next game as built from the command line at boot.
 * @behavior bossgameparms is a static block that main fills and passes to gameDeferedReset, which copies it. It is the
 * same block as GameGameParms, with some words under other names.
 */
typedef struct {
    /**
     * players: Number of players, 1 to 4. local: Number of players on this console; differs only with the link cable
     * option. bots: Number of computer characters. numteams: Number of teams; left 0 by the boot code.
     */
    int players, local, bots, numteams;
    /**
     * teams: First five team bytes; not set here. characters: Character id of each slot from byte 21 on; the boot code
     * gives bots 54 or 8, or 69 in slot 0. values: Per-slot bytes summed by the game for computer characters; not set
     * here.
     */
    unsigned char teams[5], characters[28], values[15];
    /**
     * level: Level number to start. pad: Challenge number word; left 0. mode: Game type word; the boot code sets 3.
     * time: Difficulty word; the boot code sets 1. flags: Game option bits; the boot code sets 2. pad2: Warned time
     * word; left 0. limit: Time limit; 0 is none. limit2: Team score limit; 0 is none. rest: Score limit and later
     * words; left 0.
     */
    int level, pad, mode, time, flags, pad2, limit, limit2, rest[4];
} BossParms;

#endif
