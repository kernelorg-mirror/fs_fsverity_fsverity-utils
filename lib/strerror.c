// SPDX-License-Identifier: MIT
/*
 * The libfsverity_strerror() utility function
 *
 * Copyright 2021 Google LLC
 *
 * Use of this source code is governed by an MIT-style
 * license that can be found in the LICENSE file or at
 * https://opensource.org/licenses/MIT.
 */

/*
 * Make sure we get the POSIX version of strerror_r() instead of the GNU version
 * of strerror_r(), so that the code works on systems that have the POSIX
 * version but not the GNU version (e.g., musl libc).
 */
#undef _GNU_SOURCE
#define _POSIX_C_SOURCE 200112

#include "lib_private.h"

#include <string.h>

int libfsverity_strerror(int errnum, char *buf, size_t buflen)
{
#ifdef _WIN32
	return strerror_s(buf, buflen, errnum);
#else
	return strerror_r(errnum, buf, buflen);
#endif
}
