#ifndef FRONT_MPG_LAYOUT_H
#define FRONT_MPG_LAYOUT_H

#include "cam_layout.h"
#include "chr_layout.h"
#include "credits_layout.h"
#include "dmatag.h"
#include "gui_layout.h"
#include "prop_layout.h"
#include "types.h"

/**
 * 40-byte record holding the state of a message zoom box, also the type through which the front end reads page
 * definitions.
 * @behavior A page definition is a 16-byte FrontMpgPageDef record; PageInfo.def and FrontState.nextpage address it
 * through this type and use only those first 16 bytes. The zoomboxes array, owned by zoombox.c as ZoomboxState, is read
 * through this type to place message text.
 * @note For a zoom box, tick, draw, firstbox with pad0a, and drawAfter are its target rectangle x0, y0, x1, y1.
 */
typedef struct {
    /** Page: per-frame function, called with the page. Zoom box: target x0. */
    void *tick;
    /** Page: draw function run before the page boxes. Zoom box: target y0. */
    void *draw;
    /**
     * Page: box focused on entry; pageIn writes the current focus back so that it is restored. Some pages also reuse it
     * to keep the chosen game mode or player count.
     */
    u16 firstbox;
    /** Unused half of a page definition; the upper half of zoom box x1. Not accessed. */
    u16 pad0a;
    /** Page: draw function run after the page boxes. Zoom box: target y1. */
    void *drawAfter;
    /** Zoom box fill colour; not used by page definitions. */
    int fill;
    /** Zoom box current left edge in pixels. */
    int x;
    /** Zoom box current top edge in pixels. */
    int y;
    /** Zoom box current width. */
    int w;
    /** Zoom box current height. */
    int h;
    /** Zoom box animation frames left; the message text is drawn only once it is 0. */
    int closing;
} PageDef40;

/**
 * One entry of a player's open page stack, the multiplayer view of a front end Page.
 * @behavior Filled by frontTick from the definition requested with frontPageSet; lives in static page storage while the
 * page is open. Page tick and draw functions receive it.
 */
typedef struct {
    /** Static definition of the page, a FrontMpgPageDef. */
    PageDef40 *def;
    /** Id of the focused box; 0 for none, 0xffff when the pointer is over no box. */
    u16 cur;
    /** The page's selected word (Page.selected); not used by the multiplayer front end. */
    s16 selected;
    /** Boxes of the page inside the player's box pool, rebuilt every tick. */
    void *boxes;
    /** Number of boxes; page ticks set it from stdMenumake. */
    int numboxes;
} PageInfo;

/**
 * Per-player front end state, the multiplayer view of FrontDef.
 * @behavior The front global points at one of four static records; frontSet switches players. frontControlsTick
 * refreshes the input fields each tick.
 */
typedef struct {
    /** Index of the player, also the controller read for it. */
    int activePlayer;
    /** The player's page stack. */
    PageInfo *pages;
    /** The player's box pool (FrontDef.boxes); not accessed through this type. */
    void *boxes;
    /**
     * 1 pointer focus enabled, 2 stick moves the pointer, bits 2 to 5 (4, 8, 16, 32) up, down, left and right presses
     * with auto repeat, bits 6 to 9 the same directions held.
     */
    int flags;
    /** Signed auto repeat counter; value items step by it shifted right by 5, so holding longer changes faster. */
    int joyhold;
    /** Number of open pages; lowering it closes the top page. */
    int numpages;
    /** FrontMpgPageDef waiting to be installed, or null. */
    PageDef40 *nextpage;
    /** nextpageIdx: Page slot for nextpage. mouseX: Pointer position across. mouseY: Pointer position down. */
    int nextpageIdx, mouseX, mouseY;
    /** Box draw callback (FrontDef.onDraw); frontmpgReset clears it. */
    int pageState;
} FrontState;

/**
 * Message box of one player: its text, wait function and result.
 * @behavior Static, one per player. frontStartMessage fills it and opens message_page; messagePageTick polls func until
 * it returns nonzero and then closes the page.
 */
