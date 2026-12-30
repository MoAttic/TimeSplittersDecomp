/* TimeSplitters (USA) v2.00, sound/sound.c. */
#include "../../include/types.h"
#include "../../include/front_mpg.h"
#include "../../include/libm_math.h"
#include "../../include/lv.h"
#include "../../include/sound_layout.h"
#include "../../include/sound.h"
#include "../../include/matrix.h"
/**
 * Allocation cursor of one region of sound memory.
 * @behavior soundbuffers holds five; soundLoad and the delayed sound loader place data at cur of the selected one.
 * @invariant cur and rem MUST move together; soundResetBuffer restores both.
 */
typedef struct {
    /** First sound memory address of the region. */
    u32 start;
    /** Length of the region in bytes. */
    u32 size;
    /** Address the next load is written to. */
    u32 cur;
    /** Bytes left after the loads so far; not checked before a load. */
    u32 rem;
} SoundBuffer;
#include "../../include/rnd.h"
/**
 * One queued sound driver command.
 * @behavior soundBatchAdd fills soundbatch with these and soundBatchExec sends the array to the IOP.
 */
typedef struct {
    /** Batch function code; 1, 2 and 3 are used by this unit. */
    u16 cmd;
    /** Register selector, including the core and voice bits. */
    u16 reg;
    /** Value to write. */
    u32 val;
} SoundBatchEntry;
#include "../../include/sound.h"
/**
 * State of one looping sound voice.
 * @behavior soundStartLoopRange fills one of loopsounds; soundTick recomputes the volume of each positional one.
 */
typedef struct {
    /** The sound table entry that is playing. */
    void *snd;
    /** 1 when the loop has a position and its volume is updated each frame. */
    int active;
    /** World position, copied at the start. */
    float pos[3];
    /** Fade distance for the volume updates. */
    float dist;
} LoopSound;
#include "../../include/timer.h"
/**
 * One sound waiting to start after a countdown.
 * @behavior soundDelayStartEx claims one of delaysounds; soundTick advances its state until the sound plays.
 * @invariant A slot is free only while active and delay are both 0.
 */
typedef struct {
    /** State: 0 idle, 1 counting down, 2 to 5 loading the sound, 6 ready to play. */
    int active;
    /** Sound number. */
    int snd;
    /** Nonzero when pos holds a position. */
    u16 haspos;
    /** Hold flag that keeps the slot reserved; it is not a time. */
    u16 delay;
    /** World position, used when haspos is set. */
    float pos[3];
    /** Ticks left before the start; it is not a volume. */
    int vol;
    /** Channel soundStart returned, or -1 before the start. */
    int ch;
} DelaySound;




void soundRestart(void);
void soundLoad(int snd);

int sceSifInitIopHeap(void);
int sceSifAllocIopHeap(int size);
void exit(int code);
int sceSdRemoteInit(void);
int sceSdRemote(int mode, int cmd, ...);
int sceSdTransToIOP(void *src, int dst, int size, int flag);
void preloadAddFile(u32 name, int flag);
SoundPreloadFile *preloadGetFile(u32 name);
void soundRestartAfter(void);

int soundStartRange(int snd, float *pos, int range, float dist);
int soundStartLoopRange(int snd, float *pos, float dist);


int soundsplayed_buf[100] __attribute__((section(".bss")));
SoundBuffer soundbuffers[5] __attribute__((section(".bss")));
LoopSound loopsounds[6] __attribute__((section(".bss")));
DelaySound delaysounds[10] __attribute__((section(".bss")));
static u8 delaysounds_pad[16] __attribute__((section(".bss")));
SoundBatchEntry soundbatch[200] __attribute__((section(".bss")));

SoundBuffer *thissoundbuf __attribute__((section(".sdata"))) = &soundbuffers[0];
int transinprogress __attribute__((section(".sdata"))) = 0;
int lastannounce __attribute__((section(".sdata"))) = -1;
int announcecountdown __attribute__((section(".sdata"))) = -1;
int sound_core __attribute__((section(".sdata"))) = -1;
int sound_voice __attribute__((section(".sdata"))) = -1;
int soundbatchlen __attribute__((section(".sdata"))) = 0;

