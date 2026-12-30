/*
 * galwebd.h -- Public API, constants, data exports, recovered structs, and
 *              message-number definitions for GALWEBD.DLL.
 */
#ifndef GALWEBD_H
#define GALWEBD_H

#include <stdio.h>
#include <stdlib.h>
#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

/*--- Message-number definitions derived from "galwebd.msg" --------------*/

#define WEBONL      1
#define WEBREJ      2
#define WEBPORT     3
#define AXSFIL      4
#define AXSFILN     5
#define AGTFIL      6
#define AGTFILN     7
#define ERAFIL      8
#define ERAFILN     9
#define MAXWEBD    10
#define WEBROOT    11
#define IMGROOT    12
#define IMGPFIX    13
#define DFTFIL     14
#define AUDWEB     15
#define AUDWEBE    16
#define WEBPATC    17
#define WEBDZONE   18
#define REQQUE     19
#define CHUSTAT    20
#define NONCHU     21
#define FILEGET    23
#define FILEGET2   24
#define HDRBUST    25
#define BDYBUST    26
#define FOPFAIL    27
#define FWFAIL     28
#define FRFAIL     29
#define ICAGOOF    30
#define TIMEOUT    31
#define REQFMT     32
#define NOTFND     33
#define BADFSPEC   34
#define NOTMOD     35
#define BADMAP     36
#define BADMAPRF   37
#define MAPREDIR   38
#define MAPNOT     39
#define MAPNOCLK   40
#define BADMETH    41
#define OFFLINE    42
#define SYSSHUT    43
#define SYSFULL    44
#define WEBFULL    45
#define DIRREDIR   46

/*--- Constants ----------------------------------------------------------*/

#define DFTWEBPORT 80
#define WEBNAME    "World-Wide Web"
#define WEBBACKLOG 5
#define URISIZ     1024
#define MAXVERT    100
#define MINREQBUF  2048
#define BDYMAX     100000UL
#define ABWHYSIZ   80

#define WFLIMS     0x0002

/* Web server substate codes (usrptr->substt) */
#define WEBHDR     0
#define WEBBDY     1
#define WEBHDL     2
#define WEBFIL     3

/*--- Per-channel volatile data area (0x3B0 bytes) -----------------------*/

struct webdusr {
    unsigned int reqcnt;             /* 0x000 */
    unsigned int hdrsiz;             /* 0x004 */
    unsigned int reqsiz;             /* 0x008 */
    unsigned short flags;            /* 0x00C */
    unsigned int httpver;            /* 0x010 */
    unsigned short sttime;           /* 0x014 */
    unsigned long conlen;            /* 0x018 */
    unsigned long concnt;            /* 0x01C */
    char *contyp;                    /* 0x020 */
    char *userag;                    /* 0x024 */
    char *method;                    /* 0x028 */
    char *uri;                       /* 0x02C */
    char *vertxt;                    /* 0x030 */
    char *refer;                     /* 0x034 */
    char *auth;                      /* 0x038 */
    unsigned short imsdat;           /* 0x03C */
    unsigned short imstim;           /* 0x03E */
    unsigned long bytcnt;            /* 0x040 */
    FILE *rspfp;                     /* 0x044 */
    FILE *reqfp;                     /* 0x048 */
    char abwhy[ABWHYSIZ];            /* 0x04C */
    unsigned long lstcnt;            /* 0x09C */
    unsigned long tfstart;           /* 0x0A0 */
    unsigned long tfsupd;            /* 0x0A4 */
    unsigned long filsiz;            /* 0x0A8 */
    char goturi[MAXPATH];            /* 0x0AC */
};

#define webdptr       ((struct webdusr *)vdaptr)
#define httpreqbuf    (vdaptr + sizeof(struct webdusr))
#define maxreqbuf     (vdasiz - sizeof(struct webdusr))
#define bodyarea      (httpreqbuf + webdptr->hdrsiz)
#define bodyroom      (maxreqbuf - webdptr->hdrsiz)

#define webdptru(u)   ((struct webdusr *)vdaoff(u))
#define httpreqbufu(u) (vdaoff(u) + sizeof(struct webdusr))
#define bodyareau(u)  (httpreqbufu(u) + webdptru(u)->hdrsiz)
#define bodyroomu(u)  (maxreqbuf - webdptru(u)->hdrsiz)

/*--- Exported data ------------------------------------------------------*/

#ifndef GALWEBD_INTERNAL
#ifndef GALWEBD_API
#define GALWEBD_API
#endif
#ifndef GALWEBD_DATA
#define GALWEBD_DATA extern __declspec(dllimport)
#endif
#else
#ifndef GALWEBD_API
#define GALWEBD_API
#endif
#ifndef GALWEBD_DATA
#define GALWEBD_DATA extern
#endif
#endif

GALWEBD_DATA char *webroot;
GALWEBD_DATA char *imgroot;
GALWEBD_DATA char *dftfil;
GALWEBD_DATA char *imgpfix;
GALWEBD_DATA char *noclick;
GALWEBD_DATA char *webd_version;
GALWEBD_DATA int webtzone;
GALWEBD_DATA int webdstt;
GALWEBD_DATA short (*prswebhdr)(void);
GALWEBD_DATA short (*prshdrlin)(char *hdrlin);
GALWEBD_DATA void (*hdlwebreq)(char *uri);
GALWEBD_DATA short (*hdlwebget)(char *uri);
GALWEBD_DATA short (*filwebsnd)(char *pth);
GALWEBD_DATA int (*hdlimgmap)(char *mapnam, unsigned int xt, unsigned int yt,
                              char **newurl);
GALWEBD_DATA int (*hdlrspbdy)(char *buffer, int nbytes);
GALWEBD_DATA char *bdyfil;
GALWEBD_DATA unsigned long bdymax;

/*--- Exported API -------------------------------------------------------*/

GALWEBD_API void init__webd(void);
GALWEBD_API void initwc__galwebd(void);
GALWEBD_API short prsreqlin(void);
GALWEBD_API short mapwebget(char *uri);
GALWEBD_API short filwebget(char *uri);
GALWEBD_API short bdy2fil(void);
GALWEBD_API short badfspec(char *uri);
GALWEBD_API short hdrstg(char *source, char *token, char **var);
GALWEBD_API unsigned long udif2(unsigned int a, unsigned int b);
GALWEBD_API char *webpth(char *pagnam);
GALWEBD_API char *imgpth(char *pagnam);
GALWEBD_API void byeweb(int msgno, ...);
GALWEBD_API void endwebd(int complt);
GALWEBD_API void datu2d(unsigned long uxtime, unsigned short *dat,
                        unsigned short *tim);
GALWEBD_API void datd2u(unsigned short dat, unsigned short tim,
                        unsigned long *uxtime);
GALWEBD_API char *enchttpdate(unsigned short dat, unsigned short tim);
GALWEBD_API int dechttpdate(char *dnt, unsigned short *dat,
                            unsigned short *tim);

#ifdef __cplusplus
}
#endif

#endif /* GALWEBD_H */
