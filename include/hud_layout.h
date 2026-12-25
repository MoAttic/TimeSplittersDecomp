#ifndef HUD_LAYOUT_H
#define HUD_LAYOUT_H

#include "types.h"

#include "em_layout.h"
#include "enemy_layout.h"
#include "gui_layout.h"
#include "lvsetup_layout.h"
#include "preload_layout.h"
#include "prop_layout.h"

/**
 * Per-player HUD state: pickup message, health meter memory, flash timers, score popup and banner message.
 * @behavior hudparms holds one 352-byte record for each of 4 players. hudRestart zeroes all of them; hudTick and hudGfx
 * advance and draw them. propDamage raises painTimer in proportion to damage, capped at 600 (500 in the EU build). The player code writes
 * the same array through its own view.
 */
typedef struct {
    /** Short message text, up to 255 characters, drawn while flashTimer runs; written by playerMessage. */
    u8 hdr[256];
    /** Health value held from before the current hit, drawn as the highlighted part of the health meter. */
    float health;
    /**
     * flash is the intensity of that highlight (127 on a new hit, counting down, -1 when idle); lastPain is painTimer
     * as last seen, used to detect a new hit.
     */
    int flash, lastPain;
    /** Frames left of the pain screen flash and highlighted health meter. */
    int painTimer;
    /** Frames left to show the message. */
    int flashTimer;
    /** Frame counter of the sliding score popup; 0 when hidden. */
    int scoretime;
    /** Length in frames of the score popup, set by hudShowScore. */
    int scoreval;
    /** Banner message set by hudMessage; a newline separates lines. */
    char msg[63];
    /** Terminator byte after msg, cleared after each copy. */
    u8 msgend;
    /** Frames the banner has been shown; 0 when there is none. */
    int msgtimer;
} HudParms;

/**
 * View of the player record with the number, position, heading, death state and prop the HUD reads.
 * @behavior Reached through currentplayer while each local player's HUD is ticked and drawn; read only.
 */
typedef struct {
    /** Player number, index into hudparms. */
    int id;
    /** Not accessed through this type. */
    int pad4[34];
    /** World position, the centre of the radar. */
    float pos[3];
    /** Not accessed through this type. */
    int pad98[31];
    /** View heading in degrees, used to rotate the radar. */
    float heading;
    /** Not accessed through this type. */
    int pad118[4];
    /** Death state; 4 hides the meters and weapon display and holds painTimer at its maximum. */
    int deathState;
    /** Not accessed through this type. */
    int pad12c[21];
    /** The player's prop; its scale is the health from 0 to 1 and its door word the character record. */
    Prop *prop;
} HudPlayer;

/**
 * The selected font, of which the HUD reads the line height in h.
 * @behavior Reached through curfont, which textSelect changes; the HUD only reads it. The height is halved when bit 1
 * of fontflags is set.
 */
typedef Font HudFont;


/**
 * A prop as the HUD reads it: flags, position, health and attached record.
 * @behavior Used for the player's own prop, whose door word is its character record, the carried bag prop, and the
 * characters, bags and escort plotted on the radar. The prop system owns them.
 */
typedef Prop HudProp;





/**
 * A gun definition as the HUD reads it: the ammunition type in slot, and clipsize.
 * @behavior guns is indexed by the gun type held in a hand; the HUD only reads it. It shares the enemy module's view
 * because GunInfo's header includes this one through player_layout.h.
 */
typedef DieGun HudGun;





/**
 * The character record as the radar reads it: colour, AI state and prop.
 * @behavior chrinfo indexed by character number; hudRadarGfx reads one per player and computer character. A behavior of
 * 0 means inactive and is not plotted.
 */
typedef EnemyChr RadarChr;


/**
 * The current texture buffer, whose texs table of EmImage records the HUD indexes by texture number.
 * @behavior Reached through thistexbuf while drawing; owned by the display system. The HUD draws each image at half its
 * height.
 */
typedef TexCache HudTexBuf;
/**
 * Screen window record the HUD uses to lay itself out for full or split screen.
 * @behavior The window module owns and updates the single global; the HUD only reads it.
 */
typedef struct {
    /** Active window left, right, centre, width and half width in pixels. */
    int x0, x1, xc, w, hw;
    /** Active window top, bottom, centre, height and half height in pixels. */
    int y0, y1, yc, h, hh;
    /** Full screen left, right, centre, width and half width. */
    int sx0, sx1, sxc, sw, shw;
    /** Full screen top, bottom, centre, height and half height. */
    int sy0, sy1, syc, sh, shh;
    /** Window size as fractions of the full screen (xscale, yscale); yscale places the ammo counter. */
    float xscale, yscale;
    /** xwide and ywide are 1 with two or more local players; the HUD uses them to shrink margins and meters. */
    int xwide, ywide;
} HudWindow;
#ifdef VERSION_US_1_1
/**
 * One weapon combination; the words are 32-bit in US 1.1 and 16-bit in the other builds.
 * @behavior guncombos is a static table indexed by combo number; hudPreload reads it to queue ammunition icons.
 */
typedef struct {
    /** rank: Combo rank. left: Gun type of the left hand. right: Gun type of the right hand. name: Combo name. */
    int rank, left, right, name;
} HudCombo;
#else
/**
 * One weapon combination; the words are 32-bit in US 1.1 and 16-bit in the other builds.
 * @behavior guncombos is a static table indexed by combo number; hudPreload reads it to queue ammunition icons.
 */
typedef struct {
    /** rank: Combo rank. left: Gun type of the left hand. right: Gun type of the right hand. name: Combo name. */
    short rank, left, right, name;
} HudCombo;
#endif
/**
 * Ammunition type table entry giving its HUD icon.
 * @behavior ammoinfo is a static table indexed by ammunition type; hudPreload queues the icons it names.
 */
typedef struct {
    /** Limit on carried rounds of the type; read by the gun module, not the HUD. */
    int max;
    /** Texture file name of the icon, or null for no icon. */
    char *icon;
} HudAmmo;
/**
 * One radar blip in polar form relative to the player.
 * @behavior hudRadarGfx refills the spots array every frame and then draws it.
 */
typedef struct {
    /**
     * angle is the bearing in radians relative to the heading; distance is in units of 50 world units, clamped to 1
     * when drawn.
     */
    float angle, distance;
    /** Blip colour; 0 hides the blip. */
    u32 colour;
} RadarSpot;

/* The enemy module owns the escorted props. */
extern HudProp *escort[5];

#endif
