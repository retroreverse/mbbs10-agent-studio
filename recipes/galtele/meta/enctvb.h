/* enctvb.h - Active HTML encoded text-variable (encTvb) class declaration. */
#ifndef ENCTVB_H
#define ENCTVB_H

#include "galacth.h"
#include <cstring.h>

class htmlTvb : public tvbDefinition {
public:
    string val;         /* 08 */
    char dirty;         /* 0C */

    htmlTvb(const char *nm);
    virtual ~htmlTvb();
    virtual const char *getValue(const char *nm);
    virtual string getString();
    virtual const char *c_str();
    virtual htmlTvb &operator=(const char *s);
    virtual htmlTvb &operator<<(const char *s);
    virtual htmlTvb &operator=(char c);
    virtual htmlTvb &operator<<(char c);
    virtual htmlTvb &operator=(const string &s);
    virtual htmlTvb &operator<<(const string &s);
    virtual htmlTvb &operator=(int v);
    virtual htmlTvb &operator<<(int v);
    virtual htmlTvb &operator=(unsigned int v);
    virtual htmlTvb &operator<<(unsigned int v);
    virtual htmlTvb &operator=(long v);
    virtual htmlTvb &operator<<(long v);
    virtual htmlTvb &operator=(unsigned long v);
    virtual htmlTvb &operator<<(unsigned long v);
    virtual htmlTvb &operator=(short v);
    virtual htmlTvb &operator<<(short v);
    virtual htmlTvb &operator=(unsigned short v);
    virtual htmlTvb &operator<<(unsigned short v);
    virtual htmlTvb &operator=(double v);
    virtual htmlTvb &operator<<(double v);
    virtual htmlTvb &operator=(htmlTvb &other);
    virtual htmlTvb &operator<<(htmlTvb &other);

    void remove(size_t pos);
    void remove(size_t pos, size_t n);
    size_t length();

protected:
    void appendStr(const char *s);
    void assignStr(const char *s);
    void appendStr(const string &s);
    void assignStr(const string &s);
    void appendChar(char c);
    void assignChar(char c);
    void appendInt(int v);
    void assignInt(int v);
    void appendUInt(unsigned int v);
    void assignUInt(unsigned int v);
    void appendLong(long v);
    void assignLong(long v);
    void appendULong(unsigned long v);
    void assignULong(unsigned long v);
    void appendShort(short v);
    void assignShort(short v);
    void appendUShort(unsigned short v);
    void assignUShort(unsigned short v);
    void appendDouble(double v);
    void assignDouble(double v);
};

class encodedTvb : public htmlTvb {
public:
    string *encVal;     /* 10 */
    char encFlag;       /* 14 */

    encodedTvb(const char *nm);
    virtual ~encodedTvb();
    virtual const char *getValue(const char *nm);
    virtual const char *encode() = 0;

    void setEncode(char on);
};

class htmlEncodedTvb : public encodedTvb {
public:
    htmlEncodedTvb(const char *nm);
    virtual ~htmlEncodedTvb();
    virtual const char *encode();
};

class urlEncodedTvb : public encodedTvb {
public:
    urlEncodedTvb(const char *nm);
    virtual ~urlEncodedTvb();
    virtual const char *encode();
};

class linkedTvb : public htmlEncodedTvb {
public:
    string target;      /* 18 */
    char linkFlag;      /* 1C */

    linkedTvb(const char *nm, const char *tgt);
    virtual ~linkedTvb();
    virtual const char *encode();

    void setLinkify(char on);
};

#endif /* ENCTVB_H */
