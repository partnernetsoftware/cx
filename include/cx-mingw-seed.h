/* MinGW C seed: use the CRT and SDK, not the CX target's POSIX prelude. */
#ifndef CX_MINGW_SEED_H
#define CX_MINGW_SEED_H
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _CRT_RAND_S
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <direct.h>
#include <process.h>
#include "unisa_sha256.h"
#define cx_sha256_hex unisa_sha256_hex
#define mkdir(path, mode) _mkdir(path)
#define fsync _commit
#endif
