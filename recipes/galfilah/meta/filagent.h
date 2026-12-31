/* filagent.h - Module header declarations for GALFILAH (filagent.h). */
#ifndef FILAGENT_H
#define FILAGENT_H

#include "galfilah_int.h"

struct filahPrefs {
    char userid[30];        /* 00 */
    char modname[25];       /* 1E */
    char pad37;             /* 37 */
    short initialized;      /* 38 */
    short pad3A;            /* 3A */
    int listOrder;          /* 3C */
    int fileOrder;          /* 40 */
    int searchType;         /* 44 */
    bool useFrames;         /* 48 */
    char pad49[3];          /* 49 */
}; /* 0x4C bytes */

class filAgent : public acthAgent {
public:
    bool libAnon;           /* 10 */
    bool dftAnon;           /* 11 */
    bool dftFrm;            /* 12 */
    bool reqEnc;            /* 13 */
    char *hlibkey;          /* 14 */
    int maxLstC;            /* 18 */
    int dftLstC;            /* 1C */
    unsigned int timSlc;    /* 20 */
    int defLOrd;            /* 24 */
    int defFOrd;            /* 28 */
    int defFTyp;            /* 2C */
    string redFrm;          /* 30 */
    string redNof;          /* 34 */

    filAgent();
    virtual ~filAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);

    void init();
    void cleanup();
    void loadOptions();
    void getPrefs(const char *uid, filahPrefs *prefs);
    void initPrefs(filahPrefs *prefs);
    void savePrefs(filahPrefs *prefs);
    int getListOrder(const char *uid);
    void setListOrder(const char *uid, int val);
    int getFileOrder(const char *uid);
    void setFileOrder(const char *uid, int val);
    int getSearchType(const char *uid);
    void setSearchType(const char *uid, int val);
    bool getUseFrames(const char *uid);
    void setUseFrames(const char *uid, bool val);
    static string makeRedirUrl(const char *url, const char *base);
};

extern filAgent *agent;
extern HMCVFILE filahMsg;
extern int (*origReserveExtfn)(const char *, const char *);
extern char *anonul;

bool hasLibAccess(acthUserID *uid, struct lib *lp, const char *key);
bool isLibOp(acthUserID *uid, struct lib *lp);
int getDefListOrder(const char *uid);
void setDefListOrder(const char *uid, int val);
bool isLibJoined(const char *name, struct lib *lp);
int calcDnlCost(long fsize, struct lib *lp, acthUserID *uid);

#include "filtvb.h"

class synGenericFile : public filSynthesis {
public:
    synGenericFile(acthSession *sess, bool anon, const char *key, int argIdx)
        : filSynthesis(sess, anon, key, argIdx) {}
    virtual ~synGenericFile();
    virtual short proceed();
    virtual short step() { return 1; }
};

class synOldDownload : public acthSynthesis {
public:
    synOldDownload(acthSession *sess) : acthSynthesis(sess) {}
    virtual ~synOldDownload();
    virtual short proceed();
};

class synInitial : public filSynthesis {
public:
    synInitial(acthSession *sess, bool anon, const char *key, int argIdx)
        : filSynthesis(sess, anon, key, argIdx) {}
    virtual ~synInitial();
    virtual short proceed();
    virtual short step() { return 1; }
};

class synInvalidURL : public acthSynthesis {
public:
    synInvalidURL(acthSession *sess) : acthSynthesis(sess) {}
    virtual ~synInvalidURL();
    virtual short proceed();
};

#endif /* FILAGENT_H */
