#include "../../../include/libvu0.h"
#include "../../../include/ps2regs.h"
/* VU0 macro mode uses the vector registers directly. The compiler supplies
 * the operands and the assembler places the store in the return slot. */
typedef float Vector[4];
typedef int IntVector[4];
typedef Vector Matrix[4];

__asm__(".set push\n.set arch=r5900");

#define LOAD_LEFT "lqc2 $vf4,0(%1)\n\t"
#define LOAD_RIGHT "lqc2 $vf5,0(%2)\n\t"
/* Keep the transfer to VU0 adjacent to the move from the FPU. */
#define TRANSFER(input, reg) ".set noreorder\n\tmfc1 $8," input "\n\tqmtc2 $8," reg "\n\t.set reorder\n\t"
#define LOAD_SCALE TRANSFER("%2", "$vf5")
#define STORE(reg) "sqc2 " reg ",0(%0)"
#define BINARY(op, out, a, b) __asm__ volatile(LOAD_LEFT LOAD_RIGHT op ".xyzw $vf6xyzw,$vf4xyzw,$vf5xyzw\n\t" STORE("$vf6") \
	: : "r"(out), "r"(a), "r"(b) : "memory")
#define CONVERT(op, out, in) __asm__ volatile(LOAD_LEFT op ".xyzw $vf5xyzw,$vf4xyzw\n\t" STORE("$vf5") \
	: : "r"(out), "r"(in) : "memory")
#define DIVIDE(mask, out, in, scale) __asm__ volatile(LOAD_LEFT LOAD_SCALE "vdiv $Q,$vf0w,$vf5x\n\tvwaitq\n\t" \
	"vmulq." mask " $vf4" mask ",$vf4" mask ",$Q\n\t" STORE("$vf4") \
	: : "r"(out), "r"(in), "f"(scale) : "$8", "memory")

#define LOAD_MATRIX(base) \
	"lqc2 $vf4,0(" base ")\n\tlqc2 $vf5,16(" base ")\n\t" \
	"lqc2 $vf6,32(" base ")\n\tlqc2 $vf7,48(" base ")\n\t"
#define TRANSFORM(base) \
	"lqc2 $vf8,0(" base ")\n\t" \
	"vmulax.xyzw $ACCxyzw,$vf4xyzw,$vf8x\n\t" \
	"vmadday.xyzw $ACCxyzw,$vf5xyzw,$vf8y\n\t" \
	"vmaddaz.xyzw $ACCxyzw,$vf6xyzw,$vf8z\n\t" \
	"vmaddw.xyzw $vf9xyzw,$vf7xyzw,$vf8w\n\t"

void sceVu0ApplyMatrix(Vector out, Matrix matrix, const Vector in)
{
	__asm__ volatile(LOAD_MATRIX("%1") TRANSFORM("%2") STORE("$vf9")
		: : "r"(out), "r"(matrix), "r"(in) : "memory");
}

/* Advance both vectors after transforming a row. */
#define NEXT_ROW(count, in, out) \
	"addi " count "," count ",-1\n\taddi " in "," in ",16\n\t" \
	"bne $0," count ",1b\n\taddi " out "," out ",16\n\t"

void sceVu0MulMatrix(Matrix out, Matrix a, Matrix b)
{
	register int rows __asm__("$7");

	__asm__ volatile(".set noreorder\n\t" LOAD_MATRIX("%3")
		"li %2,4\n\t1:\n\t" TRANSFORM("%1") STORE("$vf9") "\n\t"
		NEXT_ROW("%2", "%1", "%0") ".set reorder"
		: "+r"(out), "+r"(b), "=&r"(rows) : "r"(a) : "memory");
}

void sceVu0OuterProduct(Vector out, const Vector a, const Vector b)
{
	__asm__ volatile(LOAD_LEFT LOAD_RIGHT
		"vopmula.xyz $ACCxyz,$vf4xyz,$vf5xyz\n\t"
		"vopmsub.xyz $vf6xyz,$vf5xyz,$vf4xyz\n\t"
		"vsub.w $vf6w,$vf6w,$vf6w\n\t" STORE("$vf6")
		: : "r"(out), "r"(a), "r"(b) : "memory");
}

#define SUM_XYZ "vaddy.x $vf5x,$vf5x,$vf5y\n\tvaddz.x $vf5x,$vf5x,$vf5z\n\t"

