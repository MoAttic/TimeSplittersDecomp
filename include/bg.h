#ifndef BG_H
#define BG_H


#include "bg_layout.h"
#include "mm_types.h"
/* The background collision tests of bg.c. */

int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit,
               float *normal, int *last, int mask, void *ignore, int *panes);
int isroomvisible(int room);
int isRoomVisibleByAnyPlayer(int room);
int bgRoomBBIntersectionNumRooms(float *bb);
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz);
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player);
void bgPreload(void);
void bgPreloadTextures(void);
void bgRestart(void);
void bgReset(void);
void bgEnd(void);
void bgGfx(void);
void bgGetRoomsTick(void);
int bgRoomGetLevel(int room);
int bgRoomBBIntersection(float *bb, int *rooms, int max);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
int bgWallBBIntersection(float *bb, int *rooms, int max);
void *bgGetFloors(int room);
void *bgGetWalls(int room);
BgVolume *bgGetVolume(int id);
void bgPortalDisable(int portal);
void bgPortalDisableFromRooms(int r1, int r2);
void bgPortalEnableFromRooms(int r1, int r2);
void bgPortalTick(void);
void bgPortalGfx(void);
void bgPortalRectGfx(void);
void bgVolumeGfx(void);
void bgFloorGfx(void);
void bgWallGfx(void);
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar);
void bgGlassSwipeTestRoom(int room, BgSwipeProp *prop, const float origin[3], const float middle[3], const float end[3]);
void bgGlassMoveTestRoom(int chrnum, int room, const float pos[3], const float dest[3], float height, float radius);
void bgProcessGlasshits(void *prop, int numhits, float *tint, float damage);
int bgAmountGlassLeft(void);
void bgTick(void);

extern const char bgLevelFileFormat[];
extern const float bgLineLimit[];
extern const BgLineVector bgLineUp[];
extern const BgPoint bgMaxStart;
extern const BgPoint bgMinStart;
extern int bgNumPortals;
extern int bgNumRooms;
extern int bgNumVolumes;
extern char bgTileObFormat[];
extern char bgTilePadFormat[];
extern float bottomfrac;
extern int freepointindex;
extern int glasshitreverse;
extern BgGlassHit glasshits[];
extern float leftfrac;
extern BgPortal **levelportals;
extern BgRoom *levelrooms;
extern void *leveltextures;
extern BgVolume *levelvolumes;
extern LightType lighttypes[];
extern int maxlevel[];
extern int numeachtile[21];
extern unsigned char port_levelrooms[][200];
extern int port_numrooms[];
extern void *portaldata;
extern float rightfrac;
extern BgRoomBB *roombb;
extern RoomData *roomdata[];
extern unsigned short roomseals[];
extern void *roomstack;
extern float topfrac;
extern BgClipVertex *tpd;

extern int bgNumRooms;
extern BgRoomBB *roombb;
extern void *portaldata;
extern void *leveltextures;
extern BgRoom *levelrooms;
extern BgPortal **levelportals;
extern BgVolume *levelvolumes;
extern int bgNumVolumes;
extern int bgNumPortals;
extern int bgNumPortals;
extern char bgfilename[] __asm__("bgfilename.168");
extern RoomPlayer *players;
extern int bgNumPortals;
extern GlassTextureBuffer *thistexbuf;
extern BgMoveChrInfo *chrinfo;
extern int glasshitreverse;
extern BgGameParms curgameparms;

extern BgRoomProps *bgRoomprops __asm__("roomprops");
extern int *bgCurrentplayer __asm__("currentplayer");
extern float bgTilerotang[] __asm__("tilerotang");
extern int bgTilepaddata[21] __asm__("tilepaddata");
extern char bgTilefilenames[21][64] __asm__("tilefilenames");
extern char bgTilepadfilenames[21][64] __asm__("tilepadfilenames");
extern float bgTilerotmtx[4][16] __asm__("tilerotmtx");
extern unsigned char *bgMmtempbuffer __asm__("mmtempbuffer");
extern BgInitialLight *bgRoomlightinitial __asm__("roomlightinitial");
extern int bgWindow[] __asm__("window");
extern GlassTag *bgGfxtag __asm__("gfxtag");
extern GWord bgStartucode[6][8] __asm__("startucode");
extern GWord bgUcode_loadrgba[6] __asm__("ucode_loadrgba");
extern GWord bgUcode_loadxyzw[6] __asm__("ucode_loadxyzw");
extern GWord bgUcode_loadst[6] __asm__("ucode_loadst");
extern GWord bgVif_load_mmtx[4] __asm__("vif_load_mmtx");
extern GWord bgVif_entry_loadm[4] __asm__("vif_entry_loadm");

#endif