typedef struct {
    /** Copy of the message, at most 1023 characters and a terminator. */
    u8 text[1024];
    /** Wait function; null selects a test for the confirm or cancel button. */
    int (*func)(int);
    /** Packed text colour. */
    int colour;
    /** Argument of func; the controller index for the default test, and the pad cleared on closing. */
    int arg;
    /** Last result of the wait function; nonzero closes the box. */
    int state;
} MsgBox;

/**
 * Global state of the multiplayer front end: mode selection, progress of memory card work and match choices.
 * @behavior The single mpg object, zeroed by frontmpgMake at boot. It survives matches so that the menu returns to the
 * last mode.
 */
typedef struct {
    /**
     * Where the front end resumes: 0 boot, 1 demo, 2 story, 3 arcade, 4 challenge, 5 map editor, 6 the extra level 105.
     */
    int lastMode;
    /**
     * 1 card operation running, 2 prompt shown, 4 and 8 retry card operation, 0x10 sample maps, 0x20 card changed, 0x40
     * arcade cheats page, 0x80 map loaded, 0x100 title bar shown, 0x200 all players ready, 0x10000 stats page wanted.
     */
    int stateFlags;
    /**
     * Sign on: per player 2 item selectable, 8 deletable profile focused. Level pages: playerFlags[0] 0x10 and 0x20
     * mean a previous and next choice exists.
     */
    int playerFlags[4];
    /** Frames left before an idle card load window closes. */
    int messageTimer;
    /** Highlighted game type: 2 story, 3 arcade, 4 challenge. */
    int gamemode;
    /** Selected story level, index 0 to 8 into storydata. */
    int story_lvl;
    /** Index into arcadelevels, 0 to 18; 18 is a custom map. */
    int arcadeIdx;
    /** Level number of the arcade choice. */
    int arcadeLevel;
    /** Selected challenge, 0 to 26. */
    int challenge;
    /** Arcade game mode: 1 bag tag, 2 capture the flag, 3 deathmatch, 4 escort, 5 knockout, 6 last stand. */
    int selectedMode;
    /** Frames of inactivity left before a demo starts. */
    int demotimer;
    /** Number of game modes listed for the arcade level. */
    int modeCount;
    /** One boolean per team 0 to 3, computed by checkAllowedTeams from the mode and map. */
    u8 allowedteams[4];
} MpgState;

/**
 * A preview character's data block, of which the front end uses the type and facing.
 * @behavior Reached through the door word of a preview prop; the block is owned by the character prop created by chrNew.
 */
typedef CnChr CharData;

/**
 * View of the record at offset 0x58 of an object instance, of which the front end reads one mode word.
 * @behavior Reached through FrontAnimOb.state on a preview character; read only.
 */
typedef struct {
    /** Three words at the offsets of Skeleton p0, p4 and flag; not accessed. */
    int kind[3];
    /** Selects the pose time given to the hand-held stage prop: 0 gives 1.05, nonzero 1.0919894. */
    int mode;
} FrontAnimState;

/**
 * Front end view of the object instance of a preview character, weapon or stage prop.
 * @behavior Created with the prop by obInstNew. animTick reads the animation position and adjusts speed and part
 * visibility.
 */
typedef struct {
    /** Model pointer of the instance; instances sharing it share textures, which are freed with the last one. */
    int id;
    /** Not accessed. */
    u8 pad4[84];
    /** Animation record of the instance. */
    FrontAnimState *state;
    /** Per instance table; entries 6 and 7 give the attach index used to hang weapons on a character. */
    int *parts;
    /** Number of the animation playing. */
    int anim;
    /** Position in the animation; compared with time windows to time muzzle flashes and props. */
    float frame;
    /** animPos: Root position sampled from the animation. animPrev: Previous sample. Not accessed. */
    float animPos[3], animPrev[3];
    /** Position offset of the animation, rotated by the heading and added to the prop position when drawing. */
    float offset[3];
    /** Playback speed; 0 means stopped. */
    float speed;
    /** Not accessed. */
    u8 pad90[148];
    /** Part visibility mask (ObInstance.flags); bit 0 shows a weapon's muzzle flash. */
    u16 bits;
} FrontAnimOb;