/** Storage of s_sdata_fltmax, FLT_MAX, the start value of the nearest player search.
 *  A scalar keeps its 4-byte alignment, which an array definition would raise to 8.
 *  sound.h declares the array name, which the end of this file asks for. */
static float s_fltmaxStorage __attribute__((section(".sdata"))) = 3.4028234663852886e+38f;
static int s_demandbuf __attribute__((section(".sdata"))) = 0;
static int s_c __attribute__((section(".sdata"))) = 0;
static int s_v __attribute__((section(".sdata"))) = 11;
static int s_lastsoundframenum __attribute__((section(".sdata"))) = -1;
static int s_numsounds __attribute__((section(".sdata"))) = 0;

int ioploadbuf __attribute__((section(".sbss")));
int iopcmdbuf __attribute__((section(".sbss")));
int numloopsounds __attribute__((section(".sbss")));

/**
 * Sets up the IOP buffers and the sound driver at boot.
 *
 * @behavior Initialises the IOP heap, allocates the 0x40000 byte load buffer and the 1600 byte
 *   command buffer, starts the remote sound driver and issues its initial setup calls.
 * @note Calls exit(-1) when either IOP allocation fails.
 */
void soundMake(void) {
    int p;
    sceSifInitIopHeap();
    p = sceSifAllocIopHeap(0x40000);
    ioploadbuf = p;
    if (p < 0) exit(-1);
    p = sceSifAllocIopHeap(1600);
    iopcmdbuf = p;
    if (p < 0) exit(-1);
    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    sceSdRemote(1, 0x8070, 10, 2048);
}

/**
 * Chooses the sound memory buffer that later loads fill.
 *
 * @behavior Sets thissoundbuf.
 * @param idx buffer index, 0 to 4; not range checked
 */
void soundSelectBuffer(int idx) {
    thissoundbuf = &soundbuffers[idx];
}

/**
 * Empties one sound memory buffer for reuse.
 *
 * @behavior Sets the buffer's write position to its start and its remaining space to its size.
 *   Loaded entries keep their addresses.
 * @param idx buffer index, 0 to 4; not range checked
 */
void soundResetBuffer(int idx) {
    SoundBuffer *b = &soundbuffers[idx];
    b->cur = b->start;
    b->rem = b->size;
}

/**
 * Defines the sound memory span of a buffer and empties it.
 *
 * @behavior Stores the start and size of the span and resets the buffer.
 * @param idx buffer index, 0 to 4; not range checked
 * @param start first sound memory address of the span
 * @param end address just past the span; MUST NOT be below `start`
 */
void soundCreateBuffer(int idx, u32 start, u32 end) {
    SoundBuffer *b = &soundbuffers[idx];
    b->start = start;
    b->size = end - start;
    soundResetBuffer(idx);
}

/**
 * Effect settings of one sound core, as the remote driver reads them.
 * @behavior soundRestart fills one and passes its address to sceSdRemote for each core.
 * @note soundRestart sets only mode and the two depths.
 */
typedef struct {
	/** Core the settings belong to. */
	u32 core;
	/** Effect type and clear flags. */
	u32 mode;
	/** Left effect return level. */
	short depthLeft;
	/** Right effect return level. */
	short depthRight;
	/** Delay time of the echo effects. */
	u32 delay;
	/** Feedback level of the echo effects. */
	u32 feedback;
} SoundEffectAttr;

void soundAddPreLoad(int snd);

/**
 * Returns the sound system to its start-of-level state.
 *
 * @behavior Frees all delayed and loop sound slots, clears the transfer flag, keys off and
 *   reconfigures both sound cores, queues the preload of special sounds tagged for this level and
 *   resets the announcer.
 * @note The command batch and the voice rotation are not reset.
 */
