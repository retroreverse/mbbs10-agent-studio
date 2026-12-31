/* enctvb.h - Active HTML encoded text-variable (encTvb) class declaration. */
#ifndef ENCTVB_H
#define ENCTVB_H

#include <strstrea.h>
#include "galacth.h"
#include "wgserver.h"
#include <cstring.h>

void __enctvb();

string urlEncode(const string &s);
bool needsUrlEncode(char c);
string linkUrls(const string &s, const string &target);
string urlDecode(const string &s);
char hexDigit(char c);
string htmlEncode(const string &s);

#pragma warn -hid

class tvbEncString : public tvbDefinition {
public:
    string val;             /* 08 */
    bool dirty;             /* 0C */

    tvbEncString(const char *nm);
    virtual ~tvbEncString();
    virtual const char *getValue(const char *nm);
    virtual operator string();
    virtual const char *c_str();
    string &remove(unsigned int pos);
    void remove(unsigned int pos, unsigned int n);
    unsigned int length();
    void append(const char *s);
    void assign(const char *s);
    void append(char c);
    void assign(char c);
    void append(const string &s);
    void assign(const string &s);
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

    virtual tvbEncString &operator=(const char *s);
    virtual tvbEncString &operator+=(const char *s);
    virtual tvbEncString &operator=(char c);
    virtual tvbEncString &operator+=(char c);
    virtual tvbEncString &operator=(const string &s);
    virtual tvbEncString &operator+=(const string &s);
    virtual tvbEncString &operator=(long v);
    virtual tvbEncString &operator+=(long v);
    virtual tvbEncString &operator=(unsigned long v);
    virtual tvbEncString &operator+=(unsigned long v);
    virtual tvbEncString &operator=(int v);
    virtual tvbEncString &operator+=(int v);
    virtual tvbEncString &operator=(unsigned int v);
    virtual tvbEncString &operator+=(unsigned int v);
    virtual tvbEncString &operator=(short v);
    virtual tvbEncString &operator+=(short v);
    virtual tvbEncString &operator=(unsigned short v);
    virtual tvbEncString &operator+=(unsigned short v);
    virtual tvbEncString &operator=(double v);
    virtual tvbEncString &operator+=(double v);
    virtual tvbEncString &operator=(tvbEncString &other);
    virtual tvbEncString &operator+=(tvbEncString &other);
};

class tvbEncCached : public tvbEncString {
public:
    string *encVal;         /* 10 */
    bool enabled;           /* 14 */

    tvbEncCached(const char *nm);
    virtual ~tvbEncCached();
    void enable(bool on);
    virtual const char *getValue(const char *nm);
    virtual const char *encode() = 0;
};

class tvbHtmlEnc : public tvbEncCached {
public:
    tvbHtmlEnc(const char *nm);
    virtual ~tvbHtmlEnc();
    virtual const char *encode();

    virtual tvbEncString &operator=(const char *s);
    virtual tvbEncString &operator+=(const char *s);
    virtual tvbEncString &operator=(char c);
    virtual tvbEncString &operator+=(char c);
    virtual tvbEncString &operator=(const string &s);
    virtual tvbEncString &operator+=(const string &s);
    virtual tvbEncString &operator=(long v);
    virtual tvbEncString &operator+=(long v);
    virtual tvbEncString &operator=(unsigned long v);
    virtual tvbEncString &operator+=(unsigned long v);
    virtual tvbEncString &operator=(int v);
    virtual tvbEncString &operator+=(int v);
    virtual tvbEncString &operator=(unsigned int v);
    virtual tvbEncString &operator+=(unsigned int v);
    virtual tvbEncString &operator=(short v);
    virtual tvbEncString &operator+=(short v);
    virtual tvbEncString &operator=(unsigned short v);
    virtual tvbEncString &operator+=(unsigned short v);
    virtual tvbEncString &operator=(double v);
    virtual tvbEncString &operator+=(double v);
    virtual tvbEncString &operator=(tvbEncString &other);
    virtual tvbEncString &operator+=(tvbEncString &other);
};

class tvbUrlEnc : public tvbEncCached {
public:
    tvbUrlEnc(const char *nm);
    virtual ~tvbUrlEnc();
    virtual const char *encode();

    virtual tvbEncString &operator=(const char *s);
    virtual tvbEncString &operator+=(const char *s);
    virtual tvbEncString &operator=(char c);
    virtual tvbEncString &operator+=(char c);
    virtual tvbEncString &operator=(const string &s);
    virtual tvbEncString &operator+=(const string &s);
    virtual tvbEncString &operator=(long v);
    virtual tvbEncString &operator+=(long v);
    virtual tvbEncString &operator=(unsigned long v);
    virtual tvbEncString &operator+=(unsigned long v);
    virtual tvbEncString &operator=(int v);
    virtual tvbEncString &operator+=(int v);
    virtual tvbEncString &operator=(unsigned int v);
    virtual tvbEncString &operator+=(unsigned int v);
    virtual tvbEncString &operator=(short v);
    virtual tvbEncString &operator+=(short v);
    virtual tvbEncString &operator=(unsigned short v);
    virtual tvbEncString &operator+=(unsigned short v);
    virtual tvbEncString &operator=(double v);
    virtual tvbEncString &operator+=(double v);
    virtual tvbEncString &operator=(tvbEncString &other);
    virtual tvbEncString &operator+=(tvbEncString &other);
};

class tvbLinkEnc : public tvbHtmlEnc {
public:
    string target;          /* 18 */
    bool linkEnabled;       /* 1C */

    tvbLinkEnc(const char *nm, const char *tgt);
    virtual ~tvbLinkEnc();
    void enableLinks(bool on);
    virtual const char *encode();

    virtual tvbEncString &operator=(const char *s);
    virtual tvbEncString &operator+=(const char *s);
    virtual tvbEncString &operator=(char c);
    virtual tvbEncString &operator+=(char c);
    virtual tvbEncString &operator=(const string &s);
    virtual tvbEncString &operator+=(const string &s);
    virtual tvbEncString &operator=(long v);
    virtual tvbEncString &operator+=(long v);
    virtual tvbEncString &operator=(unsigned long v);
    virtual tvbEncString &operator+=(unsigned long v);
    virtual tvbEncString &operator=(int v);
    virtual tvbEncString &operator+=(int v);
    virtual tvbEncString &operator=(unsigned int v);
    virtual tvbEncString &operator+=(unsigned int v);
    virtual tvbEncString &operator=(short v);
    virtual tvbEncString &operator+=(short v);
    virtual tvbEncString &operator=(unsigned short v);
    virtual tvbEncString &operator+=(unsigned short v);
    virtual tvbEncString &operator=(double v);
    virtual tvbEncString &operator+=(double v);
    virtual tvbEncString &operator=(tvbEncString &other);
    virtual tvbEncString &operator+=(tvbEncString &other);
};

#pragma warn .hid

#endif /* ENCTVB_H */
