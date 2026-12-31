/* bc5_util_compat.h - Borland C++ 5.0 to MSVC console and utility compatibility shims. */
#ifndef BC5_UTIL_COMPAT_H
#define BC5_UTIL_COMPAT_H

#if defined(_MSC_VER)
#define UTIL_NOINLINE __declspec(noinline)
#ifndef __export
#define __export __declspec(dllexport)
#endif
#include <windows.h>
#include <stdarg.h>
static __inline void clrscr(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD written;
    COORD home = {0, 0};
    if (h != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(h, &csbi)) {
        DWORD cells = (DWORD)csbi.dwSize.X * (DWORD)csbi.dwSize.Y;
        FillConsoleOutputCharacterA(h, ' ', cells, home, &written);
        FillConsoleOutputAttribute(h, csbi.wAttributes, cells, home, &written);
        SetConsoleCursorPosition(h, home);
    }
}
static __inline int _rtl_chmod(const char *path, int func, ...) {
    if (func) {
        va_list ap;
        unsigned int attr;
        va_start(ap, func);
        attr = va_arg(ap, unsigned int);
        va_end(ap);
        return SetFileAttributesA(path, (DWORD)attr) ? (int)attr : -1;
    }
    {
        DWORD a = GetFileAttributesA(path);
        return (a == INVALID_FILE_ATTRIBUTES) ? -1 : (int)a;
    }
}
#else
#define UTIL_NOINLINE
#endif

#if defined(__BORLANDC__)
#include <windows.h>

#if !defined(BC5_UTIL_NO_SDK)
#include "gctypdef.h"

/*
 * BC5.00 rejects the SDK's prefix import modifier on typedef-based function
 * declarations. TLINK resolves those calls through import thunks. Keep the
 * SDK's native import modifier on variables so data uses the IAT correctly.
 */
#undef IMPORT
#define IMPORT
#undef IMPORT_VARIABLE
#define IMPORT_VARIABLE(type) extern type __import
#undef IMPORT_FUNCTION
#define IMPORT_FUNCTION(type, name) extern type (* __import name)

/* The SDK's Win32 find buffer has a MAX_PATH-sized filename. */
#ifndef _FFBLK_DEF
#define _FFBLK_DEF
struct ffblk {
    long ff_reserved;
    long ff_fsize;
    unsigned long ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char ff_name[256];
};
#endif

#if defined(BC5_UTIL_CALLBACKS)
#define validyn bc5_sdk_validyn
#define validig bc5_sdk_validig
#define istxvc bc5_sdk_istxvc
#define isfiln bc5_sdk_isfiln
#include "gcomm.h"
#undef validyn
#undef validig
#undef istxvc
#undef isfiln

/* Taking the address of an imported routine requires a native import. */
extern GBOOL __import validyn(INT, CHAR *);
extern GBOOL __import validig(INT);
extern GBOOL __import istxvc(INT);
extern GBOOL __import isfiln(INT, CHAR *);
#endif
#endif

#define _access access
#define _chdir chdir
#define _filelength filelength
#define _fileno fileno
#define _getcwd getcwd
#define _kbhit kbhit
#define _mkdir mkdir
#define _P_WAIT P_WAIT
#define _S_IREAD S_IREAD
#define _S_IWRITE S_IWRITE
#define _spawnl spawnl
#define _strdup strdup
#define _stricmp stricmp
#define _strlwr strlwr
#define _strnicmp strnicmp
#define _strupr strupr
#define _unlink unlink
#endif

#endif
