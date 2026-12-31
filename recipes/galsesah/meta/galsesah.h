/* galsesah.h - Public exported API and structure declarations for GALSESAH. */
#ifndef GALSESAH_H
#define GALSESAH_H

/* Map local class names to their Borland RTTI spellings. */
#define sesDefaultSynth synBadRequest
#define synLogon synLogOn
#define synLogof synLogOff
#define tvbString tvbBase
#define tvbNumber tvbInt
#define tvbAllocString tvbEncoded
#define tvbUrlString tvbURL
#define tvbHtmlString tvbHTML
#define tvbMsgString tvbMCV
#define tvbChecked tvbCheck
#define tvbSelected tvbSelect

#include "galacth.h"

void __sesagent();
void __synbase();
void __synlogon();
void __synlogof();
void __encutil();

bool sesIsAbsURL(const char *url);

class hrtSlice {
public:
    unsigned long limit;    /* 00 */
    unsigned long elapsed;  /* 04 */
    unsigned long start;    /* 08 */

    hrtSlice();
    hrtSlice(unsigned long ms);
    void setLimit(unsigned long ms);
    bool begin();
    bool more();
    void reset();
};

class sesAgent : public acthAgent {
public:
    sesAgent(const char *app, const char *pfx);
    virtual ~sesAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);

    bool authAllowed();
    int isTemplate(acthSession *sess, int idx);
};

class sesDefaultSynth : public acthSynthesis {
public:
    int retVal;             /* 10 */

    sesDefaultSynth(acthSession *s) : acthSynthesis(s), retVal(-4) {}
    virtual int proceed() { return retVal; }
};

class synBase : public acthSynthesis {
public:
    dnfHandler *handler;    /* 10 */
    hrtSlice slice;         /* 14 */

    synBase(acthSession *s);
    virtual ~synBase();
    virtual int proceed() = 0;

    bool canContinue();
    bool moreOut(int flag);
    bool hasRoom();
};

class synLogon : public synBase {
public:
    char *onSuccess;        /* 20 */
    char *onError;          /* 24 */
    char *errTemplate;      /* 28 */
    int argIdx;             /* 2C */
    int state;              /* 30 */
    int errCode;            /* 34 */
    bool checkExisting;     /* 38 */
    char uid[30];           /* 39 */
    char pwd[10];           /* 57 */
    char pad61[3];          /* 61 */

    synLogon(acthSession *s, int idx, bool chkExist);
    virtual ~synLogon();
    virtual int proceed();

    int doSuccess();
    int doError();
    const char *getErrorTemplate();
};

class synLogof : public synBase {
public:
    synLogof(acthSession *s);
    virtual ~synLogof();
    virtual int proceed();

    int doLogoff(const char *defTmpl, bool checkArg, const char *paramName);
};

/*--- Encoding & TVB utilities -------------------------------------------*/

char *urlEncode(const char *s);
int urlEncodedSize(const char *s);
char *urlEncode(char *dst, const char *src, unsigned int maxsiz);
int urlDecodedSize(const char *s);
char *urlDecode(char *dst, const char *src, unsigned int maxsiz);
bool needsUrlEncode(unsigned char c);

char *htmlEncode(const char *s);
int htmlEncodedSize(const char *s);
char *htmlEncode(char *dst, const char *src, unsigned int maxsiz);

class tvbString : public tvbDefinition {
public:
    const char *val;        /* 08 */

    tvbString(const char *nm);
    tvbString(const char *nm, const char *v);
    virtual const char *getValue(const char *nm);
    virtual void setValue(const char *v);
    virtual const char *getRawValue();
    virtual void clear();
};

#pragma warn -hid

class tvbNumber : public tvbString {
public:
    char buf[12];           /* 0C */

    tvbNumber(const char *nm);
    virtual void setValue(const char *) {}

    void setValue(long v);
    void setValue(unsigned long v);
    void setValue(int v);
    void setValue(unsigned int v);
    void setValue(short v);
    void setValue(unsigned short v);
};

class tvbDate : public tvbString {
public:
    char buf[11];           /* 0C */

    tvbDate(const char *nm);
    virtual void setValue(const char *) {}

    void setValue(unsigned short date);
};

class tvbTime : public tvbString {
public:
    char buf[9];           /* 0C */

    tvbTime(const char *nm);
    virtual void setValue(const char *) {}

    void setValue(unsigned short time);
};

class tvbAllocString : public tvbString {
public:
    tvbAllocString(const char *nm);
    tvbAllocString(const char *nm, const char *v);
    virtual ~tvbAllocString();
    virtual void setValue(const char *) = 0;
    virtual void clear();
};

class tvbUrlString : public tvbAllocString {
public:
    tvbUrlString(const char *nm);
    tvbUrlString(const char *nm, const char *v);
    virtual void setValue(const char *v);
};

class tvbHtmlString : public tvbAllocString {
public:
    tvbHtmlString(const char *nm);
    tvbHtmlString(const char *nm, const char *v);
    virtual void setValue(const char *v);
};

class tvbMsgString : public tvbAllocString {
public:
    tvbMsgString(const char *nm);
    virtual void setValue(const char *) {}

    void setValue(void *mbk, int msgno);
};

class tvbChecked : public tvbString {
public:
    tvbChecked(const char *nm);

    void setValue(bool on);
};

class tvbSelected : public tvbString {
public:
    tvbSelected(const char *nm);

    void setValue(bool on);
};

#pragma warn .hid

#endif /* GALSESAH_H */
