/* credit.h - Module header declarations for WGSERVER_CORE (credit.h). */
#ifndef STUDIO_WGS_XREF_CREDIT_H
#define STUDIO_WGS_XREF_CREDIT_H

struct usracc;

extern INT acc_live_credit_sync;
extern struct usracc *acc_usracc_pool;
extern VOID cred_log_forgiven_debt(struct usracc*uptr);

#endif
