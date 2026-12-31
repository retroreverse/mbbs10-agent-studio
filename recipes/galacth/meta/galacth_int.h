/* galacth_int.h - Internal structs, globals, and private prototypes for GALACTH. */
#ifndef GALACTH_INT_H
#define GALACTH_INT_H

#include "galgsbl.h"
#include "galacth.h"

extern int authAllowedTypes;
extern int authDefaultType;
extern char authRealm[256];
extern char authCookieName[256];
extern int parmTimeSlice;

class acthTimeSlice {
public:
    unsigned long ticks;
    unsigned long carry;
    unsigned long start;

    acthTimeSlice();
    acthTimeSlice(unsigned long ms);
    void set(unsigned long ms);
    bool begin();
    bool check();
    void reset();
};

class parmBase {
public:
    char *name;
    std::istream_iterand<char, long> valFirst;
    std::istream_iterand<char, long> valLast;
    std::istream_iterand<char, long> rawFirst;

    parmBase() : name(0) {}
    parmBase(const char *nm,
             const std::istream_iterand<char, long> &vf,
             const std::istream_iterand<char, long> &vl,
             const std::istream_iterand<char, long> &rf);
    parmBase(const parmBase &other);
    parmBase &operator=(const parmBase &other);
    virtual ~parmBase();

    virtual int room() = 0;
    virtual int copy(char *dst, int maxsiz) = 0;
    virtual int numHeaders() const;
    virtual bool header(int hidx, char *hname, unsigned int hnmax, char *val, unsigned int vmax) const;
    virtual bool header(const char *hname, char *val, unsigned int vmax) const;

    const char *getName() const;
    bool isNamed(const char *nm) const;
    bool getVal(char *dst, int maxsiz);
    int getLength() const;
};

class parmParser {
public:
    virtual ~parmParser() {}
    virtual bool step() = 0;
};

class parmMgr {
public:
#ifdef GALACTH_NEED_VECTOR
    std::vector<parmBase *> params;     /* 00 */
#else
    char params[0x18];                  /* 00 */
#endif
    acthRequest *req;                   /* 18 */
    parmParser *parser;                 /* 1C */
    istream *openStream;                /* 20 */
    acthTimeSlice slice;                /* 24 */
    bool done;                          /* 30 */
    int encoding;                       /* 34 */

    parmMgr(acthRequest *r);
    ~parmMgr();

    bool parseStep();
    void setOpenStream(istream *is) { openStream = is; }
    int detectEncoding();
    const char *getContentType();
    void addParam(parmBase *p);

    int paramEncoding();
    int nparam() const;
    bool param(const char *name, char *buf, int maxsiz);
    bool param(int idx, char *name, int nmax, char *val, int vmax);
    bool paramStreamOpen(const char *name, istream **isp);
    bool paramStreamOpen(int idx, istream **isp);
    void paramStreamClose(istream *is);
    bool paramIndex(const char *name, int &idx);
    int paramRoom(const char *name);
    int paramRoom(int idx);
    int paramNumHeaders(int idx) const;
    bool paramHeader(int idx, int hidx, char *hname, unsigned int hnmax, char *val, unsigned int vmax) const;
    bool paramHeader(int idx, const char *hname, char *val, unsigned int vmax) const;
    int paramNumHeaders(const char *name) const;
    bool paramHeader(const char *name, int hidx, char *hname, unsigned int hnmax, char *val, unsigned int vmax) const;
    bool paramHeader(const char *name, const char *hname, char *val, unsigned int vmax) const;
};

typedef std::istream_iterand<char,long> acthIter;
void iterSync(acthIter&it);
void iterSetEnd(acthIter&it);
int urlNextChar(acthIter&cur,const acthIter&end);
int urlCopy(acthIter cur,acthIter end,char*dst,int maxsiz);
const char*findHeaderInRequest(acthRequest*req,const char*hname);
bool copyHeaderInRequest(acthRequest*req,const char*hname,int maxsiz,char*val);
bool headerValueInRequest(acthRequest*req,const char*hname,unsigned int*len,char*val);
bool headerParamInRequest(acthRequest*req,const char*hname,const char*param,unsigned int*len,char*val);

namespace std {
template <class T,class Distance>
inline void istream_iterand<T,Distance>::refresh() {
    if (pos==-1)iterSetEnd(*this);
    else {
        if (pos<0)pos=0;
        iterSync(*this);
    }
}

}
inline void iterAdvance(std::istream_iterand<char, long> &it)
{
    it.pos++;
    iterSync(it);
}

inline bool iterEq(const std::istream_iterand<char, long> &a,
                   const std::istream_iterand<char, long> &b)
{
    return a.stream == b.stream && a.pos == b.pos;
}

parmParser *createParmUrlParser(acthRequest *req, parmMgr *mgr);
parmParser *createParmMltParser(acthRequest *req, parmMgr *mgr);
streambuf *createParmStreambuf(parmBase *p);

#endif /* GALACTH_INT_H */
