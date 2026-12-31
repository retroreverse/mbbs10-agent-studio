/* galpnqah_int.h - Internal structs, globals, and private prototypes for GALPNQAH. */
#ifndef GALPNQAH_INT_H
#define GALPNQAH_INT_H

#include <map>
using namespace std;
#include "wgserver.h"
#include "galgsbl.h"
#include "galacth.h"
#include <cstring.h>
#include "galpnq.h"
#include "galpnqah.h"

class mapcomp {
    char pname[PNAMSIZ];
    unsigned short prio;
public:
    mapcomp(const char *nm, unsigned short p);
    ~mapcomp();
    unsigned short priority() const;
    bool operator<(const mapcomp &rhs) const;
};

class pollMsg {
    int pad0;
    int pad1;
public:
    pollMsg();
    ~pollMsg();
};

class timeSlice {
    unsigned long slice;
    unsigned long overrun;
    unsigned long start;
public:
    timeSlice();
    timeSlice(unsigned long ms);
    void set(unsigned long ms);
    bool begin();
    bool more();
    void reset();
};

class question {
    struct akey akey;
    struct ansrec arec;
    struct qkey qkey;
    struct questrec qrec;
    struct talrec trec;
public:
    question();
    question(const char *pname);
    question(const char *pname, short qnum);
    ~question();

    void init();
    void setKey(const char *pname, short qnum);
    bool add();
    bool reload();
    bool remove();
    bool update();

    short uafld() const;
    const char *astg(short idx) const;
    short abnm(short idx) const;
    short flags() const;
    long hi() const;
    long lo() const;
    short qnext() const;
    short maxsel() const;
    short qnum() const;
    const char *pname() const;
    short qprev() const;
    short qtype() const;
    const char *qtext() const;

    void setUafld(short v);
    void setAstg(short idx, const char *s);
    void setAbnm(short idx, short v);
    void setFlags(short v);
    void setHi(long v);
    void setLo(long v);
    void setQnext(short v);
    void setMaxsel(short v);
    void setQnum(short v);
    void setPname(const char *s);
    void setQprev(short v);
    void setQtype(short v);
    void setQtext(const char *s);

    const char *getAnswer(const char *uid);
    unsigned char validChoice(short idx);
    bool mcSelected(short idx, const char *uid);
    short mcCounted(const char *uid);
    bool mcAllSelected(short idx, const char *uid);
    bool tfynSelected(signed char idx, const char *uid);
    void setQrec(struct questrec rec);
    struct questrec getQrec() const;
    bool answer(const char *uid, const char *ans);
    void updateAns(const char *uid, const char *ans);
    void addAns(const char *uid, const char *ans);
    void unTally();
    void tally(const char *ans);
    void updateUac(const char *uid, int fld, const char *val);
    bool validPhone(const char *s);
    bool validPwd(const char *uid, const char *s);
    bool validName(const char *uid, const char *s);
    void writeAscii(const char *uid, const char *ans);
    void initDefaults();
};

class poll {
    std::map<short, question *, std::less<short> > *qmap;
    struct statrec srec;
    struct pollrec prec;
    struct talrec trec;
    int totans;
    int padE98;
    int ansCount;
    unsigned short moddat;
    unsigned short modtim;
    struct timrec time;
    const char *pctStr;
    char padEC8[1024];
    short curq;
    char pctBuf[6];
public:
    poll();
    poll(const char *pname);
    ~poll();
    void init();
    bool add();
    void markDeleted();
    bool reload();
    bool remove();

    short acatt() const;
    short pdata() const;
    short preans() const;
    short ptype() const;
    const char *pdesc() const;
    const char *grantcls() const;
    long grantcrd() const;
    const char *grantfil() const;
    const char *grantFilename() const;
    string downloadURL() const;
    const char *grantkey() const;
    const char *lkupkey() const;
    const char *lgkey() const;
    const char *pname() const;
    short pprior() const;
    const char *ackey() const;
    short cldat() const;
    const char *rskey() const;
    short flags() const;
    short credat() const;
    bool isOpen() const;

