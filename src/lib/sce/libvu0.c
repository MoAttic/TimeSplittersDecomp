#include "../../../include/libvu0.h"
#include "../../../include/ps2regs.h"
/* VU0 macro mode uses the vector registers directly. The compiler supplies
 * the operands and the assembler places the store in the return slot.
 * C has no form for the COP2 (v...), qmtc2, cfc2, lqc2, sqc2 and 128-bit
 * multimedia instructions, so the routines that use them stay in assembly. */
typedef int IntVector[4];
typedef Vector Matrix[4];

__asm__(".set push\n.set arch=r5900");

/* Coefficients of the odd powers of the sine series, ninth down to third. */
Vector S5432 = { 2.60188699e-06f, -0.000198074136f, 0.0083330255f, -0.166666567f };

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

/**
 * Transforms a homogeneous vector by a matrix whose rows are its basis vectors.
 * @behavior Computes matrix[0]*x + matrix[1]*y + matrix[2]*z + matrix[3]*w. Runs on VU0 in
 * macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param matrix transform; MUST be 16-byte aligned
 * @param in vector to transform; MUST be 16-byte aligned
 */
void sceVu0ApplyMatrix(Vector out, Matrix matrix, const Vector in)
{
	__asm__ volatile(LOAD_MATRIX("%1") TRANSFORM("%2") STORE("$vf9")
		: : "r"(out), "r"(matrix), "r"(in) : "memory");
}

/* Advance both vectors after transforming a row. */
#define NEXT_ROW(count, in, out) \
	"addi " count "," count ",-1\n\taddi " in "," in ",16\n\t" \
	"bne $0," count ",1b\n\taddi " out "," out ",16\n\t"

/**
 * Concatenates two transforms so that b acts first and a second.
 * @behavior Each row of out is row i of b transformed by a. out MAY alias a or b. Runs on VU0
 * in macro mode and overwrites VU0 registers.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param a outer transform; MUST be 16-byte aligned
 * @param b inner transform; MUST be 16-byte aligned
 */
void sceVu0MulMatrix(Matrix out, Matrix a, Matrix b)
{
	register int rows __asm__("$7");

	__asm__ volatile(".set noreorder\n\t" LOAD_MATRIX("%3")
		"li %2,4\n\t1:\n\t" TRANSFORM("%1") STORE("$vf9") "\n\t"
		NEXT_ROW("%2", "%1", "%0") ".set reorder"
		: "+r"(out), "+r"(b), "=&r"(rows) : "r"(a) : "memory");
}

/**
 * Computes the cross product of two 3D vectors.
 * @behavior Sets out.xyz to a x b and out.w to 0. Runs on VU0 in macro mode and overwrites VU0
 * registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param a left operand; MUST be 16-byte aligned
 * @param b right operand; MUST be 16-byte aligned
 */
void sceVu0OuterProduct(Vector out, const Vector a, const Vector b)
{
	__asm__ volatile(LOAD_LEFT LOAD_RIGHT
		"vopmula.xyz $ACCxyz,$vf4xyz,$vf5xyz\n\t"
		"vopmsub.xyz $vf6xyz,$vf5xyz,$vf4xyz\n\t"
		"vsub.w $vf6w,$vf6w,$vf6w\n\t" STORE("$vf6")
		: : "r"(out), "r"(a), "r"(b) : "memory");
}

#define SUM_XYZ "vaddy.x $vf5x,$vf5x,$vf5y\n\tvaddz.x $vf5x,$vf5x,$vf5z\n\t"

/**
 * Computes the 3D dot product.
 * @behavior Ignores both w components. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param a first vector; MUST be 16-byte aligned
 * @param b second vector; MUST be 16-byte aligned
 * @return ax*bx + ay*by + az*bz
 */
float sceVu0InnerProduct(const Vector a, const Vector b)
{
	float result;

	__asm__ volatile(LOAD_LEFT LOAD_RIGHT
		"vmul.xyz $vf5xyz,$vf4xyz,$vf5xyz\n\t" SUM_XYZ
		"qmfc2 $2,$vf5\n\tmtc1 $2,%0"
		: "=f"(result) : "r"(a), "r"(b) : "$2", "memory");
	return result;
}

