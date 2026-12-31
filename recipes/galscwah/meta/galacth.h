/* galacth.h - Active HTML framework (GALACTH.DLL) imported class and helper declarations. */
#ifndef GALACTH_H
#define GALACTH_H

#include <iostream.h>

class acthSession;
class acthUserID;
class acthAgent;
class acthSynthesis;
class dnfHandler;
class dnfMap;
class dnfStep;

enum DNFTYPE {
    DNF_NONE = 0,
    DNF_END = 1,
    DNF_NEXT = 2,
    DNF_TABLE = 3,
    DNF_COLUMN = 4,
    DNF_TABLEEND = 5,
    DNF_CUT = 6
};

class dnfSwath {
public:
    long offset;            /* 00 */
    unsigned long length;   /* 04 */
};

class dnfStep {
public:
    DNFTYPE type;           /* 00 */
    short id;               /* 04 */
    short link;             /* 06 */
    const char *sym;        /* 08 */
    const char *sym2;       /* 0C */
    dnfSwath swath1;        /* 10 */
    dnfSwath swath2;        /* 18 */

    dnfStep(DNFTYPE t, short i, const char *s, const char *s2 = 0);
    ~dnfStep();
};

class dnfMap {
public:
    char *name;             /* 00 */
    char *filename;         /* 04 */
    void *in;               /* 08 */
    dnfStep *steps;         /* 0C */
    short nsteps;           /* 10 */
    short curStep;          /* 12 */
    short curSym;           /* 14 */
    short tblStep;          /* 16 */
    unsigned long curOff;   /* 18 */
    unsigned long gmt;      /* 1C */
    unsigned long newGmt;   /* 20 */
    void *err;              /* 24 */
    int status;             /* 28 */
    short needScan;         /* 2C */
    short pad2E;            /* 2E */

    dnfMap(const char *nm, const char *fn, dnfStep *st);
    ~dnfMap();
};

class dnfHandler {
public:
    ostream *out;           /* 00 */
    dnfMap *map;            /* 04 */
    short step;             /* 08 */
    short pad0A;            /* 0A */
    int state;              /* 0C */
    void *in;               /* 10 */
    int rowNum;             /* 14 */
    short tableDoneFlag;    /* 18 */
    short inTableFlag;      /* 1A */
    short sayAgainFlag;     /* 1C */
    short doTextVarsFlag;   /* 1E */
    short retVal;           /* 20 */
    short pad22;            /* 22 */
    int resv24;             /* 24 */

    dnfHandler(dnfMap &m, ostream &os);
    ~dnfHandler();
    short process();
    int rowNumber() const;
    void tableDone();
};

class acthUserID {
public:
    acthUserID();
    virtual ~acthUserID();
    virtual const char *name() = 0;
    virtual int verify(const char *pwd) = 0;
    virtual int vslotC() = 0;
    virtual int vslot10() = 0;
    virtual int vslot14() = 0;
    virtual int vslot18() = 0;
    virtual int vslot1C() = 0;
    virtual short hasKey(const char *key) = 0;
};

class acthAgent {
public:
    char *appNameStr;       /* 04 */
    char *urlPfxStr;        /* 08 */
    int urlPfxLen;          /* 0C */

    acthAgent();
    acthAgent(const char *app, const char *pfx);
    virtual ~acthAgent();
    virtual void registerAgent();
    virtual void registerAgent(const char *reqVer);
    virtual acthAgent *getFirstAgent();
    virtual acthAgent *getNextAgent(void *&pos);
    virtual short isUniversal();
    virtual short claim(acthSession *sess);
    virtual acthSynthesis *synthesize(acthSession *sess) = 0;
};

class acthSynthesis {
public:
    acthSession *sess;      /* 04 */
    ostream *out;           /* 08 */
    short isFirst;          /* 0C */
    short pad0E;            /* 0E */

    acthSynthesis(acthSession *s);
    virtual ~acthSynthesis();
    virtual int proceed() = 0;
    virtual void abort();
};

class acthSession {
public:
    ostream *out;               /* 00 */
    void *req;                  /* 04 */
    void *resp;                 /* 08 */
    acthAgent *agent;           /* 0C */
    acthSynthesis *synth;       /* 10 */
    acthUserID *user;           /* 14 */

    const char *urlsfx();
    int urlargc();
    const char *urlargv(int idx);
    short param(const char *name, char *buf, int maxsiz);
    const char *method();
    void setStatus(const char *status);
    short forceDir();
    int sndfile(const char *path);
    acthUserID *getUser();
};

#endif /* GALACTH_H */