    void setAcatt(short v);
    void setPdata(short v);
    void setPreans(short v);
    void setPtype(short v);
    void setPdesc(const char *s);
    void setGrantcls(const char *s);
    void setGrantcrd(long v);
    void setGrantfil(const char *s);
    void setGrantkey(const char *s);
    void setLkupkey(const char *s);
    void setLgkey(const char *s);
    void setPname(const char *s);
    void setPprior(short v);
    void setAckey(const char *s);
    void setCldat(short v);
    void setRskey(const char *s);
    void setFlags(short v);
    void setOpen(bool on);
    void setCredat(short v);

    bool qExists(short qnum);
    bool firstFreeQ(short *qnum);
    bool isClosed();
    question *getQuestion(short qnum);
    void freeQuestions();
    short numAns(short qnum, short choice);
    const char *pctAns(short qnum, short choice);
    bool prevStatQ(short startQ, short *qnum);
    bool nextStatQ(short startQ, short *qnum);
    bool isComplete(const char *uid);
    bool isStatQ(short qnum);
    bool prevAnsQ(const char *uid, short startQ, short *qnum);
    bool nextAnsQ(const char *uid, short startQ, short *qnum);
    bool isAnsQ(const char *uid, short qnum);
    short totAns(short qnum);
    struct pollrec getPrec() const;
    void setPrec(struct pollrec rec);
    bool checkModified();
    const char *calcPct(int num, int den);
    short getStatus(const char *uid);
    void grantKey(const char *uid);
    void grantCls(const char *uid);
    void grantCrd(const char *uid);
    bool canLookup(const char *uid);
    void markDone(const char *uid);
};

string encURL(const string &s);
string encHTML(const string &s);
string encText(const string &s);
struct usracc *getUsracc(const char *uid);
void saveCurUsr(const char *uid);
void restoreCurUsr(const char *uid);
const char *getCookie(const char *name, acthSession *sess);
void setCookie(const char *name, const char *val, const char *expires, const char *path, const char *domain, short secure, acthSession *sess);
char *bs2pct(char *s);
char *pct2bs(char *s);
int hex2int(const char *s);
int getBrowserType(const char *ua);
int getBrowserVer(const char *ua);
int isUrlPrefix(const char *s);
int isHexCharOrDelim(char c);
int isUrlEndDelim(const char *s);
int isHexUrlEnd(const char *s);

class baseTVB : public tvbDefinition {
protected:
    string rawVal;
    unsigned char dirty;
public:
    baseTVB(const char *nm);
    virtual ~baseTVB();
    virtual const char *getValue(const char *nm);
    void set(const char *s);
    void append(const char *s);

    virtual string getString();
    virtual const char *c_str();
    void remove(unsigned int pos);
    void remove(unsigned int pos, unsigned int len);
    unsigned int length();
    void set(char c);
    void append(char c);
    void set(const string&s);
    void append(const string&s);
    void set(long v);
    void append(long v);
    void set(unsigned long v);
    void append(unsigned long v);
    void set(int v);
    void append(int v);
    void set(unsigned int v);
    void append(unsigned int v);
    void set(short v);
    void append(short v);
    void set(unsigned short v);
    void append(unsigned short v);
    void set(double v);
    void append(double v);

    virtual baseTVB &operator=(const char*s);
    virtual baseTVB &operator+=(const char*s);
    virtual baseTVB &operator=(char c);
    virtual baseTVB &operator+=(char c);
    virtual baseTVB &operator=(const string&s);
    virtual baseTVB &operator+=(const string&s);
    virtual baseTVB &operator=(long v);
    virtual baseTVB &operator+=(long v);
    virtual baseTVB &operator=(unsigned long v);
    virtual baseTVB &operator+=(unsigned long v);
    virtual baseTVB &operator=(int v);
    virtual baseTVB &operator+=(int v);
    virtual baseTVB &operator=(unsigned int v);
    virtual baseTVB &operator+=(unsigned int v);
    virtual baseTVB &operator=(short v);
    virtual baseTVB &operator+=(short v);
    virtual baseTVB &operator=(unsigned short v);
    virtual baseTVB &operator+=(unsigned short v);
    virtual baseTVB &operator=(double v);
    virtual baseTVB &operator+=(double v);
    virtual baseTVB &operator=(baseTVB&other);
    virtual baseTVB &operator+=(baseTVB&other);
    baseTVB &operator=(unsigned char c);
    baseTVB &operator+=(unsigned char c);
};