void soundRestart(void)
{
	int i;
	DelaySound *delayed = delaysounds;
	SoundEffectAttr effect;

	for (i = 0; i < 10; i++, delayed++) {
		delayed->active = 0;
		delayed->delay = 0;
	}
	transinprogress = 0;
	numloopsounds = 0;
	for (i = 0; i < 2; i++) {
		sceSdRemote(1, 0x8030, i | 0x1600, 0xffffff);
		sceSdRemote(1, 0x8050, i | 0x1d00, i ? 0x1fffff : 0x1dffff);
		sceSdRemote(1, 0x8070, i | 2, 1);
		sceSdRemote(1, 0x8010, i | 0xb80, 0);
		sceSdRemote(1, 0x8010, i | 0xc80, 0);
		sceSdRemote(1, 0x8010, i | 0x980, 0x3fff);
		sceSdRemote(1, 0x8010, i | 0xa80, 0x3fff);
		effect.depthLeft = 0;
		effect.depthRight = 0;
		effect.mode = 0x105;
		sceSdRemote(1, 0x8130, i, &effect);
	}
	for (i = 0; i < 1215; i++) {
		u16 flags = soundtab[i].flags;
		if (flags & 0x10) {
			if (flags & 8) {
				if ((flags >> 8) == lvlevelnum) {
					soundAddPreLoad(i);
				}
			}
		}
	}
	lastannounce = -1;
	announcecountdown = -1;
}
/**
 * Lays out sound memory for a new level and forgets loaded sounds.
 *
 * @behavior Creates buffers 0 to 2 with a level 102 layout, or buffers 0 to 3 otherwise, clears
 *   every entry's sound address and preload mark, then calls soundRestart.
 * @note Buffer 3 lies inside the address span of buffer 0.
 */
void soundReset(void) {
    int i;
    if (lvlevelnum == 102) {
        soundCreateBuffer(0, 20496, 0x138000);
        soundCreateBuffer(1, 0x138000, 0x178000);
        soundCreateBuffer(2, 0x178000, 0x1b8000);
    } else {
        soundCreateBuffer(0, 20496, 0x1a8000);
        soundCreateBuffer(1, 0x1a8000, 0x1b0000);
        soundCreateBuffer(2, 0x1b0000, 0x1b8000);
        soundCreateBuffer(3, 0x168000, 0x1a8000);
    }
    for (i = 0; i < 1215; i++) {
        SoundEntry *s = &soundtab[i];
        s->bufOffset = 0;
        s->flags &= ~0x80;
    }
    soundRestart();
}

/**
 * Empty retail hook for work after a sound restart.
 *
 * @behavior Does nothing and has no side effects.
 */
void soundRestartAfter(void) {
}

/**
 * Binds preloaded file data to the sound entries that asked for it.
 *
 * @behavior For each entry with preload mark 0x80 copies the file's data address and size from the
 *   preload system; zeroes both on every other entry. Then calls soundRestartAfter.
 * @hazard The preload lookup result is not checked for null.
 */
void soundResetAfter(void) {
    int i;
    for (i = 0; i < 1215; i++) {
        SoundEntry *s = &soundtab[i];
        if (s->flags & 0x80) {
            SoundPreloadFile *f = preloadGetFile(s->file);
            s->data = (u32)f->arg;
            s->size = f->loaded.size;
        } else {
            s->data = 0;
            s->size = 0;
        }
    }
    soundRestartAfter();
}
/**
 * Loads the sounds a level needs into sound memory.
 *
 * @behavior Loads nothing on level 104. On levels 101 to 103 and 105 loads entries flagged 4. On
 *   other levels loads entries with none of flags 1, 2, 8 and 16, plus flag 8 entries without flag
 *   16 whose level byte matches.
 * @note Every load is immediate and blocking, into the currently selected buffer.
 */
void soundPreload(void) {
    int i;
    if (lvlevelnum == 104) {
        return;
    }
    if ((lvlevelnum >= 101 && lvlevelnum <= 103) || lvlevelnum == 105) {
        for (i = 0; i < 1215; i++) {
            SoundEntry *s = &soundtab[i];
            if (s->flags & 4) {
                soundLoad(i);
            }
        }
    } else {
        for (i = 0; i < 1215; i++) {
            SoundEntry *s = &soundtab[i];
            u32 flags = s->flags;
            if (!(flags & 0x1b)) {
                soundLoad(i);
                flags = s->flags;
            }
            if (flags & 8) {
                if (!(flags & 0x10) && (flags >> 8) == lvlevelnum) {
                    soundLoad(i);
                }
            }
        }
    }
}

