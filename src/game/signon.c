/* TimeSplitters (USA) v2.00, game/signon.c. */
typedef struct {
	int val;
	int disp_val;
} GVDisp;

typedef struct {
	int value;
	int min;
	int max;
	int flags;
	GVDisp *disp;
	void (*onchange)(void *, int);
	int unk18;
	int unk1c;
	int unk20;
	int unk24;
} GameVar;

typedef struct {
	int flags;
	int unk04;
	int unk08[18];
	int parms_80;
} GameParms;

typedef struct {
	short unk00;
	short unk02;
	int values[23];
} PlayerPrefs;

typedef struct {
	unsigned char name[32];
	PlayerPrefs prefs;
	int settings;
	int stats[701];
} Signon;

typedef struct {
	int slot;
	int fileid;
} SignonInfo;

extern GVDisp disp_yesno[];
extern GameParms curgameparms;
extern int tickframenum;
extern int rtcGetTime(void);
extern void *memAlloc(int size, int flags);
extern void *memset(void *s, int c, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern char *strcpy(char *dst, const char *src);
extern int strcmp(const char *lhs, const char *rhs);
extern int memcardFileSize(int size);
extern void statsNew(int *stats);
extern void signonDelete(int idx);
extern int signonCount(void);
extern int signonGet(int idx);

extern Signon *signonarray;
extern int curgamestatus;
extern int playersignon[4];
extern int multiplayer_gamestatus[702];
extern SignonInfo signoninfo[144];

/**
 * Fills a player preferences record with default values.
 *
 * @param prefs Record to fill.
 */
void playerprefsNew(PlayerPrefs *prefs) {
	prefs->unk00 = 0;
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
	prefs->unk02 = 253;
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

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int type;
} StatsScoreCond;
typedef struct {
	int count;
	int time;
	unsigned int solo[3];
	unsigned int coop[3];
	int kills;
} StatsLevel;
typedef struct {
	int played;
	int score;
} StatsChallenge;
typedef struct {
	int totals[80];
	StatsLevel levels[30];
	StatsChallenge challenges[27];
} StatsData;
extern StatsData statsTotal __asm__("multiplayer_gamestatus");
StatsScoreCond *challengeGetScoreCondition(int idx);
void cheatsUpdate(void);

/**
 * Merges the stats of the local players into the current game status.
 *
 * @param numplayers Number of players.
 */
void statsCombine(int numplayers) {
	int i;
	if (curgameparms.parms_80 & 0x2000) {
		statsNew((int *)&statsTotal);
		curgamestatus = (int)&statsTotal;
		return;
	}
	if (numplayers < 2) {
		int s = signonGet(0);
		if (s < 0) {
			curgamestatus = (int)&statsTotal;
			return;
		}
		curgamestatus = (int)signonarray[s].stats;
	} else {
		memset(&statsTotal, 0, 2804);
		for (i = 0; i < numplayers; i++) {
			StatsData *stats = (StatsData *)signonarray[signonGet(i)].stats;
			int k;
			for (k = 0; k < 80; k++) {
				statsTotal.totals[k] += stats->totals[k];
			}
			for (k = 0; k < 30; k++) {
				StatsLevel *t = &statsTotal.levels[k];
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
				StatsChallenge *t = &statsTotal.challenges[k];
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
		curgamestatus = (int)&statsTotal;
	}
	cheatsUpdate();
}

/**
 * Gets the current game status block.
 *
 * @return Address of the status block.
 */
int statsGet(void) {
	return curgamestatus;
}

/**
 * Gets the stats of a player's save profile.
 *
 * @param idx Player slot.
 * @return Stats block of the profile, or the shared multiplayer block when none applies.
 */
int *statsGetPlayer(int idx) {
	int s = signonGet(idx);
	if ((curgameparms.parms_80 & 0x2000) || s < 0) {
		return multiplayer_gamestatus;
	}
	return signonarray[s].stats;
}

extern void signonSet(int idx, int val);
extern void StatsLifeReset(void *life);

/**
 * Debug hook that walks the stats, with no output.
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

typedef struct {
	int col0;
	int col1;
	int col2;
	int col3;
	int col4;
	int col5;
	int col6;
	int col7;
	int col8;
} StatsRow;

typedef struct {
	int unk00[80];
	StatsRow rows[30];
	int pairs[27][2];
	unsigned char life[3][396];
} NewStats;

/**
 * Zeroes a stats block.
 *
 * @param stats Block to clear.
 */
void statsNew(int *stats) {
	NewStats *s = (NewStats *)stats;
	int i;
	memset(s, 0, 2804);
	for (i = 79; i >= 0; i--) {
		s->unk00[i] = 0;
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
	StatsLifeReset(s->life[0]);
	StatsLifeReset(s->life[1]);
	StatsLifeReset(s->life[2]);
}

/**
 * Gets the settings of the first player's profile.
 *
 * @return Pointer to the settings.
 */
int *settingsGet(void) {
	return &signonarray[signonGet(0)].settings;
}

/**
 * Resets a settings block.
 *
 * @param s Settings block to clear.
 */
void settingsNew(int *s) {
	*s = 0;
}

/**
 * Finds a free profile slot in a save file list.
 *
 * @param s Start of the list of 16 profiles.
 * @return Index of the free slot, or -1 when full.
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
 * Finds a free profile slot in the main list of 144 profiles.
 *
 * @return Index of the free slot, or -1 when full.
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
 * Builds a file id from the clock and the frame counter.
 *
 * @return Id value.
 */
int signonMakeFileId(void) {
	int f = (tickframenum % 60) << 26;
	return (rtcGetTime() & 0x03ffffff) | f;
}

/**
 * Creates a new profile with default preferences.
 *
 * @param name Name of the profile.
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
 * Finds a profile by name in a save file list.
 *
 * @param s Start of the list of 16 profiles.
 * @param name Name to search for.
 * @return Index of the profile, or -1 when missing.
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
 * Finds a profile by name in the main list.
 *
 * @param name Name to search for.
 * @return Index of the profile, or -1 when missing.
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
 * Makes the profile and slot choices of the four players consistent.
 *
 * @param file File being checked.
 * @param slot Slot number.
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
 * Adds the profiles of a save file to the main list.
 *
 * @param header Save file header.
 * @param source Source slot of the file.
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
 * Counts the profiles of a save file list.
 *
 * @param s Start of the list of 16 profiles.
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
 * Removes a profile from a save file list and shifts the rest down.
 *
 * @param s Start of the list of 16 profiles.
 * @param idx Index to remove.
 */
void signonFileDelete(Signon *s, int idx) {
	if (idx < 15) {
		memcpy(&s[idx], &s[idx + 1], (15 - idx) * sizeof(Signon));
	}
	s[15].name[0] = 0;
}

/**
 * Gets the size of a profile file on the memory card.
 *
 * @return Size in bytes.
 */
int signonFileSize(void) {
	return memcardFileSize(0xb790);
}

/**
 * Removes a profile from the main list and fixes the player assignments.
 *
 * @param idx Index to remove.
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
 * Counts the profiles in the main list.
 *
 * @return Number of profiles.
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
 * Counts the profiles that came from the memory card.
 *
 * @return Number of profiles.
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
 * @param idx Player index.
 * @param val Profile index, or -1 for none.
 */
void signonSet(int idx, int val) {
	playersignon[idx] = val;
}

/**
 * Allocates and clears the main profile list at boot.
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
 * Debug hook that lists the profiles once a second.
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
	"\t.word 0x00000000, 0x7f7fffff, 0x7f7fffff, 0x00000000\n"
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
