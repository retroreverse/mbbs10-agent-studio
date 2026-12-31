/* wgsrpt_data.h - Static lookup tables and data declarations for WGSRPT. */
#ifndef WGSRPT_DATA_H
#define WGSRPT_DATA_H

#include <windows.h>
#include <stdio.h>
#include "gcomm.h"

typedef enum {
    RPT_AUD_ALL = 0,
    RPT_AUD_TRANSFERS,
    RPT_AUD_CREDITS,
    RPT_AUD_FREE_CREDITS,
    RPT_AUD_PAID_CREDITS,
    RPT_AUD_UPLOADS,
    RPT_AUD_DOWNLOADS,
    RPT_AUD_CONSOLE,
    RPT_AUD_SERVER_UP,
    RPT_AUD_SHUTDOWN,
    RPT_AUD_CLEANUP,
    RPT_AUD_DELETED,
    RPT_AUD_SUSPENDED,
    RPT_AUD_UNSUSPENDED,
    RPT_AUD_SIGNUP,
    RPT_AUD_LINKED,
    RPT_AUD_PROTECTED,
    RPT_AUD_UNPROTECTED,
    RPT_AUD_USER_LOGON,
    RPT_AUD_USER_LOGOFF
} RptAuditFilter;

BOOL wgsrpt_parse_date(const CHAR *input, BOOL isEnd, CHAR *outYmd, CHAR *outDisp);
BOOL wgsrpt_match_audit_line(const CHAR *line, RptAuditFilter filter, const CHAR *userId);
VOID wgsrpt_write_forum_legend_hdr(FILE *fp);
VOID wgsrpt_write_flags_legend(FILE *fp);
const CHAR *wgsrpt_filter_title(RptAuditFilter filter, const CHAR *userId, CHAR *buf, size_t bufSz);

#endif /* WGSRPT_DATA_H */