/**
 * Silences both sound cores when a level ends.
 *
 * @behavior Issues a remote key-off for all 24 voices of each core.
 */
void soundEnd(void) {
    sceSdRemote(1, 0x8030, 5632, 0xffffff);
    sceSdRemote(1, 0x8030, 5633, 0xffffff);
}

/**
 * Forces later sound starts onto one voice.
 *
 * @behavior Stores the override used by soundStartRange. A negative voice restores automatic
 *   rotation.
 * @param core sound core, 0 or 1; -1 with `voice` -1
 * @param voice voice on that core, 0 to 23, or -1 to remove the override
 * @note Callers SHOULD remove the override with (-1, -1) after their start.
 */
void soundSetChannel(int core, int voice) {
    sound_core = core;
    sound_voice = voice;
}

/**
 * Queues one sound register command for the next batch.
 *
 * @behavior Writes the entry to soundbatch through the uncached address mirror and advances the
 *   count.
 * @param cmd batch function code; 1, 2 and 3 are used in this file
 * @param reg register selector including core and voice bits
 * @param val value to write
 * @note The command is silently dropped when 200 are already queued.
 */
void soundBatchAdd(u16 cmd, u16 reg, u32 val) {
    int n = soundbatchlen;
    if (n < 200) {
        SoundBatchEntry *e = (SoundBatchEntry *)((u32)&soundbatch[n] | 0x20000000);
        e->cmd = cmd;
        e->reg = reg;
        e->val = val;
        soundbatchlen = n + 1;
    }
}

/**
 * Sends the queued sound commands to the IOP for execution.
 *
 * @behavior When the batch is not empty, copies it to the IOP command buffer and asks the driver
 *   to process it. The count is left unchanged; callers MUST reset it with soundBatchReset.
 */
void soundBatchExec(void) {
    int n = soundbatchlen;
    if (n > 0) {
        sceSdTransToIOP(soundbatch, iopcmdbuf, ((u32)(n * 8 + 15)) & 0xfffffff0, 1);
        sceSdRemote(0, 0x80b0, iopcmdbuf, 0, soundbatchlen);
    }
}

/**
 * Discards all queued sound commands.
 *
 * @behavior Sets the batch count to 0.
 */
void soundBatchReset(void) {
    soundbatchlen = 0;
}







/**
 * Computes a sound's stereo volume from the listeners' positions.
 *
 * @behavior Starts at `range` and adds the entry volume percentage of the headroom up to 8191,
 *   faded linearly over the distance to the nearest player. With one player it pans by the sound's
 *   direction in the view. Both sides are then scaled by the sound option volume (n/16).
 * @param entry sound definition; its rangeScale field is the volume percentage
 * @param pos world position, or null for full, centred, unfaded volume
 * @param left receives the left volume
 * @param right receives the right volume
 * @param dist distance at which the faded part reaches zero; MUST be positive when `pos` is set
 * @param range volume floor, 0 to 8191, that distance does not reduce
 * @note `left` and `right` are not written when `pos` is set and no player distance is below
 *   FLT_MAX.
 * @hazard Panning divides by the horizontal distance to the sound with no zero check.
 */
void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range)
{
    float delta[4];
    float nearest;
    float d, sq;
    int i;
    nearest = s_sdata_fltmax[0];
    if (pos) {
        for (i = 0; i < lvnumplayers; i++) {
            delta[0] = pos[0] - players[i].eye[0];
            delta[1] = pos[1] - players[i].eye[1];
            delta[2] = pos[2] - players[i].eye[2];
            sq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
            if (sq < nearest)
                nearest = sq;
        }
        if (nearest == s_sdata_fltmax[0])
            return;
        d = sqrtf(nearest);
        if (d > dist)
            d = dist;
        range += (int)((entry->rangeScale / 100.0f) * (8191 - range) * ((dist - d) / dist));
    } else {
        range += (int)((entry->rangeScale / 100.0f) * (8191 - range));
    }
    *left = range;
    *right = range;
    if (pos && lvnumplayers == 1 && ((SoundPlayer *)currentplayer)->viewMatrix) {
        float dx;
        float pan;
        matrixVecRotAligned((float (*)[4])((SoundPlayer *)currentplayer)->viewMatrix, delta);
        d = sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);
        dx = delta[0];
        pan = dx / d;
        if (pan > 0.0f) {
            /* Fakematch: nobody reads dx after this clamp. It leaves no code and only steers the register choice. */
            if (dx < 0)
                dx = 0;
            *left = range * (1.0f - pan);
        } else {
            *right = pan * range + range;
        }
    }
    *left = (*left * gv_soundvolume[0]) >> 4;
    *right = (*right * gv_soundvolume[0]) >> 4;
}



