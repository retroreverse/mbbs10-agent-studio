/* galemlah.h - Public exported API and structure declarations for GALEMLAH. */
#ifndef GALEMLAH_H
#define GALEMLAH_H

#include <cstring.h>
#include "wgserver.h"
#include "galacth.h"
#include "galme.h"
#include "galtext.h"
#include "galmsgah.h"
#include "galmsg.h"
#include "ahutil.h"
#include "httpup.h"

extern unsigned long gTimeSlice;
class javaHandler;

class ahTimerState {
public:
    int errCode;            /* 00 */
    string errMsg;          /* 04 */
    hrtTimer timer;         /* 08 */
    short doneFlag;         /* 14 */
    short htmlMode;         /* 16 */

    ahTimerState(short html)
        : errCode(1), errMsg(""), timer(), doneFlag(0), htmlMode(html) { timer.setInterval(gTimeSlice); }
    short beginSlice();
    short continueSlice(int ok);
    void setError(int code, const char *extra);
};

class ahSynthesisBase : public acthSynthesis {
public:
    acthUserID *user;       /* 0010 */
    short useFrames;        /* 0014 */
    short firstPass;        /* 0016 */
    dnfHandler *handler;    /* 0018 */
    ahTimerState *ts;       /* 001C */
    char work[0x600];       /* 0020 */
    char *bodyBuf;          /* 0620 */
    char *workBuf;          /* 0624 */
    char dlTag[0x411];      /* 0628 */
    char fwdTo[0x103];      /* 0A39 */
    struct message msg;     /* 0B3C */
    struct message *msgPtr; /* 0DDC */
    short dlStarted;        /* 0DE0 */
    unsigned long targetId; /* 0DE4 */
    short unkDE8;           /* 0DE8 */
    javaHandler *jHandler;  /* 0DEC */
    struct qscfg *qsCfg;    /* 0DF0 */
    long webPrefs;          /* 0DF4 */
    short unkDF8;           /* 0DF8 */
    GMEUSERHANDLE hUsr;     /* 0DFC */

    ahSynthesisBase(acthSession *s) : acthSynthesis(s), user(NULL), useFrames(0), firstPass(1), handler(NULL),
        dlStarted(0), targetId(0), unkDE8(0), jHandler(NULL), qsCfg(NULL), webPrefs(0), unkDF8(0) {
        ts=new ahTimerState(1);
        msgPtr=&msg;
        bodyBuf=new char[TXTLEN];
        workBuf=new char[TXTLEN];
    }
    virtual ~ahSynthesisBase();
    virtual int proceed();

    GMEUSERHANDLE openGmeUser();
    void initUserEnv();
    void cleanupUserEnv();
    void loadUserPrefs();
    int switchToJava();
    int runDnf();
};

class emailHtmlBase : public ahSynthesisBase {
public:
    long curMsgId;          /* 0E00 */
    short stepState;        /* 0E04 */
    char onErrorBuf[0x400]; /* 0E06 */
    char onSuccessBuf[0x400];/* 1206 */
    short isMoreLow;        /* 1606 */
    short isMoreHi;         /* 1608 */
    short isExt;            /* 160A */
    int (*readFn)(void *, struct message *, char *); /* 160C */
    int dir;                /* 1610 */
    string bodyStr;         /* 1614 */
    int paramIdx;           /* 1618 */
    struct message *savedMsg;/* 161C */
    char *commentPtr;       /* 1620 */
    long writeFlags;        /* 1624 */
    long submitMask;        /* 1628 */
    unsigned long orgForId; /* 162C */
    unsigned long orgMsgId; /* 1630 */
    unsigned long forumId;  /* 1634 */
    string forumName;       /* 1638 */
    string toStr;           /* 163C */
    string topicStr;        /* 1640 */
    string ccListStr;       /* 1644 */
    string textStr;         /* 1648 */
    string origTextStr;     /* 164C */
    string attNameStr;      /* 1650 */
    string unk1654;            /* 1654 */
    unsigned long tmpId;    /* 1658 */
    istream *attStream;     /* 165C */
    ofstream *attOutStream;  /* 1660 */
    int unk1664;            /* 1664 */
    string ulPathStr;       /* 1668 */
    unsigned long newTmpId; /* 166C */
    long viewFlags;         /* 1670 */
    char *onSuccessPtr;     /* 1674 */
    char *onErrorPtr;       /* 1678 */
    char unk167C[0x100];    /* 167C */