/**
 * A Prop used for the preview character, its weapons and its stage prop.
 * @behavior Created by chrNew or propNew, deleted with propDelete when the choice changes. The front end poses these
 * props in front of the camera: yaw rotates the animation offset, yawMax is the facing set by rotateChar and poolIndex
 * holds the player the prop belongs to.
 */
typedef Prop CharProp;

/**
 * The current drawing window: its edges, centre, size and narrow screen flags.
 * @behavior The global window, updated by windowSet for each split screen viewport and read for layout and clipping.
 */
typedef Window WindowInfo;

/**
 * The current text font, whose line height h spaces text.
 * @behavior curfont points into the static font table of text.c and is changed by textSelect; h is halved when fontflags
 * bit 0 is set.
 */
typedef Font FontInfo;

/**
 * Front end view of one challenge definition.
 * @behavior A static table entry returned by challengeGetSetupNum; read only, used to show the challenge and build its
 * match parameters.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Challenge set title text. */
    char *title;
#else
    /** Language string id of the title, in the low half. */
    int title;
#endif
    /**
     * level: Level number. mode: Game mode copied to GameParams.mode. flags: Game flags copied to GameParams.flags with
     * 32 added; bit 1 means team play.
     */
    int level, mode, flags;
    /** Static array of ChallengeCondition entries; not accessed by the front end. */
    void *conditions;
    /** Number of entries in conditions; not accessed by the front end. */
    int numconditions;
    /** Gun preset index, or -1 to use gunCombos; not accessed by the front end. */
    int gunPreset;
    /** Custom gun combo numbers; not accessed by the front end. */
    int gunCombos[5];
    /**
     * Character list of 4 ints per entry: character number (negative ends the list), two damage multipliers, team. At
     * most 11 entries are read; entry 0 is shown as the player.
     */
    int *chrs;
    /** startPad: External reference of the player start pad, or -1. startGun: Gun combo at the start, or 0. */
    int startPad, startGun;
#ifdef VERSION_US_1_1
    /** Challenge name text. */
    char *name;
#else
    /** Language string id of the challenge description, in the low half; shown with the challenge. */
    int name;
#endif
} ChallengeSetup;

/**
 * Front end view of one 48-byte character definition.
 * @behavior Entry of the static chrs table, indexed by character number; read only.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Short name text. */
    char *name;
    /** Name shown in the bot character list. */
    char *longName;
#else
    /** name_idx: Language string id of the short name. long_idx: Language string id of the long name. */
    s16 name_idx, long_idx;
#endif
    /** Character sound id table; entry 24 is the line played when the character is chosen, 0 for none. */
    s16 *sounds;
    /** model: Prop number of the model. model2: Prop number of the alternate model. */
    int model, model2;
    /** 1 selects icon 23 for the small team figures, other values icon 22. */
    int gender;
    /** height: Standing height. minimum: Lowest body height. eye: Eye drop. radius: Collision radius. */
    float height, minimum, eye, radius;
    /** speed: Movement speed. scale: Model scale. */
    float speed, scale;
} FrontMpgChrDef;

/**
 * Editable menu option with an optional unit label, a view of the front end MenuVariable.
 * @behavior Static option variables, shown and stepped by menu items that have itemflags bit 2; gameoptions are copied
 * to and from GmOptions per game mode.
 */
typedef struct {
    /** Current value. */
    int value;
    /** min: Smallest value. max: Largest value. flags: 1 clamps at the limits, 2 marks a fixed point value. */
    int min, max, flags;
    /** Caption table ended by a zero label, or null to show the number. */
    void *choices;
    /** Called when the value is set; may be null. */
    void (*onchange)(int *);
    /** Suffix text drawn after the number, or 0. */
    char *units;
    /** right: Screen x of the value's right edge. leftOffset, rightOffset: Arrow offsets from that edge. */
    int right, leftOffset, rightOffset;
} GameVarUnits;

/**
 * Front end view of the 112-byte match parameters handed to gameDeferedReset.
 * @behavior The gameparms global is zeroed by frontmpgReset and filled by frontmpgStartGame; the arcade page builds a
 * local one for the map editor. It aliases GameGameParms.
 */
