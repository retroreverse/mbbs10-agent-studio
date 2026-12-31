/* galrsyah.h - Public exported API and structure declarations for GALRSYAH. */
#ifndef GALRSYAH_H
#define GALRSYAH_H

#include <cstring.h>
#include "wgserver.h"
#include "galgsbl.h"
#include "galacth.h"
#include "galrsy.h"

void __galrsyah();
void __cmdparse();

class rsyEntry {
public:
    char path[256];         /* 000 */
    char userid[UIDSIZ];    /* 100 */
    char dir[GCMAXPTH];     /* 11E */
    char pad223;           /* 223 */
    short sel;              /* 224 */
    short flags;            /* 226 */
    int val;                /* 228 */

    rsyEntry() {}
    rsyEntry(const char *u, const char *p, short flg, short s);
    rsyEntry(const char *u, const char *d);
    rsyEntry(const char *u, int v);
    ~rsyEntry();
    short getFlags();
    short getSelection();
    char *getUserId();
};

class rsyCache {
public:
    void *rsyCacheFindCwd(const char *uid);
    int rsyCacheGetPage(const char *uid);
    void rsyCacheSetCwd(const char *uid, const char *d);
    void rsyCacheSetPage(const char *uid, int v);
    void rsyCacheAddDir(const char *u, const char *p, short flg, short s);
    void rsyCacheAddCwd(const char *u, const char *d);
    void rsyCacheAddPage(const char *u, int v);
    int rsyCacheDirCount();
    rsyEntry *rsyCacheFirstDir();
    void rsyCachePopDir();
    void rsyCacheTrimDir();
};
extern rsyCache remoteCache;

class cmdParse {
public:
    string cmd;             /* 00 */
    string verb;            /* 04 */
    string arg;             /* 08 */
    char *pos;              /* 0C */

    cmdParse();
    ~cmdParse();
    const char *parse(const char *s);
    const char *next();
};

class xrfSearch {
public:
    int count;              /* 00 */
    int maxCount;           /* 04 */
    long absPos;            /* 08 */
    char key[KEYSIZ];       /* 0C */
    char *useridPtr;        /* 1C */
    struct xrfrec prevRec;  /* 20 */
    struct xrfrec curRec;   /* 4E */
    char firstFlag;         /* 7C */

    xrfSearch(const char *k, int max);
    xrfSearch(const char *k);
    ~xrfSearch();
    void init(const char *k, int max);
    short exists();
    long getAbsPos();
    long setAbsPos(long p);
    char *getCur();
    char *getNext();
    int countAll();
};

class rsyAgent : public acthAgent {
public:
    rsyAgent(const char *app, const char *pfx);
    virtual ~rsyAgent();
    virtual acthSynthesis *synthesize(acthSession *s);
};

#pragma pack(push, 1)
struct dirRecord { long reserved, size; unsigned long attr; unsigned short time, date; char name[258]; };
#pragma pack(pop)

class rsySynthesis : public acthSynthesis {
public:
    union { char buf1[0x130]; struct usracc searchAccount; };
    struct usracc selected;             /* 010 */
    struct usracc curUacc;        /* 270 */
    struct acclass editCls;       /* 3A0 */
    char pad90C[0x48];            /* 90C */
    dnfHandler *handler;          /* 954 */
    acthUserID *user;             /* 958 */
    int resv95C;                  /* 95C */
    rsyEntry *curEntry;           /* 960 */
    int resv964;                  /* 964 */
    short resv968;                /* 968 */
    short resv96A;                /* 96A */
    short resv96C;                /* 96C */
    short resv96E;                /* 96E */
    short resv970;                /* 970 */
    short resv972;                /* 972 */
    union { char target[32]; struct { char prefix[28]; long count; } listing; };              /* 974 */
    short resv994;                /* 994 */
    short pad996;                 /* 996 */
    struct clstab *cls;           /* 998 */
    int resv99C;                  /* 99C */
    struct usracc *uap;           /* 9A0 */
    xrfSearch *xrf;               /* 9A4 */
    int resv9A8;                  /* 9A8 */
    int resv9AC;                  /* 9AC */
    int resv9B0;                  /* 9B0 */
    int resv9B4;                  /* 9B4 */
    int resv9B8;                  /* 9B8 */
    int resv9BC;                  /* 9BC */
    int resv9C0;                  /* 9C0 */
    union {
        char uidBuf[0x70];
        struct {
            char reserved[16], uid[30], chan[3], location[25], cls[16];
            char credit[10], minutes[10], hidden[2];
        } online;
    };            /* 9C4 */
    char bufA34[0x105];           /* A34 */
    char bufB39[0x105];           /* B39 */
    char bufC3E[0x105];           /* C3E */
    char bufD43[0x105];           /* D43 */
    char bufE48[0x105];           /* E48 */
    char bufF4D[0x105];           /* F4D */
    char ffb[2000];
    struct dirRecord dirItem; /* to 1934 */
    FILE *resv1934;                 /* 1934 */
    FILE *resv1938;                 /* 1938 */
    short resv193C;               /* 193C */
    short resv193E;               /* 193E */
    int resv1940;                 /* 1940 */
    int resv1944;                 /* 1944 */
    int resv1948;                 /* 1948 */
    char pad194C[0x60];           /* 194C */
    int demogSums[5];             /* 19AC..19BC */
    int demogCol[5];              /* 19BC..19CC */
    short demogRow;               /* 19D0 */
    short pad19D2;             /* 19D2 */
    char fileName[0x105];         /* 19D8 */
    char dirPath[0x105];          /* 1ADD */

