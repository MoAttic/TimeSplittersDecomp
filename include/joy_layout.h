#ifndef JOY_LAYOUT_H
#define JOY_LAYOUT_H

typedef struct {
	unsigned char dma[256];
	int port;
	int slot;
	int type;
	int mode;
	int state;
	int padId;
	int previousId;
	unsigned int oldbuts;
	unsigned int buts;
	unsigned int newbuts;
	unsigned int relbuts;
	int axis0;
	int axis1;
	int axis2;
	int axis3;
	float centrezone;
	unsigned char shock_right;
	unsigned char shock_left;
	unsigned char motors[4];
	unsigned char align[6];
	int pad332;
	int pad336;
	unsigned int clearbuts;
	int pad344[10];
} Controller;

#endif
