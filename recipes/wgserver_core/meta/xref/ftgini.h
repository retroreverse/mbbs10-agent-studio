/* ftgini.h - Module header declarations for WGSERVER_CORE (ftgini.h). */
#ifndef STUDIO_WGS_XREF_FTGINI_H
#define STUDIO_WGS_XREF_FTGINI_H

struct ftuser;
struct module;

extern INT ftf_mod_state;
extern VOID *ftf_msg_block;
extern VOID *ftf_scb_pool;
extern struct module ftfmod;
extern USHORT ftg_ascii_idle_limit;
extern USHORT ftg_bin_idle_limit;
extern CHAR ftg_rip_btn_coords[12][81];
extern CHAR ftg_rip_btn_prefix[0x10];
extern CHAR ftg_rip_btn_style[0x30];
extern INT ftg_rip_wait_ticks;
extern struct ftuser *ftg_user_table;
extern VOID *ftg_user_tag_pool;
extern INT ftg_xysnd_timeout;

#endif
