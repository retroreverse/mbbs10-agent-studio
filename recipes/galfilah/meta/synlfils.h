/* synlfils.h - Module header declarations for GALFILAH (synlfils.h). */
#ifndef SYNLFILS_H
#define SYNLFILS_H

#include <deque>
#include <map>
using namespace std;
#include "galfilah_int.h"
#include "filtvb.h"
#include "kwdsrch.h"

class synListFiles : public filSynthesis {
public:
    int searchType;                 /* 44C */
    int order;                      /* 450 */
    int f454;                       /* 454 */
    int direction;                  /* 458 */
    int f45C;                       /* 45C */
    int f460;                       /* 460 */
    int maxCount;                   /* 464 */
    int count;                      /* 468 */
    int f46C;                       /* 46C */
    bool listAll;                   /* 470 */
    bool firstDone;                 /* 471 */
    bool hasMore;                   /* 472 */
    bool hasPrev;                   /* 473 */
    bool setOrder;                  /* 474 */
    bool setSearch;                 /* 475 */
    bool f476;                      /* 476 */
    bool f477;                      /* 477 */
    struct lib tmplib;              /* 478..6CB */
    string f6CC;                    /* 6CC */
    string f6D0;                    /* 6D0 */
    string f6D4;                    /* 6D4 */
    string f6D8;                    /* 6D8 */
    string f6DC;                    /* 6DC */
    string f6E0;                    /* 6E0 */
    string f6E4;                    /* 6E4 */
    string f6E8;                    /* 6E8 */
    string f6EC;                    /* 6EC */
    string f6F0;                    /* 6F0 */
    string f6F4;                    /* 6F4 */
    char pad6F8[0x28];              /* 6F8..71F */
    std::deque<struct flfileRec> fileList; /* 720..76F */
    kwdSearch kwd;                  /* 770..8E7 */
    struct byName { bool operator()(const string &a, const string &b) const { return a.compare(b)<0; } };
    std::map<string,struct lib*,byName> libraries;
    int getFileOrder(acthUserID *uid);
    void setFileOrder(acthUserID *uid, int value);
    int getSearchType(acthUserID *uid);
    void setSearchType(acthUserID *uid, int value);
    int startParts();
    int fullParts();
    string firstPart(const string &start);
    string middlePart(const string &start);
    string lastPart(const string &start);
    string dateKey(const char *value);
    string relativeDate(const char *value);
    string newDate();
    bool selectLibrary(struct lib *lp);
    void includeLibraries(struct lib *lp);
    bool matches(struct flfileRec *record);
    void collect();             /* 8E8..1297 */

    synListFiles(acthSession *sess, bool anon, int argIdx);
    virtual ~synListFiles();
    virtual short proceed();
    virtual short step();

    int getErrMsgNum();
}; /* 0x1298 bytes */

class synLibDetail : public filSynthesis {
public:
    struct lib tmplib;              /* 44C..69F */

    synLibDetail(acthSession *sess, bool anon, int argIdx);
    virtual ~synLibDetail();
    virtual short proceed();
    virtual short step();

    short doProcess();
    int getErrMsgNum();
}; /* 0x6A0 bytes */

class synFileDetail : public filSynthesis {
public:
    struct lib tmplib;              /* 44C..69F */
    struct flfileRec tmpfile;       /* 6A0..A7B */
    struct ffblk fb;                /* A7C..B8B */
    char fB8C[0x98];                /* B8C..C23 */
    string sC24;                    /* C24 */
    string sC28;                    /* C28 */
    string sC2C;                    /* C2C */
    string sC30;                    /* C30 */
    string sC34;                    /* C34 */
    char fC38[0x140];               /* C38..D77 */
    int fD78;                       /* D78 */

    synFileDetail(acthSession *sess, bool anon, int argIdx);
    virtual ~synFileDetail();
    virtual short proceed();
    virtual short step();

    bool findFile(const char *fname, bool checkDisk);
    short doProcess();
    int getErrMsgNum();
}; /* 0xD7C bytes */

#endif /* SYNLFILS_H */
