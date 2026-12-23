#ifndef BLASTRING_LAYOUT_H
#define BLASTRING_LAYOUT_H

typedef struct {
	float inner, outer, growth;
	union { float value; int bits; } age;
	float angle;
	union { float value; int bits; } speed;
	union { float v[3]; struct { float x; int y, z; } init; } axis;
} BlastRing;

typedef struct {
	unsigned short qwc;
	unsigned char pad, id;
	unsigned int *next;
	unsigned int rest[2];
} RingTag;

typedef struct {
    char pad[152];
    float pos[3];
} BlastRingPlayer;

#endif