int soundDelayStartEx(int snd, float *pos, int vol, int delay);
/**
 * Plays a random level announcer line at random intervals.
 *
 * @behavior Counts down by updateframesi from a random 0 to 40 second delay, then on levels 10,
 *   11, 12, 16, 18 and 27 queues a line different from the last one and records it. Other levels
 *   record -1 and play nothing.
 * @note The delay uses 60 frames per second, or 50 on eu.
 * @bug A countdown that ends on exactly 0 is not re-rolled, so the next call queues a second line
 *   at once.
 */
void announceTick(void)
{
	int snd = lastannounce;
	if (announcecountdown < 0) {
#ifdef VERSION_EU
		announcecountdown = (int)(((float)newrnd() * 2.3283064e-10f + 0.5f) * 40.0f) * 50;
#else
		announcecountdown = (int)(((float)newrnd() * 2.3283064e-10f + 0.5f) * 40.0f) * 60;
#endif
	}
	announcecountdown -= updateframesi;
	if (announcecountdown > 0) {
		return;
	}
	if (lvlevelnum == 27) {
		while (snd == lastannounce) {
			snd = newrnd() % 26 + 302;
		}
	} else if (lvlevelnum == 18) {
		while (snd == lastannounce) {
			snd = newrnd() % 13 + 328;
		}
	} else if (lvlevelnum == 16) {
		while (snd == lastannounce) {
			snd = newrnd() % 16 + 341;
		}
	} else if (lvlevelnum == 12) {
		while (snd == lastannounce) {
			snd = newrnd() % 24 + 357;
		}
	} else if (lvlevelnum == 10) {
		while (snd == lastannounce) {
			snd = newrnd() % 2 + 381;
		}
	} else if (lvlevelnum == 11) {
		while (snd == lastannounce) {
			snd = newrnd() % 2 + 383;
		}
	} else {
		snd = -1;
	}
	if (snd >= 0) {
		soundDelayStartEx(snd, 0, 0, 0);
	}
	lastannounce = snd;
}

void *fileGetMem(u32 name);
int soundStart(int snd, float *pos);

void soundBatchAdd(u16 cmd, u16 reg, u32 val);
void soundBatchExec(void);
void soundBatchReset(void);
/**
 * Runs the per-frame sound update.
 *
 * @behavior Ticks the announcer, advances each delayed sound through waiting, on-demand transfer
 *   and start, refreshes the volume of positional loops, then sends and clears the command batch.
 * @note Sounds flagged 2 or 16 are streamed into sound memory just before playing; only one
 *   transfer runs at a time.
 * @bug A streamed sound of size 0 or less frees its slot without clearing transinprogress,
 *   blocking later transfers until soundRestart.
 * @hazard A streamed file that fileGetMem cannot find still starts a transfer from a null pointer.
 */
