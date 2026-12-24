#ifndef HUD_LAYOUT_H
#define HUD_LAYOUT_H

#include "types.h"

/**
 * Per-player HUD state: pickup message, health meter memory, flash timers, score popup and banner message.
 * @behavior hudparms holds one 352-byte record for each of 4 players. hudRestart zeroes all of them; hudTick and hudGfx
 * advance and draw them. The player and prop code write the same array through their own views.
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
    /** Frames left to show the message in hdr. */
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
 * View of the player record with the number, position, heading and death state the HUD reads.
 * @behavior Reached through currentplayer while each local player's HUD is ticked and drawn; read only.
 */
typedef struct {
    /** Player number, index into hudparms. */
    int id;
    /** Not accessed through this type. */
    int hdr[34];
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
} HudPlayer;

/**
 * View of the selected font that exposes its line height.
 * @behavior Reached through curfont, which textSelect changes; the HUD only reads it.
 */
typedef struct {
    /** Not accessed through this type. */
    int hdr[3];
    /** Line height in pixels; halved when bit 1 of fontflags is set. */
    int h;
} HudFont;

/**
 * One 40-byte texture buffer slot, of which the HUD reads the dimensions.
 * @behavior Indexed by texture number from the current texture buffer; owned by the display system.
 */
typedef struct {
    /** Texture width in texels. */
    u16 w;
    /** Texture height in texels; the HUD draws at half this height. */
    u16 h;
    /** Not accessed; fixes the slot stride. */
    int pad[9];
} HudTexInfo;

/**
 * View of a prop that exposes its attached game record.
 * @behavior Used for the player's own prop, whose record is its character record, and for the carried bag prop. The
 * prop system owns both.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[88];
    /** Attached game record. */
    void *data;
} HudProp;

/**
 * View of a carried bag's record that exposes its team.
 * @behavior Reached from the bag prop's data when drawing the bag icon; read only.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[4];
    /** Owning team number, starting at 1; picks the icon tint in team games. */
    int team;
} HudBagData;

/**
 * View of the player's character record that exposes the carried bag.
 * @behavior Cast from the player prop's data when drawing the bag icon; read only.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[121];
    /** Bag prop being carried, or null. */
    HudProp *bagprop;
} HudPlayerData;

/**
 * View of the player record that exposes the player's prop.
 * @behavior The HUD casts currentplayer to this to reach the character record and health. The player does not change
 * while the HUD is drawn.
 */
typedef struct {
    /** Not accessed through this type. */
    int hdr[96];
    /** The player's prop; its float at offset 520 is the health from 0 to 1. */
    HudProp *prop;
} HudPlayerFull;

/**
 * View of a preload entry that exposes the texture number assigned to a queued texture.
 * @behavior hudRestart looks entries up by name with preloadGetTexName; the preload module owns them.
 * @invariant hudPreload MUST have queued every name looked up, since the result is not checked for null.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[5];
    /** Texture number; the loaded word of the preload entry. */
    int tex;
} HudTexName;

/**
 * View of one 400-byte gun definition with its ammunition type and clip capacity.
 * @behavior guns is indexed by the gun type held in a hand; the HUD only reads it.
 */
typedef struct {
    /**
     * Four unused words here, then ammo (ammunition type index), capacity (clip size; the clip count is drawn only when
     * positive) and the unused rest.
     */
    int pad[4], ammo, capacity, rest[94];
} HudGun;

/**
 * One prop entry of an arcade level setup, scanned to choose the bag icon.
 * @behavior Part of the level data returned by lvGetARCADESetup; read only.
 */
typedef struct {
    /**
     * flags holds the creation flags; id the prop number (324 to 337 pick an icon); type the entry kind, where 1 is
     * inspected; the other words are not accessed.
     */
    int flags, id, type, pad[9];
} HudItem;

/**
 * View of an arcade level setup that exposes its prop list.
 * @behavior Returned by lvGetARCADESetup during hudPreload; the level data owns it.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad[4];
    /** Array of prop entries. */
    HudItem *items;
    /** Number of entries in items. */
    int count;
} HudSetup;

/**
 * View of the player's character record with the colour and score shown in the score boxes.
 * @behavior Cast from the player prop's data while score boxes are drawn; read only.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[5];
    /** Packed player colour used as the box background. */
    u32 col;
    /** Not accessed through this type. */
    int pad18[56];
    /** Last-stand score. */
    int score;
} HudLSData;

/**
 * View of a prop's flags and position for radar plotting.
 * @behavior Characters, bags and the escort are plotted from it; the prop system owns the props.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad[4];
    /** Prop flags; bit 1 marks a bag that is shown. */
    u32 flags;
    /** Not accessed through this type. */
    int pad14[7];
    /** World position. */
    float pos[3];
} RadarProp;

/**
 * View of a 4624-byte character record with the data the radar needs.
 * @behavior chrinfo indexed by character number; hudRadarGfx reads one per player and computer character.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad[5];
    /** Blip colour used in team games. */
    u32 colour;
    /** Not accessed through this type. */
    u8 pad18[2692];
    /** The character's AI state word; 0 means inactive and is not plotted. */
    int active;
    /** Not accessed through this type. */
    u8 padAA0[300];
    /** The character's prop. */
    RadarProp *prop;
    /** Not accessed through this type; fixes the record stride. */
    u8 padBD0[1600];
} RadarChr;

/**
 * View of the escort table that exposes the first escorted prop.
 * @behavior escort is owned by the enemy module; the HUD reads the first entry for the radar blip and the escort health
 * bar.
 */
typedef struct {
    /** Escorted prop, or null. */
    RadarProp *prop;
    /** Not accessed through this type. */
    int pad[4];
} HudEscort;

extern HudEscort escort;

/**
 * View of the current texture buffer that exposes its slot table.
 * @behavior Reached through thistexbuf while drawing; owned by the display system.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0;
    /** Array of texture slots indexed by texture number. */
    HudTexInfo *texinfos;
} HudTexBuf;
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
 * One weapon combination as the HUD reads it; the words are 32-bit in US 1.1 and 16-bit in the other builds.
 * @behavior guncombos is a static table indexed by combo number; hudPreload reads it to queue ammunition icons.
 */
typedef struct {
    /**
     * pad is the combo rank, left and right the gun type of each hand and unused is not read; the HUD reads only right.
     */
    int pad, left, right, unused;
} HudCombo;
#endif
#if !(defined(VERSION_US_1_1))
/**
 * One weapon combination as the HUD reads it; the words are 32-bit in US 1.1 and 16-bit in the other builds.
 * @behavior guncombos is a static table indexed by combo number; hudPreload reads it to queue ammunition icons.
 */
typedef struct {
    /**
     * pad is the combo rank, left and right the gun type of each hand and unused is not read; the HUD reads only right.
     */
    short pad, left, right, unused;
} HudCombo;
#endif
/**
 * Ammunition type table entry giving its HUD icon.
 * @behavior ammoinfo is a static table indexed by ammunition type; hudPreload queues the icons it names.
 */
typedef struct {
    /** Not accessed by the HUD; the gun module keeps the ammunition limit here. */
    int pad;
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

#endif
