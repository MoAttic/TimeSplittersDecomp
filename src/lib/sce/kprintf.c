#include "../../../include/kprintf.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"

int kputchar(int c)
{
	int busy, result;

	do {
		busy = *(volatile unsigned int *)EE_SIO_ISR & 0x8000;
		PAD_SHORT_LOOP(busy);
		result = c;
	} while (busy);
	*(volatile unsigned char *)EE_SIO_TXFIFO = c;
	return result;
}

extern int lineCount __attribute__((section(".data")));
__asm__("lineCount = _putchar - 4");
extern char linebuf[128];
extern void kputs(const char *line);

/* Restore the return address after forming the newline address.
 * The two saved pointers remain available until the terminator move. */
__asm__(".macro ld link,slot\n.purgem ld\n"
	".macro addu dst,index,base\n.purgem addu\n"
	"addu \\dst,\\index,\\base\nld \\link,\\slot\n"
	".macro ld first,one\n.purgem ld\n"
	".macro ld second,two\n.purgem ld\n"
	".macro daddu out,end,z\n.purgem daddu\n"
	"daddu \\out,\\end,\\z\nld \\first,\\one\nld \\second,\\two\n"
	".endm\n.endm\n.endm\n.endm\n.endm");

void deci2Putchar(int c)
{
	register int index __asm__("$3");
	register char *buffer __asm__("$2");
	register unsigned int high __asm__("$18");

	__asm__("lui %0,%%hi(linebuf)" : "=r"(high));
	if (lineCount >= 126) {
		__asm__ volatile("addiu %0,%1,%%lo(linebuf)" : "=r"(buffer) : "r"(high));
		__asm__("" : "+r"(buffer));
		lineCount = 0;
		buffer[127] = 0;
		kputs(buffer);
	}
	index = lineCount;
	if (c == '\n') {
		register char *base __asm__("$4");
		register char *end __asm__("$3");
		register int offset __asm__("$2");

		offset = *(volatile int *)&lineCount;
		__asm__ volatile("lui %0,%%hi(linebuf)" : "=r"(base) : "r"(offset));
		__asm__("addiu %0,%0,%%lo(linebuf)" : "+r"(base));
		__asm__("" : "+r"(base), "+r"(offset));
		lineCount = 0;
		end = (char *)(offset + (unsigned int)base);
		__asm__("" : "+r"(end));
		*end = c;
		buffer = end;
		__asm__("" : "+r"(buffer));
		buffer[1] = 0;
		kputs(base);
	} else {
		__asm__ volatile("addiu %0,%1,%%lo(linebuf)" : "=r"(buffer) : "r"(high));
		__asm__("" : "+r"(buffer), "+r"(index));
		*(char *)(index + (unsigned int)buffer) = c;
		lineCount = index + 1;
	}
}

void serialPutchar(int c)
{
	if (c == '\n') {
		kputchar('\r');
		kputchar('\n');
	} else
		kputchar(c);
}

/* The formatter passes the raw double bits and handles the sign separately. */
int ftoi(unsigned long long bits)
{
	register unsigned long long mantissa __asm__("$5") = bits;
	register long long power __asm__("$6");
	register unsigned long long temp __asm__("$2");
	register unsigned long long shift __asm__("$3");
	register unsigned long long low __asm__("$4");

	__asm__("" : "+r"(mantissa));
	temp = mantissa << 1;
	__asm__("" : "+r"(temp));
	power = temp >> 53;
	__asm__("" : "+r"(power));
	power -= 1075;

	__asm__("" : "+r"(power));
	if (power < -53)
		return 0;
	if (power > 12)
		return 9999;
	temp = mantissa << 12;
	__asm__("" : "+r"(temp));
	shift = 1ULL << 52;
	__asm__("" : "+r"(shift));
	mantissa = temp >> 12;
	__asm__("" : "+r"(mantissa));
	mantissa |= shift;
	if (power < 0) {
		power = -power;
		/* Keep two rounding bits. The EE masks variable shifts to six bits. */
		shift = power - 2;
		__asm__("" : "+r"(shift));
		__asm__("dsrlv %0,%0,%1" : "+r"(mantissa) : "r"((int)shift));
		low = mantissa & 3;
		__asm__("" : "+r"(low));
		if (low == 3) {
			temp = mantissa >> 2;
			__asm__("" : "+r"(temp));
			mantissa = temp + 1;
		} else
			mantissa >>= 2;
	} else {
		temp = (int)power;
		__asm__("dsllv %0,%0,%1" : "+r"(mantissa) : "r"(temp));
	}
	return (int)mantissa;
}