/**
 * Scales a 3D direction to unit length.
 * @behavior Divides x, y and z by their Euclidean length and sets w to 0. A zero vector is not
 * reported; the VU saturates the division and the result is zero. Runs on VU0 in macro mode
 * and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param in vector to normalize; MUST be 16-byte aligned
 */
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

/**
 * Swaps the rows and columns of a 4x4 matrix.
 * @behavior Reads all rows before writing, so out MAY alias in. Uses EE 128-bit integer
 * operations only.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param in source matrix; MUST be 16-byte aligned
 */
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

/**
 * Inverts a rigid transform made of a rotation and a translation.
 * @behavior Transposes the 3x3 rotation and sets the translation to the negated original
 * rotated by that transpose, keeping in[3][3]. Scale or shear gives a wrong result. out MAY
 * alias in. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param in rotation rows MUST be orthonormal with w 0; MUST be 16-byte aligned
 */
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

/**
 * Divides all four components by one scalar.
 * @behavior Computes one reciprocal and multiplies. Division by zero is not reported and
 * saturates. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param in dividend; MUST be 16-byte aligned
 * @param scale divisor; SHOULD NOT be 0
 */
void sceVu0DivVector(Vector out, const Vector in, float scale)
{
	DIVIDE("xyzw", out, in, scale);
}

/**
 * Divides x, y and z by one scalar and passes w through.
 * @behavior Computes one reciprocal and multiplies; out.w is in.w. Division by zero saturates.
 * Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param in dividend; MUST be 16-byte aligned
 * @param scale divisor; SHOULD NOT be 0
 */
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

/**
 * Blends two vectors linearly.
 * @behavior Sets all four components to a*weight + b*(1 - weight), so weight 1 gives a. Values
 * outside 0 to 1 extrapolate. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param a value at weight 1; MUST be 16-byte aligned
 * @param b value at weight 0; MUST be 16-byte aligned
 * @param weight blend factor
 */
void sceVu0InterVector(Vector out, const Vector a, const Vector b, float weight)
{
	INTERPOLATE("xyzw", "", out, a, b, weight);
}

/**
 * Adds two vectors component by component.
 * @behavior Sets every component x, y, z and w of out to a + b. Runs on VU0 in macro mode and
 * overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param a first operand; MUST be 16-byte aligned
 * @param b second operand; MUST be 16-byte aligned
 */
void sceVu0AddVector(Vector out, const Vector a, const Vector b)
{
	BINARY("vadd", out, a, b);
}

/**
 * Subtracts one vector from another component by component.
 * @behavior Sets every component x, y, z and w of out to a - b. Runs on VU0 in macro mode and
 * overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param a first operand; MUST be 16-byte aligned
 * @param b second operand; MUST be 16-byte aligned
 */
void sceVu0SubVector(Vector out, const Vector a, const Vector b)
{
	BINARY("vsub", out, a, b);
}

/**
 * Multiplies two vectors component by component.
 * @behavior Sets every component x, y, z and w of out to a * b. Runs on VU0 in macro mode and
 * overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param a first operand; MUST be 16-byte aligned
 * @param b second operand; MUST be 16-byte aligned
 */
void sceVu0MulVector(Vector out, const Vector a, const Vector b)
{
	BINARY("vmul", out, a, b);
}

/**
 * Multiplies all four components by one scalar.
 * @behavior w is scaled too. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param in source vector; MUST be 16-byte aligned
 * @param scale factor
 */
void sceVu0ScaleVector(Vector out, const Vector in, float scale)
{
	__asm__ volatile(LOAD_LEFT LOAD_SCALE "vmulx.xyzw $vf6xyzw,$vf4xyzw,$vf5x\n\t" STORE("$vf6")
		: : "r"(out), "r"(in), "f"(scale) : "$8", "memory");
}

/**
 * Moves a transform by adding to its translation row.
 * @behavior Copies rows 0 to 2, adds offset.xyz to row 3 and keeps in[3][3]. offset.w is
 * ignored. out MAY alias in. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param in source matrix; MUST be 16-byte aligned
 * @param offset translation to add; MUST be 16-byte aligned
 */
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

