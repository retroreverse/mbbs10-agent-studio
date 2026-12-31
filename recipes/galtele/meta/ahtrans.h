/* ahtrans.h - Module header declarations for GALTELE (ahtrans.h). */
#ifndef AHTRANS_H
#define AHTRANS_H

#include "galtele_int.h"

class tlcAHTrans : public tlcTrans {
public:
    tlcAHTrans();
    virtual void cmdResult(tlcUser *u);
    virtual void output(const char *uid, tlcChan *ch);
    virtual void sendMsg(tlcUser *u, short msg, short a, short b);
    virtual void sendText(tlcUser *to, tlcUser *from, const char *text,
                          short a, short b, long c, long d, long e);
    void sendChanKey(tlcChan *ch, const char *text, const char *key);
};

#endif /* AHTRANS_H */
