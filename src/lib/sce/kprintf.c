#include "../../../include/kprintf.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"
real_bits fptodp(float value);
real_bits __fixunsdfdi(real_bits a);
real_bits dpsub(real_bits a, real_bits b);
real_bits dpdiv(real_bits a, real_bits b);
real_bits dpmul(real_bits a, real_bits b);
int dpcmp(real_bits a, real_bits b);
void kputs(const char *line);

char linebuf[128] __attribute__((section(".bss"))) = {0};
int lineCount __attribute__((section(".data"))) = 0;
void (*_putchar)(int) __attribute__((section(".data"))) = serialPutchar;

/**
 * Sends one byte to the EE serial port.
 * @behavior Spins with no timeout while bit 0x8000 of EE_SIO_ISR is set, then
 *   writes the low byte of c to EE_SIO_TXFIFO. Does no newline translation.
 * @param c byte to send; only the low 8 bits reach the port
 * @return c unchanged
 * @note The short loop padding remains: without it the branch delay slot holds
 *   another instruction.
 */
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

/**
 * Buffers console output by line and hands each line to the DECI2 console.
 * @behavior Appends c to linebuf. A newline is stored with a terminator, the
 *   buffer goes to kputs and the count resets. If 126 characters are already
 *   pending, they are sent with kputs and the count resets before c is handled,
 *   so long lines are split. A partial line stays buffered until a later call
 *   completes it.
 * @hazard Shares linebuf and lineCount with no locking. It is not reentrant.
 * @param c character to append; only the low 8 bits are stored
 * @note Inline assembly remains: plain C did not reproduce the order of the
 *   address halves and of the terminator stores.
 */
void deci2Putchar(int c)
{
	register int index __asm__("$3");
	char *buffer;
	unsigned int high;

	__asm__("lui %0,%%hi(linebuf)" : "=r"(high));
	if (lineCount >= 126) {
		__asm__ volatile("addiu %0,%1,%%lo(linebuf)" : "=r"(buffer) : "r"(high));
		lineCount = 0;
		buffer[127] = 0;
		kputs(buffer);
	}
	index = lineCount;
	if (c == '\n') {
		char *base;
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

/**
 * The default character sink of the formatter, writing to the EE serial port.
 * @behavior Sends c with kputchar. A newline is sent as carriage return then
 *   newline. Blocks while the transmit FIFO stays full.
 * @param c character to send
 */
void serialPutchar(int c)
{
	if (c == '\n') {
		kputchar('\r');
		kputchar('\n');
	} else
		kputchar(c);
}

/* The formatter passes the raw double bits and handles the sign separately. */
/**
 * Converts the magnitude of a raw double to an integer for the formatter.
 * @behavior Ignores the sign bit. Returns 0 when the unbiased exponent minus
 *   52 is below -53 (this covers zero), and 9999 when it is above 12. A fraction
 *   of three quarters or more rounds up, any smaller fraction is dropped. The 64
 *   bit result is truncated to int.
 * @note When the exponent minus 52 is exactly -1 (magnitude from 2^51 up to
 *   2^52) the shift count goes negative and the result is 0.
 * @param bits IEEE 754 double bit pattern, not an integer value
 * @return the rounded magnitude, 0 or 9999 out of range
 */
int ftoi(unsigned long long bits)
{
	unsigned long long mantissa = bits;
	long long power;

	power = (mantissa << 1) >> 53;
	power -= 1075;
	if (power < -53)
		return 0;
	if (power > 12)
		return 9999;
	mantissa = (mantissa << 12) >> 12;
	mantissa |= 1ULL << 52;
	if (power < 0) {
		power = -power;
		/* Keep two rounding bits. */
		mantissa >>= power - 2;
		if ((mantissa & 3) == 3)
			mantissa = (mantissa >> 2) + 1;
		else
			mantissa >>= 2;
	} else
		mantissa <<= power;
	return mantissa;
}

/**
 * Assembles a double bit pattern from a signed 64 bit integer.
 * @behavior Returns 0.0 for zero. Otherwise finds the highest set bit of the
 *   magnitude, forms the biased exponent from it, sets bit 63 for negative
 *   input and ORs in a fraction taken from input. Inputs of 2^53 and above are
 *   not shifted into the fraction field.
 * @bug The assembled pattern is converted to double by value, not
 *   reinterpreted, so a nonzero input returns a huge positive number.
 * @bug The fraction is shifted from the signed input with an arithmetic right
 *   shift, and from the two's complement value when negative, so many patterns
 *   are corrupt. Callers MUST NOT use this as an integer conversion.
 * @param input integer to encode
 * @return the unsigned bit pattern as a numeric double, or 0.0 for zero
 */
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
		power++;
	}
	exponent = power + 1023;
	if (power < 53) {
		input <<= 64 - power;
		input >>= 12;
	}
	return sign | ((unsigned long long)exponent << 52) | input;
}