    rsySynthesis(acthSession *s);
    virtual ~rsySynthesis();
    virtual int proceed();

    int handleGet();
    int handlePost();
    void initRsyUser();
    int hasRsyAccess(struct usracc *u, int bit);
    void logRsyAction(int kind, const char *a1, const char *a2, const char *a3);
    void parseUrlPath();

    int noFrameError();
    int redirectFrame();
    short doAbout();
    short doAuditEnd();
    short doAudit(char *value);
    short beginDelete();
    short deleteItem();
    short beginCopy();
    short openCopy();
    short copyItem();
    short hasDrive(const char *drive);
    short checkField(char *field, unsigned int min, unsigned int max, const char *label);
    short checkName();
    short checkCompany();
    short checkAddress1();
    short checkAddress2();
    short checkCountry();
    short checkPhone();
    short checkPassword();
    short checkDimensions();
    short checkPage();
    void setSex();
    void setEditor();
    int systemCommand();
    short doLogAnno();
    short doAccount(const char *clsName, int mode);
    short doDirList();
    short beginListing();
    char *shortName(char *name);
    bool isRoot(const char *path);
    void saveAccount(struct usracc *ua);
    void setClass(struct usracc *ua);
    short checkBirthday();
    char *trimEnd(char *s);
    char *trimStart(char *s);
    short doCycleCopy();
    short doCycleDel();
    short doSearchOut(char *key, char *field, char *relation);
    short searchMatch(char *key, char *field, char *relation);
    short compareLong(char *value, long number, int relation);
    short compareDate(char *value, int date, int relation);
    short compareNumber(char *value, int number, int relation);
    short updateKeys();
    void setLanguage(const char *uid);
    char *nextKey(const char *name, int classKeys);
    struct clstab *nextClass(struct clstab *current);
    void classPost(const char *cmd);
    short doUsersOn();
    short doAccCls();
    short doAccBot(char *uid);
    int doAccFrm(char *uid);
    short doClassEdit(int isEdit);
    short doAccOp();
    short doAccKey();
    short doAccBack(const char *uid);
    short doAccNext(const char *uid);
    short doDemog();
    short doClsStats();
    short doMiscStats();
    short doOsInfo();
    short doVariables();
    short doLegend();
    short doMonitor();
    short doSysUsage();
    short doCopyAcc();
    short doPostAcc();
    short doMsg2U();
    short doEditCls();
    short doDelCls();

    void doSaveAcc();
    void doSaveAccOp();
    void doAddImpKey();
    void doAddKey();
    void doRemKey();
    void doPostCred();
    void doPostDay();
    void doCopyUser();
    void doChanOp(int chn, int op);
};

extern dnfMap mapAbout;
extern dnfMap mapAudEnd;
extern dnfMap mapAudit;
extern dnfMap mapAccnt;
extern dnfMap mapVari;
extern dnfMap mapLegend;
extern dnfMap mapLogAnno;
extern dnfMap mapDirList;
extern dnfMap mapCycle;
extern dnfMap mapSearchOut;
extern dnfMap mapAccFrm;
extern dnfMap mapUsersOn;
extern dnfMap mapAccBot;
extern dnfMap mapAccCls;
extern dnfMap mapAccOp;
extern dnfMap mapAccKey;
extern dnfMap mapDemog;
extern dnfMap mapClsStats;
extern dnfMap mapMiscStats;
extern dnfMap mapAccCpy;
extern dnfMap mapPostAcc;
extern dnfMap mapMonitor;
extern dnfMap mapEditCls;
extern dnfMap mapDelCls;
extern dnfMap mapMsg2U;
extern dnfMap mapClsCreate;
extern dnfMap mapClsEdit;

extern char *rsyKey;
extern short numDays;

char *linkUrls(char *text, const char *target);
char *plusToSpace(char *s);
char *spaceToPlus(char *s);
struct usracc *findUserAccount(const char *uid);
void switchToOnlineUser(const char *uid);
void restoreOnlineUser(const char *uid);
char *getCookie(const char *name, acthSession *sess);
void setCookie(const char *name, const char *val, const char *exp, const char *path, const char *domain, short secure, acthSession *sess);
char *slashToPct(char *s);
char *pctToSlash(char *s);
int hexToInt(const char *s);
int browserType(const char *ua);
long browserVersion(const char *ua);
int isAbsoluteUrl(const char *s);
const char *htmlFormat(const char *s, short doBreaks, short raw);
char inCharRange(char lo, char hi, const char *s);
int hasUrlScheme(const char *s);

#endif /* GALRSYAH_H */
