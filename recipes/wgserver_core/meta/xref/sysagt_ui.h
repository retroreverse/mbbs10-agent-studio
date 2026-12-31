/* sysagt_ui.h - Module header declarations for WGSERVER_CORE (sysagt_ui.h). */
#ifndef STUDIO_WGS_XREF_SYSAGT_UI_H
#define STUDIO_WGS_XREF_SYSAGT_UI_H

struct user;
struct usracc;

extern INT(*swtcls_hook)(struct usracc*uap, CHAR*newcls, LONG days);
extern INT sysagt_write_user_lang(SHORT lang, USHORT perm);
extern SHORT ui_is_cur;
extern SHORT ui_online;
extern struct usracc *ui_usaptr;
extern struct user *ui_usrptr;

#endif
