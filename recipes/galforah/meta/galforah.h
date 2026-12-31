/* galforah.h - Public exported API and structure declarations for GALFORAH. */
#ifndef GALFORAH_H
#define GALFORAH_H

#include "galmsgah.h"
#undef LSTCHG
#undef CHGFWD
#include "galmsg.h"
#include "galgsbl.h"
extern "C" void *setquoter(void *fn);
extern "C" void *setccadder(void *fn);
extern "C" const char *mkdosn(const char *s);
#include "forutil.h"
#include "httpup.h"
#include <deque.h>
using namespace std;

void __galforah();
void appendPath(char *dst, const char *part, int maxLen);
extern unsigned long timeSliceMs;

/*--------------------------------------------------------------------------*/
/* Exported / global gmeTvb instances for galforah                          */
/*--------------------------------------------------------------------------*/
extern gmeTvb tForList;
extern gmeTvb tFdefDesc;
extern gmeTvb tThreadList;
extern gmeTvb tBodyText;
extern gmeTvb tMessageList;
extern gmeTvb tGroupList;
extern gmeTvb tCycle;
extern gmeTvb tZip;
extern gmeTvb tTmpId;
extern gmeTvb tHeaders;
extern gmeTvb tFlstCount;
extern gmeTvb tFlstOrder;
extern gmeTvb tFlstLow;
extern gmeTvb tFlstMoreLow;
extern gmeTvb tFlstHigh;
extern gmeTvb tFlstMoreHigh;
extern gmeTvb tFlstByGroup;
extern gmeTvb tMlstLastForId;
extern gmeTvb tMlstThrName;
extern gmeTvb tMlstThrId;
extern gmeTvb tTlstNumMsg;
extern gmeTvb tMsgByQuicks;
extern gmeTvb tMsgByThread;
extern gmeTvb tFprefUseFrames;
extern gmeTvb tQsOnlyAtt;
extern gmeTvb tQsOnlyNew;
extern gmeTvb tQsOnlyToMe;
extern gmeTvb tQsOnlyFrMe;
extern gmeTvb tQsKeywords;
extern gmeTvb tQsMsgId;
extern gmeTvb tGrpPath;
extern gmeTvb tGrpPathU;
extern gmeTvb tGrpParent;
extern gmeTvb tGrpParentU;
extern gmeTvb tGrpName;
extern gmeTvb tGrpNameU;
extern gmeTvb tGrpTopic;
extern gmeTvb tGrpNumForums;

/*--------------------------------------------------------------------------*/
/* treePictures                                                             */
/*--------------------------------------------------------------------------*/
class treePictures {
public:
    char *mt;           /* 00 */
    char *forp;         /* 04 */
    char *blank;        /* 08 */
    char *trunk;        /* 0C */
    char *brnch;        /* 10 */
    char *brncl;        /* 14 */
    char *brncx;        /* 18 */
    char *leaf;         /* 1C */
    char *leafl;        /* 20 */
    char *leafx;        /* 24 */
    char *mtAlt;        /* 28 */
    char *foAlt;        /* 2C */
    char *bkAlt;        /* 30 */
    char *trAlt;        /* 34 */
    char *brAlt;        /* 38 */
    char *blAlt;        /* 3C */
    char *bxAlt;        /* 40 */
    char *leAlt;        /* 44 */
    char *llAlt;        /* 48 */
    char *lxAlt;        /* 4C */

    treePictures();
    ~treePictures();
    void renderMt(ostream &os);
    void renderFor(ostream &os);
    void renderBlank(ostream &os);
    void renderTrunk(ostream &os);
    void renderBrnch(ostream &os);
    void renderBrncl(ostream &os);
    void renderBrncx(ostream &os);
    void renderLeaf(ostream &os);
    void renderLeafl(ostream &os);
    void renderLeafx(ostream &os);
    void renderImg(ostream &os, int msgnum, const char *img, const char *alt);
};