double itof(long long input)
{
	long long power = 0;
	unsigned long long sign = 0;
	long long magnitude, exponent;

	if (input == 0)
		return 0.0;
	magnitude = input;
	if (input < 0) {
		magnitude = -input;
		sign = 1ULL << 63;
	}
	while (magnitude != 1) {
		magnitude >>= 1;
		PAD_SHORT_LOOP(magnitude);
		power++;
	}
	exponent = power + 1023;
	if (power < 53)
		__asm__("dsllv %0,%0,%1\n\tdsra %0,%0,12" : "+r"(input) : "r"((int)(64 - power)));
	return sign | ((unsigned long long)exponent << 52) | input;
}

extern int kprintf(const char *fmt, ...);
extern void (*_putchar)(int) __attribute__((section(".data")));
typedef unsigned long long real_bits;
extern int dpcmp(real_bits a, real_bits b);
extern real_bits dpmul(real_bits a, real_bits b);
extern real_bits dpdiv(real_bits a, real_bits b);
extern real_bits dpsub(real_bits a, real_bits b);
extern real_bits __fixunsdfdi(real_bits a);
extern const char mantissa[], positivePower[], negativePower[];
extern const real_bits tenth, smallScale, lowerLimit, largeScale;

/* Pair the initial zero with the input save and pass it after saving
   the two format registers. */
__asm__(".macro daddu zero,a,b\n.purgem daddu\n"
	".macro sd reg,slot\n.purgem sd\nsd \\reg,\\slot\ndaddu \\zero,\\a,\\b\n"
	".macro daddu input,arg,z\n.purgem daddu\ndaddu \\input,\\arg,\\z\n"
	".macro daddu dst,src,nil\n.purgem daddu\n"
	".macro jal call\n.purgem jal\ndaddu \\dst,\\src,\\nil\njal \\call\n"
	".endm\n.endm\n.endm\n.endm\n.endm");