typedef struct {
    /**
     * players: Number of human players. localPlayers: Number of local players, set equal to players. bots: Number of
     * bots. teamCount: Number of entries in teams.
     */
    int players, localPlayers, bots, teamCount;
    /**
     * teams: Team numbers (from 1) that take part. chr: Character number of each participant, humans first. team: Team
     * number of each participant, 0 without team play. skill: Bot skill 0 to 4 of each participant; 0 for humans in
     * arcade.
     */
    u8 teams[5], chr[14], team[14], skill[14];
    /**
     * level: Level number. challenge: Challenge number for challenge matches. mode: Game mode: 1 to 6 as
     * MpgState.selectedMode, 7 story. difficulty: Difficulty; 0 to 2 chosen on the story page, 1 for arcade and
     * challenges. flags: 1 teams, 2 radar, 4 one shot kills, 8 friendly fire, 16 score method 0, 32 challenge, 0x200
     * spawn gun, 0x800 bag shooting off, 0x10000 handicaps, 0x20000 team starts off. timeWarned: Time warnings given; not
     * set here.
     */
    int level, challenge, mode, difficulty, flags, timeWarned;
    /**
     * time: Time limit in game ticks, 0 for none. kills: Kill limit (GameGameParms.teamScoreLimit). score: Score limit.
     */
    int time, kills, score;
    /** One flag per team 1 to 5 (GameGameParms.active); not set here. */
    u8 active[5];
    /** Sum of the bot values (GameGameParms.total); not set here. */
    int total;
} GameParams;

/**
 * One 2936-byte player profile: name followed by preferences, settings and statistics.
 * @behavior Records of the signonarray list of 144 profiles and of the 16 slots in a memory card profile file, copied
 * whole between them.
 */
typedef struct {
    /** Terminated profile name; an empty name marks a free slot. */
    u8 name[32];
    /** PlayerPrefs words. prefs[20] is the last team, prefs[21] the character, prefs[23] the handicap 0 to 6. */
    int prefs[24];
    /** Settings word, cleared for a new profile; not accessed through this type. */
    int settings;
    /** The profile's statistics block; not accessed through this type. */
    int stats[701];
} MpgSignon;

/**
 * The current player record as the front end reads it for the preview camera: eye, view direction and matrices.
 * @behavior currentplayer is read to place preview props 2.3 units along look from eye and to rebuild the two player
 * split projection.
 */
typedef CamPlayer FrontStageCamera;

/**
 * Layout of the profile file image in the memory card buffer.
 * @behavior Overlays signon_buf, allocated at each front end visit. The image is validated with memcardFileCheck,
 * edited in place, restamped with memcardFileMakeCRC and saved.
 */
typedef struct {
    /**
     * header: Version word 0x21315354. selected: Slot of the profile saved last; the payload covered by the CRC starts
     * here. id: File id made by signonMakeFileId, used to recognise the same card file later.
     */
    int header, selected, id;
    /** Not accessed. */
    int pad[2];
    /** Start of 16 MpgSignon slots. */
    u8 data[1];
} SignonFile;

/**
 * The backdrop prop (id 497) behind a player's preview character.
 * @behavior Created on demand by fxCreateStage and kept in the stage array; positioned in front of the camera. flags10
 * bit 0x01000000 makes it visible, pos[0] is slid sideways during character changes and poolIndex holds the player.
 */
typedef Prop FrontStage;

/**
 * One 396-byte lifetime statistics record of a profile.
 * @behavior A profile keeps three, for story, arcade and challenge play; statsAddToLife adds each finished match. The
 * statistics page builds a temporary overall sum on the stack.
 */
typedef struct {
    /**
     * games: Matches played. frames: Game frames played. kills: Kills. losses: Deaths. killsWithoutDying: Best count of
     * kills without dying. rapidKills: Best rapid kill count. longestStreak: Best streak.
     */
    int games, frames, kills, losses, killsWithoutDying, rapidKills, longestStreak;
    /** shots: Shots fired. hits: Shots that hit. */
    int shots, hits;
    /** headshots: Hits to the head. otherHits: Three further hit totals; summed but not displayed. */
    float headshots, otherHits[3];
    /**
     * headsShotOff: Heads shot off, not counting punched ones. headsPunchedOff: Heads punched off. glassBroken: Glass
     * panes broken.
     */
    int headsShotOff, headsPunchedOff, glassBroken;
    /** Per gun use count, 33 gun entries and one for the fixed gun. */
    int gunUses[34];
    /** Per gun usage time, same indexing; the largest names the favourite gun. */
    float gunTime[34];
    /** Added from match stat 64; -1 in the overall sum. */
    int splitters;
    /**
     * Wins; gameStatusUpdated counts completed story levels here through StatusStats.completed; -1 in the overall sum.
     */
    int wins;
    /** Distance travelled in metres. */
    float distance;
    /** 48 award flags, 1 when earned. */
    signed char earned[48];
} LifeStats;

