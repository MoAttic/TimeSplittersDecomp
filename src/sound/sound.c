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

__asm__(".include \"asm/data/sound/sound.c.0/rodata.s\"");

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
static float s_sdata_fltmax __attribute__((section(".sdata"))) = 3.4028234663852886e+38f;
static int s_demandbuf __attribute__((section(".sdata"))) = 0;
static int s_c __attribute__((section(".sdata"))) = 0;
static int s_v __attribute__((section(".sdata"))) = 11;
static int s_lastsoundframenum __attribute__((section(".sdata"))) = -1;
static int s_numsounds __attribute__((section(".sdata"))) = 0;

int ioploadbuf __attribute__((section(".sbss")));
int iopcmdbuf __attribute__((section(".sbss")));
int numloopsounds __attribute__((section(".sbss")));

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

void soundSelectBuffer(int idx) {
    thissoundbuf = &soundbuffers[idx];
}

void soundResetBuffer(int idx) {
    SoundBuffer *b = &soundbuffers[idx];
    b->cur = b->start;
    b->rem = b->size;
}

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

void soundRestartAfter(void) {
}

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

void soundEnd(void) {
    sceSdRemote(1, 0x8030, 5632, 0xffffff);
    sceSdRemote(1, 0x8030, 5633, 0xffffff);
}

void soundSetChannel(int core, int voice) {
    sound_core = core;
    sound_voice = voice;
}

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

void soundBatchExec(void) {
    int n = soundbatchlen;
    if (n > 0) {
        sceSdTransToIOP(soundbatch, iopcmdbuf, ((u32)(n * 8 + 15)) & 0xfffffff0, 1);
        sceSdRemote(0, 0x80b0, iopcmdbuf, 0, soundbatchlen);
    }
}

void soundBatchReset(void) {
    soundbatchlen = 0;
}

__asm__(".include \"asm/fn/soundCalcVol.s\"");
__asm__(".include \"asm/fn/announceTick.s\"");
__asm__(".include \"asm/fn/soundTick.s\"");
extern u8 scratchbuffer[];
extern SoundEntry soundtab[] __asm__("sounds");
int fileSize(u32 name);
int fileLoadTo(u32 name, void *dst, int size);
void sceSifWriteBackDCache(void *addr, int size);
void InvalidDCache(void *start, void *end);
void bcopy(const void *src, void *dst, int n);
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

void soundStop(int ch) {
    soundBatchAdd(2, 0x1600 | (ch & 1), 1 << (ch >> 1));
}

void soundDelayStop(int idx) {
    if (idx >= 0) {
        if (delaysounds[idx].ch >= 0) {
            soundStop(delaysounds[idx].ch);
        }
        delaysounds[idx].delay = 0;
    }
}

int soundStart(int snd, float *pos) {
    return soundStartRange(snd, pos, 1024, 50.0f);
}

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

int soundStartLoop(int snd, float *pos) {
    return soundStartLoopRange(snd, pos, 50.0f);
}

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

void soundSetLoopPos(int ch, float *pos) {
    LoopSound *l = &loopsounds[ch - 5];
    l->pos[0] = pos[0];
    l->active = 1;
    l->pos[1] = pos[1];
    l->pos[2] = pos[2];
}

void soundAddPreLoad(int snd) {
    u32 *entry = (u32 *)(sounds + snd * 36);
    u16 *flags = (u16 *)((u8 *)entry + 22);
    preloadAddFile(entry[1], 0);
    *flags |= 0x80;
}
