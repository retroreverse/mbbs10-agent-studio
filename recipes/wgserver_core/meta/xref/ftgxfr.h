/* ftgxfr.h - Module header declarations for WGSERVER_CORE (ftgxfr.h). */
#ifndef STUDIO_WGS_XREF_FTGXFR_H
#define STUDIO_WGS_XREF_FTGXFR_H

struct ftuser;

extern INT ftf_mod_state;
extern VOID *ftf_msg_block;
extern VOID *ftf_scb_pool;
extern VOID ftf_set_msgbuf(const CHAR*fmt, ...);
extern VOID ftg_show_tagged_menu(INT dolist);
extern struct ftuser *ftg_user_table;
extern VOID *ftg_user_tag_pool;
extern VOID(*ftscope)(INT, ...);
extern INT whomon;

#endif
