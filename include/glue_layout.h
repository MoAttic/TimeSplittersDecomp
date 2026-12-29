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
	/** Preferred block size. */
	long blksize;
	/** Block count; fstat stores 0. */
	long long blocks;
};

#endif
