float __kernel_sinf(float x, float tail, int reduced)
{
	register int raw __asm__("$2");
	register int magnitude __asm__("$4");
	register int mask __asm__("$3");
	register int mode __asm__("$5") = reduced;
	float z, v, r;
	const float s1 = -1.6666667163e-1f, s2 = 8.3333337680e-3f;
	const float s3 = -1.9841270114e-4f, s4 = 2.7557314297e-6f;
	const float s5 = -2.5050759689e-8f, s6 = 1.5896910177e-10f;

	__asm__("" : "+r"(mode));
	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x));
	magnitude = raw;
	__asm__("" : "+r"(magnitude));
	mask = 0x7fffffff;
	__asm__("" : "+r"(mask) : "r"(magnitude));
	raw = 0x31ff0000;
	magnitude &= mask;
	__asm__("" : "+r"(magnitude), "+r"(raw));
	raw |= 0xffff;
	if (magnitude <= raw && (int)x == 0)
		return x;
	z = x * x;
	v = z * x;
	r = s2 + z * (s3 + z * (s4 + z * (s5 + z * s6)));
	if (!mode)
		return x + v * (s1 + z * r);
	return x - ((z * (0.5f * tail - v * r) - tail) - v * s1);
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/kf_sin.c.0/rodata.s\"");
