/* majorbbs.h - Module header declarations for WGSERVER_CORE (majorbbs.h). */
#ifndef STUDIO_WGS_XREF_MAJORBBS_H
#define STUDIO_WGS_XREF_MAJORBBS_H

extern INT atoggl;
extern INT bbs_default_check_account(VOID);
extern INT bbs_default_check_password(const CHAR*psw);
extern INT bbs_default_check_userid(const CHAR*uid);
extern GBOOL bbs_default_status_handler(VOID);
extern GBOOL bbs_default_validate_logon(VOID);
extern VOID bbs_depad_prfbuf(VOID);
extern GBOOL bbs_main_menu_handler(VOID);
extern GBOOL bbs_main_module_logon(VOID);
extern INT *bbs_mcu_sched_tbl;
extern VOID bbs_run_delete_acct_hooks(CHAR*uid);
extern VOID bbs_run_midnight_cleanup(VOID);
extern VOID bbs_show_users_online(VOID);
extern VOID bbs_shutdown_gsbl(VOID);
extern VOID bbs_shutdown_system(VOID);
extern VOID chan_broadcast_online_users(INT msgnum, INT minutes);
extern GBOOL chan_can_enter_module_state(INT state);
extern VOID chan_continue_logon(VOID);
extern VOID chan_finish_shutdown(VOID);
extern INT chan_lookup_userid_xref(const CHAR*xrf);
extern VOID chan_resume_after_relogon(VOID);
extern VOID chan_run_module_logoffs(VOID);
extern VOID chan_setup_nonhw_channel(INT ready);
extern VOID chan_update_userid_xref(CHAR*name, INT add);
extern VOID elogAPIError(const CHAR*msg);
extern VOID elogSetServDispName(const CHAR*name);
extern VOID elogSetServName(const CHAR*name);
extern VOID WINAPI mbbs_service_main(DWORD dwArgc, LPTSTR*lpszArgv);
extern CHAR mjr_echo_edit_char(INT chan, INT ch);
extern VOID mjr_setup_lan_channel(INT flag);
extern VOID mjr_setup_x25_channel(CHAR*msg, INT attr);
extern CHAR secchr;
extern GBOOL svc_report_status(DWORD dwCurrentState, DWORD dwWin32ExitCode, DWORD dwWaitHint);
extern HANDLE svc_start_stop_wait_thread(SHORT bRunning);
extern VOID svc_write_exit_code_map(HANDLE hThread);
extern SHORT sys_hdlsmp_flag;
extern SHORT wgsgui_is_console_shutdown(VOID);
extern VOID wgsgui_post_banner_msg(LPARAM lParam);
extern VOID wgsgui_shutdown_ui(VOID);
extern DFAFILE *xrfbb;

#endif
