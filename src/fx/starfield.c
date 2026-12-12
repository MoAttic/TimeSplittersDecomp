/* TimeSplitters (USA) v2.00, fx/starfield.c. */
extern int lvlevelnum;
extern unsigned int newrnd(void);
extern void preloadAddTexName(const char *name, void *arg);

typedef struct {
	float x;
	float y;
	float z;
	float dx;
	float dy;
	float dz;
	unsigned int col;
} Star;

const float spacefirestart[3] = { -20.0f, -10.0f, 90.0f };

extern Star stars[200];
extern const char starfield_tex1[];
extern const char starfield_tex2[];

void starfieldPreload(void) {
	if (lvlevelnum == 17) {
		preloadAddTexName(starfield_tex1, 0);
		preloadAddTexName(starfield_tex2, 0);
	}
}

void setStar(int i)
{
	unsigned int r, g, b;
	stars[i].z = (newrnd() & 1) ? 1.0f : -1.0f;
	stars[i].dx = (newrnd() & 1) ? 1.0f : -1.0f;
	r = newrnd();
	g = newrnd();
	b = newrnd();
	stars[i].col = ((r % 28 + 100) << 16) + ((g % 28 + 100) << 8) + (b % 28 + 100);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/starfieldRestart.s\"\n"
	"\t.popsection\n"
);

void starfieldReset(void) {
	starfieldRestart();
}

void starfieldTick(void) {
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/specialParticlesGfx.s\"\n"
	"\t.include \"asm/fn/starfieldGfx.s\"\n"
	"\tnop\n"
	"\t.popsection\n"
);

Star stars[200] = { { 0 } };
float spacefires[50][6] = { { 0 } };
#ifdef VERSION_US_1_1
static int starfield_data_pad[2] __attribute__((section(".data"))) = { 0 };
#endif

__asm__(
#ifdef VERSION_US_2_0
	".pushsection .rodata.p1,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x00000000\n"
#else
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 3\n"
#endif
"starfield_tex1:\n"
	"\t.asciz \"host0:textures/misc/glow_128.qpm\"\n"
	"\t.space 7\n"
"starfield_tex2:\n"
	"\t.asciz \"host0:textures/misc/explo_02b.qpm\"\n"
	"\t.space 6\n"
	"\t.word 0x00000000, 0x00000000, 0xc2c80000\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000, 0x42200000\n"
	"\t.word 0x00000000, 0x420c0000, 0x00000000, 0xc3160000\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000\n"
	"\t.popsection\n"
	".pushsection .lit4,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x3f666666, 0x3dcccccd, 0x3c23d70a, 0x3dcccccd\n"
	"\t.word 0x3c23d70a, 0xc6fffe00, 0x3d4ccccd, 0x3f99999a\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl starfieldtexnum\n"
	"starfieldtexnum:\n"
	"\t.word 0x00000000\n"
	"\t.globl spacefiretexnum\n"
	"spacefiretexnum:\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
);