/*--------------------------------------------------------------------------*/
/* acthUserXrf                                                              */
/*--------------------------------------------------------------------------*/
class acthUserXrf {
public:
    int count;              /* 00 */
    int maxCount;           /* 04 */
    long absPos;            /* 08 */
    char prefix[16];        /* 0C */
    char *curName;          /* 1C */
    char prevRec[0x2E];     /* 20 */
    char curRec[0x2E];      /* 4E */
    unsigned char needMove; /* 7C */

    acthUserXrf(const char *pfx, int maxCnt);
    short queryCount();
    long getAbsPos();
    long setAbsPos(long pos);
    const char *first();
    const char *next();
};

/*--------------------------------------------------------------------------*/
/* forAgent                                                                 */
/*--------------------------------------------------------------------------*/
class forAgent : public acthAgent {
public:
    char *hForKeyStr;       /* 10 */
    unsigned char useHtml;  /* 14 */
    unsigned char useJava;  /* 15 */
    int prfTyp;             /* 18 */
    unsigned char prfFrm;   /* 1C */
    int dftLstC;            /* 20 */
    int dftFLstC;           /* 24 */
    int maxLstC;            /* 28 */
    int maxFLstC;           /* 2C */
    int csMaxCC;            /* 30 */

    forAgent();
    virtual ~forAgent();
    virtual short claim(acthSession *sess);
    virtual acthSynthesis *synthesize(acthSession *sess);

    void init();
};

/*--------------------------------------------------------------------------*/
/* forSynthesis (base class for forum syntheses)                            */
/*--------------------------------------------------------------------------*/
class forSynthesis : public acthSynthesis {
public:
    char gmerq[0x600];      /* 0010 */
    char *msgText;          /* 0610 */
    char *msgBuf;           /* 0614 */
    char workBuf[0x400];    /* 0618 */
    char dlTag[0x120];
    struct message storedMessage;
    struct message *currentMessage;
    struct message scanSpace;
    char scanText[0x512c];
    void *msgPtr;           /* 61A8 */
    long pad61AC;
    long *scanOffset;
    struct qscfg *qs;       /* 61B4 */
    dnfHandler *dnf;        /* 61B8 */
    acthUserID *user;       /* 61BC */
    treePictures *tree;     /* 61C0 */
    int pad61C4;            /* 61C4 */
    long startMsgId;        /* 61C8 */
    long forumId;           /* 61CC */
    char pad61D0[0x34];     /* 61D0 */
    long overrideStartMsgId; /* 6204 */
    unsigned char cycleDone;
    char pad6208[4];
    unsigned char dlActive; /* 620D */
    unsigned char pad620E[2]; /* 620E */
    unsigned long ulTick;   /* 6210 */
    unsigned long sentBytes;        /* 6214 */
    httpUpload *up;         /* 6218 */
    unsigned char noTrail;  /* 621C */
    unsigned char pad621D;  /* 621D */
    short pad621E;          /* 621E */
    GMEUSERHANDLE gmeUser;  /* 6220 */

    forSynthesis(acthSession *s);
    virtual ~forSynthesis();
    virtual int proceed();
    virtual void abort();

    void enterUser();
    void leaveUser();
    int doGet();
    int doPost();
    int readMessage(unsigned short fid, long msgid);
    int modifyMessage();
    void outputError(int rc);
    const char *msgCrTime();
    const char *msgCrDate();
    void insertText(char *dst, const char *text, int pos, int size);
    void showForumList();
};

/*--------------------------------------------------------------------------*/
/* forumCommon                                                              */
/*--------------------------------------------------------------------------*/
class forumCommon : public forSynthesis {
public:
    unsigned char useFrames;    /* 6224 */
    unsigned char paramsParsed;      /* 6225 */
    int direction;              /* 6228 */
    int count;                  /* 622C */
    unsigned char onlyNew;      /* 6230 */
    unsigned char hasThread;    /* 6231 */
    unsigned char tsDone;       /* 6232 */
    hrtimer timer;              /* 6234 */
    long lowVal;                /* 6240 */
    long hiVal;                 /* 6244 */
    unsigned char hasStart;     /* 6248 */
    int minUrlArgc;             /* 624C */
    long webPrefs;              /* 6250 */
    char *onSuccess;            /* 6254 */
    char *onError;              /* 6258 */
    char curDefName[0x10];      /* 625C */
    char pad626C[16];
    unsigned char inclusive;
    char pad627D[3];
    struct usracc cachedUser;

