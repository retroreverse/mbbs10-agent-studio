/* ftfexit.h - Module header declarations for WGSERVER_CORE (ftfexit.h). */
#ifndef STUDIO_WGS_XREF_FTFEXIT_H
#define STUDIO_WGS_XREF_FTFEXIT_H

struct ftg;

extern INT ftf_mod_state;
extern VOID *ftf_msg_block;
extern INT ftf_select_protocol(CHAR*prot, CHAR mask, CHAR val);
extern INT ftg_begin_tagged_file(INT tell);
extern INT ftg_drop_current_tag(VOID);
extern VOID ftg_end_upload_session(VOID);
extern INT ftg_open_next_tx_file(VOID);
extern VOID ftg_prompt_recv_prot(VOID);
extern VOID ftg_prompt_start_prot(VOID);
extern CHAR ftg_scratch_tagspec[sizeof(struct ftg)];
extern INT ftg_step_wildcard_tagspec(INT tshcod);
extern VOID(*ftscope)(INT, ...);
extern CHAR*mem_strcpy_checked(CHAR*dst, const CHAR*src);
extern INT whomon;

#endif
