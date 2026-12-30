#ifndef PRELOAD_LAYOUT_H
#define PRELOAD_LAYOUT_H

/**
 * One queued file, object or texture load for the level preload pass.
 * @behavior preload is a static array of 500; the preloadAdd functions append entries and link them in sector order,
 * preloadExec runs them and preloadReset empties the queue. Lookups search by type and name.
 * @bug preloadAddFile sorts its entry by sector without ever setting it, and preloadReset does not clear sector, so
 * plain files are ordered by a leftover value.
 * @hazard The preloadAdd functions do not check for more than 500 entries.
 */
typedef struct Preload {
	/** 0 file, 1 object, 2 texture by name, 3 texture by number. */
	int type;
	/** Next entry in load order, or null. */
	struct Preload *next;
	/** Disc sector used as the sort key. */
	int sector;
	/** File name; for type 3 the texture number. The string is borrowed, not copied. */
	void *name;
	/** Destination buffer, replaced by the allocated buffer when it was 0; for textures the option words. */
	void *arg;
	/** What the load gave. */
	union {
		/** Bytes loaded, for files and objects. */
		int size;
		/** Texture slot, for textures. */
		int texture;
	} loaded;
} Preload;

#endif