/**
 * Copies one quadword.
 * @behavior Copies 16 bytes with a single 128-bit load and store.
 * @param out destination; MUST be 16-byte aligned
 * @param in source; MUST be 16-byte aligned
 * @note The 128-bit load and store stay in assembly because a C quadword copy uses another register
 * than the retail code.
 */
void sceVu0CopyVector(Vector out, const Vector in)
{
	__asm__ volatile("lq $6,0(%1)\n\tsq $6,0(%0)" : : "r"(out), "r"(in) : "$6", "memory");
}

/**
 * Copies a 4x4 matrix.
 * @behavior Loads all 64 bytes before storing, so the buffers MAY overlap.
 * @param out destination; MUST be 16-byte aligned
 * @param in source; MUST be 16-byte aligned
 * @note The 128-bit loads and stores stay in assembly because a C quadword copy uses other
 * registers than the retail code.
 */
void sceVu0CopyMatrix(Matrix out, Matrix in)
{
	/* Read every row before writing so the buffers can overlap. */
	__asm__ volatile(
		"lq $6,0(%1)\n\tlq $7,16(%1)\n\tlq $8,32(%1)\n\tlq $9,48(%1)\n\t"
		"sq $6,0(%0)\n\tsq $7,16(%0)\n\tsq $8,32(%0)\n\tsq $9,48(%0)"
		: : "r"(out), "r"(in) : "$6", "$7", "$8", "$9", "memory");
}

/**
 * Converts four floats to fixed point with 4 fraction bits, the GS coordinate format.
 * @behavior Multiplies by 16 and truncates toward zero. Runs on VU0 in macro mode and
 * overwrites VU0 registers.
 * @param out receives the 12.4 integers; MUST be 16-byte aligned
 * @param in float source; MUST be 16-byte aligned
 */
void sceVu0FTOI4Vector(IntVector out, const Vector in)
{
	CONVERT("vftoi4", out, in);
}

/**
 * Converts four floats to integers.
 * @behavior Truncates toward zero. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the integers; MUST be 16-byte aligned
 * @param in float source; MUST be 16-byte aligned
 */
void sceVu0FTOI0Vector(IntVector out, const Vector in)
{
	CONVERT("vftoi0", out, in);
}

/**
 * Converts fixed point values with 4 fraction bits to floats.
 * @behavior Converts and divides by 16. Runs on VU0 in macro mode and overwrites VU0
 * registers.
 * @param out receives the floats; MUST be 16-byte aligned
 * @param in 12.4 source; MUST be 16-byte aligned
 */
void sceVu0ITOF4Vector(Vector out, const IntVector in)
{
	CONVERT("vitof4", out, in);
}

/**
 * Converts four integers to floats.
 * @behavior Converts each component. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the floats; MUST be 16-byte aligned
 * @param in integer source; MUST be 16-byte aligned
 */
void sceVu0ITOF0Vector(Vector out, const IntVector in)
{
	CONVERT("vitof0", out, in);
}

/**
 * Sets a matrix to the identity.
 * @behavior Writes all 16 floats. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result matrix; MUST be 16-byte aligned
 */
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


/**
 * Private VU0 helper that returns the sine and cosine of an angle for the rotation routines.
 * @behavior Not callable from C. On entry VU0 vf6.x holds t = pi/2 - |angle| and EE register 7
 * is nonzero for a negative angle. On return vf4.x is the sine and vf4.y the cosine of the
 * angle. The cosine is a ninth order series in t weighted by S5432; the sine is sqrt(1 -
 * cos*cos) with the sign applied. Clobbers EE register 8, VU0 vf4 to vf8 and Q.
 * @note The body stays in assembly: it runs VU0 macro instructions and follows a private register
 * convention that C cannot declare.
 */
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

/**
 * Applies a rotation about the Z axis on top of a matrix.
 * @behavior Sets out to R times in, where a positive angle turns +X toward +Y. Sine and cosine
 * come from _sceVu0ecossin (a series and a square root), so results are approximate. Runs on
 * VU0 in macro mode and overwrites VU0 registers. Uses a private call that keeps the return
 * address in register 6.
 * @param out receives the result and MAY alias in; MUST be 16-byte aligned
 * @param in matrix to rotate; MUST be 16-byte aligned
 * @param angle radians; MUST lie within -pi to pi
 */
