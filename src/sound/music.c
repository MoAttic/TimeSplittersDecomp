#include "../../include/music.h" /* TimeSplitters (USA) v2.00, sound/music.c. */
#include "../../include/music_layout.h"
#include "../../include/front_mpg.h"
#include "../../include/lv.h"
#include "../../include/streamrpc.h"
#include "../../include/sprintf.h"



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
 * Opens the disc music file of a tune on the stream server.
 *
 * @behavior For a non-zero tune, writes `cdrom0:\MUSIC\<tune+1000>.MSC;1` to streamFilename, sends
 *   stream command 0x8020 with it and marks the stream open. Tune 0 does nothing.
 * @param tune tune number; 0 means no music
 */
static void musicOpen(int tune)
{
	if (tune) {
		sprintf(streamFilename, "cdrom0:\\MUSIC\\%d.MSC;1", tune + 1000);
		streamRpc(0x8020, (int)streamFilename);
		musicopened = 1;
	}
}

/**
 * Closes the music stream and forgets the current tune.
 *
 * @behavior Sends stream command 48 only when a stream is marked open, clears the open mark, and
 *   always sets tunenum to 0.
 */
static void musicClose(void)
{
	if (musicopened) {
		musicopened = 0;
		streamRpc(48, 0);
	}
	tunenum = 0;
}

/**
 * Reports the recorded playback state of the music.
 *
 * @behavior Reads the local state without asking the stream server.
 * @return 0 when stopped or never started, 1 when paused, 2 after a start or resume
 */
static int musicGetState(void)
{
	return musicstate;
}

/**
 * Starts the music stream, resuming it if it was paused.
 *
 * @behavior Sends stream command 0x8060 when the state is paused (1) and 0x8050 otherwise, then
 *   records state 2.
 */
static void musicStart(void)
{
	if (musicstate == 1) {
		streamRpc(0x8060, 0);
	} else {
		streamRpc(0x8050, 0);
	}
	musicstate = 2;
}

/**
 * Pauses the music stream if the server reports it as playing.
 *
 * @behavior Queries status with command 0x80e0; only on status 0x5000 it sends command 0x8070 and
 *   records state 1. The tune and the stream stay open.
 */
static void musicStop(void)
{
	if (streamRpc(0x80e0, 0) == 20480) {
		streamRpc(0x8070, 0);
		musicstate = 1;
	}
}

/**
 * Empty retail stub of a music state printout.
 *
 * @behavior Does nothing and has no side effects.
 */
void musicPrintState(void)
{
}

/**
 * Asks the stream server whether the music has fully stopped.
 *
 * @behavior Sends status command 0x80e0 over RPC; changes no local state.
 * @return 1 when the server status is 0, else 0
 */
int musicDefinitelyStopped(void)
{
	return streamRpc(0x80e0, 0) == 0;
}

/**
 * Stops playback and marks the music stream as closed.
 *
 * @behavior When status command 0x80e0 returns 0x5000, sends command 0x80f0 and records state 0.
 *   Always clears the open mark and tunenum.
 * @note The close command 48 that musicClose sends is not sent here.
 */
static void musicStopClose(void)
{
	if (streamRpc(0x80e0, 0) == 20480) {
		streamRpc(0x80f0, 0);
		musicstate = 0;
	}
	musicopened = 0;
	tunenum = 0;
}

/**
 * Sends one music volume level to both channels.
 *
 * @behavior Packs `vol` into both halves of one word and sends it with stream command 192 when
 *   `immediate` is non-zero, else command 176.
 * @param vol volume of one channel; MUST fit 16 bits. An already packed pair of equal halves
 *   yields the same word.
 * @param immediate selects command 192 (non-zero) or 176 (zero)
 */
void musicSetVol(int vol, int immediate)
{
	streamRpc(immediate ? 192 : 176, (vol << 16) | vol);
}

/**
 * Applies the music volume chosen in the options.
 *
 * @behavior Scales gv_musicvolume by 0x3fff/16, uses 0 when gv_playmusic is off, halves the result
 *   on level 102, and sends it through musicSetVol with command 176.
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
 * Connects to the stream server and initialises it.
 *
 * @behavior Binds the stream RPC and, on success, sends command 0x7ff0 and then command 0x8000
 *   with value 0x60000. A failed bind is ignored.
 */
void musicMake(void)
{
	if (streamRpcInit() >= 0) {
		streamRpc(32752, 0);
		streamRpc(0x8000, 0x60000);
	}
}

/**
 * Starts the current level's tune from the beginning.
 *
 * @behavior Sets tunenum from lvGetTuneNum, or 0 when gv_playmusic is off. For a non-zero tune it
 *   opens the file, sends commands 128 (value 0) and 129 (value 1), applies the options volume and
 *   starts playback.
 * @note A previously open stream is not closed first.
 */
void musicRestart(void)
{
	tunenum = lvGetTuneNum();
	if (!gv_playmusic.val) {
		tunenum = 0;
	}
	if (tunenum) {
		musicOpen(tunenum);
		streamRpc(128, 0);
		streamRpc(129, 1);
		musicSetFrontEndVolume();
		musicStart();
	}
}

/**
 * Restarts the level music as part of a reset.
 *
 * @behavior Calls musicRestart and has the same side effects.
 */
void musicReset(void)
{
	musicRestart();
}

/**
 * Shuts the music down when a tune is selected.
 *
 * @behavior Calls musicStopClose if tunenum is non-zero, else does nothing.
 */
void musicEnd(void)
{
	if (tunenum) {
		musicStopClose();
	}
}

/**
 * Ramps the music volume toward its target, one step per call.
 *
 * @behavior When a tune is selected and the current level differs from the target, moves it 256
 *   units closer without overshooting and sends it with musicSetVol in immediate mode.
 * @note Both levels start at 0x3fff and nothing changes the target, so no volume is ever sent by
 *   this function.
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
