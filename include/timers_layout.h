#ifndef TIMERS_LAYOUT_H
#define TIMERS_LAYOUT_H

/**
 * A 24 byte block the size of a timer record, used to copy a whole record at once.
 * @behavior timerRelease casts the timers array to this type to move the last timer into the freed slot.
 */
typedef struct {
    /** The raw bytes of one timer record. */
    unsigned char pad[24];
} TimerBytes;

#endif