float sceVu0InnerProduct(const Vector a, const Vector b)
{
	float result;

	__asm__ volatile(LOAD_LEFT LOAD_RIGHT
		"vmul.xyz $vf5xyz,$vf4xyz,$vf5xyz\n\t" SUM_XYZ
		"qmfc2 $2,$vf5\n\tmtc1 $2,%0"
		: "=f"(result) : "r"(a), "r"(b) : "$2", "memory");
	return result;
}

void sceVu0Normalize(Vector out, const Vector in)
{
	__asm__ volatile(LOAD_LEFT
		"vmul.xyz $vf5xyz,$vf4xyz,$vf4xyz\n\t" SUM_XYZ
		"vsqrt $Q,$vf5x\n\tvwaitq\n\tvaddq.x $vf5x,$vf0x,$Q\n\t"
		"vdiv $Q,$vf0w,$vf5x\n\tvsub.xyzw $vf6xyzw,$vf0xyzw,$vf0xyzw\n\t"
		"vwaitq\n\tvmulq.xyz $vf6xyz,$vf4xyz,$Q\n\t" STORE("$vf6")
		: : "r"(out), "r"(in) : "memory");
}

#define TRANSPOSE_AXES \
	"pextlw $12,$9,$8\n\tpextuw $13,$9,$8\n\t" \
	"pextlw $14,$11,$10\n\tpextuw $15,$11,$10\n\t" \
	"pcpyld $8,$14,$12\n\tpcpyud $9,$12,$14\n\tpcpyld $10,$15,$13\n\t"

