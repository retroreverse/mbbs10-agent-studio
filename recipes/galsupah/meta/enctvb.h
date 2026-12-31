/* enctvb.h - Active HTML encoded text-variable (encTvb) class declaration. */
#ifndef ENCTVB_H
#define ENCTVB_H

#include <cstring.h>
#include <strstrea.h>
#include "galacth.h"

void __enctvb();

unsigned char hasScheme(const char *s);
string htmlEnc(const string &s);
string urlEnc(const string &s);
string urlDec(const string &s);
string htmlLinkify(const string &src, const string &fmt);

typedef class basicTvb enctvbBase;

class basicTvb : public tvbDefinition {
public:
    string val;             /* 08 */
    unsigned char dirty;    /* 0C */

    basicTvb(const char *nm);
    virtual ~basicTvb();
    virtual const char *getValue(const char *nm);
    virtual string getString();
    virtual const char *c_str();

    string&remove(unsigned int pos, unsigned int n);
    string&remove(unsigned int pos);
    unsigned int length();

    virtual enctvbBase &operator=(const char *s);
    virtual enctvbBase &operator+=(const char *s);
    virtual enctvbBase &operator=(char c);
    virtual enctvbBase &operator+=(char c);
    virtual enctvbBase &operator=(const string &s);
    virtual enctvbBase &operator+=(const string &s);
    virtual enctvbBase &operator=(long v);
    virtual enctvbBase &operator+=(long v);
    virtual enctvbBase &operator=(unsigned long v);
    virtual enctvbBase &operator+=(unsigned long v);
    virtual enctvbBase &operator=(int v);
    virtual enctvbBase &operator+=(int v);
    virtual enctvbBase &operator=(unsigned int v);
    virtual enctvbBase &operator+=(unsigned int v);
    virtual enctvbBase &operator=(short v);
    virtual enctvbBase &operator+=(short v);
    virtual enctvbBase &operator=(unsigned short v);
    virtual enctvbBase &operator+=(unsigned short v);
    virtual enctvbBase &operator=(double v);
    virtual enctvbBase &operator+=(double v);
    virtual enctvbBase &operator=(enctvbBase &rhs);
    virtual enctvbBase &operator+=(enctvbBase &rhs);

protected:
    void set(const char *s);
    void append(const char *s);
    void set(char c);
    void append(char c);
    void set(const string &s);
    void append(const string &s);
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
};

typedef class encodedTvb enctvbEnc;

class encodedTvb : public enctvbBase {
public:
    string *encodedVal;     /* 10 */
    unsigned char encodeOn; /* 14 */

    encodedTvb(const char *nm);
    virtual ~encodedTvb();
    virtual const char *getValue(const char *nm);
    virtual const char *encode() = 0;

    void setEncode(unsigned char on);
};

typedef class htmlEncodedTvb enctvbHtml;

class htmlEncodedTvb : public enctvbEnc {
public:
    htmlEncodedTvb(const char *nm);
    virtual ~htmlEncodedTvb();
    virtual const char *encode();

    virtual enctvbHtml &operator=(const char *s);
    virtual enctvbHtml &operator+=(const char *s);
    virtual enctvbHtml &operator=(char c);
    virtual enctvbHtml &operator+=(char c);
    virtual enctvbHtml &operator=(const string &s);
    virtual enctvbHtml &operator+=(const string &s);
    virtual enctvbHtml &operator=(long v);
    virtual enctvbHtml &operator+=(long v);
    virtual enctvbHtml &operator=(unsigned long v);
    virtual enctvbHtml &operator+=(unsigned long v);
    virtual enctvbHtml &operator=(int v);
    virtual enctvbHtml &operator+=(int v);
    virtual enctvbHtml &operator=(unsigned int v);
    virtual enctvbHtml &operator+=(unsigned int v);
    virtual enctvbHtml &operator=(short v);
    virtual enctvbHtml &operator+=(short v);
    virtual enctvbHtml &operator=(unsigned short v);
    virtual enctvbHtml &operator+=(unsigned short v);
    virtual enctvbHtml &operator=(double v);
    virtual enctvbHtml &operator+=(double v);
    virtual enctvbHtml &operator=(enctvbBase &rhs);
    virtual enctvbHtml &operator+=(enctvbBase &rhs);
};

