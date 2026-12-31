/* galpmah_int.h - Internal structs, globals, and private prototypes for GALPMAH. */
#ifndef GALPMAH_INT_H
#define GALPMAH_INT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "wgserver.h"
#include "galgsbl.h"
#include "galpnq.h"
#include "galacth.h"
#include <cstring.h>
#include "enctvb.h"
#include "galpmah.h"

#define mapcomp mapCompare
#define pmanAgent pManAgent
#define pmanSyn pManSynthesis
#define resetSyn resetSynthesis
#define listQuesSyn listQuesSynthesis
#define editQuesSyn editQuesSynthesis
#define delQuesSyn delQuesSynthesis
#define editPollSyn editPollSynthesis
#define delPollSyn delPollSynthesis
#define pollMsg pManMsg
#define pollApi pollAPI

class mapcomp {
public:
    char name[26];
    short num;

    mapcomp(const char *s, short n);
    ~mapcomp();
    short getNum();
    unsigned char operator>(const mapcomp &rhs) const;
};

class pollMsg {
public:
    static unsigned char inited;
    static char *hpmanKey;
    static char *noqfound;
    static int timslc;
    static HMCVFILE mcv;

    pollMsg();
    ~pollMsg();
};

unsigned char checkCharRange(char minc, char maxc, const char *s);
struct usracc *getUserAcct(const char *uid);

class timeSlice {
public:
    unsigned long sliceTicks;
    unsigned long overTicks;
    unsigned long startTick;

    timeSlice();
    timeSlice(unsigned long ms);
    void set(unsigned long ms);
    unsigned char start();
    unsigned char check();
    void reset();
};

class question {
public:
    struct akey akey;       /* 000 */
    struct ansrec ans;      /* 03A */
    struct qkey qkey;       /* 45C */
    struct questrec rec;    /* 478 */
    struct talrec tal;      /* 10AC */
    short pad1D46;          /* 1D46 */

    question();
    question(const char *pname);
    question(const char *pname, short qnum);
    ~question();
    void init();
    void setKey(const char *pname, short qnum);
    unsigned char create();
    unsigned char load();
    unsigned char del();
    unsigned char save();
    short getUafld();
    const char *getAstg(short idx);
    short getAbnm(short idx);
    short getFlags();
    long getHi();
    long getLo();
    short getQnext();
    short getMaxsel();
    short getQnum();
    const char *getPname();
    short getQprev();
    short getQtype();
    const char *getQtext();
    void setUafld(short u);
    void setAstg(short idx, const char *s);
    void setAbnm(short idx, short n);
    void setFlags(short f);
    void setHi(long h);
    void setLo(long l);
    void setQnext(short n);
    void setMaxsel(short m);
    void setQnum(short n);
    void setPname(const char *s);
    void setQprev(short n);
    void setQtype(short t);
    void setQtext(const char *s);
    char *getAnswer(const char *uid);
    int checkChoice(short idx);
    unsigned char isChoiceSelected(short idx, const char *uid);
    short getSelectedAbnm(const char *uid);
    unsigned char isMcSelected(short idx, const char *uid);
    unsigned char isYnTfSelected(unsigned char yes, const char *uid);
    void copyQuestrec(struct questrec q);
    void copyFrom(const question &other);
    unsigned char saveAnswer(const char *uid, const char *ans);
    void updateAnswer(const char *uid, const char *ans);
    void insertAnswer(const char *uid, const char *ans);
    void decTally();
    void incTally(const char *ans);
    void updateUserAcct(const char *uid, short uafld, const char *ans);
    unsigned char checkPassword(const char *ans);
    unsigned char checkName(const char *uid, const char *ans);
    unsigned char checkAddr(const char *uid, const char *ans);
    void appendAscii(const char *uid, const char *ans);
    void clearChoices();
};

class poll {
public:
    void *qmap;             /* 0000 */
    struct statrec stat;    /* 0004 */
    struct pollrec rec;     /* 003C */
    struct talrec tal;      /* 01F8 */
    long tallySum;          /* 0E94 */
    long resvE98;           /* 0E98 */
    int tallyCount;         /* 0E9C */
    unsigned short moddat;  /* 0EA0 */
    unsigned short modtim;  /* 0EA2 */
    struct timrec tim;      /* 0EA4 */
    char *pctResult;        /* 0EC4 */
    char buf[1024];         /* 0EC8 */
    short curq;             /* 12C8 */
    char pctBuf[6];         /* 12CA */

