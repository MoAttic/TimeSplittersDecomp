#ifndef CHR_H
#define CHR_H

#include "types.h"

#include "chr_layout.h"

/**
 * One entry of the teamNames table, read by the character code for the team colour.
 * @behavior chrNew indexes the table with the team number when team play is on. The same table is typed as TeamName
 * elsewhere; it is static game data.
 */
typedef struct {
    /**
     * First word of the entry, which is the team name (text id or string pointer) rather than a number. Not read
     * through this type.
     */
    int team;
    /** Team colour copied to the character record. */
    int colour;
} CnTeam;

/**
 * One entry of the teamdata table, pairing a team name word with its display colour.
 * @behavior Static data indexed by team number minus 1; chrSelectTeam copies the colour into character records.
 */
typedef struct {
    /** First word of the entry, used as the team name by the front end. Not read through this type. */
    int team;
    /** Team colour. */
    unsigned int col;
} ChrTeamCol;

/**
 * Sound ids a character type speaks, reached through ChrDef.sounds.
 * @behavior chrPreload queues the hurt and death lists up to their first zero entry. The prop damage code picks
 * a random entry of one of them, and the front end plays acting on the character selection stage.
 */
typedef struct {
    /** Lines for a hit that does not kill, ended early by 0. */
    short hurt[18];
    /** Death lines, ended early by 0. */
    short death[6];
    /** Line spoken while the character poses in the front end, or 0. */
    short acting;
} ChrSounds;

extern float fbbMax[], fbbMin[];
extern float fpcMax[], fpcMin[];
extern float boundsMinT[], boundsMaxT[];

void chrResetAmmo(u8 *chr);
void chrRestart(void);
void chrReset(void);
void chrEnd(void);
void chrConfirmLastHitPart(void);
int chrGetLastHitPart(void);
void chrSetLastHitPart(int part);
void chrAddFloorMoveToPos(int index, float *pos, float *yaw);
void findPartCenterPos(FpOb *ob, int idx, float *out);
void initialiseChrBoundingBoxData(ChrBounds *chr);
int chrLineTestChr(ChrHitProp *prop, float *start, float *direction, float *end, int mode, float *pos, float *normal, int flags);
int chrSwipeTestChr(ChrHitProp *prop, float *start, float *a, float *b, float *pos, float *normal);
CnProp *chrNew(int type, int head, int alt, int chrnum, int pad, int bbox, float x, float y, float z, float angle);
void chrRespawn(int *c);
int chrGetChrHeadPropUse(int body, int head);
int chrGetChrHeadProp(int body, int head);
void chrSelectTeam(ChrSelect *chr);
void chrPreload(int chr, int head);
void chrClearGuns(ChrGunClear *chr);
void chrSelectDeathAnim(SdProp *prop, int weapon, float *pos, float *dir, int hit, int front);
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
int chrCountKills(ChrLossEntry *c);
int chrCountLosses(int *c);
int teamGetScore(int team);
int chrGetScore(int index);
float chrGetScale(int type);

extern int chrnew_lastchrnum;
extern int flinchsfx[];
extern float lineLimit[];
extern const float respawnMax[];
extern float swipeLimit[];

extern int teamflag[5];
extern ChrDef chrs[];
#ifdef VERSION_US_1_1
/** Name of the BlueRobot character, defined in player.c. */
extern const char chrTextBlueRobot[];
#endif
#if !defined(VERSION_US_1_1)
extern char **languages[];
#endif
extern unsigned int charcolours[];
extern unsigned int allowedcheats;
extern unsigned int selectedcheats;
extern unsigned int unlockedcheats;

extern void *chrinfo;
extern int curgameparms[];
extern CnPad *levelpads;
extern CnTeam teamNames[];
extern ChrTeamCol teamdata[];

#endif
