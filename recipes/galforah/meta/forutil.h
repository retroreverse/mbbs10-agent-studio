/* forutil.h - Module header declarations for GALFORAH (forutil.h). */
#ifndef FORUTIL_H
#define FORUTIL_H

#include "galmsgah.h"
#include "galgsbl.h"

class hrtimer {
public:
    unsigned long limit;    /* 00 */
    unsigned long rem;      /* 04 */
    unsigned long start;    /* 08 */

    hrtimer();
    hrtimer(unsigned long ms);
    void set(unsigned long ms);
    unsigned char begin();
    unsigned char expired();
    void reset();
};

const char *forFormatURLs(const char *s, const char *target);
char *forFindNextUrl(const char *s);
short forIsAnsiEscEnd(const char *start, const char *pos);
const char *forHtmlEncode(const char *s);
char *forMakeAnchor(char *line, char *url, const char *target);
int forUrlLen(const char *s);
void forPrependHttp(char *url);
short forIsUrlChar(char c);
char *forFindSameto(const char *s, const char *pat);

struct usracc *getUserAcc(const char *uid);
void pushUser(const char *uid);
void popUser(const char *uid);
const char *getCookie(const char *name, acthSession *sess);
void setCookie(const char *name, const char *val, const char *expires,
               const char *path, const char *domain, short secure, acthSession *sess);
char *bslashToPct(char *s);
char *pctToBslash(char *s);
int hexToInt(const char *s);
int getBrowserType(const char *ua);
long getBrowserVer(const char *ua);
int isAbsOrHttpUrl(const char *s);

short forIsQuoteLeadChar(char c);
short forIsTagOrBracket(const char *s);
short forIsQuotedLine(const char *s);
short forIsCrLf(char c);
const char *forFormatMessage(const char *msg, short reflow, short raw);
const char *forHtmlEncodeChar(char c);

#endif /* FORUTIL_H */
