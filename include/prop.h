#ifndef PROP_H
#define PROP_H

#include "prop_layout.h"
#include "chr_layout.h"
#include "player_layout.h"

int propControlPanelActivated(void);
void propRestart(void);
void propReset(void);
void propEnd(void);
void propSetOb(int type, void *ob);
int getPropType(int type);
void propAddPreLoad(int type);
Prop *propNew(int propId, float xArg, float yArg, float zArg, float yaw);
int getPropViewportDrawFlags(void);
int propGetNewExtref(void);
void propDelete(Prop *p);
void remoteGetPivotePos(Prop *p, float *result);
Prop *remotePropNew(int id, float *positionArg, float yaw, float *originArg, int flagsArg, float range, float yawMinArg, float yawMax, float angle, float velocity, int ownerArg, int teamArg);
Prop *doorNewInVolume(int id, int volumeId, int direction);
Prop *gunNew(int id, float x, float y, float z, float yaw);
void propCalcRooms(Prop *p);
void propUpdateRooms(void);
void doorLock(int idx);
void doorUnlock(int idx);
void doorOpen(int idx);
void doorClose(int idx);
void propDrop(Prop *p, CnChr *chrArg, int *thrown);
void propTickBefore(void);
void propTickAfter(void);
void propTickPlayer(void);
void propGfxRoomPreproc(void);
void propGfxRoom(int room, int renderPass);
void propSetAttached(Prop *p, Prop *parent, int param2, int param3);
void propSetMtxRoll(Prop *p, ObInstance *ob, const float pos[3], float roll, float yaw);
Prop *propGetNext(Prop *p, int type);
Prop *propGetNum(int id);
Prop *propLineTestRoom(int room, float *start, float *dir, int mode, float *outPos, float *outNormal, int mask, int flags);
int propMoveTestRoom(int chrnum, int room, float *box, float *pos, float radius, float height, float *dir, float *outFrac, float *outNormal, float *outRadius, float *outRadiusNormal, int canPush);
float propFindFloorHeightRoom(int room, float *position, int *flags, void **floorProp);
int propSwipeTest(Prop *p, float *pos, float *a, float *b, float *hitPos, float *hitNormal);
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int type, int hitType, const float *hitDir, int extra, int flags);
void propRemovePropFromCollisionList(Prop *p);
void remoteGetStandPos(Prop *p, float yaw, float *position);
float remoteGetStandAngle(Prop *p, const float *position);
void propKill(Prop *p);
Prop *propNewPickupOnPadExtref(int id, int type, int quantity, int flags, int extref, int param5, int param6, int param7, float height, float fparam1, float fparam2, float fparam3, float fparam4);
void pickupposPreload(void);
void pickupposRestart(void);
void pickupposReset(void);
void pickupposGfx(void);
Prop *propNewCorpse(Prop *old);
void propDeleteCorpse(Prop *p);
void animMtxTick(void);
int propMovingPropInRange(const float origin[3], int room, float radius);
void allocateOverridePointers(Prop *p);
void nullOverridePointers(Prop *p);
void *getOverrideChunk(Prop *p, int partIndex, int stream, int buffer, int *count);
void allocateOverrideChunk(Prop *p, int partIndex, int stream, int buffers);
void explosionDamage(int unused, float *pos, int hitPart, int hitType, int unused2, Prop *source, float time);
int propNumBallelsNotBlownUp(void);

