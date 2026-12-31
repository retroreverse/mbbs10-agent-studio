/* ahutil.h - Active HTML string, URL, and template utility class declarations. */
#ifndef AHUTIL_H
#define AHUTIL_H

class acthSession;
struct usracc;

char *ahLinkifyText(char *text, char *target);
char *ahHtmlEscape(const char *s);
char *ahStristr(const char *hay, const char *needle);
char *ahPlusToSpace(const char *s);
char *ahSpaceToPlus(const char *s);
struct usracc *ahGetUsrAcc(const char *userid);
void ahSwitchUsr(const char *userid);
void ahRestoreUsr(const char *userid);
char *ahGetCookie(const char *name, acthSession *sess);
int ahBrowserType(const char *ua);
long ahBrowserVer(const char *ua);
int ahIsAbsUrl(const char *url);
int ahIsPathSepOrSpace(char c);
int ahIsDelim(const char *s);
int ahIsQuotedLine(const char *s);
int ahIsCrLf(char c);
const char *ahFormatBody(const char *text, short doBreaks, short doQuotes);
const char *ahHtmlEscapeChar(char c);
int ahAllInRange(char lo, char hi, const char *s);
int ahHasScheme(const char *s);

#endif /* AHUTIL_H */