void sceVu0RotMatrixZ(Matrix out, Matrix in, float angle)
{
	ROTATE("vmove.xyzw $vf9xyzw,$vf0xyzw\n\tvsub.xyz $vf9xyz,$vf9xyz,$vf9xyz\n\t"
		"vmr32.xyzw $vf8xyzw,$vf9xyzw\n\tvsub.zw $vf4zw,$vf4zw,$vf4zw\n\t"
		"vaddx.y $vf6y,$vf5y,$vf4x\n\tvaddy.x $vf6x,$vf5x,$vf4y\n\t"
		"vsubx.x $vf7x,$vf5x,$vf4x\n\tvaddy.y $vf7y,$vf5y,$vf4y\n\t");
}

/**
 * Applies a rotation about the X axis on top of a matrix.
 * @behavior Sets out to R times in, where a positive angle turns +Y toward +Z. Sine and cosine
 * come from _sceVu0ecossin (a series and a square root), so results are approximate. Runs on
 * VU0 in macro mode and overwrites VU0 registers. Uses a private call that keeps the return
 * address in register 6.
 * @param out receives the result and MAY alias in; MUST be 16-byte aligned
 * @param in matrix to rotate; MUST be 16-byte aligned
 * @param angle radians; MUST lie within -pi to pi
 */
void sceVu0RotMatrixX(Matrix out, Matrix in, float angle)
{
	ROTATE(FIXED_AXIS("x", "$vf6")
		"vaddx.z $vf7z,$vf5z,$vf4x\n\tvaddy.y $vf7y,$vf5y,$vf4y\n\t"
		"vsubx.y $vf8y,$vf5y,$vf4x\n\tvaddy.z $vf8z,$vf5z,$vf4y\n\t");
}

/**
 * Applies a rotation about the Y axis on top of a matrix.
 * @behavior Sets out to R times in, where a positive angle turns +Z toward +X. Sine and cosine
 * come from _sceVu0ecossin (a series and a square root), so results are approximate. Runs on
 * VU0 in macro mode and overwrites VU0 registers. Uses a private call that keeps the return
 * address in register 6.
 * @param out receives the result and MAY alias in; MUST be 16-byte aligned
 * @param in matrix to rotate; MUST be 16-byte aligned
 * @param angle radians; MUST lie within -pi to pi
 */
void sceVu0RotMatrixY(Matrix out, Matrix in, float angle)
{
	ROTATE(FIXED_AXIS("y", "$vf7")
		"vsubx.z $vf6z,$vf5z,$vf4x\n\tvaddy.x $vf6x,$vf5x,$vf4y\n\t"
		"vaddx.x $vf8x,$vf5x,$vf4x\n\tvaddy.z $vf8z,$vf5z,$vf4y\n\t");
}

/**
 * Applies three Euler rotations to a matrix.
 * @behavior Rotates about Z, then Y, then X, giving Rx * Ry * Rz * in. Runs on VU0 in macro
 * mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias in; MUST be 16-byte aligned
 * @param in matrix to rotate; MUST be 16-byte aligned
 * @param angles x, y and z angles in radians, each within -pi to pi; w is ignored; MUST NOT
 * overlap out
 */
void sceVu0RotMatrix(Matrix out, Matrix in, const Vector angles)
{
	sceVu0RotMatrixZ(out, in, angles[2]);
	sceVu0RotMatrixY(out, out, angles[1]);
	sceVu0RotMatrixX(out, out, angles[0]);
}

/**
 * Limits every component to a common range.
 * @behavior Applies max with low and then min with high to x, y, z and w, so high wins if the
 * bounds cross. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param in source vector; MUST be 16-byte aligned
 * @param low lower bound
 * @param high upper bound
 */
