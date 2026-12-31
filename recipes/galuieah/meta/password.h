/* password.h - Module header declarations for GALUIEAH (password.h). */
#ifndef PASSWORD_H
#define PASSWORD_H

#include "uiesyn.h"

void __password();

class passwordSyn : public uieSyn {
public:
    string newpass;             /* 41D4 */

    passwordSyn(acthSession *sess);
    virtual ~passwordSyn();
    virtual int proceed();
};

#endif /* PASSWORD_H */
