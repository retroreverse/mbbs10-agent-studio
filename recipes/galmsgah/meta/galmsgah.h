/* galmsgah.h - Active HTML messaging helper (GALMSGAH.DLL) imported class declarations. */
#ifndef GALMSGAH_H
#define GALMSGAH_H

/* Map local class names to their Borland RTTI spellings. */
#define msgahInit galmsgah

#include "wgserver.h"
#include "galme.h"
#include "galtext.h"
#include "galacth.h"
#include <cstring.h>

#ifdef BUILDING_GALMSGAH
#define MSGAH_DATA extern
#else
#define MSGAH_DATA extern __declspec(dllimport)
#endif

/*--------------------------------------------------------------------------*/
/* Message-number definitions derived from "galmsgah.msg"                   */
/*--------------------------------------------------------------------------*/
#define HEMLKEY     1
#define HFORKEY     2
#define EUSEHTML    4
#define EUSEJAVA    5
#define EPRFFRM     6
#define EPRFTYP     7
#define FUSEHTML    8
#define FUSEJAVA    9
#define FPRFFRM    10
#define FPRFTYP    11
#define DFTLSTC    12
#define DFTFLSTC   13
#define IMGATTN    14
#define IMGATTY    15
#define IMGPRIN    16
#define IMGPRIY    17
#define IMGRRRN    18
#define IMGRRRY    19
#define IMGXMTN    20
#define IMGXMTY    21
#define MAXLSTC    22
#define MAXFLSTC   23
#define ANCHOR     25
#define ATTFMT     26
#define DISPEML    27
#define DISPFOR    28
#define ETARGET1   29
#define ETARGET2   30
#define ETARGET3   31
#define ETARGET4   32
#define ETARGET5   33
#define ETARGET6   34
#define ETARGET7   35
#define ETARGET8   36
#define ETARGET9   37
#define FTARGET1   38
#define FTARGET2   39
#define FTARGET3   40
#define FTARGET4   41
#define FTARGET5   42
#define FTARGET6   43
#define FTARGET7   44
#define FTARGET8   45
#define FTARGET9   46
#define GLBIDFMT   47
#define NOMSG1     48
#define NOMSG2     49
#define NOMSG3     50
#define NOMSG4     51
#define NOMSG5     52
#define NOMSG6     53
#define NOMSG7     54
#define NOMSG8     55
#define NOMSG9     56
#define NOXHDR     57
#define NRPLMULT   58
#define NRPLONE    59
#define NRPLZER    60
#define PRIDSP     61
#define RRRDSP     62
#define XMTDSP     63
#define ERVALNO    64
#define ERVALACC   65
#define ERVALCRD   66
#define ERGMEERR   67
#define ERGMEDUP   68
#define ER2MFR     69
#define ERNFID     70
#define ERNFND     71
#define ERNDEL     72
#define ERNMOD     73
#define ERFDV      74
#define ERCRD      75
#define ERMEM      76
#define ERIVA      77
#define ERNOAT     78
#define ERACC      79
#define ERNRGM     80
#define ERNCFL     81
#define ERRST      82
#define ERUSE      83
#define ERNAPV     84
#define ER2MFL     85
#define ERNSRC     86
#define ERNDST     87
#define ERPMISS    88
#define ERINVFN    89
#define ERPRFAT    90
#define ERPRFTP    91
#define ERPRFBT    92
#define ERBDYTL    93
#define ERCC2MNY   94
#define VALADR     95
#define VALATT     96
#define VALPRI     97
#define VALRR      98
#define VALCCADR   99
#define VALCCATT  100
#define ROOTNAME  102
#define TIMSLC    103
#define GRPMT     104
#define GRPFOR    105
#define GRPBLANK  106
#define GRPTRUNK  107
#define GRPBRNCH  108
#define GRPBRNCL  109
#define GRPBRNCX  110
#define GRPLEAF   111
#define GRPLEAFL  112
#define GRPLEAFX  113
#define GRPMTALT  114
#define GRPFOALT  115
#define GRPBKALT  116
#define GRPTRALT  117
#define GRPBRALT  118
#define GRPBLALT  119
#define GRPBXALT  120
#define GRPLEALT  121
#define GRPLLALT  122
#define GRPLXALT  123
#define TREEBAR   124
#define TREELAD   125
#define TREEEXP   126
#define FOLDER    127

