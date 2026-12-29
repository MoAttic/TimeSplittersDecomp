#include "../../../include/kprintf.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"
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
	while (*(volatile unsigned int *)EE_SIO_ISR & 0x8000)
		;
	*(volatile unsigned char *)EE_SIO_TXFIFO = c;
	return c;
}

/**
 * Buffers console output by line and hands each line to the DECI2 console.
 * @behavior Appends c to linebuf. A newline is stored with a terminator, the
 *   buffer goes to kputs and the count resets. If 126 characters are already
 *   pending, they are sent with kputs and the count resets before c is handled,
 *   so long lines are split. A partial line stays buffered until a later call
 *   completes it.
 * @hazard Shares linebuf and lineCount with no locking. It is not reentrant.
 * @param c character to append; only the low 8 bits are stored
 */
void deci2Putchar(int c)
{
	if (lineCount >= 126) {
		lineCount = 0;
		linebuf[127] = 0;
		kputs(linebuf);
	}
	if (c == '\n') {
		linebuf[lineCount] = c;
		linebuf[lineCount + 1] = 0;
		lineCount = 0;
		kputs(linebuf);
	} else {
		linebuf[lineCount++] = c;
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

/** Format of the scaled mantissa digits. */
const char mantissa[] __attribute__((section(".rodata"), aligned(8))) = "0.%d";
/** Format of a zero or positive decimal exponent. */
const char positivePower[] __attribute__((section(".rodata"), aligned(8))) = "e+%d";
/** Format of a negative decimal exponent. */
const char negativePower[] __attribute__((section(".rodata"), aligned(8))) = "e%d";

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
 */
void printfloat(double value)
{
	int exponent = 0;
	int digits;

	if (value < 0.0) {
		value = 0.0 - value;
		_putchar('-');
	}
	if (value < 0.1) {
		while (value < 0.1) {
			value *= 10.0;
			exponent--;
		}
	} else if (value >= 1.0) {
		while (value >= 1.0) {
			value /= 10.0;
			exponent++;
		}
	}
	digits = ftoi((unsigned long long)(value * 1000000.0));
	kprintf(mantissa, digits);
	if (exponent >= 0)
		kprintf(positivePower, exponent);
	else
		kprintf(negativePower, exponent);
}

#define NEXT(type) (*(type *)((args += 8) - 8))
#define NUMBER(type) (length == 'l' ? NEXT(type long long) : \
		      length == 'h' ? NEXT(type short) : NEXT(type int))
/* Prints the digits, or the zeros ahead of them when the padding starts earlier. */
#define PRINT_DIGITS \
	if (padding && padding < digits) \
		digits = padding; \
	while (*digits) \
		_putchar(*digits++)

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
 * @return 0 in practice. No statement returns it: the loop ends on the zero
 *   byte it tested, which is still in the result register.
 */
int _printf(const char *format, char *input)
{
	const char *fmt;
	char *args = input;
	char buffer[32];
	char *digits;
	char *padding;
	int length;
	int width;
	int code;
	int first;
	int second;
	unsigned long long digit;
	unsigned long long number;
	long long decimal;
	float value;
	char *last;
	char *str;

	for (fmt = format; *fmt; fmt++) {
		code = *fmt;
		padding = 0;
		length = 0;
		if (code == '%') {
next:
			fmt++;
			switch (*fmt) {
			case '0':
				first = fmt[1] - '0';
				second = fmt[2];
				if ((unsigned char)first < 10) {
					if ((unsigned int)(second - '0') < 10) {
						width = first * 10 + (second - '0');
						fmt += 2;
						if (width > 31)
							width = 31;
					} else {
						width = first;
						fmt++;
					}
					last = buffer + 31;
					padding = last - width;
					for (; width > 0; width--)
						buffer[31 - width] = '0';
				}
				goto next;
			case 'l':
				length = 'l';
				goto next;
			case 'h':
				length = 'h';
				goto next;
			case 'o':
				number = NUMBER(unsigned);
				digits = buffer + 31;
				*digits = 0;
				if (!number)
					*--digits = '0';
				else {
					while (number) {
						*--digits = '0' + (number & 7);
						number >>= 3;
					}
				}
				PRINT_DIGITS;
				break;
			case 'x':
				number = NUMBER(unsigned);
				digits = buffer + 31;
				*digits = 0;
				if (!number)
					*--digits = '0';
				else {
					while (number) {
						digit = number & 15;
						if (digit < 10)
							*--digits = digit + '0';
						else
							*--digits = digit + ('a' - 10);
						number >>= 4;
					}
				}
				PRINT_DIGITS;
				break;
			case 'd':
				decimal = NUMBER(signed);
				digits = buffer + 31;
				*digits = 0;
				if (!decimal)
					*--digits = '0';
				else {
					if (decimal < 0) {
						decimal = -decimal;
						_putchar('-');
					}
					while (decimal) {
						*--digits = '0' + decimal % 10;
						decimal /= 10;
					}
				}
				PRINT_DIGITS;
				break;
			case 'u':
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
				PRINT_DIGITS;
				break;
			case 'e':
			case 'f':
				value = NEXT(float);
				if (value == 0)
					_putchar('0');
				else
					printfloat(value);
				break;
			case 's':
				str = NEXT(char *);
				if (!*str) {
					_putchar('(');
					_putchar('n');
					_putchar('u');
					_putchar('l');
					_putchar('l');
					_putchar(')');
				} else {
					digits = str;
					do {
						_putchar(*digits++);
					} while (*digits);
				}
				break;
			case 'c':
				decimal = NEXT(char);
				_putchar(decimal);
				break;
			}
		} else
			_putchar(code);
	}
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
	return _printf(fmt, (char *)__builtin_next_arg(fmt) - 56);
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
	result = _printf(fmt, (char *)__builtin_next_arg(fmt) - 56);
	_putchar = saved;
	return result;
}
