/* enctvb.h - Active HTML encoded text-variable (encTvb) class declaration. */
#ifdef WEB_FORMATTING
#ifndef WEBXRF_H
#define WEBXRF_H

#include "galacth.h"
#include "wgserver.h"

char *linkURLs(char *text, char *target = "\" TARGET = \"_top\">");
char *findURL(char *s);
short isAnsiSeq(char *start, char *pos);
const char *htmlEncode(const char *s);
char *formatURL(char *start, char *url, char *target);
int urlLen(char *s);
void prependHttp(char *s);
short isUrlChar(char c);
char *findPrefix(char *s, char *pfx);
char *plusToSpace(char *s);
char *spaceToPlus(char *s);
struct usracc *getUserAcc(char *uid);
void switchToUser(char *uid);
void restoreUser(char *uid);
char *getCookie(char *name, acthSession *sess);
void setCookie(char *name, char *val, char *expires, char *path, char *domain,
               short secure, acthSession *sess);
char *bslashToPct(char *s);
char *pctToBslash(char *s);
int hexToInt(char *s);
int getBrowserType(char *ua);
long getBrowserVer(char *ua);
int isAbsOrSlash(char *s);
short isBreakChar(char c);
short isHtmlTagChar(char *s);
short isTagFollow(char *s);
short isCrOrLf(char c);
const char *textToHtml(char *s, short wrap, short para);
const char *htmlChar(char c);
bool allInRange(unsigned char lo, unsigned char hi, char *s);
bool hasScheme(char *s);

#endif

#endif
#ifndef WEB_FORMATTING
#ifndef ENCTVB_H
#define ENCTVB_H
#define encTvb basicTvb
#define encTvbBase encodedTvb
#define htmlTvb htmlEncodedTvb
#define urlTvb urlEncodedTvb
#define htmlLinkTvb linkedHtmlEncodedTvb


#include <strstrea.h>
#include <cstring.h>
#include "galacth.h"

void __enctvb();

void __enctvb();

string urlEncode(const string &s);
bool needUrlEncode(char c);
string linkify(const string &s, const string &fmtStr);
string urlDecode(const string &s);
char hexDigit(char c);
string htmlEncode(const string &s);

#pragma warn -hid

class encTvb : public tvbDefinition {
public:
    string val;             
    bool dirty;             

    encTvb(const char *nm);
    virtual ~encTvb();
    virtual const char *getValue(const char *nm);
    virtual string getString();
    virtual const char *c_str();
    void remove(unsigned int pos);
    void remove(unsigned int pos, unsigned int n);
    unsigned int length();
    void assign(const char *s);
    void append(const char *s);
    void assign(char c);
    void append(char c);
    void assign(const string &s);
    void append(const string &s);
    void assign(long v);
    void append(long v);
    void assign(unsigned long v);
    void append(unsigned long v);
    void assign(int v);
    void append(int v);
    void assign(unsigned int v);
    void append(unsigned int v);
    void assign(short v);
    void append(short v);
    void assign(unsigned short v);
    void append(unsigned short v);
    void assign(double v);
    void append(double v);

    virtual encTvb &operator=(const char *s);
    virtual encTvb &operator+=(const char *s);
    virtual encTvb &operator=(char c);
    virtual encTvb &operator+=(char c);
    virtual encTvb &operator=(const string &s);
    virtual encTvb &operator+=(const string &s);
    virtual encTvb &operator=(long v);
    virtual encTvb &operator+=(long v);
    virtual encTvb &operator=(unsigned long v);
    virtual encTvb &operator+=(unsigned long v);
    virtual encTvb &operator=(int v);
    virtual encTvb &operator+=(int v);
    virtual encTvb &operator=(unsigned int v);
    virtual encTvb &operator+=(unsigned int v);
    virtual encTvb &operator=(short v);
    virtual encTvb &operator+=(short v);
    virtual encTvb &operator=(unsigned short v);
    virtual encTvb &operator+=(unsigned short v);
    virtual encTvb &operator=(double v);
    virtual encTvb &operator+=(double v);
    virtual encTvb &operator=(encTvb &other);
    virtual encTvb &operator+=(encTvb &other);
};

class encTvbBase : public encTvb {
public:
    string *encVal;         
    bool encodeOn;           

