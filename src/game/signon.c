#include "../../include/signon.h" /* TimeSplitters (USA) v2.00, game/signon.c. */
#include "../../include/signon_globals.h"
#include "../../include/game_libc.h"
/**
 * A numeric option that a menu shows and edits.
 *
 * @behavior gv_autosave is the instance of this unit: a yes or no option in the range 0 through 1.
 *   The front end and menu code clamp, format and draw it.
 * @invariant `value` is the current setting. It SHOULD stay within min and max.
 * @invariant `min` is the lowest allowed value.
 * @invariant `max` is the highest allowed value.
 * @invariant `flags` bit 0x1 makes gvSetValue clamp at the range ends instead of wrapping around.
 *   Bit 0x2 marks a 16.16 fixed point value.
 * @invariant `disp` is a table of value and label pairs ended by a zero label, or null to show the
 *   number.
 * @invariant `onchange` is called by gvSetValue with the variable and its old value. It MAY be
 *   null.
 * @invariant `fmtArg` is the suffix printed after the number, or 0 for none.
 * @invariant `unk1c` is the screen X at which the menu item draws the value right aligned, or 0 to
 *   use the default column.
 * @invariant `label` is, despite its name, the X offset of the left arrow from that column, or 0 to
 *   place it from the text width.
 * @invariant `unit` is, despite its name, the X offset of the right arrow from that column, or 0
 *   for the default of 16.
 */
typedef struct {
	int value;
	int min;
	int max;
	int flags;
	signonGVDisp *disp;
	void (*onchange)(void *, int);
	int fmtArg;
	int unk1c;
	int label;
	int unit;
} GameVar;
#include "../../include/mcard.h"
#include "../../include/signon_layout.h"
#include "../../include/mem.h"














#include "../../include/mm_files.h"

#include "../../include/fx.h"
void statsLifeReset(void *life);












/**
 * Fills a preferences record with the default settings.
 *
 * @behavior Writes the version, brightness 253 and the preference values.
 * @param prefs Record to fill.
 */
void playerprefsNew(PlayerPrefs *prefs) {
	prefs->version = 0;
	prefs->values[19] = 0;
	prefs->values[21] = 2;
	prefs->values[22] = 3;
	prefs->values[0] = 2;
	prefs->values[4] = 1;
	prefs->values[10] = 1;
	prefs->values[12] = 3;
	prefs->values[11] = 0;
	prefs->values[13] = 2;
	prefs->values[15] = 0;
	prefs->brightness = 253;
	prefs->values[1] = 8;
	prefs->values[3] = 16;
	prefs->values[7] = 4;
	prefs->values[5] = 4096;
	prefs->values[6] = 16384;
	prefs->values[2] = 64;
	prefs->values[8] = 8192;
	prefs->values[9] = 32768;
	prefs->values[14] = 1;
	prefs->values[16] = 3;
	prefs->values[17] = 2;
	prefs->values[20] = 0;
}

/**
 * A view of the score condition of a challenge, used to merge the best scores of several profiles.
 *
 * @behavior statsCombine reads only type, from the record challengeGetScoreCondition returns, to
 *   keep the better of two challenge scores.
 * @invariant `version` is the first word of the record. statsCombine does not read it.
 * @invariant `threshold` is the second word. statsCombine does not read it.
 * @invariant `limit` is the third word. statsCombine does not read it.
 * @invariant `type` is the comparison rule of the score: 0 and 1 keep the lower score, 3 and 4 keep
 *   the higher, and 2 keeps the one already held.
 */
typedef struct {
	int version;
	int threshold;
	int limit;
	int type;
} StatsScoreCond;
StatsScoreCond *challengeGetScoreCondition(int idx);
void cheatsUpdate(void);

/**
 * Points the current game status at the stats of whoever is playing.
 *
 * @behavior One player with a profile uses that profile. Two or more get the sum of their
 *   profiles in a shared block, keeping the best times and scores. Calls cheatsUpdate.
 * @param numplayers Number of local players, each of whom MUST have a profile when there are two
 *   or more.
 * @note A demo uses a freshly cleared shared block and skips cheatsUpdate.
 */
