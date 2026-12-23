#ifndef FWALK_LAYOUT_H
#define FWALK_LAYOUT_H

typedef struct {
	char pad[12];
	short flags;
	char pad2[74];
} FwalkFILE;

struct FwalkGlue {
	struct FwalkGlue *next;
	int niobs;
	FwalkFILE *iobs;
};

struct FwalkReent {
	char pad[472];
	struct FwalkGlue sglue;
};

#endif
