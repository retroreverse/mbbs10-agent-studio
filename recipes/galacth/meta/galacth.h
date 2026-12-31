/* galacth.h - Active HTML framework (GALACTH.DLL) imported class and helper declarations. */
#ifndef GALACTH_H
#define GALACTH_H
#define acthAuthInfo SessionExtraData
#define parmMgr acthParamMgr
#define parmBase acthParam
#define tvbTemplateDef tvbDnfTemplate
#define tvbOrigUrlDef tvbBasic
#define acthSessionBuf acthOstreambuf

#include <iostream.h>
#include <iomanip.h>
#include <fstream.h>
#include <strstrea.h>
#ifdef GALACTH_NEED_STRING
#include <string>
#endif
#ifdef GALACTH_NEED_VECTOR
#include <stdcomp.h>
#define RWSTD_NO_BOOL
#include <vector>
#endif
#ifdef GALACTH_NEED_ITER
#include <iterator>
#endif
#if defined(GALACTH_NEED_STRING) || defined(GALACTH_NEED_VECTOR) || defined(GALACTH_NEED_ITER)
using namespace std;
#endif

#if defined(GALACTH_NEED_ITER) && !defined(__STD_ISTREAM_ITERAND)
#define __STD_ISTREAM_ITERAND
namespace std {

template <class T, class Distance>
class istream_iterand : public random_access_iterator<T, Distance> {
public:
    long unused0;
    long unused4;
    Distance pos;
    istream *stream;
    T value;
    bool ok;

    istream_iterand(const istream_iterand&it) : unused0(it.unused0), unused4(it.unused4), pos(it.pos), stream(it.stream), value(it.value), ok(it.ok) {
        if (stream)refresh();
    }
    istream_iterand&operator=(const istream_iterand&it) {
        pos=it.pos;
        stream=it.stream;
        value=it.value;
        ok=it.ok;
        if (stream)refresh();
        return *this;
    }
    void refresh();
    istream_iterand() : unused0(0), unused4(0), pos(-1), stream(0), value(0), ok(false) {}
    istream_iterand(istream &s, Distance p = 0) : unused0(0), unused4(0), pos(p), stream(&s), value(0), ok(false) {}
};

}
#endif /* __STD_ISTREAM_ITERAND */

class acthSession;
class acthRequest;
class acthResponse;
class acthAgent;
class acthSynthesis;
class acthUserID;
class parmMgr;
class dnfHandler;
class dnfMap;
class dnfStep;
class dnfSwath;

/*--- Utility & Options --------------------------------------------------*/

void __acthutl();
void __galacth();
void __parmbase();
void __parmmgr();
void __parmmlt();
void __parmpmlt();
void __parmpurl();
void __parmurl();
void __opt();

int acthGetHeaderValue(const char *hdr, unsigned int *len, char *val);
bool acthGetHeaderParam(const char *hdr, const char *param, unsigned int *len, char *val);

ostream &crlf(ostream &os);
omanip<char *> htmlBreaks(char *s);

extern const char *noMediaType;
extern const char *noMediaExt;
const char *acthMediaType(const char *ext);
const char *acthMediaFext(const char *mime);

extern unsigned int pnamesiz;

int acthGetOption(const char *name, unsigned int *len, char *val);
int acthSetOption(const char *name, const char *val);
int acthNumOptions();
int acthGetOptionName(int idx, unsigned int *len, char *name);

/*--- Text Variable (TVB) ------------------------------------------------*/

const char *textVar(const char *name);

class tvbTranslation {
public:
    istream *in;        /* 00 */
    ostream *out;       /* 04 */
    char prefix;        /* 08 */
    char suffix;        /* 09 */
    short hasLimit;     /* 0A */
    long limit;         /* 0C */
    long count;         /* 10 */

    tvbTranslation(istream &is, ostream &os);
    ~tvbTranslation();
    void setFixes(char pfx, char sfx);
    void setLimit(long lim);
    void proceed();
    short nextChar(char &c);
};

class tvbDefinition {
public:
    char *name;         /* 04 */

    tvbDefinition(const char *nm);
    virtual ~tvbDefinition();
    virtual short claim(const char *nm);
    virtual const char *getValue(const char *nm) = 0;

    void registerDef();
};

class tvbReference {
public:
    char *name;             /* 00 */
    tvbDefinition *def;     /* 04 */

    tvbReference(const char *nm);
    ~tvbReference();
    short defined();
    const char *getName();
    const char *getValue();
    void findDef();
};

/*--- DynaFile (DNF) -----------------------------------------------------*/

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

    void copy(istream &is, ostream &os) const;
    void tvbCopy(istream &is, ostream &os) const;
};

ostream &operator<<(ostream &os, const dnfSwath &sw);

