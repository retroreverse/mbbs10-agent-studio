/* class.h - Module header declarations for WGSERVER_CORE (class.h). */
#ifndef STUDIO_WGS_XREF_CLASS_H
#define STUDIO_WGS_XREF_CLASS_H

struct acclass;
struct usracc;

extern SHORT acc_cls_dirty_flag;
extern CHAR acc_cls_rec_buf[sizeof(struct acclass)];
extern FILE *acc_debt_report_fp;
extern DFAFILE *acc_dfa_blk;
extern INT acc_live_credit_sync;
extern struct usracc *acc_usracc_pool;

#endif