    forumCommon(acthSession *s);
    virtual ~forumCommon();
    virtual int proceed();
    virtual void parseParams();
    virtual short doIt();
    virtual int setupDnf(long a, long b, dnfMap *mp);
    virtual void setupVars(long a, long b);
    virtual void handleError(int err, int type);

    unsigned char tsBegin();
    unsigned char tsCheck(int running);
    void clearForumVars();
    void setGroupVars(unsigned short gid, const char *path);
    void clearGroupVars();
    void saveDefaultWebPrefs();
    void selectUser();
    void loadQS();
    void setPrefVars();
    int defaultDirection();
    int checkOnSuccess();
    int checkOnError(const char *base);
};

/*--------------------------------------------------------------------------*/
/* errSynthesis                                                             */
/*--------------------------------------------------------------------------*/
class errSynthesis : public acthSynthesis {
public:
    errSynthesis(acthSession *s) : acthSynthesis(s) {}
    virtual int proceed();
};

/*--------------------------------------------------------------------------*/
/* forInitialSynthesis                                                      */
/*--------------------------------------------------------------------------*/
class forInitialSynthesis : public forumCommon {
public:
    unsigned char useHtml;      /* 63B0 */
    signed char useFramesFlag;/* 63B1 */

    forInitialSynthesis(acthSession *s) : forumCommon(s) {}
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);
    void setFlags();
};

/*--------------------------------------------------------------------------*/
/* forFileSynthesis                                                         */
/*--------------------------------------------------------------------------*/
class forFileSynthesis : public forumCommon {
public:
    forFileSynthesis(acthSession *s) : forumCommon(s) {}
    virtual int proceed();
    virtual void setupVars(long a, long b);
};

/*--------------------------------------------------------------------------*/
/* forUpdateQSSynthesis                                                     */
/*--------------------------------------------------------------------------*/
class forUpdateQSSynthesis : public forumCommon {
public:
    short onlyAttach;           /* 63B0 */
    short onlyFrom;             /* 63B2 */
    short onlyTo;               /* 63B4 */
    short onlyNewFlag;          /* 63B6 */
    char *keywords;             /* 63B8 */

    forUpdateQSSynthesis(acthSession *s) : forumCommon(s), keywords(NULL) {}
    virtual ~forUpdateQSSynthesis() { if (keywords) delete[] keywords; }
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);
    void applySettings();
    short getOverrideBool(const char *name);
};

/*--------------------------------------------------------------------------*/
/* forPrefSynthesis                                                         */
/*--------------------------------------------------------------------------*/
class forPrefSynthesis : public forumCommon {
public:
    short typeVal;              /* 63B0 */
    short reflow;               /* 63B2 */
    short onlyTo;               /* 63B4 */
    short forumTo;              /* 63B6 */
    short quote;                /* 63B8 */
    short curForumId;           /* 63BA */

    forPrefSynthesis(acthSession *s) : forumCommon(s), curForumId(0) {}
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);
    void applyPrefs();
    short getOverrideBool(const char *name);
};

/*--------------------------------------------------------------------------*/
/* forQSGetSettingsSynthesis                                                */
/*--------------------------------------------------------------------------*/
class forQSGetSettingsSynthesis : public forumCommon {
public:
    forQSGetSettingsSynthesis(acthSession *s) : forumCommon(s) {}
    virtual int proceed();
    virtual void setupVars(long a, long b);
    void setQSVars();
    void clearQSVars();
};

/*--------------------------------------------------------------------------*/
/* forQSChangeForumSynthesis                                                */
/*--------------------------------------------------------------------------*/
class forQSChangeForumSynthesis : public forumCommon {
public:
    int operation;              /* 63B0 */

    forQSChangeForumSynthesis(acthSession *s) : forumCommon(s), operation(1) {}
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);
    unsigned char applyChange();
};

/*--------------------------------------------------------------------------*/
/* tsState & sendCommon                                                     */
/*--------------------------------------------------------------------------*/
struct tsState {
    long result;                /* 00 */
    string errMsg;              /* 04 */
    hrtimer timer;              /* 08 */
    unsigned char tsDone;       /* 14 */

