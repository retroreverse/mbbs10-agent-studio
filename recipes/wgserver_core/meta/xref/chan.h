/* chan.h - Module header declarations for WGSERVER_CORE (chan.h). */
#ifndef STUDIO_WGS_XREF_CHAN_H
#define STUDIO_WGS_XREF_CHAN_H

struct module;

extern INT *bbs_chan_logon_time;
extern GBOOL bbs_cycle_logon_modules(INT modstart);
extern VOID bbs_handle_cr_input(VOID);
extern INT bbs_logoff_audit_flag;
extern INT bbs_needed4_deps;
extern INT bbs_shutdown_elapsed_min;
extern VOID bbs_switch_user_language(VOID);
extern VOID *bbs_user_blk_pool;
extern INT *bbs_xrf_match_addrs;
extern INT bbs_xrf_max_matches;
extern VOID chan_finish_shutdown(VOID);
extern INT chan_hup_mod_idx;
extern INT chan_hup_reentry_usr;
extern INT chan_idle_chk_secs;
extern INT chan_idle_logoff_secs;
extern INT chnemd;
extern INT errcod;
extern INT kilctr;
extern INT kilsrc;
extern INT mbdone;
extern struct module mjr_module;
extern INT rtkoff;
extern GBOOL svc_report_status(DWORD dwCurrentState, DWORD dwWin32ExitCode, DWORD dwWaitHint);
extern SHORT svc_run_as_service;
extern CHAR *svc_status_handle;
extern VOID svc_write_exit_code_map(HANDLE hThread);
extern SHORT wgsgui_is_console_shutdown(VOID);
extern VOID wgsgui_shutdown_ui(VOID);
extern DFAFILE *xrfbb;
extern INT *zaptbl;

#endif
