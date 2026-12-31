/* accmcu.h - Module header declarations for WGSERVER_CORE (accmcu.h). */
#ifndef STUDIO_WGS_XREF_ACCMCU_H
#define STUDIO_WGS_XREF_ACCMCU_H

extern SHORT acc_cleanup_active;
extern FILE *acc_debt_report_fp;
extern INT acc_delete_account(const CHAR*uid);
extern DFAFILE *acc_dfa_blk;
extern VOID acc_report_cleanup_usage(LONG oldnumact);

#endif
