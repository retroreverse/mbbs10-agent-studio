/* ftghdl.h - Module header declarations for WGSERVER_CORE (ftghdl.h). */
#ifndef STUDIO_WGS_XREF_FTGHDL_H
#define STUDIO_WGS_XREF_FTGHDL_H

struct ftfpsp;

extern CHAR *arcdsc[];
extern INT ftf_check_auto_logoff(VOID);
extern VOID ftf_cleanup_upload(VOID);
extern VOID ftf_close_impexp_file(VOID);
extern INT ftf_mod_state;
extern VOID *ftf_msg_block;
extern VOID ftg_abandon_download(VOID);
extern VOID ftg_discard_all_tags(VOID);
extern VOID ftg_end_download_session(VOID);
extern VOID ftg_end_upload_session(VOID);
extern INT ftg_handle_substt_input(VOID);
extern INT ftg_in_dfsthn_flag;
extern VOID ftg_report_transfer_result(CHAR*what);
extern VOID ftg_restore_chan_xfer(VOID);
extern CHAR ftg_rip_btn_coords[12][81];
extern CHAR ftg_rip_btn_prefix[0x10];
extern CHAR ftg_rip_btn_style[0x30];
extern INT ftg_rip_wait_ticks;
extern INT ftg_send_x29_params(INT msgnum);
extern VOID ftg_show_two_col_menu(VOID);
extern VOID ftg_transfer_engine_step(VOID);
extern INT ftg_xysnd_timeout;
extern VOID(*ftscope)(INT, ...);
extern INT s_isxysnd(struct ftfpsp*p);
extern INT whomon;

#endif
