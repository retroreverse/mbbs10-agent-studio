/* galwebd.h - MajorBBS v10 HTTP/Web server (GALWEBD.DLL) imported request/handler APIs. */
#ifndef GALWEBD_H
#define GALWEBD_H

#include <stdio.h>
#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Per-connection Web server state (GALWEBD.DLL), reached via vdaptr */
struct webdusr {
    unsigned int reqcnt;
    unsigned int hdrsiz;
    unsigned int reqsiz;
    unsigned short flags;
    unsigned int httpver;
    unsigned short sttime;
    unsigned long conlen;
    unsigned long concnt;
    char *contyp;
    char *userag;
    char *method;                  /* HTTP method ("GET", "POST", ...)     */
    char *uri;
    char *vertxt;
    char *refer;                   /* Referer: header, or NULL             */
    char *auth;
    unsigned short imsdat;
    unsigned short imstim;
    unsigned long bytcnt;
    FILE *rspfp;
    FILE *reqfp;
    char abwhy[80];
    unsigned long lstcnt;
    unsigned long tfstart;
    unsigned long tfsupd;
    unsigned long filsiz;
    char goturi[260];
};

#define webdptr ((struct webdusr *)vdaptr)

/* Web request handler vector; modules chain into it */
extern __declspec(dllimport) void (*hdlwebreq)(char *uri);

void init__webd(void);
short badfspec(char *uri);         /* reject unsafe path (sends error)     */
void byeweb(int msgno, ...);       /* send response message and close      */

#ifdef __cplusplus
}
#endif

#endif
