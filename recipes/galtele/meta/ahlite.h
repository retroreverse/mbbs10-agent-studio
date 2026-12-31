/* ahlite.h - Module header declarations for GALTELE (ahlite.h). */
#ifndef AHLITE_H
#define AHLITE_H

#include "galtele_int.h"
#include <deque>
using namespace std;

struct ahLiteSpan {
    long start;
    long end;
    int kind;
};

class tlcAHLiteTrans : public tlcTrans {
public:
    char *tempBuf;                      /* 2C */
    std::deque<ahLiteSpan *> *spanList; /* 30 */
    std::deque<char *> *tagList;        /* 34 */

    tlcAHLiteTrans();
    virtual ~tlcAHLiteTrans();
    virtual void cmdResult(tlcUser *u);
    virtual void output(const char *uid, tlcChan *ch);
    virtual void sendMsg(tlcUser *u, short msg, short a, short b);
    virtual void sendText(tlcUser *to, tlcUser *from, const char *text,
                          short a, short b, long c, long d, long e);

    void loadTagFilter();
    short isTagAllowed(const char *tag);
    char *filterTags(const char *text);
    char *filterAnsi(const char *text);
    void freeTempBuf();
    char *linkify(const char *text);
    char *findTagMatch(const char *text);
    void parseTags(const char *text);
    void parseAnsi(const char *text);
    void clearSpans();
};

#endif /* AHLITE_H */