void soundTick(void)
{
	int i;
	DelaySound *d;
	void *mem;
	int left, right;
	announceTick();
	for (i = 0; i < 10; i++) {
		d = &delaysounds[i];
		switch (d->active) {
		case 0:
			break;
		case 1:
			if ((d->vol -= tickframesi) > 0) {
				break;
			}
			if (soundslots[d->snd].flags & 0x12) {
				d->active = 2;
			} else {
				d->active = 6;
			}
			break;
		case 2:
			if (transinprogress) {
				break;
			}
			transinprogress = 1;
			if (soundslots[d->snd].data == 0) {
				mem = fileGetMem(soundslots[d->snd].file);
				if (mem) {
					soundslots[d->snd].data = mem;
					soundslots[d->snd].size = fileSize(soundslots[d->snd].file);
				} else {
					d->delay = 0;
				}
			}
			sceSdTransToIOP(soundslots[d->snd].data, ioploadbuf, soundslots[d->snd].size + 64, 1);
			d->active = 3;
			break;
		case 3:
			d->active = 4;
			break;
		case 4:
			if (soundslots[d->snd].flags & 0x10) {
				soundSelectBuffer(3);
				soundResetBuffer(3);
			} else {
				s_demandbuf = 1 - s_demandbuf;
				soundSelectBuffer(s_demandbuf + 1);
				soundResetBuffer(s_demandbuf + 1);
			}
			soundslots[d->snd].bufOffset = thissoundbuf->cur;
			if (soundslots[d->snd].size <= 0) {
				d->active = 0;
			} else {
				sceSdRemote(1, 0x80d0, 1, 0, ioploadbuf + 64, soundslots[d->snd].bufOffset, soundslots[d->snd].size);
				d->active = 5;
			}
			soundSelectBuffer(0);
			break;
		case 5:
			if (lvlevelnum == 102) {
				sceSdRemote(1, 0x80f0, 1, 1);
			}
			transinprogress = 0;
			d->active = 6;
			break;
		case 6:
			if (soundslots[d->snd].flags & 2) {
				soundSetChannel(0, s_demandbuf ? 2 : 3);
			} else if (soundslots[d->snd].flags & 0x10) {
				soundSetChannel(0, 4);
			}
			d->ch = soundStart(d->snd, d->haspos ? d->pos : 0);
			if (soundslots[d->snd].flags & 0x12) {
				soundSetChannel(-1, -1);
			}
			d->active = 0;
			break;
		}
	}
	for (i = 0; i < numloopsounds; i++) {
		LoopSound *l = &loopsounds[i];
		if (l->active) {
			soundCalcVol(l->snd, l->pos, &left, &right, l->dist, 0);
			soundBatchAdd(1, (i + 5) << 1, left);
			soundBatchAdd(1, ((i + 5) << 1) | 0x100, right);
		}
	}
	soundBatchExec();
	soundBatchReset();
}
int fileSize(u32 name);
int fileLoadTo(u32 name, void *dst, int size);
void sceSifWriteBackDCache(void *addr, int size);
void InvalidDCache(void *start, void *end);
void bcopy(const void *src, void *dst, int n);
/**
 * Loads one sound into the selected sound memory buffer.
 *
 * @behavior Returns at once if the entry already has a sound address. Otherwise reads the file
 *   through scratchbuffer, drops its 64 byte header, pads the body to 64 bytes, uploads it through
 *   the IOP, waits for the transfer and records address and size.
 * @param snd sound number, 0 to 1214
 * @note Padding repeats the last 16 bytes; a body length that is not a multiple of 16 never
 *   terminates the loop.
 * @hazard The buffer's remaining space is not checked.
 */
void soundLoad(int snd)
{
	int size, aligned, len;
	u8 *data;
	volatile int i, j;
	if (soundtab[snd].bufOffset != 0) {
		return;
	}
	size = fileSize(soundtab[snd].file);
	aligned = (size + 63) & 0xffffffc0;
	sceSifWriteBackDCache(scratchbuffer, aligned);
	InvalidDCache(scratchbuffer, scratchbuffer + aligned);
	fileLoadTo(soundtab[snd].file, scratchbuffer, size);
	len = size - 64;
	data = scratchbuffer + 64;
	while (len & 0x3f) {
		bcopy(data + len - 16, data + len, 16);
		len += 16;
	}
	sceSifWriteBackDCache(data, len);
	sceSdTransToIOP(data, ioploadbuf, len, 1);
	soundtab[snd].bufOffset = thissoundbuf->cur;
	soundtab[snd].size = len;
	thissoundbuf->cur += len;
	thissoundbuf->rem -= len;
	sceSdRemote(1, 0x80d0, 1, 0, ioploadbuf, soundtab[snd].bufOffset, len);
	sceSdRemote(1, 0x80f0, 1, 1);
	for (i = 0; i < 1000000; i++) {
		j = i * i;
	}
}