    tsState() : result(0), timer(timeSliceMs), tsDone(0) {}
    unsigned char begin();
    unsigned char expired(int running);
    void setError(int type, const char *extra);
};

class sendCommon : public forumCommon {
public:
    int pad63B0;                /* 63B0 */
    dnfHandler *subDnf;         /* 63B4 */
    tsState *ts;                /* 63B8 */
    struct qscfg *sendQs;       /* 63BC */
    long sendWebPrefs;          /* 63C0 */
    long sendMsgId;             /* 63C4 */
    short state;                /* 63C8 */
    char onErrorBuf[0x400];     /* 63CA */
    char onSuccessBuf[0x400];   /* 67CA */
    unsigned char moreLow;      /* 6BCA */
    unsigned char moreHi;       /* 6BCB */
    char pad6BCC[12];           /* 6BCC */
    string headers;             /* 6BD8 */
    int orgDeleteIdx;           /* 6BDC */
    struct message *fwdMsg;     /* 6BE0 */
    char *comment;              /* 6BE4 */
    unsigned long flags1;       /* 6BE8 */
    unsigned long flags2;       /* 6BEC */
    unsigned short toForum;     /* 6BF0 */
    short pad6BF2;              /* 6BF2 */
    long replyMsgId;            /* 6BF4 */
    unsigned short sendForum;   /* 6BF8 */
    string sendForumName;       /* 6BFA */
    string origFrom;            /* 6BFE */
    string origTopic;           /* 6C02 */
    string origCC;              /* 6C06 */
    string body;                /* 6C0A */
    string quotedBody;          /* 6C0E */
    string ulName;              /* 6C12 */
    char pad6C16[6];            /* 6C16 */
    istream *upStream;          /* 6C1C */
    ofstream *upOfs;            /* 6C20 */
    char pad6C24[4];            /* 6C24 */
    string ulDestName;          /* 6C28 */
    long writeTmpId;            /* 6C2C */
    unsigned long flags3;       /* 6C30 */
    char *onSuccessPtr;         /* 6C34 */
    char *onErrorPtr;           /* 6C38 */
    char pad6C3C[0x124];        /* 6C3C */

    sendCommon(acthSession *s);
    virtual ~sendCommon();
    virtual int proceed();

    int enter();
    unsigned char bodyWrap();
    void saveWebPrefs();
    short runSubDnf();
    short runBodyDnf();
    short runHeaderDnf();
    void parseIdOrForum();
    void parseSuccessError();
    void setSendUserFlag(long bit, unsigned char on);
    void setTemplateTvb();
    void setResultTvbs();
    void setErrorTvbs();
    int delCurrentMsg();
    unsigned long clampMsgId(unsigned long id);
    void setForumTvbs();
    void selectOnSuccessError();
    int finishDnf(dnfMap *succMap, dnfMap *errMap, const char *base, const char *sub);
};

/*--------------------------------------------------------------------------*/
/* downloadSynthesis, deleteSynthesis, exemptSynthesis, approveSynthesis,   */
/* qsforumsSynthesis                                                        */
/*--------------------------------------------------------------------------*/
class downloadSynthesis : public sendCommon {
public:
    downloadSynthesis(acthSession *s) : sendCommon(s) {}
    virtual int proceed();
    virtual void abort();
};

class deleteSynthesis : public sendCommon {
public:
    int paramIdx;               /* 6D60 */

    deleteSynthesis(acthSession *s) : sendCommon(s), paramIdx(0) {}
    virtual int proceed();
};

class exemptSynthesis : public sendCommon {
public:
    int paramIdx;               /* 6D60 */

    exemptSynthesis(acthSession *s) : sendCommon(s), paramIdx(0) {}
    virtual int proceed();
};

class approveSynthesis : public sendCommon {
public:
    int paramIdx;               /* 6D60 */

    approveSynthesis(acthSession *s) : sendCommon(s), paramIdx(0) {}
    virtual int proceed();
};

class qsforumsSynthesis : public sendCommon {
public:
    int paramIdx;               /* 6D60 */