void statsCombine(int numplayers) {
	int i;
	if (curgameparms.parms_80 & 0x2000) {
		statsNew((int *)&(*(StatsData *)multiplayer_gamestatus));
		curgamestatus = (int)&(*(StatsData *)multiplayer_gamestatus);
		return;
	}
	if (numplayers < 2) {
		int s = signonGet(0);
		if (s < 0) {
			curgamestatus = (int)&(*(StatsData *)multiplayer_gamestatus);
			return;
		}
		curgamestatus = (int)signonarray[s].stats;
	} else {
		memset(&(*(StatsData *)multiplayer_gamestatus), 0, 2804);
		for (i = 0; i < numplayers; i++) {
			StatsData *stats = (StatsData *)signonarray[signonGet(i)].stats;
			int k;
			for (k = 0; k < 80; k++) {
				((StatsData *)multiplayer_gamestatus)->totals[k] += stats->totals[k];
			}
			for (k = 0; k < 30; k++) {
				StatsLevel *t = &((StatsData *)multiplayer_gamestatus)->levels[k];
				StatsLevel *s = &stats->levels[k];
				int m;
				t->count += s->count;
				t->kills += s->kills;
				t->time += s->time;
				for (m = 0; m < 3; m++) {
					if (s->solo[m] && (t->solo[m] == 0 || s->solo[m] < t->solo[m])) {
						t->solo[m] = s->solo[m];
					}
				}
				for (m = 0; m < 3; m++) {
					if (s->coop[m] && (t->coop[m] == 0 || s->coop[m] < t->coop[m])) {
						t->coop[m] = s->coop[m];
					}
				}
			}
			for (k = 0; k < 27; k++) {
				StatsChallenge *t = &((StatsData *)multiplayer_gamestatus)->challenges[k];
				StatsChallenge *s = &stats->challenges[k];
				if (t->played == 0) {
					t->score = s->score;
				} else if (s->played) {
					int ss = s->score;
					int ts = t->score;
					switch (challengeGetScoreCondition(k)->type) {
					case 0:
					case 1:
						if (ss < ts) {
							ts = ss;
						}
						break;
					case 2:
						break;
					case 3:
					case 4:
						if (ts < ss) {
							ts = ss;
						}
						break;
					}
					t->score = ts;
				}
				t->played += s->played;
			}
		}
		curgamestatus = (int)&(*(StatsData *)multiplayer_gamestatus);
	}
	cheatsUpdate();
}

/**
 * Gets the current game status block.
 *
 * @behavior Reads curgamestatus. No side effects.
 * @return Address of the block chosen by statsCombine.
 */
int statsGet(void) {
	return curgamestatus;
}

/**
 * Gets the stats block of a player's profile.
 *
 * @behavior Uses the shared multiplayer block in a demo or with no profile. No side effects.
 * @param idx Player slot, 0 through 3.
 * @return The stats block.
 */
int *statsGetPlayer(int idx) {
	int s = signonGet(idx);
	if ((curgameparms.parms_80 & 0x2000) || s < 0) {
		return multiplayer_gamestatus;
	}
	return signonarray[s].stats;
}



/**
 * Holds the remains of a stats debug dump.
 *
 * @behavior Runs empty loops and changes nothing.
 */
void statsDebug(void) {
	int i;
	for (i = 0; i < 80; i++) {
	}
	for (i = 0; i < 29; i++) {
		int t = 0;
		int h = t / 3600;
		int m = (t % 3600) / 60;
		int s = t % 60;
	}
}


/**
 * Empties a stats block.
 *
 * @behavior Zeroes all 2804 bytes and resets its three lifetime records.
 * @param stats Block to clear.
 */
void statsNew(int *stats) {
	NewStats *s = (NewStats *)stats;
	int i;
	memset(s, 0, 2804);
	for (i = 79; i >= 0; i--) {
		s->header[i] = 0;
	}
	for (i = 0; i < 30; i++) {
		s->rows[i].col0 = 0;
		s->rows[i].col8 = 0;
		s->rows[i].col1 = 0;
		s->rows[i].col2 = 0;
		s->rows[i].col3 = 0;
		s->rows[i].col4 = 0;
		s->rows[i].col5 = 0;
		s->rows[i].col6 = 0;
		s->rows[i].col7 = 0;
	}
	for (i = 0; i < 27; i++) {
		s->pairs[i][0] = 0;
		s->pairs[i][1] = 0;
	}
	statsLifeReset(s->life[0]);
	statsLifeReset(s->life[1]);
	statsLifeReset(s->life[2]);
}

/**
 * Gets the settings word of player 0's profile.
 *
 * @behavior Indexes signonarray with the profile of player 0. No side effects.
 * @return Pointer to the settings.
 * @hazard Player 0 MUST have a profile, since an index of -1 is not checked.
 */
int *settingsGet(void) {
	return &signonarray[signonGet(0)].settings;
}

/**
 * Resets a settings word.
 *
 * @behavior Writes 0.
 * @param s Settings word to clear.
 */
void settingsNew(int *s) {
	*s = 0;
}

/**
 * Finds a free entry in the profile list of a save file.
 *
 * @behavior Looks for an empty name among 16 entries.
 * @param s First entry of the list.
 * @return Index of the first free entry, or -1 when full.
 */
int signonFileGetFree(Signon *s) {
	int i;
	for (i = 0; i < 16; i++, s++) {
		if (!s->name[0]) {
			return i;
		}
	}
	return -1;
}

