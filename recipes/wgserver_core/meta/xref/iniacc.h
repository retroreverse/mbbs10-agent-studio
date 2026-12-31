/* iniacc.h - Module header declarations for WGSERVER_CORE (iniacc.h). */
#ifndef STUDIO_WGS_XREF_INIACC_H
#define STUDIO_WGS_XREF_INIACC_H

struct acclass;
struct usracc;

extern SHORT acc_cls_dirty_flag;
extern CHAR acc_cls_rec_buf[sizeof(struct acclass)];
extern FILE *acc_debt_report_fp;
extern DFAFILE *acc_dfa_blk;
extern INT acc_live_credit_sync;
extern VOID acc_sample_lines_in_use(VOID);
extern VOID acc_tick_all_channels(VOID);
extern struct usracc *acc_usracc_pool;
extern VOID decdft(VOID);
extern INT mcuhr;
extern LONG sys_logon_lim_busy;
extern LONG sys_logon_lim_idle;
extern VOID sys_schedule_vars_save(VOID);
extern LONG sys_signup_lim_busy;
extern LONG sys_signup_lim_idle;

#endif
