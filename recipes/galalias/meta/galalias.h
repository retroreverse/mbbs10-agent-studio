/*
 * galalias.h -- Public API, constants, data exports, and message definitions
 *               for GALALIAS.DLL (Worldgroup / MajorBBS Internet Aliasing).
 */
#ifndef GALALIAS_H
#define GALALIAS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Message-number definitions derived from "galalias.msg" */
#define ALSKEY      1
#define CSALSKY     2
#define AHALSKY     3
#define USEALS      5
#define AHALIAS     6
#define ALSLGN      7
#define ANNOMSG     8
#define ANNOAID     9
#define ANNOCMD    10
#define CFLTPC     11
#define CFLMSGE    12
#define CFLMSGN    13
#define INTRO      15
#define INTROS     16
#define INTPMT     17
#define INTPMTS    18
#define CNOTIL     19
#define GTWALS     20
#define RMDALS     21
#define ALSHLP     22
#define ENTALS     23
#define NONSET     24
#define ALSCFLE    25
#define ALSCFLN    26
#define LONGALS    27
#define NOPROF     28
#define BADALS     29
#define ALSINU     30
#define HAVALS     31
#define ADDALS     32
#define YOUALS     33
#define NOHALS     34
#define FNDALS     35
#define THEALS     36
#define NOSALS     37
#define NOFALS     38
#define FNDUID     39
#define THEUID     40
#define NOHUID     41
#define REMALS     42
#define DELALS     43
#define NODALS     44
#define ALSNEN2    45
#define ALSCONT    46
#define ALSEMLE    47
#define ALSEMLN    48
#define NODFTALS   49
#define ALSNENAH   50
#define TIMSLC     52

/* Alias record layout (0x50 bytes in galals2.dat) */
#define ALSSIZ     17

#ifndef UIDSIZ
#define UIDSIZ     30
#endif

struct alsrec {
    char userid[UIDSIZ];     /* 0x00: key 0 - BBS User-ID */
    char key[UIDSIZ];        /* 0x1E: key 1 - normalized User-ID ('*'-delimited) */
    char alias[ALSSIZ];      /* 0x3C: key 2 - user's Internet alias (1..16 chars) */
    short cflnot;            /* 0x4E: conflict notification e-mail sent flag */
};

/* Exported functions */
void init__galalias(void);
void initwc__galalias(void);

/* Exported DATA symbols */
#ifndef GALALIAS_INTERNAL
#define GALALIAS_DATA extern __declspec(dllimport)
#else
#define GALALIAS_DATA extern
#endif

GALALIAS_DATA short (*alsinuse)(char *userid, char *alias);
GALALIAS_DATA char *(*alsofusr)(char *userid);
GALALIAS_DATA char *(*usrofals)(char *alias);
GALALIAS_DATA char *(*oaofu)(char *userid);
GALALIAS_DATA char *(*ouofa)(char *alias);
GALALIAS_DATA struct dfablk *alsbb;
GALALIAS_DATA char *alskey;
GALALIAS_DATA void *alsmb;
GALALIAS_DATA short useals;
GALALIAS_DATA int alslgn;

#ifdef __cplusplus
}
#endif

#endif /* GALALIAS_H */
