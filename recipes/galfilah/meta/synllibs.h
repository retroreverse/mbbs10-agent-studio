/* synllibs.h - Module header declarations for GALFILAH (synllibs.h). */
#ifndef SYNLLIBS_H
#define SYNLLIBS_H

#include <deque>
using namespace std;
#include "galfilah_int.h"
#include "filtvb.h"

class synListLibs : public filSynthesis {
public:
    int access;                 /* 44C */
    int type;                   /* 450 */
    int order;                  /* 454 */
    int direction;              /* 458 */
    int maxCount;               /* 45C */
    int count;                  /* 460 */
    bool listAll;               /* 464 */
    bool firstDone;             /* 465 */
    bool hasMore;               /* 466 */
    bool hasPrev;               /* 467 */
    struct lib tmplib;          /* 468..6BB */
    string startLib;            /* 6BC */
    string curName;             /* 6C0 */
    string firstLib;            /* 6C4 */
    string lastLib;             /* 6C8 */
    char pad6CC[4];             /* 6CC */
    std::deque<struct lib> libList; /* 6D0..71F */
    char *parentLib;            /* 720 */
    bool setOrder;              /* 724 */

    synListLibs(acthSession *sess, bool anon, int argIdx);
    virtual ~synListLibs();
    virtual short proceed();
    virtual short step();

    void doTable();
    void doInit();
    short setupTvb();
    bool libMatches(struct lib *lp);
    void setCurLib();
    int getErrMsgNum();
}; /* 0x728 bytes */

#endif /* SYNLLIBS_H */