class encTVB : public baseTVB {
protected:
    string *encVal;
    unsigned char doEnc;
public:
    encTVB(const char *nm);
    virtual ~encTVB();
    virtual const char *getValue(const char *nm);
    virtual const char *encode();
    void setEncode(unsigned char on);

    encTVB &operator=(const char*s);
    encTVB &operator+=(const char*s);
    encTVB &operator=(char c);
    encTVB &operator+=(char c);
    encTVB &operator=(const string&s);
    encTVB &operator+=(const string&s);
    encTVB &operator=(long v);
    encTVB &operator+=(long v);
    encTVB &operator=(unsigned long v);
    encTVB &operator+=(unsigned long v);
    encTVB &operator=(int v);
    encTVB &operator+=(int v);
    encTVB &operator=(unsigned int v);
    encTVB &operator+=(unsigned int v);
    encTVB &operator=(short v);
    encTVB &operator+=(short v);
    encTVB &operator=(unsigned short v);
    encTVB &operator+=(unsigned short v);
    encTVB &operator=(double v);
    encTVB &operator+=(double v);
    encTVB &operator=(baseTVB&other);
    encTVB &operator+=(baseTVB&other);
    encTVB &operator=(unsigned char c);
    encTVB &operator+=(unsigned char c);
};

class htmlTVB : public encTVB {
public:
    htmlTVB(const char *nm);
    virtual ~htmlTVB();
    virtual const char *encode();

    htmlTVB &operator=(const char*s);
    htmlTVB &operator+=(const char*s);
    htmlTVB &operator=(char c);
    htmlTVB &operator+=(char c);
    htmlTVB &operator=(const string&s);
    htmlTVB &operator+=(const string&s);
    htmlTVB &operator=(long v);
    htmlTVB &operator+=(long v);
    htmlTVB &operator=(unsigned long v);
    htmlTVB &operator+=(unsigned long v);
    htmlTVB &operator=(int v);
    htmlTVB &operator+=(int v);
    htmlTVB &operator=(unsigned int v);
    htmlTVB &operator+=(unsigned int v);
    htmlTVB &operator=(short v);
    htmlTVB &operator+=(short v);
    htmlTVB &operator=(unsigned short v);
    htmlTVB &operator+=(unsigned short v);
    htmlTVB &operator=(double v);
    htmlTVB &operator+=(double v);
    htmlTVB &operator=(baseTVB&other);
    htmlTVB &operator+=(baseTVB&other);
    htmlTVB &operator=(unsigned char c);
    htmlTVB &operator+=(unsigned char c);
};

class urlTVB : public encTVB {
public:
    urlTVB(const char *nm);
    virtual ~urlTVB();
    virtual const char *encode();

    urlTVB &operator=(const char*s);
    urlTVB &operator+=(const char*s);
    urlTVB &operator=(char c);
    urlTVB &operator+=(char c);
    urlTVB &operator=(const string&s);
    urlTVB &operator+=(const string&s);
    urlTVB &operator=(long v);
    urlTVB &operator+=(long v);
    urlTVB &operator=(unsigned long v);
    urlTVB &operator+=(unsigned long v);
    urlTVB &operator=(int v);
    urlTVB &operator+=(int v);
    urlTVB &operator=(unsigned int v);
    urlTVB &operator+=(unsigned int v);
    urlTVB &operator=(short v);
    urlTVB &operator+=(short v);
    urlTVB &operator=(unsigned short v);
    urlTVB &operator+=(unsigned short v);
    urlTVB &operator=(double v);
    urlTVB &operator+=(double v);
    urlTVB &operator=(baseTVB&other);
    urlTVB &operator+=(baseTVB&other);
    urlTVB &operator=(unsigned char c);
    urlTVB &operator+=(unsigned char c);
};

class textTVB : public encTVB {
public:
    textTVB(const char *nm);
    virtual ~textTVB();
    virtual const char *encode();

