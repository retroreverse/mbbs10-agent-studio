/* uievar.h - Module header declarations for GALUIEAH (uievar.h). */
#ifndef UIEVAR_H
#define UIEVAR_H

#include "enctvb.h"

void __uieVar();

#pragma pack(push, 1)
struct usracc {
    char userid[30];            /* 000 */
    char password[10];          /* 01E */
    char name[30];              /* 028 */
    char company[30];           /* 046 */
    char address1[30];          /* 064 */
    char address2[30];          /* 082 */
    char country[30];           /* 0A0 */
    char phone[16];             /* 0BE */
    unsigned char system;       /* 0CE */
    unsigned char flags2;       /* 0CF */
    unsigned char flags;        /* 0D0 */
    unsigned char scnwid;       /* 0D1 */
    unsigned char scnhgt;       /* 0D2 */
    unsigned char scnbot;       /* 0D3 */
    unsigned char age;          /* 0D4 */
    char sex;                   /* 0D5 */
    short credate;              /* 0D6 */
    short lastlog;              /* 0D8 */
    unsigned char padDA[0x26];  /* 0DA..0FF */
    char className[20];         /* 100..113 */
    unsigned short days;        /* 114 */
    char pad116[2];             /* 116 */
    long credits;               /* 118 */
    unsigned char pad11C[8];    /* 11C..123 */
    char bday[12];              /* 124..12F */
};

struct usrgen {
    unsigned char pad00[0x37];  /* 00..36 */
    char lang[17];              /* 37..47 */
};

struct clsrec {
    unsigned char pad00[0x50];  /* 00..4F */
    short minPerCall;           /* 50 */
    short callPerDay;           /* 52 */
    unsigned char pad54[0x518]; /* 54..56B */
};
#pragma pack(pop)

extern enctvbBase tvbUieError;
extern enctvbBase tvbUieLanguageHtml;

usracc *findUser(const char *uid);

class uieVar {
public:
    long unused0;
    long unused4;

    uieVar();
    ~uieVar();
    void setFromUser(usracc *uacc);
    void setTransfer(long credits, const char *user);
    void clear();
};

#endif /* UIEVAR_H */
