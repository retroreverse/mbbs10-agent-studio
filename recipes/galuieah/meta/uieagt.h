/* uieagt.h - Module header declarations for GALUIEAH (uieagt.h). */
#ifndef UIEAGT_H
#define UIEAGT_H

#include "galacth.h"
#include "uiemsg.h"

void __uieagt();

class uieAgent : public acthAgent {
public:
    uieMsg msg;                 /* 0010 */

    uieAgent();
    virtual ~uieAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);
};

extern "C" void init__galuieah();

#endif /* UIEAGT_H */
