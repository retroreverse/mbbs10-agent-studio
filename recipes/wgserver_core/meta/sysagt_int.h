/* sysagt_int.h - Internal structs, globals, and private prototypes for WGSERVER_CORE. */
#ifndef STUDIO_SYSAGT_INT_H
#define STUDIO_SYSAGT_INT_H

#include "wgs_int.h"
 
struct xrf_state {
    CHAR pat[16];
    INT reqid;
    LONG abspos;
    INT count;
    CHAR *buf;
};

struct sysagt_pkt {
    CHAR *pattern;
    VOID (*read)(struct saunam *);
    VOID (*write)(struct saunam *, UINT, VOID *);
};

struct sysagt_fld {
    const CHAR *name;
    VOID *(*get)(VOID);
    USHORT size;
    INT (*set)(VOID *, VOID *);
    VOID *fda;
};

static __forceinline GBOOL ui_has_sysop_axs(struct usracc *uap) {
    if (sameas(uap->userid, "Sysop")) {
        return TRUE;
    }
    return (GBOOL)(uap->access[4] & 0x80);
}

#ifndef UI_IS_SYSOP
#define UI_IS_SYSOP() (ui_has_sysop_axs(usaptr) || (usrptr->flags & MASTER))
#endif

#ifndef UI_IS_MASTER
#define UI_IS_MASTER() ((usrptr->flags & MASTER) || ui_has_sysop_axs(usaptr))
#endif

#endif
