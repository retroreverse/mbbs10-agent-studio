/* tlcahusr.h - Module header declarations for GALTELE (tlcahusr.h). */
#ifndef TLCAHUSR_H
#define TLCAHUSR_H

#include "galtele_int.h"
#include <deque>
using namespace std;

class tlcAHUser : public tlcUser {
public:
    long curSeq;                    /* 31C */
    long firstSeq;                  /* 320 */
    unsigned short firstTime;       /* 324 */
    short pad326;                   /* 326 */
    std::deque<char *> *chatQueue;  /* 328 */
    std::deque<char *> *privQueue;  /* 32C */
    char pageRec[0xc74-0x330];              /* 330 */

    tlcAHUser();
    virtual ~tlcAHUser();
    virtual void loadProfile();
    virtual void saveProfile();
    virtual void initExtraPtrs();
    virtual void clearRedirect();
    virtual void vslotA4(std::deque<char *> *cq, std::deque<char *> *pq);
    virtual void setBusy(short type);

    void pushChat(const char *text);
    void pushTabMsg(const char *text);
    void popChat();
    char *getPageRec();
    void pushPriv(const char *text);
    char *peekPriv();
    void popPriv();
    void clearPriv();
    long getCurSeq();
    void setSeq(long seq);
    long getFirstSeq();
    unsigned short getFirstTime();
    long getAcctId();
};

#endif /* TLCAHUSR_H */
