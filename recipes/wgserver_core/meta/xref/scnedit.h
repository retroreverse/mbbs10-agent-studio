/* scnedit.h - Module header declarations for WGSERVER_CORE (scnedit.h). */
#ifndef STUDIO_WGS_XREF_SCNEDIT_H
#define STUDIO_WGS_XREF_SCNEDIT_H

struct usracc;

extern VOID acc_copy_editable(struct usracc*dst, const struct usracc*src);
extern INT acchdl;
extern INT ahdl;
extern INT audhdl;
extern VOID dspact(CHAR*uid);

#endif