/**
 * Finds a free entry in the profile list held in memory.
 *
 * @behavior Looks for an empty name among 144 entries.
 * @return Index of the first free entry, or -1 when full.
 */
int signonGetFree(void) {
	Signon *s = signonarray;
	int i;
	for (i = 0; i < 144; i++, s++) {
		if (!s->name[0]) {
			return i;
		}
	}
	return -1;
}

/**
 * Makes an id for a new save file.
 *
 * @behavior Puts tickframenum modulo 60 in the top 6 bits over the low 26 bits of the clock time.
 * @return The id.
 */
int signonMakeFileId(void) {
	int f = (tickframenum % 60) << 26;
	return (rtcGetTime() & 0x03ffffff) | f;
}

/**
 * Creates a profile with default preferences and empty records.
 *
 * @behavior Fills a free entry and marks it as tied to no file and no card slot.
 * @param name Profile name. It MUST fit the name field, since the copy is not bounded.
 * @return Index of the new profile, or -1 when the list is full.
 */
int signonNew(const char *name) {
	int idx = signonGetFree();
	if (idx >= 0) {
		Signon *s = &signonarray[idx];
		strcpy((char *)s->name, name);
		playerprefsNew(&s->prefs);
		settingsNew(&s->settings);
		statsNew(s->stats);
		signoninfo[idx].fileid = 0;
		signoninfo[idx].slot = -1;
		return idx;
	}
	return -1;
}

/**
 * Finds a profile by name in the list of a save file.
 *
 * @behavior Compares all 16 entries. No side effects.
 * @param s First entry of the list.
 * @param name Name to find.
 * @return Its index, or -1 when missing.
 */
int signonFileGetName(Signon *s, const char *name) {
	int i;
	for (i = 0; i < 16; i++) {
		if (strcmp((const char *)s[i].name, name) == 0) {
			return i;
		}
	}
	return -1;
}

/**
 * Finds a profile by name in memory.
 *
 * @behavior Compares each used entry. No side effects.
 * @param name Name to find.
 * @return Its index, or -1 when missing.
 */
int signonGetName(const char *name) {
	int count = signonCount();
	int i;
	for (i = 0; i < count; i++) {
		if (strcmp((const char *)signonarray[i].name, name) == 0) {
			return i;
		}
	}
	return -1;
}

/**
 * Drops profiles left over from another file in the same card slot.
 *
 * @behavior Deletes every profile in memory that is tied to the slot but carries a different file
 *   id.
 * @param file Header of the save file now in the slot, with its id in file[1].
 * @param slot Memory card number.
 */
void signonCheckSlot(int *file, int slot) {
	int done;
	do {
		int i;
		int n;
		done = 1;
		n = signonCount();
		for (i = 0; i < n; i++) {
			if (signoninfo[i].slot == slot && signoninfo[i].fileid != file[1]) {
				signonDelete(i);
				done = 0;
				break;
			}
		}
	} while (!done);
}


/**
 * Merges the profiles of a loaded save file into memory.
 *
 * @behavior Calls signonCheckSlot, then ties a profile with the same name and file id to the
 *   slot, or copies it into a free entry. Profiles that find no free entry are dropped.
 * @param header Save file image: the file id in word 1 and up to 16 profiles from word 4.
 * @param source Memory card number the file came from.
 */
void signonAddFile(int *header, int source) {
    register int i __asm__("$19");
    Signon *s;
    SignonInfo *info;
    register int *ids __asm__("$23");
    register int *file __asm__("$20") = header;
    register int slot __asm__("$22") = source;
    signonCheckSlot(file, slot);
    __asm__("" : "+r"(slot));
    __asm__("" : "+r"(slot));
    i = 0;
    s = (Signon *)(file + 4);
    if (s->name[0]) {
        info = signoninfo;
        ids = &info->fileid;
        do {

            register int n __asm__("$18");
            int j;

            n = signonCount();
            j = 0;
            i++;
        check:
            __asm__("" : "+r"(j));
            if (j < n) {
                if (!strcmp((const char *)signonarray[j].name, (const char *)s->name) &&
                    ids[j * 2] == file[1]) {
                    info[j].slot = slot;
                    goto next;
                }
                j++;
                goto check;
            }
            n = signonGetFree();
            if (n >= 0) {
                signonarray[n] = *s;
                ids[n * 2] = file[1];
                info[n].slot = slot;
                __asm__("" : : "r"(n));
            }
        next:
            __asm__("" : "+r"(i));
            if (i >= 16)
                break;
            s = &((Signon *)(file + 4))[i];
        } while (s->name[0]);
    }
}


/**
 * Counts the profiles in the list of a save file.
 *
 * @behavior Counts entries up to the first empty name, at most 16.
 * @param s First entry of the list.
 * @return Number of profiles.
 */