/* Pair the initial zero with the input save and pass it after saving
   the two format registers. */
__asm__(".macro daddu zero,a,b\n.purgem daddu\n"
	".macro sd reg,slot\n.purgem sd\nsd \\reg,\\slot\ndaddu \\zero,\\a,\\b\n"
	".macro daddu input,arg,z\n.purgem daddu\ndaddu \\input,\\arg,\\z\n"
	".macro daddu dst,src,nil\n.purgem daddu\n"
	".macro jal call\n.purgem jal\ndaddu \\dst,\\src,\\nil\njal \\call\n"
	".endm\n.endm\n.endm\n.endm\n.endm");

/**
 * Prints a nonzero double in decimal scientific notation.
 * @behavior Writes a minus sign through _putchar for a negative value. Scales
 *   the magnitude by 10 into [0.1, 1), counting the decimal exponent, multiplies
 *   it by 1000000 and prints it as "0.%d", then prints "e+%d" for a zero or
 *   positive exponent and "e%d" for a negative one.
 * @bug The scaled value is converted to an integer by __fixunsdfdi and then
 *   read by ftoi as a double bit pattern, so the mantissa prints as 0.
 * @note Zero never reaches the lower limit and would loop forever. Callers
 *   MUST NOT pass zero.
 * @param value IEEE 754 double bit pattern to print
 * @note Inline assembly remains: the program loads the constants by name and
 *   keeps the address halves in registers that plain C did not reproduce.
 */
void printfloat(real_bits value)
{
	register int exponent __asm__("$17") = 0;
	register real_bits ten __asm__("$18") = 0;
	real_bits limit;
	real_bits scale;
	unsigned int formatPage;
	unsigned int expPage;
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
		__asm__ volatile("" ::: "memory");
		kprintf(format, exponent);
	}
}

/* printfloat loads these by name. The US 2.0 program keeps the mantissa
 * format with the strings of tty.c. */
#ifndef VERSION_US_2_0
/** Format of the scaled mantissa digits. */
const char mantissa[] __attribute__((section(".rodata"), aligned(8))) = "0.%d";
#endif
/** Format of a zero or positive decimal exponent. */
const char positivePower[] __attribute__((section(".rodata"), aligned(8))) = "e+%d";
/** Format of a negative decimal exponent. */
const char negativePower[] __attribute__((section(".rodata"), aligned(8))) = "e%d";
/** Bit pattern of 0.1, the limit below which a value counts as small. */
const real_bits tenth __attribute__((section(".rodata"))) = 0x3fb999999999999aULL;
/** Bit pattern of 1000000.0, the digit scale of a small value. */
const real_bits smallScale __attribute__((section(".rodata"))) = 0x412e848000000000ULL;
/** Bit pattern of 0.1, the end of the upward scaling loop. */
const real_bits lowerLimit __attribute__((section(".rodata"))) = 0x3fb999999999999aULL;
/** Bit pattern of 1000000.0, the digit scale of a large value. */
const real_bits largeScale __attribute__((section(".rodata"))) = 0x412e848000000000ULL;
/** Zero doubleword between the constants and the conversion table of _printf. */
const real_bits tableSpacing __attribute__((section(".rodata"))) = 0;