void sceVu0ClampVector(Vector out, const Vector in, float low, float high)
{
	__asm__ volatile(
		"mfc1 $8,%2\n\tmfc1 $9,%3\n\tlqc2 $vf6,0(%1)\n\t"
		"qmtc2 $8,$vf4\n\tqmtc2 $9,$vf5\n\t"
		"vmaxx.xyzw $vf6xyzw,$vf6xyzw,$vf4x\n\t"
		"vminix.xyzw $vf6xyzw,$vf6xyzw,$vf5x\n\t" STORE("$vf6")
		: : "r"(out), "r"(in), "f"(low), "f"(high) : "$8", "$9", "memory");
}

/**
 * Builds the world to camera transform from a camera pose.
 * @behavior Forms the X axis from up x direction, the Z axis from direction and Y from Z x X,
 * places it at position and inverts it. up MUST NOT be parallel to direction and neither may
 * be zero.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param position camera position in world space; MUST be 16-byte aligned
 * @param direction view direction, any length; MUST be 16-byte aligned
 * @param up reference vector, any length; MUST be 16-byte aligned
 */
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

/**
 * Builds the matrix that turns a surface normal into the intensities of three parallel lights.
 * @behavior Negates and normalizes each light direction and stores them as columns, with row
 * and column 3 taken from the identity. Applying it to a normal yields one dot product per
 * light; values may be negative and SHOULD be clamped.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param a direction light 0 travels; MUST be 16-byte aligned
 * @param b direction light 1 travels; MUST be 16-byte aligned
 * @param c direction light 2 travels; MUST be 16-byte aligned
 */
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

/**
 * Gathers three light colours and the ambient colour into one matrix.
 * @behavior Copies the vectors to rows 0 to 3, so applying it to (i0, i1, i2, 1) gives the lit
 * colour.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param a colour of light 0; MUST be 16-byte aligned
 * @param b colour of light 1; MUST be 16-byte aligned
 * @param c colour of light 2; MUST be 16-byte aligned
 * @param ambient ambient colour; MUST be 16-byte aligned
 */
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

/**
 * Builds the perspective projection from camera space to GS screen space.
 * @behavior After division by w, which equals camera z, a point lands at x = screen*ax*x/z +
 * cx, y = screen*ay*y/z + cy, and depth runs from zmax at near to zmin at far. near and far
 * MUST differ. The result is not clamped.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param screen distance from the eye to the projection plane
 * @param ax horizontal aspect scale
 * @param ay vertical aspect scale
 * @param cx screen centre X
 * @param cy screen centre Y
 * @param zmin depth value at the far plane
 * @param zmax depth value at the near plane
 * @param near near plane distance
 * @param far far plane distance
 */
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

/**
 * Builds the matrix that flattens geometry onto the plane nx*x + ny*y + c*z = 1 as its shadow.
 * @behavior With point 0 it projects along the direction light, and w stays 1. Otherwise light
 * is a position and the projected point needs division by w. light.w is ignored. The
 * directional form divides by the dot product of the normal and light, so the two MUST NOT be
 * perpendicular.
 * @param out receives the result matrix; MUST be 16-byte aligned
 * @param light light direction or position
 * @param nx plane normal X over plane distance
 * @param ny plane normal Y over plane distance
 * @param c plane normal Z over plane distance
 * @param point nonzero for a point light, 0 for a parallel light
 * @note The register pins and empty assembly barriers reproduce the retail floating point
 * allocation and order. They are not hardware requirements.
 */