/*--------------------------------------------------------------------------*/
/* gmeTvb class                                                             */
/*--------------------------------------------------------------------------*/
class gmeTvb : public tvbDefinition {
public:
    string *val;        /* 08 */
    short htmlEnc;      /* 0C */
    short cgiEnc;       /* 0E */

    gmeTvb(const char *nm);
    virtual ~gmeTvb();
    virtual void set(const char *fmt, ...);
    virtual const char *get() const;
    void clr();
    short cgiEncodeIt();
    void setCgiEncode(short flag);
    short htmlEncodeIt();
    void setHtmlEncode(short flag);
    virtual const char *resolve(const char *nm);
};

/*--------------------------------------------------------------------------*/
/* Exported gmeTvb instances                                                */
/*--------------------------------------------------------------------------*/
MSGAH_DATA gmeTvb mMsgId;
MSGAH_DATA gmeTvb mThrdId;
MSGAH_DATA gmeTvb mForId;
MSGAH_DATA gmeTvb mGlbId;
MSGAH_DATA gmeTvb mForName;
MSGAH_DATA gmeTvb mForNameUrl;
MSGAH_DATA gmeTvb mForDisp;
MSGAH_DATA gmeTvb mTo;
MSGAH_DATA gmeTvb mToUrl;
MSGAH_DATA gmeTvb mToNoPfx;
MSGAH_DATA gmeTvb mToMailTo;
MSGAH_DATA gmeTvb mFrom;
MSGAH_DATA gmeTvb mFromUrl;
MSGAH_DATA gmeTvb mFromNoPfx;
MSGAH_DATA gmeTvb mFromMailTo;
MSGAH_DATA gmeTvb mTopic;
MSGAH_DATA gmeTvb mHistory;
MSGAH_DATA gmeTvb mHistoryP;
MSGAH_DATA gmeTvb mAttName;
MSGAH_DATA gmeTvb mAttPfx;
MSGAH_DATA gmeTvb mReplyTo;
MSGAH_DATA gmeTvb mDateUsaLong;
MSGAH_DATA gmeTvb mDateUsaShort;
MSGAH_DATA gmeTvb mDateEurLong;
MSGAH_DATA gmeTvb mDateEurShort;
MSGAH_DATA gmeTvb mYearLong;
MSGAH_DATA gmeTvb mYearShort;
MSGAH_DATA gmeTvb mMonthLong;
MSGAH_DATA gmeTvb mMonthShort;
MSGAH_DATA gmeTvb mMonthNumeric;
MSGAH_DATA gmeTvb mMonthNumPad;
MSGAH_DATA gmeTvb mDayNum;
MSGAH_DATA gmeTvb mDayNumPad;
MSGAH_DATA gmeTvb mDayWeekLong;
MSGAH_DATA gmeTvb mDayWeekShort;
MSGAH_DATA gmeTvb mTime12Long;
MSGAH_DATA gmeTvb mTime24Long;
MSGAH_DATA gmeTvb mTime24Short;
MSGAH_DATA gmeTvb mHour12;
MSGAH_DATA gmeTvb mHour120;
MSGAH_DATA gmeTvb mHour24;
MSGAH_DATA gmeTvb mHour240;
MSGAH_DATA gmeTvb mMinute;
MSGAH_DATA gmeTvb mMinutePad;
MSGAH_DATA gmeTvb mSec;
MSGAH_DATA gmeTvb mSecPad;
MSGAH_DATA gmeTvb mMeridiemLong;
MSGAH_DATA gmeTvb mMeridiemLongPeriods;
MSGAH_DATA gmeTvb mMeridiemShort;
MSGAH_DATA gmeTvb mMeridiemLongCaps;
MSGAH_DATA gmeTvb mMeridiemLongCapPer;
MSGAH_DATA gmeTvb mMeridiemShortCap;
MSGAH_DATA gmeTvb mNumberOfReplies;
MSGAH_DATA gmeTvb mDisplayNumReplies;
MSGAH_DATA gmeTvb mPriority;
MSGAH_DATA gmeTvb mExempt;
MSGAH_DATA gmeTvb mReceipt;
MSGAH_DATA gmeTvb mAttImage;
MSGAH_DATA gmeTvb mPriImage;
MSGAH_DATA gmeTvb mXmtImage;
MSGAH_DATA gmeTvb mRRRImage;
MSGAH_DATA gmeTvb mAttSize;
MSGAH_DATA gmeTvb mMsgSize;
MSGAH_DATA gmeTvb mNoMessage1;
MSGAH_DATA gmeTvb mNoMessage2;
MSGAH_DATA gmeTvb mNoMessage3;
MSGAH_DATA gmeTvb mNoMessage4;
MSGAH_DATA gmeTvb mNoMessage5;
MSGAH_DATA gmeTvb mNoMessage6;
MSGAH_DATA gmeTvb mNoMessage7;
MSGAH_DATA gmeTvb mNoMessage8;
MSGAH_DATA gmeTvb mNoMessage9;
MSGAH_DATA gmeTvb mCount;
MSGAH_DATA gmeTvb mOrder;
MSGAH_DATA gmeTvb mMsgIdLow;
MSGAH_DATA gmeTvb mMsgIdHi;
MSGAH_DATA gmeTvb mMoreLow;
MSGAH_DATA gmeTvb mMoreHi;
MSGAH_DATA gmeTvb mWriteType;
MSGAH_DATA gmeTvb mWriteOrgForId;
MSGAH_DATA gmeTvb mWriteOrgMsgId;
MSGAH_DATA gmeTvb mWritePriChk;
MSGAH_DATA gmeTvb mWriteRRRChk;
MSGAH_DATA gmeTvb mWriteCCList;
MSGAH_DATA gmeTvb mWriteIncList;
MSGAH_DATA gmeTvb mWriteTmpid;
MSGAH_DATA gmeTvb mWriteAttFlag;
MSGAH_DATA gmeTvb ePrefType;
MSGAH_DATA gmeTvb ePrefTypeHtml;
MSGAH_DATA gmeTvb ePrefTypeJava;
MSGAH_DATA gmeTvb ePrefUseFrames;
MSGAH_DATA gmeTvb mPrefReflow;
MSGAH_DATA gmeTvb mPrefQuote;
MSGAH_DATA gmeTvb mPrefIncList;
MSGAH_DATA gmeTvb mPrefUseTags;
MSGAH_DATA gmeTvb ePrefForwardee;
MSGAH_DATA gmeTvb ePrefClrReply;
MSGAH_DATA gmeTvb ePrefForumTo;
MSGAH_DATA gmeTvb mErrorMsg;
MSGAH_DATA gmeTvb mErrorCode;
MSGAH_DATA gmeTvb emlTarget1;
MSGAH_DATA gmeTvb emlTarget2;
MSGAH_DATA gmeTvb emlTarget3;
MSGAH_DATA gmeTvb emlTarget4;
MSGAH_DATA gmeTvb emlTarget5;
MSGAH_DATA gmeTvb emlTarget6;
MSGAH_DATA gmeTvb emlTarget7;
MSGAH_DATA gmeTvb emlTarget8;
MSGAH_DATA gmeTvb emlTarget9;
MSGAH_DATA gmeTvb forID;
MSGAH_DATA gmeTvb forName;
MSGAH_DATA gmeTvb forNameU;
MSGAH_DATA gmeTvb forTopic;
MSGAH_DATA gmeTvb forOP;
MSGAH_DATA gmeTvb forThreads;
MSGAH_DATA gmeTvb forMessages;
MSGAH_DATA gmeTvb forFiles;
MSGAH_DATA gmeTvb forFilesWaiting;
MSGAH_DATA gmeTvb forMsgLife;
MSGAH_DATA gmeTvb forChgPost;
MSGAH_DATA gmeTvb forChgRead;
MSGAH_DATA gmeTvb forChgUL;
MSGAH_DATA gmeTvb forChgDL;
MSGAH_DATA gmeTvb forChgULk;
MSGAH_DATA gmeTvb forChgDLk;
MSGAH_DATA gmeTvb forCrtDateUSALong;
MSGAH_DATA gmeTvb forCrtDateUSAShort;
MSGAH_DATA gmeTvb forCrtDateEurLong;
MSGAH_DATA gmeTvb forCrtDateEurShort;
MSGAH_DATA gmeTvb forCrtDateYearLong;
MSGAH_DATA gmeTvb forCrtDateYearShort;
MSGAH_DATA gmeTvb forCrtDateMonthLong;
MSGAH_DATA gmeTvb forCrtDateMonthShort;
MSGAH_DATA gmeTvb forCrtDateMonthNum;
MSGAH_DATA gmeTvb forCrtDateMonthNumPadded;
MSGAH_DATA gmeTvb forCrtDateDayNum;
MSGAH_DATA gmeTvb forCrtDateDayNumPadded;
MSGAH_DATA gmeTvb forCrtDateDayLong;
MSGAH_DATA gmeTvb forCrtDateDayShort;
MSGAH_DATA gmeTvb forInQScan;
MSGAH_DATA gmeTvb forInQScanCH;
MSGAH_DATA gmeTvb forUsrAccess;
MSGAH_DATA gmeTvb curforID;
MSGAH_DATA gmeTvb curforName;
MSGAH_DATA gmeTvb curforNameU;
MSGAH_DATA gmeTvb curforTopic;
MSGAH_DATA gmeTvb curforOP;
MSGAH_DATA gmeTvb curforThreads;
MSGAH_DATA gmeTvb curforMessages;
MSGAH_DATA gmeTvb curforFiles;
MSGAH_DATA gmeTvb curforFilesWaiting;
MSGAH_DATA gmeTvb curforMsgLife;
MSGAH_DATA gmeTvb curforChgPost;
MSGAH_DATA gmeTvb curforChgRead;
MSGAH_DATA gmeTvb curforChgUL;
MSGAH_DATA gmeTvb curforChgDL;
MSGAH_DATA gmeTvb curforChgULk;
MSGAH_DATA gmeTvb curforChgDLk;
MSGAH_DATA gmeTvb curforCrtDateUSALong;
MSGAH_DATA gmeTvb curforCrtDateUSAShort;
MSGAH_DATA gmeTvb curforCrtDateEurLong;
MSGAH_DATA gmeTvb curforCrtDateEurShort;
MSGAH_DATA gmeTvb curforCrtDateYearLong;
MSGAH_DATA gmeTvb curforCrtDateYearShort;
MSGAH_DATA gmeTvb curforCrtDateMonthLong;
MSGAH_DATA gmeTvb curforCrtDateMonthShort;
MSGAH_DATA gmeTvb curforCrtDateMonthNum;
MSGAH_DATA gmeTvb curforCrtDateMonthNumPadded;
MSGAH_DATA gmeTvb curforCrtDateDayNum;
MSGAH_DATA gmeTvb curforCrtDateDayNumPadded;
MSGAH_DATA gmeTvb curforCrtDateDayLong;
MSGAH_DATA gmeTvb curforCrtDateDayShort;
MSGAH_DATA gmeTvb curforInQScan;
MSGAH_DATA gmeTvb curforInQScanCH;
MSGAH_DATA gmeTvb curforUsrAccess;
MSGAH_DATA gmeTvb mIsAuthor;
MSGAH_DATA gmeTvb forQuotePref;
MSGAH_DATA gmeTvb forReflowPref;
MSGAH_DATA gmeTvb forType;
MSGAH_DATA gmeTvb forTypeHTML;
MSGAH_DATA gmeTvb forTypeJava;
MSGAH_DATA gmeTvb forTarget1;
MSGAH_DATA gmeTvb forTarget2;
MSGAH_DATA gmeTvb forTarget3;
MSGAH_DATA gmeTvb forTarget4;
MSGAH_DATA gmeTvb forTarget5;
MSGAH_DATA gmeTvb forTarget6;
MSGAH_DATA gmeTvb forTarget7;
MSGAH_DATA gmeTvb forTarget8;
MSGAH_DATA gmeTvb forTarget9;

