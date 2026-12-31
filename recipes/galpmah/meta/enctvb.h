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
struct usracc *getUserAcct(const char *uid);
void impersonateUser(const char *uid);
void restoreUser(const char *uid);
char *getCookie(const char *name, acthSession *sess);
void setCookie(const char *name, const char *val, const char *expires, const char *path, const char *domain,
               short secure, acthSession *sess);
char *bslashToPct(char *s);
char *pctToBslash(char *s);
int hexToInt(char *s);
int getBrowserType(char *ua);
long getBrowserVer(char *ua);
int isAbsOrSlash(char *s);
short isHtmlBreakChar(char c);
short isHtmlTagChar(char *s);
short isTagFollow(char *s);
short isHtmlLineEnd(char c);
const char *htmlFormatStr(const char *s, short wrap, short para);
const char *htmlEscapeChar(char c);
unsigned char checkCharRange(char lo, char hi, const char *s);
bool hasScheme(char *s);

#endif

#endif
#ifndef WEB_FORMATTING
#define tvbString basicTvb
#define tvbEncString encodedTvb
#define htmlTvb htmlEncodedTvb
#define urlTvb urlEncodedTvb
#define linkHtmlTvb linkedHtmlEncodedTvb
#ifndef ENCTVB_H
#define ENCTVB_H
#ifdef USE_WEB_LINKS
char *linkURLs(char *text, char *target = "\" TARGET = \"_top\">");
#endif

#pragma warn -hid

void __enctvb();

string urlEncodeStr(const string &s);
bool isUrlUnsafeChar(char c);
string linkifyHtmlStr(const string &s, const string &target);
string urlDecode(const string &s);
char hexDigitVal(char c);
string htmlEscapeStr(const string &s);

#pragma warn -hid

class tvbString : public tvbDefinition {
public:
    string str;             
    bool dirty;             

    tvbString(const char *nm);
    virtual ~tvbString();
    virtual const char *getValue(const char *nm);
    virtual operator string();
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

    virtual tvbString &operator=(const char *s);
    virtual tvbString &operator+=(const char *s);
    virtual tvbString &operator=(char c);
    virtual tvbString &operator+=(char c);
    virtual tvbString &operator=(const string &s);
    virtual tvbString &operator+=(const string &s);
    virtual tvbString &operator=(long v);
    virtual tvbString &operator+=(long v);
    virtual tvbString &operator=(unsigned long v);
    virtual tvbString &operator+=(unsigned long v);
    virtual tvbString &operator=(int v);
    virtual tvbString &operator+=(int v);
    virtual tvbString &operator=(unsigned int v);
    virtual tvbString &operator+=(unsigned int v);
    virtual tvbString &operator=(short v);
    virtual tvbString &operator+=(short v);
    virtual tvbString &operator=(unsigned short v);
    virtual tvbString &operator+=(unsigned short v);
    virtual tvbString &operator=(double v);
    virtual tvbString &operator+=(double v);
    virtual tvbString &operator=(tvbString &other);
    virtual tvbString &operator+=(tvbString &other);
};

class tvbEncString : public tvbString {
public:
    string *encStr;         
    bool encode;           

    tvbEncString(const char *nm);
    virtual ~tvbEncString();
    void setEncode(bool on);
    virtual const char *getValue(const char *nm);
    virtual const char *encodeValue() = 0;
};

class htmlTvb : public tvbEncString {
public:
    htmlTvb(const char *nm);
    virtual ~htmlTvb();
    virtual const char *encodeValue();

    virtual tvbString &operator=(const char *s);
    virtual tvbString &operator+=(const char *s);
    virtual tvbString &operator=(char c);
    virtual tvbString &operator+=(char c);
    virtual tvbString &operator=(const string &s);
    virtual tvbString &operator+=(const string &s);
    virtual tvbString &operator=(long v);
    virtual tvbString &operator+=(long v);
    virtual tvbString &operator=(unsigned long v);
    virtual tvbString &operator+=(unsigned long v);
    virtual tvbString &operator=(int v);
    virtual tvbString &operator+=(int v);
    virtual tvbString &operator=(unsigned int v);
    virtual tvbString &operator+=(unsigned int v);
    virtual tvbString &operator=(short v);
    virtual tvbString &operator+=(short v);
    virtual tvbString &operator=(unsigned short v);
    virtual tvbString &operator+=(unsigned short v);
    virtual tvbString &operator=(double v);
    virtual tvbString &operator+=(double v);
    virtual tvbString &operator=(tvbString &other);
    virtual tvbString &operator+=(tvbString &other);
};

class urlTvb : public tvbEncString {
public:
    urlTvb(const char *nm);
    virtual ~urlTvb();
    virtual const char *encodeValue();

    virtual tvbString &operator=(const char *s);
    virtual tvbString &operator+=(const char *s);
    virtual tvbString &operator=(char c);
    virtual tvbString &operator+=(char c);
    virtual tvbString &operator=(const string &s);
    virtual tvbString &operator+=(const string &s);
    virtual tvbString &operator=(long v);
    virtual tvbString &operator+=(long v);
    virtual tvbString &operator=(unsigned long v);
    virtual tvbString &operator+=(unsigned long v);
    virtual tvbString &operator=(int v);
    virtual tvbString &operator+=(int v);
    virtual tvbString &operator=(unsigned int v);
    virtual tvbString &operator+=(unsigned int v);
    virtual tvbString &operator=(short v);
    virtual tvbString &operator+=(short v);
    virtual tvbString &operator=(unsigned short v);
    virtual tvbString &operator+=(unsigned short v);
    virtual tvbString &operator=(double v);
    virtual tvbString &operator+=(double v);
    virtual tvbString &operator=(tvbString &other);
    virtual tvbString &operator+=(tvbString &other);
};

class linkHtmlTvb : public htmlTvb {
public:
    string target;          
    bool linkUrls;       

    linkHtmlTvb(const char *nm, const char *tgt);
    virtual ~linkHtmlTvb();
    void setLinkUrls(bool on);
    virtual const char *encodeValue();

    virtual tvbString &operator=(const char *s);
    virtual tvbString &operator+=(const char *s);
    virtual tvbString &operator=(char c);
    virtual tvbString &operator+=(char c);
    virtual tvbString &operator=(const string &s);
    virtual tvbString &operator+=(const string &s);
    virtual tvbString &operator=(long v);
    virtual tvbString &operator+=(long v);
    virtual tvbString &operator=(unsigned long v);
    virtual tvbString &operator+=(unsigned long v);
    virtual tvbString &operator=(int v);
    virtual tvbString &operator+=(int v);
    virtual tvbString &operator=(unsigned int v);
    virtual tvbString &operator+=(unsigned int v);
    virtual tvbString &operator=(short v);
    virtual tvbString &operator+=(short v);
    virtual tvbString &operator=(unsigned short v);
    virtual tvbString &operator+=(unsigned short v);
    virtual tvbString &operator=(double v);
    virtual tvbString &operator+=(double v);
    virtual tvbString &operator=(tvbString &other);
    virtual tvbString &operator+=(tvbString &other);
};

#pragma warn .hid

struct usracc *getUserAcct(const char *uid);
void impersonateUser(const char *uid);
void restoreUser(const char *uid);
char *getCookie(const char *name, acthSession *sess);
void setCookie(const char *name, const char *val, const char *expires, const char *path, const char *domain, short secure, acthSession *sess);
const char *htmlFormatStr(const char *s, short brkWords, short pre);
unsigned char checkCharRange(char minc, char maxc, const char *s);

#endif

#endif
