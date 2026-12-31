/* filtvb.h - Module header declarations for GALFILAH (filtvb.h). */
#ifndef FILTVB_H
#define FILTVB_H

#include "galfilah_int.h"

class filBaseSynthesis : public acthSynthesis {
public:
    int state;              /* 10 */
    timer tmr;              /* 14 */

    filBaseSynthesis(acthSession *s);
    virtual ~filBaseSynthesis();
    virtual short proceed();
    virtual void abort();
    virtual short step() = 0;

    bool checkTime(int mode);
}; /* 0x20 bytes */

class filSynthesis : public filBaseSynthesis {
public:
    bool allowAnon;         /* 020 */
    char pad21[3];          /* 021 */
    int expectedArgc;       /* 024 */
    acthUserID *user;       /* 028 */
    struct usracc uacc;     /* 02C..15B (0x130 bytes) */
    bool isSysop;           /* 15C */
    bool hasUacc;           /* 15D */
    char pad15E[2];         /* 15E */
    char *f160;               /* 160 */
    string f164;            /* 164 */
    bool useFrames;         /* 168 */
    char pad169[3];         /* 169 */
    char *hlibkey;          /* 16C */
    int errCode;            /* 170 */
    string errParam;        /* 174 */
    dnfHandler *handler;    /* 178 */
    dnfHandler *f17C;               /* 17C */
    struct lib curlib;      /* 180..3D3 (0x254 bytes) */
    struct fluser flu;      /* 3D4..3EF (0x1C bytes) */
    char f3F0;
    char reserved3F1[79];          /* 3F0..43F */
    bool f440;              /* 440 */
    string f441;            /* 441 */
    char pad445[3];         /* 445 */
    char *f448;               /* 448 */

    filSynthesis(acthSession *s, bool anon, const char *key, int argIdx);
    virtual ~filSynthesis();
    virtual short proceed();

    short initSession();
    void loadUacc();
    void loadTemplates();
    void loadLibrary();
    bool getParam(const char *name, const char *fallback, char **dest);
    virtual int getErrMsgNum();
    short handleError(dnfMap *errMap, const char *tmpl);
    void updateUser();
}; /* 0x44C bytes */

bool localName(const char*name);
void initMsgStrings();
void freeMsgStrings();
void initGlobalTvbs();
void freeGlobalTvbs();

void setTargetTvb(bool useFrames, int count);
void setListTvb(int count, int page, const char *first, const char *last,
                bool hasNext, bool hasPrev, bool showAll, bool unused);
void setSortTvb(int access, int flags, const char *lib);
void initListTvbs();
void setLibraryName(const char*name);

#endif /* FILTVB_H */
