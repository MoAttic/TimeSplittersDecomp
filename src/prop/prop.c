/* TimeSplitters (USA) v2.00, prop/prop.c. */
#include "../../include/boss.h"
#include "../../include/prop_layout.h"
#include "../../include/ob_layout.h"
#include "../../include/chr_layout.h"
#include "../../include/player_layout.h"
#include "../../include/challenge_layout.h"
#include "../../include/prop.h"
#include "../../include/debugmenu.h"
#include "../../include/game.h"
#include "../../include/lv.h"
#include "../../include/timer.h"
#include "../../include/trig.h"

Prop *propNew(int id, float x, float y, float z, float yaw);

void pickupposRestart(void);
void preloadAddTexName(const char *name, void *arg);

Preload *preloadGetTexName(const char *name);

void propRestartWallMem(void);
void preloadAddOb(int obnum, int arg);
void propDelete(Prop *p);
void obInstDelete(ObInstance *ob);
void propUnattach(Prop *p);
void propRemovePropFromCollisionList(Prop *p);
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int hitPart,
                int hitType, const float *hitDirection, int damageType, int flags);
void nullOverridePointers(Prop *p);
void sceVu0UnitMatrix(float *m);
int soundStart(int sound, float *pos);
void propSetRoom(Prop *p);
int bgRoomGetLevel(int room);
int isroomvisible(int room);
void *memAlloc(int size, int align);
int propNumBallelsNotBlownUp(void);
int isRoomVisibleByAnyPlayer(int room);
void obInstSetOverrideStates(void *ob, int, int, int, int);
int newrnd(void);
void specialfxNewSpawn(int type, float *pos, int rnd, int, Prop *p);

/**
 * Number of pickup position quads in use; starts at 999999.
 * @behavior pickupposRestart and the pickup position functions maintain it.
 */
int num_pickuppos = 999999;

/**
 * Texture number of the pickup position marker, or -1 before it is looked up.
 */
int pickuppos_texnum = -1;

/**
 * Nonzero once the level control panel has been used.
 */
int controlPanelActivated = 0;

/**
 * Frame number of the last hit reaction.
 */
int lastreactionframenum = 0;

/**
 * Static description of every prop id, indexed by id.
 * @behavior Each row holds the kind bit, the model pointer (null until first use), the editor name, the address of the
 *     model file path (0 when the id has no model), two relocation words and the behaviour flags. propNew loads models
 *     on first use and propReset clears the cached pointers.
 * @hazard The path column is an address stored in the int field PropDef::obnum.
 */
PropDef proptable[713] = {
    {8, 0, "CHR01", (int)"host0:ob/chrs/chr01.raw", {0, 0}, 16},
    {8, 0, "CHR02", (int)"host0:ob/chrs/chr02.raw", {1, 0}, 16},
    {8, 0, "CHR03", (int)"host0:ob/chrs/chr03.raw", {0, 0}, 16},
    {8, 0, "CHR04", (int)"host0:ob/chrs/chr04.raw", {1, 0}, 16},
    {8, 0, "CHR05", (int)"host0:ob/chrs/chr05.raw", {0, 0}, 16},
    {8, 0, "CHR06", (int)"host0:ob/chrs/chr06.raw", {1, 0}, 16},
    {8, 0, "CHR07", (int)"host0:ob/chrs/chr07.raw", {0, 0}, 16},
    {8, 0, "CHR08", (int)"host0:ob/chrs/chr08.raw", {1, 0}, 16},
    {8, 0, "CHR09", (int)"host0:ob/chrs/chr09.raw", {0, 0}, 16},
    {8, 0, "CHR10", (int)"host0:ob/chrs/chr10.raw", {1, 0}, 16},
    {8, 0, "CHR11", (int)"host0:ob/chrs/chr11.raw", {0, 0}, 16},
    {8, 0, "CHR12", (int)"host0:ob/chrs/chr12.raw", {1, 0}, 16},
    {8, 0, "CHR13", (int)"host0:ob/chrs/chr13.raw", {0, 0}, 16},
    {8, 0, "CHR14", (int)"host0:ob/chrs/chr14.raw", {1, 0}, 16},
    {8, 0, "CHR15", (int)"host0:ob/chrs/chr15.raw", {0, 0}, 16},
    {8, 0, "CHR16", (int)"host0:ob/chrs/chr16.raw", {1, 0}, 16},
    {8, 0, "CHR17", (int)"host0:ob/chrs/chr17.raw", {0, 0}, 16},
    {8, 0, "CHR18", (int)"host0:ob/chrs/chr18.raw", {1, 0}, 16},
    {8, 0, "CHR19", (int)"host0:ob/chrs/chr19.raw", {0, 0}, 16},
    {8, 0, "CHR20", (int)"host0:ob/chrs/chr20.raw", {0, 0}, 16},
    {8, 0, "CHR21", (int)"host0:ob/chrs/chr21.raw", {0, 0}, 16},
    {8, 0, "CHR22", (int)"host0:ob/chrs/chr22.raw", {0, 0}, 16},
    {8, 0, "CHR23", (int)"host0:ob/chrs/chr23.raw", {0, 0}, 16},
    {8, 0, "CHR24", (int)"host0:ob/chrs/chr24.raw", {1, 0}, 16},
    {8, 0, "CHR25", (int)"host0:ob/chrs/chr25.raw", {0, 0}, 16},
    {8, 0, "CHR26", (int)"host0:ob/chrs/chr26.raw", {1, 0}, 16},
    {8, 0, "CHR27", (int)"host0:ob/chrs/chr27.raw", {1, 0}, 16},
    {8, 0, "CHR28", (int)"host0:ob/chrs/chr28.raw", {0, 0}, 16},
    {8, 0, "CHR29", (int)"host0:ob/chrs/chr29.raw", {0, 0}, 16},
    {8, 0, "CHR30", (int)"host0:ob/chrs/chr30.raw", {0, 0}, 16},
    {8, 0, "CHR31", (int)"host0:ob/chrs/chr31.raw", {0, 0}, 16},
    {8, 0, "CHR32", (int)"host0:ob/chrs/chr32.raw", {0, 0}, 16},
    {8, 0, "CHR33", (int)"host0:ob/chrs/chr33.raw", {0, 0}, 16},
    {8, 0, "CHR34", (int)"host0:ob/chrs/chr34.raw", {0, 0}, 16},
    {8, 0, "CHR35", (int)"host0:ob/chrs/chr35.raw", {0, 0}, 16},
    {8, 0, "CHR36", (int)"host0:ob/chrs/chr36.raw", {0, 0}, 16},
    {8, 0, "CHR37", (int)"host0:ob/chrs/chr37.raw", {0, 0}, 16},
    {8, 0, "CHR38", (int)"host0:ob/chrs/chr38.raw", {0, 0}, 16},
    {8, 0, "CHR39", (int)"host0:ob/chrs/chr39.raw", {0, 0}, 16},
    {8, 0, "CHR40", (int)"host0:ob/chrs/chr40.raw", {0, 0}, 16},
    {8, 0, "CHR41", (int)"host0:ob/chrs/chr41.raw", {0, 0}, 16},
    {8, 0, "CHR42", (int)"host0:ob/chrs/chr42.raw", {0, 0}, 16},
    {8, 0, "CHR43", (int)"host0:ob/chrs/chr43.raw", {0, 0}, 16},
    {8, 0, "CHR44", (int)"host0:ob/chrs/chr44.raw", {0, 0}, 16},
    {8, 0, "CHR45", (int)"host0:ob/chrs/chr45.raw", {0, 0}, 16},
    {8, 0, "CHR46", (int)"host0:ob/chrs/chr46.raw", {0, 0}, 16},
    {8, 0, "CHR47", (int)"host0:ob/chrs/chr47.raw", {0, 0}, 16},
    {8, 0, "CHR48", (int)"host0:ob/chrs/chr48.raw", {0, 0}, 16},
    {8, 0, "CHR49", (int)"host0:ob/chrs/chr49.raw", {0, 0}, 16},
    {8, 0, "CHR50", (int)"host0:ob/chrs/chr50.raw", {0, 0}, 16},
    {8, 0, "CHR51", (int)"host0:ob/chrs/chr51.raw", {0, 0}, 16},
    {8, 0, "CHR52", (int)"host0:ob/chrs/chr52.raw", {0, 0}, 16},
    {8, 0, "CHR53", (int)"host0:ob/chrs/chr53.raw", {0, 0}, 16},
    {8, 0, "CHR54", (int)"host0:ob/chrs/chr54.raw", {1, 0}, 16},
    {8, 0, "CHR55", (int)"host0:ob/chrs/chr55.raw", {1, 0}, 16},
    {8, 0, "CHR56", (int)"host0:ob/chrs/chr56.raw", {0, 0}, 16},
    {8, 0, "CHR57", (int)"host0:ob/chrs/chr57.raw", {0, 0}, 16},
    {8, 0, "CHR58", (int)"host0:ob/chrs/chr58.raw", {0, 0}, 16},
    {8, 0, "CHR59", (int)"host0:ob/chrs/chr59.raw", {1, 0}, 16},
    {8, 0, "CHR60", (int)"host0:ob/chrs/chr60.raw", {0, 0}, 16},
    {8, 0, "CHR61", (int)"host0:ob/chrs/chr61.raw", {0, 0}, 16},
    {8, 0, "CHR62", (int)"host0:ob/chrs/chr62.raw", {0, 0}, 16},
    {8, 0, "CHR63", (int)"host0:ob/chrs/chr63.raw", {0, 0}, 16},
    {8, 0, "CHR64", (int)"host0:ob/chrs/chr64.raw", {0, 0}, 16},
    {8, 0, "CHR65", (int)"host0:ob/chrs/chr65.raw", {0, 0}, 16},
    {8, 0, "CHR66", (int)"host0:ob/chrs/chr66.raw", {0, 0}, 16},
    {8, 0, "CHR67", (int)"host0:ob/chrs/chr67.raw", {0, 0}, 16},
    {8, 0, "CHR68", (int)"host0:ob/chrs/chr68.raw", {0, 0}, 16},
    {8, 0, "CHR69", (int)"host0:ob/chrs/chr69.raw", {0, 0}, 16},
    {8, 0, "CHR70", (int)"host0:ob/chrs/chr70.raw", {0, 0}, 16},
    {8, 0, "CHR71", (int)"host0:ob/chrs/chr71.raw", {0, 0}, 16},
    {8, 0, "CHR72", (int)"host0:ob/chrs/chr72.raw", {0, 0}, 16},
    {8, 0, "CHR73", (int)"host0:ob/chrs/chr73.raw", {0, 0}, 16},
    {8, 0, "CHR74", (int)"host0:ob/chrs/chr74.raw", {0, 0}, 16},
    {8, 0, "CHR75", (int)"host0:ob/chrs/chr75.raw", {0, 0}, 16},
    {8, 0, "CHR76", (int)"host0:ob/chrs/chr76.raw", {0, 0}, 16},
    {8, 0, "CHR77", (int)"host0:ob/chrs/chr77.raw", {0, 0}, 16},
    {8, 0, "CHR78", (int)"host0:ob/chrs/chr78.raw", {0, 0}, 16},
    {8, 0, "CHR79", (int)"host0:ob/chrs/chr79.raw", {0, 0}, 16},
    {8, 0, "CHR80", (int)"host0:ob/chrs/chr80.raw", {-1, 0}, 16},
    {8, 0, "FE_CHR01", (int)"host0:front/data/fe_chrs/chr01.raw", {0, 0}, 16},
    {8, 0, "FE_CHR02", (int)"host0:front/data/fe_chrs/chr02.raw", {1, 0}, 16},
    {8, 0, "FE_CHR03", (int)"host0:front/data/fe_chrs/chr03.raw", {0, 0}, 16},
    {8, 0, "FE_CHR04", (int)"host0:front/data/fe_chrs/chr04.raw", {1, 0}, 16},
    {8, 0, "FE_CHR05", (int)"host0:front/data/fe_chrs/chr05.raw", {0, 0}, 16},
    {8, 0, "FE_CHR06", (int)"host0:front/data/fe_chrs/chr06.raw", {1, 0}, 16},
    {8, 0, "FE_CHR07", (int)"host0:front/data/fe_chrs/chr07.raw", {0, 0}, 16},
    {8, 0, "FE_CHR08", (int)"host0:front/data/fe_chrs/chr08.raw", {1, 0}, 16},
    {8, 0, "FE_CHR09", (int)"host0:front/data/fe_chrs/chr09.raw", {0, 0}, 16},
    {8, 0, "FE_CHR10", (int)"host0:front/data/fe_chrs/chr10.raw", {1, 0}, 16},
    {8, 0, "FE_CHR11", (int)"host0:front/data/fe_chrs/chr11.raw", {0, 0}, 16},
    {8, 0, "FE_CHR12", (int)"host0:front/data/fe_chrs/chr12.raw", {1, 0}, 16},
    {8, 0, "FE_CHR13", (int)"host0:front/data/fe_chrs/chr13.raw", {0, 0}, 16},
    {8, 0, "FE_CHR14", (int)"host0:front/data/fe_chrs/chr14.raw", {1, 0}, 16},
    {8, 0, "FE_CHR15", (int)"host0:front/data/fe_chrs/chr15.raw", {0, 0}, 16},
    {8, 0, "FE_CHR16", (int)"host0:front/data/fe_chrs/chr16.raw", {1, 0}, 16},
    {8, 0, "FE_CHR17", (int)"host0:front/data/fe_chrs/chr17.raw", {0, 0}, 16},
    {8, 0, "FE_CHR18", (int)"host0:front/data/fe_chrs/chr18.raw", {1, 0}, 16},
    {8, 0, "FE_CHR19", (int)"host0:front/data/fe_chrs/chr19.raw", {0, 0}, 16},
    {8, 0, "FE_CHR20", (int)"host0:front/data/fe_chrs/chr20.raw", {0, 0}, 16},
    {8, 0, "FE_CHR21", (int)"host0:front/data/fe_chrs/chr21.raw", {0, 0}, 16},
    {8, 0, "FE_CHR22", (int)"host0:front/data/fe_chrs/chr22.raw", {0, 0}, 16},
    {8, 0, "FE_CHR23", (int)"host0:front/data/fe_chrs/chr23.raw", {0, 0}, 16},
    {8, 0, "FE_CHR24", (int)"host0:front/data/fe_chrs/chr24.raw", {1, 0}, 16},
    {8, 0, "FE_CHR25", (int)"host0:front/data/fe_chrs/chr25.raw", {0, 0}, 16},
    {8, 0, "FE_CHR26", (int)"host0:front/data/fe_chrs/chr26.raw", {1, 0}, 16},
    {8, 0, "FE_CHR27", (int)"host0:front/data/fe_chrs/chr27.raw", {1, 0}, 16},
    {8, 0, "FE_CHR28", (int)"host0:front/data/fe_chrs/chr28.raw", {0, 0}, 16},
    {8, 0, "FE_CHR29", (int)"host0:front/data/fe_chrs/chr29.raw", {0, 0}, 16},
    {8, 0, "FE_CHR30", (int)"host0:front/data/fe_chrs/chr30.raw", {0, 0}, 16},
    {8, 0, "FE_CHR31", (int)"host0:front/data/fe_chrs/chr31.raw", {0, 0}, 16},
    {8, 0, "FE_CHR32", (int)"host0:front/data/fe_chrs/chr32.raw", {0, 0}, 16},
    {8, 0, "FE_CHR33", (int)"host0:front/data/fe_chrs/chr33.raw", {0, 0}, 16},
    {8, 0, "FE_CHR34", (int)"host0:front/data/fe_chrs/chr34.raw", {0, 0}, 16},
    {8, 0, "FE_CHR35", (int)"host0:front/data/fe_chrs/chr35.raw", {0, 0}, 16},
    {8, 0, "FE_CHR36", (int)"host0:front/data/fe_chrs/chr36.raw", {0, 0}, 16},
    {8, 0, "FE_CHR37", (int)"host0:front/data/fe_chrs/chr37.raw", {0, 0}, 16},
    {8, 0, "FE_CHR38", (int)"host0:front/data/fe_chrs/chr38.raw", {0, 0}, 16},
    {8, 0, "FE_CHR39", (int)"host0:front/data/fe_chrs/chr39.raw", {0, 0}, 16},
    {8, 0, "FE_CHR40", (int)"host0:front/data/fe_chrs/chr40.raw", {0, 0}, 16},
    {8, 0, "FE_CHR41", (int)"host0:front/data/fe_chrs/chr41.raw", {0, 0}, 16},
    {8, 0, "FE_CHR42", (int)"host0:front/data/fe_chrs/chr42.raw", {0, 0}, 16},
    {8, 0, "FE_CHR43", (int)"host0:front/data/fe_chrs/chr43.raw", {0, 0}, 16},
    {8, 0, "FE_CHR44", (int)"host0:front/data/fe_chrs/chr44.raw", {0, 0}, 16},
    {8, 0, "FE_CHR45", (int)"host0:front/data/fe_chrs/chr45.raw", {0, 0}, 16},
    {8, 0, "FE_CHR46", (int)"host0:front/data/fe_chrs/chr46.raw", {0, 0}, 16},
    {8, 0, "FE_CHR47", (int)"host0:front/data/fe_chrs/chr47.raw", {0, 0}, 16},
    {8, 0, "FE_CHR48", (int)"host0:front/data/fe_chrs/chr48.raw", {0, 0}, 16},
    {8, 0, "FE_CHR49", (int)"host0:front/data/fe_chrs/chr49.raw", {0, 0}, 16},
    {8, 0, "FE_CHR50", (int)"host0:front/data/fe_chrs/chr50.raw", {0, 0}, 16},
    {8, 0, "FE_CHR51", (int)"host0:front/data/fe_chrs/chr51.raw", {0, 0}, 16},
    {8, 0, "FE_CHR52", (int)"host0:front/data/fe_chrs/chr52.raw", {0, 0}, 16},
    {8, 0, "FE_CHR53", (int)"host0:front/data/fe_chrs/chr53.raw", {0, 0}, 16},
    {8, 0, "FE_CHR54", (int)"host0:front/data/fe_chrs/chr54.raw", {1, 0}, 16},
    {8, 0, "FE_CHR55", (int)"host0:front/data/fe_chrs/chr55.raw", {1, 0}, 16},
    {8, 0, "FE_CHR56", (int)"host0:front/data/fe_chrs/chr56.raw", {0, 0}, 16},
    {8, 0, "FE_CHR57", (int)"host0:front/data/fe_chrs/chr57.raw", {0, 0}, 16},
    {8, 0, "FE_CHR58", (int)"host0:front/data/fe_chrs/chr58.raw", {0, 0}, 16},
    {8, 0, "FE_CHR59", (int)"host0:front/data/fe_chrs/chr59.raw", {1, 0}, 16},
    {8, 0, "FE_CHR60", (int)"host0:front/data/fe_chrs/chr60.raw", {0, 0}, 16},
    {8, 0, "FE_CHR61", (int)"host0:front/data/fe_chrs/chr61.raw", {0, 0}, 16},
    {8, 0, "FE_CHR62", (int)"host0:front/data/fe_chrs/chr62.raw", {0, 0}, 16},
    {8, 0, "FE_CHR63", (int)"host0:front/data/fe_chrs/chr63.raw", {0, 0}, 16},
    {8, 0, "FE_CHR64", (int)"host0:front/data/fe_chrs/chr64.raw", {0, 0}, 16},
    {8, 0, "FE_CHR65", (int)"host0:front/data/fe_chrs/chr65.raw", {0, 0}, 16},
    {8, 0, "FE_CHR66", (int)"host0:front/data/fe_chrs/chr66.raw", {0, 0}, 16},
    {8, 0, "FE_CHR67", (int)"host0:front/data/fe_chrs/chr67.raw", {0, 0}, 16},
    {8, 0, "FE_CHR68", (int)"host0:front/data/fe_chrs/chr68.raw", {0, 0}, 16},
    {8, 0, "FE_CHR69", (int)"host0:front/data/fe_chrs/chr69.raw", {0, 0}, 16},
    {8, 0, "FE_CHR70", (int)"host0:front/data/fe_chrs/chr70.raw", {0, 0}, 16},
    {8, 0, "FE_CHR71", (int)"host0:front/data/fe_chrs/chr71.raw", {0, 0}, 16},
    {8, 0, "FE_CHR72", (int)"host0:front/data/fe_chrs/chr72.raw", {0, 0}, 16},
    {8, 0, "FE_CHR73", (int)"host0:front/data/fe_chrs/chr73.raw", {0, 0}, 16},
    {8, 0, "FE_CHR74", (int)"host0:front/data/fe_chrs/chr74.raw", {0, 0}, 16},
    {8, 0, "FE_CHR75", (int)"host0:front/data/fe_chrs/chr75.raw", {0, 0}, 16},
    {8, 0, "FE_CHR76", (int)"host0:front/data/fe_chrs/chr76.raw", {0, 0}, 16},
    {8, 0, "FE_CHR77", (int)"host0:front/data/fe_chrs/chr77.raw", {0, 0}, 16},
    {8, 0, "FE_CHR78", (int)"host0:front/data/fe_chrs/chr78.raw", {0, 0}, 16},
    {8, 0, "FE_CHR79", (int)"host0:front/data/fe_chrs/chr79.raw", {0, 0}, 16},
    {1, 0, "MPH_PROP", (int)"host0:ob/props/maleperhor_prop.raw", {-1, 0}, 1},
    {1, 0, "FFC_PROP", (int)"host0:ob/props/fefutcopprop2.raw", {-1, 0}, 1},
    {1, 0, "FHD_PROP", (int)"host0:ob/props/femalehoodprop.raw", {-1, 0}, 1},
    {1, 0, "FRB_PROP", (int)"host0:ob/props/femalerobotprop.raw", {-1, 0}, 1},
    {1, 0, "MCP_PROP", (int)"host0:ob/props/malecopprop.raw", {-1, 0}, 1},
    {1, 0, "MRD_PROP", (int)"host0:ob/props/maleresdogprop.raw", {-1, 0}, 1},
    {1, 0, "MMB_PROP", (int)"host0:ob/props/mrbigprop.raw", {-1, 0}, 1},
    {1, 0, "MSS_PROP", (int)"host0:ob/props/skinnyswatprop.raw", {-1, 0}, 1},
    {1, 0, "SWT_PROP", (int)"host0:ob/props/swampthingprop2.raw", {-1, 0}, 1},
    {1, 0, "FSM_PROP", (int)"host0:ob/props/fespacemarineprop.raw", {-1, 0}, 1},
    {4, 0, "DOOR1", (int)"host0:ob/door1/door1.raw", {-1, 0}, 11},
    {4, 0, "DOOR2", (int)"host0:ob/door2/door2.raw", {-1, 0}, 11},
    {4, 0, "DOOR3", (int)"host0:ob/door3/door3.raw", {-1, 0}, 11},
    {4, 0, "DOOR4", (int)"host0:ob/door4/door4.raw", {-1, 0}, 11},
    {4, 0, "DOOR5", (int)"host0:ob/door5/door5.raw", {-1, 0}, 11},
    {4, 0, "DOOR6", (int)"host0:ob/door6/door6.raw", {-1, 0}, 11},
    {4, 0, "DOOR7", (int)"host0:ob/door7/door7.raw", {-1, 0}, 11},
    {4, 0, "DOOR8", (int)"host0:ob/door8/door8.raw", {-1, 0}, 11},
    {4, 0, "DOOR9", (int)"host0:ob/door9/door9.raw", {-1, 0}, 11},
    {4, 0, "DOOR10", (int)"host0:ob/door10/door10.raw", {-1, 0}, 11},
    {4, 0, "DOOR_SCIFI_1", (int)"host0:ob/door_scifi_1/door_scifi_1.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR1", (int)"host0:ob/mansiondoors/mansiondoor1.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR2", (int)"host0:ob/mansiondoors/mansiondoor2.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR3", (int)"host0:ob/mansiondoors/mansiondoor3.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR4", (int)"host0:ob/mansiondoors/mansiondoor4.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR5", (int)"host0:ob/mansiondoors/mansiondoor5.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR6", (int)"host0:ob/mansiondoors/mansiondoor6.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR7", (int)"host0:ob/mansiondoors/mansiondoor7.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR8", (int)"host0:ob/mansiondoors/mansiondoor8.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR9", (int)"host0:ob/mansiondoors/mansiondoor9.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR10", (int)"host0:ob/mansiondoors/mansiondoor10.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR11", (int)"host0:ob/mansiondoors/mansiondoor11.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR12", (int)"host0:ob/mansiondoors/mansiondoor12.raw", {-1, 0}, 11},
    {4, 0, "MANSIONDOOR13", (int)"host0:ob/mansiondoors/mansiondoor13.raw", {-1, 0}, 11},
    {4, 0, "VILLAGEDOOR1", (int)"host0:ob/door1/villagedoor1.raw", {-1, 0}, 11},
    {1, 0, "CRATE1", (int)"host0:ob/crate1/crate1.raw", {-1, 0}, 23},
    {1, 0, "CRATE2", (int)"host0:ob/crate2/crate2.raw", {-1, 0}, 23},
    {1, 0, "CHAIR1", (int)"host0:ob/chair1/chair1.raw", {-1, 0}, 23},
    {1, 0, "DRUM1", (int)"host0:ob/drum1/drum1.raw", {-1, 0}, 23},
    {1, 0, "DRUM2", (int)"host0:ob/drum2/drum2.raw", {-1, 0}, 23},
    {1, 0, "TOMBBOX", (int)"host0:ob/tombbox/tombbox.raw", {-1, 0}, 0},
    {1, 0, "CASK", (int)"host0:ob/cask1/cask1.raw", {-1, 0}, 23},
    {1, 0, "CRYSTALS", (int)"host0:ob/defend/crystals.raw", {-1, 0}, 23},
    {1, 0, "TOXICBARREL", (int)"host0:ob/defend/toxicbarrel.raw", {-1, 0}, 23},
    {1, 0, "SKY1", (int)"host0:ob/sky1/sky1.raw", {-1, 0}, 0},
    {1, 0, "SKY2", (int)"host0:ob/sky2/sky2.raw", {-1, 0}, 0},
    {1, 0, "SKY3", (int)"host0:ob/sky3/sky3.raw", {-1, 0}, 0},
    {1, 0, "SKY4", (int)"host0:ob/sky4/sky4.raw", {-1, 0}, 0},
    {1, 0, "SKY5", (int)"host0:ob/sky5/sky5.raw", {-1, 0}, 0},
    {1, 0, "SKY6", (int)"host0:ob/sky6/sky6.raw", {-1, 0}, 0},
    {1, 0, "SKY7", (int)"host0:ob/sky7/sky7.raw", {-1, 0}, 0},
    {1, 0, "SKY8", (int)"host0:ob/sky8/sky8.raw", {-1, 0}, 0},
    {1, 0, "SKY9", (int)"host0:ob/sky9/sky9.raw", {-1, 0}, 0},
    {1, 0, "SKY10", (int)"host0:ob/sky10/sky10.raw", {-1, 0}, 0},
    {1, 0, "SKY11", (int)"host0:ob/sky11/sky11.raw", {-1, 0}, 0},
    {1, 0, "SKY12", (int)"host0:ob/sky12/sky12.raw", {-1, 0}, 0},
    {1, 0, "SKY13", (int)"host0:ob/sky13/sky13.raw", {-1, 0}, 0},
    {1, 0, "SKY14", (int)"host0:ob/sky14/sky14.raw", {-1, 0}, 0},
    {1, 0, "SKY15", (int)"host0:ob/sky15/sky15.raw", {-1, 0}, 0},
    {1, 0, "CARTRIDGE1", (int)"host0:ob/cartridge1/cartridge1.raw", {-1, 0}, 0},
    {1, 0, "CARTRIDGE2", (int)"host0:ob/cartridge2/cartridge2.raw", {-1, 0}, 0},
    {1, 0, "CARTRIDGE3", (int)"host0:ob/cartridge3/cartridge3.raw", {-1, 0}, 0},
    {1, 0, "CARTRIDGE4", (int)"host0:ob/cartridge4/cartridge4.raw", {-1, 0}, 0},
    {1, 0, "CARTRIDGE5", (int)"host0:ob/cartridge5/cartridge5.raw", {-1, 0}, 0},
    {1, 0, "ROCKET1", (int)"host0:ob/rocket1/rocket1.raw", {-1, 0}, 0},
    {1, 0, "GRENADE1", (int)"host0:ob/grenade1/grenade1.raw", {-1, 0}, 0},
    {1, 0, "GRENADE2", (int)"host0:ob/grenade2/grenade2.raw", {-1, 0}, 0},
    {1, 0, "PROXIMITYMINE", (int)"host0:ob/proximitymine/proximitymine.raw", {-1, 0}, 0},
    {1, 0, "PROXIMITYMINEBASE", (int)"host0:ob/proximitymine/proximityminebase.raw", {-1, 0}, 0},
    {1, 0, "PROXIMITYMINEMINE", (int)"host0:ob/proximitymine/proximityminemine.raw", {-1, 0}, 0},
    {1, 0, "PROXIMITYMINECLIP", (int)"host0:ob/proximitymine/proximitymineclip.raw", {-1, 0}, 0},
    {1, 0, "REMOTEMINE", (int)"host0:ob/remotemine/remotemine.raw", {-1, 0}, 0},
    {1, 0, "TIMEDMINE", (int)"host0:ob/timedmine/timedmine.raw", {-1, 0}, 0},
    {1, 0, "TNT", (int)"host0:ob/tnt/tnt.raw", {-1, 0}, 0},
    {1, 0, "BRICK", (int)"host0:ob/brick/brick.raw", {-1, 0}, 0},
    {1, 0, "ICON_O", (int)"host0:ob/mapmaker/mini_icon_o.raw", {-1, 0}, 0},
    {1, 0, "ICON_X", (int)"host0:ob/mapmaker/mini_icon_x.raw", {-1, 0}, 0},
    {1, 0, "ICON_GUN", (int)"host0:ob/mapmaker/mini_icon_gun.raw", {-1, 0}, 0},
    {1, 0, "ICON_BAG", (int)"host0:ob/mapmaker/mini_icon_bag.raw", {-1, 0}, 0},
    {1, 0, "ICON_START", (int)"host0:ob/mapmaker/mini_icon_start.raw", {-1, 0}, 0},
    {1, 0, "ICON_HEALTH", (int)"host0:ob/mapmaker/mini_icon_health.raw", {-1, 0}, 0},
    {1, 0, "ICON_ARMOUR_LOW", (int)"host0:ob/mapmaker/mini_icon_armour_low.raw", {-1, 0}, 0},
    {1, 0, "ICON_ARMOUR_HIGH", (int)"host0:ob/mapmaker/mini_icon_armour_high.raw", {-1, 0}, 0},
    {1, 0, "ICON_DROP1", (int)"host0:ob/mapmaker/mini_icon_drop1.raw", {-1, 0}, 0},
    {1, 0, "ICON_DROP2", (int)"host0:ob/mapmaker/mini_icon_drop2.raw", {-1, 0}, 0},
    {1, 0, "ICON_DROP3", (int)"host0:ob/mapmaker/mini_icon_drop3.raw", {-1, 0}, 0},
    {1, 0, "ICON_DROP4", (int)"host0:ob/mapmaker/mini_icon_drop4.raw", {-1, 0}, 0},
    {128, 0, "SCANNER", (int)"host0:ob/scanner/scanner.raw", {-1, 0}, 17},
    {128, 0, "CLOCK", (int)"host0:ob/clock/clock.raw", {-1, 0}, 17},
    {128, 0, "PUBSIGN", (int)"host0:ob/pubsign/pubsign.raw", {-1, 0}, 17},
    {128, 0, "BOATSIGN", (int)"host0:ob/boatsign/boatsign.raw", {-1, 0}, 17},
    {128, 0, "GONG", (int)"host0:ob/gong/gong.raw", {-1, 0}, 17},
    {128, 0, "FAN", (int)"host0:ob/fan/fan.raw", {-1, 0}, 17},
    {128, 0, "FANSHADOW", (int)"host0:ob/fan/fanshadow.raw", {-1, 0}, 0},
    {128, 0, "FANSCIFI", (int)"host0:ob/fan/fanscifi.raw", {-1, 0}, 17},
    {128, 0, "BANNER", (int)"host0:ob/chinese/banner.raw", {-1, 0}, 17},
    {128, 0, "STREAMERS", (int)"host0:ob/chinese/streamers.raw", {-1, 0}, 0},
    {128, 0, "LANTERN", (int)"host0:ob/chinese/lantern.raw", {-1, 0}, 17},
    {128, 0, "BLOODYCHAIR", (int)"host0:ob/chinese/chair.raw", {-1, 0}, 23},
    {128, 0, "ELECTRICITY", (int)"host0:ob/lab/electricity.raw", {-1, 0}, 0},
    {128, 0, "LABOUTERWHEELS", (int)"host0:ob/lab/outerwheels.raw", {-1, 0}, 17},
    {128, 0, "LABINNERWHEELS", (int)"host0:ob/lab/innerwheelsa.raw", {-1, 0}, 17},
    {128, 0, "LABINNERWHEELS", (int)"host0:ob/lab/innerwheelsb.raw", {-1, 0}, 17},
    {128, 0, "LABINNERWHEELS", (int)"host0:ob/lab/innerwheelsc.raw", {-1, 0}, 17},
    {128, 0, "LABINNERWHEELS", (int)"host0:ob/lab/innerwheelsd.raw", {-1, 0}, 17},
    {128, 0, "LABPOLE", (int)"host0:ob/lab/pole.raw", {-1, 0}, 17},
    {128, 0, "SPACESHIP1", (int)"host0:ob/spaceship/spaceship1.raw", {-1, 0}, 17},
    {128, 0, "SPACESHIP2", (int)"host0:ob/spaceship/spaceship2.raw", {-1, 0}, 17},
    {128, 0, "SPACESHIP3", (int)"host0:ob/spaceship/spaceship3.raw", {-1, 0}, 17},
    {128, 0, "GREENTHING", (int)"host0:ob/spaceship/greenthing.raw", {-1, 0}, 0},
    {128, 0, "BIGSHIP", (int)"host0:ob/spaceship/bigship.raw", {-1, 0}, 17},
    {128, 0, "CHANDELIER", (int)"host0:ob/mansion/chandelier.raw", {-1, 0}, 17},
    {128, 0, "MALLCLOCK", (int)"host0:ob/clock/clock2.raw", {-1, 0}, 17},
    {128, 0, "GRAVEYARDMOON", (int)"host0:ob/moon/graveyardmoon.raw", {-1, 0}, 0},
    {128, 0, "CHINESEFAN", (int)"host0:ob/fan/fanchinese.raw", {-1, 0}, 17},
    {128, 0, "HOLOGRAM", (int)"host0:ob/spaceship/hologram.raw", {-1, 0}, 0},
    {128, 0, "LASER", (int)"host0:ob/spaceship/laser.raw", {-1, 0}, 0},
    {128, 0, "WATERFALL", (int)"host0:ob/water/waterfall.raw", {-1, 0}, 0},
    {128, 0, "WATERFALL2", (int)"host0:ob/water/waterfall2.raw", {-1, 0}, 0},
    {128, 0, "LIFT", (int)"host0:ob/lift/lift.raw", {-1, 0}, 0},
    {1, 0, "PLANETDOOR", (int)"host0:ob/door1/planetdoor.raw", {-1, 0}, 23},
    {4, 0, "SPACEWAYSDOOR", (int)"host0:ob/door1/spacewaysdoor.raw", {-1, 0}, 11},
    {4, 0, "DOCKSDOOR", (int)"host0:ob/door1/docksdoor.raw", {-1, 0}, 11},
    {4, 0, "TOMBXTRADOOR", (int)"host0:ob/door1/tombxtradoor.raw", {-1, 0}, 11},
    {128, 0, "TOMBTORCH", (int)"host0:ob/torch/torch.raw", {-1, 0}, 0},
    {128, 0, "PLANETMOON", (int)"host0:ob/moon/planetmoon.raw", {-1, 0}, 0},
    {128, 0, "TOMBSUN", (int)"host0:ob/sun/tombsun.raw", {-1, 0}, 0},
    {128, 0, "TOMBFLARE", (int)"host0:ob/sun/tombflare.raw", {-1, 0}, 0},
    {1, 0, "CONTROLPANEL", (int)"host0:ob/control/control.raw", {-1, 0}, 23},
    {1, 0, "CRATE3", (int)"host0:ob/crate3/crate3.raw", {-1, 0}, 23},
    {128, 0, "FANMALL1", (int)"host0:ob/fan/mallfan1.raw", {-1, 0}, 17},
    {128, 0, "FANMALL2", (int)"host0:ob/fan/mallfan2.raw", {-1, 0}, 17},
    {1, 0, "CRATE4METAL", (int)"host0:ob/crate4/crate4.raw", {-1, 0}, 23},
    {1, 0, "CRATE5SPACE", (int)"host0:ob/crate5/crate5.raw", {-1, 0}, 23},
    {1, 0, "CRATE6PLAIN", (int)"host0:ob/crate6/crate6.raw", {-1, 0}, 23},
    {128, 0, "PLANETSPAWN", (int)"host0:ob/spawnfx/planetspawn.raw", {-1, 0}, 32},
    {128, 0, "PLANETSPAWN2", (int)"host0:ob/spawnfx/planetspawn2.raw", {-1, 0}, 32},
    {128, 0, "ROTATESPAWNRED", (int)"host0:ob/spawnfx/rotatespawnred.raw", {-1, 0}, 32},
    {128, 0, "ROTATESPAWNYELLOW", (int)"host0:ob/spawnfx/rotatespawnyellow.raw", {-1, 0}, 32},
    {128, 0, "ROTATESPAWNBLUE", (int)"host0:ob/spawnfx/rotatespawnblue.raw", {-1, 0}, 32},
    {128, 0, "ROTATESPAWNGREEN", (int)"host0:ob/spawnfx/rotatespawngreen.raw", {-1, 0}, 32},
    {128, 0, "BLASTSPAWNRED", (int)"host0:ob/spawnfx/blastspawnred.raw", {-1, 0}, 32},
    {128, 0, "BLASTSPAWNYELLOW", (int)"host0:ob/spawnfx/blastspawnyellow.raw", {-1, 0}, 32},
    {128, 0, "BLASTSPAWNBLUE", (int)"host0:ob/spawnfx/blastspawnblue.raw", {-1, 0}, 32},
    {128, 0, "BLASTSPAWNGREEN", (int)"host0:ob/spawnfx/blastspawngreen.raw", {-1, 0}, 32},
    {128, 0, "RINGSPAWNRED", (int)"host0:ob/spawnfx/ringspawnred.raw", {-1, 0}, 32},
    {128, 0, "RINGSPAWNYELLOW", (int)"host0:ob/spawnfx/ringspawnyellow.raw", {-1, 0}, 32},
    {128, 0, "RINGSPAWNBLUE", (int)"host0:ob/spawnfx/ringspawnblue.raw", {-1, 0}, 32},
    {128, 0, "RINGSPAWNGREEN", (int)"host0:ob/spawnfx/ringspawngreen.raw", {-1, 0}, 32},
    {128, 0, "SPLITTERDOME", (int)"host0:ob/spawnfx/splitterdome.raw", {-1, 0}, 32},
    {256, 0, "JEEP1", (int)"host0:ob/jeep1/jeep1.raw", {-1, 0}, 15},
    {256, 0, "LORRY", (int)"host0:ob/lorry/lorry.raw", {-1, 0}, 15},
    {256, 0, "TAXI", (int)"host0:ob/taxi/taxi.raw", {-1, 0}, 15},
    {256, 0, "COPTER", (int)"host0:ob/copter/copter.raw", {-1, 0}, 0},
    {256, 0, "PLANE", (int)"host0:ob/plane/plane.raw", {-1, 0}, 0},
    {128, 0, "BOAT", (int)"host0:ob/water/boat.raw", {-1, 0}, 0},
    {1024, 0, "WATER1", (int)"host0:ob/water/water1.raw", {-1, 0}, 0},
    {1024, 0, "WATER2", (int)"host0:ob/water/water2.raw", {-1, 0}, 0},
    {1024, 0, "WATER3", (int)"host0:ob/water/water3.raw", {-1, 0}, 0},
    {128, 0, "DOCKSMOON", (int)"host0:ob/moon/docks_moon.raw", {-1, 0}, 0},
    {128, 0, "REFLECTIONS", (int)"host0:ob/water/reflections.raw", {-1, 0}, 0},
    {64, 0, "BAG1", (int)"host0:ob/bag1/bag1.raw", {-1, 0}, 0},
    {64, 0, "BAG2", (int)"host0:ob/bag2/bag2.raw", {-1, 0}, 0},
    {64, 0, "BAG3", (int)"host0:ob/bag3/bag3.raw", {-1, 0}, 0},
    {64, 0, "BAG4", (int)"host0:ob/bag4/bag4.raw", {-1, 0}, 0},
    {64, 0, "BAG5", (int)"host0:ob/bag5/bag5.raw", {-1, 0}, 0},
    {64, 0, "LOBSTER", (int)"host0:ob/bag6/bag6.raw", {-1, 0}, 0},
    {64, 0, "ANKH", (int)"host0:ob/bag7/bag7.raw", {-1, 0}, 0},
    {64, 0, "BAG8", (int)"host0:ob/bag8/bag8.raw", {-1, 0}, 0},
    {64, 0, "BAG9", (int)"host0:ob/bag9/bag9.raw", {-1, 0}, 0},
    {64, 0, "BAG10", (int)"host0:ob/bag10/bag10.raw", {-1, 0}, 0},
    {64, 0, "FILES", (int)"host0:ob/storybags/files.raw", {-1, 0}, 0},
    {64, 0, "PLANS", (int)"host0:ob/storybags/plans.raw", {-1, 0}, 0},
    {64, 0, "ARTEFACT", (int)"host0:ob/storybags/artefact.raw", {-1, 0}, 0},
    {64, 0, "JEWELS", (int)"host0:ob/storybags/jewels.raw", {-1, 0}, 0},
    {64, 0, "BRAIN", (int)"host0:ob/storybags/brain.raw", {-1, 0}, 0},
    {64, 0, "REMAINS", (int)"host0:ob/storybags/remains.raw", {-1, 0}, 0},
    {64, 0, "RANSOM", (int)"host0:ob/storybags/ransom.raw", {-1, 0}, 0},
    {64, 0, "DUTYFREE", (int)"host0:ob/storybags/dutyfree.raw", {-1, 0}, 0},
    {64, 0, "DROP1", (int)"host0:ob/drop1/drop1.raw", {-1, 0}, 0},
    {64, 0, "DROP2", (int)"host0:ob/drop2/drop2.raw", {-1, 0}, 0},
    {64, 0, "DROP3", (int)"host0:ob/drop3/drop3.raw", {-1, 0}, 0},
    {64, 0, "DROP4", (int)"host0:ob/drop4/drop4.raw", {-1, 0}, 0},
    {64, 0, "AMMOSMALL", (int)"host0:ob/ammo/ammosmall.raw", {-1, 0}, 0},
    {64, 0, "AMMOBIG", (int)"host0:ob/ammo/ammobig.raw", {-1, 0}, 0},
    {64, 0, "AMMOSHELL", (int)"host0:ob/ammo/ammoshell.raw", {-1, 0}, 0},
    {64, 0, "AMMOPLASMA", (int)"host0:ob/ammo/ammoplasma.raw", {-1, 0}, 0},
    {64, 0, "AMMOROCKET", (int)"host0:ob/ammo/ammorocket.raw", {-1, 0}, 0},
    {64, 0, "AMMOGRENADE", (int)"host0:ob/ammo/ammogrenade.raw", {-1, 0}, 0},
    {64, 0, "AMMOBRICK", (int)"host0:ob/ammo/ammobrick.raw", {-1, 0}, 0},
    {64, 0, "AMMOREMOTE", (int)"host0:ob/ammo/ammoremote.raw", {-1, 0}, 0},
    {64, 0, "AMMOTIMED", (int)"host0:ob/ammo/ammotimed.raw", {-1, 0}, 0},
    {64, 0, "AMMOPROXIMITY", (int)"host0:ob/ammo/ammoproximity.raw", {-1, 0}, 0},
    {64, 0, "AMMOTNT", (int)"host0:ob/ammo/ammotnt.raw", {-1, 0}, 0},
    {64, 0, "HEALTH1", (int)"host0:ob/health1/health1.raw", {-1, 0}, 0},
    {64, 0, "ARMOUR1HORROR", (int)"host0:ob/armour/armour1old.raw", {-1, 0}, 0},
    {64, 0, "ARMOUR2HORROR", (int)"host0:ob/armour/armour2old.raw", {-1, 0}, 0},
    {64, 0, "ARMOUR1PERIOD", (int)"host0:ob/armour/armour1conv.raw", {-1, 0}, 0},
    {64, 0, "ARMOUR2PERIOD", (int)"host0:ob/armour/armour2conv.raw", {-1, 0}, 0},
    {64, 0, "ARMOUR1SCIFI", (int)"host0:ob/armour/armour1future.raw", {-1, 0}, 0},
    {64, 0, "ARMOUR2SCIFI", (int)"host0:ob/armour/armour2future.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN1", (int)"host0:ob/chrgun1/chrgun1.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN2", (int)"host0:ob/chrgun2/chrgun2.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN3", (int)"host0:ob/chrgun3/chrgun3.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN4", (int)"host0:ob/chrgun4/chrgun4.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN5", (int)"host0:ob/chrgun5/chrgun5.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN6", (int)"host0:ob/chrgun6/chrgun6.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN7", (int)"host0:ob/chrgun7/chrgun7.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN8", (int)"host0:ob/chrgun8/chrgun8.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN9", (int)"host0:ob/chrgun9/chrgun9.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN10", (int)"host0:ob/chrgun10/chrgun10.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN11", (int)"host0:ob/chrgun11/chrgun11.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN12", (int)"host0:ob/chrgun12/chrgun12.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN13", (int)"host0:ob/chrgun13/chrgun13.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN14", (int)"host0:ob/chrgun14/chrgun14.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN15", (int)"host0:ob/chrgun15/chrgun15.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN16", (int)"host0:ob/chrgun16/chrgun16.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN17", (int)"host0:ob/chrgun17/chrgun17.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN18", (int)"host0:ob/chrgun18/chrgun18.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN19", (int)"host0:ob/chrgun19/chrgun19.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN20", (int)"host0:ob/chrgun20/chrgun20.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN21", (int)"host0:ob/chrgun21/chrgun21.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN22", (int)"host0:ob/chrgun22/chrgun22.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN23", (int)"host0:ob/chrgun23/chrgun23.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN24", (int)"host0:ob/chrgun24/chrgun24.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN25", (int)"host0:ob/chrgun25/chrgun25.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN26", (int)"host0:ob/chrgun26/chrgun26.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN27", (int)"host0:ob/chrgun27/chrgun27.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN28", (int)"host0:ob/chrgun28/chrgun28.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN29", (int)"host0:ob/chrgun29/chrgun29.raw", {-1, 0}, 0},
    {32, 0, "CHRGUN30", (int)"host0:ob/chrgun30/chrgun30.raw", {-1, 0}, 0},
    {16, 0, "GUN1", (int)"host0:ob/gun1/gun1.raw", {-1, 0}, 0},
    {16, 0, "GUN2", (int)"host0:ob/gun2/gun2.raw", {-1, 0}, 0},
    {16, 0, "GUN3", (int)"host0:ob/gun3/gun3.raw", {-1, 0}, 0},
    {16, 0, "GUN4", (int)"host0:ob/gun4/gun4.raw", {-1, 0}, 0},
    {16, 0, "GUN5", (int)"host0:ob/gun5/gun5.raw", {-1, 0}, 0},
    {16, 0, "GUN6", (int)"host0:ob/gun6/gun6.raw", {-1, 0}, 0},
    {16, 0, "GUN7", (int)"host0:ob/gun7/gun7.raw", {-1, 0}, 0},
    {16, 0, "GUN8", (int)"host0:ob/gun8/gun8.raw", {-1, 0}, 0},
    {16, 0, "GUN9", (int)"host0:ob/gun9/gun9.raw", {-1, 0}, 0},
    {16, 0, "GUN10", (int)"host0:ob/gun10/gun10.raw", {-1, 0}, 0},
    {16, 0, "GUN11", (int)"host0:ob/gun11/gun11.raw", {-1, 0}, 0},
    {16, 0, "GUN12", (int)"host0:ob/gun12/gun12.raw", {-1, 0}, 0},
    {16, 0, "GUN13", (int)"host0:ob/gun13/gun13.raw", {-1, 0}, 0},
    {16, 0, "GUN14", (int)"host0:ob/gun14/gun14.raw", {-1, 0}, 0},
    {16, 0, "GUN15", (int)"host0:ob/gun15/gun15.raw", {-1, 0}, 0},
    {16, 0, "GUN16", (int)"host0:ob/gun16/gun16.raw", {-1, 0}, 0},
    {16, 0, "GUN17", (int)"host0:ob/gun17/gun17.raw", {-1, 0}, 0},
    {16, 0, "GUN18", (int)"host0:ob/gun18/gun18.raw", {-1, 0}, 0},
    {16, 0, "GUN19", (int)"host0:ob/gun19/gun19.raw", {-1, 0}, 0},
    {16, 0, "GUN20", (int)"host0:ob/gun20/gun20.raw", {-1, 0}, 0},
    {16, 0, "GUN21", (int)"host0:ob/gun21/gun21.raw", {-1, 0}, 0},
    {16, 0, "GUN22", (int)"host0:ob/gun22/gun22.raw", {-1, 0}, 0},
    {16, 0, "GUN23", (int)"host0:ob/gun23/gun23.raw", {-1, 0}, 0},
    {16, 0, "GUN24", (int)"host0:ob/gun24/gun24.raw", {-1, 0}, 0},
    {16, 0, "GUN25", (int)"host0:ob/gun25/gun25.raw", {-1, 0}, 0},
    {16, 0, "GUN26", (int)"host0:ob/gun26/gun26.raw", {-1, 0}, 0},
    {16, 0, "GUNSPARE5", (int)"host0:ob/gun27/gun27.raw", {-1, 0}, 0},
    {16, 0, "GUNSPARE4", (int)"host0:ob/gun28/gun28.raw", {-1, 0}, 0},
    {16, 0, "GUNSPARE2", (int)"host0:ob/gun29/gun29.raw", {-1, 0}, 0},
    {16, 0, "GUNSPARE1", (int)"host0:ob/gun30/gun30.raw", {-1, 0}, 0},
    {512, 0, "AUTO1", (int)"host0:ob/autogun/autogun.raw", {-1, 0}, 17},
    {1, 0, "AUTO1DAMAGED", (int)"host0:ob/autogun/autogundam.raw", {-1, 0}, 17},
    {512, 0, "AUTO2", (int)"host0:ob/autogun2/autogun2.raw", {-1, 0}, 17},
    {512, 0, "AUTODEER", (int)"host0:ob/autogun/autodeer.raw", {-1, 0}, 17},
    {1, 0, "AUTODEERDAMAGED", (int)"host0:ob/autogun/autodeerdam.raw", {-1, 0}, 17},
    {512, 0, "FIXED1", (int)"host0:ob/fixedgun/fixedgun.raw", {-1, 0}, 23},
    {512, 0, "CAM1", (int)"host0:ob/camera1/camera1.raw", {-1, 0}, 17},
    {1, 0, "HATRED", (int)"host0:ob/props/hatred.raw", {-1, 0}, 0},
    {1, 0, "HATYELLOW", (int)"host0:ob/props/hatyellow.raw", {-1, 0}, 0},
    {1, 0, "HATBLUE", (int)"host0:ob/props/hatblue.raw", {-1, 0}, 0},
    {1, 0, "HATGREEN", (int)"host0:ob/props/hatgreen.raw", {-1, 0}, 0},
    {2048, 0, "CHR01HEAD", (int)"host0:ob/chrs/chr01_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR02HEAD", (int)"host0:ob/chrs/chr02_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR03HEAD", (int)"host0:ob/chrs/chr03_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR04HEAD", (int)"host0:ob/chrs/chr04_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR05HEAD", (int)"host0:ob/chrs/chr05_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR06HEAD", (int)"host0:ob/chrs/chr06_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR07HEAD", (int)"host0:ob/chrs/chr07_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR08HEAD", (int)"host0:ob/chrs/chr08_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR09HEAD", (int)"host0:ob/chrs/chr09_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR10HEAD", (int)"host0:ob/chrs/chr10_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR11HEAD", (int)"host0:ob/chrs/chr11_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR12HEAD", (int)"host0:ob/chrs/chr12_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR13HEAD", (int)"host0:ob/chrs/chr13_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR14HEAD", (int)"host0:ob/chrs/chr14_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR15HEAD", (int)"host0:ob/chrs/chr15_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR16HEAD", (int)"host0:ob/chrs/chr16_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR17HEAD", (int)"host0:ob/chrs/chr17_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR18HEAD", (int)"host0:ob/chrs/chr18_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR19HEAD", (int)"host0:ob/chrs/chr19_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR20HEAD", (int)"host0:ob/chrs/chr20_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR21HEAD", (int)"host0:ob/chrs/chr21_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR22HEAD", (int)"host0:ob/chrs/chr22_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR23HEAD", (int)"host0:ob/chrs/chr23_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR24HEAD", (int)"host0:ob/chrs/chr24_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR25HEAD", (int)"host0:ob/chrs/chr25_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR27HEAD", (int)"host0:ob/chrs/chr27_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR28HEAD", (int)"host0:ob/chrs/chr28_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR29HEAD", (int)"host0:ob/chrs/chr29_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR30HEAD", (int)"host0:ob/chrs/chr30_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR31HEAD", (int)"host0:ob/chrs/chr31_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR32HEAD", (int)"host0:ob/chrs/chr32_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR33HEAD", (int)"host0:ob/chrs/chr33_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR34HEAD", (int)"host0:ob/chrs/chr34_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR35HEAD", (int)"host0:ob/chrs/chr35_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR36HEAD", (int)"host0:ob/chrs/chr36_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR37HEAD", (int)"host0:ob/chrs/chr37_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR38HEAD", (int)"host0:ob/chrs/chr38_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR39HEAD", (int)"host0:ob/chrs/chr39_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR41HEAD", (int)"host0:ob/chrs/chr41_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR42HEAD", (int)"host0:ob/chrs/chr42_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR43HEAD", (int)"host0:ob/chrs/chr43_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR44HEAD", (int)"host0:ob/chrs/chr44_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR45HEAD", (int)"host0:ob/chrs/chr45_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR46HEAD", (int)"host0:ob/chrs/chr46_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR47HEAD", (int)"host0:ob/chrs/chr47_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR48HEAD", (int)"host0:ob/chrs/chr48_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR49HEAD", (int)"host0:ob/chrs/chr49_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR50HEAD", (int)"host0:ob/chrs/chr50_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR51HEAD", (int)"host0:ob/chrs/chr51_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR52HEAD", (int)"host0:ob/chrs/chr52_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR53HEAD", (int)"host0:ob/chrs/chr53_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR54HEAD", (int)"host0:ob/chrs/chr54_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR55HEAD", (int)"host0:ob/chrs/chr55_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR56HEAD", (int)"host0:ob/chrs/chr56_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR57HEAD", (int)"host0:ob/chrs/chr57_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR58HEAD", (int)"host0:ob/chrs/chr58_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR59HEAD", (int)"host0:ob/chrs/chr59_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR61HEAD", (int)"host0:ob/chrs/chr61_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR62HEAD", (int)"host0:ob/chrs/chr62_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR63HEAD", (int)"host0:ob/chrs/chr63_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR64HEAD", (int)"host0:ob/chrs/chr64_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR65HEAD", (int)"host0:ob/chrs/chr65_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR70HEAD", (int)"host0:ob/chrs/chr70_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR71HEAD", (int)"host0:ob/chrs/chr71_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR72HEAD", (int)"host0:ob/chrs/chr72_head.raw", {-1, 0}, 0},
    {2048, 0, "CHR73HEAD", (int)"host0:ob/chrs/chr73_head.raw", {-1, 0}, 0},
    {1, 0, "FRONTSTAGE", (int)"host0:ob/props/frontend_stage.raw", {-1, 0}, 0},
    {1, 0, "TILE1", 0, {-1, 0}, 0},
    {1, 0, "TILE2", 0, {-1, 0}, 0},
    {1, 0, "TILE3", 0, {-1, 0}, 0},
    {1, 0, "TILE4", 0, {-1, 0}, 0},
    {1, 0, "TILE5", 0, {-1, 0}, 0},
    {1, 0, "TILE6", 0, {-1, 0}, 0},
    {1, 0, "TILE7", 0, {-1, 0}, 0},
    {1, 0, "TILE8", 0, {-1, 0}, 0},
    {1, 0, "TILE9", 0, {-1, 0}, 0},
    {1, 0, "TILE10", 0, {-1, 0}, 0},
    {1, 0, "TILE11", 0, {-1, 0}, 0},
    {1, 0, "TILE12", 0, {-1, 0}, 0},
    {1, 0, "TILE13", 0, {-1, 0}, 0},
    {1, 0, "TILE14", 0, {-1, 0}, 0},
    {1, 0, "TILE15", 0, {-1, 0}, 0},
    {2, 0, "ROOM1", 0, {-1, 0}, 1},
    {2, 0, "ROOM2", 0, {-1, 0}, 1},
    {2, 0, "ROOM3", 0, {-1, 0}, 1},
    {2, 0, "ROOM4", 0, {-1, 0}, 1},
    {2, 0, "ROOM5", 0, {-1, 0}, 1},
    {2, 0, "ROOM6", 0, {-1, 0}, 1},
    {2, 0, "ROOM7", 0, {-1, 0}, 1},
    {2, 0, "ROOM8", 0, {-1, 0}, 1},
    {2, 0, "ROOM9", 0, {-1, 0}, 1},
    {2, 0, "ROOM10", 0, {-1, 0}, 1},
    {2, 0, "ROOM11", 0, {-1, 0}, 1},
    {2, 0, "ROOM12", 0, {-1, 0}, 1},
    {2, 0, "ROOM13", 0, {-1, 0}, 1},
    {2, 0, "ROOM14", 0, {-1, 0}, 1},
    {2, 0, "ROOM15", 0, {-1, 0}, 1},
    {2, 0, "ROOM16", 0, {-1, 0}, 1},
    {2, 0, "ROOM17", 0, {-1, 0}, 1},
    {2, 0, "ROOM18", 0, {-1, 0}, 1},
    {2, 0, "ROOM19", 0, {-1, 0}, 1},
    {2, 0, "ROOM20", 0, {-1, 0}, 1},
    {2, 0, "ROOM21", 0, {-1, 0}, 1},
    {2, 0, "ROOM22", 0, {-1, 0}, 1},
    {2, 0, "ROOM23", 0, {-1, 0}, 1},
    {2, 0, "ROOM24", 0, {-1, 0}, 1},
    {2, 0, "ROOM25", 0, {-1, 0}, 1},
    {2, 0, "ROOM26", 0, {-1, 0}, 1},
    {2, 0, "ROOM27", 0, {-1, 0}, 1},
    {2, 0, "ROOM28", 0, {-1, 0}, 1},
    {2, 0, "ROOM29", 0, {-1, 0}, 1},
    {2, 0, "ROOM30", 0, {-1, 0}, 1},
    {2, 0, "ROOM31", 0, {-1, 0}, 1},
    {2, 0, "ROOM32", 0, {-1, 0}, 1},
    {2, 0, "ROOM33", 0, {-1, 0}, 1},
    {2, 0, "ROOM34", 0, {-1, 0}, 1},
    {2, 0, "ROOM35", 0, {-1, 0}, 1},
    {2, 0, "ROOM36", 0, {-1, 0}, 1},
    {2, 0, "ROOM37", 0, {-1, 0}, 1},
    {2, 0, "ROOM38", 0, {-1, 0}, 1},
    {2, 0, "ROOM39", 0, {-1, 0}, 1},
    {2, 0, "ROOM40", 0, {-1, 0}, 1},
    {2, 0, "ROOM41", 0, {-1, 0}, 1},
    {2, 0, "ROOM42", 0, {-1, 0}, 1},
    {2, 0, "ROOM43", 0, {-1, 0}, 1},
    {2, 0, "ROOM44", 0, {-1, 0}, 1},
    {2, 0, "ROOM45", 0, {-1, 0}, 1},
    {2, 0, "ROOM46", 0, {-1, 0}, 1},
    {2, 0, "ROOM47", 0, {-1, 0}, 1},
    {2, 0, "ROOM48", 0, {-1, 0}, 1},
    {2, 0, "ROOM49", 0, {-1, 0}, 1},
    {2, 0, "ROOM50", 0, {-1, 0}, 1},
    {2, 0, "ROOM51", 0, {-1, 0}, 1},
    {2, 0, "ROOM52", 0, {-1, 0}, 1},
    {2, 0, "ROOM53", 0, {-1, 0}, 1},
    {2, 0, "ROOM54", 0, {-1, 0}, 1},
    {2, 0, "ROOM55", 0, {-1, 0}, 1},
    {2, 0, "ROOM56", 0, {-1, 0}, 1},
    {2, 0, "ROOM57", 0, {-1, 0}, 1},
    {2, 0, "ROOM58", 0, {-1, 0}, 1},
    {2, 0, "ROOM59", 0, {-1, 0}, 1},
    {2, 0, "ROOM60", 0, {-1, 0}, 1},
    {2, 0, "ROOM61", 0, {-1, 0}, 1},
    {2, 0, "ROOM62", 0, {-1, 0}, 1},
    {2, 0, "ROOM63", 0, {-1, 0}, 1},
    {2, 0, "ROOM64", 0, {-1, 0}, 1},
    {2, 0, "ROOM65", 0, {-1, 0}, 1},
    {2, 0, "ROOM66", 0, {-1, 0}, 1},
    {2, 0, "ROOM67", 0, {-1, 0}, 1},
    {2, 0, "ROOM68", 0, {-1, 0}, 1},
    {2, 0, "ROOM69", 0, {-1, 0}, 1},
    {2, 0, "ROOM70", 0, {-1, 0}, 1},
    {2, 0, "ROOM71", 0, {-1, 0}, 1},
    {2, 0, "ROOM72", 0, {-1, 0}, 1},
    {2, 0, "ROOM73", 0, {-1, 0}, 1},
    {2, 0, "ROOM74", 0, {-1, 0}, 1},
    {2, 0, "ROOM75", 0, {-1, 0}, 1},
    {2, 0, "ROOM76", 0, {-1, 0}, 1},
    {2, 0, "ROOM77", 0, {-1, 0}, 1},
    {2, 0, "ROOM78", 0, {-1, 0}, 1},
    {2, 0, "ROOM79", 0, {-1, 0}, 1},
    {2, 0, "ROOM80", 0, {-1, 0}, 1},
    {2, 0, "ROOM81", 0, {-1, 0}, 1},
    {2, 0, "ROOM82", 0, {-1, 0}, 1},
    {2, 0, "ROOM83", 0, {-1, 0}, 1},
    {2, 0, "ROOM84", 0, {-1, 0}, 1},
    {2, 0, "ROOM85", 0, {-1, 0}, 1},
    {2, 0, "ROOM86", 0, {-1, 0}, 1},
    {2, 0, "ROOM87", 0, {-1, 0}, 1},
    {2, 0, "ROOM88", 0, {-1, 0}, 1},
    {2, 0, "ROOM89", 0, {-1, 0}, 1},
    {2, 0, "ROOM90", 0, {-1, 0}, 1},
    {2, 0, "ROOM91", 0, {-1, 0}, 1},
    {2, 0, "ROOM92", 0, {-1, 0}, 1},
    {2, 0, "ROOM93", 0, {-1, 0}, 1},
    {2, 0, "ROOM94", 0, {-1, 0}, 1},
    {2, 0, "ROOM95", 0, {-1, 0}, 1},
    {2, 0, "ROOM96", 0, {-1, 0}, 1},
    {2, 0, "ROOM97", 0, {-1, 0}, 1},
    {2, 0, "ROOM98", 0, {-1, 0}, 1},
    {2, 0, "ROOM99", 0, {-1, 0}, 1},
    {2, 0, "ROOM100", 0, {-1, 0}, 1},
    {2, 0, "ROOM101", 0, {-1, 0}, 1},
    {2, 0, "ROOM102", 0, {-1, 0}, 1},
    {2, 0, "ROOM103", 0, {-1, 0}, 1},
    {2, 0, "ROOM104", 0, {-1, 0}, 1},
    {2, 0, "ROOM105", 0, {-1, 0}, 1},
    {2, 0, "ROOM106", 0, {-1, 0}, 1},
    {2, 0, "ROOM107", 0, {-1, 0}, 1},
    {2, 0, "ROOM108", 0, {-1, 0}, 1},
    {2, 0, "ROOM109", 0, {-1, 0}, 1},
    {2, 0, "ROOM110", 0, {-1, 0}, 1},
    {2, 0, "ROOM111", 0, {-1, 0}, 1},
    {2, 0, "ROOM112", 0, {-1, 0}, 1},
    {2, 0, "ROOM113", 0, {-1, 0}, 1},
    {2, 0, "ROOM114", 0, {-1, 0}, 1},
    {2, 0, "ROOM115", 0, {-1, 0}, 1},
    {2, 0, "ROOM116", 0, {-1, 0}, 1},
    {2, 0, "ROOM117", 0, {-1, 0}, 1},
    {2, 0, "ROOM118", 0, {-1, 0}, 1},
    {2, 0, "ROOM119", 0, {-1, 0}, 1},
    {2, 0, "ROOM120", 0, {-1, 0}, 1},
    {2, 0, "ROOM121", 0, {-1, 0}, 1},
    {2, 0, "ROOM122", 0, {-1, 0}, 1},
    {2, 0, "ROOM123", 0, {-1, 0}, 1},
    {2, 0, "ROOM124", 0, {-1, 0}, 1},
    {2, 0, "ROOM125", 0, {-1, 0}, 1},
    {2, 0, "ROOM126", 0, {-1, 0}, 1},
    {2, 0, "ROOM127", 0, {-1, 0}, 1},
    {2, 0, "ROOM128", 0, {-1, 0}, 1},
    {2, 0, "ROOM129", 0, {-1, 0}, 1},
    {2, 0, "ROOM130", 0, {-1, 0}, 1},
    {2, 0, "ROOM131", 0, {-1, 0}, 1},
    {2, 0, "ROOM132", 0, {-1, 0}, 1},
    {2, 0, "ROOM133", 0, {-1, 0}, 1},
    {2, 0, "ROOM134", 0, {-1, 0}, 1},
    {2, 0, "ROOM135", 0, {-1, 0}, 1},
    {2, 0, "ROOM136", 0, {-1, 0}, 1},
    {2, 0, "ROOM137", 0, {-1, 0}, 1},
    {2, 0, "ROOM138", 0, {-1, 0}, 1},
    {2, 0, "ROOM139", 0, {-1, 0}, 1},
    {2, 0, "ROOM140", 0, {-1, 0}, 1},
    {2, 0, "ROOM141", 0, {-1, 0}, 1},
    {2, 0, "ROOM142", 0, {-1, 0}, 1},
    {2, 0, "ROOM143", 0, {-1, 0}, 1},
    {2, 0, "ROOM144", 0, {-1, 0}, 1},
    {2, 0, "ROOM145", 0, {-1, 0}, 1},
    {2, 0, "ROOM146", 0, {-1, 0}, 1},
    {2, 0, "ROOM147", 0, {-1, 0}, 1},
    {2, 0, "ROOM148", 0, {-1, 0}, 1},
    {2, 0, "ROOM149", 0, {-1, 0}, 1},
    {2, 0, "ROOM150", 0, {-1, 0}, 1},
    {2, 0, "ROOM151", 0, {-1, 0}, 1},
    {2, 0, "ROOM152", 0, {-1, 0}, 1},
    {2, 0, "ROOM153", 0, {-1, 0}, 1},
    {2, 0, "ROOM154", 0, {-1, 0}, 1},
    {2, 0, "ROOM155", 0, {-1, 0}, 1},
    {2, 0, "ROOM156", 0, {-1, 0}, 1},
    {2, 0, "ROOM157", 0, {-1, 0}, 1},
    {2, 0, "ROOM158", 0, {-1, 0}, 1},
    {2, 0, "ROOM159", 0, {-1, 0}, 1},
    {2, 0, "ROOM160", 0, {-1, 0}, 1},
    {2, 0, "ROOM161", 0, {-1, 0}, 1},
    {2, 0, "ROOM162", 0, {-1, 0}, 1},
    {2, 0, "ROOM163", 0, {-1, 0}, 1},
    {2, 0, "ROOM164", 0, {-1, 0}, 1},
    {2, 0, "ROOM165", 0, {-1, 0}, 1},
    {2, 0, "ROOM166", 0, {-1, 0}, 1},
    {2, 0, "ROOM167", 0, {-1, 0}, 1},
    {2, 0, "ROOM168", 0, {-1, 0}, 1},
    {2, 0, "ROOM169", 0, {-1, 0}, 1},
    {2, 0, "ROOM170", 0, {-1, 0}, 1},
    {2, 0, "ROOM171", 0, {-1, 0}, 1},
    {2, 0, "ROOM172", 0, {-1, 0}, 1},
    {2, 0, "ROOM173", 0, {-1, 0}, 1},
    {2, 0, "ROOM174", 0, {-1, 0}, 1},
    {2, 0, "ROOM175", 0, {-1, 0}, 1},
    {2, 0, "ROOM176", 0, {-1, 0}, 1},
    {2, 0, "ROOM177", 0, {-1, 0}, 1},
    {2, 0, "ROOM178", 0, {-1, 0}, 1},
    {2, 0, "ROOM179", 0, {-1, 0}, 1},
    {2, 0, "ROOM180", 0, {-1, 0}, 1},
    {2, 0, "ROOM181", 0, {-1, 0}, 1},
    {2, 0, "ROOM182", 0, {-1, 0}, 1},
    {2, 0, "ROOM183", 0, {-1, 0}, 1},
    {2, 0, "ROOM184", 0, {-1, 0}, 1},
    {2, 0, "ROOM185", 0, {-1, 0}, 1},
    {2, 0, "ROOM186", 0, {-1, 0}, 1},
    {2, 0, "ROOM187", 0, {-1, 0}, 1},
    {2, 0, "ROOM188", 0, {-1, 0}, 1},
    {2, 0, "ROOM189", 0, {-1, 0}, 1},
    {2, 0, "ROOM190", 0, {-1, 0}, 1},
    {2, 0, "ROOM191", 0, {-1, 0}, 1},
    {2, 0, "ROOM192", 0, {-1, 0}, 1},
    {2, 0, "ROOM193", 0, {-1, 0}, 1},
    {2, 0, "ROOM194", 0, {-1, 0}, 1},
    {2, 0, "ROOM195", 0, {-1, 0}, 1},
    {2, 0, "ROOM196", 0, {-1, 0}, 1},
    {2, 0, "ROOM197", 0, {-1, 0}, 1},
    {2, 0, "ROOM198", 0, {-1, 0}, 1},
    {2, 0, "ROOM199", 0, {-1, 0}, 1},
    {2, 0, "ROOM200", 0, {-1, 0}, 1},
};

/**
 * Name of the character prop kind, padded to 24 bytes to keep the data that follows it in place; unreferenced by
 * code.
 */
const char propTypeNameCharacter[24] = "Character";

/**
 * One flag per head record, nonzero while the record is handed out by getfreehead.
 * @behavior getfreehead claims the first zero entry and propReset clears the array.
 */
int headused[15] __attribute__((section(".data"))) = {0};

/**
 * Hit direction handed to propDamage when the source supplies none; all zero.
 * @behavior propDamage falls back to it when it is given no hit direction.
 */
float bd[4] __attribute__((section(".data"))) = {0};

/**
 * Damage multiplier for each handicap setting.
 * @behavior propDamage multiplies the damage to a player by the entry of the player handicap setting.
 */
float handicapmods[8] = {0.16150554f, 0.4018775f, 0.8333333f, 1.0f, 1.2f, 2.4883204f, 6.1917386f, 0.0f};

/**
 * Pool of temporary pickup records.
 * @behavior Temporary pickup records are claimed from it at run time.
 */
unsigned char tmpPickupData[2400] __attribute__((section(".data"))) = {0};

/**
 * Nonzero for each temporary pickup record in use.
 * @behavior Read and written by the temporary pickup allocator.
 */
int tmpPickupDataUsed[20] __attribute__((section(".data"))) = {0};

/**
 * Owning prop of each temporary pickup record.
 * @behavior Written when a temporary record is claimed.
 */
int tmpPickupDataProp[20] __attribute__((section(".data"))) = {0};

/**
 * Frame number at which each temporary pickup record was last claimed.
 * @behavior The temporary pickup allocator uses it to find the oldest record.
 */
int tmpPickupDataFramenum[20] __attribute__((section(".data"))) = {0};

/**
 * Pool of corpse records.
 * @behavior Corpse props take their records from it.
 */
unsigned char corpseData[480] __attribute__((section(".data"))) = {0};

/**
 * Nonzero for each corpse record in use.
 * @behavior Read and written by the corpse record allocator.
 */
int corpseDataUsed[30] __attribute__((section(".data"))) = {0};

/**
 * Model space walls and floors of every prop id, built at level load.
 * @behavior propCalculateWallsFloorsOriginal fills an entry and the wall and floor getters read it.
 */
PropOrigBounds PropWallsFloors[713] __attribute__((section(".data"))) = {0};

/**
 * Returns whether the level control panel has been used.
 *
 * @behavior Reads the flag that initDamagedProps clears and controlActivate sets.
 * @return Nonzero once activated.
 */
int propControlPanelActivated(void) {
    return controlPanelActivated;
}

/**
 * Marks every wall memory block as empty without freeing it.
 *
 * @behavior Walks the block chain and sets the used byte count of each block to 0.
 */
void propRestartWallMem(void) {
    WallMem *w = (WallMem *)s_PropWallMem;
    while (w != 0) {
        w->used = 0;
        w = w->next;
    }
}
/**
 * Cuts the wall memory chain back to its first block and empties it.
 *
 * @behavior Clears the next pointer of the first block, then calls propRestartWallMem. Later blocks are dropped, not
 *     freed.
 */
void propResetWallMem(void) {
    s_PropWallMem[0] = 0;
    propRestartWallMem();
}
/**
 * Bump allocates wall memory from a chain of 4096 byte blocks.
 *
 * @behavior Takes the first block with room, appending a new block from memAlloc when none has.
 * @hazard The result of memAlloc for a new block is not checked.
 * @param size Bytes needed.
 * @return Pointer to the memory, or 0 when size is over 4096.
 */
void *propAllocWallMem(int size) {
    WallMem *w = (WallMem *)s_PropWallMem;
    if (size > 4096) {
        return 0;
    }
    while (1) {
        if (4096 - w->used >= size) {
            void *ret = (unsigned char *)(w + 1) + w->used;
            w->used += size;
            return ret;
        }
        if (w->next != 0) {
            w = w->next;
        } else {
            w->next = (WallMem *)memAlloc(4112, 1);
            w = w->next;
            w->next = 0;
            w->used = 0;
        }
    }
}
/**
 * Returns the model space wall list of a prop id and its part indexes.
 *
 * @behavior Reads both pointers from PropWallsFloors.
 * @param propNum Prop id, an index into proptable.
 * @param walls Receives the null terminated wall list.
 * @param parts Receives the matrix part index of each wall.
 */
void propGetOriginalWalls(int propNum, PropWall ***walls, int **parts) {
    PropWall **originalWalls = PropWallsFloors[propNum].walls;
    int *originalParts = PropWallsFloors[propNum].wallParts;
    *walls = originalWalls;
    *parts = originalParts;
}

/**
 * Returns the model space floor list of a prop id and its part indexes.
 *
 * @behavior Reads both pointers from PropWallsFloors.
 * @param propNum Prop id, an index into proptable.
 * @param floors Receives the null terminated floor list.
 * @param parts Receives the matrix part index of each floor.
 */
void propGetOriginalFloors(int propNum, PropFloor ***floors, int **parts) {
    PropFloor **originalFloors = PropWallsFloors[propNum].floors;
    int *originalParts = PropWallsFloors[propNum].floorParts;
    *parts = originalParts;
    *floors = originalFloors;
}

/**
 * Walks an array of props without doing anything with them.
 *
 * @behavior Steps a local pointer over the array. Nothing is read back, written or printed.
 * @param props First prop.
 * @param count Number of props.
 * @note Quirk: every branch of the type test only advances, which keeps the compare the original emits.
 */
void propDump(const Prop *props, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (props->type == 128) {
            props++;
        } else if (props->type < 129) {
            props++;
        } else {
            props++;
        }
    }
}

void *memset(void *dst, int value, unsigned int size);

/**
 * Empties the prop tables and counters for a level restart.
 *
 * @behavior Zeroes the prop, door, car, turret, pickup and collision list counts, clears the pickup, corpse, head and
 *     per level pools, and marks wall memory empty.
 */
void propRestart(void) {
    num_props = 0;
    num_deleted_props = 0;
    numdoors = 0;
    numcars = 0;
    numremotes = 0;
    numpickups = 0;
    numgfxpointers = 0;
    s_NumPropsDoCollisionsCanNotPush = 0;
    s_NumPropsDoCollisionsCanPush = 0;
    s_NumDeletedPropsDoCollisionsCanNotPush = 0;
    s_NumDeletedPropsDoCollisionsCanPush = 0;

    memset(tmpPickupData, 0, sizeof(tmpPickupData));
    memset(tmpPickupDataUsed, 0, 20 * sizeof(int));
    memset(tmpPickupDataProp, 0, sizeof(tmpPickupDataProp));
    memset(tmpPickupDataFramenum, 0, sizeof(tmpPickupDataFramenum));
    memset(corpseData, 0, sizeof(corpseData));
    memset(corpseDataUsed, 0, 30 * sizeof(int));
    memset(levelprops, 0, max_props * sizeof(*levelprops));
    memset(leveldoors, 0, 608);
    memset(levelcars, 0, 560);
    memset(levelremotes, 0, 3504);
    memset(levelchrremotes, 0, 2704);
    memset(levelheads, 0, 1680);
    memset(levelpickups, 0, 14400);
    memset(headused, 0, sizeof(headused));
    memset(levelgfxpointers, 0, 4800);
    lastreactionframenum = 0;
    propRestartWallMem();
}

/**
 * Allocates the level prop tables and clears the cached model data when a level loads.
 *
 * @behavior Sets max_props (20 on level 102, else 300), allocates every pool, clears the model pointer and second
 *     relocation word of each proptable entry, the original walls and floors and the head relocation marks, then
 *     restarts.
 * @note Quirk: pins registers and uses inline asm to keep the original relocation and store order.
 */
void propReset(void) {
    register unsigned int initialized;
    register unsigned char *gfx __asm__("$2");
    PropOrigBounds *bounds;
    unsigned int relocated;
    register int i;

    max_props = lvlevelnum == 102 ? 20 : 300;
    levelprops = memAlloc(max_props * sizeof(*levelprops), 1);
    leveldoors = memAlloc(608, 1);
    levelcars = memAlloc(560, 1);
    levelremotes = memAlloc(3504, 1);
    levelchrremotes = memAlloc(2704, 1);
    levelheads = memAlloc(1680, 1);
    levelpickups = memAlloc(14400, 1);
    gfx = memAlloc(4800, 1);
    /* Preserve the original relocation and store order under ee-gcc. */
    __asm__ ("lui %0,%%hi(proptable)" : "=r" (initialized), "+r" (gfx));
    levelgfxpointers = gfx;
    __asm__ ("addiu %0,%0,%%lo(proptable)\n\tli %1,%3"
            : "+r" (initialized), "=r" (i) : "m" (levelgfxpointers), "i" (713 - 1));
    initialized += 20;
    do {
        *(void **)(initialized - 16) = 0;
        i--;
        *(int *)initialized = 0;
        initialized += sizeof(*proptable);
    } while (i >= 0);
    bounds = PropWallsFloors;
    for (i = 712; i >= 0; i--, bounds++) {
        bounds->walls = 0;
        bounds->floors = 0;
    }
    propResetWallMem();
    propRestart();
    relocated = (unsigned int)headrelocated;
    relocated += sizeof(headrelocated) - 1;
    i = sizeof(headrelocated) - 1;
    do {
        *(unsigned char *)relocated = 0;
        i--;
        relocated--;
    } while (i >= 0);
}
/**
 * Drops the level prop table pointers unless the level is restarting.
 *
 * @behavior When restart is 0, sets the eight pool pointers to 0. The memory itself is not freed here.
 */
void propEnd(void) {
    if (!restart) {
        levelprops = 0;
        leveldoors = 0;
        levelcars = 0;
        levelremotes = 0;
        levelchrremotes = 0;
        levelheads = 0;
        levelpickups = 0;
        levelgfxpointers = 0;
    }
}
/**
 * Returns the name of a prop id.
 *
 * @behavior Reads the name from proptable.
 * @hazard The index is not checked.
 * @param type Prop id, an index into proptable.
 * @return Name string.
 */
char *propGetName(int type) {
    return proptable[type].name;
}

/**
 * Sets the loaded model of a prop id.
 *
 * @behavior Writes the model pointer of the proptable entry.
 * @hazard The index is not checked.
 * @param type Prop id, an index into proptable.
 * @param ob Model pointer, or 0.
 */
void propSetOb(int type, void *ob) {
    proptable[type].ob = ob;
}

/**
 * Fills one callback slot of a prop.
 *
 * @behavior Stores the data pointer and the function in the slot.
 * @hazard The slot index is not checked.
 * @param p Prop.
 * @param idx Slot from 0 to 9: 2 use, 3 damage, 5 per tick.
 * @param fn Handler function, or 0.
 * @param data Value handed back to the handler.
 */
void propSetHandler(Prop *p, int idx, void *fn, void *data) {
    p->handlers[idx].data = data;
    p->handlers[idx].fn = fn;
}

/**
 * Returns the kind bit of a prop id.
 *
 * @behavior Reads the type field of the proptable entry.
 * @hazard The index is not checked.
 * @param type Prop id, an index into proptable.
 * @return Kind bit, as copied into Prop.type.
 */
int getPropType(int type) {
    return proptable[type].type;
}

/**
 * Queues the model of a prop id for preloading.
 *
 * @behavior Passes the object file number of the proptable entry to preloadAddOb.
 * @param type Prop id, an index into proptable.
 */
void propAddPreLoad(int type) {
    PropDef *def = &proptable[type];
    preloadAddOb(def->obnum, 0);
}

int hittestLineBox(float *origin, float *direction, float *min, float *max);

/**
 * Finds a prop the current player is aiming at.
 *
 * @behavior Tests the aim ray against a box of side 1 centred on each prop slot.
 * @return The last matching prop in table order, or 0.
 * @note Quirk: distance is not compared, so the result is not necessarily the nearest prop.
 */
Prop *propGetAimProp(void) {
    float min[3], max[3];
    Prop *aimProp = 0;
    int i;
    float radius = 0.5f;

    for (i = 0; i < num_props; i++) {
        unsigned int offset = i * sizeof(Prop);
        Prop *p = (Prop *)(offset + (unsigned int)levelprops);
        min[0] = p->pos[0] - radius;
        min[1] = p->pos[1] - radius;
        min[2] = p->pos[2] - radius;
        max[0] = p->pos[0] + radius;
        max[1] = p->pos[1] + radius;
        max[2] = p->pos[2] + radius;
        if (hittestLineBox(currentplayer->origin,
                ((PropCharacter *)currentplayer->prop->door)->aim, min, max)) {
            aimProp = &levelprops[i];
        }
    }
    return aimProp;
}


void matrixTransRotY(float *matrix, float x, float y, float z, float angle);
void matrixVecMulAligned(float *matrix, float *vector);

/**
 * Rebuilds the world space walls of a prop from the model space walls of its id.
 *
 * @behavior Transforms each wall by the prop position and yaw, first by its part matrix when animated. Prop id 311 then
 *     has every wall stretched to the shared lowest and highest height. Does nothing without a wall list.
 * @param p Prop.
 * @param animated Nonzero applies the current part matrices.
 * @note Quirk: pins registers with inline asm to match the original code.
 */
void propCalculateWalls(Prop *p, int animated) {
    float matrix[16];
    float a[4];
    float b[4];
    PropWallData **walls;
    int *parts;
    PropWallData *source;
    PropWallData *wall;
    register float minY __asm__("$f22") = propWallMin[0];
    register float maxY __asm__("$f21") = propWallMaxStart();
    float height;
    int i;

    if (p->wallList == 0) {
        return;
    }
    propGetOriginalWalls(p->id, (PropWall ***)&walls, &parts);
    matrixTransRotY(matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
    for (i = 0; (source = walls[i]) != 0; i++) {
        height = source->v[3] - source->v[1];
        a[0] = source->v[0];
        a[1] = source->v[1];
        wall = ((PropWallData **)p->wallList)[i];
        a[2] = source->v[2];
        b[0] = source->v[4];
        b[1] = source->v[1];
        b[2] = source->v[6];
        if (animated) {
            matrixVecMulAligned((float *)((char *)p->ob->mtx + parts[i] * 64), a);
            matrixVecMulAligned((float *)((char *)p->ob->mtx + parts[i] * 64), b);
        }
        matrixVecMulAligned(matrix, a);
        matrixVecMulAligned(matrix, b);
        wall->type = source->type;
        wall->v[0] = a[0];
        wall->v[1] = wall->v[5] = a[1];
        wall->v[2] = a[2];
        wall->v[4] = b[0];
        wall->v[3] = wall->v[7] = b[1] + height;
        wall->v[6] = b[2];
        if (p->id == 311) {
            if (wall->v[1] < minY) {
                minY = wall->v[1];
            }
            if (maxY < wall->v[3]) {
                maxY = wall->v[3];
            }
        }
    }
    if (p->id == 311) {
        for (i = 0; (source = walls[i]) != 0; i++) {
            PropWallData *w = ((PropWallData **)p->wallList)[i];

            w->v[5] = minY;
            w->v[1] = minY;
            w->v[7] = maxY;
            w->v[3] = maxY;
        }
    }
}


void matrixVecMul(float *matrix, float *vector);
#line 627
/**
 * Rebuilds the world space floors of a prop from the model space floors of its id.
 *
 * @behavior Copies type, vertex count and flags, then transforms each vertex by the prop position and yaw, first by its
 *     part matrix when animated. Does nothing without a floor list.
 * @param p Prop.
 * @param animated Nonzero applies the current part matrices.
 * @note Quirk: the X store of each vertex goes through an inline addiu to match the original addressing.
 */
void propCalculateFloors(Prop *p, int animated) {
    float matrix[16];
    PropFloor **floors;
    int *parts;
    PropFloor *source;
    int i;

    if (!p->floorList) {
        return;
    }
    propGetOriginalFloors(p->id, &floors, &parts);
    matrixTransRotY(matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
    for (i = 0; (source = floors[i]) != 0; i++) {
        PropFloor *floor = ((PropFloor **)p->floorList)[i];
        unsigned int j;

        floor->type = source->type;
        floor->count = source->count;
        floor->flags = source->flags;
        for (j = 0; j < floor->count; j++) {
            unsigned int offset;
            unsigned int destX;
            offset = j * 12;
            __asm__("addiu %0,%1,8" : "=&r" (destX) : "r" (floor), "r" (floor));
            *(float *)(offset + (char *)destX) = source->vertices[j][0];
            floor->vertices[j][1] = source->vertices[j][1];
            floor->vertices[j][2] = source->vertices[j][2];
            if (animated) {
                matrixVecMul((float *)((char *)p->ob->mtx + parts[i] * 64), floor->vertices[j]);
            }
            matrixVecMul(matrix, floor->vertices[j]);
        }
    }
}


/* Character props keep their own record where doors keep a door, and two matrices in the bytes after the id. */
#define PROP_CHR_DATA(p) ((PropCharacter *)(p)->door)
#define PROP_SOURCE(p) ((unsigned char *)(p)->handlerFlags)


/**
 * Builds the box shaped walls and floor of a prop id from its model vertices.
 *
 * @behavior Allocates the tables in PropWallsFloors and gives each box four walls and one floor: one box for kinds 1,
 *     128 and 512 and id 311, one per part for doors (kind 4), two for id 310. Other kinds and ids of kind 256 get
 *     nothing.
 * @hazard The result of memAlloc is not checked, and the model of the id must already be loaded.
 * @param type Prop kind bit.
 * @param id Prop id, an index into proptable.
 */
void propCalculateWallsFloorsOriginal(int type, int id) {
    float min[3], max[3];
    int count;
    PropObModel *model = proptable[id].ob;
    int numParts = model->numparts;
    ObPart *parts = (ObPart *)model - numParts;
    PropOrigBounds *bounds = (PropOrigBounds *)(id * sizeof(PropOrigBounds) + (unsigned int)PropWallsFloors);
    int i, numWalls;
    char *data;

    switch (type) {
    case 1:
    case 128:
    case 512:
        count = 1;
        break;
    case 256:
        if (id != 310) {
            if (id != 311) return;
            count = 1;
            break;
        }
        count = 2;
        break;
    case 4:
        count = numParts;
        break;
    default:
        return;
    }
    {
        int total = count;
        numWalls = total * 4;
        {
            int wallParts = numWalls * 4;
            int floorParts = total * 4;
            int wallList = (numWalls + 1) * 4;
            int floorList = (total + 1) * 4;
            data = memAlloc(((wallList + (wallParts + total * (4 * sizeof(PropWallData))))
                    + (floorParts + floorList + total * 56) + 15) & ~15U, 1);
            bounds->walls = (PropWall **)data;
            data += wallList;
            bounds->wallParts = (int *)data;
            data += wallParts;
            bounds->floors = (PropFloor **)data;
            data += floorList;
            bounds->floorParts = (int *)data;
            data += floorParts;
        }
    }
    for (i = 0; i < count; i++) {
        PropWallData **w = &((PropWallData **)bounds->walls)[i * 4];
        PropFloor **f = &bounds->floors[i];
        int n, partIndex;

        w[0] = (PropWallData *)data;
        data += sizeof(PropWallData);
        w[1] = (PropWallData *)data;
        data += sizeof(PropWallData);
        w[2] = (PropWallData *)data;
        data += sizeof(PropWallData);
        w[3] = (PropWallData *)data;
        data += sizeof(PropWallData);
        *f = (PropFloor *)data;
        data += sizeof(PropFloor) + 4 * sizeof(float[3]);
        switch (type) {
        case 512:
            goto resetParts;
        case 4:
            bounds->floorParts[0] = bounds->wallParts[3] = bounds->wallParts[2] =
                    bounds->wallParts[1] = bounds->wallParts[0] = model->numparts == 1 ? 0 : i - 1;
            break;
        case 256:
            if (id == 310) goto splitParts;
            if (id != 311) break;
        case 1:
        case 128:
resetParts:
            bounds->floorParts[0] = bounds->wallParts[3] = bounds->wallParts[2] =
                    bounds->wallParts[1] = bounds->wallParts[0] = 0;
            break;
splitParts:
            if (i == 0) {
                bounds->floorParts[0] = bounds->wallParts[3] = bounds->wallParts[2] =
                        bounds->wallParts[1] = bounds->wallParts[0] = 1;
            } else {
                bounds->floorParts[1] = bounds->wallParts[7] = bounds->wallParts[6] =
                        bounds->wallParts[5] = bounds->wallParts[4] = 6;
            }
        }
        min[0] = min[1] = min[2] = propOriginalMin[0];
        max[0] = max[1] = max[2] = propOriginalMaxStart();
        n = model->numparts;
        for (partIndex = 0; partIndex < n; partIndex++) {
            int include = 0;
            switch (type) {
            case 512:
                goto usePart;
            case 4:
                include = partIndex == i;
                break;
            case 256:
                if (id != 310) {
                    include = id == 311;
                } else {
                    if (partIndex < 6) {
                        if (!i) goto usePart;
                    } else {
                        if (i == 1) {
                            __asm__("");
                            include = 1;
                        }
                    }
                }
                break;
            case 1:
            case 128:
usePart:
                include = 1;
                break;
            }
            if (include) {
                ObPart *part = &parts[partIndex];
                ObVifChunk *r = part->chunks[0];
                ObGeometry *block = &part->geometry[0];
                int j, k;

                if (r != 0) {
                    for (; r->format >= 0; r++) {
                        float *v = block->xyz[r->start];

                        for (j = 0; j < r->vertices; j++) {
                            for (k = 0; k < 3; k++) {
                                if (v[k] < min[k]) {
                                    min[k] = v[k];
                                }
                                if (max[k] < v[k]) {
                                    max[k] = v[k];
                                }
                            }
                            v += 3;
                        }
                    }
                }
                r = part->chunks[1];
                block = &part->geometry[1];
                if (r != 0) {
                    for (; r->format >= 0; r++) {
                        float *v = block->xyz[r->start];

                        for (j = 0; j < r->vertices; j++) {
                            for (k = 0; k < 3; k++) {
                                if (v[k] < min[k]) {
                                    min[k] = v[k];
                                }
                                if (max[k] < v[k]) {
                                    max[k] = v[k];
                                }
                            }
                            v += 3;
                        }
                    }
                }
            }
        }
        w[0]->type = w[1]->type = w[2]->type = w[3]->type = 0;
        w[0]->v[1] = w[1]->v[1] = w[2]->v[1] = w[3]->v[1] = min[1];
        w[0]->v[5] = w[1]->v[5] = w[2]->v[5] = w[3]->v[5] = min[1];
        w[0]->v[3] = w[1]->v[3] = w[2]->v[3] = w[3]->v[3] = max[1];
        w[0]->v[7] = w[1]->v[7] = w[2]->v[7] = w[3]->v[7] = max[1];
        w[0]->v[4] = w[1]->v[0] = min[0];
        w[0]->v[6] = w[1]->v[2] = min[2];
        w[1]->v[4] = w[2]->v[0] = max[0];
        w[1]->v[6] = w[2]->v[2] = min[2];
        w[2]->v[4] = w[3]->v[0] = max[0];
        w[2]->v[6] = w[3]->v[2] = max[2];
        w[3]->v[4] = w[0]->v[0] = min[0];
        w[3]->v[6] = w[0]->v[2] = max[2];
        (*f)->count = 4;
        (*f)->flags = 16;
        (*f)->type = 0;
        (*f)->vertices[0][0] = min[0];
        (*f)->vertices[0][1] = max[1];
        (*f)->vertices[0][2] = min[2];
        (*f)->vertices[1][0] = min[0];
        (*f)->vertices[1][1] = max[1];
        (*f)->vertices[1][2] = max[2];
        (*f)->vertices[2][0] = max[0];
        (*f)->vertices[2][1] = max[1];
        (*f)->vertices[2][2] = max[2];
        (*f)->vertices[3][0] = max[0];
        (*f)->vertices[3][1] = max[1];
        (*f)->vertices[3][2] = min[2];
    }
    bounds->walls[count * 4] = 0;
    bounds->floors[count] = 0;
}

void matrixRotY(float matrix[4][4], float angle);

/**
 * Measures the model bounds of a prop and stores its centre and half sizes.
 *
 * @behavior Saves the unrotated centre in s_PropCentrePos by prop id, the yaw rotated centre in boundsCenter, and the
 *     half height and larger horizontal half extent. Id 310 gets twice the half width.
 * @param p Prop.
 */
void propCalculateCentrePos(Prop *p) {
    float matrix[4][4];
    float centre[3];
    float min[3];
    float max[3];
    PropObModel *model = p->ob->model;
    int n = model->numparts;
    ObPart *parts = (ObPart *)((char *)model - n * 80);
    int i;

    min[0] = min[1] = min[2] = propBoundsMin[0];
    max[0] = max[1] = max[2] = propBoundsMaxStart();
    for (i = 0; i < n; i++) {
        ObPart *part = &parts[i];
        ObVifChunk *r = part->chunks[0];
        ObGeometry *block = &part->geometry[0];
        int j, k;

        if (r != 0) {
            for (; r->format >= 0; r++) {
                float *v = block->xyz[r->start];

                for (j = 0; j < r->vertices; j++) {
                    for (k = 0; k < 3; k++) {
                        if (v[k] < min[k]) {
                            min[k] = v[k];
                        }
                        if (max[k] < v[k]) {
                            max[k] = v[k];
                        }
                    }
                    v += 3;
                }
            }
        }
        r = part->chunks[1];
        block = &part->geometry[1];
        if (r != 0) {
            for (; r->format >= 0; r++) {
                float *v = block->xyz[r->start];

                for (j = 0; j < r->vertices; j++) {
                    for (k = 0; k < 3; k++) {
                        if (v[k] < min[k]) {
                            min[k] = v[k];
                        }
                        if (max[k] < v[k]) {
                            max[k] = v[k];
                        }
                    }
                    v += 3;
                }
            }
        }
    }
    centre[0] = min[0] + (max[0] - min[0]) * 0.5f;
    centre[1] = min[1] + (max[1] - min[1]) * 0.5f;
    centre[2] = min[2] + (max[2] - min[2]) * 0.5f;
    s_PropCentrePos[p->id][0] = centre[0];
    s_PropCentrePos[p->id][1] = centre[1];
    s_PropCentrePos[p->id][2] = centre[2];
    matrixRotY(matrix, p->yaw * 3.1415927f / 180.0f);
    matrixVecMulAligned((float *)matrix, centre);
    p->boundsCenter[0] = centre[0];
    p->boundsCenter[1] = centre[1];
    p->boundsCenter[2] = centre[2];
    if ((max[0] - min[0]) * 0.5f > (max[2] - min[2]) * 0.5f) {
        p->boundsHalfWidth = (max[0] - min[0]) * 0.5f;
    } else {
        p->boundsHalfWidth = (max[2] - min[2]) * 0.5f;
    }
    p->boundsHalfHeight = (max[1] - min[1]) * 0.5f;
    if (p->id == 310) {
        p->boundsHalfWidth += p->boundsHalfWidth;
    }
}
/**
 * Gives a prop its own world space wall and floor lists.
 *
 * @behavior Sizes them from the original lists of the prop id and takes them from wall memory. Both lists are 0 when
 *     the id has no original data.
 * @hazard A 0 result from propAllocWallMem, for more than 4096 bytes, is not checked.
 * @param p Prop.
 */
void propAllocateWallsFloors(Prop *p) {
    PropOrigBounds *bounds = &PropWallsFloors[p->id];
    int numWalls, numFloors, i;
    PropFloor *source;
    unsigned int vertices = 0;
    char *data;

    if (!bounds->walls || !bounds->floors) {
        p->wallList = 0;
        p->floorList = 0;
        return;
    }
    for (numWalls = 0; bounds->walls[numWalls]; numWalls++) {
    }
    for (numFloors = 0; (source = bounds->floors[numFloors]) != 0; numFloors++) {
        vertices += source->count;
    }
    {
        int extra;
        extra = numFloors + 2;
        data = propAllocWallMem((numWalls + extra) * sizeof(void *)
                + numWalls * sizeof(PropWallData) + numFloors * sizeof(PropFloor) + vertices * sizeof(float[3]));
    }
    p->wallList = (int *)data;
    data += (numWalls + 1) * sizeof(void *);
    p->floorList = (int)data;
    data += (numFloors + 1) * sizeof(void *);
    for (i = 0; i < numWalls; i++) {
        ((PropWall **)p->wallList)[i] = (PropWall *)data;
        data += sizeof(PropWallData);
    }
    ((PropWall **)p->wallList)[numWalls] = 0;
    for (i = 0; i < numFloors; i++) {
        register PropFloor **to = (PropFloor **)(i * 4 + p->floorList);
        register PropFloor **from __asm__("$3") = (PropFloor **)(i * 4 + (int)bounds->floors);
        register PropFloor *floor __asm__("$4");
        __asm__("lw %0,0(%2)\n\tsw %3,0(%4)"
                : "=r" (floor), "=m" (*to) : "r" (from), "r" (data), "r" (to), "m" (*from));
        __asm__("" : "+r" (floor));
        data += sizeof(PropFloor) + floor->count * sizeof(float[3]);
    }
    ((PropFloor **)p->floorList)[numFloors] = 0;
}
/**
 * Tells whether a prop id needs walls and floors built.
 *
 * @behavior Masks the proptable flags with 6.
 * @param type Prop id, an index into proptable.
 * @return The masked flags, nonzero if so.
 */
int propNeedsWallsFloorsCalculating(int type) {
    return proptable[type].flags & 6;
}

/**
 * Tells whether the model of a prop id needs bounds computed.
 *
 * @behavior Masks the proptable flags with 1.
 * @param type Prop id, an index into proptable.
 * @return The masked flag, nonzero if so.
 */
int propNeedsBoundsCalculating(int type) {
    return proptable[type].flags & 1;
}

/**
 * Tells whether a prop id belongs on the fixed collision list.
 *
 * @behavior Masks the proptable flags with 0x10.
 * @param type Prop id, an index into proptable.
 * @return The masked flag, nonzero if so.
 */
int propDoCollisionsCanNotPush(int type) {
    return proptable[type].flags & 0x10;
}

/**
 * Tells whether a prop id belongs on the pushable collision list.
 *
 * @behavior Masks the proptable flags with 8.
 * @param type Prop id, an index into proptable.
 * @return The masked flag, nonzero if so.
 */
int propDoCollisionsCanPush(int type) {
    return proptable[type].flags & 8;
}
/**
 * Adds a prop to the collision list its id asks for.
 *
 * @behavior Prefers the pushable list over the fixed one, fills a deleted slot when one is counted and appends
 *     otherwise.
 * @hazard Appending does not check the capacity of the list.
 * @param p Prop.
 */
void propPutPropInCollisionList(Prop *p) {
    int i;

    if (propDoCollisionsCanPush(p->id)) {
        if (s_NumDeletedPropsDoCollisionsCanPush == 0) {
            s_PropsDoCollisionsCanPush[s_NumPropsDoCollisionsCanPush++] = p;
        } else {
            for (i = 0; i < s_NumPropsDoCollisionsCanPush; i++) {
                if (s_PropsDoCollisionsCanPush[i] == 0) {
                    s_PropsDoCollisionsCanPush[i] = p;
                    break;
                }
            }
            s_NumDeletedPropsDoCollisionsCanPush--;
        }
    } else if (propDoCollisionsCanNotPush(p->id)) {
        if (s_NumDeletedPropsDoCollisionsCanNotPush == 0) {
            s_PropsDoCollisionsCanNotPush[s_NumPropsDoCollisionsCanNotPush++] = p;
        } else {
            for (i = 0; i < s_NumPropsDoCollisionsCanNotPush; i++) {
                if (s_PropsDoCollisionsCanNotPush[i] == 0) {
                    s_PropsDoCollisionsCanNotPush[i] = p;
                    break;
                }
            }
            s_NumDeletedPropsDoCollisionsCanNotPush--;
        }
    }
}
/**
 * Takes a free record from the pool of 15 flying heads.
 *
 * @behavior Marks the first unused slot of headused and returns its record.
 * @return The record, or 0 when all 15 are used.
 */
PropHead *getfreehead(void) {
    int i;
    PropHead *h = levelheads;
    for (i = 0; i < 15; i++) {
        if (!headused[i]) {
            headused[i] = 1;
            return h;
        }
        h++;
    }
    return 0;
}

/**
 * Returns a head record to the pool.
 *
 * @behavior Clears the used mark of the matching slot. A pointer outside the pool is ignored.
 * @param head Record to free.
 */
void freehead(PropHead *head) {
    int i;
    PropHead *h = levelheads;
    int *used = headused;
    for (i = 0; i < 15; i++) {
        if (h == head) {
            *used = 0;
            return;
        }
        used++;
        h++;
    }
}
void obLoadSetClip(int clip);
void *obLoad(int id);
void obCalcBounds(void *model, int mode);
ObInstance *obInstNew(Prop *p, PropDef *def);
void propCalculateWallsFloorsOriginal(int type, int id);
int getPropViewportDrawFlags(void);
void propCalcRooms(Prop *p);
void initDamagedProps(Prop *p);


/**
 * Creates a prop of one id at a position, reusing a deleted slot when one is free.
 *
 * @behavior Loads and measures the model on first use, resets the record, adds it to a collision list, gives it kind
 *     specific storage, walls, floors and rooms, marks character model parts and installs damage handlers.
 * @hazard num_props is not checked against max_props, and door, car and turret pools are not bounds checked.
 * @hazard A head prop keeps a 0 data pointer when getfreehead has no record left.
 * @param propId Prop id, an index into proptable.
 * @param xArg X position.
 * @param yArg Y position.
 * @param zArg Z position.
 * @param yaw Heading in degrees.
 * @return The new prop.
 * @note Quirk: pins registers with inline asm to match the original code.
 */
Prop *propNew(int propId, float xArg, float yArg, float zArg, float yaw) {
    register int id __asm__("$16") = propId;
    Prop *p = 0;
    register float x = xArg;
    float y = yArg;
    register float z __asm__("$f21") = zArg;
    PropDef *def;
    int i;

    if (!num_deleted_props) {
        p = &levelprops[num_props++];
    } else {
        for (i = 0; !p && i < num_props; i++) {
            Prop *candidate = (Prop *)(i * sizeof(Prop) + (unsigned int)levelprops);
            if (candidate->flags10 & 0x80000000) {
                p = candidate;
            }
        }
        if (!p) {
            p = &levelprops[num_props++];
            num_deleted_props = 0;
        } else {
            num_deleted_props--;
            p->flags10 = 0;
        }
    }
    {
        int size = sizeof(PropDef);
        unsigned base = (unsigned)proptable;

        size *= id;
        def = (PropDef *)(size + base);
    }
    if (!def->ob) {
        if (def->type == 16) {
            obLoadSetClip(0);
        }
        def->ob = obLoad(def->obnum);
        if (def->type == 16) {
            obLoadSetClip(1);
        }
        if (propNeedsBoundsCalculating(id)) {
            if (id == 201) {
                obCalcBounds(def->ob, 1);
            } else {
                obCalcBounds(def->ob, 0);
            }
        }
        if (propNeedsWallsFloorsCalculating(id)) {
            propCalculateWallsFloorsOriginal(def->type, id);
        }
        def->relocState[1] = 0;
    }
    p->id = id;
    p->extref = -1;
    p->type = def->type;
    p->ob = obInstNew(p, def);
    propPutPropInCollisionList(p);
    if (p->type == 2) {
        p->flags10 = 33;
    } else {
        p->flags10 = 289;
    }
    p->flags10 |= getPropViewportDrawFlags();
    p->flags10 = (def->flags & 32) ? p->flags10 | 0x800 : p->flags10;
    p->extraFlags = 0;
    p->flags = 0;
    p->fading = 0;
    p->basePos[0] = x;
    p->basePos[1] = y;
    p->basePos[2] = z;
    p->pos[0] = x;
    p->pos[1] = y;
    p->pos[2] = z;
    p->previousPos[0] = x;
    p->previousPos[1] = y;
    p->previousPos[2] = z;
    p->previousMode = 1;
    p->mode = 1;
    p->pitch = 0.0f;
    p->yaw = yaw;
    p->yawMax = yaw;
    p->yawMin = yaw;
    p->previousYaw = yaw;
    p->rollOffset = 0.0f;
    p->previousPitch = 0.0f;
    p->previousRollOffset = 0.0f;
    p->rollAngle = 0.0f;
    p->roll = 0.0f;
    p->health = 0.0f;
    p->gunData = 0;
    p->poolIndex = -1;
    p->numRooms = 0;
    p->attached = 0;
    p->attachUnk1 = -1;
    p->attachUnk2 = 0;
    sceVu0UnitMatrix((float *)p->matrixA);
    sceVu0UnitMatrix((float *)p->matrixB);
    p->parentIndex = -1;
    p->childIndex = -1;
    p->previousTimer = p->timer = def->relocState[0] == 1 ? 20 : 0;
    p->scale = 1.0f;
    p->handlerFlags = 0;
    p->partIndex = -1;
    p->textureIndex = -1;
    p->colour = ~0U;
#ifndef VERSION_US_1_1
    p->previousColour = ~0U;
#endif
    propSetHandler(p, 0, 0, 0);
    propSetHandler(p, 1, 0, 0);
    propSetHandler(p, 2, 0, 0);
    propSetHandler(p, 3, 0, 0);
    propSetHandler(p, 4, 0, 0);
    propSetHandler(p, 5, 0, 0);
    propSetHandler(p, 6, 0, 0);
    propSetHandler(p, 7, 0, 0);
    propSetHandler(p, 8, 0, 0);
    propSetHandler(p, 9, 0, 0);
    p->door = 0;
    {
        int type = p->type;

        switch (type) {
        case 8:
            break;
        case 16:
            break;
        case 32:
            break;
        case 64:
            break;
        case 128:
            break;
        case 1024:
            break;
        case 4096:
            break;
        case 4:
            p->door = &((DoorData *)leveldoors)[numdoors++];
            break;
        case 256:
            p->door = (DoorData *)((char *)levelcars + numcars++ * 112);
            break;
        case 512: {
            int num = numremotes;
            PropRemoteSlot *slot = &((PropRemoteSlot *)levelremotes)[num];
            slot->link = (RTLink *)((char *)levelchrremotes + num * 108);
            numremotes++;
            p->door = (DoorData *)slot;
            break;
        }
        case (-2147483647 - 1) ... 2:
            if (type >= 1) {
                goto allocated;
            }
            __asm__("");
            break;
        case 2048:
            p->door = (DoorData *)getfreehead();
            break;
        }
    }
allocated:
    propAllocateWallsFloors(p);
    propCalculateWalls(p, 0);
    propCalculateFloors(p, 0);
    propCalculateCentrePos(p);
    if ((unsigned int)lvlevelnum - 102 < 2u) {
        p->room = 0;
    } else {
        propCalcRooms(p);
        if (p->type != 2) p->room = p->rooms[0];
        else p->room = p->id - 512;
        if (!p->room) {
            p->room = p->rooms[0];
        }
    }
    if (p->type == 8) {
        ObInstance *ob = p->ob;
        PropObModel *model = ob->model;
        int count = model->numparts;
        ObPart *parts = (ObPart *)model - count;
        register int j;
        for (j = 0; j < count; j++) {
            PropSkeleton *types = ob->skeleton;

            switch (types->partTypes[j]) {
            case 8:
            case 9:
            case 10: {
                int size = sizeof(ObPart);
                ObPart *part;

                part = (ObPart *)(j * size + (unsigned int)parts);
                *(unsigned short *)&part->visibilityMask |= 0x8000;
                continue;
            }
            /* Value 11 has its own arm: with 11 to 14 grouped the switch compiles to comparisons, not a jump table. */
            case 11: {
                int size = sizeof(ObPart);
                ObPart *part;

                part = (ObPart *)(j * size + (unsigned int)parts);
                *(unsigned short *)&part->visibilityMask |= 0x4000;
                continue;
            }
            case 12:
            case 13:
            case 14:
                break;
            }
            {
                int size = sizeof(ObPart);
                ObPart *part;

                part = (ObPart *)(j * size + (unsigned int)parts);
                *(unsigned short *)&part->visibilityMask |= 0x4000;
            }
        }
    }
    initDamagedProps(p);
    return p;
}

/**
 * File the editor writes the prop key to.
 */
const char propKeyFilename[] = "host0:propsetup/data/prop_key.h";

/**
 * Name format of the editor save file, filled with the level number.
 */
const char propEditFilenameFormat[] = "host0:propsetup/data/level%d.dsm";

/**
 * Include lines at the start of the editor save file.
 */
const char propEditHeaderMacros[] = ".include \"vumacros.h\"\n.include \"propsetup/data/propmacros.h\"\n";

/**
 * Include line of the prop key file.
 */
const char propEditHeaderKey[] = ".include \"propsetup/data/prop_key.h\"\n";

/**
 * Revision and prop count header of the save file.
 */
const char propEditHeaderCount[] = ";propfile rev \n;propcount\n;\n.int %d\n.int %d\n\n";

/**
 * Comment that opens the prop list.
 */
const char propEditHeaderProps[] = "\n;==========\n; Props\n;\n\n";

/**
 * Line format of one saved prop.
 */
const char propEditEntryFormat[] = "prop1 %d, %s, %f, %f, %f, %f\n";

PropDamageHandler drumDamage, crateDamage, baseDamage, autogunDamage, deergunDamage;
void metalcrateDamage(void);
void controlActivate(Prop *p);

/**
 * Installs the damage and use handlers that certain prop ids need.
 *
 * @behavior Drums, crates, targets 201 and 202, metal crates, the two mounted guns (which also create their gun prop)
 *     and control panel 287 each get their flags and handler. Other ids are left alone.
 * @param p Prop.
 */
void initDamagedProps(Prop *p) {
    ObInstance *ob;

    switch (p->id) {
    case 194:
    case 197:
        ob = p->ob;
        p->flags10 |= 0x10;
        p->handlers[3].damage = (void (*)(void))drumDamage;
        ob->flags |= 4;
        break;
    case 200:
    case 195:
    case 288:
    case 293:
        ob = p->ob;
        p->flags10 |= 0x10;
        p->handlers[3].damage = (void (*)(void))crateDamage;
        ob->flags |= 2;
        break;
    case 201:
    case 202:
        ob = p->ob;
        p->flags10 |= 0x10;
        p->handlers[3].damage = (void (*)(void))baseDamage;
        ob->flags |= 2;
        break;
    case 291:
    case 292:
        ob = p->ob;
        p->flags10 |= 0x10;
        p->handlers[3].damage = metalcrateDamage;
        ob->flags |= 2;
        break;
    case 420: {
        Prop *gun;

        p->flags10 |= 0x10;
        p->handlers[3].damage = (void (*)(void))autogunDamage;
        gun = propNew(421, p->pos[0], p->pos[1], p->pos[2], p->yaw);
        p->gunData = (Prop *)gun;
        gun->flags10 &= 0xffffffde;
        break;
    }
    case 423: {
        Prop *gun;

        p->flags10 |= 0x10;
        p->handlers[3].damage = (void (*)(void))deergunDamage;
        gun = propNew(424, p->pos[0], p->pos[1], p->pos[2], p->yaw);
        p->gunData = (Prop *)gun;
        gun->flags10 &= 0xffffffde;
        break;
    }
    case 287:
        ob = p->ob;
        controlPanelActivated = 0;
        ob->flags |= 4;
        p->handlers[2].fn = (void *)controlActivate;
        p->flags10 |= 4;
        break;
    }
}
/**
 * Builds the viewport draw mask for the current player count.
 *
 * @behavior Sets one bit from 0x01000000 upward per player.
 * @return The mask, or 0 when the count is not 1 to 4.
 */
int getPropViewportDrawFlags(void) {
    switch (lvnumplayers) {
        case 1:
            return 0x01000000;
        case 2:
            return 0x03000000;
        case 3:
            return 0x07000000;
        case 4:
            return 0x0f000000;
    }
    return 0;
}

void *malloc(unsigned int size);
void free(void *pointer);
unsigned int strlen(const char *string);
int sprintf(char *buffer, const char *format, ...);
int fileSize(const char *name);
void fileCopy(const char *source, const char *destination);
void fileSave(const char *name, void *source, int count);

/**
 * Writes the prop name and id table that the editor files refer to.
 *
 * @behavior Formats all 713 entries into a heap buffer and saves it, copying an existing file to a backup first.
 * @hazard The 1000000 byte buffer from malloc is not checked.
 */
void writePropKeyFile(void) {
    char backup[1000];
    const char *filename = propKeyFilename;
    char *buffer;
    char *cursor;
    int i;

    buffer = malloc(1000000);
    cursor = buffer;
    for (i = 0; i < 713; i++) {
        sprintf(cursor, propKeyEntryFormat, proptable[i].name, i);
        cursor += strlen(cursor);
    }
    sprintf(backup, propKeyBackupFormat, filename);
    if (fileSize(filename) > 0) {
        fileCopy(filename, backup);
        fileSave(filename, buffer, cursor - buffer);
    } else {
        fileSave(filename, buffer, cursor - buffer);
    }
    free(buffer);
}


/**
 * Saves the placed props of the current level to an editor file.
 *
 * @behavior Writes header lines and one entry per prop with an extref to a file named from the level number, backing up
 *     an existing file, then writes the key file.
 * @hazard The buffer from malloc is not checked.
 */
void propEditSave(void) {
    char filename[64];
    char backup[1000];
    char *buffer;
    char *cursor;
    int count = 0;
    int i;

    sprintf(filename, propEditFilenameFormat, lvlevelnum);
    buffer = malloc(1000000);
    for (i = 0; i < num_props; i++) {
        if (levelprops[i].extref != -1) {
            count++;
        }
    }
    sprintf(buffer, propEditHeaderMacros);
    cursor = buffer + strlen(buffer);
    sprintf(cursor, propEditHeaderKey);
    cursor += strlen(cursor);
    sprintf(cursor, propEditHeaderCount, 1, count);
    cursor += strlen(cursor);
    sprintf(cursor, propEditHeaderProps);
    cursor += strlen(cursor);
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];

        if (p->extref != -1) {
            sprintf(cursor, propEditEntryFormat, p->extref, proptable[p->id].name,
                    p->pos[0], p->pos[1], p->pos[2], p->yaw);
            cursor += strlen(cursor);
        }
    }
    sprintf(backup, propKeyBackupFormat, filename);
    if (fileSize(filename) > 0) {
        fileCopy(filename, backup);
        fileSave(filename, buffer, cursor - buffer);
    } else {
        fileSave(filename, buffer, cursor - buffer);
    }
    free(buffer);
    writePropKeyFile();
}
/**
 * Returns an unused external reference number.
 *
 * @behavior Scans the extref of every prop slot.
 * @return One more than the highest used number, and at least 1001.
 */
int propGetNewExtref(void) {
    int best = 1000;
    int i;
    for (i = 0; i < num_props; i++) {
        int val = ((int *)&levelprops[i])[0];
        if (val != -1 && val > best) {
            best = val;
        }
    }
    return best + 1;
}
/**
 * Deletes a prop and frees what it owns.
 *
 * @behavior Deletes the object instance, detaches the prop, marks the slot free, returns head storage to its pool and
 *     removes the prop from its collision list.
 * @param p Prop.
 * @note Quirk: pins registers to keep the original store order.
 */
void propDelete(Prop *p) {
    /* Keep the original register assignment and store order under ee-gcc. */
    register int type __asm__ ("$6");
    int headType;
    int deleted;
    register unsigned int flags __asm__ ("$3");
    unsigned int deleteMask;

    if (p->ob != 0) {
        obInstDelete(p->ob);
        p->ob = 0;
    }
    if (p->attached != 0) {
        propUnattach(p);
    }
    flags = p->flags10;
    deleteMask = 0x80000000;
    deleted = -1;
    type = p->type;
    flags |= deleteMask;
    headType = 2048;
    __asm__ ("" : "+r" (deleted) : "r" (headType), "r" (type), "r" (flags));
    p->extref = deleted;
    __asm__ ("" : "+r" (flags) : "m" (p->extref));
    p->flags10 = flags;
    if (type == headType) {
        freehead((PropHead *)p->door);
    }
    num_deleted_props++;
    propRemovePropFromCollisionList(p);
}
/**
 * Removes a prop from the collision list its id uses.
 *
 * @behavior Clears the matching slot of the pushable or fixed list and counts it as free.
 * @param p Prop.
 */
void propRemovePropFromCollisionList(Prop *p) {
    int i;

    if (propDoCollisionsCanPush(p->id)) {
        for (i = 0; i < s_NumPropsDoCollisionsCanPush; i++) {
            if (s_PropsDoCollisionsCanPush[i] == p) {
                s_PropsDoCollisionsCanPush[i] = 0;
                s_NumDeletedPropsDoCollisionsCanPush++;
                break;
            }
        }
    } else if (propDoCollisionsCanNotPush(p->id)) {
        for (i = 0; i < s_NumPropsDoCollisionsCanNotPush; i++) {
            if (s_PropsDoCollisionsCanNotPush[i] == p) {
                s_PropsDoCollisionsCanNotPush[i] = 0;
                s_NumDeletedPropsDoCollisionsCanNotPush++;
                break;
            }
        }
    }
}
/**
 * Returns the model space pivot of a turret.
 *
 * @behavior Uses the offset data of the first model part, skipping 12 bytes unless the id is 425 or the part kind is 1.
 * @param p Turret prop.
 * @return Address of the three floats, returned as an int.
 */
int remoteGetPivoteOffset(Prop *p) {
    PropObModel *m = p->ob->model;
    ObPart *part = (ObPart *)m - m->numparts;
    if (p->id == 425) {
        return (int)(float *)part->points;
    }
    if ((signed char)part->numpoints == 1) {
        return (int)(float *)part->points;
    }
    return (int)((float *)part->points + 3);
}

void matrixRotY(float matrix[4][4], float angle);
void matrixVecRotAligned(float matrix[4][4], float *vector);

/**
 * Computes the world position of a turret pivot.
 *
 * @behavior Rotates the pivot offset by the prop yaw and adds the prop position.
 * @param p Turret prop.
 * @param result Receives the three coordinates.
 */
void remoteGetPivotePos(Prop *p, float *result) {
    float offset[3];
    float matrix[4][4];
    const float *pivot = (const float *)remoteGetPivoteOffset(p);

    offset[0] = pivot[0];
    offset[1] = pivot[1];
    offset[2] = pivot[2];
    matrixRotY(matrix, p->yaw * 3.1415927f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    result[0] = offset[0] + p->pos[0];
    result[1] = offset[1] + p->pos[1];
    result[2] = offset[2] + p->pos[2];
}

void obInstSetAnim(void *ob, int anim, float speed);
int moveFindRoom(float *position, float horizontalMargin, float verticalMargin);
float sqrtf(float x);
float asinf(float x);

/**
 * Creates a turret prop with its sweep limits, watch range and team.
 *
 * @behavior Creates the prop, fills its turret record and finds its room. It sweeps on its own, or waits for a user
 *     when bit 32 of the flags is set, and stays inert when the first model part has no kind.
 * @param id Prop id.
 * @param positionArg Position.
 * @param yaw Heading of the base in degrees.
 * @param originArg Point giving the height of the watched spot.
 * @param flagsArg Turret flags; 32 makes it manned.
 * @param range Radius around the watched spot that triggers tracking.
 * @param yawMinArg Lowest sweep yaw.
 * @param yawMax Highest sweep yaw.
 * @param angle Starting yaw relative to the base.
 * @param velocity Sweep yaw speed per frame.
 * @param ownerArg Value stored in the link, later given to gunSetPlayerZoom.
 * @param teamArg Team it spares, or 0 to target everyone.
 * @return The new prop.
 * @note Quirk: pins registers with inline asm to match the original code.
 */
Prop *remotePropNew(int id, float *positionArg, float yaw, float *originArg, int flagsArg,
        float range, float yawMinArg, float yawMax, float angle, float velocity, int ownerArg, int teamArg) {
    float offset[3];
    float matrix[4][4];
    float pivot[3];
    register AimPlayer *player __asm__("$3");
    Prop *target;
    register float yawMin = yawMinArg;
    int team = teamArg;
    register int owner = ownerArg;
    int flags = flagsArg;
    float *origin = originArg;
    float *position = positionArg;
    Prop *p = propNew(id, position[0], position[1], position[2], yaw);
    RTRemote *r = (RTRemote *)p->door;
    PropObModel *model = p->ob->model;
    ObPart *part = (ObPart *)model - model->numparts;

    p->rollOffset = 0.0f;
    p->mode = 2;
    obInstSetAnim(p->ob, 1, p->rollOffset);
    if (flags & 32) {
        r->state = 4;
    } else {
        r->state = 1;
    }
    r->yawVel = velocity;
    r->yawMin = yawMin;
    r->yawMax = yawMax;
    r->pitchVel = 0.0f;
    r->rollVel = 0.0f;
    r->pitchMin = 0.0f;
    r->pitchMax = 360.0f;
    r->rollMin = 0.0f;
    r->rollMax = 360.0f;
    r->yaw = angle;
    r->roll = 0.0f;
    r->origin[0] = origin[0];
    r->flags = flags;
    r->origin[1] = origin[1];
    r->team = team;
    player = players;
    target = player->prop;
    r->target = target;
    r->origin[2] = origin[2];
    r->link->owner = owner;
    r->link->timer = 0;
    __asm__("swc1 %2,%0\n\tsw $0,%1"
            : "=m" (r->range), "=m" (r->zoomFlag)
            : "f" (range), "m" (r->origin[1]), "m" (r->flags));
    r->link->active = 0;
    remoteGetPivotePos(p, pivot);
    r->room = moveFindRoom(pivot, 0.1f, 0.1f);
    r->recoil[0] = 0.0f;
    r->recoil[1] = 0.0f;
    r->recoil[2] = 0.0f;
    r->recoil[3] = 0.0f;
    if ((signed char)part->numpoints > 0) {
        register float pi;
        float *v;

        float dx, dy, dz;

        pi = 3.1415927f;
        v = (float *)remoteGetPivoteOffset(p);
        offset[0] = v[0];
        offset[1] = v[1];
        offset[2] = v[2];
        matrixRotY(matrix, p->yaw * pi / 180.0f);
        matrixVecRotAligned(matrix, offset);
        dx = position[0] + offset[0] - r->origin[0];
        dy = position[1] + offset[1] - r->origin[1];
        dz = position[2] + offset[2] - r->origin[2];
        r->pitchTarget = r->pitch = asinf(dy / sqrtf(dx * dx + dy * dy + dz * dz)) * 180.0f / pi;
        r->yawTarget = r->yaw;
    } else {
        r->state = 0;
    }
    return p;
}

DoorVolume *bgGetVolume(int id);
Prop *doorNew(int id, float x, float y, float z, int direction);
/**
 * Creates a door placed and rotated from a level volume.
 *
 * @behavior Calls doorNew at the volume position, then takes pitch and yaw from the volume.
 * @hazard The volume returned by bgGetVolume is not checked.
 * @param id Prop id of the door.
 * @param volumeId Volume id.
 * @param direction Door slot index passed to doorNew.
 * @return The door prop.
 */
Prop *doorNewInVolume(int id, int volumeId, int direction) {
    DoorVolume *volume = bgGetVolume(volumeId);
    const double pi = 3.141592653589793;
    Prop *p;

    p = doorNew(id, volume->pos[0], volume->pos[1], volume->pos[2], direction);
    p->rollOffset = 0.0f;
    p->mode = 2;
    p->pitch = (float)((volume->pitch * 180.0f) / pi);
    p->yaw = (float)((volume->yaw * 180.0f) / pi);
    return p;
}
/**
 * Use handler of a door.
 *
 * @behavior Raises the activated event bit, which doorPropTick turns into a toggle.
 * @param p Door prop.
 */
void doorActivate(Prop *p) {
    p->flags |= 1;
}
void obInstSetAnim(void *ob, int anim, float speed);

/**
 * Creates a door prop and records how it opens.
 *
 * @behavior Creates the prop, marks it usable, installs doorActivate, stores the closed position and picks the movement
 *     kind and travel distance from the prop id. A non negative index registers the door in doors.
 * @hazard The slot index has no upper bound check.
 * @param id Prop id of the door.
 * @param x X position.
 * @param y Y position.
 * @param z Z position.
 * @param index Door slot used by doorLock and the other calls, or negative for none.
 * @return The door prop.
 */
/**
 * Creates a door prop, closed and unlocked, with the movement and travel of its prop id.
 *
 * @behavior Creates the prop, poses its model, installs doorActivate and records the slot in doors when the index is not
 *     negative. Ids without a case get movement 0.
 * @hazard The index is not checked against the size of doors.
 * @hazard Ids without a case leave travel unset.
 * @param id Prop id of the door.
 * @param x X position.
 * @param y Y position.
 * @param z Z position.
 * @param index Door slot, or negative for none.
 * @return The door prop.
 */
Prop *doorNew(int id, float x, float y, float z, int index) {
    Prop *p = propNew(id, x, y, z, 0.0f);
    DoorData *data = p->door;

    obInstSetAnim(p->ob, 1, 0.0f);
    p->flags10 |= 4;
    propSetHandler(p, 2, doorActivate, 0);
    data->origin[0] = x;
    data->origin[1] = y;
    data->origin[2] = z;
    data->progress = 0.0f;
    data->index = index;
    data->locked = 0;
    data->open = 0;
    data->direction = 0;
    if (index >= 0) {
        doors[index] = p;
    }
    switch (p->id) {
    case 169:
    case 173:
        data->movement = 0;
        data->travel = 1.5f;
        break;
    case 192:
        data->movement = 1;
        data->travel = 2.0f;
        break;
    case 280:
        data->movement = 1;
        data->travel = 1.1f;
        break;
    case 193:
        data->movement = 0;
        data->travel = 2.75f;
        break;
    case 170:
        data->movement = 2;
        data->travel = 0.7f;
        break;
    case 171:
        data->movement = 3;
        data->travel = 1.9f;
        break;
    case 172:
        data->movement = 3;
        data->travel = 1.9f;
        break;
    case 174:
    case 175:
    case 179:
    case 180:
    case 181:
    case 182:
    case 183:
        data->movement = 3;
        data->travel = 2.75f;
        break;
    case 282:
        data->movement = 3;
        data->travel = 3.0f;
        break;
    default:
        data->movement = 0;
        break;
    }
    return p;
}
/**
 * Creates a gun prop.
 *
 * @behavior Passes its arguments to propNew unchanged.
 * @param id Prop id.
 * @param x X position.
 * @param y Y position.
 * @param z Z position.
 * @param yaw Heading in degrees.
 * @return The new prop.
 */
Prop *gunNew(int id, float x, float y, float z, float yaw) {
    return propNew(id, x, y, z, yaw);
}

int moveFindRoom(float *position, float horizontalMargin, float verticalMargin);
int bgRoomBBIntersection(float *bounds, int *rooms, int max);

/**
 * Finds the rooms a prop touches.
 *
 * @behavior Does nothing for props that keep their rooms. A room prop takes id minus 512. Doors and cars, and props
 *     whose centre is in no room, take every room their bounds cross; others take the room of their centre.
 * @param p Prop.
 */
void propCalcRooms(Prop *p) {
    float bounds[6];
    float position[3];
    register int intersect __asm__("$4");

    if (p->flags10 & 0x40000000) {
        return;
    }
    if ((unsigned int)lvlevelnum - 102 < 2u) {
        p->rooms[0] = 0;
        p->numRooms = 0;
        return;
    }
    if (p->type == 2) {
        p->numRooms = 1;
        p->rooms[0] = p->id - 512;
        return;
    }
    if (p->type == 256 || p->type == 4) {
        intersect = 1;
    } else {
        int room;
        int one;
        position[0] = p->pos[0] + p->boundsCenter[0];
        position[1] = p->pos[1] + p->boundsCenter[1];
        position[2] = p->pos[2] + p->boundsCenter[2];
        room = moveFindRoom(position, 0.1f, 0.1f);
        one = 1;
        __asm__ ("" : "+r" (one) : "r" (room));
        p->rooms[0] = room;
        intersect = one;
        __asm__ ("" : "+r" (one) : "r" (intersect));
        p->numRooms = one;
        if (room != 0) {
            intersect = 0;
        }
    }
    if (intersect) {
        float x = p->pos[0] + p->boundsCenter[0];
        float y = p->pos[1] + p->boundsCenter[1];
        float z = p->pos[2] + p->boundsCenter[2];
        bounds[0] = x - p->boundsHalfWidth;
        bounds[1] = y - p->boundsHalfHeight;
        bounds[2] = z - p->boundsHalfWidth;
        bounds[3] = x + p->boundsHalfWidth;
        bounds[4] = y + p->boundsHalfHeight;
        bounds[5] = z + p->boundsHalfWidth;
        p->numRooms = bgRoomBBIntersection(bounds, p->rooms, 10);
    }
}
/**
 * Chooses the main room of a prop from the rooms it touches.
 *
 * @behavior With several rooms, takes the visible one with the lowest non negative level and keeps the old room if none
 *     qualifies. Props that keep their rooms are left alone.
 * @param p Prop.
 */
void propSetRoom(Prop *p) {
    int i;
    int bestRoom;
    int bestLevel;

    if (p->flags10 & 0x40000000) {
        return;
    }
    if (p->numRooms < 2) {
        p->room = p->rooms[0];
        return;
    }
    bestRoom = 0;
    bestLevel = 999;
    for (i = 0; i < p->numRooms; i++) {
        int room = p->rooms[i];
        int level = bgRoomGetLevel(room);
        if (level < bestLevel && level >= 0 && isroomvisible(room)) {
            bestLevel = level;
            bestRoom = room;
        }
    }
    if (bestRoom > 0) {
        p->room = bestRoom;
    }
}
double sqrt(double value);
void statsAdd(int stat, int character, float value);

/**
 * Refreshes the rooms of a moved prop and records its pose for the next frame.
 *
 * @behavior Recomputes rooms when position or yaw changed or none are known, adds the distance a character moved to
 *     stat 46, then copies position, angles and flags to the previous fields.
 * @param p Prop. Bit 0x40000000 of flags10 skips the room update but still records the pose.
 */
void propUpdate(Prop *p) {
    float x = p->pos[0];
    float y;
    float z;

    if (p->flags10 & 0x40000000) {
        goto readPosition;
    }
    if (x != p->previousPos[0]) {
        goto updateRooms;
    }
    y = p->pos[1];
    if (y != p->previousPos[1]) {
        goto updateRooms;
    }
    z = p->pos[2];
    if (z != p->previousPos[2] || p->yaw != p->previousYaw || p->numRooms == 0) {
updateRooms:
        propCalcRooms(p);
        x = p->pos[0];
readPosition:
        y = p->pos[1];
        z = p->pos[2];
    }

    if (p->type == 8) {
        float delta[3];
        float distance;

        delta[0] = x - p->previousPos[0];
        delta[1] = y - p->previousPos[1];
        delta[2] = z - p->previousPos[2];
        distance = sqrt(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        if (distance > 0.0f) {
            statsAdd(46, ((PropCharacter *)p->door)->number, distance);
        }
        x = p->pos[0];
        y = p->pos[1];
        z = p->pos[2];
    }
    p->previousPos[0] = x;
    p->previousPos[1] = y;
    p->previousPos[2] = z;
    p->previousPitch = p->pitch;
    p->previousYaw = p->yaw;
    p->previousRollOffset = p->rollOffset;
    p->previousFlags = p->flags10;
}
/**
 * Chooses the main room of every live prop again.
 *
 * @behavior Calls propSetRoom on each slot that is not free and does not keep its rooms.
 */
void propUpdateRooms(void) {
    int i;
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if (!(*(unsigned long long *)&p->flags10 & 0x00000000c0000000ULL)) {
            propSetRoom(p);
        }
    }
}
/**
 * Tells whether a character can pick up a team bag.
 *
 * @behavior Refuses a blocked or already carrying character and a carried bag, and outside game mode 1 also the own
 *     team bag.
 * @param chr Character.
 * @param bag Bag prop.
 * @return 1 if allowed, else 0.
 */
int propChrCanPickupBag(PropCharacter *chr, Prop *bag) {
    NewPickupData *data = (NewPickupData *)bag->door;
    int can = 0;
    if (!(chr->flags & 0x1020) && chr->bag == 0 && data->state != 4) {
        can = 1;
        if (curgameparms[18] != 1 && chr->team == data->team) {
            can = 0;
        }
    }
    return can;
}

void obInstSetAnim(void *ob, int anim, float speed);
void matrixTrans(void *m, float x, float y, float z);
void matrixRotZXY(float *matrix, float x, float y, float z);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void sceVu0CopyMatrix(void *m0, void *m1);

/**
 * Poses the claw and legs of the lobster pickup.
 *
 * @behavior Derives the three angles from the frame count and, when the prop is animated, rebuilds the part matrices.
 * @param p Lobster prop.
 */
void lobsterPropTick(Prop *p) {
    NewPickupData *d = (NewPickupData *)p->door;
    float frame = (float)gameframe;
    float tmp[4][4];
    ObPart *part;
    float *m;
    float *pivot;
    int i;

    d->claw = (g_SinTable[(int)((d->bobPhase + frame * 0.1f) * 325.94931f + 0.5f) & 2047] * 0.5f + 0.5f) * 45.0f;
    {
        int idx = (int)((d->bobPhase + frame * 0.05f) * 325.94931f + 0.5f) & 2047;

        d->leftLeg = g_SinTable[idx] * 35.0f;
        d->rightLeg = g_SinTable[idx] * -35.0f;
    }
    obInstSetAnim(p->ob, 1, 0.0f);
    if (p->flags10 & 0x100) {
        return;
    }
    for (i = 0; i < p->ob->model->mtxCount; i++) {
        sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
    }
    part = (ObPart *)((char *)p->ob->model - p->ob->model->numparts * 80);
    m = (float *)p->ob->mtx + 48;
    pivot = (float *)part->points;
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    matrixRotZXY((float *)tmp, d->claw * 3.1415927f / 180.0f, 0.0f, 0.0f);
    sceVu0MulMatrix(m, m, tmp);
    matrixTrans(tmp, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(m, m, tmp);

    pivot = (float *)part->points + 15;
    m = (float *)p->ob->mtx + 80;
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    matrixRotZXY((float *)tmp, 0.0f, d->leftLeg * 3.1415927f / 180.0f, 0.0f);
    sceVu0MulMatrix(m, m, tmp);
    matrixTrans(tmp, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(m, m, tmp);

    pivot = (float *)part->points + 12;
    m = (float *)p->ob->mtx + 128;
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    matrixRotZXY((float *)tmp, 0.0f, d->rightLeg * 3.1415927f / 180.0f, 0.0f);
    sceVu0MulMatrix(m, m, tmp);
    matrixTrans(tmp, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(m, m, tmp);

    sceVu0CopyMatrix((float *)p->ob->mtx + 96, (float *)p->ob->mtx + 80);
    sceVu0CopyMatrix((float *)p->ob->mtx + 144, (float *)p->ob->mtx + 128);
}

#define PICKUP_F(p, off, type) (*(type *)((char *)(p) + (off)))
#ifdef VERSION_US_1_1
#define PICKUP_HOLD 548
#else
#define PICKUP_HOLD 564
#endif
#ifdef VERSION_EU
#define PICKUP_FADE 75.0f
#else
#define PICKUP_FADE 90.0f
#endif


void pickupPropDelete(Prop *p);
void lobsterPropTick(Prop *p);
void matrixScaleSet(float *m, float x, float y, float z);
static float pickupGetExtraHeight(int propNum, int pickupType);
float sqrtf(float x);
void playerMessage(AimPlayer *player, const char *message);
void propSetAttached(Prop *p, Prop *parent, int, int);
void updateTeamFlags(Prop *chr, Prop *bag, int add);
void hudMessage(int player, const char *message);
void statsAddGun(int stat, int character, int gun, float value);
void bagSecuredMessage(PropCharacter *character);
void propMakeVisible(Prop *p);
int lvIsValidGunCombo(int gun);
void gunAddAmmo(void *chr, int type, int amount);
int gunShouldSwitchToOnPickup(void *chr, int gun);
char *vafmt(const char *format, ...);
void gunPickedUpAmmo(void *chr, int type, int old);
void timerNew(int, void *arg, void (*fn)(Prop *), float time);
void propDropBagOnDrop(void *character, void *pad, Prop *p);

/**
 * Runs one frame of a pickup and hands it to a character that touches it.
 *
 * @behavior Counts down fading, spins and bobs the model, then applies health, armour, weapon, ammunition or bag
 *     effects to the first character in reach, and takes a carried bag to a delivery point.
 * @param p Pickup prop.
 */
void pickupPropTick(Prop *p) {
    NewPickupData *data = (NewPickupData *)p->door;
    int i;

    if (p->fading) {
        p->fadeFrames -= updateframesi;
        if ((float)p->fadeFrames <= PICKUP_FADE) {
#ifdef VERSION_US_1_1
            obInstSetOverrideStates(p->ob, 4, -1, -1, (unsigned char)((float)p->fadeFrames * 127.0f / PICKUP_FADE));
#else
            obInstSetOverrideStates(p->ob, 3, -1, -1, (unsigned char)((float)p->fadeFrames * 127.0f / PICKUP_FADE));
#endif
            if (data->type == 2) {
                ((PropLevelPad *)levelpads)[data->padnum].flags &= ~0x10000;
            }
        }
        if (p->fadeFrames <= 0) {
            pickupPropDelete(p);
            return;
        }
    }
    if (data->slot == -1) {
        if (curgameparms[18] != 7 || data->type == 1) {
            if (p->id == 325) {
                lobsterPropTick(p);
            } else {
                p->yaw += updateframesf * 2.0f;
                if (p->yaw >= 360.0f) {
                    p->yaw -= 360.0f;
                }
            }
            if (data->posIndex != -1) {
                if (data->type == 2 && !(p->id >= 342 && p->id <= 352)) {
                    p->pos[1] = data->pos[1] + g_SinTable[(int)(((float)gameframe * 0.035f
                            + data->bobPhase * 6.283185307179586) * 325.94931f + 0.5f) & 2047] * 0.075f;
                }
                if ((p->flags10 & 1) && data->scale != 1.0f) {
                    int k;

                    for (k = 0; k < p->ob->model->mtxCount; k++) {
                        matrixScaleSet((float *)((char *)p->ob->mtx + k * 64), data->scale, data->scale, data->scale);
                    }
                }
            }
        }
    }
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        PropCharacter *chr = &((PropCharacter *)chrinfo)[i];
        Prop *cprop;
        float y, dx, dz, yoff, h, r;
        int ok, give;

        cprop = chr->prop;
        if (chr->state & 0x10) {
            continue;
        }
        if (chr->state == 0) {
            continue;
        }
        if ((*(long long *)&cprop->flags10 & 0x80000001) != 1) {
            continue;
        }
        if (chr->kind == 2 || chr->kind == 3) {
            continue;
        }
        if (!(cprop->flags10 & 0x0f000000) && i >= lvnumplayers) {
            y = cprop->pos[1] - 0.35f;
        } else {
            y = cprop->pos[1];
        }
        dx = p->pos[0] - cprop->pos[0];
        yoff = ((NewPickupData *)p->door)->yOffset;
        dz = p->pos[2] - cprop->pos[2];
        if (data->posIndex == -1) {
            h = p->pos[1] + PICKUP_F(p, 512, float) - yoff;
        } else {
            h = data->pos[1] + PICKUP_F(p, 512, float) - yoff;
        }
        if (data->slot == -1) {
            h -= pickupGetExtraHeight(p->id, data->type);
        }
        r = PICKUP_F(p, 524, float) + 0.4f;
        if (!(h - r <= y)) {
            continue;
        }
        if (!(y <= h + r)) {
            continue;
        }
        {
            float dist = sqrtf(dx * dx + dz * dz);

            if (!(dist < 1.0f)) {
                continue;
            }
        }
        ok = 1;
        if (chr->flags == 32) {
            continue;
        }
        give = 0;
        switch (data->type) {
        case 4:
            if (PICKUP_F(cprop, 520, float) >= 1.0f) {
                ok = 0;
            }
            if (curgameparms[18] == 7 && chr->number >= lvnumplayers) {
                ok = 0;
            }
            break;
        case 8:
            if (chr->health >= 1.0f) {
                ok = 0;
            }
            break;
        case 16:
            ok = 0;
            give = 1;
            break;
        case 1:
            ok = 1;
            give = 0;
            break;
        case 2:
            break;
        }
        if (i >= lvnumplayers && (curgameparms[18] == 6 || curgameparms[18] == 7)) {
            ok = 0;
            give = 0;
        } else if (curgameparms[18] == 4 && cprop == ((PickupEscort *)escort)->prop) {
            ok = 0;
            give = 0;
        }
        if (curgameparms[18] == 1) {
            give = 0;
        }
        if (ok) {
            if (data->padnum >= 0) {
                ((PropLevelPad *)levelpads)[data->padnum].flags &= ~0x10000;
                data->padnum = -1;
            }
            if (data->type != 1 && data->slot == -1 && p->fading == 0) {
                p->flags10 &= ~1;
                p->flags10 &= ~2;
                if (curgameparms[18] != 7) {
                    timerNew(0, p, propMakeVisible, 15.0f);
                }
            }
            switch (data->type) {
            case 1:
                if (propChrCanPickupBag((PropCharacter *)chr, p)) {
                    if (curgameparms[18] == 2 && !(p->flags10 & 0x40)) {
                        int k;
#ifdef VERSION_US_1_1
                        const char *message = "Your bag has been stolen!";
#else
                        const char *message = languages[cur_language][1142];
#endif

                        for (k = 0; k < lvnumplayers; k++) {
                            if (((PropCharacter *)chrinfo)[k].team == data->team) {
                                playerMessage((AimPlayer *)&((PropPlayer *)players)[k], message);
                            }
                        }
                    }
                    p->flags10 |= 0x40;
                    data->state = 4;
                    p->flags10 &= ~2;
                    chr->bag = p;
                    propSetAttached(p, (Prop *)cprop->ob, PICKUP_F(PICKUP_F(cprop->ob, 92, char *), 24, int), 2);
                    if (curgameparms[18] == 7) {
                        switch (lvlevelnum) {
                        case 23:
                            soundStart(223, cprop->pos);
                            break;
                        case 21:
                            soundStart(224, cprop->pos);
                            break;
                        case 14:
                            soundStart(225, cprop->pos);
                            break;
                        case 2:
                            soundStart(226, cprop->pos);
                            break;
                        case 5:
                            soundStart(227, cprop->pos);
                            break;
                        case 9:
                            soundStart(228, cprop->pos);
                            break;
                        case 8:
                            soundStart(229, cprop->pos);
                            break;
                        case 24:
                            soundStart(230, cprop->pos);
                            break;
                        case 27:
                            soundStart(231, cprop->pos);
                            break;
                        }
                    } else {
                        soundStart(232, cprop->pos);
                    }
                    updateTeamFlags(cprop, chr->bag, 1);
                    PICKUP_F(p, PICKUP_HOLD, float) = chr->prop->pos[0];
                    PICKUP_F(p, PICKUP_HOLD + 4, float) = chr->prop->pos[1];
                    PICKUP_F(p, PICKUP_HOLD + 8, float) = chr->prop->pos[2];
                    if (PICKUP_F(cprop, 356, int *)) {
                        if (curgameparms[18] == 2 || curgameparms[18] == 5) {
#ifdef VERSION_US_1_1
                            hudMessage(*PICKUP_F(cprop, 356, int *), "Got the bag!");
#else
                            hudMessage(*PICKUP_F(cprop, 356, int *), languages[cur_language][1143]);
#endif
                        }
                    }
                    statsAdd(37, chr->number, 1.0f);
                    return;
                }
                if (curgameparms[18] != 2) {
                    return;
                }
                if (data->state == 4) {
                    return;
                }
                if (chr->team != data->team) {
                    return;
                }
                if (!(p->flags10 & 0x40)) {
                    return;
                }
                soundStart(232, p->pos);
                p->pos[0] = data->pos[0];
                data->lastPadnum = data->anchorPadnum;
                p->pos[1] = data->pos[1];
                p->flags10 &= ~0x40;
                p->flags10 |= 1;
                p->pos[2] = data->pos[2];
                data->state = 1;
                p->previousPos[0] = data->pos[0];
                p->previousPos[1] = data->pos[1];
                p->previousPos[2] = data->pos[2];
                p->pitch = 0.0f;
                p->yaw = 0.0f;
                p->rollOffset = 0.0f;
                bagSecuredMessage((PropCharacter *)chr);
                propMakeVisible(p);
                return;
            case 2:
                if (!(data->quantity >= 1 && data->quantity <= 32 && lvIsValidGunCombo(data->quantity))) {
                    return;
                }
                if (data->quantity >= 1 && data->quantity <= 32 && lvIsValidGunCombo(data->quantity)) {
                    gunAddAmmo(chr, data->ammoType, data->ammoCount);
                    if ((chr->kind == 1 && (pickupGuns[data->quantity].flags & 2)) || chr->kind == 0) {
                        int had = chr->hasGun[data->quantity];

                        chr->hasGun[data->quantity] = 1;
                        if (gunShouldSwitchToOnPickup(chr, data->quantity)) {
                            chr->gun = data->quantity;
                        }
                        if (PICKUP_F(cprop, 356, int *)) {
                            if (!had) {
#ifdef VERSION_US_1_1
                                playerMessage(PICKUP_F(cprop, 356, AimPlayer *),
                                        vafmt("Got the %s", guncombos[data->quantity].name));
#else
                                playerMessage(PICKUP_F(cprop, 356, AimPlayer *),
                                        vafmt(bagDropPairFormat, languages[cur_language][1144],
                                                languages[cur_language][guncombos[data->quantity].text]));
#endif
                            }
                            switch (chr->gun) {
                            case 7:
                            case 8:
                            case 9:
                            case 10:
                            case 17:
                                soundStart(134, cprop->pos);
                                break;
                            case 18:
                            case 19:
                            case 20:
                                soundStart(183, cprop->pos);
                                break;
                            case 32:
                                soundStart(135, cprop->pos);
                                break;
                            default:
                                soundStart(133, cprop->pos);
                                break;
                            }
                        }
                        statsAddGun(4, chr->number, chr->gun, 1.0f);
                    }
                }
                if (data->slot != -1) {
                    pickupPropDelete(p);
                }
                return;
            case 4:
                PICKUP_F(cprop, 520, float) += data->amount;
                if (PICKUP_F(cprop, 520, float) > 1.0f) {
                    PICKUP_F(cprop, 520, float) = 1.0f;
                }
                if (PICKUP_F(cprop, 356, int *)) {
                    soundStart(184, cprop->pos);
                }
                statsAdd(33, chr->number, 1.0f);
                return;
            case 8:
                chr->health += data->amount;
                if (chr->health > 1.0f) {
                    chr->health = 1.0f;
                }
                if (PICKUP_F(cprop, 356, int *)) {
                    soundStart(185, cprop->pos);
                }
                statsAdd(34, chr->number, 1.0f);
                return;
            case 32: {
                int old = chr->ammo[data->team];

                gunAddAmmo(chr, data->team, data->quantity);
                if (PICKUP_F(cprop, 356, int *)) {
                    soundStart(183, cprop->pos);
                }
                statsAdd(35, chr->number, 1.0f);
                gunPickedUpAmmo(chr, data->team, old);
                return;
            }
            }
        }
        if (give) {
            Prop *bag = chr->bag;

            if (bag && chr->team == data->team) {
                NewPickupData *bagData = (NewPickupData *)bag->door;
                int k;

                propDropBagOnDrop(chr, p, bag);
                bag->pitch = 0.0f;
                bag->attached = 0;
                bag->attachUnk2 = 0;
                bag->yaw = 0.0f;
                bag->rollOffset = 0.0f;
                bag->attachUnk1 = -1;
                bag->mode = 2;
                bag->flags10 &= ~0x80;
                bag->flags10 &= ~0x40000000;
                bag->ob->flags = 0;
                obInstSetAnim(bag->ob, 0, bag->pitch);
                for (k = 0; k < bag->ob->model->mtxCount; k++) {
                    sceVu0UnitMatrix((float *)((char *)bag->ob->mtx + k * 64));
                }
                chr->bag = 0;
                bagData->state = 1;
                updateTeamFlags(cprop, bag, 0);
            }
        }
    }
}
#ifdef VERSION_US_1_1
/**
 * Name of each team in bag messages, indexed by team number minus 1.
 * @behavior propDropBagOnDrop copies the table to the stack and passes one name to the scorer's message.
 */
const DropTeamNames bagDropTeamNames = {
    {bagDropTeamNameRed, bagDropTeamNameBlue, bagDropTeamNameYellow, bagDropTeamNameGreen}};

/**
 * Message to the owner of a bag that another player scored with.
 */
const char bagDropScoredFormat[] = "%s scored with your bag";

/**
 * Message to a player whose carried bag scored for a teammate.
 */
const char bagDropIndirectText[] = "Indirect score!";

/**
 * Message to the team of the player who secured a bag.
 */
const char bagSecuredTeamText[] = "Bag secured by teammate";

/**
 * Message to the player who secured a bag.
 */
const char bagSecuredPlayerText[] = "Bag secured";
#endif

#ifdef VERSION_EU
#define BAG_DROP_SCORE 264
#else
#define BAG_DROP_SCORE 304
#endif

void playerMessage(AimPlayer *player, const char *message);
void hudShowScore(int player, int value);
void hudMessage(int player, const char *message);
char *vafmt(const char *format, ...);
void bagSecuredMessage(PropCharacter *character);
void propMakeVisible(Prop *p);

/**
 * Handles a bag that reaches a delivery pad.
 *
 * @behavior Scores for the pad team or secures that team's own bag, shows messages, then hides the bag in game mode 5
 *     and otherwise returns it home.
 * @param character Record of the character concerned.
 * @param pad Delivery pad prop.
 * @param p Bag prop.
 */
void propDropBagOnDrop(void *character, void *pad, Prop *p) {
    PropCharacter *chr = character;
    Prop *chrProp = chr->prop;
    NewPickupData *padBag;
    NewPickupData *bag;
    int secured = 0;
    int i;

    p->flags10 = (p->flags10 | 2) & ~0x40;
    padBag = (NewPickupData *)((Prop *)pad)->door;
    bag = (NewPickupData *)p->door;
    if (chr->team == padBag->team) {
        if (bag->team != padBag->team) {
            statsAdd(39, chr->number, 1.0f);
            chr->bagScore++;
            for (i = 0; i < lvnumplayers; i++) {
                if (((PropCharacter *)players[i].prop->door)->team == chr->team) {
                    hudShowScore(i, BAG_DROP_SCORE);
                }
                if (((PropCharacter *)players[i].prop->door)->team == bag->team) {
#ifdef VERSION_US_1_1
                    DropTeamNames names = bagDropTeamNames;

                    playerMessage(&players[i], vafmt(bagDropScoredFormat, names.names[chr->team - 1]));
#else
                    DropTeamText text = *(const DropTeamText *)bagDropTeamText;

                    playerMessage(&players[i], vafmt(bagDropPairFormat,
                            languages[cur_language][text.text[chr->team - 1]],
                            languages[cur_language][1149]));
#endif
                }
            }
            if (chr->number < lvnumplayers) {
                hudShowScore(chr->number, BAG_DROP_SCORE);
#ifdef VERSION_US_1_1
                hudMessage(chr->number, bagDropScoredText);
#else
                hudMessage(chr->number, languages[cur_language][1150]);
#endif
            }
        } else {
            bagSecuredMessage((PropCharacter *)chr);
            secured = 1;
        }
    } else if (bag->team != padBag->team) {
        int found = 0;
        int j;

        for (j = 0; j < lvnumplayers + numactivechars && !found; j++) {
            PropCharacter *other = (PropCharacter *)(j * sizeof(PropCharacter) + (unsigned int)((PropCharacter *)chrinfo));

            if (other->team == padBag->team) {
                other->bagScore++;
                found = 1;
#ifdef VERSION_US_1_1
                hudMessage(j, bagDropIndirectText);
#else
                hudMessage(j, languages[cur_language][1156]);
#endif
                statsAdd(39, j, 1.0f);
            }
        }
    }
    soundStart(233, chrProp->pos);
    if (curgameparms[18] == 5) {
        p->flags10 &= ~1;
    } else {
        bag->lastPadnum = bag->anchorPadnum;
        p->pos[0] = bag->pos[0];
        p->pos[1] = bag->pos[1];
        p->pos[2] = bag->pos[2];
        p->previousPos[0] = p->pos[0];
        p->previousPos[1] = p->pos[1];
        p->previousPos[2] = p->pos[2];
        if (!secured) {
            propMakeVisible(p);
        }
    }
}
void playerMessage(AimPlayer *player, const char *message);

/**
 * Announces that a bag was secured.
 *
 * @behavior Counts stat 38 for the character and messages it and the other players of its team.
 * @param character Character who secured the bag.
 */
void bagSecuredMessage(PropCharacter *character) {
    int i;

    statsAdd(38, character->number, 1.0f);
    for (i = 0; i < lvnumplayers; i++) {
        unsigned int offset = i * sizeof(AimPlayer);
        AimPlayer *player = (AimPlayer *)(offset + (unsigned int)players);
        if (((PropCharacter *)player->prop->door)->team == character->team && i != character->number) {
#ifdef VERSION_US_1_1
            playerMessage(player, bagSecuredTeamText);
#else
            playerMessage(player, languages[cur_language][1151]);
#endif
        }
    }
    if (character->number < lvnumplayers) {
#ifdef VERSION_US_1_1
        playerMessage(&players[character->number], bagSecuredPlayerText);
#else
        playerMessage(&players[character->number], languages[cur_language][1152]);
#endif
    }
}

void transformHead(ObInstance *ob, void *parts, void *matrices);
int soundDelayStartEx(int snd, float *pos, int vol, int delay);

/**
 * Creates the flying head knocked off a character.
 *
 * @behavior Creates the head prop at the source, transforms its model once per head, stores the start velocity and
 *     marks the source headless.
 * @hazard Writes through the head record, which is 0 when the head pool is full.
 * @param source Character prop losing its head.
 * @param velocity Starting velocity.
 * @return The head prop, or 0 when the source is already headless or has no head id.
 */
Prop *headPropNew(Prop *source, float *velocity) {
    Prop *head;
    HeadTickData *data;
    PropDef *def;
    ObInstance *ob;
    PropObModel *model;
    char *parts;
    register PropCharacter *sourceData;
    signed char *relocated;

    if (source->flags10 & 0x20000000 || ((PropCharacter *)source->door)->headId == -1) {
        return 0;
    }
    head = propNew(((PropCharacter *)source->door)->headId, source->pos[0], source->pos[1], source->pos[2], 0.0f);
    relocated = (signed char *)headrelocated;
    ob = head->ob;
    model = ob->model;
    parts = (char *)model - model->numparts * 80;
    def = &proptable[head->id];
    sourceData = (PropCharacter *)source->door;
    if (0 == relocated[sourceData->type]) {
        transformHead(ob, parts, source->ob->skeleton->matrices);
        def->relocState[0] = 2;
        relocated[((PropCharacter *)source->door)->type] = 1;
    }
    data = (HeadTickData *)head->door;
    data->timer = 4.0f;
    source->flags10 |= 0x20000000;
    data->owner = source;
    data->state = 0;
#ifdef VERSION_US_1_1
    data->vel[0] = velocity[0];
    data->vel[1] = velocity[1];
    data->vel[2] = velocity[2];
#else
    head->flags10 = (head->flags10 & 0xfffffffe) | 0x40000000;
    data->vel[0] = velocity[0] / updateframesf;
    data->vel[1] = velocity[1] / updateframesf;
    data->vel[2] = velocity[2] / updateframesf;
#endif
    data->ang[0] = 0.0f;
    data->ang[1] = 0.0f;
    data->ang[2] = 0.0f;
    data->rot[0] = 0.0f;
    data->rot[1] = 0.0f;
    data->rot[2] = 0.0f;
#ifdef VERSION_US_1_1
    head->flags10 = (head->flags10 & 0xfffffffe) | 0x40000000;
#endif
    soundDelayStartEx(211, 0, 15, 0);
    head->room = data->owner->room;
    return head;
}

float sqrtf(float x);

#ifdef VERSION_EU
#define HEAD_FPS 50.0f
#define HEAD_GRAVITY -0.01f
#else
#define HEAD_FPS 60.0f
#define HEAD_GRAVITY -0.0083333338f
#endif
#ifdef VERSION_US_1_1
#define HEAD_FADE_STATE 4
#else
#define HEAD_FADE_STATE 3
#endif
void propSetAttached(Prop *p, Prop *parent, int, int);
void obInstSetAnim(void *ob, int anim, float speed);
void sceVu0CopyMatrix(void *m0, void *m1);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void matrixRotZXY(float *matrix, float x, float y, float z);
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int, int);


/**
 * Flies, bounces and fades a knocked off head.
 *
 * @behavior Steps a state machine: attach to the owner, take over its pose, launch, then fall and bounce off geometry
 *     until the lifetime ends, fading in the last second before deletion.
 * @bug On a bounce the speed is sqrt(x * x) + y * y + z * z, not the length of the move.
 * @param p Head prop.
 */
void headPropTick(Prop *p) {
    HeadTickData *data;
    float inv;
    float m[4][4];
    float move[3];
    float hit[4];
    float normal[4];
    float dir[3];
    float bounce[3];
    float start[3];

    data = (HeadTickData *)p->door;
    data->timer -= updateframesf / HEAD_FPS;
    p->flags10 |= 0x40000000;
    if (data->timer < 1.0f) {
        int alpha = data->timer * 127.0f;

        if (alpha >= 0) {
            obInstSetOverrideStates(p->ob, HEAD_FADE_STATE, -1, -1, alpha & 0xff);
        }
    }
    switch (data->state) {
    case 0:
#ifdef VERSION_US_1_1
        p->flags10 |= 1;
#endif
        propSetAttached(p, (Prop *)data->owner->ob, data->owner->ob->skeleton->matrix, 0);
        data->state = 1;
        break;
    case 1: {
        Prop *owner;

        data->state = 2;
        sceVu0CopyMatrix(data, p->ob->mtx);
        owner = data->owner;
        p->pitch = owner->pitch;
        owner->flags10 |= 0x10000000;
        p->yaw = owner->yaw;
        p->rollOffset = owner->rollOffset;
        p->pos[0] = owner->pos[0];
        p->pos[1] = owner->pos[1];
        p->pos[2] = owner->pos[2];
        obInstSetAnim(p->ob, 1, 0.0f);
#ifndef VERSION_US_1_1
        p->flags |= 4;
#endif
        break;
    }
    case 2: {
        float scale;

#ifdef VERSION_US_1_1
        p->flags |= 4;
        sceVu0CopyMatrix(p->ob->mtx, data);
        p->fpos[0] = data->vel[0];
        p->fpos[1] = data->vel[1] + 0.5f;
#else
        p->flags10 |= 1;
        sceVu0CopyMatrix(p->ob->mtx, data);
        p->fpos[0] = data->vel[0];
        if (updateframesf != 0.0f) {
            p->fpos[1] = data->vel[1] + 0.5f / updateframesf;
        } else {
            p->fpos[1] = data->vel[1] + 0.5f;
        }
#endif
        p->fpos[2] = data->vel[2];
        inv = sqrtf(p->fpos[0] * p->fpos[0] + p->fpos[1] * p->fpos[1] + p->fpos[2] * p->fpos[2]);
        inv = 1.0f / inv;
        data->state = 3;
        p->mode = 2;
        headtick = 0;
        scale = inv * 12.0f / HEAD_FPS;
        p->fpos[0] *= scale;
        p->fpos[1] *= scale;
        p->fpos[2] *= scale;
        data->rot[0] = 15.0f;
        data->rot[1] = 0.0f;
        data->rot[2] = 0.0f;
        break;
    }
    case 3: {
        unsigned int saved;
        int result;
        float *mtx;

        sceVu0CopyMatrix(p->ob->mtx, data);
        if (data->timer < 0.0f) {
            data->state = 4;
        }
        move[0] = p->fpos[0] * updateframesf;
        move[1] = p->fpos[1] * updateframesf;
        move[2] = p->fpos[2] * updateframesf;
        mtx = (float *)p->ob->mtx;
        start[0] = p->pos[0] + ((HeadMtx *)mtx)->f[12];
        start[1] = p->pos[1] + ((HeadMtx *)mtx)->f[13];
        start[2] = p->pos[2] + ((HeadMtx *)mtx)->f[14];
        saved = data->owner->flags10;
        data->owner->flags10 = saved & 0xffffffdf;
        result = bgLineTest(p->room, start, move, 0, hit, normal, (int)&p->room, 48, 0, 0);
        data->owner->flags10 = saved;
        if (result) {
            float len, d;

            data->rot[0] *= 0.8f;
            data->rot[1] *= 0.8f;
            data->rot[2] *= 0.8f;
            len = sqrtf(move[0] * move[0]) + move[1] * move[1] + move[2] * move[2];
            inv = 1.0f / len;
            dir[0] = move[0] * inv;
            dir[1] = move[1] * inv;
            dir[2] = move[2] * inv;
            d = dir[0] * normal[0] + dir[1] * normal[1] + dir[2] * normal[2];
            d = d + d;
            bounce[0] = dir[0] - d * normal[0];
            bounce[1] = dir[1] - d * normal[1];
            bounce[2] = dir[2] - d * normal[2];
            if (len < 0.001f) {
#ifdef VERSION_US_1_1
                len = 0.0f;
                data->rot[0] = len;
                data->rot[1] = len;
                data->rot[2] = len;
#else
                data->rot[0] = 0.0f;
                len = 0.0f;
                data->rot[1] = 0.0f;
                data->rot[2] = 0.0f;
#endif
            }
#ifdef VERSION_US_1_1
            p->fpos[0] = bounce[0] * len * 0.6f;
            p->fpos[1] = bounce[1] * len * 0.6f;
            p->fpos[2] = bounce[2] * len * 0.6f;
#else
            if (updateframesf != 0.0f) {
                p->fpos[0] = bounce[0] * len * 0.6f / updateframesf;
                p->fpos[1] = bounce[1] * len * 0.6f / updateframesf;
                p->fpos[2] = bounce[2] * len * 0.6f / updateframesf;
            } else {
                p->fpos[0] = bounce[0] * len * 0.6f;
                p->fpos[1] = bounce[1] * len * 0.6f;
                p->fpos[2] = bounce[2] * len * 0.6f;
            }
#endif
        } else {
            float vy = p->fpos[1] + updateframesf * HEAD_GRAVITY;

            p->pos[0] += move[0];
            p->pos[1] += move[1];
            p->pos[2] += move[2];
            p->fpos[0] *= 0.98f;
            p->fpos[1] = vy * 0.98f;
            p->fpos[2] *= 0.98f;
            data->ang[0] += data->rot[0] * updateframesf;
            if (data->ang[0] > 360.0f) {
                data->ang[0] -= 360.0f;
            }
            if (data->ang[0] < 0.0f) {
                data->ang[0] += 360.0f;
            }
            data->ang[1] += data->rot[1] * updateframesf;
            if (data->ang[1] > 360.0f) {
                data->ang[1] -= 360.0f;
            }
            if (data->ang[1] < 0.0f) {
                data->ang[1] += 360.0f;
            }
            data->ang[2] += data->rot[2] * updateframesf;
            if (data->ang[2] > 360.0f) {
                data->ang[2] -= 360.0f;
            }
            if (data->ang[2] < 0.0f) {
                data->ang[2] += 360.0f;
            }
        }
        {
            register float sx;
            register float sy;
            register float sz;

            sx = ((HeadMtx *)p->ob->mtx)->f[12];
            sy = ((HeadMtx *)p->ob->mtx)->f[13];
            sz = ((HeadMtx *)p->ob->mtx)->f[14];
            ((HeadMtx *)p->ob->mtx)->f[12] = -p->boundsCenter[0];
            ((HeadMtx *)p->ob->mtx)->f[13] = -p->boundsCenter[1];
            ((HeadMtx *)p->ob->mtx)->f[14] = -p->boundsCenter[2];
            {
                float rx = data->ang[0] * 3.1415927f / 180.0f;
                float ry = data->ang[1] * 3.1415927f / 180.0f;
                float rz = data->ang[2] * 3.1415927f / 180.0f;

                matrixRotZXY((float *)m, rx, ry, rz);
            }
            sceVu0MulMatrix(p->ob->mtx, p->ob->mtx, m);
            ((HeadMtx *)p->ob->mtx)->f[12] = sx;
            ((HeadMtx *)p->ob->mtx)->f[13] = sy;
            ((HeadMtx *)p->ob->mtx)->f[14] = sz;
        }
        break;
    }
    case 4:
        propDelete(p);
        break;
    }
}
void matrixTrans(void *m, float x, float y, float z);

/**
 * Runs one frame of a door.
 *
 * @behavior Toggles on the activated bit unless locked, moves the open amount by 0.02 per frame, closes after more than
 *     180 frames fully open unless locked, and applies the movement kind to the model.
 * @param p Door prop.
 */
void doorPropTick(Prop *p) {
    DoorData *d = p->door;
    float prog;

    if (p->flags & 1) {
        if (d->locked == 0) {
            d->open = 1 - d->open;
        }
    }
    prog = d->progress;
    if (d->open) {
        if (prog < 1.0f) {
            prog = d->progress = prog + updateframesf * 0.02f;
        }
        if (1.0f < prog) {
            d->progress = 1.0f;
            prog = 1.0f;
        }
    } else {
        if (0.0f < prog) {
            prog = d->progress = prog - updateframesf * 0.02f;
        }
        if (prog < 0.0f) {
            d->progress = 0.0f;
            prog = 0.0f;
        }
    }
    if (prog == 1.0f) {
        if (d->locked == 0) {
            d->direction += updateframesi;
        }
        if (d->direction >= 181) {
            d->open = 0;
        }
    } else {
        d->direction = 0;
    }
    switch (d->movement) {
    case 0:
        matrixTrans(p->ob->mtx, -d->travel * prog, 0.0f, 0.0f);
        break;
    case 1:
        matrixTrans(p->ob->mtx, d->travel * prog, 0.0f, 0.0f);
        break;
    case 2: {
        ObInstance *ob = p->ob;
        char *parts = (char *)ob->model - ob->model->numparts * 80;
        int a = parts[3];
        int b = (parts + a * 80)[4];

        sceVu0UnitMatrix((float *)ob->mtx);
        matrixTrans((float *)p->ob->mtx + a * 16, -d->travel * d->progress, 0.0f, 0.0f);
        matrixTrans((float *)p->ob->mtx + b * 16, d->travel * d->progress, 0.0f, 0.0f);
        break;
    }
    case 3:
        matrixTrans(p->ob->mtx, 0.0f, d->travel * prog, 0.0f);
        break;
    }
}
/**
 * Locks a door.
 *
 * @behavior Sets the locked field, which blocks use toggles and automatic closing.
 * @hazard The index is not checked and an unused slot of doors is not tested for null.
 * @param idx Door slot index.
 */
void doorLock(int idx) {
    doors[idx]->door->locked = 1;
}

/**
 * Unlocks a door.
 *
 * @behavior Clears the locked field.
 * @hazard The index is not checked and an unused slot of doors is not tested for null.
 * @param idx Door slot index.
 */
void doorUnlock(int idx) {
    doors[idx]->door->locked = 0;
}

/**
 * Opens a door.
 *
 * @behavior Sets the open field, so the door moves open on later ticks.
 * @hazard The index is not checked and an unused slot of doors is not tested for null.
 * @param idx Door slot index.
 */
void doorOpen(int idx) {
    doors[idx]->door->open = 1;
}

/**
 * Closes a door.
 *
 * @behavior Clears the open field, so the door moves closed on later ticks.
 * @hazard The index is not checked and an unused slot of doors is not tested for null.
 * @param idx Door slot index.
 */
void doorClose(int idx) {
    doors[idx]->door->open = 0;
}
/**
 * Computes where a player stands to use a turret.
 *
 * @behavior Places the player 0.75 behind the pivot along the given yaw, lowered by the pivot height.
 * @param p Turret prop.
 * @param yaw Facing of the user in degrees.
 * @param position Receives the position.
 */
void remoteGetStandPos(Prop *p, float yaw, float *position) {
    float standingOffset[3];
    float offset[3];
    float matrix[4][4];
    const float *pivot = (const float *)remoteGetPivoteOffset(p);

    offset[0] = pivot[0];
    offset[1] = pivot[1];
    offset[2] = pivot[2];
    matrixRotY(matrix, p->yaw * 3.14159265f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    offset[0] += p->pos[0];
    offset[1] += p->pos[1];
    offset[2] += p->pos[2];
    standingOffset[0] = 0.0f;
    standingOffset[1] = pivot[1];
    standingOffset[2] = 0.75f;
    matrixRotY(matrix, yaw * 3.14159265f / 180.0f);
    matrixVecRotAligned(matrix, standingOffset);
    position[0] = offset[0] - standingOffset[0];
    position[1] = offset[1] - standingOffset[1];
    position[2] = offset[2] - standingOffset[2];
}
float atan2f(float y, float x);

/**
 * Computes the heading from a position to a turret pivot.
 *
 * @behavior Takes the horizontal angle to the world position of the pivot.
 * @param p Turret prop.
 * @param position Point to look from.
 * @return Degrees from 0 up to 360.
 */
float remoteGetStandAngle(Prop *p, const float *position) {
    float offset[3];
    float matrix[4][4];
    const float *pivot = (const float *)remoteGetPivoteOffset(p);
    float angle;

    offset[0] = pivot[0];
    offset[1] = pivot[1];
    offset[2] = pivot[2];
    matrixRotY(matrix, p->yaw * 3.14159265f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    offset[0] += p->pos[0];
    offset[1] += p->pos[1];
    offset[2] += p->pos[2];
    angle = atan2f(offset[0] - position[0], offset[2] - position[2]) * 180.0f / 3.14159265f;
    if (angle < 0.0f) {
        angle += 360.0f;
    } else if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}
#ifdef VERSION_EU
#define RT_FPS 50.0f
#define RT_FIREMOD 83
#define RT_FIREWIN 26
#define RT_RECHECK 250
#else
#define RT_FPS 60.0f
#define RT_FIREMOD 100
#define RT_FIREWIN 31
#define RT_RECHECK 300
#endif
#define RT_PI 3.1415927f
#define RT_MTX(i) ((float *)((char *)p->ob->mtx + (i) * 64))
#define RT_PLAYER(pp) (*(PropPlayer **)((char *)(pp) + 356))
/* matrixTrans(m, 0, 0, -src mul) with the original argument setup order. */
#define RT_TRANSZ(src, mul) \
    { \
        float tz_ = (src); \
        float *mp_; \
        register float a12_ __asm__("$f12"); \
        register float a13_ __asm__("$f13"); \
        __asm__ volatile("addiu %0,$sp,16" : "=r"(mp_) : "f"(tz_)); \
        a12_ = zero; \
        a13_ = zero; \
        __asm__ volatile("" : : "f"(a12_), "f"(a13_)); \
        matrixTrans(mp_, a12_, a13_, -tz_ mul); \
    }
/* The barrier keeps the matrix address load in the call delay slot. */
#define RT_ROTATE() \
    { \
        float rx = r->pitch * RT_PI / 180.0f; \
        float ry = r->yaw * RT_PI / 180.0f; \
        float rz = r->roll * RT_PI / 180.0f; \
        matrixRotZXY((float *)m, rx, ry, rz); \
    }
#define RT_RAND()((float)(unsigned int)newrnd() * 2.3283064e-10f)

float tanf(float x);
float anglediff(float a, float b);
int ilinkGetNumLocalPlayers(void);
void gunSetPlayerZoom(void *chr, int id);
void gunRemoteFire(Prop *p, RTLink *link, int, int, int, int);
int joyGetShockLeft(int player);
int joyGetShockRight(int player);
void joySetShock(int player, int left, int right);
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int, int);

/**
 * Runs one frame of a turret, automatic or player controlled.
 *
 * @behavior States: sweep, track and fire at a seen target, return to the sweep, wait for a user, turn the user into
 *     place and follow the user's aim. Then poses the model, adds recoil and fires.
 * @bug The sweep aim adds the X pivot offset, not the Y one, to the height of the prop.
 * @param p Turret prop.
 */
void remotePropTick(Prop *p) {
    float m[4][4];
    float dir[3];
    float offset[3];
    float dir2[3];
    float from[3];
    float from2[3];
    ObInstance *ob;
    RTRemote *r;
    ObPart *part;
    int mode;
    float *pivot;
    int fire = 0;
    int i;
    float dx, dy;

    ob = p->ob;
    r = (RTRemote *)p->door;
    ob->flags &= 0xfffc;
    if (r->state == 0 || !(p->flags10 & 1)) {
        for (i = 0; i < p->ob->model->mtxCount; i++) {
            sceVu0UnitMatrix(RT_MTX(i));
        }
        return;
    }
    r->link->timer += updateframesi;
    part = (ObPart *)ob->model - ob->model->numparts;
    if (p->id == 425) {
        mode = 3;
    } else if ((signed char)part->numpoints == 1) {
        mode = 2;
    } else {
        mode = 1;
    }
    pivot = (float *)remoteGetPivoteOffset(p);
    if (r->state == 1) {
        r->pitch += r->pitchVel * updateframesf;
        if (r->pitch < r->pitchMin) {
            r->pitch = r->pitchMin;
            r->pitchVel = -r->pitchVel;
        }
        if (r->pitch > r->pitchMax) {
            r->pitch = r->pitchMax;
            r->pitchVel = -r->pitchVel;
        }
        r->yaw += r->yawVel * updateframesf;
        if (r->yaw < r->yawMin) {
            r->yaw = r->yawMin;
            r->yawVel = -r->yawVel;
        }
        if (r->yaw > r->yawMax) {
            r->yaw = r->yawMax;
            r->yawVel = -r->yawVel;
        }
        r->roll += r->rollVel * updateframesf;
        if (r->roll < r->rollMin) {
            r->roll = r->rollMin;
            r->rollVel = -r->rollVel;
        }
        if (r->roll > r->rollMax) {
            r->roll = r->rollMax;
            r->rollVel = -r->rollVel;
        }
        r->pitchTarget = r->pitch;
        r->yawTarget = r->yaw;
        i = 0;
        offset[0] = pivot[0];
        offset[1] = pivot[1];
        offset[2] = pivot[2];
        matrixRotY(m, p->yaw * RT_PI / 180.0f);
        matrixVecRotAligned(m, offset);
        dy = p->pos[1] + offset[0] - r->origin[1];
        dx = dy / tanf(r->pitch * RT_PI / 180.0f);
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 1.0f;
        {
            float a = (r->yaw + p->yaw) * RT_PI / 180.0f;

            matrixRotY(m, a);
        }
        matrixVecRotAligned(m, dir);
        dir[0] *= dx;
        dir[1] *= dx;
        dir[2] *= dx;
        r->aim[0] = p->pos[0] + offset[0] + dir[0];
        r->aim[1] = r->origin[1];
        r->aim[2] = p->pos[2] + offset[2] + dir[2];
        if (lvnumplayers > 0) {
            do {
                Prop *pp = ((PropPlayer *)players)[i].prop;
                PropCharacter *chr = (PropCharacter *)pp->door;
                float dz;

                if (chr->flags & 0x20) {
                    goto next;
                }
                dx = r->aim[0] - pp->pos[0];
                dy = r->aim[1] - pp->pos[1];
                dz = r->aim[2] - pp->pos[2];
                if (dx * dx + dy * dy + dz * dz < r->range * r->range) {
                    if (r->team == 0 || r->team != chr->team) {
                        remoteGetPivotePos(p, from);
                        dir2[0] = pp->pos[0] - from[0];
                        dir2[1] = pp->pos[1] + 1.0f - from[1];
                        dir2[2] = pp->pos[2] - from[2];
                        if (!bgLineTest(r->room, from, dir2, 0, 0, 0, 0, -3, 0, 0)) {
                            r->timer = 0;
                            r->state = 2;
                            r->target = pp;
                        }
                    }
                }
            next:
                i++;
            } while (i < lvnumplayers);
        }
    } else if (r->state == 2) {
        Prop *t;
        float inv;
        float pitch;
        float yaw;
        int ok;
        double d;

        offset[0] = pivot[0];
        offset[1] = pivot[1];
        offset[2] = pivot[2];
        matrixRotY(m, p->yaw * RT_PI / 180.0f);
        matrixVecRotAligned(m, offset);
        t = r->target;
        dir[0] = t->pos[0] - (p->pos[0] + offset[0]);
        dir[1] = t->pos[1] + 1.0f - (p->pos[1] + offset[1]);
        dir[2] = t->pos[2] - (p->pos[2] + offset[2]);
        inv = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        dir[0] *= inv;
        dir[1] *= inv;
        dir[2] *= inv;
        matrixRotY(m, -(p->yaw * RT_PI / 180.0f));
        matrixVecRotAligned(m, dir);
        if ((signed char)part->numpoints == 1) {
            pitch = r->pitch;
            ok = 0;
        } else {
            pitch = -(atan2f(dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2])) * 180.0f / RT_PI);
            if (pitch < 0.0f) {
                pitch += 360.0f;
            }
            ok = 1;
        }
        yaw = atan2f(dir[0], dir[2]) * 180.0f / RT_PI;
        if (yaw < -90.0f) {
            yaw += 360.0f;
        }
        if (pitch > r->pitchMax) {
            pitch = r->pitchMax;
            ok = 0;
        }
        if (pitch < r->pitchMin) {
            pitch = r->pitchMin;
            ok = 0;
        }
        if (yaw > r->yawMax) {
            yaw = r->yawMax;
            ok = 0;
        }
        if (yaw < r->yawMin) {
            yaw = r->yawMin;
            ok = 0;
        }
        d = anglediff(yaw, r->yaw);
        if (d < 0.0) {
            d = -d;
        }
        if (d < 5.0) {
            if (r->pitch < pitch) {
                r->pitch += 4.0f;
                if (pitch < r->pitch) {
                    r->pitch = pitch;
                }
            } else {
                r->pitch -= 4.0f;
                if (r->pitch < pitch) {
                    r->pitch = pitch;
                }
            }
        }
        if (r->yaw < yaw) {
            r->yaw += 4.0f;
            if (yaw < r->yaw) {
                r->yaw = yaw;
            }
        } else {
            r->yaw -= 4.0f;
            if (r->yaw < yaw) {
                r->yaw = yaw;
            }
        }
        if (ok) {
            if (r->timer % RT_FIREMOD >= RT_FIREWIN) {
                ok = 0;
            }
            if (ok && yaw == r->yaw && pitch == r->pitch) {
                fire = 1;
            }
        }
        r->timer += updateframesi;
        if (r->timer >= RT_RECHECK) {
            PropCharacter *tc = (PropCharacter *)r->target->door;

            remoteGetPivotePos(p, from2);
            dir2[0] = r->target->pos[0] - from2[0];
            dir2[1] = r->target->pos[1] + 1.0f - from2[1];
            dir2[2] = r->target->pos[2] - from2[2];
            if ((tc->flags & 0x20) || bgLineTest(r->room, from2, dir2, 0, 0, 0, 0, -3, 0, 0)) {
                r->state = 3;
            } else {
                r->timer = 0;
            }
        }
    } else if (r->state == 3) {
        if (r->yawTarget == r->yaw) {
            if (r->pitchTarget > r->pitch) {
                r->pitch += 2.0f;
                if (r->pitchTarget < r->pitch) {
                    r->pitch = r->pitchTarget;
                }
            } else {
                r->pitch -= 2.0f;
                if (r->pitch < r->pitchTarget) {
                    r->pitch = r->pitchTarget;
                }
            }
        }
        if (r->yaw < r->yawTarget) {
            r->yaw += 2.0f;
            if (r->yawTarget < r->yaw) {
                r->yaw = r->yawTarget;
            }
        } else {
            r->yaw -= 2.0f;
            if (r->yaw < r->yawTarget) {
                r->yaw = r->yawTarget;
            }
        }
        if (r->pitch == r->pitchTarget && r->yaw == r->yawTarget) {
            r->state = 1;
        }
    } else if (r->state == 4) {
        for (i = 0; i < ilinkGetNumLocalPlayers(); i++) {
            PropCharacter *ci = (PropCharacter *)(((char *)chrinfo) + i * 4624);
            Prop *pp = ci->prop;
            PropPlayer *pl = RT_PLAYER(pp);
            int btn;
            float dx, dy, dz;

            if (!((RTFront *)front)->paused) {
                btn = joyNewBut(pl->joynum);
            } else {
                btn = 0;
            }
            if (!(btn & pl->actionButton) || pl->mode || updateframesi <= 0) {
                continue;
            }
            dx = pp->pos[0] - p->pos[0];
            dy = pp->pos[1] - p->pos[1];
            dz = pp->pos[2] - p->pos[2];
            if (dx * dx + dy * dy + dz * dz < 0.7225f) {
                float a;

                remoteGetPivotePos(p, dir2);
                soundStart(218, pl->position);
                r->state = 5;
                r->target = pp;
                pl->mode = 6;
                a = atan2f(dir2[0] - pl->position[0], dir2[2] - pl->position[2]) * 180.0f / RT_PI;
                ci->remote = p;
                r->useYaw = a;
                if (a < 0.0f) {
                    r->useYaw = a + 360.0f;
                }
                r->usePitch = -pl->turn[2];
                if (r->usePitch < -10.0f) {
                    r->usePitch = -10.0f;
                } else if (r->usePitch > 30.0f) {
                    r->usePitch = 30.0f;
                }
                if (ci->gun == ci->pendingGun) {
                    ci->pendingGun = ci->gun;
                }
                ci->gun = 0;
                gunSetPlayerZoom(pl, r->link->owner);
            }
        }
    } else if (r->state == 5) {
        Prop *pp = r->target;
        PropPlayer *pl = RT_PLAYER(pp);
        PropCharacter *chr = (PropCharacter *)pp->door;
        int btn;

        if (!((RTFront *)front)->paused) {
            btn = joyNewBut(pl->joynum);
        } else {
            btn = 0;
        }
        if (chr->remote == 0 || (chr->flags & 0x20)) {
            r->state = 4;
        } else if (btn & pl->actionButton) {
            chr->remote = 0;
            r->state = 4;
            pl->mode = 0;
            if (chr->pendingGun) {
                chr->gun = chr->pendingGun;
            }
            chr->pendingGun = 0;
        } else {
            int yawDone = 0;
            int pitchDone = 0;
            int inPos = 0;
            float step = updateframesf * 4.0f;
            float diff;

            diff = anglediff(r->useYaw, r->yaw + p->yaw);
            remoteGetStandPos(p, r->useYaw, dir2);
            if (pp->pos[0] == dir2[0] && pp->pos[1] == dir2[1] && pp->pos[2] == dir2[2]
                    && pl->turn[0] == r->useYaw && pl->turn[2] == -r->usePitch) {
                inPos = 1;
            }
            if ((diff >= 0.0f ? diff : -diff) < step) {
                yawDone = 1;
                r->yaw = r->useYaw - p->yaw;
            } else {
                r->yaw += diff < 0.0f ? step : -step;
            }
            diff = anglediff(r->usePitch, r->pitch);
            if ((diff >= 0.0f ? diff : -diff) < step) {
                pitchDone = 1;
                r->pitch = r->usePitch;
            } else {
                r->pitch += diff < 0.0f ? step : -step;
            }
            if (yawDone && pitchDone && inPos) {
                r->state = 6;
                pl->mode = 7;
            }
        }
    } else if (r->state == 6) {
        Prop *pp = r->target;
        PropCharacter *chr = (PropCharacter *)pp->door;
        PropPlayer *pl = RT_PLAYER(pp);
        int btn;

        if (!((RTFront *)front)->paused) {
            btn = joyNewBut(pl->joynum);
        } else {
            btn = 0;
        }
        if (chr->remote == 0 || (chr->flags & 0x20)) {
            r->state = 4;
        } else if (btn & pl->actionButton) {
            chr->remote = 0;
            r->state = 4;
            pl->mode = 0;
            if (chr->pendingGun) {
                chr->gun = chr->pendingGun;
            }
            chr->pendingGun = 0;
            soundStart(219, pl->position);
        } else {
            r->yaw = chr->aimYaw - p->yaw;
            r->pitch = -chr->aimPitch;
        }
        statsAdd(63, pl->joynum, updateframesf * (1.0f / RT_FPS));
    }
    for (i = 0; i < p->ob->model->mtxCount; i++) {
        sceVu0UnitMatrix(RT_MTX(i));
    }
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    sceVu0MulMatrix(RT_MTX(mode), RT_MTX(mode), m);
    RT_ROTATE();
    sceVu0MulMatrix(RT_MTX(mode), RT_MTX(mode), m);
    matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(RT_MTX(mode), RT_MTX(mode), m);
    if (p->id == 425) {
        float *q = pivot;
        int j;
        register float zero __asm__("$f23");
        float k17;

        for (j = 0; j < updateframesi; j++) {
            r->recoil[0] *= 0.75f;
            r->recoil[1] *= 0.75f;
            r->recoil[2] *= 0.8f;
            r->recoil[3] *= 0.771f;
        }
        if (r->recoil[3] > 0.1f && updateframesi && r->target) {
            PropPlayer *pl = RT_PLAYER(r->target);

            if (pl) {
                int k = pl->joynum;

                if ((((PscConfig *)((PropPlayer *)players)[k].prefs)->flags & 0x50) == 0x50) {
                    int left = joyGetShockLeft(k);

                    joySetShock(k, left, joyGetShockRight(k) + (int)(r->recoil[3] * 128.0f));
                }
            }
        }
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        zero = 0.0f;
        k17 = 0.17f;
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        RT_TRANSZ(r->recoil[2], );
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        RT_TRANSZ(r->recoil[1], );
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        RT_TRANSZ(r->recoil[0], );
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        RT_TRANSZ(r->recoil[0], * k17);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        RT_TRANSZ(r->recoil[1], * k17);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        pivot = (float *)part->points + 3;
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        {
            float z0_;
            register float r1_ __asm__("$f14") = RT_RAND();

            __asm__("mtc1 $0,%0" : "=f"(z0_) : "f"(r1_));
            matrixRotZXY((float *)m, zero, z0_, r1_ * 360.0f);
        }
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        matrixTrans(m, q[0], q[1], q[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -q[0], -q[1], -q[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        pivot = (float *)part->points + 6;
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixRotZXY((float *)m, 0.0f, 0.0f, RT_RAND() * 360.0f);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
    } else if (mode == 1) {
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        pivot = (float *)part->points;
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixRotZXY((float *)m, 0.0f, 0.0f, RT_RAND() * 360.0f * RT_PI / 180.0f);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
    }
    if (fire) {
        gunRemoteFire(p, r->link, 0, 0, 3, 0);
    }
}
#ifdef VERSION_EU
#define CHRTICK_FPS 50.0f
#else
#define CHRTICK_FPS 60.0f
#endif
#define CHRI(o) (*(int *)((char *)chr + (o)))
#define CHRF(o) (*(float *)((char *)chr + (o)))
#define OBI(o) (*(int *)((char *)ob + (o)))
#define PANIM (p->timer)
#define PPREV (p->previousTimer)
#define CHRRAND() ((float)(unsigned int)newrnd() * 2.3283064e-10f)

void obInstSetOverrideCol(void *ob, float alpha, int r, int g, int b);
int gunIsPunching(void *chr);
int gameGetRankTeam(int team);
void enemyTick(Prop *p);
void setAnim(Prop *p, int anim, float speed, float frame);

/**
 * Runs one frame of a character prop.
 *
 * @behavior Draws the flashing colour overlay, keeps play time statistics, runs enemyTick for computer controlled
 *     characters and picks the upper body animation from the firing and movement state.
 * @param p Character prop.
 * @note Quirk: reads the character record through fixed byte offsets.
 */
void chrPropTick(Prop *p) {
    char *chr = (char *)p->door;
    int rank;
    float r;

    if (CHRF(2900) > 0.0f) {
        CHRF(2900) -= updateframesf / CHRTICK_FPS;
    }
    if (CHRI(4520) == 0) {
        float level = CHRF(2900) / 2.5f;

        if (level > 1.0f) {
            level = 1.0f;
        }
        if (level > 0.0f) {
            float pulse = (g_SinTable[(int)((float)gameframe * 6.0f / CHRTICK_FPS * 325.94931f + 0.5f) & 2047]
                    + 1.0f) * 0.5f * 0.5f + 0.5f;
            float alpha = pulse * sqrtf(level);
            ChrTickTeam *t = *(ChrTickTeam **)(chr + 4516);

            if (t != 0) {
                int team = t->team;
                int r, g, b;

#ifndef VERSION_US_1_1
                if (team >= 0)
#endif
                {
                    switch (team) {
                    case 0:
                        r = 255;
                        g = 64;
                        b = 64;
                        break;
                    case 1:
                        r = 255;
                        g = 255;
                        b = 64;
                        break;
                    case 2:
                        r = 64;
                        g = 64;
                        b = 255;
                        break;
                    case 3:
                        r = 64;
                        g = 255;
                        b = 255;
                        break;
                    default:
                        r = 64;
                        g = 64;
                        b = 255;
                        break;
                    }
                    obInstSetOverrideCol(p->ob, alpha, r, g, b);
                }
            } else {
                ObInstance *ob = p->ob;

                obInstSetOverrideCol(ob, alpha, OBI(316), OBI(320), OBI(324));
            }
        } else {
            obInstSetOverrideCol(p->ob, 0.0f, 0, 0, 0);
        }
    }
    if (CHRI(260) != 0 || gunIsPunching(chr)) {
        statsAddGun(3, CHRI(0), CHRI(260), updateframesf * (1.0f / CHRTICK_FPS));
    }
    if (CHRI(484) != 0) {
        statsAdd(36, CHRI(0), updateframesf * (1.0f / CHRTICK_FPS));
    }
    rank = gameGetRankTeam(CHRI(24));
    if (rank == 0) {
        statsAdd(40, CHRI(0), updateframesf * (1.0f / CHRTICK_FPS));
    } else if (rank == lvnumplayers + numactivechars - 1) {
        statsAdd(41, CHRI(0), updateframesf * (1.0f / CHRTICK_FPS));
    }
    if (lvlevelnum == 102) {
        PANIM = 0;
        return;
    }
    if (CHRI(8) != 0) {
        enemyTick(p);
        return;
    }
    {
    int players = lvnumplayers;

    PPREV = PANIM;
    if (CHRI(0) < players) {
        if (CHRI(484) != 0) {
            if (CHRI(440) != 0) {
                int flags = chrTickGuns[CHRI(376)].flags;

                if (flags & 2) {
                    if ((flags & 4) || (CHRI(2708) & 0x10)) {
                        PANIM = 9;
                    } else {
                        PANIM = 7;
                    }
                } else if (CHRI(2708) & 0x10) {
                    PANIM = 8;
                } else {
                    PANIM = 7;
                }
            } else {
                PANIM = 7;
            }
        } else if (CHRI(332) != 0 && CHRI(440) != 0) {
            int flags = chrTickGuns[CHRI(376)].flags;

            if (flags & 2) {
                if ((flags & 4) || (CHRI(2708) & 0x10)) {
                    PANIM = 6;
                } else {
                    PANIM = 0;
                }
            } else if (CHRI(2708) & 0x10) {
                PANIM = 5;
            } else {
                PANIM = 0;
            }
        } else if (CHRI(332) != 0 || CHRI(440) != 0) {
            if (chrTickGuns[CHRI(376)].flags & 2) {
                if (CHRI(2708) & 0x10) {
                    PANIM = 4;
                } else {
                    PANIM = 3;
                }
            } else if (CHRI(2708) & 0x10) {
                PANIM = 2;
            } else {
                PANIM = 1;
            }
        } else {
            PANIM = 0;
        }
        if (p->ob->animBlock[3] == 1) {
            PANIM += 20;
        }
        return;
    }
    }
    if (PANIM >= 20) {
        PANIM -= 20;
    }
    if (CHRI(484) != 0) {
        if (CHRI(440) != 0) {
            int flags = chrTickGuns[CHRI(376)].flags;

            if (flags & 2) {
                if (CHRI(2708) & 0x10) {
                    if (PANIM != 8 && PANIM != 9) {
                        if (0.5f < CHRRAND()) {
                            PANIM = 8;
                        } else {
                            PANIM = 9;
                        }
                    }
                } else if (PANIM < 7) {
                    r = CHRRAND();

                    if (r < 0.33f) {
                        PANIM = 7;
                    } else if (r < 0.66f) {
                        PANIM = 8;
                    } else {
                        PANIM = 9;
                    }
                }
            } else if (CHRI(2708) & 0x10) {
                PANIM = 8;
            } else if (PANIM != 7 && PANIM != 8) {
                if (0.5f < CHRRAND()) {
                    PANIM = 7;
                } else {
                    PANIM = 8;
                }
            }
        } else {
            PANIM = 7;
        }
    } else if (CHRI(332) != 0 && CHRI(440) != 0) {
        int flags = chrTickGuns[CHRI(376)].flags;

        if (flags & 2) {
            if (CHRI(2708) & 0x10) {
                if (flags & 4) {
                    PANIM = 6;
                } else if (PANIM != 6 && PANIM != 9 && PANIM != 5) {
                    r = CHRRAND();

                    if (r < 0.33f) {
                        PANIM = 6;
                    } else if (r < 0.66f) {
                        PANIM = 9;
                    } else {
                        PANIM = 5;
                    }
                }
            } else if (flags & 4) {
                PANIM = 6;
            } else if (PANIM != 0 && PANIM != 1 && PANIM != 6 && PANIM != 9) {
                r = CHRRAND();

                if (r < 0.25f) {
                    PANIM = 0;
                } else if (r < 0.5f) {
                    PANIM = 1;
                } else if (r < 0.75f) {
                    PANIM = 6;
                } else {
                    PANIM = 9;
                }
            }
        } else if (CHRI(2708) & 0x10) {
            if (PANIM != 2 && PANIM != 5) {
                if (0.9f < CHRRAND()) {
                    PANIM = 2;
                } else {
                    PANIM = 5;
                }
            }
        } else if (PANIM >= 2) {
            if (0.5f < CHRRAND()) {
                PANIM = 0;
            } else {
                PANIM = 1;
            }
        }
    } else if (CHRI(332) != 0 || CHRI(440) != 0) {
        int flags = chrTickGuns[CHRI(376)].flags;

        if (flags & 2) {
            if (CHRI(2708) & 0x10) {
                if (flags & 4) {
                    PANIM = 4;
                } else if (PANIM != 2 && PANIM != 4) {
                    if (CHRI(2716) == 0x100000) {
                        PANIM = 4;
                    } else {
                        if (0.5f < CHRRAND()) {
                            PANIM = 2;
                        } else {
                            PANIM = 4;
                        }
                    }
                }
            } else if (flags & 4) {
                PANIM = 3;
            } else if (PANIM != 1 && PANIM != 3) {
                r = CHRRAND();

                if (r < 0.5f) {
                    PANIM = 1;
                } else {
                    PANIM = 3;
                }
            }
        } else if (CHRI(2708) & 0x10) {
            PANIM = 2;
        } else if (PANIM != 0 && PANIM != 1) {
            if (0.5f < CHRRAND()) {
                PANIM = 0;
            } else {
                PANIM = 1;
            }
        }
    } else {
        PANIM = 0;
    }
    {
        ObInstance *ob = p->ob;
        int *anims = p->ob->animBlock;

        if (anims != 0 && anims[3] == 1) {
            PANIM += 20;
        }
        if (PANIM != PPREV) {
            int n = p->ob->state.anim.number;

            if (n >= 3 && n < 443) {
                setAnim(p, (n - 3) % 11 + 3, 0.3f, p->ob->state.anim.animFrame);
            }
        }
    }
    enemyTick(p);
}

void matrixVecMul(float *matrix, float *vector);
void matrixTransRotY(float *matrix, float x, float y, float z, float angle);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
int *specialfxNew(int type, float *pos, float *a, float *b, int c, int d, int e);
void specialfxUpdatePos(int *fx, float *pos, float *a, float *b);
void specialfxFreePtr(void *fx);
void obInstSetOverrideCol(void *ob, float alpha, int r, int g, int b);

/**
 * Places the items that follow a character after its own tick.
 *
 * @behavior Positions the linked marker prop above the character and, for character state 2, runs the muzzle effect and
 *     glow of animation 553.
 * @param p Character prop.
 */
void chrPropTickAfter(Prop *p) {
    Prop *gun = p->gunData;
    PropCharacter *data;
    ObInstance *ob;

    if (gun != 0) {
        float offset[3] = {-0.05f, 0.0f, 0.17f};
        float matrix[4][4];
        float y;
        float height;

        if ((p->flags10 & 0x0f000000) && !(*(long long *)&p->flags10 & 0x80000180)) {
            matrixRotY(matrix, p->yawMin * 3.14159265f / 180.0f);
            matrixVecMul((float *)matrix, offset);
            gun = p->gunData;
            gun->pos[0] = p->pos[0] + offset[0];
            gun->pos[2] = p->pos[2] + offset[2];
            gun->yaw += updateframesf * 2.0f;
            ob = p->ob;
            height = ob->mtx[ob->skeleton->matrix][3][1];
            y = p->pos[1];
        } else {
            y = p->pos[1];
            height = y + 2.0f;
        }
        gun->flags10 &= ~1;
        gun->pos[1] = y + height + 0.4f;
        gun->flags10 |= p->flags10 & 1;
        gun->room = p->room;
    }
    data = PROP_CHR_DATA(p);
    if (data->kind == 2) {
        ob = p->ob;
        if (ob->state.anim.number == 553 && 0.0f <= ob->state.anim.frame && ob->state.anim.frame < 3.5f) {
            float first[4][4];
            float second[4][4];
            float base[4][4];
            float unused[8];
            int *fx;
            int type;

            if (*(long long *)&p->flags10 & 0x180) {
                return;
            }
            if (!(p->flags10 & 0x0f000000) || !(p->flags10 & 1)) {
                return;
            }
            matrixTransRotY((float *)base, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.14159265f / 180.0f);
            sceVu0MulMatrix((float *)first, (float *)base,
                    (float *)p->ob->mtx[p->ob->skeleton->muzzle]);
            sceVu0MulMatrix((float *)second, (float *)base,
                    (float *)p->ob->mtx[p->ob->skeleton->flash]);
            fx = data->fx;
            if (fx == 0) {
                {
                    int k = 11;
                    int r = newrnd();

                    if ((r & 1) == 0) {
                        k = 10;
                    }
                    data->fx = specialfxNew(k, p->pos, first[3], second[3], -1, -1, 0);
                }
                return;
            }
            type = *fx;
            if (p->ob->state.anim.frame >= 1.3f) {
                float level = g_SinTable[((int)((p->ob->state.anim.frame - 1.3f) / 2.2f
                        * 3.141592653589793 * 0.5 * 325.94931f + 0.5f) + 512) & 2047];

                if (type == 11) {
                    obInstSetOverrideCol(p->ob, level * 0.7f, 255, 220, 196);
                } else {
                    obInstSetOverrideCol(p->ob, level * 0.7f, 128, 128, 255);
                }
            }
            specialfxUpdatePos(data->fx, p->pos, first[3], second[3]);
            return;
        }
        if (data->fx != 0) {
            obInstSetOverrideCol(p->ob, 0.0f, 0, 0, 0);
            specialfxFreePtr(data->fx);
            data->fx = 0;
        }
    }
}
/**
 * Sets the visibility of a corpse.
 *
 * @behavior Visible while the prop is animated, hidden when bit 0x100 is set.
 * @param p Corpse prop.
 */
void corpsePropTick(Prop *p) {
    if (!(p->flags10 & 0x100)) {
        p->flags10 |= 1;
    } else {
        p->flags10 &= ~1;
    }
}
/**
 * Tick of gun props.
 *
 * @behavior Does nothing.
 */
void gunPropTick(void) {
}

DropPadProp *enemyGetPadProp(void);
void propDropBagOnDrop(void *chr, void *pad, Prop *p);

/**
 * Moves a dropped pickup toward its pad and settles it.
 *
 * @behavior Advances position and spin while the flight timer runs, then snaps to the landing target, starts the fade
 *     of a thrown weapon and delivers a bag that landed on a delivery pad.
 * @param p Pickup prop.
 */
void droppingPickupPropTick(Prop *p) {
    NewPickupData *data = (NewPickupData *)p->door;
    DropPadProp *padProp;
    int state;
    register int mode __asm__("$3");

    if (p->attached != 0 || p->attachUnk2 != 0 || data == 0) {
        return;
    }
    state = data->state;
    if (state != 2 || p->ob->mtx == 0) {
        return;
    }
    data->flightFrames -= updateframesi;
    if (data->flightFrames <= 0) {
        mode = data->type;
        if (mode == state) {
            soundStart(196, p->pos);
            if (curgameparms[18] != 7) {
                p->fading = 1;
#ifdef VERSION_EU
                p->fadeFrames = 600;
#else
                p->fadeFrames = 720;
#endif
            }
            p->pitch = 0;
            p->rollOffset = 90.0f;
            mode = data->type;
        } else if (mode == 1) {
            p->pitch = 0;
            p->rollOffset = 0;
        }
        p->pos[0] = data->target[0];
        data->state = 1;
        {
            register float restY __asm__("$f1") = data->target[1];

            p->pos[1] = restY;
        }
        data->lastPadnum = data->padnum;
        /* Keep the mode test's 1 in $2 below the state store so both share one load. */
        __asm__ volatile ("");
        p->pos[2] = data->target[2];
        {
            register int one __asm__("$2") = 1;

            if (mode != one) {
                return;
            }
        }
        padProp = enemyGetPadProp();
        if (padProp == 0) {
            return;
        }
        if (data->padnum >= 0) {
            ((PropLevelPad *)levelpads)[data->padnum].flags &= 0xfffeffff;
        }
        data->padnum = -1;
        propDropBagOnDrop(chrinfo + data->dropper * 4624, padProp->padptr, p);
        return;
    }
    p->pos[0] += p->fpos[0] * updateframesf;
    p->pos[1] += p->fpos[1] * updateframesf;
    p->pos[2] += p->fpos[2] * updateframesf;
    p->pitch += data->spin[0] * updateframesf;
    p->yaw += data->spin[1] * updateframesf;
    p->rollOffset += data->spin[2] * updateframesf;
}

#ifdef VERSION_US_1_1
#define DROP_ATTACH_OFFSET 548
#else
#define DROP_ATTACH_OFFSET 564
#endif

int lvIsValidGunCombo(int gun);
int findpadslinked2pad(int pad, int *list, int max);
int checkInFront(void *prop, float *pos, float angle);
Prop *propNewPickup(int id, int type, float height, int quantity, int flags,
        float x, float y, float z, float, float, float, float, int, int, int);

/**
 * Releases a held prop and sends it to a free pad nearby.
 *
 * @behavior When thrown, deletes the held prop and replaces it with a weapon pickup if ammunition remains; otherwise
 *     detaches it. Picks the nearest reachable pad and sets up the flight.
 * @param p Held prop.
 * @param chrArg Character record of the holder.
 * @param thrown Null for a forced drop, else points to the gun number used to look up the ammunition.
 */
void propDrop(Prop *p, PdChr *chrArg, int *thrown) {
    PdChr *chr = chrArg;
    int numVisible;
    Prop *parent = ((ObInstance *)p->attached)->definition;
    NewPickupData *data;
    float delta[3];
    int linked[20];
    int visible[20];
    int count;
    int i;
    float best;
    float yOffset;

    if (!(parent->flags10 & 0x80) && (parent->flags10 & 0x0f000000)) {
        p->pos[0] = parent->pos[0] + *(float *)((unsigned char *)p + DROP_ATTACH_OFFSET);
        p->pos[1] = parent->pos[1] + *(float *)((unsigned char *)p + DROP_ATTACH_OFFSET + 4);
        p->pos[2] = parent->pos[2] + *(float *)((unsigned char *)p + DROP_ATTACH_OFFSET + 8);
    }
    if (thrown != 0) {
        Prop *pickup = 0;

        if ((unsigned int)(chr->gun - 1) < 32) {
            lvIsValidGunCombo(chr->gun);
            if ((unsigned int)(chr->gun - 1) < 32 && lvIsValidGunCombo(chr->gun)) {
                int id = *thrown;

                switch (id) {
                case 14:
                case 15:
                case 16:
                case 18:
                case 25:
                    break;
                default: {
                    int off = id * 400;
                    register char *table __asm__("$3") = (char *)guns;
                    int type;
                    int ammo;

                    __asm__("addu %0,%0,%1" : "+r" (table) : "r" (off));
                    type = ((PdGun *)table)->ammoType;
                    {
                        char *slot;

                        __asm__("sll %0,%1,2\n\taddu %0,%2,%0" : "=&r" (slot) : "r" (type), "r" (chr));
                        ammo = *(int *)(slot + 620);
                    }

                    if (ammo > 0) {
                        pickup = propNewPickup(p->id, 2, 0.0f, chr->gun, 0, p->pos[0], p->pos[1], p->pos[2],
                                0.0f, 0.0f, 0.0f, 0.15f, type, ammo, 1);
                    }
                    break;
                }
                }
            }
        }
        propDelete(p);
        p = pickup;
    } else {
        p->pitch = 0;
        p->attachUnk1 = -1;
        p->yaw = 0;
        p->rollOffset = 0;
        p->attached = 0;
        p->attachUnk2 = 0;
    }
    if (p == 0) {
        return;
    }
    p->mode = 2;
    p->flags10 &= ~0x80;
    p->flags10 &= ~0x40000000;
    data = (NewPickupData *)p->door;
    numVisible = 0;
    i = 0;
    p->ob->flags = 0;
    obInstSetAnim(p->ob, 0, 0.0f);
    data->state = 2;
    data->dropper = chr->number;
    data->padnum = -1;
    best = 10000.0f;
    count = findpadslinked2pad(chr->curpad, linked, 19);
    linked[count] = chr->curpad;
    count++;
    for (; i < count; i++) {
        PropLevelPad *pad = &((PropLevelPad *)levelpads)[linked[i]];

        if (pad->pos[1] - p->pos[1] <= 0.2f && checkInFront(chr->prop, pad->pos, 0.0f)) {
            visible[numVisible++] = linked[i];
        }
    }
    for (i = 0; i < numVisible; i++) {
        PropLevelPad *pad = &((PropLevelPad *)levelpads)[visible[i]];

        {
        float dx = pad->pos[0] - p->pos[0];
        float dy = pad->pos[1] - p->pos[1];
        float dz = pad->pos[2] - p->pos[2];
        float dist = dx * dx + dy * dy + dz * dz;

        if (dist < best && dist < 14.0f && !(pad->flags & 0x10000)) {
            data->padnum = visible[i];
            best = dist;
        }
        }
    }
    if (data->padnum == -1) {
        data->padnum = chr->curpad;
        best = 10000.0f;
        for (i = 0; i < count; i++) {
            PropLevelPad *pad = &((PropLevelPad *)levelpads)[linked[i]];
            float dx = pad->pos[0] - p->pos[0];
            float dy = pad->pos[1] - p->pos[1];
            float dz = pad->pos[2] - p->pos[2];
            float dist = dx * dx + dy * dy + dz * dz;

            if (dist < best) {
                data->padnum = linked[i];
                best = dist;
            }
        }
    }
    if (thrown == 0) {
        p->flags10 |= 3;
        if (data->padnum != data->anchorPadnum) {
            p->flags10 |= 0x40;
        } else {
            p->flags10 &= ~0x40;
        }
        data->lastPadnum = data->padnum;
    }
    ((PropLevelPad *)levelpads)[data->padnum].flags |= 0x10000;
    {
        PropLevelPad *pad = &((PropLevelPad *)levelpads)[data->padnum];

        data->target[0] = pad->pos[0];
        data->target[1] = pad->pos[1] + data->yOffset;
        data->target[2] = pad->pos[2];
    }
    delta[0] = data->target[0] - p->pos[0];
    delta[1] = data->target[1] - p->pos[1];
    delta[2] = data->target[2] - p->pos[2];
    if (thrown) {
        data->flightFrames = 20;
    } else {
        data->flightFrames = 10;
    }
    p->fpos[0] = delta[0] / (float)data->flightFrames;
    p->fpos[2] = delta[2] / (float)data->flightFrames;
    p->fpos[1] = delta[1] / (float)data->flightFrames;
    data->spin[0] = p->fpos[0] * 50.0f;
    data->spin[1] = p->fpos[1] * 50.0f;
    data->spin[2] = p->fpos[2] * 50.0f;
}
/**
 * Detaches a prop from its holder.
 *
 * @behavior Clears the attachment fields and the keep rooms bit and resets every part matrix to identity.
 * @param p Prop.
 */
void propUnattach(Prop *p) {
    p->attachUnk1 = -1;
    p->flags10 &= ~0x40000000;
    p->attached = 0;
    p->attachUnk2 = 0;
    if (p->ob != 0 && p->ob->mtx != 0) {
        int i;
        for (i = 0; i < p->ob->model->mtxCount; i++) {
            sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
        }
    }
}

char *memdbAlloc(int size);
void animUpdate(void *ob);
void pickupPropTick(Prop *p);
void headPropTick(Prop *p);
void doorPropTick(Prop *p);
void chrPropTick(Prop *p);
void specialPropTick(Prop *p);
void carPropTick(Prop *p);
void remotePropTick(Prop *p);
void waterPropTick(Prop *p);
void corpsePropTick(Prop *p);
void droppingPickupPropTick(Prop *p);
void gunPropTick(void);
void matrixRotY(float matrix[4][4], float angle);

/**
 * Prepares and ticks every live prop before the rest of the frame.
 *
 * @behavior Allocates the frame matrix and light buffers, clears override pointers, then runs the tick of each prop
 *     kind, rebuilds walls and floors of moved props and updates each bounds centre.
 */
void propTickBefore(void) {
    int i;

    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        int size;

        if ((int)p->flags10 < 0) {
            continue;
        }
        size = p->ob->model->mtxCount;
        if (size == 0) {
            ObInstance *ob = p->ob;

            ob->mtx = 0;
            ob->view[0] = 0;
            ob->view[1] = 0;
            ob->view[2] = 0;
            ob->view[3] = 0;
        } else {
            size <<= 6;
            size += 15;
            size &= 0xfffffff0U;
            p->ob->mtx = (AnimMtx *)memdbAlloc(size);
            p->ob->view[0] = (AnimMtx *)memdbAlloc(size);
            p->ob->view[1] = (AnimMtx *)memdbAlloc(size);
            p->ob->view[2] = (AnimMtx *)memdbAlloc(size);
            p->ob->view[3] = (AnimMtx *)memdbAlloc(size);
            p->flags10 &= ~0x100;
        }
        if (p->ob->model->lightCount != 0) {
            int lightSize = p->ob->model->mtxCount;

            if (lightSize == 0 || !(p->flags10 & 0xf000000)) {
                lightSize = 64;
            } else {
                lightSize <<= 6;
                lightSize += 15;
                lightSize &= 0xfffffff0U;
            }
            p->ob->light[0] = memdbAlloc(lightSize);
            p->ob->light[1] = memdbAlloc(64);
        }
        if (p->ob->overridePtrs != 0) {
            nullOverridePointers(p);
        }
    }
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        void *ob = p->ob;
        float matrix[4][4];
        float centre[3];
        float yaw;
        int type;

        if (!(p->flags10 & 0x80000100)) {
            if (p->attached == 0) {
                switch (p->type) {
                case 64:
                    droppingPickupPropTick(p);
                    break;
                case 2048:
                    headPropTick(p);
                    break;
                }
            }
            if (!(p->flags10 & 0x80000100)) {
                if (p->attached == 0 && p->type == 64 && (p->flags10 & 2)) {
                    if (*(int *)p->door == 16 && !(p->flags10 & 0x100) && gameframe >= 6) {
                        p->flags10 |= 1;
                    }
                    if (p->flags10 & 1) {
                        pickupPropTick(p);
                    }
                }
                if (!(p->flags10 & 0x80000100) && p->attached == 0) {
                    animUpdate(ob);
                    type = p->type;
                    if (type == 64) goto ticked;
                    if (type >= 65) goto high;
                    if (type == 4) goto door;
                    if (type < 5) goto ticked;
                    if (type == 16) goto gun;
                    if (type >= 17) goto ticked;
                    if (type == 8) goto chr;
                    goto ticked;
high:
                    if (type == 512) goto remote;
                    if (type >= 513) goto higher;
                    if (type == 128) goto special;
                    if (type == 256) goto car;
                    goto ticked;
higher:
                    if (type == 2048) goto ticked;
                    if (type >= 2049) goto highest;
                    if (type == 1024) goto water;
                    goto ticked;
highest:
                    if (type != 4096) goto ticked;
                    corpsePropTick(p);
                    goto ticked;
car:
                    carPropTick(p);
                    goto ticked;
special:
                    specialPropTick(p);
                    goto ticked;
door:
                    doorPropTick(p);
                    goto ticked;
chr:
                    chrPropTick(p);
                    goto ticked;
gun:
                    ((void (*)(Prop *))gunPropTick)(p);
                    goto ticked;
remote:
                    remotePropTick(p);
                    goto ticked;
water:
                    waterPropTick(p);
ticked:
                    p->flags = 0;
                    if (p->pos[0] == p->previousPos[0] && p->pos[1] == p->previousPos[1]
                        && p->pos[2] == p->previousPos[2] && (yaw = p->yaw) == p->previousYaw) {
                        goto rotate;
                    }
                    propCalculateWalls(p, 1);
                    propCalculateFloors(p, 1);
                    yaw = p->yaw;
                    p->flags = 0;
                    goto rotate;
                }
            }
        }
        yaw = p->yaw;
rotate:
        {
            register float angle = 3.1415927f;
            float half = 180.0f;

            angle = yaw * angle;
            matrixRotY(matrix, angle / half);
        }
        centre[0] = s_PropCentrePos[p->id][0];
        centre[1] = s_PropCentrePos[p->id][1];
        centre[2] = s_PropCentrePos[p->id][2];
        matrixVecMulAligned((float *)matrix, centre);
        p->boundsCenter[0] = centre[0];
        p->boundsCenter[1] = centre[1];
        p->boundsCenter[2] = centre[2];
    }
}
void propAttachUpdate(Prop *p);
void headPropTick(Prop *p);
void chrPropTickAfter(Prop *p);
void obInstLightUpdate(ObInstance *ob);

/**
 * Refreshes the lighting of a lit prop.
 *
 * @behavior Relights when a viewport shows it, it is animated and the player updates lights; otherwise zeroes the light
 *     values.
 * @param p Prop.
 * @param attached Not read.
 */
static __inline__ void propUpdateObjectLighting(Prop *p, int attached) {
    ObInstance *ob = p->ob;
    if (ob->model->lightCount != 0) {
        int updated = 0;
        unsigned int flags = ob->definition->flags10;

        if ((flags & 0xf000000) && !(flags & 0x100) && currentplayer->viewMatrix) {
            obInstLightUpdate(ob);
            updated = 1;
        }
        if (!updated) {
            ((volatile ObInstance *)p->ob)->light[1] = 0;
            ((volatile ObInstance *)p->ob)->light[0] = 0;
        }
    }
}

/**
 * Finishes every live prop after the frame logic.
 *
 * @behavior Handles free standing props first, then attached ones: per tick handler, lighting and propUpdate. Attached
 *     props also follow their holder, and detach when their event bit 4 is set.
 */
void propTickAfter(void) {
    int i;

    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];

        if (!(p->flags10 & 0x80000100) && p->attached == 0) {
            if (p->handlers[5].fn != 0) {
                ((void (*)(Prop *, void *))p->handlers[5].fn)(p, p->handlers[5].data);
            }
            propUpdateObjectLighting(p, 0);
            propUpdate(p);
            if (p->type == 8) {
                chrPropTickAfter(p);
            }
        }
    }
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];

        if (!(p->flags10 & 0x80000100) && p->attached != 0) {
            propAttachUpdate(p);
            if (p->type == 2048) {
                headPropTick(p);
            }
            if (p->handlers[5].fn != 0) {
                ((void (*)(Prop *, void *))p->handlers[5].fn)(p, p->handlers[5].data);
            }
            propUpdateObjectLighting(p, 1);
            propUpdate(p);
            if (p->flags & 4) {
                propUnattach(p);
            }
        }
    }
}
int joyNewBut(int joy);

/**
 * Lets the current player use a nearby prop.
 *
 * @behavior When the action button is pressed, raises the activated bit of every usable prop within 2.5 and calls its
 *     use handler.
 */
void propTickPlayer(void) {
    int i;
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if ((*(const unsigned long long *)&p->flags10 & 0x80000004ULL) == 4) {
            if (joyNewBut(currentplayer->joynum) & currentplayer->actionButton) {
                float dx = currentplayer->position[0] - p->pos[0];
                float dy = currentplayer->position[1] - p->pos[1];
                float dz = currentplayer->position[2] - p->pos[2];
                if (dx * dx + dy * dy + dz * dz < 6.25f) {
                    PropHandler *handler = &p->handlers[2];
                    p->flags |= 1;
                    if (handler->fn != 0) {
                        ((void (*)(Prop *, void *))handler->fn)(p, handler->data);
                    }
                }
            }
        }
    }
}
/**
 * Sorts the props into per room draw lists.
 *
 * @behavior Keeps up to 100 props per room and leaves out room props when viewbg is 0.
 * @hazard Room 213 passes the bound of 214 although p_roomprops has 213 rows and only 213 counts are cleared here.
 * @hazard US 1.1 has no room bound check.
 */
void propGfxRoomPreproc(void) {
    int i;
    for (i = 212; i >= 0; i--) {
        p_numroomprops[i] = 0;
    }
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if (viewbg == 0 && p->type == 2) {
            continue;
        }
        if (p_numroomprops[p->room] < 100
#ifndef VERSION_US_1_1
            && (unsigned int)p->room < 214
#endif
        ) {
            p_roomprops[p->room][p_numroomprops[p->room]++] = p;
        }
    }
}

void dlSetClip(int x0, int y0, int x1, int y1);
void obInstGfx(ObInstance *ob, int renderPass);

/**
 * Draws the props of a room.
 *
 * @behavior Draws each visible live prop of the room list, setting the window clip first for id 310.
 * @param room Room index.
 * @param renderPass Render pass handed to obInstGfx.
 */
void propGfxRoom(int room, int renderPass) {
    int i;
    for (i = 0; i < p_numroomprops[room]; i++) {
        Prop *p = p_roomprops[room][i];
        if ((*(const unsigned long long *)&p->flags10 & 0x80000001ULL) == 1) {
            if (p->id == 310) {
                dlSetClip(window.x0, window.y0, window.x1, window.y1);
            }
            obInstGfx(p->ob, renderPass);
        }
    }
}

void sceVu0CopyMatrix(void *m0, void *m1);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void matrixTrans(void *m, float x, float y, float z);
void matrixRotZXY(float *matrix, float x, float y, float z);
void matrixTransRotZXY(float *matrix, float x, float y, float z, float rx, float ry, float rz);

#define ATTACH_POS(p) ((p)->heldPos)
#define ATT(p) ((ObInstance *)(p)->attached)
#define OWNER(p) (ATT(p)->definition)

/**
 * Moves an attached prop with its holder.
 *
 * @behavior Copies the holder matrix it grips, adds the grip offset for its kind and takes the holder pose and room. A
 *     hidden or unseen holder leaves it 0.75 above the holder. Some weapons also spin a barrel.
 * @hazard The grip matrix stays uninitialised for unlisted kinds and for kinds 16 and 32 without grip bit 1 or 2.
 * @param p Prop.
 */
void propAttachUpdate(Prop *p) {
    float tmp[4][4];
    float unused[4][4];
    float spin[4][4];
    int i;

    if ((OWNER(p)->flags10 & 0x80) || !(OWNER(p)->flags10 & 0x0f000000) || ATT(p)->mtx == 0) {
        for (i = 0; i < p->ob->model->mtxCount; i++) {
            sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
        }
        p->pos[0] = OWNER(p)->pos[0];
        p->room = OWNER(p)->room;
        p->pos[1] = OWNER(p)->pos[1] + 0.75f;
        p->pos[2] = OWNER(p)->pos[2];
        ATTACH_POS(p)[0] = p->pos[0];
        ATTACH_POS(p)[1] = p->pos[1];
        ATTACH_POS(p)[2] = p->pos[2];
        return;
    }
    sceVu0CopyMatrix(p->ob->mtx, (float *)ATT(p)->mtx + p->attachUnk1 * 16);
    switch (p->type) {
    case 16:
    case 32:
        if (p->attachUnk2 & 1) {
            matrixTransRotZXY((float *)tmp, 0.115f, -0.0431f, 0.00251f, 3.1415927f, -1.5707964f, 0.0f);
        } else if (p->attachUnk2 & 2) {
            matrixTransRotZXY((float *)tmp, 0.115f, -0.0431f, -0.00251f, 3.1415927f, -1.5707964f, 0.0f);
        }
        break;
    case 64:
        matrixTransRotZXY((float *)tmp, 0.148f, -0.02415f, -0.026f, 1.5707964f, -1.2913691f, 0.0f);
        break;
    case 1:
    case 2048:
        sceVu0UnitMatrix((float *)tmp);
        break;
    }
    sceVu0MulMatrix(p->ob->mtx, p->ob->mtx, tmp);
    p->pos[0] = OWNER(p)->pos[0];
    p->pos[1] = OWNER(p)->pos[1];
    p->pos[2] = OWNER(p)->pos[2];
    p->pitch = OWNER(p)->pitch;
    p->yaw = OWNER(p)->yaw;
    p->rollOffset = OWNER(p)->rollOffset;
    for (i = 1; i < p->ob->model->mtxCount; i++) {
        sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
    }
    {
        float *m = (float *)p->ob->mtx;

        ATTACH_POS(p)[0] = m[12];
        ATTACH_POS(p)[1] = m[13];
        ATTACH_POS(p)[2] = m[14];
        if (p->type == 32 && (unsigned int)(p->id - 374) >= 5 && p->id != 385) {
            PropObModel *model = p->ob->model;
            ObPart *part = (ObPart *)((char *)model - model->numparts * 80);

            if ((signed char)part->numpoints > 0 && model->numparts >= 2) {
                float *pivot = (float *)part->points;
                float *bone = m + 16;

                matrixTrans(spin, pivot[0], pivot[1], pivot[2]);
                sceVu0MulMatrix(bone, bone, spin);
                matrixRotZXY((float *)spin, 0.0f, 0.0f,
                        (float)(unsigned int)newrnd() * 2.3283064e-10f * 360.0f * 3.1415927f / 180.0f);
                sceVu0MulMatrix(bone, bone, spin);
                matrixTrans(spin, -pivot[0], -pivot[1], -pivot[2]);
                sceVu0MulMatrix(bone, bone, spin);
            }
        }
    }
    p->room = ((ObInstance *)p->attached)->definition->room;
}
/**
 * Attaches a prop to a holder.
 *
 * @behavior Makes the prop non collidable, keeps its rooms, switches to attached matrix mode and takes the holder room.
 * @hazard Neither parent nor its owner is checked for null.
 * @param p Prop.
 * @param parent Object instance of the holder, typed as Prop.
 * @param param2 Holder matrix number to follow.
 * @param param3 Grip bits, 1 or 2.
 */
void propSetAttached(Prop *p, Prop *parent, int param2, int param3) {
    p->flags10 = (p->flags10 & ~0x20) | 0x40000000;
    p->mode = 3;
    p->attachUnk1 = param2;
    p->attachUnk2 = param3;
    p->attached = parent;
    p->room = ((Prop *)parent->instanceOwner)->room;
}
/**
 * Puts a prop into the rolled matrix mode.
 *
 * @behavior Stores the roll value, clears the roll angle, stores the position in fpos and cuts the model to one matrix.
 * @hazard Sets the matrix count of the model, which props of the same id share.
 * @param p Prop.
 * @param ob Not read.
 * @param pos Position to store.
 * @param roll Roll value to store.
 * @param yaw Not read.
 */
void propSetMtxRoll(Prop *p, ObInstance *ob, const float pos[3], float roll, float yaw) {
    p->roll = roll;
    p->rollAngle = 0.0f;
    p->fpos[0] = pos[0];
    p->mode = 4;
    p->ob->model->mtxCount = 1;
    p->fpos[1] = pos[1];
    p->fpos[2] = pos[2];
}
/**
 * Finds the next prop of a kind after a given one, wrapping around the table.
 *
 * @behavior Type -1 matches any kind but room props. The search stops on returning to the start prop.
 * @param p Start prop, or 0.
 * @param type Kind bit, or -1.
 * @return The next match, or 0.
 * @note Quirk: from 0 the search starts at the second slot and reaches the first after wrapping.
 */
Prop *propGetNext(Prop *p, int type) {
    int wraps = 0;
    Prop *end = &levelprops[num_props - 1];
    Prop *cur = p ? p : levelprops;
    cur++;
    if (cur > end) {
        cur = levelprops;
        wraps = 1;
    }
    while (wraps < 4) {
        if (cur == p) {
            return 0;
        }
        if (cur->type == type || (type == -1 && cur->type != 2)) {
            return cur;
        }
        cur++;
        if (cur > end) {
            cur = levelprops;
            wraps++;
        }
    }
    return 0;
}

/**
 * Finds the first prop of a prop id.
 *
 * @behavior Scans the table in order, including freed slots.
 * @param id Prop id.
 * @return The prop, or 0.
 */
Prop *propGetNum(int id) {
    int n = num_props;
    Prop *p = levelprops;
    while (n > 0 && p->id != id) {
        p++;
        n--;
    }
    return n ? p : 0;
}

float sqrtf(float x);
int obInstLineTest(ObInstance *ob, float *start, float *dir, int mode, float *pos, float *normal);
int chrLineTestChr(Prop *p, float *start, float *dir, float *end, int mode, float *pos, float *normal, int flags);
void obConfirmLastHitInst(void);
void chrConfirmLastHitPart(void);

/**
 * Finds the nearest prop hit by a line in one room.
 *
 * @behavior Tests the room prop, then every collidable prop of both collision lists in the room, using the character
 *     test for characters. Confirms the hit part of each new nearest hit.
 * @param room Room.
 * @param start Start point.
 * @param dir Direction and length.
 * @param mode 0 limits hits to the length of dir, else the far constant.
 * @param outPos Receives the hit point, or 0.
 * @param outNormal Receives the hit normal, or 0.
 * @param mask Kind bits to skip; the lists always also skip 0x70.
 * @param flags Bit 4 skips characters with bit 0x20 at record offset 2708.
 * @return The prop hit, or 0.
 */
Prop *propLineTestRoom(int room, float *start, float *dir, int mode, float *outPos, float *outNormal, int mask,
                       int flags) {
    float hitPos[3];
    float hitNormal[3];
    float unit[3];
    float end[3];
    float pos[3];
    float normal[3];
    float delta[3];
    float delta2[3];
    Prop *hit = 0;
    float best;
    float scale;
    int pass;

    memset(hitPos, 0, 12);
    memset(hitNormal, 0, 12);
    unit[0] = dir[0];
    unit[1] = dir[1];
    unit[2] = dir[2];
    end[0] = start[0] + dir[0];
    end[1] = start[1] + dir[1];
    end[2] = start[2] + dir[2];
    best = propLineFarStart();
    scale = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    unit[0] *= scale;
    unit[1] *= scale;
    unit[2] *= scale;
    if (mode == 0) {
        best = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    }
    {
        Prop *p = roomprops[room];

        if ((p->flags10 & 0x20) && !(p->type & mask)) {
            if (obInstLineTest(p->ob, start, dir, mode, pos, normal)) {
                float dist;

                delta[0] = pos[0] - start[0];
                delta[1] = pos[1] - start[1];
                delta[2] = pos[2] - start[2];
                dist = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
                if (dist < best) {
                    obConfirmLastHitInst();
                    best = dist;
                    hitPos[0] = pos[0];
                    hitPos[1] = pos[1];
                    hitPos[2] = pos[2];
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitNormal[2] = normal[2];
                    hit = p;
                }
            }
        }
    }
    mask |= 0x70;
    for (pass = 0; pass < 2; pass++) {
        Prop **list;
        int count;
        int j;

        if (pass == 0) {
            count = s_NumPropsDoCollisionsCanNotPush;
            list = s_PropsDoCollisionsCanNotPush;
        } else {
            count = s_NumPropsDoCollisionsCanPush;
            list = s_PropsDoCollisionsCanPush;
        }
        for (j = 0; j < count; j++) {
            Prop *p = list[j];
            Prop *candidate;
            int inRoom;
            int t;
            long type;

            if (p == 0) {
                continue;
            }
            t = p->type;
            type = t;
            if (t == 256 || t == 4) {
                int k;

                inRoom = 0;
                for (k = 0; k < p->numRooms; k++) {
                    if (p->rooms[k] == room) {
                        inRoom = 1;
                        break;
                    }
                }
            } else {
                inRoom = p->room == room;
            }
            if (!(p->flags10 & 0x20) || !inRoom || (type & mask)) {
                continue;
            }
            candidate = 0;
            if (t == 8) {
                if ((flags & 4) && (PROP_CHR_DATA(p)->flags & 0x20)) {
                } else if (!(p->flags10 & 0x80)) {
                    if (chrLineTestChr(p, start, unit, end, mode, pos, normal, flags)) {
                        candidate = p;
                    }
                }
            } else if (obInstLineTest(p->ob, start, dir, mode, pos, normal)) {
                candidate = p;
            }
            if (candidate) {
                float dist;

                delta2[0] = pos[0] - start[0];
                delta2[1] = pos[1] - start[1];
                delta2[2] = pos[2] - start[2];
                dist = delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2];
                if (dist < best) {
                    if (candidate->type == 8) {
                        chrConfirmLastHitPart();
                    } else {
                        obConfirmLastHitInst();
                    }
                    best = dist;
                    hitPos[0] = pos[0];
                    hitPos[1] = pos[1];
                    hitPos[2] = pos[2];
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitNormal[2] = normal[2];
                    hit = candidate;
                }
            }
        }
    }
    if (hit) {
        if (outPos) {
            outPos[0] = hitPos[0];
            outPos[1] = hitPos[1];
            outPos[2] = hitPos[2];
        }
        if (outNormal) {
            outNormal[0] = hitNormal[0];
            outNormal[1] = hitNormal[1];
            outNormal[2] = hitNormal[2];
        }
    }
    return hit;
}

float sqrtf(float x);
int moveTest(int, float *from, float *to, float height, float radius, int, int, int);
int moveTestWall(int *walls, int, float *box, float *pos, float radius, float height, float *dir, float *frac,
                 float *normal, float *out, float *hitNormal);

/**
 * Multiplies two wall terms.
 *
 * @behavior Takes them as arguments to fix their evaluation order.
 * @param a Left factor.
 * @param b Right factor.
 * @return The product.
 */
static __inline__ float propWallProduct(float a, float b) {
    return a * b;
}

/**
 * Tests a moving circle against the walls of one prop.
 *
 * @behavior For pushable props, a circle already inside is pushed out through the nearest wall when that spot is free.
 *     Other props go through moveTestWall.
 * @hazard normal may be null only for props that are not pushable.
 * @param param0 Character number handed to moveTest.
 * @param p Prop.
 * @param box Bounds of the mover.
 * @param pos Position, may be moved.
 * @param radius Radius.
 * @param height Height.
 * @param dir Move.
 * @param normal Receives the hit normal.
 * @param out Receives the radius found, a tenth of it after a push.
 * @return Fraction of the move allowed, from 0 to 1.
 */
float moveTestPropWalls(int param0, Prop *p, float *box, float *pos, float radius, float height, float *dir,
                        float *normal, float *out) {
    float wallNormal[2];
    float v[3];
    float delta[2];
    float hitNormal[2];
    float frac;
    int front = 0;
    int behind = 0;
    PropWallData *w;
    int i;

    *out = radius;
    if (propDoCollisionsCanPush(p->id)) {
        for (i = 0; (w = ((PropWallData **)p->wallList)[i]) != 0; i++) {
            int a, b;

            if (!(w->v[1] < pos[1] + height)) {
                continue;
            }
            if (!(pos[1] < w->v[3] - 0.0001f)) {
                continue;
            }
            a = w->v[2] >= pos[2];
            b = w->v[6] >= pos[2];
            if (a == b) {
                continue;
            }
            {
                register float dz = w->v[6] - pos[2];
                float dx;

                dz = propWallProduct(w->v[0] - w->v[4], dz);
                dx = w->v[4] - pos[0];
                if ((dx * (w->v[2] - w->v[6]) <= dz) != b) {
                    continue;
                }
                if ((w->v[6] - w->v[2]) * dx + dz > 0.0f) {
                    front++;
                } else {
                    behind++;
                }
            }
        }
    }
    if (behind < front) {
        float best = propWallFar[0];

        for (i = 0; (w = ((PropWallData **)p->wallList)[i]) != 0; i++) {
            float len, dist;

            if (!(w->v[1] < pos[1] + height)) {
                continue;
            }
            if (!(pos[1] < w->v[3])) {
                continue;
            }
            v[0] = w->v[6] - w->v[2];
            v[1] = w->v[0] - w->v[4];
            len = sqrtf(v[0] * v[0] + v[1] * v[1]);
            v[0] /= len;
            v[1] /= len;
            delta[0] = w->v[0] - pos[0];
            delta[1] = w->v[2] - pos[2];
            dist = v[0] * delta[0] + v[1] * delta[1];
            if (dist > 0.0f && dist < best) {
                wallNormal[0] = v[0];
                best = dist;
                wallNormal[1] = v[1];
            }
        }
        if (best < propWallFar[0]) {
            register float n1 = wallNormal[1];
            float push = best + 0.02f;
            float len;
            register float x = pos[0];
            register float y = pos[1];
            register float n0 = wallNormal[0];

            v[0] = x + push * n0;
            v[2] = pos[2] + push * n1;
            p->flags10 &= ~0x20;
            v[1] = y;
            i = moveTest(param0, pos, v, height, radius, 0, 0, 0);
            p->flags10 |= 0x20;
            if (!(i & 2)) {
                pos[0] = v[0];
                pos[1] = v[1];
                pos[2] = v[2];
                normal[0] = pos[0] - p->pos[0];
                normal[1] = pos[2] - p->pos[2];
                len = sqrtf(normal[0] * normal[0] + normal[1] * normal[1]);
                normal[0] /= len;
                normal[1] /= len;
                *out = radius * 0.1f;
                return 0.0f;
            }
        }
        return 1.0f;
    }
    frac = 1.0f;
    moveTestWall(p->wallList, 0, box, pos, radius, height, dir, &frac, wallNormal, out, hitNormal);
    if (normal) {
        if (frac < 1.0f) {
            normal[0] = wallNormal[0];
            normal[1] = wallNormal[1];
        } else {
            normal[0] = hitNormal[0];
            normal[1] = hitNormal[1];
        }
    }
    return frac;
}
float hittestMoveCircleToCircle(float x, float y, float radius, float dx, float dy, float otherX, float otherY,
                                float otherRadius, float *normal);
float moveTestPropWalls(int, Prop *p, float *box, float *pos, float radius, float height, float *dir,
                        float *normal, float *out);

/**
 * Tests a character move against the props of a room.
 *
 * @behavior Checks characters as circles, prop id 425 by its pivot and others by their walls, keeping the smallest move
 *     fraction and the nearest obstacle radius. The character's linked prop is ignored.
 * @hazard The normals are copied out uninitialised when nothing sets them.
 * @param chrnum Character number.
 * @param room Room.
 * @param box Bounds of the mover.
 * @param pos Position.
 * @param radius Radius.
 * @param height Height.
 * @param dir Move in X and Z.
 * @param outFrac Receives the fraction, or 0.
 * @param outNormal Receives the hit normal, or 0.
 * @param outRadius Receives the nearest radius, or 0.
 * @param outRadiusNormal Receives the normal toward the nearest obstacle, or 0.
 * @param canPush Nonzero tests the pushable list, else the fixed one.
 * @return Character number of the character hit, or -1 for another prop or no hit.
 */
int propMoveTestRoom(int chrnum, int room, float *box, float *pos, float radius, float height, float *dir,
                     float *outFrac, float *outNormal, float *outRadius, float *outRadiusNormal, int canPush) {
    float hitNormal[2];
    float radiusNormal[2];
    float normal[2];
    float pivot[3];
    float wallRadius;
    float best = 1.0f;
    float near = radius;
    int hitId = -1;
    Prop **list;
    unsigned int savedFlags = 0;
    Prop *self = *(Prop **)(chrinfo + chrnum * 4624 + 3020);
    int count;
    int j;

    if (canPush) {
        count = s_NumPropsDoCollisionsCanPush;
        list = s_PropsDoCollisionsCanPush;
    } else {
        count = s_NumPropsDoCollisionsCanNotPush;
        list = s_PropsDoCollisionsCanNotPush;
    }
    {
        Prop *other = *(Prop **)(chrinfo + chrnum * 4624 + 4532);

        if (other) {
            savedFlags = other->flags10;
            other->flags10 = savedFlags & ~0x20;
        }
    }
    for (j = 0; j < count; j++) {
        Prop *p = list[j];
        int inRoom;
        int type;
        register int t __asm__("$8");

        if (p == 0) {
            continue;
        }
        t = p->type;
        type = t;
        if (t == 256 || t == 4) {
            int k;

            inRoom = 0;
            for (k = 0; k < p->numRooms; k++) {
                if (p->rooms[k] == room) {
                    inRoom = 1;
                    break;
                }
            }
        } else {
            inRoom = p->room == room;
        }
        if (!(p->flags10 & 0x20) || !inRoom) {
            continue;
        }
        if (type == 8) {
            float scale;
            float dx, dz, distance;

            if (!(box[4] > p->pos[1])) {
                continue;
            }
            if (!(box[1] < p->pos[1] + height)) {
                continue;
            }
            if (self == p) {
                continue;
            }
            if (self->handlerFlags != 0 || p->handlerFlags != 0) {
                scale = 1.0f;
            } else {
                scale = 0.5f;
            }
            dx = pos[0] - p->pos[0];
            dz = pos[2] - p->pos[2];
            distance = (dx * dx + dz * dz) / (scale * scale);
            if (distance < (near + radius) * (near + radius)) {
                distance = sqrtf(distance);
                near = distance - radius;
                if (!(distance > 0.0f)) {
                    goto random;
                }
                if (dx != 0.0f) {
                    goto unit;
                }
                if (dz == 0.0f) {
                    goto random;
                }
unit:
                __asm__ volatile("");
                radiusNormal[0] = dx / distance;
                radiusNormal[1] = dz / distance;
                goto normalDone;
random:
                {
                    float x, z, inverse;

                    x = (float)(unsigned int)newrnd() * 2.3283064e-10f * 2.0f - 1.0f;
                    radiusNormal[0] = x;
                    z = (float)(unsigned int)newrnd() * 2.3283064e-10f * 2.0f - 1.0f;
                    inverse = 1.0f / (radiusNormal[0] * radiusNormal[0] + z * z);
                    radiusNormal[0] = radiusNormal[0] * inverse;
                    radiusNormal[1] = z * inverse;
                }
normalDone:
                ;
            }
            if (dir[0] == 0.0f && dir[1] == 0.0f) {
                continue;
            }
            {
                float r = radius * scale;
                float frac = hittestMoveCircleToCircle(pos[0], pos[2], r, dir[0], dir[1], p->pos[0], p->pos[2], r,
                                                       normal);

                if (frac < best) {
                    best = frac;
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitId = *(int *)p->door;
                }
            }
        } else if (p->id == 425) {
            float pivotRadius;
            float dx, dz, distance;

            if (!(box[4] > p->pos[1])) {
                continue;
            }
            if (!(box[1] < p->pos[1] + 1.4f)) {
                continue;
            }
            remoteGetPivotePos(p, pivot);
            pivotRadius = 0.22f;
            dx = pivot[0] - pos[0];
            dz = pivot[2] - pos[2];
            distance = dx * dx + dz * dz;
            if (distance < (near + pivotRadius) * (near + pivotRadius)) {
                distance = sqrtf(distance);
                near = distance - pivotRadius;
                if (distance > 0.0f) {
                    radiusNormal[0] = dx / distance;
                    radiusNormal[1] = dz / distance;
                } else {
                    radiusNormal[1] = 0.0f;
                    radiusNormal[0] = 0.0f;
                }
            }
            if (dir[0] == 0.0f && dir[1] == 0.0f) {
                continue;
            }
            {
                float frac = hittestMoveCircleToCircle(pos[0], pos[2], radius, dir[0], dir[1], pivot[0], pivot[2],
                                                       0.22f, normal);

                if (frac < best) {
                    best = frac;
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitId = -1;
                }
            }
        } else {
            if (t == 4) {
                propCalculateWalls(p, 1);
            }
            if (p->wallList) {
                float frac = moveTestPropWalls(chrnum, p, box, pos, radius, height, dir, normal, &wallRadius);

                if (wallRadius < near) {
                    near = wallRadius;
                    radiusNormal[0] = normal[0];
                    radiusNormal[1] = normal[1];
                }
                if (frac < best) {
                    best = frac;
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitId = -1;
                }
            }
        }
    }
    {
        Prop *other = *(Prop **)(chrinfo + chrnum * 4624 + 4532);

        if (other) {
            other->flags10 = savedFlags;
        }
    }
    if (outFrac) {
        *outFrac = best;
    }
    if (outNormal) {
        outNormal[0] = hitNormal[0];
        outNormal[1] = hitNormal[1];
    }
    if (outRadius) {
        *outRadius = near;
    }
    if (outRadiusNormal) {
        outRadiusNormal[0] = radiusNormal[0];
        outRadiusNormal[1] = radiusNormal[1];
    }
    return hitId;
}

float moveFindFloorHeight(int floors, int numFloors, float *position, int *flags);

/**
 * Finds the highest prop floor under a position.
 *
 * @behavior Searches collidable props of the room, and every car, on both collision lists.
 * @param room Room.
 * @param position Position.
 * @param flags Receives the floor flags, or 0.
 * @param floorProp Receives the prop of that floor, or 0.
 * @return Floor height, or the noPropFloor value when none is found.
 */
float propFindFloorHeightRoom(int room, float *position, int *flags, void **floorProp) {
    float highest = propNoFloorHeight();
    int bestFlags = 0;
    Prop *bestProp = 0;
    int currentFlags;
    int group;

    for (group = 0; group < 2; group++) {
        Prop **props;
        int count;
        int i;

        if (group == 0) {
            props = s_PropsDoCollisionsCanNotPush;
            count = s_NumPropsDoCollisionsCanNotPush;
        } else {
            props = s_PropsDoCollisionsCanPush;
            count = s_NumPropsDoCollisionsCanPush;
        }
        for (i = 0; i < count; i++) {
            Prop *p = props[i];
            if (p != 0 && (p->flags10 & 0x20) && (p->room == room || p->type == 256)
                    && p->floorList != 0) {
                float height = moveFindFloorHeight(p->floorList, 0, position, &currentFlags);
                if (height > highest) {
                    highest = height;
                    bestFlags = currentFlags;
                    bestProp = p;
                }
            }
        }
    }
    if (flags != 0) {
        *flags = bestFlags;
    }
    if (floorProp != 0) {
        *floorProp = bestProp;
    }
    return highest;
}
int bgPortalCrossed(float *start, float *direction, int room, int previous, int flags);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
void bgGlassSwipeTestRoom(int room, Prop *p, const float *origin, const float *a, const float *b);
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int, int);

/**
 * Traces a swipe from a prop and breaks the glass it crosses.
 *
 * @behavior Walks portals from the prop room, runs the glass test in every room of the swipe bounds, then line tests
 *     from pos to b with the prop itself excluded.
 * @hazard When the prop room is 0 the line test room stays 0.
 * @param p Prop.
 * @param pos First point of the swipe.
 * @param a Second point, used for the bounds and glass test.
 * @param b End point.
 * @param hitPos Receives the hit position, or 0.
 * @param hitNormal Receives the hit normal, or 0.
 * @return Nonzero on a line hit.
 */
int propSwipeTest(Prop *p, float *pos, float *a, float *b, float *hitPos, float *hitNormal) {
    float bb[2][3];
    int rooms[24];
    float hit[3];
    float normal[3];
    float delta[3];
    float start[3];
    float direction[3];
    int room = p->room;
    int previous = 0;
    int newRoom = 0;
    int count;
    int result;
    int i;
    unsigned char *source = PROP_SOURCE(p);

    if (source != 0) {
        start[0] = *(float *)(source + 152);
        start[1] = *(float *)(source + 156);
        start[2] = *(float *)(source + 160);
    } else {
        unsigned char *chr = (unsigned char *)p->door;

        start[0] = *(float *)(chr + 2808);
        start[1] = *(float *)(chr + 2812);
        start[2] = *(float *)(chr + 2816);
    }
    direction[0] = pos[0] - start[0];
    direction[1] = pos[1] - start[1];
    direction[2] = pos[2] - start[2];
    while (room != previous) {
        newRoom = bgPortalCrossed(start, direction, room, previous, 0);
        previous = room;
        room = newRoom;
    }
    for (i = 0; i < 3; i++) {
        if (pos[i] < a[i] && pos[i] < b[i]) {
            bb[0][i] = pos[i];
        } else if (a[i] < b[i]) {
            bb[0][i] = a[i];
        } else {
            bb[0][i] = b[i];
        }
        if (pos[i] > a[i] && pos[i] > b[i]) {
            bb[1][i] = pos[i];
        } else if (a[i] > b[i]) {
            bb[1][i] = a[i];
        } else {
            bb[1][i] = b[i];
        }
    }
    count = bgFloorBBIntersectionXZ(bb[0], rooms, 20);
    for (i = 0; i < count; i++) {
        bgGlassSwipeTestRoom(rooms[i], p, pos, a, b);
    }
    delta[0] = b[0] - pos[0];
    delta[1] = b[1] - pos[1];
    delta[2] = b[2] - pos[2];
    p->flags10 &= ~0x20;
    result = bgLineTest(newRoom, pos, delta, 0, hit, normal, 0, 0, 0, 0);
    p->flags10 |= 0x20;
    if (result) {
        if (hitPos) {
            hitPos[0] = hit[0];
            hitPos[1] = hit[1];
            hitPos[2] = hit[2];
        }
        if (hitNormal) {
            hitNormal[0] = normal[0];
            hitNormal[1] = normal[1];
            hitNormal[2] = normal[2];
        }
    }
    return result;
}
#define PD_I(b, o) (*(int *)((char *)(b) + (o)))
#define PD_F(b, o) (*(float *)((char *)(b) + (o)))
#define PD_S(b, o) (*(short *)((char *)(b) + (o)))
#define PD_P(b, o) (*(char **)((char *)(b) + (o)))
#define PD_CHR(p) PD_P(p, 352)
#define PD_PLAYER(p) PD_P(p, 356)



PdChallengeSetup *challengeGetSetup(void);
void statsAddChar(int stat, int character, int other, float value);
float statsGetStat(int stat, int character);
void statsKillMade(char *attacker, char *victim);
void statsBodyPartHit(char *attacker, char *victim, int part);
void animHitReact(Prop *p);
int chrGetLastHitPart(void);
int bulletTypeExplosive(int type);
int teamGetScore(int team);
void playerDie(char *player, Prop *source, int type, int hitType, const float *hitDir, int hitResult, int flags);
void enemyDie(Prop *p, Prop *source, int type, int hitType, const float *hitDir, int hitResult, int flags);
void enemyInformHit(Prop *p, Prop *source);
void hudShowScore(int player, int value);
void hudMessage(int player, const char *message);
char *vafmt(const char *format, ...);
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
Prop *headPropNew(Prop *source, float *velocity);

/**
 * Applies damage to a prop and reacts to it.
 *
 * @behavior Characters get handicaps, body part multipliers, armour, statistics, sounds, HUD effects and death or hit
 *     handling. Other props add to their damage total and call their damage handler.
 * @hazard pos is read without a null check when the source is a character.
 * @param p Prop.
 * @param damage Damage.
 * @param source Prop that caused it, or 0.
 * @param pos Hit position.
 * @param type Bullet or damage kind, or -1; 1 to 7 look up the body part hit.
 * @param hitType Hit type passed on.
 * @param hitDir Hit direction, or 0.
 * @param extra 0, or the address of a record read at offset 156.
 * @param flags Bit 2 damages even without the damageable flag and ignores the flashing protection.
 * @note Quirk: pins registers with inline asm to match the original code.
 */
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int type,
                int hitType, const float *hitDir, int extra, int flags) {
    float original = damage;
    char *player;
    char *chr;
    char *attacker;
    int part;
    int hitResult;
    float mult;
    float vec[3];
    int frame;

    if (updateframesi == 0) {
        return;
    }
    if (p != 0 && p->type == 8 && PD_S(PD_CHR(p), 4) == 31 && PD_I(PD_CHR(p), 2716) == 0x2000000
        && PD_I(PD_CHR(p), 2728) == 0) {
        return;
    }
    if (source != 0 && source->type == 8) {
        char *sc = PD_CHR(source);

        PD_F(sc, 2932) = pos[0];
        PD_F(sc, 2936) = pos[1];
        PD_F(sc, 2940) = pos[2];
        if (type >= 0) {
            PD_I(sc, 2944) = type;
        }
    }
    if (!(p->flags10 & 0x10) && !(flags & 2)) {
        return;
    }
    if (p->type == 8) {
        mult = 1.0f;
        attacker = 0;
        player = PD_PLAYER(p);
        chr = PD_CHR(p);
        if (source != 0 && source->type == 8) {
            attacker = PD_CHR(source);
        }
        if ((curgameparms[20] & 0x20) && curgameparms[18] != 6) {
            damage *= ((PdChallengeMod *)challengeGetSetup()->chrset)[PD_I(chr, 0)].victim;
            if (attacker != 0) {
                damage *= ((PdChallengeMod *)challengeGetSetup()->chrset)[PD_I(attacker, 0)].attacker;
            }
        }
        if (attacker != 0 && (extra != 0 || type == 1)) {
            if (type == 1) {
                statsAdd(14, PD_I(attacker, 0), 1.0f);
                statsAdd(28, PD_I(chr, 0), 1.0f);
            } else {
                statsAddGun(2, PD_I(attacker, 0), PD_I(attacker, 260), 1.0f);
                statsAddChar(3, PD_I(chr, 0), PD_I(attacker, 0), 1.0f);
                if (statsGetStat(9, PD_I(attacker, 0)) < statsGetStat(8, PD_I(attacker, 0))) {
                    statsAdd(9, PD_I(attacker, 0), 1.0f);
                }
                statsAddChar(2, PD_I(attacker, 0), PD_I(chr, 0), 1.0f);
            }
            if (extra != 0 && PD_I(extra, 156) != 0) {
                statsAdd(61, PD_I(attacker, 0), 1.0f);
            }
        }
        statsAdd(26, PD_I(chr, 0), 1.0f);
        if (PD_F(chr, 2900) > 0.0f && (unsigned int)(curgameparms[18] - 6) >= 2 && !(flags & 2)) {
            soundStart(217, p->pos);
            return;
        }
        if (player != 0 && PD_I(player, 296) != 4) {
            PD_P(chr, 256) = (char *)source;
        }
        if (type < 8) {
            animHitReact(p);
        }
        hitResult = 0;
        if ((unsigned int)(type - 1) < 7) {
            part = ((int *)PD_P(PD_P(p->ob, 92), 32))[chrGetLastHitPart()];
            if ((curgameparms[20] & 0x20) && curgameparms[17] == 1 && source != 0
                && PD_PLAYER(source) != 0 && player == 0 && PD_I(PD_CHR(p), 8) == 1
                && attacker != 0 && PD_I(attacker, 260) == 0) {
                if (part == 2 || part == 3 || part == 7 || part == 0) {
                    part = 11;
                }
            }
            if ((unsigned int)(part - 1) < 17) {
                switch (part) {
                case 0:
                case 1:
                case 2:
                    hitResult = 1;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    mult = 0.4f;
                    hitResult = 3;
                    break;
                case 7:
                case 8:
                case 9:
                case 10:
                    mult = 0.4f;
                    hitResult = 4;
                    break;
                case 11: {
                    Prop *head = 0;

                    hitResult = 2;
                    if (hitDir == 0) {
                        hitDir = bd;
                    }
                    mult = 5.0f;
                    if (source != 0 && PD_PLAYER(source) != 0 && player == 0) {
                        head = headPropNew(p, (float *)hitDir);
                    }
                    if (head != 0) {
                        if (PD_I(PD_CHR(p), 8) == 1) {
                            PD_F(p, 520) = 0.0f;
                            if (attacker != 0) {
                                statsKillMade(attacker, PD_CHR(p));
                                if (curgameparms[18] == 6 && source != 0 && source->type == 8) {
                                    PD_I(PD_CHR(source), 248) += 10;
                                }
                            }
                        }
                        if (attacker != 0) {
                            statsAdd(23, PD_I(attacker, 0), 1.0f);
                            if (PD_I(attacker, 260) == 0) {
                                statsAdd(24, PD_I(attacker, 0), 1.0f);
                            }
                        }
                        statsAdd(29, PD_I(chr, 0), 1.0f);
                        if (attacker != 0 && PD_I(attacker, 260) == 0) {
                            statsAdd(30, PD_I(chr, 0), 1.0f);
                        }
                    }
                    break;
                }
                case 12:
                case 13:
                case 14:
                    mult = 0.4f;
                    hitResult = 5;
                    break;
                case 15:
                case 16:
                case 17:
                    mult = 0.4f;
                    hitResult = 6;
                    break;
                }
                if (extra != 0 && attacker != 0 && type != 1) {
                    statsBodyPartHit(attacker, chr, part);
                }
            }
        }
        if (PD_F(p, 520) <= 0.0f && PD_I(PD_CHR(p), 8) != 1) {
            if (extra != 0 && attacker != 0 && PD_I(attacker, 260) != 0) {
                statsAdd(12, PD_I(attacker, 0), 1.0f);
            }
            return;
        }
        if (player != 0 && (curgameparms[20] & 0x10000) && hitResult != 2 && !bulletTypeExplosive(type)) {
            damage *= handicapmods[PD_I(PD_P(player, 24), 92)];
        }
        if (invincible && player != 0) {
            damage = 0.0f;
        }
        if (curgameparms[18] == 7) {
            float scale = 1.0f;
            float level = 1.0f;
            float health = 1.0f;

            if (player != 0) {
                if (curgameparms[19] == 0) {
                    level = 0.4f;
                }
                if (curgameparms[19] == 1) {
                    level = 0.6f;
                }
                if (curgameparms[19] == 2) {
                    level = 0.9f;
                }
                health = PD_F(p, 520) / 5.0f;
                __asm__ volatile ("");
                if (curgameparms[19] == 0 && health < 0.04f) {
                    health = 0.04f;
                }
                if (curgameparms[19] == 1 && health < 0.06f) {
                    health = 0.06f;
                }
                if (curgameparms[19] == 2 && health < 0.08f) {
                    health = 0.08f;
                }
                if (source != 0 && PD_PLAYER(source) == 0) {
                    float dist;

                    vec[0] = source->pos[0] - p->pos[0];
                    vec[1] = source->pos[1] - p->pos[1];
                    vec[2] = source->pos[2] - p->pos[2];
                    dist = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
                    if (dist < 100.0f) {
                        scale += (100.0f - dist) * 2.0f / (level * 100.0f);
                    }
                }
            }
            if (player == 0 && source != 0 && PD_PLAYER(source) != 0) {
                if (curgameparms[19] == 0) {
                    level = 5.0f;
                }
                if (curgameparms[19] == 1) {
                    level = 3.0f;
                }
                if (curgameparms[19] == 2) {
                    level = 1.75f;
                }
            }
            damage *= level * health * scale;
        }
        damage *= mult;
        if (player != 0 && curgameparms[18] == 7) {
            float cap = 1.0f;
            if (curgameparms[19] == 0) {
                cap = 0.1f;
            }
            if (curgameparms[19] == 1) {
                cap = 0.2f;
            }
            if (curgameparms[19] == 2) {
                cap = 0.4f;
            }
            if (cap < damage) {
                damage = cap;
            }
        }
        if (attacker != 0 && attacker != chr && (curgameparms[20] & 1)
            && PD_I(attacker, 24) == PD_I(chr, 24)) {
            if (!(curgameparms[20] & 8)) {
                damage = 0.0f;
            }
            statsAdd(25, PD_I(attacker, 0), 1.0f);
            statsAdd(31, PD_I(chr, 0), 1.0f);
        }
        if (PD_F(chr, 12) > 0.0f) {
            float armor = PD_F(chr, 12);
            float take = damage;

            if (armor < damage) {
                take = armor;
            }
            PD_F(chr, 12) = armor - take;
            damage -= take;
        }
        if (damage > 0.0f && source != 0 && source->type == 8 && (curgameparms[20] & 4)) {
            damage = PD_F(p, 520);
        }
        if (curgameparms[18] == 4 && p == escort[0]) {
            damage *= 0.1f;
        }
        PD_F(p, 520) -= damage;
        if (PD_I(PD_CHR(p), 8) == 1 && curgameparms[18] == 7 && curgameparms[19] == 0) {
            PD_F(p, 520) = 0.0f;
        }
        if (PD_F(p, 520) < 0.0f) {
            PD_F(p, 520) = 0.0f;
        }
        if (player != 0) {
            PdHud *hud = hudparms;

#ifdef VERSION_EU
            hud[PD_I(player, 0)].flash += (int)(damage * 500.0f);
            if (hud[PD_I(player, 0)].flash > 500) {
                hud[PD_I(player, 0)].flash = 500;
            }
#else
            hud[PD_I(player, 0)].flash += (int)(damage * 600.0f);
            if (hud[PD_I(player, 0)].flash > 600) {
                hud[PD_I(player, 0)].flash = 600;
            }
#endif
            if (type == -1) {
                PD_F(player, 1776) = original < 0.25f ? original * 4.0f : 1.0f;
                PD_F(player, 1780) = 0.7f;
            } else if (bulletTypeExplosive(type)) {
                PD_F(player, 1776) = original * 5.0f;
                PD_F(player, 1780) = 0.95f;
            } else {
                PD_F(player, 1776) = dualshockbulletdamage[type][0];
                PD_F(player, 1780) = dualshockbulletdamage[type][1];
            }
        }
        if (type == 1) {
            soundStart(207 + (newrnd() & 3), (float *)pos);
        }
        if (PD_F(p, 520) > 0.0f) {
#ifdef VERSION_EU
            if (gameframe - lastreactionframenum > 50) {
#else
            if (gameframe - lastreactionframenum > 60) {
#endif
                short *sounds;
                int n;

                sounds = (short *)chrs[PD_S(chr, 4)].sounds;
                lastreactionframenum = gameframe;
                for (n = 0; sounds[n] != 0 && n < 18; n++) {
                }
                if (n > 0) {
                    {
                        short *soundPtr = sounds + (unsigned int)newrnd() % n;

                        soundDelayStartEx(*soundPtr, (float *)pos, 20, 0);
                    }
                }
            }
        } else {
            short *sounds;
            int n;

            sounds = (short *)chrs[PD_S(chr, 4)].sounds;
            lastreactionframenum = gameframe;
            n = 0;
            if (sounds[18] != 0) {
                short *death = sounds + 18;

                __asm__("" : "+r" (n));
                n++;
                while (1) {
                    int off = n * 2;

                    __asm__("" : "+r" (off));
                    if (*(short *)((char *)death + off) == 0) {
                        break;
                    }
                    if (n >= 6) {
                        break;
                    }
                    n++;
                }
            }
            if (n > 0) {
                {
                    short *soundPtr = sounds + (unsigned int)newrnd() % n;

                    soundDelayStartEx(soundPtr[18], (float *)pos, 20, 0);
                }
            }
        }
        if (PD_F(p, 520) == 0.0f) {
            if (source != 0 && source->type == 8) {
                char *sc = PD_CHR(source);
                char *scorer;

                {
                    unsigned short *k = (unsigned short *)(sc + 32);

                    {
                    unsigned short *kp = k + PD_I(chr, 0);

                    (*kp)++;
                }
                }
                scorer = PD_PLAYER(source);
                if (scorer != 0) {
                    if (curgameparms[18] == 3) {
#ifdef VERSION_EU
                        hudShowScore(PD_I(scorer, 0), 164);
#else
                        hudShowScore(PD_I(scorer, 0), 184);
#endif
                        scorer = PD_PLAYER(source);
                    }
                    if (scorer != 0 && (PD_I(scorer, 20) & 2)) {
                        statsAdd(68, source->id, 1.0f);
                    }
                }
                if (curgameparms[18] == 3 && (curgameparms[20] & 0x8000)
                    && teamGetScore(PD_I(sc, 24)) == curgameparms[23] - 1) {
                    char *message;
                    int i;

                    if (curgameparms[20] & 1) {
#ifdef VERSION_US_1_1
                        message = vafmt("%s Team\nis going for the last kill!", propDamageTeams[PD_I(sc, 24)].name);
#else
                        message = vafmt("%s %s\n%s", languages[cur_language][propDamageTeams[PD_I(sc, 24)].text],
                                languages[cur_language][1153], languages[cur_language][1154]);
#endif
                    } else {
#ifdef VERSION_US_1_1
                        message = vafmt("%s\nis going for the last kill!", PD_P(sc, 16));
#else
                        message = vafmt(propDamageLastKillFormat, PD_P(sc, 16), languages[cur_language][1155]);
#endif
                    }
                    for (i = 0; i < lvnumplayers; i++) {
                        hudMessage(i, message);
                    }
                    soundStart(200, 0);
                }
            }
            if (source == 0 || source->type != 8) {
                register unsigned short *k = (unsigned short *)(chr + 32);

                {
                    unsigned short *kp = k + PD_I(chr, 0);

                    (*kp)++;
                }
            }
            if (player != 0) {
                playerDie(player, source, type, hitType, hitDir, hitResult, flags);
                return;
            }
            enemyDie(p, source, type, hitType, hitDir, hitResult, flags);
            return;
        }
        if (PD_I(chr, 0) < lvnumplayers) {
            return;
        }
        if (source == 0) {
            return;
        }
        if (PD_I(PD_CHR(p), 8) == 1 && PD_F(p, 520) < 0.4f) {
            enemyDie(p, source, type, hitType, hitDir, hitResult, flags);
            return;
        }
        enemyInformHit(p, source);
        return;
    }
    {
        PropHandler *h = &p->handlers[3];

        if ((unsigned int)(p->id - 201) < 2) {
            PD_F(p, 532) += damage * 0.055f;
        } else {
            PD_F(p, 532) += damage;
        }
        if (h->damage != 0) {
            ((void (*)(Prop *, Prop *, const float *, float, int, int, const float *))h->damage)(
                p, source, pos, damage, type, hitType, hitDir);
        }
    }
}
/**
 * Model file of the pickup position marker.
 * @behavior Passed to the preloader when the level loads and looked up again when the marker is first drawn.
 */
const char pickupPositionTexture[56] = "host0:textures/misc/fade_circle_64x64.qpm";

/**
 * Kills a character prop.
 *
 * @behavior Clears the damage state and applies a large damage with flag 2. Other kinds are ignored.
 * @param p Prop.
 */
void propKill(Prop *p) {
    if (p->type == 8) {
        ((PropCharacter *)p->door)->health = 0;
        propDamage(p, propKillDamage[0], 0, p->pos, -1, 0, 0, 0, 2);
    }
}
/**
 * Tells whether a pointer is a slot of the prop table.
 *
 * @behavior Compares it with each used slot.
 * @param p Pointer to test.
 * @return 1 if it is one, else 0.
 */
int propInPropList(Prop *p) {
    int i;
    for (i = 0; i < num_props; i++) {
        if (&levelprops[i] == p) {
            return 1;
        }
    }
    return 0;
}

int padNumFromExtref(int extref);
Prop *propNewPickup(int id, int type, float height, int quantity, int flags,
        float x, float y, float z, float, float, float, float, int, int, int);

/**
 * Creates a pickup on the pad with an external reference.
 *
 * @behavior Creates it at the pad position and records the pad as both current and home pad.
 * @hazard Neither the pad lookup nor a 0 from propNewPickup is checked.
 * @param id Prop id.
 * @param type Pickup type.
 * @param quantity Weapon number or count.
 * @param flags Team or ammunition type.
 * @param extref Pad reference number.
 * @param param5 Ammunition type given.
 * @param param6 Ammunition count given.
 * @param param7 Nonzero for a temporary pickup.
 * @param height Health or armour amount.
 * @param fparam1 Pitch.
 * @param fparam2 Yaw.
 * @param fparam3 Roll.
 * @param fparam4 Height offset.
 * @return The pickup prop.
 */
Prop *propNewPickupOnPadExtref(int id, int type, int quantity, int flags, int extref,
        int param5, int param6, int param7, float height, float fparam1, float fparam2, float fparam3, float fparam4) {
    int padIndex = padNumFromExtref(extref);
    unsigned int offset = padIndex * sizeof(PickupPad);
    PickupPad *pad = (PickupPad *)(offset + (unsigned int)levelpads);
    Prop *p = propNewPickup(id, type, height, quantity, flags,
            pad->pos[0], pad->pos[1], pad->pos[2], fparam1, fparam2, fparam3, fparam4, param5, param6, param7);
    int *pickup = (int *)p->door;

    pickup[9] = padIndex;
    pickup[10] = padIndex;
    return p;
}
/**
 * Queues the pickup marker texture for preloading.
 *
 * @behavior Passes its name to preloadAddTexName.
 */
void pickupposPreload(void) {
    preloadAddTexName(pickupPositionTexture, 0);
}

/**
 * Empties the pickup marker list.
 *
 * @behavior Zeroes the count and looks up the marker texture number.
 * @hazard The texture lookup result is not checked.
 */
void pickupposRestart(void) {
    Preload *texture = preloadGetTexName(pickupPositionTexture);
    num_pickuppos = 0;
    pickuppos_texnum = texture->loaded;
}
/**
 * Resets the pickup markers for a level.
 *
 * @behavior Calls pickupposRestart.
 */
void pickupposReset(void) {
    pickupposRestart();
}

/**
 * Adds a ground marker quad under a pickup.
 *
 * @behavior Stores four corners 0.7 to each side and 0.1 above the point, with texture coordinates and colour.
 * @param pos Pickup position.
 * @return Index of the new marker, or 99 when the list of 100 is full.
 */
int pickupposAdd(float *pos) {
    int n = num_pickuppos;

    if (n < 100) {
        pickuppos_xyz[n][0][0] = pos[0] - 0.7f;
        pickuppos_xyz[n][0][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][0][2] = pos[2] - 0.7f;
        pickuppos_xyz[n][1][0] = pos[0] + 0.7f;
        pickuppos_xyz[n][1][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][1][2] = pos[2] - 0.7f;
        pickuppos_xyz[n][2][0] = pos[0] - 0.7f;
        pickuppos_xyz[n][2][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][2][2] = pos[2] + 0.7f;
        pickuppos_xyz[n][3][0] = pos[0] + 0.7f;
        pickuppos_xyz[n][3][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][3][2] = pos[2] + 0.7f;
        pickuppos_st[n][0][0] = 0.0f;
        pickuppos_st[n][0][1] = 0.0f;
        pickuppos_st[n][0][2] = 1.0f;
        pickuppos_st[n][1][0] = 1.0f;
        pickuppos_st[n][1][1] = 0.0f;
        pickuppos_st[n][1][2] = 1.0f;
        pickuppos_st[n][2][0] = 0.0f;
        pickuppos_st[n][2][1] = 1.0f;
        pickuppos_st[n][2][2] = 1.0f;
        pickuppos_st[n][3][0] = 1.0f;
        pickuppos_st[n][3][1] = 1.0f;
        pickuppos_st[n][3][2] = 1.0f;
        {
        unsigned int c = 0x177f7f7f;
        pickuppos_rgba[n][0] = c;
        pickuppos_rgba[n][1] = c;
        pickuppos_rgba[n][2] = c;
        pickuppos_rgba[n][3] = c;
        }
        n++;
        num_pickuppos = n;
    }
    return n - 1;
}

char *memdbAlloc(int size);
int dlSetZB(int mode);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);

/**
 * Draws the pickup ground markers.
 *
 * @behavior Builds one DMA and VIF packet chain for every 16 markers, with depth and blend modes set and then restored.
 * @note The stride local holds 48, both the DMA ref tag id and the bytes per marker, so GCC multiplies by it
 *     with mult as the original does. One DMA tag pointer is pinned to $2 to keep the original registers.
 */
void pickupposGfx(void) {
    int first = 0;
    int zb = dlSetZB(2);
#ifdef VERSION_US_1_1
    int blend = dlSetBlend(3);
#else
    int blend = dlSetBlend(2);
#endif

    dlSetDitherMatrix(2);
    while (first < num_pickuppos) {
        int count = num_pickuppos - first;
        u32 *packet;
        int i;
        int texture;
        void *kick;
        int stride;

        if (count > 16) {
            count = 16;
        }
        packet = (u32 *)memdbAlloc((count + 5) * 16);
        texture = pickuppos_texnum;
        if (texture < 0) {
            texture = 0;
        }
        kick = thistexbuf->entries[texture].kick;
        {
            DmaTag *tag;
            gfxtag->id = 48;
            tag = gfxtag;
            tag->next = (u32)(kick);
            tag->qwc = 8;
            gfxtag = tag + 1;
        }
        {
            DmaTag *tag;
            gfxtag->id = 48;
            tag = gfxtag;
            *packet = 0;
            tag->next = (u32)(packet);
            tag->qwc = 1;
            gfxtag = tag + 1;
        }
        packet++;
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0x6c008000 | (count << 16);
        {
            register DmaTag *tag __asm__("$2");
            gfxtag->id = 48;
            tag = gfxtag;
            tag->next = (u32)(packet);
            tag->qwc = count;
            gfxtag = tag + 1;
        }
        for (i = 0; i < count; i++) {
            *packet++ = i == count - 1 ? 0x8004 : 4;
            *packet++ = 0x302e4000;
            *packet++ = 1042;
            *packet++ = 0;
        }
        {
            DmaTag *tag;
            gfxtag->id = 48;
            stride = 48;
            tag = gfxtag;
            *packet = 0;
            tag->next = (u32)(packet);
            tag->qwc = 1;
            gfxtag = tag + 1;
        }
        packet++;
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0x68008018 | (count << 18);
        {
            DmaTag *tag;
            gfxtag->id = stride;
            tag = gfxtag;
            {
                u32 addr;
                u32 base = (u32)pickuppos_xyz;
                addr = first * stride;
                addr += base;
                tag->next = addr;
            }
            tag->qwc = count * 3;
            gfxtag = tag + 1;
        }
        {
            DmaTag *tag;
            gfxtag->id = stride;
            tag = gfxtag;
            *packet = 0;
            tag->next = (u32)(packet);
            tag->qwc = 1;
            gfxtag = tag + 1;
        }
        packet++;
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0x68008098 | (count << 18);
        {
            DmaTag *tag;
            gfxtag->id = stride;
            tag = gfxtag;
            {
                u32 addr;
                u32 base = (u32)pickuppos_st;
                addr = first * stride;
                addr += base;
                tag->next = addr;
            }
            tag->qwc = count * 3;
            gfxtag = tag + 1;
        }
        {
            DmaTag *tag;
            gfxtag->id = stride;
            tag = gfxtag;
            gfxtag = tag + 1;
            tag->qwc = 1;
            tag->next = (u32)(packet);
        }
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0x6e008058 | (count << 18);
        {
            DmaTag *tag;
            gfxtag->id = stride;
            tag = gfxtag;
            tag->next = (u32)pickuppos_rgba + first * 16;
            tag->qwc = count;
            gfxtag = tag + 1;
        }
        {
            DmaTag *tag;
            gfxtag->id = stride;
            tag = gfxtag;
            *packet = 0x14000000;
            tag->next = (u32)(packet);
            tag->qwc = 1;
            gfxtag = tag + 1;
        }
        packet++;
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0;
        first += count;
    }
    dlSetZB(zb);
    dlSetBlend(blend);
}

/**
 * Returns how far above its spawn point a pickup floats.
 *
 * @behavior Depends on the prop id, the pickup type and game mode 7. US 1.1 has no armour case.
 * @param propNum Prop id.
 * @param pickupType Pickup type.
 * @return Height to add.
 */
static float pickupGetExtraHeight(int propNum, int pickupType) {
    if ((unsigned int)(propNum - 342) < 11 && curgameparms[18] == 7) {
        return -0.15f;
    }
#ifndef VERSION_US_1_1
    if (pickupType == 8) {
        return 0.12f;
    }
#endif
    if (curgameparms[18] == 7) {
        return 0.0f;
    }
    if (pickupType == 2 && (unsigned int)(propNum - 342) >= 11) {
        if (
#ifndef VERSION_US_1_1
                propNum == 360 ||
#endif
                propNum == 381 || propNum == 364) {
            return 0.3f;
        }
        return 0.2f;
    }
    return 0.0f;
}

int pickupposAdd(float *pos);
void pickupPropDelete(Prop *p);

/**
 * Creates a pickup prop, placed or temporary.
 *
 * @behavior Temporary ones use a pool of 20, deleting the oldest when full and fading the oldest when space runs low.
 *     Placed ones use the level pool. Fills the record and adds a ground marker where one applies.
 * @bug When fewer than 3 slots are free the loop picks the same oldest pickup each pass, so only that one fades.
 * @param id Prop id.
 * @param type Pickup type: 1 bag, 2 weapon, 4 health, 8 armour, 16 delivery, 32 ammunition.
 * @param height Health or armour amount.
 * @param quantity Weapon number or count.
 * @param flags Team or ammunition type.
 * @param xArg X position.
 * @param y Y position.
 * @param zArg Z position.
 * @param pitch Pitch.
 * @param yaw Yaw.
 * @param roll Roll, zeroed for marked pickups.
 * @param yOffset Height added to y.
 * @param a4 Ammunition type given.
 * @param a5 Ammunition count given.
 * @param temporary Nonzero takes a temporary slot.
 * @return The prop, or 0 when 120 placed pickups exist.
 */
Prop *propNewPickup(int id, int type, float height, int quantity, int flags,
        float xArg, float y, float zArg, float pitch, float yaw, float roll, float yOffset, int a4, int a5, int temporary) {
    float x = xArg;
    float z = zArg;
    Prop *p;
    NewPickupData *data;
    int slot;
    float pos[3];

    p = propNew(id, x, y + yOffset + pickupGetExtraHeight(id, type), z, 0.0f);
    if (temporary != 0) {
        int count = 0;
        int i;

        for (i = 0; i < 20; i++) {
            if (tmpPickupDataUsed[i] == 0) {
                count++;
            }
        }
        if (count == 0) {
            int oldest = gameframe;
            int index = 0;

            for (i = 0; i < 20; i++) {
                if (tmpPickupDataFramenum[i] < oldest) {
                    oldest = tmpPickupDataFramenum[i];
                    index = i;
                }
            }
            pickupPropDelete((Prop *)tmpPickupDataProp[index]);
            count = 1;
        }
        for (i = 0; i < 20; i++) {
            if (tmpPickupDataUsed[i] == 0) {
                slot = i;
                tmpPickupDataUsed[i] = 1;
                p->door = (DoorData *)&((NewPickupData *)tmpPickupData)[slot];
                ((Prop **)tmpPickupDataProp)[i] = p;
                tmpPickupDataFramenum[i] = gameframe;
                count--;
                break;
            }
        }
        if (count < 3) {
            int j;

            for (j = 0; j < count + 1; j++) {
                int oldest = gameframe;
                int index = 0;
                Prop *q;

                for (i = 0; i < 20; i++) {
                    if (tmpPickupDataUsed[i] != 0 && tmpPickupDataFramenum[i] < oldest) {
                        oldest = tmpPickupDataFramenum[i];
                        index = i;
                    }
                }
                q = (Prop *)tmpPickupDataProp[index];
                if (q->fading == 0) {
                    q->fading = 1;
#ifdef VERSION_EU
                    q->fadeFrames = 3750;
#else
                    q->fadeFrames = 5400;
#endif
                }
            }
        }
    } else {
        if (numpickups >= 120) {
            propDelete(p);
            return 0;
        }
        slot = -1;
        p->door = (DoorData *)&((NewPickupData *)levelpickups)[numpickups++];
    }
    data = (NewPickupData *)p->door;
    data->slot = slot;
    p->type = 64;
    p->mode = 2;
    data->scale = 1.0f;
    data->bobPhase = (float)(unsigned int)newrnd() * 2.3283064e-10f;
    data->posIndex = -1;
    if (curgameparms[18] != 7 && type != 16) {
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        roll = 0.0f;
        if ((unsigned int)(id - 360) < 30 && data->slot == -1) {
            data->posIndex = pickupposAdd(pos);
            switch (id) {
            case 360:
                data->scale = 2.0f;
                break;
            case 365:
                data->scale = 1.3f;
                break;
            case 369:
                data->scale = 2.0f;
                break;
            case 378:
                data->scale = 1.4f;
                break;
            case 383:
                data->scale = 2.0f;
                break;
            case 364:
            case 381:
                data->scale = 1.6f;
                break;
            }
            if (data->scale != 1.0f) {
                obInstSetAnim(p->ob, 1, 0.0f);
            }
        } else if (type == 8 || type == 4) {
            data->posIndex = pickupposAdd(pos);
        }
    } else if ((unsigned int)(id - 342) < 11) {
        roll = 0.0f;
    }
    p->pitch = pitch;
    p->yaw = yaw;
    p->rollOffset = roll;
    data->yOffset = yOffset;
    data->amount = height;
    p->flags10 |= 2;
    data->pos[0] = x;
    {
        float py = p->pos[1];

        data->pos[2] = z;
        data->quantity = quantity;
        data->team = flags;
        data->pos[1] = py;
    }
    data->ammoType = a4;
    data->ammoCount = a5;
    data->state = 1;
    data->type = type;
    data->variant = 0;
    data->lastPadnum = -1;
    data->anchorPadnum = -1;
    data->padnum = -1;
    if (type == 16) {
        p->flags10 &= ~1;
    }
    return p;
}
/**
 * Deletes a pickup prop.
 *
 * @behavior Frees its temporary pool slot, then deletes the prop. 0 is ignored.
 * @param p Pickup prop, or 0.
 */
void pickupPropDelete(Prop *p) {
    if (p == 0) {
        return;
    }
    if (p->door != 0 && ((int *)p->door)[23] != -1) {
        tmpPickupDataUsed[((int *)p->door)[23]] = 0;
    }
    propDelete(p);
}

void sceVu0CopyMatrix(void *dst, void *src);

#define CF(p, o) (*(float *)((unsigned char *)(p) + (o)))
#define CI(p, o) (*(int *)((unsigned char *)(p) + (o)))
#define CH(p, o) (*(unsigned short *)((unsigned char *)(p) + (o)))

/**
 * Creates a corpse that keeps the pose of a dead character.
 *
 * @behavior Creates a prop with the same id and position, copies pose, matrices and limb state, sets the corpse kind
 *     and takes one of 30 corpse records.
 * @param old Character prop.
 * @return The corpse, or 0 when no record is free.
 * @note Quirk: copies prop fields through fixed byte offsets.
 */
Prop *propNewCorpse(Prop *old) {
#ifdef VERSION_US_1_1
    Prop *p = propNew(old->id, old->pos[0], old->pos[1], old->pos[2], old->yaw);
    unsigned char *chr = (unsigned char *)PROP_CHR_DATA(old);
#else
    unsigned char *chr = (unsigned char *)PROP_CHR_DATA(old);
    Prop *p = propNew(old->id, old->pos[0], old->pos[1], old->pos[2], old->yaw);
#endif
    ObInstance *src;
    ObInstance *dst;
    CorpseData *data;
    int index;
    int i;

    if (old->flags10 & 0x10000000) {
        p->flags10 |= 0x10000000;
    }
    CF(p, 36) = CF(old, 36);
    CF(p, 40) = CF(old, 40);
    CF(p, 44) = CF(old, 44);
    CF(p, 60) = CF(old, 60);
    CF(p, 64) = CF(old, 64);
    CF(p, 68) = CF(old, 68);
    CF(p, 72) = CF(old, 72);
    CF(p, 76) = CF(old, 76);
    CF(p, 88) = CF(old, 88);
    CF(p, 80) = CF(old, 80);
    CF(p, 84) = CF(old, 84);
    CF(p, 88) = CF(old, 88);
    CF(p, 92) = CF(old, 92);
    CF(p, 96) = CF(old, 96);
    CF(p, 100) = CF(old, 100);
    CF(p, 104) = CF(old, 104);
    CF(p, 108) = CF(old, 108);
    CF(p, 112) = CF(old, 112);
    CF(p, 116) = CF(old, 116);
    CF(p, 120) = CF(old, 120);
    CF(p, 124) = CF(old, 124);
    CF(p, 128) = CF(old, 128);
    CF(p, 132) = CF(old, 132);
    CI(p, 136) = CI(old, 136);
    CI(p, 140) = CI(old, 140);
    sceVu0CopyMatrix(p->matrixA, old->matrixA);
    sceVu0CopyMatrix(p->matrixB, old->matrixB);
    CI(p, 336) = CI(old, 336);
    CI(p, 340) = CI(old, 340);
    CI(p, 344) = CI(old, 344);
    CI(p, 348) = CI(old, 348);
    CI(p, 540) = CI(old, 540);
    CH(p, 544) = CH(old, 544);
    CH(p, 546) = CH(old, 546);
#ifndef VERSION_US_1_1
    CI(p, 548) = CI(old, 548);
    CF(p, 552) = CF(old, 552);
    CF(p, 556) = CF(old, 556);
    CF(p, 560) = CF(old, 560);
#endif
    p->ob->state.pose[0] = old->ob->state.pose[0];
    p->ob->state.pose[1] = old->ob->state.pose[1];
    src = old->ob;
    dst = p->ob;
    dst->flags = src->flags;
    dst->centre[0] = src->centre[0];
    dst->centre[1] = src->centre[1];
    dst->centre[2] = src->centre[2];
    dst->limbFlags[0] = src->limbFlags[0];
    dst->limbFlags[1] = src->limbFlags[1];
    dst->limbOb[0] = src->limbOb[0];
    dst->limbOb[1] = src->limbOb[1];
    {
        int a;
        int b;

        for (a = 0; a < 2; a++) {
            for (b = 0; b < 3; b++) {
                dst->limbDir[a][b - 6] = src->limbDir[a][b - 6];
                dst->limbDir[a][b] = src->limbDir[a][b];
            }
        }
    }
    p->type = 4096;
    for (i = 0; i < 30; i++) {
        if (corpseDataUsed[i] == 0) {
            corpseDataUsed[i] = 1;
            index = i;
            p->door = (DoorData *)&((CorpseData *)corpseData)[i];
            break;
        }
    }
    if (i == 30) {
        propDelete(p);
        return 0;
    }
    data = (CorpseData *)p->door;
    data->index = index;
    data->aimPitch = CF(chr, 2968);
    data->aimYaw = CF(chr, 2972);
    p->flags10 &= ~1;
    data->scale = CF(chr, 2840);
    return p;
}
#undef CF
#undef CI
#undef CH

/**
 * Deletes a corpse prop.
 *
 * @behavior Frees its corpse record, then deletes the prop. 0 is ignored.
 * @param p Corpse prop, or 0.
 */
void propDeleteCorpse(Prop *p) {
    if (p == 0) {
        return;
    }
    if (p->door != 0 && ((int *)p->door)[0] != -1) {
        corpseDataUsed[((int *)p->door)[0]] = 0;
    }
    propDelete(p);
}

/**
 * Shows a hidden pickup again.
 *
 * @behavior Sets the visible and second flag bits. A placed bag, weapon, health, armour or ammunition pickup also gets
 *     a spawn effect, outside US 1.1 only when a player can see the room.
 * @param p Pickup prop.
 */
void propMakeVisible(Prop *p) {
    NewPickupData *d = (NewPickupData *)p->door;
    p->flags10 |= 3;
    if (p->type == 64 && d->slot == -1) {
        int t = d->type;
        if (t == 1 || t == 2 || t == 4 || t == 8 || t == 32) {
            float pos[3];
            pos[0] = d->pos[0];
            pos[1] = d->pos[1];
            pos[2] = d->pos[2];
            if (t == 8) {
                pos[1] += 0.5f;
            }
#ifdef VERSION_US_1_1
            obInstSetOverrideStates(p->ob, 4, -1, -1, 0);
            specialfxNewSpawn(6, pos, newrnd() & 3, 0, p);
#else
            if (isRoomVisibleByAnyPlayer(p->room)) {
                obInstSetOverrideStates(p->ob, 3, -1, -1, 0);
                specialfxNewSpawn(6, pos, newrnd() & 3, 0, p);
            }
#endif
        }
    }
}

void matrixroll(AnimMtx *matrix, float *axis, float angle);

#define ANIM_VIEW_DIRECT(n)                                                 \
    if (p->flags10 & (0x1000000 << (n))) {                                  \
        sceVu0MulMatrix(view, ((PropPlayer *)players)[n].viewMatrix, matrix);      \
        for (j = 0; j < ob->model->mtxCount; j++) {                             \
            sceVu0MulMatrix(ob->view[n][j], view, ob->mtx[j]);              \
        }                                                                   \
    }

#define ANIM_VIEW_MODE(n)                                                   \
    if (p->flags10 & (0x1000000 << (n))) {                                  \
        if (((int *)p)[34] == 1) {                                          \
            sceVu0MulMatrix(view, ((PropPlayer *)players)[n].viewMatrix, matrix);  \
        } else {                                                            \
            sceVu0CopyMatrix(view, matrix);                                 \
        }                                                                   \
        for (j = 0; j < ob->model->mtxCount; j++) {                             \
            sceVu0MulMatrix(ob->view[n][j], view, ob->mtx[j]);              \
        }                                                                   \
    }

/**
 * Builds the per viewport draw matrices of every prop.
 *
 * @behavior Characters and the first stage prop multiply their parts by each player view. Other unattached props build
 *     a model matrix from their mode first.
 */
void animMtxTick(void) {
    AnimMtx matrix;
    AnimMtx view;
    Prop *p;
    ObInstance *ob;
    int i;
    int j;

    for (i = 0; i < num_props; i++) {
        p = &levelprops[i];
        if ((int)p->flags10 < 0) {
            continue;
        }
        ob = p->ob;
        if (ob->mtx == 0) {
            continue;
        }
        if (p->type == 8 || p == stageprop[0]) {
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            ANIM_VIEW_DIRECT(0)
            ANIM_VIEW_DIRECT(1)
            ANIM_VIEW_DIRECT(2)
            ANIM_VIEW_DIRECT(3)
            continue;
        }
        if (ob->model->mtxCount <= 0) {
            continue;
        }
        if (p->attached != 0) {
            continue;
        }
        if (p->mode == 4) {
            continue;
        }
        switch (p->mode) {
        case 0:
            sceVu0UnitMatrix((float *)matrix);
            break;
        case 1:
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            break;
        case 2:
            matrixTransRotZXY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->pitch * 3.1415927f / 180.0f,
                    p->yaw * 3.1415927f / 180.0f, p->rollOffset * 3.1415927f / 180.0f);
            break;
        case 3:
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            break;
        case 4:
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            matrixroll(p->ob->mtx, p->rollAxis, p->rollAngle);
            sceVu0MulMatrix(matrix, matrix, p->ob->mtx);
            break;
        }
        ANIM_VIEW_MODE(0)
        ANIM_VIEW_MODE(1)
        ANIM_VIEW_MODE(2)
        ANIM_VIEW_MODE(3)
    }
}
#undef ANIM_VIEW_DIRECT
#undef ANIM_VIEW_MODE
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int, int);

/**
 * Tells whether a car or a living character is near a point and in sight of it.
 *
 * @behavior Checks slots from bgNumRooms upward and line tests each candidate within the radius.
 * @param origin Point to test from.
 * @param room Room of the point.
 * @param radius Search radius.
 * @return 1 if one is in range, else 0.
 */
int propMovingPropInRange(const float origin[3], int room, float radius) {
    int i;
    float radiusSquared = radius * radius;

    for (i = bgNumRooms; i < num_props; i++) {
        Prop *p = &levelprops[i];
        float delta[3];

        if (p->flags10 & 0x80000000) {
            continue;
        }
        if ((p->type == 8 && (PROP_CHR_DATA(p)->state & 0x2010) == 0 && PROP_CHR_DATA(p)->state != 0)
                || p->type == 256) {
            delta[0] = p->pos[0] - origin[0];
            delta[1] = p->pos[1] + 1.0f - origin[1];
            delta[2] = p->pos[2] - origin[2];
            if (delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] < radiusSquared
                    && bgLineTest(room, origin, delta, 0, 0, 0, 0, -3, 0, 0) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
/**
 * Gives a prop its vertex override pointer table.
 *
 * @behavior Takes two entries per model part from the level pool and clears them.
 * @hazard The pool is not bounds checked.
 * @param p Prop.
 */
void allocateOverridePointers(Prop *p) {
    ObInstance *ob = p->ob;
    int n = numgfxpointers;
    ob->overridePtrs = levelgfxpointers + n * 24;
    numgfxpointers = n + ob->model->numparts * 2;
    nullOverridePointers(p);
}
/**
 * Clears the vertex override pointers of a prop.
 *
 * @behavior Zeroes all six pointers of two entries per model part.
 * @param p Prop.
 */
void nullOverridePointers(Prop *p) {
    int i;

    for (i = 0; i < p->ob->model->numparts * 2; i++) {
        PropOverride *e = (PropOverride *)(i * sizeof(PropOverride) + (unsigned int)p->ob->overridePtrs);

        e->chunks[0] = 0;
        e->chunks[1] = 0;
        e->chunks[2] = 0;
        e->chunks[3] = 0;
        e->chunks[4] = 0;
        e->chunks[5] = 0;
    }
}
/**
 * Finds the override data of one vertex stream of a part.
 *
 * @behavior Reports the vertex count of the stream and returns the buffer asked for.
 * @param p Prop.
 * @param partIndex Part of the model.
 * @param stream 0 for positions, 1 for attributes.
 * @param buffer Buffer to return: 1, 2 or 4.
 * @param count Receives the vertex count. Nothing is done when it is null.
 * @return The buffer, or 0.
 */
void *getOverrideChunk(Prop *p, int partIndex, int stream, int buffer, int *count) {
    ObInstance *ob = p->ob;
    PropObModel *model = ob->model;
    const ObPart *parts = (const ObPart *)model - model->numparts;
    const ObPart *part = &parts[partIndex];
    const ObVifChunk *record;

    if (count == 0) {
        return 0;
    }
    if (stream == 0 && part->chunks[0] != 0) {
        record = part->chunks[0];
        if (record->format >= 0) {
            while (record[1].format >= 0) {
                record++;
            }
        }
        *count = record->start + record->vertices;
        switch (buffer) {
        case 1:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2].chunks[1];
        case 4:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2].chunks[3];
        case 2:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2].chunks[2];
        }
    }
    if (stream == 1 && (record = part->chunks[1]) != 0) {
        if (record->format >= 0) {
            while (record[1].format >= 0) {
                record++;
            }
        }
        *count = record->start + record->vertices;
        switch (buffer) {
        case 1:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2 + 1].chunks[1];
        case 4:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2 + 1].chunks[3];
        case 2:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2 + 1].chunks[2];
        }
    }
    *count = 0;
    return 0;
}
char *memdbAlloc(int size);

/**
 * Allocates the override buffers of one vertex stream of a part.
 *
 * @behavior Takes frame memory for each requested buffer, sized by the vertex count, and stores it in the override
 *     table.
 * @hazard The results of memdbAlloc are not checked.
 * @param p Prop.
 * @param partIndex Part of the model.
 * @param stream 0 for positions, 1 for attributes.
 * @param buffers Bits 1, 2 and 4 select the buffers.
 */
void allocateOverrideChunk(Prop *p, int partIndex, int stream, int buffers) {
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts + partIndex;
    const ObVifChunk *record;
    int count;

    if (stream == 0) {
        const ObVifChunk *positions = part->chunks[0];
        if (positions == 0) {
            goto attributes;
        }
        record = positions;
        if (record->format >= 0) {
            while (record[1].format >= 0) {
                record++;
            }
        }
        count = record->start + record->vertices;
        if (count != 0) {
            if (buffers & 1) {
                void *chunk = memdbAlloc((count * 12 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2].chunks[1] = chunk;
            }
            if (buffers & 4) {
                void *chunk = memdbAlloc((count * 4 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2].chunks[3] = chunk;
            }
            if (buffers & 2) {
                void *chunk = memdbAlloc(count * 16);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2].chunks[2] = chunk;
            }
        }
        return;
    }
attributes:
    if (stream == 1) {
        const ObVifChunk *attributes = part->chunks[1];
        if (attributes == 0) {
            return;
        }
        record = attributes;
        if (record->format >= 0) {
            while (record[1].format >= 0) {
                record++;
            }
        }
        count = record->start + record->vertices;
        if (count != 0) {
            if (buffers & 1) {
                void *chunk = memdbAlloc((count * 12 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2 + 1].chunks[1] = chunk;
            }
            if (buffers & 4) {
                void *chunk = memdbAlloc((count * 4 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2 + 1].chunks[3] = chunk;
            }
            if (buffers & 2) {
                void *chunk = memdbAlloc(count * 16);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2 + 1].chunks[2] = chunk;
            }
        }
    }
}
void particleNewExplosion(int room, int kind, const float *position, int hitPart,
        const float *direction, const float *normal, Prop *source, Prop *target);
void particleNewBurst(int room, int kind, const float *position, int mode, float angle);
void decalRemoveDecalsFromProp(Prop *p);

/**
 * Damage handler of drums.
 *
 * @behavior Above an accumulated damage of 1, blows the drum up once with effects and a sound.
 * @param p Drum prop.
 * @param damage Not read.
 * @param source Prop that caused the damage.
 * @param position Not read.
 * @param hitPart Kind passed to the explosion.
 * @param direction Hit direction.
 * @param normal Hit normal.
 */
void drumDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f && (p->ob->flags & 4)) {
        float center[3];
        center[0] = p->boundsCenter[0] + p->pos[0];
        center[1] = p->boundsCenter[1] + p->pos[1];
        center[2] = p->boundsCenter[2] + p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, 0.0f);
        p->ob->flags = (p->ob->flags & ~4) | 8;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
}
/**
 * Damage handler of crates.
 *
 * @behavior Breaks the crate in two stages, above damage 1 and above 2; the second also removes its collision.
 * @param p Crate prop.
 * @param damage Not read.
 * @param source Prop that caused the damage.
 * @param position Not read.
 * @param hitPart Kind passed to the explosion.
 * @param direction Hit direction.
 * @param normal Hit normal.
 */
void crateDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f && (p->ob->flags & 2)) {
        float center[3];
        center[0] = p->boundsCenter[0] + p->pos[0];
        center[1] = p->boundsCenter[1] + p->pos[1];
        center[2] = p->boundsCenter[2] + p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, 0.0f);
        p->ob->flags = (p->ob->flags & ~2) | 4;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
    if (p->health > 2.0f && (p->ob->flags & 4)) {
        float center[3];
        center[0] = p->boundsCenter[0] + p->pos[0];
        center[1] = p->boundsCenter[1] + p->pos[1];
        center[2] = p->boundsCenter[2] + p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, 0.0f);
        p->flags10 &= ~0x20;
        p->ob->flags = (p->ob->flags & ~4) | 8;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
}
/**
 * Damage handler of metal crates.
 *
 * @behavior Does nothing.
 */
void metalcrateDamage(void) {
}

int soundDelayStartEx(int snd, float *pos, int vol, int delay);

/**
 * Damage handler of prop ids 201 and 202.
 *
 * @behavior Caps damage at 1, removing collision, advances the model one damage stage per threshold and plays the
 *     effects of that id.
 * @param p Target prop.
 * @param damage Not read.
 * @param source Prop that caused the damage.
 * @param position Not read.
 * @param hitPart Kind passed to the explosion.
 * @param direction Hit direction.
 * @param normal Hit normal.
 * @note Quirk: pins registers with inline asm to match the original code.
 */
void baseDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    float health = p->health;
    int burstHitPart = hitPart;
    ObInstance *ob;
    register Prop *damaged __asm__("$4");
    unsigned short nextFlags;
    int changed;
    unsigned short flags;
    float center[3];

    changed = 0;
    if (health > 1.0f) {
        p->health = 1.0f;
        p->flags10 &= ~0x20;
        health = 1.0f;
    }
    if (health > 0.2f && ((flags = (ob = p->ob)->flags) & 2)) {
        damaged = p;
        nextFlags = (flags & ~2) | 4;
    } else if (health > 0.5f && ((flags = (ob = p->ob)->flags) & 4)) {
        damaged = p;
        nextFlags = (flags & ~4) | 8;
    } else if (health > 0.7f && ((flags = (ob = p->ob)->flags) & 8)) {
        damaged = p;
        nextFlags = (flags & ~8) | 0x10;
    } else if (health >= 1.0f && ((flags = (ob = p->ob)->flags) & 0x10)) {
        damaged = p;
        nextFlags = (flags & ~0x10) | 0x20;
    } else {
        goto effects;
    }
    ob->flags = nextFlags;
    decalRemoveDecalsFromProp(damaged);
    changed = 1;
effects:
    if (!changed) {
        return;
    }
    center[0] = p->boundsCenter[0] + p->pos[0];
    center[1] = p->boundsCenter[1] + p->pos[1];
    center[2] = p->boundsCenter[2] + p->pos[2];
    if (p->id == 201) {
        register int gameMode __asm__("$2");
        soundStart(24, 0);
        soundDelayStartEx(25, 0, 10, 0);
        particleNewExplosion(0, 2, center, burstHitPart, direction, normal, source, 0);
        gameMode = curgameparms[18];
        if (gameMode == 6) {
            particleNewBurst(0, 19, center, 1, p->pos[1]);
        }
    } else if (p->id == 202) {
        register int gameMode __asm__("$2");
        soundStart((unsigned int)newrnd() % 6 + 98, center);
        particleNewExplosion(0, 5, center, burstHitPart, direction, normal, source, 0);
        gameMode = curgameparms[18];
        if (gameMode == 6) {
            particleNewBurst(0, 18, center, 1, p->pos[1]);
        }
    }
}

void matrixRotZXY(float *matrix, float x, float y, float z);
void matrixVecMul(float *matrix, float *vector);

/**
 * Damage handler of the autogun.
 *
 * @behavior Above damage 1, explodes and removes collision and visibility of the base, setting the same bits on the gun
 *     record.
 * @hazard The linked gun pointer is not checked.
 * @param p Autogun prop.
 * @param damage Not read.
 * @param source Prop that caused the damage.
 * @param position Not read.
 * @param hitPart Kind passed to the explosion.
 * @param direction Hit direction.
 * @param normal Hit normal.
 */
void autogunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f) {
        float matrix[16];
        float center[3];
        float zero;
        float zAngle;
        Prop *data;

        center[0] = 1.0f;
        center[1] = -0.5f;
        center[2] = 0.0f;
        zero = center[2];
        zAngle = zero;
        matrixRotZXY(matrix, zero, p->yaw * 3.1415927f / 180.0f, zAngle);
        matrixVecMul(matrix, center);
        center[0] += p->pos[0];
        center[1] += p->pos[1];
        center[2] += p->pos[2];
        particleNewExplosion(0, 1, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, zero);
        data = p->gunData;
        p->flags10 &= ~0x21;
        data->flags10 |= 0x21;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 5 + 98, center);
    }
}
/**
 * Damage handler of the second mounted gun, id 423.
 *
 * @behavior Above damage 1, explodes and removes collision and visibility of the base, setting the same bits on the gun
 *     record.
 * @hazard The linked gun pointer is not checked.
 * @param p Gun prop.
 * @param damage Not read.
 * @param source Prop that caused the damage.
 * @param position Not read.
 * @param hitPart Kind passed to the explosion.
 * @param direction Hit direction.
 * @param normal Hit normal.
 */
void deergunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f) {
        float matrix[16];
        float center[3];
        float zero;
        float zAngle;
        Prop *data;

        center[0] = 0.7f;
        center[1] = 0.0f;
        center[2] = 0.0f;
        zero = center[1];
        zAngle = zero;
        matrixRotZXY(matrix, zero, p->yaw * 3.1415927f / 180.0f, zAngle);
        matrixVecMul(matrix, center);
        center[0] += p->pos[0];
        center[1] += p->pos[1];
        center[2] += p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, zero);
        data = p->gunData;
        p->flags10 &= ~0x21;
        data->flags10 |= 0x21;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
}
/**
 * Use handler of the control panel.
 *
 * @behavior The first use sets the activated flag, plays a sound and changes the model state.
 * @param p Panel prop.
 */
void controlActivate(Prop *p) {
    if (!controlPanelActivated) {
        controlPanelActivated = 1;
        soundStart(9, p->pos);
        p->ob->flags = (p->ob->flags & ~4) | 8;
    }
}
#ifdef VERSION_EU
#define EXPLOSION_FPS 50.0f
#define EXPLOSION_PERIOD 25
#define EXPLOSION_OFFSET 20
#define EXPLOSION_MINES 15
#else
#define EXPLOSION_FPS 60.0f
#define EXPLOSION_PERIOD 30
#define EXPLOSION_OFFSET 24
#define EXPLOSION_MINES 18
#endif

float sqrtf(float x);
void bulletExplodeMines(float *pos, float radius);

/**
 * Damages the props around an explosion for one frame of its life.
 *
 * @behavior Sets off mines once, then in three timed pulses damages collidable props in the radius that have line of
 *     sight, less with distance. US 2.0 also requires the damageable bit.
 * @param unused Not read.
 * @param pos Centre of the explosion.
 * @param hitPart Weapon or explosion kind, sets the radius.
 * @param hitType Hit type passed on to propDamage.
 * @param unused2 Not read.
 * @param source Prop that caused it.
 * @param time Seconds since the explosion started.
 */
void explosionDamage(int unused, float *pos, int hitPart, int hitType, int unused2, Prop *source, float time) {
    int frame = (int)(time * EXPLOSION_FPS);
    int phase = frame / EXPLOSION_PERIOD;
    int tick = (frame + EXPLOSION_OFFSET) % EXPLOSION_PERIOD;
    float scale = 0.0f;
    int flags = 0;
    float damage;
    float radius;
    float radiusSquared;
    float factor;
    int list;
    int count;
    Prop **props;
    int i;

    switch (hitPart) {
    case 8:
    case 9:
        damage = 2.3f;
        radius = 3.0f;
        break;
    case 10:
    case 11:
    case 12:
        damage = 2.3f;
        radius = 4.0f;
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    default:
        damage = 2.3f;
        radius = 5.0f;
        break;
    }
    radiusSquared = radius * radius;
    if (frame >= EXPLOSION_MINES && frame < updateframesi + EXPLOSION_MINES) {
        bulletExplodeMines(pos, 4.5f);
    }
    if (tick >= updateframesi) {
        return;
    }
    switch (phase) {
    case 0:
        scale = 2.3f;
        flags = 1;
        break;
    case 1:
        scale = damage * 0.15f;
        break;
    case 2:
        scale = damage * 0.05f;
        break;
    case 3:
        scale = 0.0f;
        break;
    }
    scale *= (float)(unsigned int)newrnd() * 2.3283064e-10f * 0.2f + 0.8f;
    if (scale <= 0.0f) {
        return;
    }
    factor = 0.95f;
    for (list = 0; list < 2; list++) {
        if (list == 0) {
            count = s_NumPropsDoCollisionsCanNotPush;
            props = s_PropsDoCollisionsCanNotPush;
        } else {
            count = s_NumPropsDoCollisionsCanPush;
            props = s_PropsDoCollisionsCanPush;
        }
        for (i = 0; i < count; i++) {
            Prop *p = props[i];
            float amount;
            int hit;
            float delta[3];
            float target[3];
            float direction[3];
            float distanceSquared;
            float distance;

            if (p == 0) {
                continue;
            }
#ifdef VERSION_US_2_0
            if ((*(long long *)&p->flags10 & 0x30) != 0x30) {
                continue;
            }
#else
            if (!(p->flags10 & 0x20)) {
                continue;
            }
#endif
            amount = scale;
            hit = 0;
            if (p->type == 8) {
                int state = PROP_CHR_DATA(p)->state;

                if (!(state & 0x2010) && state != 0) {
                    hit = 1;
                    target[1] = p->pos[1] + 1.5f;
                }
            } else if (p->id == 420 || p->id == 423) {
                hit = 1;
                target[1] = p->pos[1] + p->boundsCenter[1];
                amount *= 2.3f;
            } else {
                hit = 1;
                target[1] = p->pos[1] + p->boundsCenter[1];
                amount *= 0.5f;
            }
            if (!hit) {
                continue;
            }
            target[0] = p->pos[0];
            target[2] = p->pos[2];
            delta[0] = pos[0] - target[0];
            delta[1] = pos[1] - target[1];
            delta[2] = pos[2] - target[2];
            distanceSquared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
            if (!(distanceSquared < radiusSquared)) {
                continue;
            }
            delta[0] *= factor;
            delta[1] *= factor;
            delta[2] *= factor;
            if (bgLineTest(p->room, target, delta, 0, 0, 0, 0, -3, 0, 0)) {
                continue;
            }
            distance = sqrtf(distanceSquared);
            direction[0] = -delta[0];
            direction[1] = -delta[1];
            direction[2] = -delta[2];
            propDamage(p, amount * (1.0f - distance / radius), source, p->pos, hitPart, hitType,
                    direction, 0, flags);
        }
    }
}
/**
 * Counts the props of id 202 that are not yet destroyed.
 *
 * @behavior Counts slots with that id and less than 1 accumulated damage.
 * @return The count.
 */
int propNumBallelsNotBlownUp(void) {
    int i;
    int count = 0;
    for (i = 0; i < num_props; i++) {
        if (levelprops[i].id == 202 && levelprops[i].health < 1.0f) {
            count++;
        }
    }
    return count;
}
/**
 * Tells whether every prop of id 202 is destroyed.
 *
 * @behavior Checks that propNumBallelsNotBlownUp is 0.
 * @return 1 if so, else 0.
 */
int propAllBallelsBlownUp(void) {
    return propNumBallelsNotBlownUp() == 0;
}

/**
 * Size of the prop pool for the level.
 */
int max_props __attribute__((section(".sdata"))) = 0;

/**
 * Prop pool of the level.
 */
Prop *levelprops __attribute__((section(".sdata"))) = 0;

/**
 * Door record pool.
 */
void *leveldoors __attribute__((section(".sdata"))) = 0;

/**
 * Number of door records handed out.
 */
int numdoors __attribute__((section(".sdata"))) = 0;

/**
 * Car record pool.
 */
void *levelcars __attribute__((section(".sdata"))) = 0;

/**
 * Number of car records handed out.
 */
int numcars __attribute__((section(".sdata"))) = 0;

/**
 * Remote turret record pool.
 */
void *levelremotes __attribute__((section(".sdata"))) = 0;

/**
 * Remote turret link record pool.
 */
void *levelchrremotes __attribute__((section(".sdata"))) = 0;

/**
 * Number of remote turret records handed out.
 */
int numremotes __attribute__((section(".sdata"))) = 0;

/**
 * Head record pool.
 */
PropHead *levelheads __attribute__((section(".sdata"))) = 0;

/**
 * Pool of per prop draw data.
 */
unsigned char *levelgfxpointers __attribute__((section(".sdata"))) = 0;

/**
 * Number of draw data blocks handed out.
 */
int numgfxpointers __attribute__((section(".sdata"))) = 0;

/**
 * Pickup record pool.
 */
void *levelpickups __attribute__((section(".sdata"))) = 0;

/**
 * Number of pickup records handed out.
 */
int numpickups __attribute__((section(".sdata"))) = 0;

/**
 * Name of the object prop kind; unreferenced by code.
 */
const char propTypeNameObject[] __attribute__((section(".sdata"))) = "Object";

/**
 * Name of the room prop kind; unreferenced by code.
 */
const char propTypeNameRoom[] __attribute__((section(".sdata"))) = "Room";

/**
 * Name of the door prop kind; unreferenced by code.
 */
const char propTypeNameDoor[] __attribute__((section(".sdata"))) = "Door";

/**
 * Name of the gun prop kind; unreferenced by code.
 */
const char propTypeNameGun[] __attribute__((section(".sdata"))) = "Gun";

/**
 * Name of the special prop kind; unreferenced by code.
 */
const char propTypeNameSpecial[] __attribute__((section(".sdata"))) = "Special";

/**
 * Name of the remote prop kind; unreferenced by code.
 */
const char propTypeNameRemote[] __attribute__((section(".sdata"))) = "Remote";

/**
 * Name of the car prop kind; unreferenced by code.
 */
const char propTypeNameCar[] __attribute__((section(".sdata"))) = "Car";

/**
 * Name of the water prop kind; unreferenced by code.
 */
const char propTypeNameWater[] __attribute__((section(".sdata"))) = "Water";

/**
 * Name of the head prop kind; unreferenced by code.
 */
const char propTypeNameHead[] __attribute__((section(".sdata"))) = "Head";

/**
 * Name of the corpse prop kind; unreferenced by code.
 */
const char propTypeNameCorpse[] __attribute__((section(".sdata"))) = "Corpse";

/**
 * Name of the other prop kind; unreferenced by code.
 */
const char propTypeNameOther[] __attribute__((section(".sdata"))) = "other";

/**
 * Start value of the wall minimum search.
 */
float propWallMin[1] __attribute__((section(".sdata"))) = {3.4028235e+38f};

/**
 * Start value of the wall maximum search.
 */
float propWallMax __attribute__((section(".sdata"))) = -3.4028235e+38f;

/**
 * Start value of the model space minimum search.
 */
const float propOriginalMin[1] __attribute__((section(".sdata"))) = {3.4028235e+38f};

/**
 * Start value of the model space maximum search.
 */
const float propOriginalMax __attribute__((section(".sdata"))) = -3.4028235e+38f;

/**
 * Start value of the bounds minimum search.
 */
const float propBoundsMin[1] __attribute__((section(".sdata"))) = {3.4028235e+38f};

/**
 * Start value of the bounds maximum search.
 */
const float propBoundsMax __attribute__((section(".sdata"))) = -3.4028235e+38f;

/**
 * Line format of one entry in the prop key file.
 */
const char propKeyEntryFormat[] __attribute__((section(".sdata"))) = "%s=%d\n";

/**
 * Format of the backup name of the prop key file.
 */
const char propKeyBackupFormat[] __attribute__((section(".sdata"))) = "%s.bak";

#ifdef VERSION_US_1_1
/**
 * Name of the red team in bag messages.
 */
const char bagDropTeamNameRed[] __attribute__((section(".sdata"))) = "Red";

/**
 * Name of the blue team in bag messages.
 */
const char bagDropTeamNameBlue[] __attribute__((section(".sdata"))) = "Blue";

/**
 * Name of the yellow team in bag messages.
 */
const char bagDropTeamNameYellow[] __attribute__((section(".sdata"))) = "Yellow";

/**
 * Name of the green team in bag messages.
 */
const char bagDropTeamNameGreen[] __attribute__((section(".sdata"))) = "Green";

/**
 * Message shown to the player who scores with the bag.
 */
const char bagDropScoredText[] __attribute__((section(".sdata"))) = "Score!";

#else
/**
 * Format of a message made of two strings.
 */
const char bagDropPairFormat[] __attribute__((section(".sdata"))) = "%s %s";

/**
 * Four 16 bit text ids of the team names in bag messages.
 */
const char bagDropTeamText[8] __attribute__((section(".sdata"))) = "\x79\x04\x7a\x04\x7b\x04\x7c\x04";

#endif
/**
 * Counter of the head update.
 */
int headtick __attribute__((section(".sdata"))) = 0;

/**
 * Start value of the nearest line hit search.
 */
float propLineFar __attribute__((section(".sdata"))) = 3.4028235e+38f;

/**
 * Start value of the nearest wall search.
 */
float propWallFar[1] __attribute__((section(".sdata"))) = {3.4028235e+38f};

/**
 * Floor height reported when no prop floor is found.
 */
const float noPropFloor __attribute__((section(".sdata"))) = -3.4028235e+38f;

#ifndef VERSION_US_1_1
/**
 * Format of the two line last kill message.
 */
const char propDamageLastKillFormat[] __attribute__((section(".sdata"))) = "%s\n%s";

#endif
/**
 * Damage that destroys any prop.
 */
const float propKillDamage[1] __attribute__((section(".sdata"))) = {3.4028235e+38f};

/**
 * Number of live props.
 */
int num_props __attribute__((section(".sdata"))) = 0;

/**
 * Number of deleted props awaiting reuse.
 */
int num_deleted_props __attribute__((section(".sdata"))) = 0;

/**
 * Number of props in the fixed collision list.
 */
int s_NumPropsDoCollisionsCanNotPush __attribute__((section(".sbss"))) = 0;

/**
 * Number of props in the pushable collision list.
 */
int s_NumPropsDoCollisionsCanPush __attribute__((section(".sbss"))) = 0;

/**
 * Number of removed entries in the fixed collision list.
 */
int s_NumDeletedPropsDoCollisionsCanNotPush __attribute__((section(".sbss"))) = 0;

/**
 * Number of removed entries in the pushable collision list.
 */
int s_NumDeletedPropsDoCollisionsCanPush __attribute__((section(".sbss"))) = 0;

/**
 * Corner positions of the pickup position quads.
 * @behavior Written when pickup positions are restarted and drawn as quads.
 */
float pickuppos_xyz[100][4][3] __attribute__((section(".bss"))) = {0};

/**
 * Texture coordinates of the pickup position quads.
 * @behavior Written with the positions of each quad.
 */
float pickuppos_st[100][4][3] __attribute__((section(".bss"))) = {0};

/**
 * Corner colours of the pickup position quads.
 * @behavior Written with the colours of each quad.
 */
unsigned int pickuppos_rgba[100][4] __attribute__((section(".bss"))) = {0};

/**
 * Nonzero for each head model already relocated.
 * @behavior Keeps a head model from being transformed twice.
 */
unsigned char headrelocated[80] __attribute__((section(".bss"))) = {0};

/**
 * Registered doors by door number.
 * @behavior Door code finds a door prop by its number.
 */
Prop *doors[20] __attribute__((section(".bss"))) = {0};

/**
 * Model space centre of every prop id.
 * @behavior propCalculateCentrePos averages the model parts into the entry of the prop id.
 */
float s_PropCentrePos[713][3] __attribute__((section(".bss"))) = {0};

/**
 * Props with fixed collision.
 * @behavior The collision tests walk it for props that do not move when hit.
 */
Prop *s_PropsDoCollisionsCanNotPush[300] __attribute__((section(".bss"))) = {0};

/**
 * Props that can be pushed.
 * @behavior The collision tests walk it for props that a character can push.
 */
Prop *s_PropsDoCollisionsCanPush[300] __attribute__((section(".bss"))) = {0};

/**
 * First block of the wall and floor allocator.
 * @behavior propAllocWallMem hands out parts of the block and chains further blocks to it.
 */
int s_PropWallMem[1026] __attribute__((section(".bss"))) = {0};

/**
 * Props of every room.
 * @behavior Indexed by room and then by slot; drawing and line tests walk one room at a time.
 */
Prop *p_roomprops[213][100] __attribute__((section(".bss"))) = {0};

/**
 * Number of props of every room.
 * @behavior Indexed by room number.
 */
int p_numroomprops[214] __attribute__((section(".bss"))) = {0};