int signonFileCount(Signon *s) {
	int i = 0;
	while (i < 16 && s->name[0]) {
		i++;
		s++;
	}
	return i;
}

/**
 * Removes a profile from the list of a save file.
 *
 * @behavior Shifts the later entries down and empties the last.
 * @param s First entry of the 16 entry list.
 * @param idx Entry to remove, 0 through 15.
 * @note The shift copies between overlapping entries with memcpy.
 */
void signonFileDelete(Signon *s, int idx) {
	if (idx < 15) {
		memcpy(&s[idx], &s[idx + 1], (15 - idx) * sizeof(Signon));
	}
	s[15].name[0] = 0;
}

/**
 * Gets the memory card size of a profile file.
 *
 * @behavior Calls memcardFileSize for 0xb790 bytes of data.
 * @return The size memcardFileSize reports.
 */
int signonFileSize(void) {
	return memcardFileSize(0xb790);
}

/**
 * Removes a profile from memory and renumbers the player assignments.
 *
 * @behavior Unassigns players using it, moves later assignments down by one, and shifts the
 *   profile and file info lists over the gap.
 * @param idx Profile index, 0 through 143.
 */
void signonDelete(int idx) {
	int i;
	for (i = 0; i < 4; i++) {
		int s = signonGet(i);
		if (s == idx) {
			signonSet(i, -1);
		} else if (s > idx) {
			signonSet(i, s - 1);
		}
	}
	if (idx < 143) {
		memcpy(&signonarray[idx], &signonarray[idx + 1], (143 - idx) * sizeof(Signon));
		memcpy(&signoninfo[idx], &signoninfo[idx + 1], (143 - idx) * sizeof(SignonInfo));
	}
	signonarray[143].name[0] = 0;
}

/**
 * Counts the profiles in memory.
 *
 * @behavior Counts entries up to the first empty name. No side effects.
 * @return Number of profiles, at most 144.
 */
int signonCount(void) {
    int i;
    for (i = 0; i < 144; i++) {
        if (signonarray[i].name[0] == 0) {
            break;
        }
    }
    return i;
}

/**
 * Counts the profiles kept only in memory.
 *
 * @behavior Counts the profiles whose card slot is 8, the mark for no card. No side effects.
 * @return Number of such profiles.
 */
int signonMemCount(void) {
    int count = 0;
    int i;
    for (i = 0; i < 144 && signonarray[i].name[0] != 0; i++) {
        if (signoninfo[i].slot == 8) {
            count++;
        }
    }
    return count;
}

/**
 * Assigns a profile to a player.
 *
 * @behavior Stores it in playersignon.
 * @param idx Player slot, 0 through 3.
 * @param val Profile index, or -1 for none.
 */
void signonSet(int idx, int val) {
	playersignon[idx] = val;
}

/**
 * Sets up the profile list at boot.
 *
 * @behavior Allocates and clears room for 144 profiles, resets their file info, unassigns all
 *   players and clears the current game status.
 */
void signonMake(void) {
	int i;
	signonarray = memAlloc(144 * sizeof(Signon), 2);
	memset(signonarray, 0, 144 * sizeof(Signon));
	for (i = 0; i < 144; i++) {
		signonDelete(i);
	}
	for (i = 0; i < 4; i++) {
		playersignon[i] = -1;
	}
	curgamestatus = 0;
}

/**
 * Holds the remains of a profile list debug dump.
 *
 * @behavior Once a second loops over the profiles and changes nothing.
 */
void debugsignon(void) {
	int i;
#ifdef VERSION_EU
	if ((tickframenum % 50) == 0) {
#else
	if ((tickframenum % 60) == 0) {
#endif
		for (i = 0; i < signonCount(); i++) {
		}
	}
}

/**
 * Gets the profile assigned to a player.
 *
 * @behavior Reads playersignon. No side effects.
 * @param idx Player slot, 0 through 3.
 * @return Profile index, or -1 for none.
 */
int signonGet(int idx) {
	return playersignon[idx];
}

GameVar gv_autosave = { 1, 0, 1, 0, disp_yesno, 0, 0, 0, 0, 0 };
SignonInfo signoninfo[144] = { { 0 } };

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0, 0, 0\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl signonarray\n"
	"signonarray:\n"
#ifdef VERSION_US_2_0
	"\t.word 0x00000000\n"
	"\t.globl statsFloatLimits\n"
	"statsFloatLimits:\n"
	"\t.word 0x7f7fffff, 0x7f7fffff, 0x00000000\n"
#else
	"\t.word 0x00000000\n"
#endif
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl curgamestatus\n"
	"curgamestatus:\n"
	"\t.space 4\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl playersignon\n"
	"playersignon:\n"
	"\t.space 16\n"
	"\t.globl multiplayer_gamestatus\n"
	"multiplayer_gamestatus:\n"
	"\t.space 2808\n"
	"\t.popsection\n"
);
