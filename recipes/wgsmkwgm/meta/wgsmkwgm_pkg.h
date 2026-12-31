/* wgsmkwgm_pkg.h - Module header declarations for WGSMKWGM (wgsmkwgm_pkg.h). */
#ifndef WGSMKWGM_PKG_H
#define WGSMKWGM_PKG_H

#include <windows.h>
#include "gcomm.h"

#define WGM_MAX_APPS 128

typedef enum {
    WGM_CONN_MODEM = 0,
    WGM_CONN_SERIAL = 1,
    WGM_CONN_SPX = 2,
    WGM_CONN_TCPIP = 3
} WgmConnMethod;

typedef enum {
    WGM_LOGON_NEW = 0,
    WGM_LOGON_EXISTING = 1,
    WGM_LOGON_SPECIFIC = 2
} WgmLogonMode;

typedef enum {
    WGM_DEST_DISKS = 0,
    WGM_DEST_EXE = 1
} WgmDestMode;

typedef struct {
    CHAR label[128];
    CHAR regnum[64];
    INT connMethod;
    CHAR connParam[128];
    INT logonMode;
    CHAR userId[64];
    CHAR password[64];
    INT destMode;
    CHAR exeFilename[MAX_PATH];
    CHAR driveLetter;
} WgmConfig;

typedef struct {
    CHAR mdfName[16];
    CHAR appExe[64];
    CHAR supportFiles[512];
    CHAR sharedFiles[512];
} WgmAppEntry;

typedef VOID (*WgmProgressCb)(const CHAR *fileName, INT curFile, INT totalFiles, VOID *ctx);
typedef BOOL (*WgmDiskPromptCb)(INT diskNum, CHAR driveLetter, VOID *ctx);

VOID wgm_init_default_config(WgmConfig *cfg);
BOOL wgm_load_config(const CHAR *savPath, WgmConfig *cfg);
BOOL wgm_save_config(const CHAR *savPath, const WgmConfig *cfg);
BOOL wgm_validate_config(const WgmConfig *cfg, CHAR *errBuf, size_t errSz);

INT wgm_load_available_apps(const CHAR *mdfLstPath, WgmAppEntry *apps, INT maxApps);
INT wgm_load_selected_apps(const CHAR *lstPath, CHAR names[][16], INT maxApps);
BOOL wgm_save_selected_apps(const CHAR *lstPath, const CHAR names[][16], INT count);

BOOL wgm_copy_file(const CHAR *src, const CHAR *dst);
BOOL wgm_gen_osg(const CHAR *outDir, const CHAR *appName, const WgmConfig *cfg, CHAR *errBuf, size_t errSz);
BOOL wgm_gen_setup_lst(const WgmConfig *cfg, const CHAR *outDir, const WgmAppEntry *selApps, INT selCount, CHAR *errBuf, size_t errSz);
BOOL wgm_gen_disk1(const CHAR *outDir, CHAR *errBuf, size_t errSz);
BOOL wgm_do_build(const WgmConfig *cfg, const WgmAppEntry *selApps, INT selCount,
                  WgmProgressCb progCb, WgmDiskPromptCb diskCb, VOID *ctx,
                  CHAR *errBuf, size_t errSz);

#endif /* WGSMKWGM_PKG_H */
