/* TimeSplitters (USA) v2.00, sound/music.c. */
typedef struct {
	int val;
	int pad[9];
} GameVar;

extern int sprintf(char *buf, const char *fmt, ...);
extern int stream_RPC(int cmd, int arg);
extern int stream_RPCinit(void);
extern int lvGetTuneNum(void);
extern GameVar gv_playmusic;
extern GameVar gv_musicvolume;
extern int lvlevelnum;

char *tunefilenames[32] __attribute__((section(".data"))) = {
	0,
	"host0:music/horror_tile_44.msc",
	"host0:music/industrial_tile_44_fx.msc",
	"host0:music/rocket_launch_site_44_fx3.msc",
	"host0:music/spaceport_tile44.msc",
	"host0:music/pause_44_fx.msc",
	"host0:music/alienship_44_fx3.msc",
	"host0:music/bank_44_fx2.msc",
	"host0:music/chinese_44_fx3.msc",
	"host0:music/graveyard_44_fx2.msc",
	"host0:music/launch_base_44_fx2.msc",
	"host0:music/mansion_44_fx_game.msc",
	"host0:music/planet_surface_44_fx3.msc",
	"host0:music/science_lab_44_fx2.msc",
	"host0:music/seaside_44_fx2.msc",
	"host0:music/tomb_44_fx.msc",
	"host0:music/urban_battlefield_44_fx.msc",
	"host0:music/building_site_44_fx3.msc",
	"host0:music/factory_44_fx2.msc",
	"host0:music/cyberden_edit.msc",
	"host0:music/nu_rocket_44_fx3.msc",
	"host0:music/options_44_fx.msc",
	"host0:music/sci_fi_03_44_fx_game.msc",
	"host0:music/compound_44_fx2.msc",
	"host0:music/backstreets_44_fx3.msc",
	"host0:music/mapmaker_44_fx.msc",
	"host0:music/supermarket_44_fx2.msc",
	"host0:music/frontend44_fx4.msc",
	0,
	0,
	0,
	0
};

char streamFilename[64] __attribute__((section(".data"))) = {0};

int tunenum __attribute__((section(".sdata"))) = 0;
static int musicstate __attribute__((section(".sdata"))) = 0;
static int musicopened __attribute__((section(".sdata"))) = 0;

static void musicOpen(int tune)
{
	if (tune) {
		sprintf(streamFilename, "cdrom0:\\MUSIC\\%d.MSC;1", tune + 1000);
		stream_RPC(0x8020, (int)streamFilename);
		musicopened = 1;
	}
}

static void musicClose(void)
{
	if (musicopened) {
		musicopened = 0;
		stream_RPC(48, 0);
	}
	tunenum = 0;
}

static int musicGetState(void)
{
	return musicstate;
}

static void musicStart(void)
{
	if (musicstate == 1) {
		stream_RPC(0x8060, 0);
	} else {
		stream_RPC(0x8050, 0);
	}
	musicstate = 2;
}

static void musicStop(void)
{
	if (stream_RPC(0x80e0, 0) == 20480) {
		stream_RPC(0x8070, 0);
		musicstate = 1;
	}
}

void musicPrintState(void)
{
}

int musicDefinitelyStopped(void)
{
	return stream_RPC(0x80e0, 0) == 0;
}

static void musicStopClose(void)
{
	if (stream_RPC(0x80e0, 0) == 20480) {
		stream_RPC(0x80f0, 0);
		musicstate = 0;
	}
	musicopened = 0;
	tunenum = 0;
}

void musicSetVol(int vol, int immediate)
{
	stream_RPC(immediate ? 192 : 176, (vol << 16) | vol);
}

void musicSetFrontEndVolume(void)
{
	int vol = (gv_musicvolume.val * 0x3fff) >> 4;
	if (!gv_playmusic.val) {
		vol = 0;
	}
	if (lvlevelnum == 0x66) {
		vol >>= 1;
	}
	musicSetVol((vol << 16) | vol, 0);
}

void musicMake(void)
{
	if (stream_RPCinit() >= 0) {
		stream_RPC(32752, 0);
		stream_RPC(0x8000, 0x60000);
	}
}

void musicRestart(void)
{
	tunenum = lvGetTuneNum();
	if (!gv_playmusic.val) {
		tunenum = 0;
	}
	if (tunenum) {
		musicOpen(tunenum);
		stream_RPC(128, 0);
		stream_RPC(129, 1);
		musicSetFrontEndVolume();
		musicStart();
	}
}

void musicReset(void)
{
	musicRestart();
}

void musicEnd(void)
{
	if (tunenum) {
		musicStopClose();
	}
}

void musicTick(void)
{
	static int destvol __attribute__((section(".sdata"))) = 0x3fff;
	static int curvol __attribute__((section(".sdata"))) = 0x3fff;
	if (!tunenum) {
		return;
	}
	if (curvol < destvol) {
		curvol += 256;
		if (curvol > destvol) {
			curvol = destvol;
		}
		musicSetVol((curvol << 16) | curvol, 1);
		return;
	}
	if (curvol <= destvol) {
		return;
	}
	curvol -= 256;
	if (curvol < destvol) {
		curvol = destvol;
	}
	musicSetVol((curvol << 16) | curvol, 1);
}

__asm__(".pushsection .rodata,\"a\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .sdata,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
