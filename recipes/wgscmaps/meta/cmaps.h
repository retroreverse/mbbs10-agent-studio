/* cmaps.h - Module header declarations for WGSCMAPS (cmaps.h). */
#ifndef WGSCMAPS_CMAPS_H
#define WGSCMAPS_CMAPS_H

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

struct complog {
    char *path;
    char *name;
    long size;
};

struct finf {
    char *name;
    int date;
    int time;
    long size;
};

extern BOOL g_quiet;
extern BOOL g_dontHide;
extern struct complog **g_clog;
extern unsigned int g_nlogd;

void AddLocalFiles(HINSTANCE hInst);
void AddHypermediaFiles(void);
void AddFile(const char *lpszParam);
void ClearClog(void);
char *compfil(const char *filnam);
char *pathconv(const char *path);
void dsphlp(HINSTANCE hInst);

void procpth(char *path);
struct finf *inlist(int iscmp, char *filnam, unsigned short nlist, struct finf **flist);

#ifdef __cplusplus
}
#endif

#endif