void printfloat(real_bits value)
{
	register int exponent __asm__("$17") = 0;
	register real_bits ten __asm__("$18") = 0;
	register real_bits limit __asm__("$5");
	register real_bits scale __asm__("$19");
	register unsigned int formatPage __asm__("$21");
	register unsigned int expPage __asm__("$20");
	register const char *format __asm__("$4");
	__asm__("" : "+r"(ten));

	limit = ten;
	__asm__("" : "+r"(limit));
	if (dpcmp(value, limit) < 0) {
		value = dpsub(ten, value);
		_putchar('-');
	}
	__asm__ volatile(".set push\n\t.set noat\n\tlui $1,%%hi(tenth)\n\tld %0,%%lo(tenth)($1)\n\t.set pop" : "=r"(limit) : : "$1");
	if (dpcmp(value, limit) < 0) {
		ten = 0x4024000000000000ULL;
		__asm__("lui %0,%%hi(mantissa)" : "=r"(formatPage));
		__asm__ volatile(".set push\n\t.set noat\n\tlui $1,%%hi(smallScale)\n\tld %0,%%lo(smallScale)($1)\n\t.set pop" : "=r"(scale) : : "$1");
		__asm__("lui %0,%%hi(negativePower)" : "=r"(expPage));
		for (;;) {
			__asm__ volatile(".set push\n\t.set noat\n\tlui $1,%%hi(lowerLimit)\n\tld %0,%%lo(lowerLimit)($1)\n\t.set pop" : "=r"(limit) : : "$1");
			if (dpcmp(value, limit) >= 0)
				break;
			value = dpmul(value, ten);
			exponent--;
		}
	} else {
		int compare;
		limit = 0x3ff0000000000000ULL;
		__asm__("" : "+r"(limit));
		ten = 0x4024000000000000ULL;
		__asm__("lui %0,%%hi(mantissa)" : "=r"(formatPage));
		compare = dpcmp(value, limit);
		__asm__ volatile(".set push\n\t.set noat\n\tlui $1,%%hi(largeScale)\n\tld %0,%%lo(largeScale)($1)\n\t.set pop" : "=r"(scale) : : "$1");
		__asm__("lui %0,%%hi(negativePower)" : "=r"(expPage));
		/* Enter through the scale comparison on the first pass. */
		__asm__ volatile(".macro daddu arg,value,z\n.purgem daddu\nb 1f\n"
			".macro dli reg,bits\n.purgem dli\n1: dli \\reg,\\bits\n.endm\n.endm");
		if (compare >= 0) do {
			value = dpdiv(value, ten);
			exponent++;
		} while (dpcmp(value, 0x3ff0000000000000ULL) >= 0);
		__asm__("" : "+r"(value));
	}
	{
		int digits = ftoi(__fixunsdfdi(dpmul(value, scale)));
		__asm__("addiu %0,%1,%%lo(mantissa)" : "=r"(format) : "r"(formatPage));
		kprintf(format, digits);
	}
	__asm__("addiu %0,%1,%%lo(negativePower)" : "=r"(format) : "r"(expPage));
	/* Pass the exponent before restoring the caller's registers. */
	__asm__ volatile(".macro lui reg,hi\n.purgem lui\n"
		".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,\\src,\\z\nlui \\reg,\\hi\n"
		".macro ld link,slot\n.purgem ld\nld \\link,\\slot\n"
		".macro ld saved,where\n.purgem ld\n"
		".macro addiu out,base,lo\n.purgem addiu\naddiu \\out,\\base,\\lo\nld \\saved,\\where\n"
		".endm\n.endm\n.endm\n.endm\n.endm");
	if (exponent >= 0) {
		__asm__("" : "+r"(exponent));
		kprintf(positivePower, exponent);
	} else {
		__asm__("" : "+r"(exponent));
		__asm__ volatile("" ::: "memory");
		kprintf(format, exponent);
	}
}

/* The US 2.0 mantissa format is the last string of the preceding unit. */
#ifndef VERSION_US_2_0
__asm__(".pushsection .rodata\n.asciz \"0.%d\"\n.balign 8\n.popsection");
#endif
__asm__(".pushsection .rodata\n"
	"positivePower: .asciz \"e+%d\"\n.balign 8\n"
	"negativePower: .asciz \"e%d\"\n.balign 8\n"
	"tenth: .double 0.1\nsmallScale: .double 1000000.0\n"
	"lowerLimit: .double 0.1\nlargeScale: .double 1000000.0\n"
	".space 8\n.popsection\nmantissa = positivePower - 8");

extern real_bits fptodp(float value);

/* Keep the callback address local to each conversion so that the
   conversion's scratch register can be reused for the address. */
#define OUTPUT_REF(name) \
	extern void (*name)(int) __attribute__((section(".data"))); \
	__asm__(#name " = _putchar")
OUTPUT_REF(putOctal);
OUTPUT_REF(putHex);
OUTPUT_REF(putSign);
OUTPUT_REF(putDecimal);
OUTPUT_REF(putUnsigned);
OUTPUT_REF(putZero);
OUTPUT_REF(putEmpty);
OUTPUT_REF(putString);
OUTPUT_REF(putChar);
OUTPUT_REF(putLiteral);
#undef OUTPUT_REF

#define NEXT(type) (*(type *)((args += 8) - 8))
#define NUMBER(type) (length == 'l' ? NEXT(type long long) : \
		      length == 'h' ? NEXT(type short) : NEXT(type int))
