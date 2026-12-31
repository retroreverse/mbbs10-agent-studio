/* wgsmkwgm_run.h - Module header declarations for WGSMKWGM (wgsmkwgm_run.h). */
#ifndef WGSMKWGM_RUN_H
#define WGSMKWGM_RUN_H

#include <windows.h>
#include "gcomm.h"

INT chk_util_running(VOID);
BOOL ends_with_ci(const CHAR *str, const CHAR *suffix);
INT get_file_type(const CHAR *path);
BOOL run_cmd(const CHAR *cmdLine, INT *pRet, BOOL bShow, const CHAR *title);
BOOL run_if_exists(const CHAR *fname, INT *pRet);
INT wgm_count_files(const CHAR *pattern);

#endif /* WGSMKWGM_RUN_H */
