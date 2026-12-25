#ifndef BOSS_LAYOUT_H
#define BOSS_LAYOUT_H

#include "dmatag.h"

typedef unsigned int BossWord;
/**
 * Register block of one Emotion Engine DMA channel up to the scratchpad address register, each register on its own
 * 16-byte boundary.
 * @behavior dmaSpr and dmaVif1 are hardware channel pointers obtained from sceDmaGetChan; nothing is allocated.
 * bossDmaFromSpr writes the scratchpad address before starting a transfer.
 */
typedef struct {
    /** CHCR register: direction, mode, tag transfer and start bits; boot clears the tag transfer bit of VIF1. */
    unsigned int chcr __attribute__((aligned(16)));
    /** MADR register, the memory address. */
    unsigned int madr __attribute__((aligned(16)));
    /** QWC register, the transfer size in quadwords. */
    unsigned int qwc __attribute__((aligned(16)));
    /** TADR register, the address of the source chain tag. */
    unsigned int tadr __attribute__((aligned(16)));
    /** ASR0 register, the first saved tag address of the source chain call stack. */
    unsigned int asr0 __attribute__((aligned(16)));
    /** ASR1 register, the second saved tag address of the source chain call stack. */
    unsigned int asr1 __attribute__((aligned(16)));
    /** SADR register at offset 0x80: the scratchpad address the SPR channel reads from, masked to 28 bits. */
    unsigned int sadr __attribute__((aligned(128)));
} DmaChan;

/**
 * The leading words of a player's prop, up to its state bits, for per-viewport visibility.
 * @behavior bossMainLoop reaches it through BossPlayer.prop and sets or clears the bit of that player before ticking
 * the player.
 */
typedef struct {
    /** extref: Setup file reference number. id: Index into proptable. type: Prop kind. room: Current room number. */
    int extref, id, type, room;
    /**
     * State bits of Prop.flags10; bit 0x1000000 shifted by the player number is cleared in normal views and set in
     * camera mode 2 and on level 6.
     */
    unsigned int flags10;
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
 * A source chain DMA tag of the display list; bossMainLoop writes id 48 to send data at next and 112 to close the list
 * that the GS thread sends on VIF1.
 */
typedef DmaTag BossTag;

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
 * @behavior bossgameparms is a static block that main fills and passes to gameDeferedReset, which copies it. It has
 * the layout of GameGameParms.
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
     * levelnum: Level number to start. challenge: Challenge number; left 0. gametype: Game type; the boot code sets 3.
     * difficulty: The boot code sets 1. flags: Game option bits; the boot code sets 2.
     */
    int levelnum, challenge, gametype, difficulty, flags;
    /** timeWarned: Time warnings given. timeLimit: 0 is none. teamScoreLimit: 0 is none. scorelimit: 0 is none. */
    int timeWarned, timeLimit, teamScoreLimit, scorelimit;
    /** One flag per team 1 to 5; left 0. */
    unsigned char active[5];
    /** Sum of values over the bots; left 0. */
    int total;
} BossParms;

#endif
