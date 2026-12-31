/* fileutil.h - Module header declarations for WGSUMENU (fileutil.h). */
#ifndef WGSUMENU_FILEUTIL_H
#define WGSUMENU_FILEUTIL_H

#include <windows.h>

BOOL FileExists(const char *fn);
BOOL DirExists(const char *fn);
BOOL which(const char *cmdLine, char *cmdPath, size_t cmdPathSize,
           char *cmdRoot, size_t cmdRootSize,
           char *cmdExt, size_t cmdExtSize);
BOOL ExecutableExists(const char *fn);

#endif
