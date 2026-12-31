/* xrf.h - Cross-reference table and lookup declarations. */
#ifndef XRF_H
#define XRF_H

#include "wgserver.h"

#define xrfSearch acthUserXrf
class xrfSearch {
public:
    int count;                  /* 00 */
    int maxMatches;             /* 04 */
    long absPos;                /* 08 */
    char queryStr[16];          /* 0C */
    char *curUser;              /* 1C */
    struct xrfrec prevRec;      /* 20 */
    struct xrfrec curRec;       /* 4E */
    bool needSwap;              /* 7C */

    xrfSearch(const char *q, int max);
    xrfSearch(const char *q);
    ~xrfSearch();
    void init(const char *q, int max);
    short exists();
    long getAbs();
    long setAbs(long pos);
    const char *getCurrent();
    const char *next();
    unsigned short countMatches();
};

#endif /* XRF_H */