extern PropOrigBounds PropWallsFloors[];
extern const char bagDropIndirectText[];
extern const char bagDropPairFormat[];
extern const char bagDropScoredFormat[];
extern const char bagDropScoredText[];
#ifdef VERSION_US_1_1
extern const DropTeamNames bagDropTeamNames;
#endif
extern const char bagDropTeamNameBlue[];
extern const char bagDropTeamNameGreen[];
extern const char bagDropTeamNameRed[];
extern const char bagDropTeamNameYellow[];
extern const char bagDropTeamText[];
extern const char bagSecuredPlayerText[];
extern const char bagSecuredTeamText[];
extern int controlPanelActivated;
extern unsigned char corpseData[480];
extern int corpseDataUsed[];
extern unsigned char headrelocated[80];
extern int headtick;
extern int headused[15];
extern int lastreactionframenum;
extern void *levelcars;
extern void *levelchrremotes;
extern void *leveldoors;
extern unsigned char *levelgfxpointers;
extern PropHead *levelheads;
extern void *levelpickups;
extern Prop *levelprops;
extern void *levelremotes;
extern int max_props;
extern int num_deleted_props;
extern int num_pickuppos;
extern int num_props;
extern int numcars;
extern int numgfxpointers;
extern int numpickups;
extern int numremotes;
extern int p_numroomprops[214];
extern Prop *p_roomprops[213][100];
extern const char pickupPositionTexture[];
extern unsigned int pickuppos_rgba[][4];
extern float pickuppos_st[][4][3];
extern int pickuppos_texnum;
extern float pickuppos_xyz[][4][3];
extern const char propDamageLastKillFormat[];
extern const char propEditEntryFormat[];
extern const char propEditFilenameFormat[];
extern const char propEditHeaderCount[];
extern const char propEditHeaderKey[];
extern const char propEditHeaderMacros[];
extern const char propEditHeaderProps[];
extern const char propKeyBackupFormat[];
extern const char propKeyEntryFormat[];
extern const char propKeyFilename[];
extern int s_NumDeletedPropsDoCollisionsCanNotPush;
extern int s_NumDeletedPropsDoCollisionsCanPush;
extern int s_NumPropsDoCollisionsCanNotPush;
extern int s_NumPropsDoCollisionsCanPush;
extern float s_PropCentrePos[][3];
extern int s_PropWallMem[];
extern Prop *s_PropsDoCollisionsCanNotPush[300];
extern Prop *s_PropsDoCollisionsCanPush[300];
extern unsigned char tmpPickupData[2400];
extern int tmpPickupDataFramenum[20];
extern int tmpPickupDataProp[20];
extern int tmpPickupDataUsed[];

extern float propWallMin[];
extern const float propOriginalMin[];
extern const float propBoundsMin[];
extern float propWallFar[];
extern const float propKillDamage[];
extern int curgameparms[];
extern PropDef proptable[];
extern Prop *doors[];
extern int numdoors;
extern PlayerRecord *currentplayer;
extern PlayerRecord *players;
extern const char **languages[];
extern int numactivechars;
extern PickupCombo guncombos[];
extern unsigned char *chrinfo;
extern PdGun guns[];
extern PropWindow window;
extern Prop **roomprops;
extern float bd[];
extern float handicapmods[];
extern PdChrDef chrs[];
extern PdHud hudparms[];
extern float dualshockbulletdamage[][2];
extern Prop *escort[];
extern PdTeam propDamageTeams[];
extern PickupPad *levelpads;
extern DmaTag *gfxtag;
extern TexBuf *thistexbuf;
extern Prop *stageprop[4];
extern int bgNumRooms;
extern PickupGun pickupGuns[] __asm__("guns");
extern ChrTickGun chrTickGuns[] __asm__("guns");

/**
 * Start value of the wall maximum search.
 * @behavior Reads propWallMax. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the
 *     unsized declaration here keeps the original absolute load.
 * @return The value.
 */
static __inline__ float propWallMaxStart(void) {
    extern float propWallMax[];

    return propWallMax[0];
}

/**
 * Start value of the model space maximum search.
 * @behavior Reads propOriginalMax. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the
 *     unsized declaration here keeps the original absolute load.
 * @return The value.
 */
static __inline__ float propOriginalMaxStart(void) {
    extern const float propOriginalMax[];

    return propOriginalMax[0];
}

/**
 * Start value of the bounds maximum search.
 * @behavior Reads propBoundsMax. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the
 *     unsized declaration here keeps the original absolute load.
 * @return The value.
 */
static __inline__ float propBoundsMaxStart(void) {
    extern const float propBoundsMax[];

    return propBoundsMax[0];
}

/**
 * Start value of the nearest line hit search.
 * @behavior Reads propLineFar. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the
 *     unsized declaration here keeps the original absolute load.
 * @return The value.
 */
static __inline__ float propLineFarStart(void) {
    extern float propLineFar[];

    return propLineFar[0];
}

/**
 * Floor height reported when no prop floor is found.
 * @behavior Reads noPropFloor. The value sits 4 bytes past an 8 byte boundary, so it is defined as a scalar; the
 *     unsized declaration here keeps the original absolute load.
 * @return The value.
 */
static __inline__ float propNoFloorHeight(void) {
    extern const float noPropFloor[];

    return noPropFloor[0];
}

#endif
