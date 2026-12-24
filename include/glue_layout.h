#ifndef GLUE_LAYOUT_H
#define GLUE_LAYOUT_H

/**
 * C library file status record filled by the system call stubs.
 * @behavior Supplied by the caller of fstat or stat; glue.c has no file system behind it. stat always fails and leaves
 * the record untouched.
 */
struct stat {
	/** Device id; never written or read. */
	unsigned int dev;
	/** File type bits; fstat stores 0x2000, a character device. */
	unsigned int mode;
	/** Not accessed; keeps blocks at its offset. */
	char pad[64];
	/** Block count; fstat stores 0. */
	long long blocks;
};

#endif