    textTVB &operator=(const char*s);
    textTVB &operator+=(const char*s);
    textTVB &operator=(char c);
    textTVB &operator+=(char c);
    textTVB &operator=(const string&s);
    textTVB &operator+=(const string&s);
    textTVB &operator=(long v);
    textTVB &operator+=(long v);
    textTVB &operator=(unsigned long v);
    textTVB &operator+=(unsigned long v);
    textTVB &operator=(int v);
    textTVB &operator+=(int v);
    textTVB &operator=(unsigned int v);
    textTVB &operator+=(unsigned int v);
    textTVB &operator=(short v);
    textTVB &operator+=(short v);
    textTVB &operator=(unsigned short v);
    textTVB &operator+=(unsigned short v);
    textTVB &operator=(double v);
    textTVB &operator+=(double v);
    textTVB &operator=(baseTVB&other);
    textTVB &operator+=(baseTVB&other);
    textTVB &operator=(unsigned char c);
    textTVB &operator+=(unsigned char c);
};

extern char *hpnqkey;
extern unsigned char alwanon;
extern char *accuimg;
extern char *credimg;
extern char *dateimg;
extern char *delimg;
extern int dftlstc;
extern char *disimg;
extern char *doneimg;
extern char *multimg;
extern char *newimg;
extern int maxlstc;
extern char *mntimg;
extern char *numimg;
extern char *onceimg;
extern char *openimg;
extern short pfrmset;
extern char *ptypimg;
extern char *qtypimg;
extern char *replimg;
extern char *tfimg;
extern char *uaccimg;
extern char *ynimg;

extern char *anchor;
extern char *nopoll1;
extern char *nopoll2;
extern char *nopoll3;
extern char *nopoll4;
extern char *nopoll5;
extern char *nopoll6;
extern char *nopoll7;
extern char *nopoll8;
extern char *nopoll9;
extern char *resnone;
extern char *paacum;
extern char *paonce;
extern char *parepl;
extern char *pcrdgrnt;
extern char *pfilgrnt;
extern char *pkeygrnt;
extern char *pclsgrnt;
extern char *psasc;
extern char *psbth;
extern char *psbtv;
extern char *psnone;
extern char *ptarget1;
extern char *ptarget2;
extern char *ptarget3;
extern char *ptarget4;
extern char *ptarget5;
extern char *ptarget6;
extern char *ptarget7;
extern char *ptarget8;
extern char *ptarget9;
extern char *ptypep;
extern char *ptypeq;
extern char *qcredit;
extern char *qdate;
extern char *qdisponly;
extern char *qmulti;
extern char *qnumeric;
extern char *qopen;
extern char *qparam;
extern char *qtf;
extern char *quacc;
extern char *qyn;
extern int timslc;

extern char *valtrue;
extern char *valfalse;
extern char *valyes;
extern char *valno;
namespace valmc {
  extern char*choice1;
  extern char*choice2;
  extern char*choice3;
  extern char*choice4;
  extern char*choice5;
  extern char*choice6;
  extern char*choice7;
  extern char*choice8;
  extern char*choice9;
  extern char*choice10;
  extern char*choice11;
  extern char*choice12;
  extern char*choice13;
  extern char*choice14;
  extern char*choice15;
  extern char*choice16;
}
extern HMCVFILE ahpolmb;

class pollVar {
    int pad0;
    char buf[1024];
public:
    pollVar();
    ~pollVar();
    void setTargets();
    void setResVars(question *q, short ansIdx);
    void setResult(bool match, const char *ans, const char *value);
    void setPrefix(const char *prefix);
    void setQuest(question *q, const char *uid, bool useBranch);
    void setPoll(poll *p, const char *uid);
    const char *fmt(const char *f, ...);
    void clearAll();
};

class pollAPI {
    poll *curPoll;
    struct pollrec prec;
    int pad1C0;
    void *list;
    typedef std::map<mapcomp, char*, std::less<mapcomp> >::iterator map_it;
    map_it clsPos;
    map_it crePos;
    short ansNum;
    short pad1E2;
    long statAbs;
    struct ansrec arec;
public:
    pollAPI();
    ~pollAPI();
    bool pollExists(const char *name);
    bool submitAnswer(const char *pname);
    bool updateStat(struct statrec srec, poll *p);
    struct pollrec *getDefaultPollrec();
    poll *getPoll(const char *name);
    poll *getFirstPoll(const char *pfx);
    poll *getNextPoll(const char *pfx);
    poll *getLastPoll(const char *pfx);
    poll *getPrevPoll(const char *pfx);
    void setUserFlag(bool on, const char *uid);
    bool getUserFlags(long *flags, const char *uid);
    bool hasFlag1(const char *uid);
    bool hasFlag2(const char *uid);
    void closePoll();
    void clearStats();
    const char*atOrAfterDate(bool byCreated, unsigned short date);
    const char*findByDate(const char*name, bool byCreated, unsigned short date);
    const char*firstByDate(bool byCreated);
    const char*lastByDate(bool byCreated);
    void *statList();
    void pushStatAbs(long abs);
    void pushFrontStatAbs(long abs);
    void loadPolls();
    static void onPollModified(struct pollrec rec);
};

