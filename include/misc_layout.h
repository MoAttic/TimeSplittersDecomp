#ifndef MISC_LAYOUT_H
#define MISC_LAYOUT_H

/**
 * An 8-byte record ordered by its leading integer key.
 * @behavior bubbleSort fills an array of pointers to the records in descending key order without moving them. The
 * rankings table passes its entries, keyed by score.
 */
typedef struct {
	/** Sort value. */
	int key;
	/** Second word, ignored by the sort; callers keep their own data there. */
	int payload;
} SortItem;

#endif