    long uploadCount,uploadSize,uploadRead,uploadLeft;
    const char *ccCur;
    int ccCnt;
    long ccStart;
    struct message *batchMessage;
    emailHtmlBase(acthSession *s) : ahSynthesisBase(s), stepState(0), isMoreLow(0), isMoreHi(0), isExt(0),
        savedMsg(NULL), commentPtr(NULL), writeFlags(0), submitMask(0), orgForId(0), orgMsgId(0), forumId(0),
        forumName(""), toStr(""), topicStr(""), ccListStr(""), textStr(""), origTextStr(""), attNameStr(""), unk1654(""),
        tmpId(0), attOutStream(NULL), unk1664(0), ulPathStr(""), newTmpId(GetTickCount()), viewFlags(0),
        onSuccessPtr(NULL), onErrorPtr(NULL), uploadCount(0), uploadSize(0), uploadRead(0), uploadLeft(0),
        ccCur(NULL), ccCnt(0), ccStart(0), batchMessage(NULL) {
        savedMsg=new message;
        commentPtr=new char[TXTLEN];
        memset(work,0,sizeof(work));
        inigmerq(work);
    }
    virtual ~emailHtmlBase();
    virtual int proceed();

    void initSendOkMsg();
    void initSendErrMsg();
    short reflowText();
    int processWriteDnf();
    int processViewDnf();
    short parseWriteParams();
    void setFieldError(const char *fld);
    void toggleWebPref(long mask, short on);
    void parseOutcomes();
    void setHeaderTvbs();
    void setHeaderOrErrorTvbs();
    void setErrorTvbs();
    unsigned long clampMsgId(unsigned long id);
    void setComposeTvbs();
    void parseOutcomeUrl();
    int redirectOrLoadMap(dnfMap *okMap, dnfMap *errMap, const char *pfx, const char *sfx);
    int validateForwardee(const char *fwdee);
};

class attHandler : public emailHtmlBase {
public:
    attHandler(acthSession *s) : emailHtmlBase(s) {}
    virtual ~attHandler();
    virtual int proceed();
    virtual void abort();
};

class deleteHandler : public emailHtmlBase {
public:
    int curParamIdx;        /* 179C */

    deleteHandler(acthSession *s) : emailHtmlBase(s), curParamIdx(0) {}
    virtual ~deleteHandler();
    virtual int proceed();
};

class fileHandler : public emailHtmlBase {
public:
    fileHandler(acthSession *s) : emailHtmlBase(s) {}
    virtual ~fileHandler();
    virtual int proceed();
};

class forwardHandler : public emailHtmlBase {
public:
    short isGlobal;         /* 179C */

    forwardHandler(acthSession *s) : emailHtmlBase(s), isGlobal(0) {}
    virtual ~forwardHandler();
    virtual int proceed();
};

#include <deque.h>
using namespace std;

class listHandler : public emailHtmlBase {
public:
    long listFlags;         /* 179C */
    unsigned long startId;  /* 17A0 */
    unsigned long count;    /* 17A4 */
    int listed;             /* 17A8 */
    std::deque<struct message *> *msgDeque; /* 17AC */
    int unk17B0;            /* 17B0 */
    short doneList;         /* 17B4 */
    short pad17B6;          /* 17B6 */
    unsigned long lowId;    /* 17B8 */
    unsigned long hiId;     /* 17BC */
    unsigned char haveRange;/* 17C0 */

    listHandler(acthSession *s) : emailHtmlBase(s), listFlags(0), startId(0), count(0), listed(0), msgDeque(NULL),
        unk17B0(0), doneList(0), lowId(0), hiId(0), haveRange(0) {
        msgDeque=new std::deque<struct message*>;
    }
    virtual ~listHandler();
    virtual int proceed();
    void clearMessages();
    int processListTable();
    int fetchAscBatch();
    int fetchListBatch();
    void setListTvbs();
};