class dnfStep {
public:
    DNFTYPE type;           /* 00 */
    short id;               /* 04 */
    short link;             /* 06 */
    const char *sym;        /* 08 */
    const char *sym2;       /* 0C */
    dnfSwath swath1;        /* 10 */
    dnfSwath swath2;        /* 18 */

    dnfStep();
    dnfStep(DNFTYPE t, short i, const char *s, const char *s2 = 0);
    ~dnfStep();
    void init(DNFTYPE t, short i, const char *s, const char *s2 = 0);
    DNFTYPE gettype() const;
};

ostream &operator<<(ostream &os, const dnfStep &st);

class dnfMap {
public:
    char *name;             /* 00 */
    char *filename;         /* 04 */
    ifstream *in;           /* 08 */
    dnfStep *steps;         /* 0C */
    short nsteps;           /* 10 */
    short curStep;          /* 12 */
    short curSym;           /* 14 */
    short tblStep;          /* 16 */
    unsigned long curOff;   /* 18 */
    unsigned long gmt;      /* 1C */
    unsigned long newGmt;   /* 20 */
    ostrstream *err;        /* 24 */
    int status;             /* 28 */
    short needScan;         /* 2C */
    short pad2E;            /* 2E */

    dnfMap(const char *nm, const char *fn, dnfStep *st);
    ~dnfMap();
    void init(const char *nm, const char *fn);
    void primeInit();
    short primeDo();
    void primeQuit();
    short isbad() const;
    short errReport(ostream &os);
    const dnfStep *getStep(short idx) const;
    int getStatus() const;
    void scanInit();
    short scanDo();
    void symInit();
    short symDo();
    short presolve();
    void closein();
    void errDelete();
    void errReset();
};

ostream &operator<<(ostream &os, dnfMap &m);

class dnfHandler {
public:
    ostream *out;           /* 00 */
    dnfMap *map;            /* 04 */
    short step;             /* 08 */
    short pad0A;            /* 0A */
    int state;              /* 0C */
    ifstream *in;           /* 10 */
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
    void sayAgain();
    void doTextVars(short on);
    void paste();
    int getState() const;
    short getStep() const;
    void closein();
    void copy(dnfSwath &sw);
};

dnfHandler *dnfCreateHandlerURL(acthSession *sess, dnfMap *map, const char *url);
dnfHandler *dnfCreateHandler(ostream *os, dnfMap *map, const char *tmpl);
dnfMap *dnfGetMap(dnfMap *map, const char *tmpl);
void dnfTemplateFromURL(const char *base, const char *url, char *out, unsigned int maxsiz);
void dnfSetTemplateTvb(const dnfHandler *h);
void dnfClearTemplateTvb();

/*--- ActiveHTML Core Classes --------------------------------------------*/

class acthUserID {
public:
    acthUserID();
    virtual ~acthUserID();
    virtual const char *name() = 0;
    virtual int verify(const char *pwd) = 0;
    virtual short vslotC() = 0;
    virtual short vslot10() = 0;
    virtual short vslot14() = 0;

    static void setUIDfactory(acthUserID *(*fn)(const char *));
};

class acthRequest {
public:
    acthRequest();
    virtual ~acthRequest();
    virtual const char *method() = 0;
    virtual const char *url() = 0;
    virtual const char *version() = 0;
    virtual const char *hdr1st() = 0;
    virtual const char *hdrnxt() = 0;
    virtual long lenBody() = 0;
    virtual istream *bodyin() = 0;
    virtual int vernum();
    virtual const char *clientIP() = 0;
    virtual unsigned short clientPort() = 0;
    virtual unsigned long age() = 0;
    virtual void freereq();
};

class acthResponse {
public:
    int resv04;             /* 04 */

    acthResponse();
    virtual ~acthResponse();
    virtual short headerFollows() = 0;
    virtual void setStatus(const char *status) = 0;
    virtual void redirect(const char *url) = 0;
    virtual void resv10() = 0;
    virtual void contypeFext(const char *fext) = 0;
    virtual void contypeMIME(const char *mime) = 0;
    virtual void addlVersion(const char *ver);
    virtual void headerField(const char *fld) = 0;
    virtual void headerField(const char *name, const char *val) = 0;
    virtual int sndrsp(const char *buf, int len) = 0;
    virtual int sndrsp(const char *str) = 0;
    virtual short sndfile(const char *path) = 0;
    virtual short sndfile(const char *path, const char *mime) = 0;
    virtual int sndfileCount() = 0;
    virtual const char *mainHost() = 0;
    virtual const char *serverVer();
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

    void versionError(const char *reqVer);
    const char *urlpfx();
    const char *appname();
};