/**
 * Queues a key-off for one voice.
 *
 * @behavior Adds a batch command; the voice stops when the batch is next executed.
 * @param ch channel as returned by soundStart: core in bit 0, voice in the bits above
 */
void soundStop(int ch) {
    soundBatchAdd(2, 0x1600 | (ch & 1), 1 << (ch >> 1));
}

/**
 * Releases a delayed sound slot and stops its voice if started.
 *
 * @behavior Stops the recorded channel when one exists and clears the slot's hold flag.
 * @param idx slot returned by soundDelayStartEx, or negative to do nothing
 * @bug A sound still counting down stays active and will play anyway.
 */
void soundDelayStop(int idx) {
    if (idx >= 0) {
        if (delaysounds[idx].ch >= 0) {
            soundStop(delaysounds[idx].ch);
        }
        delaysounds[idx].delay = 0;
    }
}

/**
 * Plays a sound with the standard volume floor and fade distance.
 *
 * @behavior Calls soundStartRange with floor 1024 and distance 50.
 * @param snd sound number, 0 to 1214
 * @param pos world position, or null for a non-positional sound
 * @return the channel used, or -1 when the sound was not started
 */
int soundStart(int snd, float *pos) {
    return soundStartRange(snd, pos, 1024, 50.0f);
}

/**
 * Hands out the next voice of the one-shot rotation.
 *
 * @behavior Returns the current core and voice, then advances through voices 11 to 23 of core 0
 *   and 0 to 23 of core 1. A voice still playing is not skipped.
 * @param pc receives the core, 0 or 1
 * @param pv receives the voice number
 */
void getNextChannel(int *pc, int *pv) {
    *pc = s_c;
    *pv = s_v;
    if (++s_v >= 24) {
        if (++s_c >= 2) {
            s_c = 0;
        }
        s_v = (s_c != 0) ? 0 : 11;
    }
}



/**
 * Plays a one-shot sound with a chosen volume floor and fade distance.
 *
 * @behavior Refuses when sound is off, the sound was already requested this frame, or it is not
 *   loaded. Otherwise queues volume, pitch, envelope, address and key-on commands on the override
 *   or next rotation voice.
 * @param snd sound number, 0 to 1214; not range checked
 * @param pos world position, or null for a non-positional sound
 * @param range volume floor passed to soundCalcVol, 0 to 8191
 * @param dist fade distance passed to soundCalcVol
 * @return the channel as core | voice << 1, or -1 when refused
 */
int soundStartRange(int snd, float *pos, int range, float dist)
{
	SoundEntry *entry = &soundtab[snd];
	int core;
	int voice;
	int left;
	int right;
	int i;

	if (!gv_playsound[0]) {
		return -1;
	}
	if (tickframenum != s_lastsoundframenum) {
		s_lastsoundframenum = tickframenum;
		s_numsounds = 0;
	} else {
		for (i = 0; i < s_numsounds; i++) {
			if (soundsplayed_buf[i] == snd) {
				return -1;
			}
		}
	}
	if (s_numsounds < 100) {
		soundsplayed_buf[s_numsounds++] = snd;
	}
	if (!entry->bufOffset) {
		return -1;
	}
	if (sound_voice >= 0) {
		core = sound_core;
		voice = sound_voice;
	} else {
		getNextChannel(&core, &voice);
	}

	soundCalcVol(entry, pos, &left, &right, dist, range);
	soundBatchAdd(1, core | (voice << 1), left);
	soundBatchAdd(1, core | (voice << 1) | 0x100, right);
	soundBatchAdd(1, core | (voice << 1) | 0x200, entry->pitch);
	soundBatchAdd(1, core | (voice << 1) | 0x300,
				  ((((entry->attack & 0x7f) << 8) | (entry->sustainLevel & 0xf)) | 0x8000)
				  | ((entry->decay & 0xf) << 4));
	soundBatchAdd(1, core | (voice << 1) | 0x400,
				  ((entry->sustainRate & 0x7f) << 6) | ((entry->release & 0x1f) | 0xc020));
	soundBatchAdd(3, core | (voice << 1) | 0x2040, entry->bufOffset);
	soundBatchAdd(2, core | 0x1500, 1U << voice);
	return core | (voice << 1);
}

