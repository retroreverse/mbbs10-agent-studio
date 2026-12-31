/* shellcmd.h - Module header declarations for WGSUMENU (shellcmd.h). */
#ifndef WGSUMENU_SHELLCMD_H
#define WGSUMENU_SHELLCMD_H

#include <windows.h>

enum ExeType {
    ExeUnknown = 0,
    ExeDosExe,
    ExeBatch,
    ExeDosCom,
    ExeWin32Gui,
    ExeWin32Console,
    ExeWin16Gui
};

ExeType GetExeType(const char *fname);
BOOL ShellCommand(const char *cmdLine, int *retVal, BOOL minimize = TRUE, const char *title = NULL);

#endif
