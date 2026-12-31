/* webxrf.h - Web cross-reference helper declarations. */
#ifndef WEBXRF_H
#define WEBXRF_H

#include "galacth.h"
#include "wgserver.h"

char *linkURLs(char *text, char *target="\" TARGET = \"_top\">");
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

#endif /* WEBXRF_H */
