/* threadshell.h - Module header declarations for WGSUMENU (threadshell.h). */
#ifndef WGSUMENU_THREADSHELL_H
#define WGSUMENU_THREADSHELL_H

#include <windows.h>

class ThreadShell {
public:
    ThreadShell();
    ~ThreadShell();

    BOOL StartApp(const char *cmdStr, BOOL runMinimized = TRUE, const char *title = NULL);
    BOOL Complete(void);
    void WaitForCompletion(void);
    BOOL Cancel(void);
    void KillConsole(void);
    const char *Error(void) const;

private:
    HWND FindConsoleWindow(const char *st, DWORD maxMs = 2000);
    BOOL CreateBatchFile(const char *cmdLine, char *batOut, size_t batOutSize);
    void GetTempName(char *out, size_t outSize);

    HANDLE m_threadHand;
    HANDLE m_processHand;
    BOOL m_consoleCreated;
    char m_batName[MAX_PATH];
    char m_title[512];
    char m_error[512];
};

#endif
