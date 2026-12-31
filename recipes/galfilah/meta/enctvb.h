/* enctvb.h - Active HTML encoded text-variable (encTvb) class declaration. */
#ifndef ENCTVB_H
#define ENCTVB_H

#include <strstrea.h>
#include <cstring.h>
#include "galacth.h"

void __enctvb();
bool isAbsoluteURL(const char *url);

class encTvb : public tvbDefinition {
public:
    string val;        /* 08 */
    bool dirty;             /* 0C */

    encTvb(const char *nm);
    virtual ~encTvb();
    virtual const char *getValue(const char *nm);
    virtual string getString();
    virtual const char *c_str();
    void remove(unsigned int pos);
    void remove(unsigned int pos, unsigned int n);
    unsigned int length();
    void append(const char *s);
    void assign(const char *s);
    void append(char c);
    void assign(char c);
    void append(unsigned char c);
    void assign(unsigned char c);
    void append(long v);
    void assign(long v);
    void append(unsigned long v);
    void assign(unsigned long v);
    void append(int v);
    void assign(int v);
    void append(unsigned int v);
    void assign(unsigned int v);
    void append(short v);
    void assign(short v);
    void append(unsigned short v);
    void assign(unsigned short v);
    void append(double v);
    void assign(double v);
    void append(const string &s);
    void assign(const string &s);

    virtual encTvb &operator=(const char *s);
    virtual encTvb &operator+=(const char *s);
    virtual encTvb &operator=(char c);
    virtual encTvb &operator+=(char c);
    encTvb &operator=(unsigned char c);
    encTvb &operator+=(unsigned char c);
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
    virtual encTvb &operator=(encTvb &rhs);
    virtual encTvb &operator+=(encTvb &rhs);
};

class encTvbBase : public encTvb {
public:
    string *encVal;    /* 10 */
    bool encodeOn;          /* 14 */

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

    htmlTvb &operator=(const char *s);
    htmlTvb &operator+=(const char *s);
    htmlTvb &operator=(char c);
    htmlTvb &operator+=(char c);
    htmlTvb &operator=(unsigned char c);
    htmlTvb &operator+=(unsigned char c);
    htmlTvb &operator=(const string &s);
    htmlTvb &operator+=(const string &s);
    htmlTvb &operator=(long v);
    htmlTvb &operator+=(long v);
    htmlTvb &operator=(unsigned long v);
    htmlTvb &operator+=(unsigned long v);
    htmlTvb &operator=(int v);
    htmlTvb &operator+=(int v);
    htmlTvb &operator=(unsigned int v);
    htmlTvb &operator+=(unsigned int v);
    htmlTvb &operator=(short v);
    htmlTvb &operator+=(short v);
    htmlTvb &operator=(unsigned short v);
    htmlTvb &operator+=(unsigned short v);
    htmlTvb &operator=(double v);
    htmlTvb &operator+=(double v);
    htmlTvb &operator=(encTvb &rhs);
    htmlTvb &operator+=(encTvb &rhs);
};

class urlTvb : public encTvbBase {
public:
    urlTvb(const char *nm);
    virtual ~urlTvb();
    virtual const char *encode();

    urlTvb &operator=(const char *s);
    urlTvb &operator+=(const char *s);
    urlTvb &operator=(char c);
    urlTvb &operator+=(char c);
    urlTvb &operator=(unsigned char c);
    urlTvb &operator+=(unsigned char c);
    urlTvb &operator=(const string &s);
    urlTvb &operator+=(const string &s);
    urlTvb &operator=(long v);
    urlTvb &operator+=(long v);
    urlTvb &operator=(unsigned long v);
    urlTvb &operator+=(unsigned long v);
    urlTvb &operator=(int v);
    urlTvb &operator+=(int v);
    urlTvb &operator=(unsigned int v);
    urlTvb &operator+=(unsigned int v);
    urlTvb &operator=(short v);
    urlTvb &operator+=(short v);
    urlTvb &operator=(unsigned short v);
    urlTvb &operator+=(unsigned short v);
    urlTvb &operator=(double v);
    urlTvb &operator+=(double v);
    urlTvb &operator=(encTvb &rhs);
    urlTvb &operator+=(encTvb &rhs);
};

class htmlLinkTvb : public htmlTvb {
public:
    string fmtStr;     /* 18 */
    bool linkifyOn;         /* 1C */

    htmlLinkTvb(const char *nm, const char *fmt);
    virtual ~htmlLinkTvb();
    virtual void setLinkify(bool on);
    virtual const char *encode();

    htmlLinkTvb &operator=(const char *s);
    htmlLinkTvb &operator+=(const char *s);
    htmlLinkTvb &operator=(char c);
    htmlLinkTvb &operator+=(char c);
    htmlLinkTvb &operator=(unsigned char c);
    htmlLinkTvb &operator+=(unsigned char c);
    htmlLinkTvb &operator=(const string &s);
    htmlLinkTvb &operator+=(const string &s);
    htmlLinkTvb &operator=(long v);
    htmlLinkTvb &operator+=(long v);
    htmlLinkTvb &operator=(unsigned long v);
    htmlLinkTvb &operator+=(unsigned long v);
    htmlLinkTvb &operator=(int v);
    htmlLinkTvb &operator+=(int v);
    htmlLinkTvb &operator=(unsigned int v);
    htmlLinkTvb &operator+=(unsigned int v);
    htmlLinkTvb &operator=(short v);
    htmlLinkTvb &operator+=(short v);
    htmlLinkTvb &operator=(unsigned short v);
    htmlLinkTvb &operator+=(unsigned short v);
    htmlLinkTvb &operator=(double v);
    htmlLinkTvb &operator+=(double v);
    htmlLinkTvb &operator=(encTvb &rhs);
    htmlLinkTvb &operator+=(encTvb &rhs);
};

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