    qsforumsSynthesis(acthSession *s) : sendCommon(s), paramIdx(0) {}
    virtual int proceed();
};

class writeSynthesis : public sendCommon {
public:
    writeSynthesis(acthSession *s) : sendCommon(s) {}
    virtual int proceed();
};

class forwardSynthesis : public sendCommon {
public:
    unsigned char orgDeleteFlag;/* 6D60 */

    forwardSynthesis(acthSession *s) : sendCommon(s), orgDeleteFlag(0) {}
    virtual int proceed();
};

class sendSynthesis : public sendCommon {
public:
    sendSynthesis(acthSession *s) : sendCommon(s) {}
    virtual int proceed();

    short getNextBodyState();
    void cleanupUpload();
    void showInProgress();
    void appendCCAddresses();
    short parseAllParams();
    short streamUploadChunk();
    void finishUploadChunk();
    short saveUploadedFile();
};

/*--------------------------------------------------------------------------*/
/* forViewForumSynthesis                                                    */
/*--------------------------------------------------------------------------*/
class forViewForumSynthesis : public forumCommon {
public:
    char descBuf[0x3D5A];       /* 63B0 */
    unsigned char showDesc;     /* A10A */

    forViewForumSynthesis(acthSession *s) : forumCommon(s), showDesc(0) {}
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);
    void setForumVars();
};

/*--------------------------------------------------------------------------*/
/* synGrpList                                                               */
/*--------------------------------------------------------------------------*/
#pragma pack(push, 1)
struct grpNode {
    unsigned short flags;       /* 00 */
    unsigned short grpId;       /* 02 */
    char name[16];              /* 04 */
};
#pragma pack(pop)

class synGrpList : public forumCommon {
public:
    ostrstream *cycleOs;        /* 63B0 */
    int depth;                  /* 63B4 */
    int cyclePos;               /* 63B8 */
    int state;                  /* 63BC */
    unsigned char rowDone;      /* 63C0 */
    unsigned char pad63C1;      /* 63C1 */
    struct grpNode nodes[21];   /* 63C2 */
    char reqPath[0x140];        /* 6566 */
    char grpPath[0x140];        /* 66A6 */
    char grpParent[0x140];      /* 67E6 */
    char grpTopic[0x36];        /* 6926 */

    synGrpList(acthSession *s);
    virtual ~synGrpList();
    virtual int proceed();
    virtual void setupVars(long a, long b);

    unsigned char nextGroup();
    unsigned char pushDepth();
    void popDepth();
    void updatePaths();
    void setGroupVars();
    void clearGroupVars();
    char *buildPath(int maxDepth, char *dst, int dstSize);
    void renderRow();
    unsigned char isExpanded();
    void freeCycleOs();
};

/*--------------------------------------------------------------------------*/
/* forViewMessageSynthesis                                                  */
/*--------------------------------------------------------------------------*/
class forViewMessageSynthesis : public forumCommon {
public:
    long threadId;              /* 63B0 */
    short textType;
    signed char reflowFlag;
    unsigned char showText;
    unsigned char inited;
    unsigned char pad63B9;
    short scanMode;
    signed char moreHi;
    signed char moreLow;
    string formatName;
    string bodyStr;
    string plainText;
    short pad63CA;
    unsigned long formatState;
    long pad63D0;
    unsigned char isAppInfo;    /* 63D4 */

    forViewMessageSynthesis(acthSession *s);
    virtual ~forViewMessageSynthesis() {}
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);

    int readMsg();
    void setMsgVars();
    void setQScanMsgVars();
    unsigned char formatBody();
    void fmtUnformatted();
    unsigned char fmtNormal();
    unsigned char fmtReflow();
    void setAppInfo(unsigned char v) { isAppInfo = v; }
};