/**
 * Selector option of the statistics page, a view of a MenuVariable with a choice table.
 * @behavior Static variables gv_statsplayer, gv_statstype and gv_statscat, stepped by the statistics menu and read
 * while drawing.
 */
typedef struct {
    /**
     * value: Selected index. min: Smallest value. max: Largest value; the player selector is limited to the player
     * count.
     */
    int value, min, max;
    /** Bit 0 clamps at the limits, bit 1 marks a fixed point value. */
    int flags;
    /** Caption table ended by a zero label. */
    void *choices;
    /** Called when the value is set; may be null. */
    void (*onchange)(int *);
    /** Extra string passed to the number format, or null. */
    char *suffix;
    /** Right edge in pixels where the value is drawn; set to 570. */
    int width;
    /** leftOffset: Offset of the left arrow from the right edge. rightOffset: Offset of the right arrow. */
    int leftOffset, rightOffset;
} StatsOption;

#ifdef VERSION_US_1_1
/**
 * Gun combination record, of which the front end reads the name.
 * @behavior Entries of the static guncombos table, indexed by combo number; other modules view the same records with
 * the gun fields.
 */
typedef struct {
    /** rank: Strength order. left, right: Gun index of each hand. Not read by the front end. */
    int rank, left, right;
    /** Display name text, or its language string id. */
    char *name;
} GunCombo;
#else
/**
 * Gun combination record, of which the front end reads the name.
 * @behavior Entries of the static guncombos table, indexed by combo number; other modules view the same records with
 * the gun fields.
 */
typedef struct {
    /** rank: Strength order. left, right: Gun index of each hand. Not read by the front end. */
    s16 rank, left, right;
    /** Display name text, or its language string id. */
    s16 name;
} GunCombo;
#endif

extern GunCombo guncombos[];

/**
 * One item of a multiplayer menu, a view of MenusMenuItem.
 * @behavior Static data following a MenuDef header or a list header. Page ticks patch text, position and flags at run
 * time; stdMenumake turns items into boxes.
 */
typedef struct {
    /** Label string, or a language string id below 1246 outside the US 1.1 build; 0 for none. */
    void *text;
    /** X offset in pixels from the menu origin. */
    u16 state;
    /** Y position in pixels, relative to the menu origin, or to the previous item with itemflags bit 0x20. */
    u16 flags;
    /** Box id; 0x8000 is the back item. */
    u16 id;
    /**
     * 1 opens a page, 2 list, 4 has a value, 8 slider, 0x10 centred, 0x40 disabled, 0x80 selected, 0x100 big font,
     * 0x200 hidden.
     */
    u16 itemflags;
    /** Depending on itemflags, the page definition, list header or option variable. */
    void *data;
    /** Ids focused by up, down, left and right; 0 for none. */
    u16 dir[4];
    /** Extra words of the item (MenusMenuItem.extra); not accessed by the front end. */
    int pad18[2];
} FrontMpgMenuItem;

/**
 * Header of a multiplayer menu: item count and screen origin.
 * @behavior Static data immediately followed by its items. Page ticks pass it to menutick and stdMenumake; some change
 * count or y first.
 */
typedef struct {
    /** Number of items following the header. */
    int count;
    /** X origin in pixels. */
    u16 x;
    /** Y origin in pixels. */
    u16 y;
    /** Last two header words (MenusMenu.origin); not accessed. */
    int pad8[2];
} MenuDef;

/**
 * Value and range part of a menu option variable, as edited by menu items.
 * @behavior The head of each front end option variable; gvSetValue applies the range and calls the change callback that
 * follows it.
 */
