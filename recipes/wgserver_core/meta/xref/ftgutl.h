/* ftgutl.h - Module header declarations for WGSERVER_CORE (ftgutl.h). */
#ifndef STUDIO_WGS_XREF_FTGUTL_H
#define STUDIO_WGS_XREF_FTGUTL_H

extern INT ftf_select_protocol(CHAR*prot, CHAR mask, CHAR val);
extern USHORT ftg_ascii_idle_limit;
extern USHORT ftg_bin_idle_limit;
extern INT ftg_drop_current_tag(VOID);
extern INT ftg_listing_tagspec_handler(INT tshcod);
extern VOID ftg_restore_chan_xfer(VOID);

#endif
