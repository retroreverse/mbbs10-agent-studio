/* mbbs_api.h - Module header declarations for WGSERVER_CORE (mbbs_api.h). */
#ifndef STUDIO_WGS_XREF_MBBS_API_H
#define STUDIO_WGS_XREF_MBBS_API_H

struct module;

extern VOID bbs_begin_autosense(VOID);
extern VOID(*bbs_exit_hooks[10])(VOID);
extern CHAR*bbs_get_parsed_input(VOID);
extern INT bbs_grp_start_chan[NUMGRPS];
extern VOID bbs_handle_cr_input(VOID);
extern INT bbs_handle_pause_key(INT chan, CHAR ch);
extern VOID(*bbs_lan_handler_cb)(VOID);
extern CHAR * *bbs_lingo_names;
extern INT bbs_num_exit_hooks;
extern INT bbs_realtime_tick(VOID);
extern VOID bbs_run_user_poll(VOID);
extern VOID *bbs_user_blk_pool;
extern CHAR *bbs_vda_base_ptr;
extern INT chnemd;
extern struct module mjr_module;
extern DWORD svc_main_thread_id;
extern INT *zaptbl;

#endif