/*--------------------------------------------------------------------------*/
/* forListForumsSynthesis, forListMessagesSynthesis, forListThreadsSynthesis*/
/*--------------------------------------------------------------------------*/
class forListForumsSynthesis : public forumCommon {
public:
    std::deque<const char *> forums;       /* 63B0 */
    char curName[0x10];         /* 6400 */
    char lowName[0x10];         /* 6410 */
    char hiName[0x10];          /* 6420 */
    unsigned short grpId;       /* 6430 */
    unsigned char moreLow;      /* 6432 */
    unsigned char moreHi;       /* 6433 */
    unsigned char inited;       /* 6434 */
    unsigned char byGroup;      /* 6435 */
    short pad6436;              /* 6436 */

    forListForumsSynthesis(acthSession *s);
    virtual ~forListForumsSynthesis();
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);

    void initScan();
    short readForums();
    void clearDeque();
    void pushForum(const char *name);
    void setForumListVars();
    unsigned char popForum();
};

class forListMessagesSynthesis : public forumCommon {
public:
    unsigned char backwards;
    unsigned char firstRead;
    int nMsgs;
    std::deque<struct message *> msgs;
    char *startParam;
    long scanId;
    long lowMsgId;
    long hiMsgId;
    unsigned char inited;
    short scanMode;
    signed char moreHi;
    signed char moreLow;
    char topic[51];
    short scanResult;

    forListMessagesSynthesis(acthSession *s);
    virtual ~forListMessagesSynthesis();
    virtual int proceed();
    virtual void parseParams();
    virtual void setupVars(long a, long b);

    short readMessages();
    void clearDeque();
    void setMessageListVars();
    void readMore();
    void setRange();
    unsigned char popMsg();
    void pushMsg(struct message *m);
};

struct thrItem {
    struct message msg;
    unsigned short nReplies;
};

class forListThreadsSynthesis : public forumCommon {
public:
    std::deque<struct thrItem *> thrs;/* 63B0 */
    int curNumMsgs;             /* 6400 */
    unsigned char inited;       /* 6404 */
    char pad6405[3];            /* 6405 */
    int nThreads;               /* 6408 */
    int pad640C;                /* 640C */

    forListThreadsSynthesis(acthSession *s);
    virtual ~forListThreadsSynthesis();
    virtual int proceed();
    virtual void setupVars(long a, long b);

    void clearDeque();
    short readThreads();
    unsigned char popThread();
    void setThreadListVars();
    void pushThread(struct thrItem *item);
};

/*--------------------------------------------------------------------------*/
/* tmpUpload & tmpUploadMap                                                 */
/*--------------------------------------------------------------------------*/
class tmpUpload {
public:
    long tmpId;                 /* 0000 */
    char gmerq[0x600];          /* 0004 */
    char body[0x4000];          /* 0604 */
    char cc[0x400];             /* 4604 */
    char attTag[13];            /* 4A04 */
    char attPath[0x105];        /* 4A11 */
    char attName[0x105];        /* 4B16 */
    struct message msg;         /* 4C1C */
    short state;                /* 4EBC */
    short hasAttFlag;           /* 4EBE */
    short uploaded;             /* 4EC0 */
    short isReply;              /* 4EC2 */
    FILE *fp;                   /* 4EC4 */

    tmpUpload();
    tmpUpload(long id);
    tmpUpload(const tmpUpload &o);
    ~tmpUpload();
    tmpUpload &operator=(const tmpUpload &o);
    void init(long id);
    void copyFrom(const tmpUpload &o);
    void setAttName(const char *fn);
    int renameAtt(const char *fn);
    short openAtt();
    int writeAtt(const char *buf, int len);
    short closeAtt();
    short setSendData(short replyFlag, const void *req, const char *b, const char *c, const struct message *m);
    void removeAtt();
    short isReady();
    int send();
    short hasAtt();
    short closeFile();
    FILE *getFp();
};

short tmpUpExists(long id);
short tmpUpSetAttName(long id, const char *fn);
void tmpUpRemoveAtt(long id);
short tmpUpCloseAtt(long id);
int tmpUpRenameAtt(long id, const char *fn);
int tmpUpWriteAtt(long id, const char *buf, int len);
short tmpUpSetSendData(long id, short isReply, const void *req, const char *body, const char *cc, const struct message *msg);
short tmpUpIsReady(long id);
int tmpUpSend(long id);
FILE *tmpUpGetFp(long id);

#endif /* GALFORAH_H */