typedef class urlEncodedTvb enctvbUrl;

class urlEncodedTvb : public enctvbEnc {
public:
    urlEncodedTvb(const char *nm);
    virtual ~urlEncodedTvb();
    virtual const char *encode();

    virtual enctvbUrl &operator=(const char *s);
    virtual enctvbUrl &operator+=(const char *s);
    virtual enctvbUrl &operator=(char c);
    virtual enctvbUrl &operator+=(char c);
    virtual enctvbUrl &operator=(const string &s);
    virtual enctvbUrl &operator+=(const string &s);
    virtual enctvbUrl &operator=(long v);
    virtual enctvbUrl &operator+=(long v);
    virtual enctvbUrl &operator=(unsigned long v);
    virtual enctvbUrl &operator+=(unsigned long v);
    virtual enctvbUrl &operator=(int v);
    virtual enctvbUrl &operator+=(int v);
    virtual enctvbUrl &operator=(unsigned int v);
    virtual enctvbUrl &operator+=(unsigned int v);
    virtual enctvbUrl &operator=(short v);
    virtual enctvbUrl &operator+=(short v);
    virtual enctvbUrl &operator=(unsigned short v);
    virtual enctvbUrl &operator+=(unsigned short v);
    virtual enctvbUrl &operator=(double v);
    virtual enctvbUrl &operator+=(double v);
    virtual enctvbUrl &operator=(enctvbBase &rhs);
    virtual enctvbUrl &operator+=(enctvbBase &rhs);
};

typedef class linkedHtmlEncodedTvb enctvbLink;

class linkedHtmlEncodedTvb : public enctvbHtml {
public:
    string fmt;             /* 18 */
    unsigned char hasFmt;   /* 1C */

    linkedHtmlEncodedTvb(const char *nm, const char *f);
    virtual ~linkedHtmlEncodedTvb();
    void setFormat(unsigned char on);
    virtual const char *encode();

    virtual enctvbLink &operator=(const char *s);
    virtual enctvbLink &operator+=(const char *s);
    virtual enctvbLink &operator=(char c);
    virtual enctvbLink &operator+=(char c);
    virtual enctvbLink &operator=(const string &s);
    virtual enctvbLink &operator+=(const string &s);
    virtual enctvbLink &operator=(long v);
    virtual enctvbLink &operator+=(long v);
    virtual enctvbLink &operator=(unsigned long v);
    virtual enctvbLink &operator+=(unsigned long v);
    virtual enctvbLink &operator=(int v);
    virtual enctvbLink &operator+=(int v);
    virtual enctvbLink &operator=(unsigned int v);
    virtual enctvbLink &operator+=(unsigned int v);
    virtual enctvbLink &operator=(short v);
    virtual enctvbLink &operator+=(short v);
    virtual enctvbLink &operator=(unsigned short v);
    virtual enctvbLink &operator+=(unsigned short v);
    virtual enctvbLink &operator=(double v);
    virtual enctvbLink &operator+=(double v);
    virtual enctvbLink &operator=(enctvbBase &rhs);
    virtual enctvbLink &operator+=(enctvbBase &rhs);
};

class galTimer {
public:
    unsigned long dur;      /* 00 */
    unsigned long rem;      /* 04 */
    unsigned long start;    /* 08 */

    galTimer();
    galTimer(unsigned long ms);
    void set(unsigned long ms);
    unsigned char begin();
    unsigned char check();
    void reset();
};

#endif /* ENCTVB_H */