#define PRINT_DIGITS(emit) { \
	if (padding && padding < digits) \
		digits = padding; \
	while (*digits) \
		emit(*digits++); \
}

/* Start sign extension before clearing the padding pointer. */
__asm__(".macro b test\n.purgem b\nb \\test\n.macro daddu pad,z,nil\n.purgem daddu\n"
	".macro sll d,r,n\n.purgem sll\nsll \\d,\\r,\\n\ndaddu \\pad,\\z,\\nil\n"
	".endm\n.endm\n.endm");
int _printf(const char *format, char *input)
{
	register const char *fmt __asm__("$19") = format;
	register char *args __asm__("$18") = input;
	char buffer[32];
	register char *digits __asm__("$16");
	register char *padding __asm__("$20");
	register int length __asm__("$7");
	register int width __asm__("$3");
	register int first __asm__("$5");
	register int second __asm__("$6");
	register unsigned long long number __asm__("$17");
	register long long decimal __asm__("$17");
	float value;
	register int current __asm__("$2");
	register char *last __asm__("$2");
	register char *str __asm__("$3");

	/* Index by the conversion byte minus ASCII zero. Unhandled bytes
	   consume no argument. The table follows the floating point constants. */
#define SKIP_TEN &&advance, &&advance, &&advance, &&advance, &&advance, \
		 &&advance, &&advance, &&advance, &&advance, &&advance
	static void *const conversions[] __attribute__((aligned(4))) = {
		&&zero, SKIP_TEN, SKIP_TEN, SKIP_TEN, SKIP_TEN, SKIP_TEN,
		&&character, &&decimalCase, &&floating, &&floating, &&advance,
		&&shortCase, &&advance, &&advance, &&advance, &&longCase,
		&&advance, &&advance, &&octal, &&advance, &&advance, &&advance,
		&&string, &&advance, &&unsignedCase, &&advance, &&advance, &&hex
	};
#undef SKIP_TEN
	register int codeIndex __asm__("$4");
	register int byte __asm__("$3");
	register int shift __asm__("$2");
	register void *dest __asm__("$4");
	register void *const *address __asm__("$3");
	goto test;
	while (1) {
		byte = *(unsigned char *)fmt;
		__asm__("sll %0,%1,24" : "=r"(shift) : "r"(byte));
		padding = 0;
		length = 0;
		codeIndex = shift >> 24;
		if (codeIndex == '%') {
next:
			shift = *(unsigned char *)++fmt - '0';
			codeIndex = (signed char)shift;
			byte = (unsigned int)codeIndex < sizeof(conversions) / sizeof(conversions[0]);
			if (!byte)
				goto advance;
			{
				register void *const *table __asm__("$2") = conversions;
				byte = codeIndex * sizeof(*table);
				address = (void *const *)((char *)table + byte);
			}
			__asm__("" : "+r"(address));
			dest = *address;
			goto *dest;

zero:
			width = fmt[1];
			first = width - '0';
			second = fmt[2];
			if ((unsigned char)first < 10) {
				if ((unsigned int)(second - '0') < 10) {
					width = 10;
					width = first * width - '0';
					__asm__("" : "+r"(width));
					width += second;
					fmt += 2;
					if (width > 31)
						width = 31;
				} else {
					width = first;
					fmt++;
				}
				last = buffer + 31;
				__asm__("" : "+r"(last));
				/* Set the padding start in the width test delay slot. */
				__asm__(
				    ".macro subu pad,last,count\n.purgem subu\n.macro blez width,next\n"
				    ".purgem blez\nblez \\width,\\next\nsubu "
				    "\\pad,\\last,\\count\n.endm\n.endm");
				padding = last - width;
				{
					char *fill = padding;
					while (width > 0) {
						*fill = '0';
						width--;
						PAD_SHORT_LOOP(width);
						fill++;
					}
				}
			}
			goto next;
longCase:
			length = 'l';
			goto next;
shortCase:
			length = 'h';
			goto next;
octal:
			number = NUMBER(unsigned);
			digits = buffer + 31;
			*digits = 0;
			if (!number)
				*--digits = '0';
			else {
				while (number) {
					__asm__ volatile("" : : : "memory");
					*--digits = '0' + (number & 7);
					number >>= 3;
				}
			}
			PRINT_DIGITS(putOctal);
			goto advance;
hex:
			/* Reuse the comparison register for the character in the delay slot.
			   Decrement the output pointer before narrowing the character. */
			__asm__(".macro sltu d,n,c\n.purgem sltu\nsltu $2,\\n,\\c\n"
				".macro bne a,b,lab\n.purgem bne\nbne $2,\\b,\\lab\n.endm\n"
				".macro andi out,in,mask\n.purgem andi\n"
				".macro addu dst,p,step\n.purgem addu\naddu \\dst,\\p,\\step\n"
				"andi \\out,\\in,\\mask\n.endm\n.endm\n.endm");
			number = NUMBER(unsigned);
			digits = buffer + 31;
			*digits = 0;
			if (!number)
				*--digits = '0';
			else {
				while (number) {
					register unsigned long long digit __asm__("$3") = number & 15;
					register unsigned long long code __asm__("$2") = digit + '0';

					if (digit >= 10)
						code = digit + ('a' - 10);
					*--digits = code;
					number >>= 4;
				}
			}
			PRINT_DIGITS(putHex);
			goto advance;
decimalCase:
			decimal = NUMBER(signed);
			digits = buffer + 31;
			*digits = 0;
			if (!decimal)
				*--digits = '0';
			else {
				if (decimal < 0) {
					decimal = -decimal;
					putSign('-');
				}
				while (decimal) {
					*--digits = '0' + decimal % 10;
					decimal /= 10;
				}
			}
			PRINT_DIGITS(putDecimal);
			goto advance;
unsignedCase:
			number = NUMBER(unsigned);
			digits = buffer + 31;
			*digits = 0;
			if (!number)
				*--digits = '0';
			else {
				while (number) {
					*--digits = '0' + number % 10;
					number /= 10;
				}
			}
			PRINT_DIGITS(putUnsigned);
			goto advance;

floating:
			value = NEXT(float);
			if (!value)
				putZero('0');
			else
				printfloat(fptodp(value));
			goto advance;
string:
			str = NEXT(char *);
			__asm__("" : "+r"(str));
			current = *str;
			digits = str;
			if (!current) {
				putEmpty('(');
				putEmpty('n');
				putEmpty('u');
				putEmpty('l');
				putEmpty('l');
				putEmpty(')');
			} else {
				__asm__("" : "+r"(digits));
				/* Test the signed byte and reload only on a taken branch. */
				__asm__(".macro lbu d,slot\n.purgem lbu\nlb \\d,\\slot\n.endm");
				do {
					putString(*digits++);
				} while (*(volatile unsigned char *)digits);
			}
			goto advance;
character:
			decimal = NEXT(char);
			putChar(decimal);
			goto advance;
		} else {
			register void (*emit)(int) __asm__("$2") = putLiteral;
			emit(codeIndex);
			/* The format byte is fetched even for the final terminator. */
			__asm__(".macro bnel c,z,lab\n.purgem bnel\nbne \\c,\\z,\\lab\n.endm");
		}
advance:
		fmt++;
test:
		current = *fmt;
		if (!current)
			break;
	}
	return current;
}
#undef PRINT_DIGITS
#undef NUMBER
#undef NEXT
__asm__(".pushsection .rodata\n.balign 8\n.popsection");

int kprintf(const char *fmt, ...)
{
	return _printf(fmt, sceArgs(__builtin_next_arg(fmt)));
}

int scePrintf(const char *fmt, ...)
{
	void (*saved)(int) = _putchar;
	int result;

	_putchar = deci2Putchar;
	result = _printf(fmt, sceArgs(__builtin_next_arg(fmt)));
	_putchar = saved;
	return result;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/kprintf.c.0/data.s\"");
__asm__(".include \"asm/data/lib/sce/kprintf.c.0/bss.s\"");
