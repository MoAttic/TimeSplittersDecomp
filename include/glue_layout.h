#ifndef GLUE_LAYOUT_H
#define GLUE_LAYOUT_H

/**
 * File status record of the C library, 104 bytes.
 * @behavior Supplied by the caller of fstat or stat; glue.c has no file system behind it. stat always fails and leaves
 * the record untouched. __smakebuf reads the mode of a stream's file from it.
 */
struct stat {
	/** Device id; never written or read. */
	unsigned int dev;
	/** Mode; the type bits 0xf000 tell a character device (0x2000), which fstat stores, from a regular file (0x8000). */
	unsigned int mode;
	/** Link count. */
	unsigned short nlink;
	/** Owner id. */
	unsigned short uid;
	/** Group id. */
	unsigned short gid;
	/** Device id of a special file. */
	unsigned short rdev;
	/** Size in bytes. */
	long size;
	/** Last access time. */
	long atime;
	/** Spare word of the newlib layout. */
	long spare1;
	/** Last change time. */
	long mtime;
	/** Second spare word. */
	long spare2;
	/** Creation time. */
	long ctime;
	/** Third spare word. */
	long spare3;
	/** Preferred block size; fstat stores 0. */
	long blksize;
	/** Number of blocks. */
	long blocks;
	/** Last two spare words. */
	long spare4[2];
};

#endif
