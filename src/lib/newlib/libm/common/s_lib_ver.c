/* TimeSplitters (USA) v2.00, lib/newlib/libm/common/s_lib_ver.c. */
#include "../../../../../include/libm_math.h"

/**
 * Error handling standards the math library can follow, numbered as newlib numbers them.
 * @behavior The wrapper functions test __fdlib_version against these to decide how to report a domain error.
 */
enum FdlibmVersion {
	/** Return the kernel result without error handling. */
	fdlibmIeee = -1,
	/** System V behaviour. */
	fdlibmSvid,
	/** X/Open behaviour. */
	fdlibmXopen,
	/** POSIX behaviour. */
	fdlibmPosix
};

/** The standard the math wrappers follow. */
const int __fdlib_version __attribute__((section(".rodata"))) = fdlibmXopen;
