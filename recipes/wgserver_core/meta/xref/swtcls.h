/* swtcls.h - Module header declarations for WGSERVER_CORE (swtcls.h). */
#ifndef STUDIO_WGS_XREF_SWTCLS_H
#define STUDIO_WGS_XREF_SWTCLS_H

struct acclass;
struct clstab;
struct usracc;

extern SHORT acc_cleanup_active;
extern CHAR acc_cls_rec_buf[sizeof(struct acclass)];
extern INT acc_delete_account(const CHAR*uid);
extern struct usracc *acc_usracc_pool;
extern INT cls_msg_spare_len;
extern INT cls_notify_enabled;
extern VOID uintfy(INT chan, CHAR*appid, struct clstab*cls);

#endif
