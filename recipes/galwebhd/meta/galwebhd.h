/* galwebhd.h - Public exported API and structure declarations for GALWEBHD. */
//  Message-number definitions derived from "galwebhd.msg"  

#define AUTHTYPE    1
#define AUTHDFT     2
#define AUTHRELM    3
#define AUTHCNAM    4
#define TIMSLC      6

char*autolinkText(char*text, const char*newWindow="\" TARGET = \"_top\">");