    poll();
    poll(const char *pname);
    ~poll();
    void init();
    unsigned char create();
    void setDeleted();
    unsigned char load();
    unsigned char save();
    short getPdata();
    short getPreans();
    unsigned short getCldat();
    unsigned short getCredat();
    const char *getDesc();
    const char *getGrantcls();
    long getGrantcrd();
    const char *getGrantfil();
    const char *getGrantfileName();
    string getGrantfileUrl();
    const char *getGrantkey();
    const char *getLgkey();
    const char *getLkupkey();
    const char *getName();
    short getPtype();
    unsigned char hasQuestion(short qnum);
    unsigned char getNextQnum(short *qnum);
    unsigned char isClosed();
    question *getQuestion(short qnum);
    void clearQuestions();
    const char *getRskey();
    short getPprior();
    const char *getAckey();
    short getFlags();
    short getAcatt();
    unsigned char isSaveBranch();
    void setPreans(short v);
    void setPdata(short v);
    void setCldat(unsigned short v);
    void setCredat(unsigned short v);
    void setDesc(const char *s);
    void setGrantcls(const char *s);
    void setGrantcrd(long v);
    void setGrantfil(const char *s);
    void setGrantkey(const char *s);
    void setLgkey(const char *s);
    void setLkupkey(const char *s);
    void setName(const char *s);
    void setRskey(const char *s);
    void setAckey(const char *s);
    void setPtype(short v);
    void setPprior(short v);
    void setFlags(short v);
    void setSaveBranch(unsigned char b);
    void setAcatt(short v);
    unsigned char hasUserAnswered(const char *uid);
    void recordUserStat(const char *uid);
    short getTallyCount(short qnum, short choice);
    char *getTallyPct(short qnum, short choice);
    unsigned char prevTallyQues(short startQ, short *outQ);
    unsigned char nextTallyQues(short startQ, short *outQ);
    unsigned char isQuestionAnswered(const char *uid);
    unsigned char isTallyQuestion(short qnum);
    unsigned char prevResultsQues(const char *uid, short startQ, short *outQ);
    unsigned char nextResultsQues(const char *uid, short startQ, short *outQ);
    unsigned char hasUserResults(const char *uid, short qnum);
    short getTallySum(short qnum);
    struct pollrec getPollrec();
    void copyPollrec(struct pollrec r);
    unsigned char checkModified();
    char *formatPct(long num, long den);
    void grantKey(const char *uid);
    void grantClass(const char *uid);
    void grantCredits(const char *uid);
};

class pManVar {
public:
    int dummy;
    char buf[1024];

    pManVar();
    ~pManVar();
    void init();
    void setPoll(poll *p);
    void setQuestion(question *q);
    void setQuestionList(question *q);
    char *setError(const char *fmt, ...);
};

extern htmlTvb PMAN_ERR_MESSAGE;
extern tvbString PMAN_ISCREATE;
extern tvbString PMAN_QEDIT_ISCREATE;
extern tvbString PMAN_NEXT_DISP;
extern tvbString PMAN_PREV_DISP;
extern tvbString PMAN_NUM;
extern tvbString PMAN_NUM_DISPLAY;

class pollApi;
#ifdef USE_POLL_API
#include <map.h>
#include <deque.h>
using namespace std;
typedef std::deque<char*> nameDeque_t;
typedef std::map<mapcomp,char*,std::greater<mapcomp> > pollMap_t;
class pollApi {
public:
    poll *curPoll;          /* 0000 */
    struct pollrec rec;     /* 0004 */
    int pad1C0;             /* 01C0 */
    nameDeque_t *pollNames;        /* 01C4 */
    pollMap_t::iterator it0;  /* 01C8 */
    pollMap_t::iterator it1;  /* 01D4 */
    short delQnum;          /* 01E0 */
    long delAbs;            /* 01E4 */
    struct akey delAkey;    /* 01E8 */
    char pad222[0x60C - 0x222];