void sceVu0TransposeMatrix(Matrix out, Matrix in)
{
	/* Interleave words in each row pair, then combine their doublewords. */
	__asm__ volatile(
		"lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlq $11,48(%1)\n\t"
		TRANSPOSE_AXES
		"pcpyud $11,$13,$15\n\t"
		"sq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsq $11,48(%0)"
		: : "r"(out), "r"(in) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void sceVu0InversMatrix(Matrix out, Matrix in)
{
	/* Transpose the orthonormal basis and apply it to the negated translation. */
	__asm__ volatile(
		"lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
		"vmove.xyzw $vf5xyzw,$vf4xyzw\n\tvsub.xyz $vf4xyz,$vf4xyz,$vf4xyz\n\t"
		"vmove.xyzw $vf9xyzw,$vf4xyzw\n\tqmfc2 $11,$vf4\n\t"
		TRANSPOSE_AXES
		"qmtc2 $8,$vf6\n\tqmtc2 $9,$vf7\n\tqmtc2 $10,$vf8\n\t"
		"vmulax.xyz $ACCxyz,$vf6xyz,$vf5x\n\t"
		"vmadday.xyz $ACCxyz,$vf7xyz,$vf5y\n\t"
		"vmaddz.xyz $vf4xyz,$vf8xyz,$vf5z\n\t"
		"vsub.xyz $vf4xyz,$vf9xyz,$vf4xyz\n\t"
		"sq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsqc2 $vf4,48(%0)"
		: : "r"(out), "r"(in) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void sceVu0DivVector(Vector out, const Vector in, float scale)
{
	DIVIDE("xyzw", out, in, scale);
}

void sceVu0DivVectorXYZ(Vector out, const Vector in, float scale)
{
	DIVIDE("xyz", out, in, scale);
}

/* Compute a * weight + b * (1 - weight). The XYZ form retains a.w. */
#define INTERPOLATE(mask, keep_w, out, a, b, weight) \
	__asm__ volatile(LOAD_LEFT LOAD_RIGHT TRANSFER("%3", "$vf6") keep_w \
		"vaddw.x $vf7x,$vf0x,$vf0w\n\tvsub.x $vf8x,$vf7x,$vf6x\n\t" \
		"vmulax." mask " $ACC" mask ",$vf4" mask ",$vf6x\n\t" \
		"vmaddx." mask " $vf9" mask ",$vf5" mask ",$vf8x\n\t" STORE("$vf9") \
		: : "r"(out), "r"(a), "r"(b), "f"(weight) : "$8", "memory")

void sceVu0InterVector(Vector out, const Vector a, const Vector b, float weight)
{
	INTERPOLATE("xyzw", "", out, a, b, weight);
}

void sceVu0AddVector(Vector out, const Vector a, const Vector b)
{
	BINARY("vadd", out, a, b);
}

void sceVu0SubVector(Vector out, const Vector a, const Vector b)
{
	BINARY("vsub", out, a, b);
}

void sceVu0MulVector(Vector out, const Vector a, const Vector b)
{
	BINARY("vmul", out, a, b);
}

void sceVu0ScaleVector(Vector out, const Vector in, float scale)
{
	__asm__ volatile(LOAD_LEFT LOAD_SCALE "vmulx.xyzw $vf6xyzw,$vf4xyzw,$vf5x\n\t" STORE("$vf6")
		: : "r"(out), "r"(in), "f"(scale) : "$8", "memory");
}

void sceVu0TransMatrix(Matrix out, Matrix in, const Vector offset)
{
	/* Add the offset to the translation row, preserving its w component. */
	__asm__ volatile(
		"lqc2 $vf4,0(%2)\n\tlqc2 $vf5,48(%1)\n\t"
		"lq $7,0(%1)\n\tlq $8,16(%1)\n\tlq $9,32(%1)\n\t"
		"vadd.xyz $vf5xyz,$vf5xyz,$vf4xyz\n\t"
		"sq $7,0(%0)\n\tsq $8,16(%0)\n\tsq $9,32(%0)\n\tsqc2 $vf5,48(%0)"
		: : "r"(out), "r"(in), "r"(offset) : "$7", "$8", "$9", "memory");
}

void sceVu0CopyVector(Vector out, const Vector in)
{
	__asm__ volatile("lq $6,0(%1)\n\tsq $6,0(%0)" : : "r"(out), "r"(in) : "$6", "memory");
}

void sceVu0CopyMatrix(Matrix out, Matrix in)
{
	/* Read every row before writing so the buffers can overlap. */
	__asm__ volatile(
		"lq $6,0(%1)\n\tlq $7,16(%1)\n\tlq $8,32(%1)\n\tlq $9,48(%1)\n\t"
		"sq $6,0(%0)\n\tsq $7,16(%0)\n\tsq $8,32(%0)\n\tsq $9,48(%0)"
		: : "r"(out), "r"(in) : "$6", "$7", "$8", "$9", "memory");
}

void sceVu0FTOI4Vector(IntVector out, const Vector in)
{
	CONVERT("vftoi4", out, in);
}

void sceVu0FTOI0Vector(IntVector out, const Vector in)
{
	CONVERT("vftoi0", out, in);
}

void sceVu0ITOF4Vector(Vector out, const IntVector in)
{
	CONVERT("vitof4", out, in);
}

void sceVu0ITOF0Vector(Vector out, const IntVector in)
{
	CONVERT("vitof0", out, in);
}

void sceVu0UnitMatrix(Matrix out)
{
	/* Rotate the homogeneous unit vector into each axis. */
	__asm__ volatile(
		"vsub.xyzw $vf4xyzw,$vf0xyzw,$vf0xyzw\n\t"
		"vadd.w $vf4w,$vf4w,$vf0w\n\t"
		"vmr32.xyzw $vf5xyzw,$vf4xyzw\n\t"
		"vmr32.xyzw $vf6xyzw,$vf5xyzw\n\t"
		"vmr32.xyzw $vf7xyzw,$vf6xyzw\n\t"
		"sqc2 $vf4,48(%0)\n\tsqc2 $vf5,32(%0)\n\t"
		"sqc2 $vf6,16(%0)\n\t" STORE("$vf7")
		: : "r"(out) : "memory");
}

/* VU0 receives the reduced angle in vf6 and returns sine and cosine in vf4.
 * The four coefficients weight the odd powers from nine down to three. */
extern Vector S5432;

void _sceVu0ecossin(void)
{
	register float *coefficients __asm__("$8") = S5432;
	register int negative __asm__("$7");

	__asm__ volatile(".set noreorder\n\t"
		"lqc2 $vf5,0(%0)\n\tvmr32.w $vf6w,$vf6w\n\t"
		"vaddx.x $vf4x,$vf0x,$vf6x\n\tvmul.x $vf6x,$vf6x,$vf6x\n\t"
		"vmulx.yzw $vf4yzw,$vf4yzw,$vf0x\n\tvmulw.xyzw $vf8xyzw,$vf5xyzw,$vf6w\n\t"
		"vsub.xyzw $vf5xyzw,$vf0xyzw,$vf0xyzw\n\t"
		"vmulx.xyzw $vf8xyzw,$vf8xyzw,$vf6x\n\tvmulx.xyz $vf8xyz,$vf8xyz,$vf6x\n\t"
		"vaddw.x $vf4x,$vf4x,$vf8w\n\tvmulx.xy $vf8xy,$vf8xy,$vf6x\n\t"
		"vaddz.x $vf4x,$vf4x,$vf8z\n\tvmulx.x $vf8x,$vf8x,$vf6x\n\t"
		"vaddy.x $vf4x,$vf4x,$vf8y\n\tvaddx.x $vf4x,$vf4x,$vf8x\n\t"
		"vaddx.xy $vf4xy,$vf5xy,$vf4x\n\tvmul.x $vf7x,$vf4x,$vf4x\n\t"
		"vsubx.w $vf7w,$vf0w,$vf7x\n\tvsqrt $Q,$vf7w\n\tvwaitq\n\t"
		"bnez %1,1f\n\tvaddq.x $vf7x,$vf0x,$Q\n\t"
		"b 2f\n\tvaddx.x $vf4x,$vf5x,$vf7x\n\t"
		"1:\n\tvsubx.x $vf4x,$vf5x,$vf7x\n\t2:\n\t.set reorder"
		: : "r"(coefficients), "r"(negative) : "memory");
}

/* The vector helper uses a private convention. Register 6 preserves the
 * return address while register 7 carries the sign, then the row count.
 * Reduce the angle to pi/2 minus its magnitude before the VU transfer. */
#define ROTATE(axis) \
	register int negative __asm__("$7"); \
	__asm__ volatile(".set push\n\t.set noreorder\n\t.set noat\n\t" \
		"mtc1 $0,$f0\n\tc.lt.s %2,$f0\n\t" \
		"li $1,0x3fc90fdb\n\tmtc1 $1,$f0\n\t" \
		"bc1f 2f\n\tnop\n\tadd.s %2,$f0,%2\n\tj 3f\n\tli %3,1\n\t" \
		"2:\n\tsub.s %2,$f0,%2\n\tdaddu %3,$0,$0\n\t3:\n\t.set pop\n\t" \
		".set noreorder\n\tmfc1 $8,%2\n\tqmtc2 $8,$vf6\n\t" \
		"daddu $6,$31,$0\n\tjal _sceVu0ecossin\n\tnop\n\tdaddu $31,$6,$0\n\t" \
		"vmove.xyzw $vf6xyzw,$vf5xyzw\n\tvmove.xyzw $vf7xyzw,$vf5xyzw\n\t" \
		axis \
		"li %3,4\n\t1:\n\tlqc2 $vf4,0(%1)\n\t" \
		"vmulax.xyzw $ACCxyzw,$vf6xyzw,$vf4x\n\tvmadday.xyzw $ACCxyzw,$vf7xyzw,$vf4y\n\t" \
		"vmaddaz.xyzw $ACCxyzw,$vf8xyzw,$vf4z\n\tvmaddw.xyzw $vf5xyzw,$vf9xyzw,$vf4w\n\t" \
		STORE("$vf5") "\n\t" NEXT_ROW("%3", "%1", "%0") ".set reorder" \
		: "+r"(out), "+r"(in), "+f"(angle), "=&r"(negative) : : "$f0", "$6", "$8", "memory")

#define FIXED_AXIS(component, reg) \
	"vmove.xyzw $vf8xyzw,$vf5xyzw\n\tvmove.xyzw $vf9xyzw,$vf5xyzw\n\t" \
	"vaddw." component " " reg component ",$vf5" component ",$vf0w\n\t" \
	"vaddw.w $vf9w,$vf5w,$vf0w\n\tvsub.zw $vf4zw,$vf4zw,$vf4zw\n\t"

void sceVu0RotMatrixZ(Matrix out, Matrix in, float angle)
{
	ROTATE("vmove.xyzw $vf9xyzw,$vf0xyzw\n\tvsub.xyz $vf9xyz,$vf9xyz,$vf9xyz\n\t"
		"vmr32.xyzw $vf8xyzw,$vf9xyzw\n\tvsub.zw $vf4zw,$vf4zw,$vf4zw\n\t"
		"vaddx.y $vf6y,$vf5y,$vf4x\n\tvaddy.x $vf6x,$vf5x,$vf4y\n\t"
		"vsubx.x $vf7x,$vf5x,$vf4x\n\tvaddy.y $vf7y,$vf5y,$vf4y\n\t");
}

void sceVu0RotMatrixX(Matrix out, Matrix in, float angle)
{
	ROTATE(FIXED_AXIS("x", "$vf6")
		"vaddx.z $vf7z,$vf5z,$vf4x\n\tvaddy.y $vf7y,$vf5y,$vf4y\n\t"
		"vsubx.y $vf8y,$vf5y,$vf4x\n\tvaddy.z $vf8z,$vf5z,$vf4y\n\t");
}

void sceVu0RotMatrixY(Matrix out, Matrix in, float angle)
{
	ROTATE(FIXED_AXIS("y", "$vf7")
		"vsubx.z $vf6z,$vf5z,$vf4x\n\tvaddy.x $vf6x,$vf5x,$vf4y\n\t"
		"vaddx.x $vf8x,$vf5x,$vf4x\n\tvaddy.z $vf8z,$vf5z,$vf4y\n\t");
}

void sceVu0RotMatrix(Matrix out, Matrix in, const Vector angles)
{
	sceVu0RotMatrixZ(out, in, angles[2]);
	sceVu0RotMatrixY(out, out, angles[1]);
	sceVu0RotMatrixX(out, out, angles[0]);
}

void sceVu0ClampVector(Vector out, const Vector in, float low, float high)
{
	__asm__ volatile(
		"mfc1 $8,%2\n\tmfc1 $9,%3\n\tlqc2 $vf6,0(%1)\n\t"
		"qmtc2 $8,$vf4\n\tqmtc2 $9,$vf5\n\t"
		"vmaxx.xyzw $vf6xyzw,$vf6xyzw,$vf4x\n\t"
		"vminix.xyzw $vf6xyzw,$vf6xyzw,$vf5x\n\t" STORE("$vf6")
		: : "r"(out), "r"(in), "f"(low), "f"(high) : "$8", "$9", "memory");
}

void sceVu0CameraMatrix(Matrix out, const Vector position, const Vector direction, const Vector up)
{
	Matrix camera;
	Vector side;

	sceVu0UnitMatrix(camera);
	sceVu0OuterProduct(side, up, direction);
	sceVu0Normalize(camera[0], side);
	sceVu0Normalize(camera[2], direction);
	sceVu0OuterProduct(camera[1], camera[2], camera[0]);
	sceVu0TransMatrix(camera, camera, position);
	sceVu0InversMatrix(out, camera);
}

void sceVu0NormalLightMatrix(Matrix out, const Vector a, const Vector b, const Vector c)
{
	Vector reversed;

	sceVu0ScaleVector(reversed, a, -1.0f);
	sceVu0Normalize(out[0], reversed);
	sceVu0ScaleVector(reversed, b, -1.0f);
	sceVu0Normalize(out[1], reversed);
	sceVu0ScaleVector(reversed, c, -1.0f);
	sceVu0Normalize(out[2], reversed);
	out[3][0] = out[3][1] = out[3][2] = 0.0f;
	out[3][3] = 1.0f;
	sceVu0TransposeMatrix(out, out);
}

void sceVu0LightColorMatrix(Matrix out, const Vector a, const Vector b, const Vector c, const Vector ambient)
{
	sceVu0CopyVector(out[0], a);
	sceVu0CopyVector(out[1], b);
	sceVu0CopyVector(out[2], c);
	sceVu0CopyVector(out[3], ambient);
}

/* Keep the Y offset copy in the first unit matrix call's delay slot.
   The compiler schedules a division there before the EE hazard padding. */
__asm__(".macro defer_offset\n.macro mov.s dst,src\n.purgem mov.s\n"
	".ifc \\dst,$f25\n"
	".macro jal target\n.purgem jal\n"
	".macro sd link,slot\n.purgem sd\nsd \\link,\\slot\n"
	"jal \\target\nmov.s \\dst,\\src\n.endm\n.endm\n"
	".else\nmov.s \\dst,\\src\ndefer_offset\n.endif\n.endm\n.endm\ndefer_offset");

void sceVu0ViewScreenMatrix(Matrix out, float screen, float ax, float ay, float cx,
			    float cy, float zmin, float zmax, float near, float far)
{
	Matrix viewport;
	float offset = (-zmax * near + zmin * far) / (-near + far);
	float scale = far * near * (-zmin + zmax) / (-near + far);

	sceVu0UnitMatrix(out);
	out[0][0] = screen;
	out[1][1] = screen;
	*(int *)&out[2][2] = 0;
	*(int *)&out[3][3] = 0;
	out[3][2] = 1.0f;
	out[2][3] = 1.0f;
	sceVu0UnitMatrix(viewport);
	viewport[0][0] = ax;
	viewport[1][1] = ay;
	viewport[2][2] = scale;
	viewport[3][0] = cx;
	viewport[3][1] = cy;
	viewport[3][2] = offset;
	sceVu0MulMatrix(out, viewport, out);
}

__asm__(".purgem defer_offset");

/* The EE pairs each independent store with the following arithmetic operation. */
__asm__(".macro shadow_neg\n.macro neg.s dst,src\n.purgem neg.s\n"
	".ifc \\dst,$f8\n"
	".macro s.s value,slot\n.purgem s.s\ns.s \\value,\\slot\nneg.s \\dst,\\src\n.endm\n"
	".else\nneg.s \\dst,\\src\nshadow_neg\n.endif\n.endm\n.endm\nshadow_neg\n"
	".macro sub.s dst,lhs,rhs\n.purgem sub.s\n"
	".macro s.s value,slot\n.purgem s.s\ns.s \\value,\\slot\nsub.s \\dst,\\lhs,\\rhs\n.endm\n.endm");

void sceVu0DropShadowMatrix(Matrix out, const Vector light, float nx, float ny, float c, int point)
{
	register float a __asm__("$f16") = nx;
	register float b __asm__("$f15") = ny;
	register float dot __asm__("$f0");
	register float scale __asm__("$f1");

	/* The dot product adjusts the diagonal for a point light. */
	if (point) {
		register float x __asm__("$f1");
		register float y __asm__("$f2");
		register float z __asm__("$f3");
		register float ax __asm__("$f9");
		register float by __asm__("$f10");
		register float cz __asm__("$f6");
		register float unit __asm__("$f5");
		register float mx __asm__("$f7");
		register float my __asm__("$f4");
		register float mz __asm__("$f8");
		register float bx __asm__("$f7");
		register float ay __asm__("$f4");
		register float cx __asm__("$f1");
		register float cy __asm__("$f2");
		register float az __asm__("$f0");
		register float bz __asm__("$f3");

		x = light[0];
		y = light[1];
		z = light[2];
		ax = a * x;
		by = b * y;
		cz = c * z;
		unit = 1.0f;
		out[0][3] = a;
		mx = -x;
		out[1][3] = b;
		dot = ax + by;
		out[2][3] = c;
		my = -y;
		out[3][0] = mx;
		mz = -z;
		dot += cz;
		out[3][1] = my;
		__asm__ volatile("" : "+f"(b) : : "memory");
		bx = b * x;
		ay = a * y;
		__asm__ volatile("" : : "f"(ay) : "memory");
		out[3][2] = mz;
		dot = unit - dot;
		cx = c * x;
		out[1][0] = bx;
		__asm__ volatile("" : "+f"(c) : : "memory");
		cy = c * y;
		out[0][1] = ay;
		unit = dot - unit;
		__asm__ volatile("" : "+f"(dot) : "f"(unit) : "memory");
		ax += dot;
		out[2][0] = cx;
		__asm__ volatile("" : "+f"(dot) : : "memory");
		by += dot;
		out[2][1] = cy;
		__asm__ volatile("" : "+f"(dot) : : "memory");
		cz += dot;
		out[3][3] = unit;
		__asm__ volatile("" : "+f"(a) : : "memory");
		az = a * z;
		out[0][0] = ax;
		bz = b * z;
		out[1][1] = by;
		out[2][2] = cz;
		out[0][2] = az;
		out[1][2] = bz;
	} else {
		register float x __asm__("$f2");
		register float y __asm__("$f4");
		register float z __asm__("$f7");
		register float ax __asm__("$f5");
		register float by __asm__("$f6");
		register float cz __asm__("$f8");
		register float mx __asm__("$f9");
		register float my __asm__("$f11");
		register float mz __asm__("$f7");
		register float bx __asm__("$f3");
		register float ay __asm__("$f4");
		register float cx __asm__("$f2");
		register float cy __asm__("$f10");
		register float az __asm__("$f12");
		register float bz __asm__("$f13");

		x = light[0];
		y = light[1];
		z = light[2];
		ax = a * x;
		by = b * y;
		cz = c * z;
		/* Normalize the directional projection by the negative reciprocal. */
		scale = -1.0f;
		out[0][3] = 0.0f;
		mx = -x;
		out[1][3] = 0.0f;
		dot = ax + by;
		__asm__ volatile("" : : "f"(dot) : "memory");
		out[2][3] = 0.0f;
		cy = c * y;
		__asm__ volatile("" : "+f"(y) : "f"(cy) : "memory");
		my = -y;
		dot += cz;
		__asm__ volatile("" : "+f"(b) : "f"(dot) : "memory");
		bx = b * x;
		az = a * z;
		__asm__ volatile("" : "+f"(dot) : "f"(az) : "memory");
		scale /= dot;
		ax -= dot;
		__asm__ volatile("" : "+f"(dot) : "f"(ax) : "memory");
		by -= dot;
		cz -= dot;
		__asm__ volatile("" : "+f"(b) : "f"(cz) : "memory");
		bz = b * z;
		dot = -dot;
		__asm__ volatile("" : "+f"(c) : "f"(dot) : "memory");
		cx = c * x;
		ay = a * y;
		__asm__ volatile("" : "+f"(z) : "f"(ay) : "memory");
		mz = -z;
		dot = scale * dot;
		__asm__ volatile("" : "+f"(scale) : "f"(dot) : "memory");
		ax = scale * ax;
		bx = scale * bx;
		__asm__ volatile("" : "+f"(scale) : "f"(bx) : "memory");
		cx = scale * cx;
		out[3][3] = dot;
		mx = scale * mx;
		out[0][0] = ax;
		ay = scale * ay;
		out[1][0] = bx;
		by = scale * by;
		out[2][0] = cx;
		cy = scale * cy;
		out[3][0] = mx;
		my = scale * my;
		out[0][1] = ay;
		az = scale * az;
		out[1][1] = by;
		bz = scale * bz;
		out[2][1] = cy;
		cz = scale * cz;
		out[3][1] = my;
		scale = scale * mz;
		out[0][2] = az;
		out[1][2] = bz;
		out[2][2] = cz;
		out[3][2] = scale;
	}
}

__asm__(".purgem shadow_neg");


/* In the nonzero mode only the screen coordinates keep fractional bits. */
#define PROJECT(mode) \
	"vdiv $Q,$vf0w,$vf9w\n\tvwaitq\n\tvmulq.xyz $vf9xyz,$vf9xyz,$Q\n\t" \
	"beqz " mode ",2f\n\tvftoi4.xyzw $vf10xyzw,$vf9xyzw\n\t" \
	".set reorder\n\tvftoi0.zw $vf10zw,$vf9zw\n\t2:\n\t"

void sceVu0RotTransPersN(IntVector *out, Matrix matrix, Vector *in, int count, int mode)
{
	__asm__ volatile(".set noreorder\n\t" LOAD_MATRIX("%3") "1:\n\t" TRANSFORM("%1")
		PROJECT("%4") ".set noreorder\n\t" STORE("$vf10") "\n\t" NEXT_ROW("%2", "%1", "%0") ".set reorder"
		: "+r"(out), "+r"(in), "+r"(count) : "r"(matrix), "r"(mode) : "memory");
}

void sceVu0RotTransPers(IntVector out, Matrix matrix, const Vector in, int mode)
{
	__asm__ volatile(".set noreorder\n\t" LOAD_MATRIX("%1") TRANSFORM("%2")
		PROJECT("%3") STORE("$vf10")
		: : "r"(out), "r"(matrix), "r"(in), "r"(mode) : "memory");
}

void sceVu0CopyVectorXYZ(Vector out, const Vector in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
}

void sceVu0InterVectorXYZ(Vector out, const Vector a, const Vector b, float weight)
{
	INTERPOLATE("xyz", "vmove.w $vf9w,$vf4w\n\t", out, a, b, weight);
}

void sceVu0ScaleVectorXYZ(Vector out, const Vector in, float scale)
{
	__asm__ volatile(LOAD_LEFT LOAD_SCALE "vmulx.xyz $vf4xyz,$vf4xyz,$vf5x\n\t" STORE("$vf4")
		: : "r"(out), "r"(in), "f"(scale) : "$8", "memory");
}

/* Both axes have the same upper limit of 4096.0f. VU status takes five cycles. */
#define SCREEN_LIMIT ".set noreorder\n\tvsub.xyzw $vf4xyzw,$vf0xyzw,$vf0xyzw\n\t" \
	"lui %0,0x4580\n\tdsll %0,%0,16\n\tori %0,%0,0x4580\n\tdsll %0,%0,16\n\t"
#define CLIP_POINT(pt, limit) "vsub.xyw $vf5xyw," pt "xyw,$vf4xyw\n\t" \
	"vsub.xy $vf5xy," limit "xy," pt "xy\n\t"
#define READ_STATUS "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %0,$vi16\n\t.set reorder"

int sceVu0ClipScreen(const Vector point)
{
	unsigned int status;

	__asm__ volatile(SCREEN_LIMIT "lqc2 $vf7,0(%1)\n\tqmtc2 %0,$vf6\n\tctc2 $0,$vi16\n\t"
		CLIP_POINT("$vf7", "$vf6") READ_STATUS
		: "=&r"(status) : "r"(point) : "memory");
	return status & 0xc0;
}

int sceVu0ClipScreen3(const Vector a, const Vector b, const Vector c)
{
	unsigned int status;

	__asm__ volatile(SCREEN_LIMIT
		"lqc2 $vf6,0(%1)\n\tlqc2 $vf8,0(%2)\n\tlqc2 $vf9,0(%3)\n\t"
		"qmtc2 %0,$vf7\n\tctc2 $0,$vi16\n\t"
		CLIP_POINT("$vf6", "$vf7") CLIP_POINT("$vf8", "$vf7") CLIP_POINT("$vf9", "$vf7")
		READ_STATUS
		: "=&r"(status) : "r"(a), "r"(b), "r"(c) : "memory");
	return status & 0xc0;
}

int sceVu0ClipAll(const Vector low, const Vector high, Matrix matrix, Vector *points, int count)
{
	int outside;

	/* The VU pipelines the next point while the clipping flags settle.
	 * It reads one vector beyond the last point. */
	__asm__ volatile(".set noreorder\n\tlqc2 $vf8,0(%1)\n\t" LOAD_MATRIX("%5")
		"lqc2 $vf9,0(%3)\n\tlqc2 $vf10,0(%4)\n\t"
		"lqc2 $vf11,0(%3)\n\tlqc2 $vf12,0(%4)\n\t"
		"1:\n\tvmulax.xyzw $ACCxyzw,$vf4xyzw,$vf8x\n\t"
		"vmadday.xyzw $ACCxyzw,$vf5xyzw,$vf8y\n\t"
		"vmaddaz.xyzw $ACCxyzw,$vf6xyzw,$vf8z\n\t"
		"vmaddw.xyzw $vf8xyzw,$vf7xyzw,$vf8w\n\t"
		"vmulw.xyz $vf11xyz,$vf9xyz,$vf8w\n\tvmulw.xyz $vf12xyz,$vf10xyz,$vf8w\n\t"
		"vnop\n\tvnop\n\tctc2 $0,$vi16\n\t"
		"vsub.xyw $vf11xyw,$vf8xyw,$vf11xyw\n\tvsub.xyw $vf12xyw,$vf12xyw,$vf8xyw\n\t"
		"vmove.w $vf11w,$vf9w\n\tvmove.w $vf12w,$vf10w\n\tvnop\n\t"
		"addi %1,%1,16\n\tlqc2 $vf8,0(%1)\n\taddi %2,%2,-1\n\tcfc2 %0,$vi16\n\t"
		"andi %0,%0,0xc0\n\tbeqz %0,2f\n\tnop\n\tbne $0,%2,1b\n\tnop\n\t"
		"addi %0,$0,1\n\t2:\n\t.set reorder"
		: "=&r"(outside), "+r"(points), "+r"(count)
		: "r"(low), "r"(high), "r"(matrix) : "memory");
	return outside;
}

extern const unsigned int vifInit[8] __asm__("init_vif_regs.126");

void sceVpu0Reset(void)
{
	register const unsigned int *init __asm__("$4");
	register unsigned int *fifo __asm__("$5");

	*(volatile int *)EE_VIF0_MARK = 0;
	*(volatile int *)EE_VIF0_ERR = 0;
	*(volatile int *)EE_VIF0_FBRST = 1;
	__asm__ volatile(".set noreorder\n\tcfc2 $8,$vi28\n\tori $8,$8,2\n\tctc2 $8,$vi28\n\tsync.p\n\t.set reorder"
		: : : "$8", "memory");
	/* Send both quadwords to the same VIF0 FIFO port. */
	init = vifInit;
	fifo = (unsigned int *)EE_VIF0_FIFO;
	__asm__ volatile("lq $2,0(%0)\n\tsq $2,0(%1)\n\tlq $3,16(%0)\n\tsq $3,0(%1)"
		: : "r"(init), "r"(fifo) : "$2", "$3", "memory");
}

__asm__(".set pop\n.text\n.align 3");
__asm__(".include \"asm/data/lib/sce/libvu0.c.0/data.s\"");