typedef struct {
    /** Despite the name, the current value. */
    int step;
    /** Smallest value. */
    int min;
    /** Largest value. */
    int max;
    /** 1 clamps at the limits instead of wrapping, 2 marks a 16.16 fixed point value. */
    u32 flags;
} FrontMpgGvVal;

/**
 * One level of the menu breadcrumb stack: its title and page definition.
 * @behavior Entries of the mtree array up to mtreepos. pageIn pushes, pageOut pops and reopens the definition below;
 * makemtreeTitle joins the titles.
 */
typedef struct {
    /** Title text borrowed from the page, or 0 to show none. */
    char *title;
    /** Page definition reopened when returning to this level. */
    void *def;
} MTreeEntry;

/**
 * Bit field layout of the GS DISPLAY register.
 * @behavior Part of GsDispEnv; the screen position option rewrites DX.
 */
typedef struct {
    /** Horizontal display position in video clock units. */
    unsigned int DX : 12;
    /** Vertical display position. */
    unsigned int DY : 11;
    /** Horizontal magnification. */
    unsigned int MAGH : 4;
    /** Vertical magnification. */
    unsigned int MAGV : 2;
    /** Reserved bits. */
    unsigned int p0 : 3;
    /** Display width minus one. */
    unsigned int DW : 12;
    /** Display height minus one. */
    unsigned int DH : 11;
    /** Reserved bits. */
    unsigned int p1 : 9;
} GsDisplay;

/**
 * GS display environment: the privileged register values of one displayed frame.
 * @behavior Read through DispDB over the global db buffers; only the DISPLAY value is modified here.
 */
typedef struct {
    /** PMODE register value. */
    unsigned long pmode;
    /** SMODE2 register value. */
    unsigned long smode2;
    /** DISPFB register value. */
    unsigned long dispfb;
    /** DISPLAY register value. */
    GsDisplay display;
    /** BGCOLOR register value. */
    unsigned long bgcolor;
} GsDispEnv;

/**
 * View of the global display double buffer exposing its two display environments.
 * @behavior displayOffsetXOnChange casts db to it so both buffers move together.
 */
typedef struct {
    /** Display environment of each of the two buffers. */
    GsDispEnv disp[2];
} DispDB;

/**
 * Prompt shown to one player over the split screen sign on or stats pages.
 * @behavior Static, one per player. splitMessageStart fills it, splitMessageTick waits for an answer and
 * splitMessageClear frees it.
 */
typedef struct {
    /** 0 when no message is active; callers pass 1 or 2 otherwise. */
    int kind;
    /** Terminated message, at most 255 characters; markers ^1 to ^4 name the buttons that answer 1 to 4. */
    u8 text[256];
} SplitMsg;

/**
 * One story level: its title, level number and the two playable characters.
 * @behavior Entries of the static storydata table, indexed 0 to 8; read only. unlock.c views the same records as
 * UnlockStoryEntry.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Title text, or its language string id. */
    int id;
    /** Level number. */
    int levelId;
    /** First selectable character number. */
    u16 chrA;
    /** Second selectable character number. */
    u16 chrB;
#else
    /** Title text, or its language string id. */
    s16 id;
    /** Level number. */
    s16 levelId;
    /** First selectable character number. */
    s16 chrA;
    /** Second selectable character number. */
    s16 chrB;
#endif
} StoryEntry;

/**
 * One of the 10 bot slots of the arcade character set.
 * @behavior The static chrsel array, initialised by frontmpgMake, edited on the character set page and read when a
 * match starts.
 */
typedef struct {
    /** Character number, -1 for an empty slot. */
    int chr;
    /** Team index 0 to 3. */
    int team;
    /** Skill level 0 to 4. */
    int skill;
    /** 1 when the bot takes part. */
    int active;
} ChrSelSlot;

/**
 * Saved option values of one arcade game mode.
 * @behavior Eight static records indexed by game mode; gameoptionsMake sets defaults, getGameModeOptions and
 * storeGameModeOptions copy them to and from the option variables.
 */
typedef struct {
    /** In order: team play, friendly fire, radar, time limit, kill limit, score limit, score method, one shot kill. */
    int opts[8];
} GmOptions;

