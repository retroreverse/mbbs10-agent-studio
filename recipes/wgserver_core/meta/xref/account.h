/* account.h - Module header declarations for WGSERVER_CORE (account.h). */
#ifndef STUDIO_WGS_XREF_ACCOUNT_H
#define STUDIO_WGS_XREF_ACCOUNT_H

struct usracc;

extern INT acc_bg_step;
extern SHORT acc_cleanup_active;
extern struct usracc *acc_cur_usracc;
extern FILE *acc_debt_report_fp;
extern DFAFILE *acc_dfa_blk;
extern struct usracc *acc_usracc_pool;
extern VOID put2scn(struct usracc*uptr);
extern VOID sys_schedule_vars_save(VOID);

#endif