/**
 * Schedules a sound to start after a countdown.
 *
 * @behavior Claims the first of 10 slots that is inactive and not held, and copies the position.
 *   soundTick counts down and then plays it.
 * @param snd sound number, 0 to 1214
 * @param pos world position, copied, or null for a non-positional sound
 * @param vol countdown in ticks before the start, not a volume
 * @param delay hold flag; non-zero keeps the slot reserved after playing until soundDelayStop
 * @return the slot index, or -1 when no slot is free
 */
int soundDelayStartEx(int snd, float *pos, int vol, int delay) {
    int i;
    DelaySound *d;
    for (i = 0; i < 10; i++) {
        if (delaysounds[i].active == 0 && delaysounds[i].delay == 0) {
            break;
        }
    }
    if (i < 10) {
        d = &delaysounds[i];
        d->active = 1;
        d->snd = snd;
        d->vol = vol;
        d->ch = -1;
        d->delay = delay;
        if (pos) {
            d->haspos = 1;
            d->pos[0] = pos[0];
            d->pos[1] = pos[1];
            d->pos[2] = pos[2];
        } else {
            d->haspos = 0;
        }
        return i;
    }
    return -1;
}

/**
 * Starts a looping sound with the standard fade distance.
 *
 * @behavior Calls soundStartLoopRange with distance 50.
 * @param snd sound number, 0 to 1214
 * @param pos position of the loop, or null for a fixed non-positional loop
 * @return the loop voice 5 to 10, or 0 when all six are taken
 */
int soundStartLoop(int snd, float *pos) {
    return soundStartLoopRange(snd, pos, 50.0f);
}

/**
 * Starts a looping sound on one of the six reserved loop voices.
 *
 * @behavior Records the loop, plays the sound on the next of voices 5 to 10 of core 0 and counts
 *   it. soundTick then updates the volume of positional loops. Slots are released only by
 *   soundRestart.
 * @param snd sound number, 0 to 1214
 * @param pos position of the loop, or null for a fixed non-positional loop
 * @param dist fade distance used by the per-frame volume updates; the initial start uses 50
 * @return the loop voice 5 to 10, or 0 when all six are taken
 */
int soundStartLoopRange(int snd, float *pos, float dist) {
    int n = numloopsounds;
    LoopSound *l = &loopsounds[n];
    int ch;
    if (n >= 6) {
        return 0;
    }
    if (pos != 0) {
        l->active = 1;
        l->pos[0] = pos[0];
        l->pos[1] = pos[1];
        l->pos[2] = pos[2];
    } else {
        l->active = 0;
    }
    ch = n + 5;
    l->dist = dist;
    l->snd = &soundtab[snd];
    soundSetChannel(0, ch);
    soundStart(snd, pos);
    soundSetChannel(-1, -1);
    numloopsounds++;
    return ch;
}

/**
 * Moves a looping sound to a new position.
 *
 * @behavior Stores the position and marks the loop positional, so soundTick recomputes its volume
 *   every frame.
 * @param ch non-zero value returned by soundStartLoop or soundStartLoopRange
 * @param pos new world position
 * @hazard `ch` is not checked; the 0 failure value indexes outside the loop table.
 */
void soundSetLoopPos(int ch, float *pos) {
    LoopSound *l = &loopsounds[ch - 5];
    l->pos[0] = pos[0];
    l->active = 1;
    l->pos[1] = pos[1];
    l->pos[2] = pos[2];
}

/**
 * Requests that a sound's file be preloaded with the level.
 *
 * @behavior Queues the file with the preload system and sets preload mark 0x80, which
 *   soundResetAfter consumes.
 * @param snd sound number, 0 to 1214; not range checked
 */
void soundAddPreLoad(int snd) {
    SoundEntry *entry = &soundtab[snd];
    preloadAddFile(entry->file, 0);
    entry->flags |= 0x80;

}

#define SOUND_NAMES_FLTMAX
#include "../../include/sound.h"