class prefHandler : public emailHtmlBase {
public:
    prefHandler(acthSession *s) : emailHtmlBase(s) { stepState=1; }
    virtual ~prefHandler();
    virtual int proceed();
};

class viewHandler : public emailHtmlBase {
public:
    string hdrBuf;          /* 179C */

    viewHandler(acthSession *s) : emailHtmlBase(s) {}
    virtual ~viewHandler();
    virtual int proceed();
    int processExtDnf();
};

class sendHandler : public emailHtmlBase {
public:
    sendHandler(acthSession *s) : emailHtmlBase(s) { stepState=1; }
    virtual ~sendHandler();
    virtual int proceed();
    short nextStepAfterFormat();
    void detachAtt();
    void setSendError();
    void buildCCList();
    short setupMessage();
    short stepUploadChunk();
    void writeHtmlComment();
    short openMultipartUpload();
};

class writeHandler : public emailHtmlBase {
public:
    writeHandler(acthSession *s) : emailHtmlBase(s) {}
    virtual ~writeHandler();
    virtual int proceed();
};

class javaHandler : public acthSynthesis {
public:
    char work[0x600];       /* 0010 */
    char unk0610[0x8384];   /* 0610 */
    char ccBuf[0x400];      /* 8994 */
    char dlTag[0x11];       /* 8D94 */
    char toBuf[0x103];      /* 8DA5 */
    struct message msg;     /* 8EA8 */
    struct message *msgPtr; /* 9148 */
    char pad914C[0x1DC];    /* 914C */
    ahTimerState *ts;       /* 9328 */
    char *bodyBuf;          /* 932C */
    char *workBuf;          /* 9330 */
    unsigned long tmpId;    /* 9334 */
    unsigned long curId;    /* 9338 */
    short flags[8];         /* 933C */
    char topicBuf[0x34];    /* 934C */
    int state;              /* 9380 */
    unsigned long tickId;   /* 9384 */
    httpup *uploader;       /* 9388 */
    short uploadDone;       /* 938C */
    short dlStarted;        /* 938E */
    dnfHandler *handler;    /* 9390 */
    acthUserID *user;       /* 9394 */
    GMEUSERHANDLE hUsr;     /* 9398 */

    javaHandler(acthSession *s) : acthSynthesis(s) {
        bodyBuf=NULL;
        workBuf=NULL;
        flags[0]=0;
        flags[1]=0;
        flags[2]=0;
        flags[3]=0;
        flags[4]=0;
        flags[5]=0;
        flags[6]=0;
        flags[7]=0;
        uploader=NULL;
        uploadDone=0;
        dlStarted=0;
        handler=NULL;
        user=NULL;
        tmpId=0;
        curId=0;
        ccBuf[0]=0;
        msgPtr=&msg;
        topicBuf[0]=0;
        toBuf[0]=0;
        state=0;
        tickId=GetTickCount();
        ts=new ahTimerState(0);
    }
    void ensureBuffers();
    virtual ~javaHandler();
    virtual int proceed();
    virtual void abort();

    int dispatchUrl();
    int dispatchPostUrl();
    short handleGetHeaders();
    short handleReadMsg();
    short handleExtHeaderInf();
    short handleSendMsg();
    short handleReplyMsg();
    short handleForwardMsg();
    short handleDelMsg();
    short handleCopyMsg();
    short handleDownload();
    short parseIdAndForId(unsigned long &id, unsigned short &fid);
    short parseIdAndTo(unsigned long &id);
    void parseTmpIdParam();
    void parseCCParam();
    void parseTopicParam();
    short setReceiptFlag(const char *s);
    short setPriFlag(const char *s);
    int runJavaDnf();
    int stepHttpUpload();
    void outputError(int code, int type);
    const char *msgTopic();
    const char *msgAttName();
    const char *msgFrom();
    const char *msgCrTime();
    const char *msgCrDate();
};

class emailAgent : public acthAgent {
public:
    emailAgent(const char *app, const char *pfx) : acthAgent(app, pfx) {}
    virtual ~emailAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);
};

void __galemlah();

#endif /* GALEMLAH_H */