class pollAgent : public acthAgent {
    pollMsg *msg;
    pollAPI *api;
public:
    pollAgent();
    virtual ~pollAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);
};

extern const char defaultAnchor[];

class pollSynthesis : public acthSynthesis {
protected:
    char onerror[1024];
    char onsuccess[1024];
    acthUserID *user;
    dnfHandler *handler;
    pollAPI *api;
    pollVar *var;
    poll *curPoll;
    question *curQuest;
    char paramBuf[16384];
    bool doneInit;
    bool useFrames;
    timeSlice timer;
    int paramIdx;
    short state;
    string errMsg;
    short errQid;
    bool hasErr;
public:
    pollSynthesis(acthSession *s);
    virtual ~pollSynthesis();
    virtual const char *templateDir();
    virtual int proceed();
    virtual int step();

    int initSession();
    int checkUser();
    void loadRedirects();
    int processHandler();
    bool canAccess();
    void createHandler(bool isError, dnfMap *dmap);
    void setError(int msgnum, const char *arg1, const char *arg2, short qid);
    void applyErrorTvbs();
    int setupHandler(bool isError, dnfMap *errMap, dnfMap *okMap);
};

class dlSynthesis : public pollSynthesis {
public:
    dlSynthesis(acthSession *s);
    virtual ~dlSynthesis();
    virtual const char *templateDir();
    virtual int proceed();
};

class fileSynthesis : public pollSynthesis {
public:
    fileSynthesis(acthSession *s);
    virtual ~fileSynthesis();
    virtual int proceed();
};

class listSynthesis : public pollSynthesis {
    int listFlags;
    int curIndex;
    int pad4850;
    char startName[PNAMSIZ];
    int listLimit;
    int listCount;
    int listOffset;
    unsigned short startDate;
    long lastDate;
    bool more;
    short position;
    char lastName[PNAMSIZ];
    bool prev;
    bool next;
    string order;
    string filter;
    void setStart(char *s);
public:
    listSynthesis(acthSession *s);
    virtual ~listSynthesis();
    virtual const char *templateDir();
    virtual int proceed();
    virtual int step();
};

class takeSynthesis : public pollSynthesis {
protected:
    string lookupStr;
    short qnum;
    string pollNameStr;
    string ansStr;
    short qtype;
    bool isSubmit;
    bool isDone;
    const char *curQid;
    bool hasError;
    short stepState;
    const char *extra;
public:
    takeSynthesis(acthSession *s);
    virtual ~takeSynthesis();
    virtual const char *templateDir();
    virtual int proceed();
    virtual int step();
    void initQtypeMaps();
    void readPrefix();
    bool checkLookupParam();
    bool checkQnumParam();
    bool hasNext();
    void saveAnswer(const string &answer);
    int submitAnswers();
    void setVars();
    dnfMap *questionMap();
    dnfMap *lookupMap(dnfMap *mp);
    dnfMap *prefixMap(dnfMap *mp);
    bool loadPoll();
    bool parseAnswer(const char *value);
};

class lookSynthesis : public takeSynthesis {
    char *lookupUser;
public:
    lookSynthesis(acthSession *s);
    virtual ~lookSynthesis();
    virtual const char *templateDir();
    virtual int proceed();
    bool checkPollParam();
    bool checkLookupParam();
};

class resSynthesis : public pollSynthesis {
    string resAns;
    bool isDone;
    long qnum;
    short nextq;
    bool moreAns;
    short ansIdx;
public:
    resSynthesis(acthSession *s);
    virtual ~resSynthesis();
    virtual const char *templateDir();
    virtual int proceed();
    virtual int step();
    bool checkQnumParam();
    bool checkPollParam();
    void setVars();
};

extern pollAgent *agent;
extern void (*origPollModified)(struct pollrec);
void shutdown_galpnqah(void);

#endif /* GALPNQAH_INT_H */
