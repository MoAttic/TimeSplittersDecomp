#ifndef DP_BIT_LAYOUT_H
#define DP_BIT_LAYOUT_H

typedef struct {
	unsigned int category;
	int sign;
	int exponent;
	unsigned long long fraction;
} parts;

#endif
