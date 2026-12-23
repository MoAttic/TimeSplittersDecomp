#ifndef MM_DIALOGS_H
#define MM_DIALOGS_H

#include "mm_dialogs_layout.h"

void mmDialogsSetCurLightCol(int col);
int mmDialogsGetCurLightColRGB(void);
void mmResetCursorPos(void);
void zoomtilePreload(void);
void zoomtileReset(void);
void mmSetpadicon(int **z);
void zoomtileWindow(int x, int y, int w);
float zoomtileSizeToDist(int type);
void zoomtileTick(void);
void zoomtileGfx(void);
void mmStartMainDialog(void);
void mmStartZoomTileView(ZtObj *o);
void mmDialogsMake(void);
void mmDialogsReset(void);

extern void *circleprop;
extern char colourBackText[];
extern int curlightcol;
extern CursorPos cursorstack[10];
extern int cursorstackpos;
extern int custompalette[];
extern char dialogExit[];
extern int firsttile;
extern void *iconobs[];
extern float lastrotydir;
extern float lighthue;
extern MmPalette lightpalette;
extern float lightsaturation;
extern float lightvolume;
extern char mainArmour[];
extern char mainDrops[];
extern char mainHealth[];
extern char mainItems[];
extern char mainOther[];
extern char mainSpecial[];
extern char mainStarts[];
extern char mapmakercolour_page[];
extern char mapmakermain_page[];
extern NtInfo nt_center;
extern NtInfo nt_editmodeoff;
extern NtInfo nt_editmodeon;
extern NtInfo nt_listbg;
extern NtInfo nt_listoff;
extern NtInfo nt_liston;
extern NtInfo nt_nextpage;
extern int numpadinfo;
extern PadInfo padinfo[64];
extern int teamRows[][2];
extern void *tileprops[];
extern float tilerotyinc;
extern unsigned int zoomdestframes;
extern char zoomtileObFmt[];
extern char zoomtilePadFmt[];
extern char zoomtileStrClear[];
extern char zoomtileStrCopy[];
extern char zoomtileStrExit[];
extern char zoomtileStrPlace[];
extern char zoomtile_page[];
extern int zoomtiledest[];
extern int zoomtileflags;
extern int zoomtilenum;
extern float zoomtileroty;
extern int zoomtilewcx;
extern int zoomtilewcy;
extern int zoomtilewh;
extern int zoomtileww;

extern Tile *tiles[];
extern int w_w;
extern int w_h;
extern char tilefilenames[][64];
extern char tilepadfilenames[][64];
extern ZtPropDef proptable[];
extern void *zoomtileobj_v __asm__("zoomtileobj");
extern ZoomPlayer *currentplayer;
extern int editlevel;
extern StartLabel disp_padactstart[];
extern float tilerotang[];

extern unsigned int editflags;
extern unsigned char lighttype;
extern unsigned char lightphase;
extern char countFmt[], noCount[];

extern CursorType mmDialogsMmcursor __asm__("mmcursor");
extern DialogFrontState *mmDialogsFront __asm__("front");
extern NtWindow mmDialogsWindow __asm__("window");
extern NtFont *mmDialogsCurfont __asm__("curfont");
extern unsigned char mmDialogsFontflags __asm__("fontflags");
extern int menuitem_bigfont;
extern int menuitem_normalfont;
extern unsigned char mmDialogsFlashalpha __asm__("flashalpha");
extern int **mmDialogsAimpadinfo __asm__("aimpadinfo");
extern void *mmDialogsTilepaddata[] __asm__("tilepaddata");
extern int tickframenum;
extern float zoomtiletilt;
extern float zoomtiledist;
extern float flexcam[];
extern float mmDialogsG_SinTable[] __asm__("g_SinTable");
extern Tile tileset1[];
extern unsigned char mmDialogsQuickflash __asm__("quickflash");
extern int w_x;
extern int w_y;
extern Brick *mmDialogsMapobjects __asm__("mapobjects");
extern int m_x;
extern int m_y;
extern int scale_mtowx;
extern int scale_mtowy;
extern int scale_wtomx;
extern int scale_wtomy;
extern int editmode;
extern int numtiles;
extern ZtItemDef mmDialogsItemdefs[] __asm__("itemdefs");
extern int mmDialogsMenuitem_fgcol __asm__("menuitem_fgcol");
extern int mmDialogsMenuitem_bgcol __asm__("menuitem_bgcol");
extern int pagemargins[];
extern void *mmDialogsUsedobj __asm__("usedobj");
extern int button_text[];
extern unsigned short mmDialogsPadactcuritem __asm__("padactcuritem");
extern ZtObj *mmDialogsZoomtileobj __asm__("zoomtileobj");

#ifdef VERSION_US_1_1
extern char *mmDialogsEditmode_desc[] __asm__("editmode_desc");
#endif
#if !(defined(VERSION_US_1_1))
extern short mmDialogsEditmode_desc[] __asm__("editmode_desc");
#endif

#endif
