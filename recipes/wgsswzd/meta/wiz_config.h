/* wiz_config.h - Module header declarations for WGSSWZD (wiz_config.h). */
#ifndef WGSSWZD_WIZ_CONFIG_H
#define WGSSWZD_WIZ_CONFIG_H

#include <windows.h>
#include "GCOMM.H"

#ifdef __cplusplus
extern "C" {
#endif

typedef BOOL (*WizConflictFn)(const char *path, void *ctx);
typedef void (*WizPumpFn)(void *ctx);

BOOL canRunUtilProc(void);
void goodunlink(const char *fname);
void massunlink(const char *const *flist);
void massdisable(const char *const *mlist);
void webunlink(const char *fname);
void revclean(void);
BOOL noinet(void);
BOOL yesinet(void);
char *changestr(const char *filein, const char *fileout,
                const char *tobechgd, const char *chgemto);
void moveweb(const char *oldaddr, const char *newaddr,
             const char *fromdir, const char *todir,
             WizPumpFn pump, void *ctx);
void movedir(const char *oldaddr, const char *newaddr,
             const char *fromdir, const char *todir,
             WizConflictFn onConflict, WizPumpFn pump, void *ctx);

extern const char *const g_byelist[];
extern const char *const g_mdfdisable[];

#ifdef __cplusplus
}
#endif

#endif