class acthSynthesis {
public:
    acthSession *sess;      /* 04 */
    ostream *out;           /* 08 */
    short isFirst;          /* 0C */
    short pad0E;            /* 0E */

    acthSynthesis(acthSession *s);
    virtual ~acthSynthesis();
    virtual short proceed() = 0;
    virtual void abort();

    short firsttime();
    void postproceed();
};

class acthSession {
public:
    ostream *out;               /* 00 */
    acthRequest *req;           /* 04 */
    acthResponse *resp;         /* 08 */
    acthAgent *agent;           /* 0C */
    acthSynthesis *synth;       /* 10 */
    acthUserID *user;           /* 14 */
    streambuf *sb;              /* 18 */
    short resv1C;               /* 1C */
    short pad1E;                /* 1E */
    char *hostStr;              /* 20 */
    char *urlsfxStr;            /* 24 */
    char *urlargvBuf;           /* 28 */
#ifdef GALACTH_NEED_VECTOR
    std::vector<const char *> *urlargvVec; /* 2C */
#else
    void *urlargvVec; /* 2C */
#endif
    parmMgr *pmgr;              /* 30 */
    short proceedRet;           /* 34 */
    short pad36;                /* 36 */
    int resv38;                 /* 38 */
    int userAuthFailure;        /* 3C */

    acthSession(acthRequest *rq, acthResponse *rs);
    ~acthSession();
    short claim();
    short proceed();
    void abort();
    void freereq();
    const char *host();
    const char *urlsfx();
    int urlargc();
    void urlargv(int idx, char *buf, int maxsiz);
    const char *urlargv(int idx);
    int paramEncoding();
    int nparam();
    short param(const char *name, char *buf, int maxsiz);
    short param(int idx, char *name, int nmax, char *val, int vmax);
    bool paramStreamOpen(const char *name, istream **isp);
    bool paramStreamOpen(int idx, istream **isp);
    void paramStreamClose(istream *is);
    short paramIndex(const char *name, int &idx);
    int paramRoom(const char *name);
    int paramRoom(int idx);
    int paramNumHeaders(int idx) const;
    bool paramHeader(int idx, int hidx, char *name, unsigned int nmax, char *val, unsigned int vmax) const;
    bool paramHeader(int idx, const char *hname, char *val, unsigned int vmax) const;
    int paramNumHeaders(const char *name) const;
    bool paramHeader(const char *name, int hidx, char *hname, unsigned int hnmax, char *val, unsigned int vmax) const;
    bool paramHeader(const char *name, const char *hname, char *val, unsigned int vmax) const;
    int vernum();
    const char *clientIP();
    unsigned short clientPort();
    unsigned long age();
    short header(const char *name, char *buf, int maxsiz);
    const char *method();
    const char *url();
    const char *version();
    const char *hdr1st();
    const char *hdrnxt();
    long lenBody();
    istream *bodyin();
    short headerFollows();
    void setStatus(const char *status);
    void redirect(const char *url);
    short forceDir();
    void contypeFext(const char *fext);
    void contypeMIME(const char *mime);
    void addlVersion(const char *ver);
    void headerField(const char *fld);
    void headerField(const char *name, const char *val);
    void setUser(const char *uid, const char *pwd);
    void clrUser();
    int sndrsp(const char *buf, int len);
    int sndrsp(const char *str);
    short sndfile(const char *path);
    short sndfile(const char *path, const char *mime);
    int sndfileCount();
    const char *mainHost();
    const char *serverVer();
    acthUserID *getUser();
    int getUserAuthFailure();
    int getUserAuthType() const;
    int getUserAuthMeth() const;
    short findAgent();
    void authCheck();
    void authProcess(char *cred);
    void paramInit();
    void freereqStuff();
};

#ifdef GALACTH_NEED_STRING
typedef std::istream_iterand<char,long> mpIter;
namespace std {
struct racsRange {
    mpIter first, last;
    racsRange() {}
    racsRange(const mpIter&f,const mpIter&l):first(f),last(l) {}

};
}
typedef std::vector<std::racsRange> mpPart;
typedef std::vector<mpPart> mpData;
class multiPart {
public:
    static const std::string hdrCRLF;
    std::vector<mpIter> data;
    mpData headers;
    mpPart body;
    int numParts;       /* 48 */
    int errStatus;      /* 4C */

    multiPart(std::istream_iterand<char, long> &first,
              std::istream_iterand<char, long> &last,
              std::string &boundary);
    int status() const;
    int nparts() const;
    std::string *partHeaderLine(int part, int line) const;
    std::racsRange partBody(int part) const;
    std::racsRange preamble() const;
    std::racsRange epilogue() const;
};

ostream &operator<<(ostream &os, const multiPart &mp);

#else
class multiPart;
#endif

#endif /* GALACTH_H */
