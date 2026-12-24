#include "../../include/cheats.h"
#include "../../include/lv.h"
/**
 * One row of the cheat table: the label of a cheat, the play modes it works in and how it unlocks.
 *
 * @behavior cheatdefs holds 15 rows. The row index is the bit number of the cheat in
 *   unlockedcheats, allowedcheats and selectedcheats.
 * @invariant `name` (us-1.1) is the label as a literal string, shown on the cheats menu.
 * @invariant `text_id` (other versions) is the language table index of that label.
 * @invariant `mode` is a bit mask: bit 0x1 lets the cheat apply in story play and bit 0x2 in arcade
 *   play.
 * @invariant `unlock` is the unlock condition that cheatsUpdate passes to unlockedset. It MUST NOT
 *   be null.
 */
typedef struct {
#ifdef VERSION_US_1_1
	const char *name;
#else
	int text_id;
#endif
	int mode;
	cheatsUnlockDef *unlock;
} CheatDef;

#include "../../include/cheats_layout.h"
int unlockedset(cheatsUnlockDef *u);




#ifdef VERSION_EU
#define CHEAT_TIME(n) ((n) * 5 / 6)
#else
#define CHEAT_TIME(n) (n)
#endif

cheatsUnlockDef unlock_cheat_bigheads __attribute__((section(".sdata"))) = {1, 2, 0x00080000, 0, CHEAT_TIME(0x2a30)};
cheatsUnlockDef unlock_cheat_smallheads __attribute__((section(".sdata"))) = {1, 2, 0x001b0002, 0, CHEAT_TIME(0x5b68)};
cheatsUnlockDef unlock_cheat_bigguns __attribute__((section(".sdata"))) = {1, 2, 0x00180001, 0, CHEAT_TIME(0x2a30)};
cheatsUnlockDef unlock_cheat_infiniteammo __attribute__((section(".sdata"))) = {1, 2, 0x00050001, 0, CHEAT_TIME(0x1518)};
cheatsUnlockDef unlock_cheat_paintball __attribute__((section(".sdata"))) = {1, 2, 0x00170000, 0, CHEAT_TIME(0x0e10)};
cheatsUnlockDef unlock_cheat_gunsounds __attribute__((section(".sdata"))) = {1, 2, 0x00150001, 0, CHEAT_TIME(0x300c)};
cheatsUnlockDef unlock_cheat_npcrockets __attribute__((section(".sdata"))) = {1, 2, 0x000e0002, 0, CHEAT_TIME(0x6270)};
cheatsUnlockDef unlock_cheat_npcbricks __attribute__((section(".sdata"))) = {1, 6, 0x0000000a, 2, 0};
cheatsUnlockDef unlock_cheat_npcbonuschr1 __attribute__((section(".sdata"))) = {1, 6, 0x0000000d, 2, 0};
cheatsUnlockDef unlock_cheat_npcbonuschr2 __attribute__((section(".sdata"))) = {1, 6, 0x00000016, 2, 0};
cheatsUnlockDef unlock_cheat_npcbonuschr3 __attribute__((section(".sdata"))) = {1, 6, 0x00000013, 2, 0};
cheatsUnlockDef unlock_cheat_npcbonuschr4 __attribute__((section(".sdata"))) = {1, 6, 0x00000004, 2, 0};
cheatsUnlockDef unlock_cheat_npcbonuschr5 __attribute__((section(".sdata"))) = {1, 6, 0x00000007, 2, 0};
cheatsUnlockDef unlock_cheat_headless __attribute__((section(".sdata"))) = {1, 2, 0x00090002, 0, CHEAT_TIME(0x49d4)};
cheatsUnlockDef unlock_cheat_headsremovable __attribute__((section(".sdata"))) = {1, 2, 0x00020000, 0, CHEAT_TIME(0x0708)};

int unlockedcheats __attribute__((section(".sdata"))) = 0;
int selectedcheats __attribute__((section(".sdata"))) = 0;
int allowedcheats __attribute__((section(".sdata"))) = 0;

