#ifndef STUDIO_MSVC_DIR_H
#define STUDIO_MSVC_DIR_H

/* Clean-room MSVC fallback shim for Borland <dir.h> */
#ifdef _MSC_VER
#include <direct.h>
#include <io.h>
#include <stdlib.h>
#endif

#endif