void sceVu0DropShadowMatrix(Matrix out, const Vector light, float nx, float ny, float c, int point)
{
	float a = nx;
	register float b __asm__("$f15") = ny;
	register float dot __asm__("$f0");
	float scale;

	/* The dot product adjusts the diagonal for a point light. */
	if (point) {
		float x;
		float y;
		register float z __asm__("$f3");
		register float ax __asm__("$f9");
		register float by __asm__("$f10");
		float cz;
		float unit;
		register float mx __asm__("$f7");
		float my;
		float mz;
		register float bx __asm__("$f7");
		float ay;
		float cx;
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
		cy = c * y;
		out[0][1] = ay;
		unit = dot - unit;
		ax += dot;
		out[2][0] = cx;
		__asm__ volatile("" : "+f"(dot) : : "memory");
		by += dot;
		out[2][1] = cy;
		__asm__ volatile("" : "+f"(dot) : : "memory");
		cz += dot;
		out[3][3] = unit;
		az = a * z;
		out[0][0] = ax;
		bz = b * z;
		out[1][1] = by;
		out[2][2] = cz;
		out[0][2] = az;
		out[1][2] = bz;
	} else {
		float x;
		float y;
		float z;
		register float ax __asm__("$f5");
		register float by __asm__("$f6");
		register float cz __asm__("$f8");
		register float mx __asm__("$f9");
		register float my __asm__("$f11");
		float mz;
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
		out[2][3] = 0.0f;
		cy = c * y;
		my = -y;
		dot += cz;
		bx = b * x;
		az = a * z;
		scale /= dot;
		ax -= dot;
		by -= dot;
		cz -= dot;
		__asm__ volatile("" : "+f"(b) : "f"(cz) : "memory");
		bz = b * z;
		dot = -dot;
		__asm__ volatile("" : "+f"(c) : "f"(dot) : "memory");
		cx = c * x;
		ay = a * y;
		mz = -z;
		dot = scale * dot;
		ax = scale * ax;
		bx = scale * bx;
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

/**
 * Projects an array of vertices to GS integer coordinates.
 * @behavior Transforms by the matrix, divides x, y and z by w, then converts to integers with
 * 4 fraction bits; w is converted without being divided. The loop tests count after the first
 * vertex. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives count integer vectors; MUST be 16-byte aligned
 * @param matrix full vertex to screen transform; MUST be 16-byte aligned
 * @param in count source vertices; MUST be 16-byte aligned
 * @param count number of vertices; MUST be at least 1
 * @param mode 0 keeps 4 fraction bits in z and w, nonzero drops them from z and w
 */
void sceVu0RotTransPersN(IntVector *out, Matrix matrix, Vector *in, int count, int mode)
{
	__asm__ volatile(".set noreorder\n\t" LOAD_MATRIX("%3") "1:\n\t" TRANSFORM("%1")
		PROJECT("%4") ".set noreorder\n\t" STORE("$vf10") "\n\t" NEXT_ROW("%2", "%1", "%0") ".set reorder"
		: "+r"(out), "+r"(in), "+r"(count) : "r"(matrix), "r"(mode) : "memory");
}

/**
 * Projects one vertex to GS integer coordinates.
 * @behavior Transforms by the matrix, divides x, y and z by w, then converts to integers with
 * 4 fraction bits; w is converted without being divided. There is no clipping. Runs on VU0 in
 * macro mode and overwrites VU0 registers.
 * @param out receives the integer vector; MUST be 16-byte aligned
 * @param matrix full vertex to screen transform; MUST be 16-byte aligned
 * @param in source vertex; MUST be 16-byte aligned
 * @param mode 0 keeps 4 fraction bits in z and w, nonzero drops them from z and w
 */
void sceVu0RotTransPers(IntVector out, Matrix matrix, const Vector in, int mode)
{
	__asm__ volatile(".set noreorder\n\t" LOAD_MATRIX("%1") TRANSFORM("%2")
		PROJECT("%3") STORE("$vf10")
		: : "r"(out), "r"(matrix), "r"(in), "r"(mode) : "memory");
}

/**
 * Copies x, y and z only.
 * @behavior out.w is left unchanged.
 * @param out destination
 * @param in source
 */
void sceVu0CopyVectorXYZ(Vector out, const Vector in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
}

/**
 * Blends two positions linearly and keeps the first w.
 * @behavior Sets x, y and z to a*weight + b*(1 - weight) and w to a.w. Runs on VU0 in macro
 * mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param a value at weight 1; MUST be 16-byte aligned
 * @param b value at weight 0; MUST be 16-byte aligned
 * @param weight blend factor
 */
void sceVu0InterVectorXYZ(Vector out, const Vector a, const Vector b, float weight)
{
	INTERPOLATE("xyz", "vmove.w $vf9w,$vf4w\n\t", out, a, b, weight);
}

/**
 * Multiplies x, y and z by one scalar and passes w through.
 * @behavior out.w is in.w. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param out receives the result and MAY alias an input; MUST be 16-byte aligned
 * @param in source vector; MUST be 16-byte aligned
 * @param scale factor
 */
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

/**
 * Tests whether a projected point falls outside the 4096 by 4096 drawing area.
 * @behavior Fails a point unless 0 < x < 4096, 0 < y < 4096 and w > 0, using the VU0 sticky
 * zero and sign flags, which it clears first. z is not tested. Runs on VU0 in macro mode and
 * overwrites VU0 registers.
 * @param point screen space point in float pixels; MUST be 16-byte aligned
 * @return nonzero if outside, 0 if inside
 */
int sceVu0ClipScreen(const Vector point)
{
	unsigned int status;

	__asm__ volatile(SCREEN_LIMIT "lqc2 $vf7,0(%1)\n\tqmtc2 %0,$vf6\n\tctc2 $0,$vi16\n\t"
		CLIP_POINT("$vf7", "$vf6") READ_STATUS
		: "=&r"(status) : "r"(point) : "memory");
	return status & 0xc0;
}

/**
 * Tests whether any corner of a projected triangle leaves the 4096 by 4096 drawing area.
 * @behavior Applies the test of sceVu0ClipScreen to all three points and merges the flags.
 * Runs on VU0 in macro mode and overwrites VU0 registers.
 * @param a first corner; MUST be 16-byte aligned
 * @param b second corner; MUST be 16-byte aligned
 * @param c third corner; MUST be 16-byte aligned
 * @return nonzero if any corner is outside, 0 if all are inside
 */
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

/**
 * Tests whether every vertex of a set is outside a clip volume, so the set can be skipped.
 * @behavior Transforms each point and passes it when low.x*w < x < high.x*w, the same for y,
 * and low.w < w < high.w; z is not tested. Stops at the first point that passes. Each point is
 * judged alone, so a primitive that spans the volume with no vertex inside is also reported
 * outside. Runs on VU0 in macro mode and overwrites VU0 registers.
 * @hazard Loads the vector after the point being tested, up to points[count]; that memory MUST
 * be readable.
 * @param low lower bounds; MUST be 16-byte aligned
 * @param high upper bounds; MUST be 16-byte aligned
 * @param matrix vertex to clip space transform; MUST be 16-byte aligned
 * @param points vertices to test; MUST be 16-byte aligned
 * @param count number of vertices; MUST be at least 1
 * @return 1 if every point is outside, 0 as soon as one is inside
 */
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


/**
 * Resets VIF0 and VU0 to a known idle state.
 * @behavior Clears VIF0_MARK and VIF0_ERR, resets VIF0, sets the VU0 reset bit (2) in control
 * register vi28, then writes two quadwords of VIF codes to the VIF0 FIFO that set STCYCL 4/4
 * and clear the STMASK data, STMOD and ITOP. Any transfer or microprogram in flight is lost.
 */
void sceVpu0Reset(void)
{
	register const unsigned int *init;
	register unsigned int *fifo __asm__("$5");
	static unsigned int init_vif_regs[8] __attribute__((aligned(16))) = {
		0x01000404, 0x20000000, 0x00000000, 0x05000000,
		0x04000000, 0x00000000, 0x00000000, 0x00000000,
	};

	*(volatile int *)EE_VIF0_MARK = 0;
	*(volatile int *)EE_VIF0_ERR = 0;
	*(volatile int *)EE_VIF0_FBRST = 1;
	__asm__ volatile(".set noreorder\n\tcfc2 $8,$vi28\n\tori $8,$8,2\n\tctc2 $8,$vi28\n\tsync.p\n\t.set reorder"
		: : : "$8", "memory");
	/* Send both quadwords to the same VIF0 FIFO port. */
	init = init_vif_regs;
	fifo = (unsigned int *)EE_VIF0_FIFO;
	__asm__ volatile("lq $2,0(%0)\n\tsq $2,0(%1)\n\tlq $3,16(%0)\n\tsq $3,0(%1)"
		: : "r"(init), "r"(fifo) : "$2", "$3", "memory");
}

__asm__(".set pop\n.text\n.align 3");
