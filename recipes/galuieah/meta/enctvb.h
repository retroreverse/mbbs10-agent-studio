/* enctvb.h - Active HTML encoded text-variable (encTvb) class declaration. */
#ifndef ENCTVB_H
#define ENCTVB_H

#include <cstring.h>
#include <strstrea.h>
#include "galacth.h"

void __enctvb();

unsigned char hasScheme(const char *s);
string htmlEnc(const string &s);
bool needUrlEnc(char c);
char hexVal(char c);
string urlEnc(const string &s);
string urlDec(const string &s);
string htmlLinkify(const string &src, const string &fmt);

class enctvbBase : public tvbDefinition {
public:
    string val;             /* 08 */
    unsigned char dirty;    /* 0C */

    enctvbBase(const char *nm);
    virtual ~enctvbBase();
    virtual const char *getValue(const char *nm);
    virtual string getString();
    virtual const char *c_str();

    void remove(unsigned int pos, unsigned int n);
    string &remove(unsigned int pos);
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
    void set(int v);
    void append(int v);
    void set(unsigned int v);
    void append(unsigned int v);
    void set(long v);
    void append(long v);
    void set(unsigned long v);
    void append(unsigned long v);
    void set(short v);
    void append(short v);
    void set(unsigned short v);
    void append(unsigned short v);
    void set(double v);
    void append(double v);
};

class enctvbEnc : public enctvbBase {
public:
    string *encodedVal;     /* 10 */
    unsigned char encodeOn; /* 14 */

    enctvbEnc(const char *nm);
    virtual ~enctvbEnc();
    virtual const char *getValue(const char *nm);
    virtual const char *encode() = 0;

    void setEncode(unsigned char on);
};

class enctvbHtml : public enctvbEnc {
public:
    enctvbHtml(const char *nm);
    virtual ~enctvbHtml();
    virtual const char *encode();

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
};

class enctvbUrl : public enctvbEnc {
public:
    enctvbUrl(const char *nm);
    virtual ~enctvbUrl();
    virtual const char *encode();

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
};

class enctvbLink : public enctvbHtml {
public:
    string fmt;             /* 18 */
    unsigned char hasFmt;   /* 1C */

    enctvbLink(const char *nm, const char *f);
    virtual ~enctvbLink();
    void setLinks(unsigned char on);
    virtual const char *encode();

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
