/* ftgsub.h - Module header declarations for WGSERVER_CORE (ftgsub.h). */
#ifndef STUDIO_WGS_XREF_FTGSUB_H
#define STUDIO_WGS_XREF_FTGSUB_H

extern INT ftf_mod_state;
extern VOID *ftf_msg_block;
extern INT ftf_select_protocol(CHAR*prot, CHAR mask, CHAR val);
extern VOID ftg_confirm_file_tagged(VOID);
extern VOID(*ftg_dnl_return_cb)();
extern VOID ftg_end_download_session(VOID);
extern VOID ftg_handle_untag_cmd(CHAR*cmd);
extern VOID ftg_inc_tag_count(VOID);
extern VOID ftg_prompt_start_prot(VOID);
extern VOID ftg_show_tagged_menu(INT dolist);
extern CHAR*mem_strcpy_checked(CHAR*dst, const CHAR*src);
extern INT zafilid(CHAR*buf);

#endif