    pollApi();
    ~pollApi();
    unsigned char pollExists(const char *pname);
    unsigned char resetPoll(const char *pname);
    unsigned char deletePoll(struct statrec st, poll *p);
    struct pollrec *getFirstPollrec();
    poll *findPoll(const char *pname);
    poll *findPollByKey(short keynum, const char *keyval);
    poll *findPollByLkupKey(const char *keyval);
    poll *findPollByAckey(const char *keyval);
    poll *findPollByRskey(const char *keyval);
    void setGenFlag(unsigned char b, const char *uid);
    unsigned char getGenFlags(long *flags, const char *uid);
    unsigned char hasGenFlag1(const char *uid);
    unsigned char hasGenFlag2(const char *uid);
    void clearCurPoll();
    void pushBackName(char *nm);
    void pushFrontName(char *nm);
    void *getPollNames();
    char *findNextName(const char *pname, unsigned char byOrder, short num);
    char *findPrevName(const char *pname, unsigned char byOrder, short num);
    char *getFirstNameByNum(unsigned char byOrder, short num);
    char *getNameByKey(const char *pname, unsigned char byOrder, short num);
    char *getFirstName(unsigned char byOrder);
    char *getLastName(unsigned char byOrder);
    void clearPollNames();
    void loadMaps();
    void insertPoll(struct pollrec r);
};

#endif

class pmanSyn : public acthSynthesis {
public:
    acthUserID *user;       /* 10 */
    dnfHandler *handler;    /* 14 */
    pManVar *vars;          /* 18 */
    pollApi *api;           /* 1C */
    poll *curPoll;          /* 20 */
    question *curQues;      /* 24 */
    char buf[0x4000];       /* 28 */
    timeSlice slice;        /* 4028 */
    int resv4034;           /* 4034 */
    short state;            /* 4038 */
    string errMsg;          /* 403A */
    unsigned char hasErr;   /* 403E */

    pmanSyn(acthSession *s);
    virtual ~pmanSyn();
    virtual int proceed();
    virtual int handlerStep();

    int checkDir();
    int authCheck();
    bool isSuper();
    unsigned char hasAccess();
    void setError(int msgnum, const char *arg1, const char *arg2);
    void setErrVar();
};

class delPollSyn : public pmanSyn {
public:
    delPollSyn(acthSession *s);
    virtual ~delPollSyn();
    virtual int proceed();
};

class editPollSyn : public pmanSyn {
public:
    unsigned char isCreate;

    editPollSyn(acthSession *s);
    virtual ~editPollSyn();
    virtual int proceed();

    unsigned char checkStr(const char *str, const char *field, int maxLen);
    unsigned char checkPollname();
    unsigned char checkDesc();
    unsigned char checkPtype();
    unsigned char checkLogproc();
    unsigned char checkDatastor();
    unsigned char checkSavebranch();
    unsigned char checkAnstype();
    unsigned char checkDefcls();
    unsigned char checkCldate();
    unsigned char checkLookupkey();
    unsigned char checkResultskey();
    unsigned char checkLogonkey();
    unsigned char checkAccesskey();
    unsigned char checkAccessatt();
    unsigned char checkSuper();
    unsigned char checkGrantkey();
    unsigned char checkGrantcls();
    unsigned char checkGrantcred();
    unsigned char checkGrantfile();
    unsigned char savePoll();
};

class delQuesSyn : public pmanSyn {
public:
    delQuesSyn(acthSession *s);
    virtual ~delQuesSyn();
    virtual int proceed();

    unsigned char checkPoll();
    unsigned char checkQues();
};

class editQuesSyn : public pmanSyn {
public:
    unsigned char isCreate;

    editQuesSyn(acthSession *s);
    virtual ~editQuesSyn();
    virtual int proceed();

    unsigned char saveQues();
    void setMap(dnfMap &m);
    unsigned char checkPoll();
    unsigned char checkNumber();
    unsigned char checkQtype();
    unsigned char checkUafld();
    unsigned char checkNext();
    unsigned char checkPrev();
    unsigned char checkXmtdata();
    unsigned char checkBranch();
    unsigned char checkDefcls();
    unsigned char checkChoices();
    unsigned char checkQtext();
    unsigned char checkAnsStrings();
    unsigned char checkBranches();
};

class listQuesSyn : public pmanSyn {
public:
    unsigned char hasRow;
    unsigned char tableDone;

    listQuesSyn(acthSession *s);
    virtual ~listQuesSyn();
    virtual int proceed();
    virtual int handlerStep();
};

class resetSyn : public pmanSyn {
public:
    resetSyn(acthSession *s);
    virtual ~resetSyn();
    virtual int proceed();
};

class pmanAgent : public acthAgent {
public:
    pollMsg msg;

    pmanAgent();
    virtual ~pmanAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);
};

extern "C" void pmanShutdown(void);

#endif /* GALPMAH_INT_H */
