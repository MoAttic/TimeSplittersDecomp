/* TimeSplitters (USA) v2.00, sound/sound.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 start;
    u32 size;
    u32 cur;
    u32 rem;
} SoundBuffer;

typedef struct {
    u16 cmd;
    u16 reg;
    u32 val;
} SoundBatchEntry;

typedef struct {
    void *snd;
    int active;
    float pos[3];
    float dist;
} LoopSound;

typedef struct {
    int active;
    int snd;
    u16 haspos;
    u16 delay;
    float pos[3];
    int vol;
    int ch;
} DelaySound;

typedef struct {
    int pad0[4];
    u32 data;
    u32 size;
} SoundPreloadFile;

typedef struct {
    int pad0;
    u32 file;
    u16 pad8[7];
    u16 flags;
    u32 unk18;
    u32 data;
    u32 size;
} SoundEntry;

extern u8 sounds[];
extern int lvlevelnum;

void soundRestart(void);
void soundLoad(int snd);

void sceSifInitIopHeap(void);
int sceSifAllocIopHeap(int size);
void exit(int code);
void sceSdRemoteInit(void);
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
extern float s_sdata_fltmax[];
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        "s_sdata_fltmax:\n"
        ".float 3.4028234663852886e+38\n"
        ".popsection");
static int s_demandbuf __attribute__((section(".sdata"))) = 0;
static int s_c __attribute__((section(".sdata"))) = 0;
static int s_v __attribute__((section(".sdata"))) = 11;
static int s_lastsoundframenum __attribute__((section(".sdata"))) = -1;
static int s_numsounds __attribute__((section(".sdata"))) = 0;

int ioploadbuf __attribute__((section(".sbss")));
int iopcmdbuf __attribute__((section(".sbss")));
int numloopsounds __attribute__((section(".sbss")));

/**
 * Allocates the IOP buffers and sets up the sound hardware at boot.
 *
 * @note Exits when an IOP heap allocation fails.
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
 * Selects the sound memory buffer that later loads go into.
 *
 * @param idx Buffer index.
 */
void soundSelectBuffer(int idx) {
    thissoundbuf = &soundbuffers[idx];
}

/**
 * Empties a sound buffer so loading starts at its beginning again.
 *
 * @param idx Buffer index.
 */
void soundResetBuffer(int idx) {
    SoundBuffer *b = &soundbuffers[idx];
    b->cur = b->start;
    b->rem = b->size;
}

/**
 * Defines the span of a sound buffer in sound memory and empties it.
 *
 * @param idx Buffer index.
 * @param start First address of the span.
 * @param end End address of the span, exclusive.
 */
void soundCreateBuffer(int idx, u32 start, u32 end) {
    SoundBuffer *b = &soundbuffers[idx];
    b->start = start;
    b->size = end - start;
    soundResetBuffer(idx);
}

typedef struct {
	u32 core;
	u32 mode;
	short depthLeft;
	short depthRight;
	u32 delay;
	u32 feedback;
} SoundEffectAttr;

void soundAddPreLoad(int snd);

/**
 * Resets the delayed sound slots and voice state at the start of a level.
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
		u16 flags = ((SoundEntry *)sounds)[i].flags;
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
 * Lays out the sound memory buffers for the level type and clears the load state.
 *
 * @note The menu levels 101 to 105 use different buffer layouts.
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
        SoundEntry *s = &((SoundEntry *)sounds)[i];
        s->unk18 = 0;
        s->flags &= ~0x80;
    }
    soundRestart();
}

/**
 * Empty hook run after soundRestart.
 */
void soundRestartAfter(void) {
}

/**
 * Points each preloaded sound entry at its loaded data.
 */
void soundResetAfter(void) {
    int i;
    for (i = 0; i < 1215; i++) {
        SoundEntry *s = &((SoundEntry *)sounds)[i];
        if (s->flags & 0x80) {
            SoundPreloadFile *f = preloadGetFile(s->file);
            s->data = f->data;
            s->size = f->size;
        } else {
            s->data = 0;
            s->size = 0;
        }
    }
    soundRestartAfter();
}
/**
 * Queues the sound files a level needs.
 *
 * @note Does nothing on level 104, and loads all sounds on levels 101 to 103 and 105.
 */
