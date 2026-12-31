/* transsyn.h - Module header declarations for GALUIEAH (transsyn.h). */
#ifndef TRANSSYN_H
#define TRANSSYN_H

#include "uiesyn.h"

void __transsyn();

class transSyn : public uieSyn {
public:
    long credits;               /* 41D4 */
    char targetUser[32];        /* 41D8 */

    transSyn(acthSession *sess);
    virtual ~transSyn();
    virtual int proceed();
};

#endif /* TRANSSYN_H */