/**
 * Storage location of one profile in the main list.
 * @behavior The signoninfo array runs parallel to signonarray and is maintained by signon.c.
 */
typedef struct {
    /** Memory card slot 0 to 7; 8 when the profile is kept only in memory; -1 for a new profile not yet saved. */
    int slot;
    /** Id of the card file the profile came from, 0 when new. */
    int fileid;
} MpgSignonInfo;

/**
 * Stack copy of an unlock definition passed to unlockedEx.
 * @behavior Copied from constant templates by weaponsetAvail and storyDifficultyAvail; the latter fills in the level
 * and difficulty.
 */
typedef struct {
    /**
     * UnlockDef words type, param0, param1, param2; story difficulty sets param0 to level shifted left 16 plus
     * difficulty.
     */
    int values[4];
} WeaponSetUnlock;

/**
 * 16-byte DMA tag appended to the display list to upload data.
 * @behavior setWindow fills qwc, id (48, a reference tag) and next (data in the frame's memdbAlloc block) at gfxtag and
 * advances it, to send a new projection matrix for two player split screen.
 */
typedef DmaTagPtr FrontGfxTag;

/**
 * Background colours of the five rows of the weapon set list.
 * @behavior weaponsPageDraw copies the constant weaponColours to the stack.
 */
typedef struct {
    /** Packed colour of each weapon row. */
    u32 row[5];
} WeaponColours;

/**
 * Name and map requirements of one arcade game mode.
 * @behavior Static table indexed by game mode; read only.
 */
typedef struct {
    /** Name text pointer or language string id. */
    int name;
    /** Nonzero if a custom map MUST have team start points for a team to play. */
    int requiresStarts;
    /** Nonzero if a custom map MUST have team bases. */
    int requiresBases;
} GameModeData;

/**
 * Header of a scrolling menu list, a view of MenuList.
 * @behavior Static data immediately followed by its items. Ticks update the row counts; draw code reads the position
 * and scroll to place arrows and rows.
 */
typedef struct {
    /** count: Number of items. rows: Number of rows visible at once. */
    u16 count, rows;
    /** x: X position in pixels. y: Y position in pixels. */
    short x, y;
    /** selectable: Bit 0 makes confirm select an item. selected: Id of the selected item. */
    u16 selectable, selected;
    /** First visible item index for each player. */
    u8 scroll[4];
} CheatList;

/**
 * One of the 15 cheats: its name, the modes it applies to and its unlock condition.
 * @behavior The static cheatdefs table; bit n of the cheat masks refers to entry n.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Cheat name text, or its language string id. */
    char *name;
#else
    /** Cheat name's language string id, in the low half. */
    int name;
#endif
    /** data[0] is the mode mask (1 story, 2 arcade); data[1] is the address of the UnlockSet that unlocks it. */
    int data[2];
} CheatDef;

/**
 * Directory entry of one saved map.
 * @behavior Stored inside MapDirectory; the chosen one is copied to entryinfo for loading.
 */
typedef struct {
    /** Terminated map name. */
    char name[32];
    /** Save time as returned by the real time clock. */
    u32 timestamp;
    /**
     * block: Data position in 8 KB blocks after the directory. length: Saved size in bytes, including the trailing CRC
     * word.
     */
    u16 block, length;
} MapEntry;

/**
 * Directory at the start of the memory card map file.
 * @behavior Buffer mapdir1, allocated by mmfile.c (which views it as FileDirTable); loaded once and then kept while
 * state is nonzero.
 */
typedef struct {
    /**
     * crc: CRC of everything from state to the end of the directory. state: Revision number; 0 means not loaded, -666
     * marks an unreadable directory.
     */
    u32 crc, state;
    /** Number of valid entries. */
    int count;
    /** Map entries, room for 100. */
    MapEntry files[100];
} MapDirectory;

/**
 * One choice of a menu selector: a value and its label.
 * @behavior Entries of static choice tables filled by the statistics page and at front end setup; a null label ends a
 * table.
 */
typedef struct {
    /** Value selected by this choice. */
    int index;
    /** Label string, not owned; 0 terminates the table. */
    char *text;
} StatsDisplay;

#endif