void soundPreload(void) {
    int i;
    if (lvlevelnum == 104) {
        return;
    }
    if ((lvlevelnum >= 101 && lvlevelnum <= 103) || lvlevelnum == 105) {
        for (i = 0; i < 1215; i++) {
            SoundEntry *s = &((SoundEntry *)sounds)[i];
            if (s->flags & 4) {
                soundLoad(i);
            }
        }
    } else {
        for (i = 0; i < 1215; i++) {
            SoundEntry *s = &((SoundEntry *)sounds)[i];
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
 * Silences both sound cores at the end of a level.
 */
void soundEnd(void) {
    sceSdRemote(1, 0x8030, 5632, 0xffffff);
    sceSdRemote(1, 0x8030, 5633, 0xffffff);
}

/**
 * Selects the core and voice that later batch commands address.
 *
 * @param core Sound core, 0 or 1.
 * @param voice Voice number on the core.
 */
void soundSetChannel(int core, int voice) {
    sound_core = core;
    sound_voice = voice;
}

/**
 * Queues a command for the sound hardware to run in the next batch.
 *
 * @param cmd Command code.
 * @param reg Register to write.
 * @param val Value to write.
 * @note Silently drops the command when 200 are already queued.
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
 * Sends the queued commands to the IOP in one transfer.
 */
void soundBatchExec(void) {
    int n = soundbatchlen;
    if (n > 0) {
        sceSdTransToIOP(soundbatch, iopcmdbuf, ((u32)(n * 8 + 15)) & 0xfffffff0, 1);
        sceSdRemote(0, 0x80b0, iopcmdbuf, 0, soundbatchlen);
    }
}

/**
 * Empties the command batch.
 */
void soundBatchReset(void) {
    soundbatchlen = 0;
}

typedef struct {
    u8 pad[152];
    float pos[3];
    u8 pad164[1600];
    float (*view)[4];
    u8 pad1768[52];
} SoundPlayer;

extern SoundPlayer *players, *currentplayer;
extern int lvnumplayers;
extern int gv_soundvolume[];
extern float sqrtf(float x);
extern void matrixVecRotAligned(float m[4][4], float v[4]);

/**
 * Computes the left and right volume of a sound from its distance to the listeners.
 *
 * @param entry Sound definition being played.
 * @param pos Position of the sound.
 * @param left Receives the left volume.
 * @param right Receives the right volume.
 * @param dist Distance at which the sound fades out.
 * @param range Range selector in the sound's volume table.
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
            delta[0] = pos[0] - players[i].pos[0];
            delta[1] = pos[1] - players[i].pos[1];
            delta[2] = pos[2] - players[i].pos[2];
            sq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
            if (sq < nearest)
                nearest = sq;
        }
        if (nearest == s_sdata_fltmax[0])
            return;
        d = sqrtf(nearest);
        if (d > dist)
            d = dist;
        range += (int)((entry->pad8[6] / 100.0f) * (8191 - range) * ((dist - d) / dist));
    } else {
        range += (int)((entry->pad8[6] / 100.0f) * (8191 - range));
    }
    *left = range;
    *right = range;
    if (pos && lvnumplayers == 1 && currentplayer->view) {
        float dx;
        register float pan __asm__("$f3");
        matrixVecRotAligned(currentplayer->view, delta);
        d = sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);
        dx = delta[0];
        pan = dx / d;
        __asm__("" : : "f"(pan), "f"(dx));
        if (pan > 0.0f) {
            *left = range * (1.0f - pan);
        } else {
            register float adjustment __asm__("$f0") = pan * range;
            *right = adjustment + range;
        }
    }
    *left = (*left * gv_soundvolume[0]) >> 4;
    *right = (*right * gv_soundvolume[0]) >> 4;
}

extern unsigned int newrnd(void);
extern int updateframesi;
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
/**
 * Counts down and plays the next random announcer line during a match.
 *
 * @note The delay range differs for eu because of the 50 Hz frame rate.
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
typedef struct {
	int pad0;
	u32 file;
	u16 pad8[7];
	u16 flags;
	u32 unk18;
	void * data;
	int size;
} SoundSlot;
extern SoundSlot soundslots[] __asm__("sounds");
extern int tickframesi;
extern void announceTick(void);
void *fileGetMem(u32 name);
int soundStart(int snd, float *pos);
extern void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range);
void soundBatchAdd(u16 cmd, u16 reg, u32 val);
void soundBatchExec(void);
void soundBatchReset(void);
/**
 * Per frame update that runs delayed sounds, loop sounds and the command batch.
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
			soundslots[d->snd].unk18 = thissoundbuf->cur;
			if (soundslots[d->snd].size <= 0) {
				d->active = 0;
			} else {
				sceSdRemote(1, 0x80d0, 1, 0, ioploadbuf + 64, soundslots[d->snd].unk18, soundslots[d->snd].size);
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
extern u8 scratchbuffer[];
extern SoundEntry soundtab[] __asm__("sounds");
int fileSize(u32 name);
int fileLoadTo(u32 name, void *dst, int size);
void sceSifWriteBackDCache(void *addr, int size);
void InvalidDCache(void *start, void *end);
void bcopy(const void *src, void *dst, int n);
/**
 * Loads one sound into sound memory unless it is already loaded.
 *
 * @param snd Sound number.
 */
void soundLoad(int snd)
{
	int size, aligned, len;
	u8 *data;
	volatile int i, j;
	if (soundtab[snd].unk18 != 0) {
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
	soundtab[snd].unk18 = thissoundbuf->cur;
	soundtab[snd].size = len;
	thissoundbuf->cur += len;
	thissoundbuf->rem -= len;
	sceSdRemote(1, 0x80d0, 1, 0, ioploadbuf, soundtab[snd].unk18, len);
	sceSdRemote(1, 0x80f0, 1, 1);
	for (i = 0; i < 1000000; i++) {
		j = i * i;
	}
}

/**
 * Stops a voice by channel number.
 *
 * @param ch Channel number, the core is its low bit and the voice the rest.
 */
void soundStop(int ch) {
    soundBatchAdd(2, 0x1600 | (ch & 1), 1 << (ch >> 1));
}

/**
 * Cancels a delayed sound and stops its voice if it started.
 *
 * @param idx Delay slot, negative for none.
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
 * Starts a sound with the default range and distance.
 *
 * @param snd Sound number.
 * @param pos Position of the sound, or null for a non positional sound.
 * @return Channel number used, or -1 when the sound was not started.
 */
int soundStart(int snd, float *pos) {
    return soundStartRange(snd, pos, 1024, 50.0f);
}

/**
 * Hands out the next voice in rotation across the two cores.
 *
 * @param pc Receives the core.
 * @param pv Receives the voice.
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

extern int gv_playsound[];
extern int tickframenum;
extern void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range);

/**
 * Starts a sound with a given volume range and fade distance.
 *
 * @param snd Sound number.
 * @param pos Position of the sound, or null for a non positional sound.
 * @param range Range selector.
 * @param dist Distance at which the sound fades out.
 * @return Channel number used, or -1 when the sound was not started.
 */
int soundStartRange(int snd, float *pos, int range, float dist)
{
	SoundEntry *entry = &((SoundEntry *)sounds)[snd];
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
	if (!entry->unk18) {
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
	soundBatchAdd(1, core | (voice << 1) | 0x200, entry->pad8[5]);
	soundBatchAdd(1, core | (voice << 1) | 0x300,
				  ((((entry->pad8[0] & 0x7f) << 8) | (entry->pad8[3] & 0xf)) | 0x8000)
				  | ((entry->pad8[1] & 0xf) << 4));
	soundBatchAdd(1, core | (voice << 1) | 0x400,
				  ((entry->pad8[2] & 0x7f) << 6) | ((entry->pad8[4] & 0x1f) | 0xc020));
	soundBatchAdd(3, core | (voice << 1) | 0x2040, entry->unk18);
	soundBatchAdd(2, core | 0x1500, 1U << voice);
	return core | (voice << 1);
}

/**
 * Schedules a sound to start after a delay.
 *
 * @param snd Sound number.
 * @param pos Position of the sound.
 * @param vol Volume.
 * @param delay Delay in frames.
 * @return Delay slot used, or -1 when all are busy.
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
 * Starts a looping sound with the default distance.
 *
 * @param snd Sound number.
 * @param pos Position of the sound.
 * @return Channel number of the loop, or 0 when none was free.
 */
int soundStartLoop(int snd, float *pos) {
    return soundStartLoopRange(snd, pos, 50.0f);
}

/**
 * Starts a looping sound with a given fade distance.
 *
 * @param snd Sound number.
 * @param pos Position of the sound.
 * @param dist Distance at which the sound fades out.
 * @return Channel number of the loop, or 0 when six loops already run.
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
    l->snd = &((SoundEntry *)sounds)[snd];
    soundSetChannel(0, ch);
    soundStart(snd, pos);
    soundSetChannel(-1, -1);
    numloopsounds++;
    return ch;
}

/**
 * Updates the position of a loop sound and marks it active this frame.
 *
 * @param ch Channel number of the loop.
 * @param pos New position.
 */
void soundSetLoopPos(int ch, float *pos) {
    LoopSound *l = &loopsounds[ch - 5];
    l->pos[0] = pos[0];
    l->active = 1;
    l->pos[1] = pos[1];
    l->pos[2] = pos[2];
}

/**
 * Marks a sound for preloading and queues its file.
 *
 * @param snd Sound number.
 */
void soundAddPreLoad(int snd) {
    u32 *entry = (u32 *)(sounds + snd * 36);
    u16 *flags = (u16 *)((u8 *)entry + 22);
    preloadAddFile(entry[1], 0);
    *flags |= 0x80;
}