    encTvbBase(const char *nm);
    virtual ~encTvbBase();
    void setEncode(bool on);
    virtual const char *getValue(const char *nm);
    virtual const char *encode() = 0;
};

class htmlTvb : public encTvbBase {
public:
    htmlTvb(const char *nm);
    virtual ~htmlTvb();
    virtual const char *encode();

    virtual encTvb &operator=(const char *s);
    virtual encTvb &operator+=(const char *s);
    virtual encTvb &operator=(char c);
    virtual encTvb &operator+=(char c);
    virtual encTvb &operator=(const string &s);
    virtual encTvb &operator+=(const string &s);
    virtual encTvb &operator=(long v);
    virtual encTvb &operator+=(long v);
    virtual encTvb &operator=(unsigned long v);
    virtual encTvb &operator+=(unsigned long v);
    virtual encTvb &operator=(int v);
    virtual encTvb &operator+=(int v);
    virtual encTvb &operator=(unsigned int v);
    virtual encTvb &operator+=(unsigned int v);
    virtual encTvb &operator=(short v);
    virtual encTvb &operator+=(short v);
    virtual encTvb &operator=(unsigned short v);
    virtual encTvb &operator+=(unsigned short v);
    virtual encTvb &operator=(double v);
    virtual encTvb &operator+=(double v);
    virtual encTvb &operator=(encTvb &other);
    virtual encTvb &operator+=(encTvb &other);
};

class urlTvb : public encTvbBase {
public:
    urlTvb(const char *nm);
    virtual ~urlTvb();
    virtual const char *encode();

    virtual encTvb &operator=(const char *s);
    virtual encTvb &operator+=(const char *s);
    virtual encTvb &operator=(char c);
    virtual encTvb &operator+=(char c);
    virtual encTvb &operator=(const string &s);
    virtual encTvb &operator+=(const string &s);
    virtual encTvb &operator=(long v);
    virtual encTvb &operator+=(long v);
    virtual encTvb &operator=(unsigned long v);
    virtual encTvb &operator+=(unsigned long v);
    virtual encTvb &operator=(int v);
    virtual encTvb &operator+=(int v);
    virtual encTvb &operator=(unsigned int v);
    virtual encTvb &operator+=(unsigned int v);
    virtual encTvb &operator=(short v);
    virtual encTvb &operator+=(short v);
    virtual encTvb &operator=(unsigned short v);
    virtual encTvb &operator+=(unsigned short v);
    virtual encTvb &operator=(double v);
    virtual encTvb &operator+=(double v);
    virtual encTvb &operator=(encTvb &other);
    virtual encTvb &operator+=(encTvb &other);
};

class htmlLinkTvb : public htmlTvb {
public:
    string fmtStr;          
    bool linkifyOn;       

    htmlLinkTvb(const char *nm, const char *tgt);
    virtual ~htmlLinkTvb();
    void setLinkify(bool on);
    virtual const char *encode();

    virtual encTvb &operator=(const char *s);
    virtual encTvb &operator+=(const char *s);
    virtual encTvb &operator=(char c);
    virtual encTvb &operator+=(char c);
    virtual encTvb &operator=(const string &s);
    virtual encTvb &operator+=(const string &s);
    virtual encTvb &operator=(long v);
    virtual encTvb &operator+=(long v);
    virtual encTvb &operator=(unsigned long v);
    virtual encTvb &operator+=(unsigned long v);
    virtual encTvb &operator=(int v);
    virtual encTvb &operator+=(int v);
    virtual encTvb &operator=(unsigned int v);
    virtual encTvb &operator+=(unsigned int v);
    virtual encTvb &operator=(short v);
    virtual encTvb &operator+=(short v);
    virtual encTvb &operator=(unsigned short v);
    virtual encTvb &operator+=(unsigned short v);
    virtual encTvb &operator=(double v);
    virtual encTvb &operator+=(double v);
    virtual encTvb &operator=(encTvb &other);
    virtual encTvb &operator+=(encTvb &other);
};

#pragma warn .hid

class timer {
public:
    unsigned long slice;    /* 00 */
    unsigned long carry;    /* 04 */
    unsigned long startVal; /* 08 */

    timer();
    timer(long ms);
    void set(long ms);
    bool start();
    bool check();
    void reset();
};

#endif /* ENCTVB_H */

#endif
