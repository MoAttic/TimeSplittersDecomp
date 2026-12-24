#ifndef TIMERS_LAYOUT_H
#define TIMERS_LAYOUT_H

/**
 * A 24 byte block the size of a timer record, used to copy a whole record at once.
 * @behavior timerRelease casts the timers array to this type to move the last timer into the freed slot. The byte
 * alignment keeps the copy the unaligned one of the original.
 */
typedef struct {
    /** The bytes of one timer record. @readers timerRelease */
    unsigned char bytes[24];
} TimerBytes;

#endif