CheatDef cheatdefs[15] __attribute__((section(".data"))) = {
#ifdef VERSION_US_1_1
	{"Big Heads", 3, &unlock_cheat_bigheads},
	{"Small Heads", 3, &unlock_cheat_smallheads},
	{"Big Hands", 3, &unlock_cheat_bigguns},
	{"Infinite Ammo", 3, &unlock_cheat_infiniteammo},
	{"Paintball", 3, &unlock_cheat_paintball},
	{"Gun Sounds", 3, &unlock_cheat_gunsounds},
	{"Enemy Rockets", 1, &unlock_cheat_npcrockets},
	{"Enemy Bricks", 1, &unlock_cheat_npcbricks},
	{"All enemies are Impersonators", 1, &unlock_cheat_npcbonuschr1},
	{"All enemies are Bunnies", 1, &unlock_cheat_npcbonuschr2},
	{"All enemies are Gingerbread's", 1, &unlock_cheat_npcbonuschr3},
	{"All enemies are Ducks", 1, &unlock_cheat_npcbonuschr4},
	{"All enemies are Robofish", 1, &unlock_cheat_npcbonuschr5},
	{"All Characters Headless", 3, &unlock_cheat_headless},
	{"All Heads Detachable", 3, &unlock_cheat_headsremovable}
#else
	{0x29e, 3, &unlock_cheat_bigheads},
	{0x29f, 3, &unlock_cheat_smallheads},
	{0x2a0, 3, &unlock_cheat_bigguns},
	{0x2a1, 3, &unlock_cheat_infiniteammo},
	{0x2a2, 3, &unlock_cheat_paintball},
	{0x2a3, 3, &unlock_cheat_gunsounds},
	{0x2a4, 1, &unlock_cheat_npcrockets},
	{0x2a5, 1, &unlock_cheat_npcbricks},
	{0x2a6, 1, &unlock_cheat_npcbonuschr1},
	{0x2a7, 1, &unlock_cheat_npcbonuschr2},
	{0x2a8, 1, &unlock_cheat_npcbonuschr3},
	{0x2a9, 1, &unlock_cheat_npcbonuschr4},
	{0x2aa, 1, &unlock_cheat_npcbonuschr5},
	{0x2ab, 3, &unlock_cheat_headless},
	{0x2ac, 3, &unlock_cheat_headsremovable}
#endif
};

/**
 * Recomputes which cheats the save data has unlocked.
 *
 * @behavior Rebuilds unlockedcheats, one bit per cheat, with all set when unlock override
 *   pcarray[3] is on. On level 102 it also sets allowedcheats to 8199.
 */
void cheatsUpdate(void)
{
	int i;
	unlockedcheats = 0;
	for (i = 0; i < 15; i++) {
		if ((signed char)pcarray[3] || unlockedset(cheatdefs[i].unlock)) {
			unlockedcheats |= 1 << i;
		}
	}
	if (lvlevelnum == 102) {
		allowedcheats = 8199;
	}
}

/**
 * Gets the mask of cheats that may apply in front end character views.
 *
 * @behavior Returns a constant. No side effects.
 * @return 8199, the bits of cheats 0, 1, 2 and 13.
 */
int cheatsChrSelect(void)
{
	return 8199;
}

/**
 * Collects the unlocked cheats that work in arcade play.
 *
 * @behavior Filters unlockedcheats by mode bit 2. No side effects.
 * @return Bit mask of those cheats.
 */
int cheatsArcade(void)
{
	int res = 0;
	int i;
	for (i = 0; i < 15; i++) {
		if ((unlockedcheats >> i) & 1) {
			if (cheatdefs[i].mode & 2) {
				res |= 1 << i;
			}
		}
	}
	return res;
}

/**
 * Collects the unlocked cheats that work in story mode.
 *
 * @behavior Filters unlockedcheats by mode bit 1. No side effects.
 * @return Bit mask of those cheats.
 */
int cheatsStory(void)
{
	int res = 0;
	int i;
	for (i = 0; i < 15; i++) {
		if ((unlockedcheats >> i) & 1) {
			if (cheatdefs[i].mode & 1) {
				res |= 1 << i;
			}
		}
	}
	return res;
}

/**
 * Sets up the cheat state at boot.
 *
 * @behavior Zeroes selectedcheats and allowedcheats.
 */
void cheatsMake(void)
{
	selectedcheats = 0;
	allowedcheats = 0;
}

/**
 * Sets the cheats allowed in the level being started.
 *
 * @behavior Allows none in a demo or challenge (flags 0x2020), else the story mask for game type
 *   7 and the arcade mask for any other.
 */
void cheatsReset(void)
{
	if (curgameparms.flags & 0x2020) {
		allowedcheats = 0;
	} else if (curgameparms.mode == 7) {
		allowedcheats = cheatsStory();
	} else {
		allowedcheats = cheatsArcade();
	}
}

__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