/* These conversions call the sink through an assembler alias, so that the
   compiler forms the address of _putchar anew for each of them. */
#define OUTPUT_REF(name) __asm__(#name " = _putchar")
OUTPUT_REF(putSign);
OUTPUT_REF(putZero);
OUTPUT_REF(putEmpty);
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
/**
 * The formatter behind kprintf and scePrintf.
 * @behavior Emits literal bytes and the conversions c, d, e, f, o, s, u and x
 *   through the _putchar sink. e and f both print through printfloat, or a
 *   single 0 for zero. l reads 64 bits and h reads a short. A leading 0 flag
 *   with a one or two digit width pads o, x, d and u with zeros, up to 31
 *   characters. Every argument takes an 8 byte slot. Other bytes after % are
 *   dropped and consume no argument, so "%%" prints nothing and a width without
 *   the 0 flag prints the conversion letter literally.
 * @bug An empty string given to %s prints "(null)". A null pointer is not
 *   checked and is dereferenced.
 * @bug The minus sign of a negative %d is written before the zero padding and
 *   is not counted in the width.
 * @hazard A format that ends inside a conversion is read past its terminator.
 * @param format NUL terminated format string
 * @param input first of the 8 byte argument slots, as built by sceArgs
 * @return always 0, not the number of characters written
 * @note Register pins, assembler macros and the sink aliases remain to keep
 *   the dispatch and delay slot layout of the program.
 */
int _printf(const char *format, char *input)
{
	register const char *fmt __asm__("$19") = format;
	char *args = input;
	char buffer[32];
	char *digits;
	char *padding;
	int length;
	register int width __asm__("$3");
	int first;
	int second;
	unsigned long long number;
	long long decimal;
	float value;
	register int current __asm__("$2");
	char *last;
	char *str;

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
	int codeIndex;
	int byte;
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
					width += second;
					fmt += 2;
					if (width > 31)
						width = 31;
				} else {
					width = first;
					fmt++;
				}
				last = buffer + 31;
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
			PRINT_DIGITS(_putchar);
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
			PRINT_DIGITS(_putchar);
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
			PRINT_DIGITS(_putchar);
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
			PRINT_DIGITS(_putchar);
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
				/* Test the signed byte and reload only on a taken branch. */
				__asm__(".macro lbu d,slot\n.purgem lbu\nlb \\d,\\slot\n.endm");
				do {
					_putchar(*digits++);
				} while (*(volatile unsigned char *)digits);
			}
			goto advance;
character:
			decimal = NEXT(char);
			_putchar(decimal);
			goto advance;
		} else {
			void (*emit)(int) = putLiteral;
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

/**
 * Formats to the current console sink, the serial port by default.
 * @behavior Saves the floating point argument registers into the argument area
 *   and runs _printf on the variadic arguments. Output goes wherever _putchar
 *   points at the time of the call.
 * @param fmt format string with the subset described at _printf
 * @return always 0
 */
int kprintf(const char *fmt, ...)
{
	return _printf(fmt, sceArgs(__builtin_next_arg(fmt)));
}

/**
 * Formats to the DECI2 console of the development host.
 * @behavior Points _putchar at deci2Putchar, runs _printf, then restores the
 *   previous sink. Text reaches the host only on a newline or when the line
 *   buffer fills.
 * @hazard Swaps a global sink with no locking. It is not reentrant.
 * @param fmt format string with the subset described at _printf
 * @return always 0
 */
int scePrintf(const char *fmt, ...)
{
	void (*saved)(int) = _putchar;
	int result;

	_putchar = deci2Putchar;
	result = _printf(fmt, sceArgs(__builtin_next_arg(fmt)));
	_putchar = saved;
	return result;
}