/*--------------------------------------------------------------------------*/
/* Exported globals from msgah.cpp                                          */
/*--------------------------------------------------------------------------*/
MSGAH_DATA HMCVFILE gmeAHmbk;
MSGAH_DATA HMCVFILE efmbAH;
MSGAH_DATA char *anchorTag;
MSGAH_DATA char *hEmlKey;
MSGAH_DATA char *hForKey;
MSGAH_DATA GBOOL eUseHtml;
MSGAH_DATA GBOOL fUseHtml;
MSGAH_DATA GBOOL eUseJava;
MSGAH_DATA GBOOL fUseJava;
MSGAH_DATA char *dispEml;
MSGAH_DATA char *imgAtty;
MSGAH_DATA char *attFmt;
MSGAH_DATA char *imgAttn;
MSGAH_DATA char *imgPrin;
MSGAH_DATA char *priDsp;
MSGAH_DATA char *imgPriy;
MSGAH_DATA char *imgXmtn;
MSGAH_DATA char *xmtDsp;
MSGAH_DATA char *rrrDsp;
MSGAH_DATA char *imgXmty;
MSGAH_DATA char *imgrrrn;
MSGAH_DATA char *imgrrry;

/*--------------------------------------------------------------------------*/
/* Exported functions                                                       */
/*--------------------------------------------------------------------------*/
void __gmetvbah();
void setUpMessageHeaderDefs(struct message *msg);
void setCountTvb(int count);
void setOrderTvb(const char *order);
void setMsgIdLowTvb(unsigned long id);
void setMsgIdHiTvb(unsigned long id);
void setMoreLowTvb(short more);
void setMoreHiTvb(short more);
void setUpNoMessages();
void setErrorMessage(const char *msg);
void setErrorCode(int code);
void setEmailTargetTvbs(short on);
short setForumDefByID(unsigned short fid);
short setForumDefByName(const char *name);
void setInQScanVar(const char *fname, const char *uid);
short setCurForumDefByID(unsigned short fid);
short setCurForumDefByName(const char *name);
void setCurForInQScanVar(const char *fname, const char *uid);
void setAuthorVar(const char *uid1, const char *uid2);
void clearAllDefs();
void setForTargetTvb(short on);
void setDnfTemplateTvb(const dnfHandler *h);

void __efcommon();
const char *formatMeridiem(unsigned int tm, short type);
const char *cgiEncode(const char *s);
const char *cgiDecode(const char *s);
const char *mailToAddr(const char *addr);
const char *historyParens(const char *hist);
const char*gmeErrorHandler(int err, int type, ostream *os);
char *AddComment(const char *body, const char *cmt, char *buf, unsigned int bufsiz, const char *uid);
void setWebPrefs(const char *uid, long prefs);
long getWebPrefs(const char *uid);
const char *formatMessage(const char *msg, short reflow, short raw);
const char *formatURLs(const char *s, const char *target);
const char *getCCAddresses(const char *s, int maxcc, const char *uid);
int pfnerr(const char *uid, char *msg, unsigned short fid);

void __msgah();

#pragma pack(push, 1)
struct webPrefRec {
  char userid[30];
  char app[26];
  long prefs;
};
#pragma pack(pop)

#endif /* GALMSGAH_H */
