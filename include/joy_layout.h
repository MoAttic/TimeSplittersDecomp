#ifndef JOY_LAYOUT_H
#define JOY_LAYOUT_H

/**
 * State of one pad slot: port and slot, connection state machine, buttons with their edges, stick bytes, dead zone and
 * rumble bytes.
 * @behavior Entries of the static controllers array, opened at start up and polled by joyTick through controllerTick
 * (first eight entries). Button and axis readers reach them through playercontrollers; replay playback overwrites the
 * inputs.
 * @invariant When state is not 99, buttons read as released and the sticks as 128.
 * @hazard dma is the buffer handed to scePadPortOpen, so the array MUST stay at its aligned static address while the
 * port is open.
 */
typedef struct {
	/** Pad library work area for this port and slot. */
	unsigned char dma[256];
	/** Pad port number. */
	int port;
	/** Multitap slot number. */
	int slot;
	/**
	 * Current result of scePadGetState, 0 when the slot is beyond the multitap slot count or empty. 2 and 6 allow setup to
	 * start.
	 */
	int type;
	/** Value of type at the previous poll, used to detect a disconnect. */
	int mode;
	/** Setup step: 0 none, 40 to 42 selecting analog mode, 70 and 71 setting up actuators, 99 connected. */
	int state;
	/** Byte 1 of the last pad report. */
	int padId;
	/** Identifier of the previous report, 0 if none; a change restarts setup. */
	int previousId;
	/** Buttons held at the previous poll, one bit per button, 1 when pressed. */
	unsigned int oldbuts;
	/** Buttons held now. */
	unsigned int buts;
	/** Buttons pressed since the previous poll. */
	unsigned int newbuts;
	/** Buttons released since the previous poll. */
	unsigned int relbuts;
	/** Stick byte 0 to 255 from report byte 6; 128 is centre. */
	int axis0;
	/** Stick byte from report byte 4. */
	int axis1;
	/** Stick byte from report byte 7. */
	int axis2;
	/** Stick byte from report byte 5. */
	int axis3;
	/** Dead zone radius applied by joyFixVal; 0.25 after opening. */
	float centrezone;
	/**
	 * First actuator byte sent to the pad, set by joySetShock up to 127. controllerTick adds 128 to a nonzero value on
	 * each poll.
	 */
	unsigned char shock_right;
	/** Second actuator byte, handled like shock_right. */
	unsigned char shock_left;
	/** Remaining actuator bytes of the block sent to the pad, zeroed on open. */
	unsigned char motors[4];
	/** Actuator alignment table given to scePadSetActAlign. */
	unsigned char align[6];
	/** Not read or written by the pad code; its meaning is unknown. */
	int pad332;
	/** Not read or written by the pad code; its meaning is unknown. */
	int pad336;
	/** Buttons consumed by joyClearButs; hidden from joyBut until the next joyTick. */
	unsigned int clearbuts;
	/** Not read or written by the pad code; the meaning of these words is unknown. */
	int pad344[10];
} Controller;

#endif
