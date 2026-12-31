/* sysagt_core.h - Module header declarations for WGSERVER_CORE (sysagt_core.h). */
#ifndef STUDIO_WGS_XREF_SYSAGT_CORE_H
#define STUDIO_WGS_XREF_SYSAGT_CORE_H

struct flddef;
struct saunam;
struct sysagt_pkt;

extern struct flddef classinfo_dpkfda[];
extern VOID inigenagt(VOID);
extern DFAFILE *keysbb;
extern struct sysagt_pkt stdpks[19];
extern VOID sysagt_build_xref_list(VOID);
extern VOID sysagt_clear_xrf_reqid(VOID);
extern VOID sysagt_close_msg_block(VOID);
extern INT sysagt_ensure_ansi_lang(INT lang);
extern VOID sysagt_find_update_file(CHAR*name, INT dir);
extern VOID sysagt_handle_sysid_dir(INT direction, struct saunam*dpknam);
extern VOID sysagt_handle_sysid_write(struct saunam*dpknam, USHORT length, VOID*value);
extern VOID sysagt_noop_callback(VOID);
extern VOID sysagt_reset_idle_timer(VOID);
extern VOID sysagt_start_xref_search(CHAR*pat);
extern VOID sysagt_wait_cs_delay(VOID);
extern VOID sysagt_wait_datalink_lock(VOID);
extern VOID sysagt_wait_user_knock(VOID);
extern VOID sysagt_wait_xref_slot(VOID);
extern struct flddef userinfo_dpkfda[];
extern DFAFILE *xrfbb;

#endif
