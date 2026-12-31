/* ftgmenu.h - Module header declarations for WGSERVER_CORE (ftgmenu.h). */
#ifndef STUDIO_WGS_XREF_FTGMENU_H
#define STUDIO_WGS_XREF_FTGMENU_H

extern INT ftf_mod_state;
extern VOID *ftf_msg_block;
extern VOID ftf_set_msgbuf(const CHAR*fmt, ...);
extern VOID ftg_end_download_session(VOID);
extern VOID ftg_list_tagged_files(VOID);
extern VOID ftg_trim_tags_to(INT keep);

#endif
