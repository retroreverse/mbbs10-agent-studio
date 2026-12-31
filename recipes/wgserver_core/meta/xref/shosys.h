/* shosys.h - Module header declarations for WGSERVER_CORE (shosys.h). */
#ifndef STUDIO_WGS_XREF_SHOSYS_H
#define STUDIO_WGS_XREF_SHOSYS_H

extern CHAR aud_bottom_pos[4];
extern INT aud_last_entry_num(VOID);
extern VOID aud_read_entry(INT recno, CHAR*buf);
extern CHAR*sys_format_bytes(ULONGLONG nbytes);
extern ULONGLONG sys_get_disk_free(VOID);
extern ULONGLONG sys_get_mem_avail(VOID);
extern VOID wgsgui_log_module_event(const CHAR*pszModule, const CHAR*pszDesc);
extern VOID wgsgui_post_status_text(const CHAR*pszStatus);
extern VOID wgsgui_update_line_count(const CHAR*pszResp);

#endif
