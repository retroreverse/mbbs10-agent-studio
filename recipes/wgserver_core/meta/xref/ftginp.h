/* ftginp.h - Module header declarations for WGSERVER_CORE (ftginp.h). */
#ifndef STUDIO_WGS_XREF_FTGINP_H
#define STUDIO_WGS_XREF_FTGINP_H

extern CHAR *arcdsc[];
extern VOID ftf_cleanup_upload(VOID);
extern VOID ftf_close_impexp_file(VOID);
extern VOID *ftf_msg_block;
extern INT ftf_select_protocol(CHAR*prot, CHAR mask, CHAR val);
extern VOID ftg_abandon_download(VOID);
extern INT ftg_begin_tagged_file(INT tell);
extern VOID ftg_confirm_file_tagged(VOID);
extern VOID ftg_discard_all_tags(VOID);
extern VOID ftg_end_download_session(VOID);
extern VOID ftg_end_upload_session(VOID);
extern VOID ftg_finish_recv_file(VOID);
extern VOID ftg_handle_untag_cmd(CHAR*cmd);
extern VOID ftg_inc_tag_count(VOID);
extern VOID ftg_list_tagged_files(VOID);
extern INT ftg_open_next_tx_file(VOID);
extern VOID ftg_prompt_recv_prot(VOID);
extern VOID ftg_prompt_start_prot(VOID);
extern VOID ftg_show_tag_prot_menu(INT quiet);
extern VOID ftg_show_tagged_menu(INT dolist);
extern VOID ftg_trim_tags_to(INT keep);
extern VOID(*ftscope)(INT, ...);
extern INT whomon;

#endif
