/* ahutil.h - Active HTML string, URL, and template utility class declarations. */
#ifndef AHUTIL_H
#define AHUTIL_H

#include <stdio.h>
#include "wgserver.h"
#include "galacth.h"
#include "galme.h"
#include "galgsbl.h"

class hrtTimer {
public:
    unsigned long interval; /* 00 */
    unsigned long elapsed;  /* 04 */
    unsigned long start;    /* 08 */

    hrtTimer();
    hrtTimer(unsigned long ms);
    void setInterval(unsigned long ms);
    bool check();
    bool expired();
    void reset();
};

const char *formatURLs(const char *s, const char *target);
const char *findNextUrl(const char *s);
short isAnsiEscEnd(const char *start, const char *p);
const char *htmlEncode(const char *s);
const char *makeAnchor(const char *start, const char *url, const char *target);
int urlLen(const char *s);
void prependHttp(char *s);
short isUrlChar(char c);
const char *findSameto(const char *haystack, const char *needle);
char *plusToSpace(char *s);
char *spaceToPlus(char *s);

struct usracc *getAcct(const char *uid);
void switchCurUser(const char *uid);
void restoreCurUser(const char *uid);

const char *getCookie(const char *name, acthSession *s);
void setCookie(const char *name, const char *val, const char *expires,
               const char *path, const char *domain, short secure, acthSession *s);
char *backslashToPercent(char *s);
char *percentToBackslash(char *s);
int hexToInt(const char *s);
int getBrowserType(const char *ua);
long getBrowserVersion(const char *ua);
int isUrlOrPath(const char *s);
int isQuoteLeadChar(char c);
int isTagOrBracket(const char *s);
short isQuotedLine(const char *s);
int isCrLf(char c);
const char *formatMessage(const char *msg, short reflow, short raw);
const char *htmlEncodeChar(char c);

class xrfQuery {
public:
    int index;              /* 00 */
    int maxCount;           /* 04 */
    long absPos;            /* 08 */
    char prefix[16];        /* 0C */
    const char *curName;    /* 1C */
    char prevRec[0x2E];     /* 20 */
    char curRec[0x2E];      /* 4E */
    unsigned char firstFlag;/* 7C */

    xrfQuery(const char *pfx, int max);
    xrfQuery(const char *pfx);
    ~xrfQuery();
    void init(const char *pfx, int max);
    short count();
    long getAbsPos();
    long setAbsPos(long pos);
    const char *first();
    const char *next();
    int countMatching();
};

class tempMsg {
public:
    unsigned long id;       /* 0000 */
    char work[0x600];       /* 0004 */
    char body[0x4000];      /* 0604 */
    char cclist[0x400];     /* 4604 */
    char attName[13];       /* 4A04 */
    char attPath[0x105];    /* 4A11 */
    char attDir[0x105];     /* 4B16 */
    struct message msg;     /* 4C1C */
    short hasBody;          /* 4EBC */
    short hasAtt;           /* 4EBE */
    short attClosed;        /* 4EC0 */
    short isReply;          /* 4EC2 */
    FILE *attFp;            /* 4EC4 */

    tempMsg();
    tempMsg(unsigned long i);
    void init(unsigned long i);
    void copyFrom(const tempMsg &o);
    tempMsg(const tempMsg &o);
    tempMsg &operator=(const tempMsg &o);
    ~tempMsg();

    void setAttName(const char *nm);
    int renameAtt(const char *newName);
    int openAtt();
    int writeAtt(const char *buf, int len);
    short closeAttFile();
    short setMsgData(short replyFlg, const char *w, const char *b, const char *cc, const struct message *m);
    void cleanupFiles();
    short isReady();
    int send();
    short hasAttName();
    short closeAtt();
    FILE *getAttFp();
};

short hasTempAtt(unsigned long id);
short initTempAtt(unsigned long id, const char *attName);
void deleteTempAtt(unsigned long id);
short closeTempAtt(unsigned long id);
int moveTempAtt(unsigned long id, const char *newName);
int writeTempAtt(unsigned long id, const char *buf, int len);
short setTempMsg(unsigned long id, short isReply, const char *work,
                 const char *body, const char *cclist, const struct message *msg);
short isTempMsgReady(unsigned long id);
int sendTempMsg(unsigned long id);
FILE *getTempAttFp(unsigned long id);
tempMsg *getTempMsg(unsigned long id);

#endif /* AHUTIL_H */
