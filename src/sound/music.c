#include "../../include/music.h" /* TimeSplitters (USA) v2.00, sound/music.c. */
#include "../../include/music_layout.h"

extern int sprintf(char *buf, const char *fmt, ...);
extern int stream_RPC(int cmd, int arg);
extern int stream_RPCinit(void);
extern int lvGetTuneNum(void);
extern MusicGameVar gv_playmusic;
extern MusicGameVar gv_musicvolume;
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

/**
 * Opens a music stream file on the disc by tune number.
 *
 * @param tune Tune number, 0 for none.
 * @note The file is named after the tune number plus 1000 and the stream state is marked open.
 */
static void musicOpen(int tune)
{
	if (tune) {
		sprintf(streamFilename, "cdrom0:\\MUSIC\\%d.MSC;1", tune + 1000);
		stream_RPC(0x8020, (int)streamFilename);
		musicopened = 1;
	}
}

/**
 * Closes the open music stream and clears the current tune.
 */
static void musicClose(void)
{
	if (musicopened) {
		musicopened = 0;
		stream_RPC(48, 0);
	}
	tunenum = 0;
}

/**
 * Gets the music state flag.
 *
 * @return 1 when the stream was paused, else 0.
 */
static int musicGetState(void)
{
	return musicstate;
}

/**
 * Starts or resumes the music stream.
 *
 * @note Uses a resume command when the state is paused and a start command otherwise.
 */
static void musicStart(void)
{
	if (musicstate == 1) {
		stream_RPC(0x8060, 0);
	} else {
		stream_RPC(0x8050, 0);
	}
	musicstate = 2;
}

/**
 * Pauses the music stream when it is playing.
 */
static void musicStop(void)
{
	if (stream_RPC(0x80e0, 0) == 20480) {
		stream_RPC(0x8070, 0);
		musicstate = 1;
	}
}

/**
 * Empty stub of the music state printout.
 */
void musicPrintState(void)
{
}

/**
 * Asks the stream server whether the music has fully stopped.
 *
 * @return 1 when stopped, else 0.
 */
int musicDefinitelyStopped(void)
{
	return stream_RPC(0x80e0, 0) == 0;
}

/**
 * Stops the music stream when playing and closes it.
 */
static void musicStopClose(void)
{
	if (stream_RPC(0x80e0, 0) == 20480) {
		stream_RPC(0x80f0, 0);
		musicstate = 0;
	}
	musicopened = 0;
	tunenum = 0;
}

/**
 * Sets the music volume of both channels.
 *
 * @param vol Volume with the left channel in the high half and the right in the low half.
 * @param immediate Non zero to apply at once instead of fading.
 */
void musicSetVol(int vol, int immediate)
{
	stream_RPC(immediate ? 192 : 176, (vol << 16) | vol);
}

/**
 * Sets the music volume from the options, with the music switch able to mute it.
 */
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

/**
 * Connects to the stream server and sets its initial mode.
 */
void musicMake(void)
{
	if (stream_RPCinit() >= 0) {
		stream_RPC(32752, 0);
		stream_RPC(0x8000, 0x60000);
	}
}

/**
 * Chooses the tune of the level and starts it, unless music is switched off.
 */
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

/**
 * Resets the music, which is the same work as a restart.
 */
void musicReset(void)
{
	musicRestart();
}

/**
 * Stops and closes the music when a tune is playing.
 */
void musicEnd(void)
{
	if (tunenum) {
		musicStopClose();
	}
}

/**
 * Fades the music volume toward its target each frame.
 */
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
