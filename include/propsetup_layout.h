#ifndef PROPSETUP_LAYOUT_H
#define PROPSETUP_LAYOUT_H

/**
 * View of a prop as the in game prop placement editor handles it: ids, flags, position, heading and data record.
 * @behavior Instances are created with propNew and destroyed with propDelete by the editor; the prop system owns their
 * storage, so a pointer is invalid after propEditChange replaces the prop.
 */
typedef struct PropsetupProp {
	/** External reference number; kept when the editor swaps a prop for another type, or newly allocated. */
	int extref;
	/** Index into proptable. */
	int num;
	/** Prop words ahead of the flags. */
	int pad0[2];
	/**
	 * Prop flags; the editor clears bit 0x20 on the held prop and the player's own props during its line test and sets it
	 * afterwards.
	 */
	unsigned int flags;
	/** Prop words ahead of the position. */
	int pad1[7];
	/** World position. */
	float pos[3];
	/** Prop words ahead of the heading. */
	int pad2[4];
	/** Heading in degrees. */
	float angle;
	/** Prop words ahead of the data pointer. */
	int pad3[68];
	/** Record of a character prop, used for the player's own prop. */
	struct PropData *data;
} PropsetupProp;

/**
 * View of a character record with its two attached props and the direction used for the editor's aim ray.
 * @behavior Reached from the current player's prop in propEditMove; owned by the character system.
 */
typedef struct PropData {
	/** Record bytes ahead of the first attachment. */
	char pad0[332];
	/** First attached prop, or null. */
	PropsetupProp *attach1;
	/** Record bytes between the attachments. */
	char pad1[104];
	/** Second attached prop, or null. */
	PropsetupProp *attach2;
	/** Record bytes ahead of the ray direction. */
	char pad2[2532];
	/** Direction vector passed to bgLineTest from the player's position. */
	float lineTestData[3];
} PropData;

/**
 * One entry of the prop definition table, exposing only the prop type.
 * @behavior proptable is static data indexed by prop number; the editor reads indices 0 to 713.
 */
typedef struct PropType {
	/** Prop type; the editor may only place types 1 and 8. */
	int type;
	/** Rest of the definition; keeps the 28 byte stride. */
	int pad[6];
} PropType;

/**
 * View of the current player as the prop editor sees it: position, prop, room and the result of the last aim test.
 * @behavior Overlays currentplayer. propEditMove writes the hit result fields and propEditCreate reads them to place a
 * new prop.
 * @note aimpos and aimdir are the two output vectors of bgLineTest.
 */
typedef struct PropsetupPlayer {
	/** Player fields ahead of the position. */
	char pad0[152];
	/** Start of the aim ray (eye position). */
	float org[3];
	/** Player fields ahead of the prop pointer. */
	char pad1[220];
	/** The player's prop; declared volatile so it is reloaded on each use. */
	PropsetupProp *volatile prop_;
	/** Player fields ahead of the room. */
	char pad2[408];
	/** Despite the name, the player's room number passed to bgLineTest; 0 is replaced by 1. */
	int hitmode;
	/** Player words ahead of the hit result. */
	char pad3[28];
	/** Return value of the last aim line test. */
	int hit;
	/** Point hit by the aim ray, where props are placed. */
	float aimpos[3];
	/**
	 * Second output of the line test; its horizontal direction gives the prop heading, and a vertical vector gives heading
	 * 0 for new props.
	 */
	float aimdir[3];
} PropsetupPlayer;

#endif
