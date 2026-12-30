/*
 * galpnq.h -- GALPNQ.DLL structs, constants, and imported symbols for GALPNQAH.DLL.
 */
#ifndef GALPNQ_H
#define GALPNQ_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PNAMSIZ  26
#define PDESCSIZ 40
#define ASTGSIZ  65
#define QTXTSIZ  2000
#define ANSTSIZ  1000
#define MAXCHOICES 16
#define MAXQUEST   100

/* Poll types */
#define PTYPE_POLL  1
#define PTYPE_QUEST 2

/* Poll flags */
#define PF_SBRNCH  0x0001
#define PF_OPEN    0x0002
#define PF_MAINT   0x0004
#define PF_LOCKED  0x0008
#define PF_PCLRDF  0x0010
#define PF_DELETED 0x0020

/* Question types */
#define QT_CCN   1
#define QT_DATE  2
#define QT_DISP  3
#define QT_MC    4
#define QT_NUM   5
#define QT_OER   6
#define QT_TF    7
#define QT_YN    8
#define QT_UA    9

/* Question flags */
#define QF_BRNCH  0x0001
#define QF_EXMPT  0x0002
#define QF_UPDFLG 0x0004
#define QF_CLRSCN 0x0008

struct pollrec {                          /* 0x1BC = 444 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    char           pdesc[PDESCSIZ];       /* +0x01A */
    short          ptype;                 /* +0x042 */
    short          pprior;                /* +0x044 */
    short          pdata;                 /* +0x046 */
    short          preans;                /* +0x048 */
    unsigned short credat;                /* +0x04A */
    unsigned short cldat;                 /* +0x04C */
    char           lkupkey[KEYSIZ];       /* +0x04E */
    char           lgkey[KEYSIZ];         /* +0x05E */
    char           ackey[KEYSIZ];         /* +0x06E */
    short          acatt;                 /* +0x07E */
    char           rskey[KEYSIZ];         /* +0x080 */
    char           grantkey[KEYSIZ];      /* +0x090 */
    char           grantcls[KEYSIZ];      /* +0x0A0 */
    long           grantcrd;              /* +0x0B0 */
    char           grantfil[261];         /* +0x0B4 */
    short          flags;                 /* +0x1BA */
};

struct questrec {                         /* 0xC34 = 3124 bytes */
    short          qnum;                  /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x002 */
    short          qtype;                 /* +0x01C */
    char           astgs[MAXCHOICES][ASTGSIZ]; /* +0x01E */
    short          abnms[MAXCHOICES];   /* +0x42E */
    short          qprev;                 /* +0x44E */
    short          qnext;                 /* +0x450 */
    long           hi;                    /* +0x454 */
    long           lo;                    /* +0x458 */
    short          uafld;                 /* +0x45C */
    short          flags;                 /* +0x45E */
    short          maxsel;                /* +0x460 */
    char           qtext[QTXTSIZ];        /* +0x462 */
};

struct ansrec {                           /* 0x422 = 1058 bytes */
    short          qnum;                  /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x002 */
    char           userid[UIDSIZ];        /* +0x01C */
    char           answer[ANSTSIZ];       /* +0x03A */
};

struct statrec {                          /* 0x038 = 56 bytes */
    char           userid[UIDSIZ];        /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x01E */
};

struct talrec {                           /* 0xC9A = 3226 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    short          counts[MAXQUEST][MAXCHOICES]; /* +0x01A */
};

struct akey1 {                            /* 0x01C = 28 bytes (key 1 of abb) */
    short          qnum;                  /* +0x000 */
    char           pname[PNAMSIZ];        /* +0x002 */
};

struct timrec {                           /* 0x01E = 30 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    unsigned short modtim;                /* +0x01A */
    unsigned short moddat;                /* +0x01C */
};

struct akey {                             /* 0x03A = 58 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    char           userid[UIDSIZ];        /* +0x01A */
    short          qnum;                  /* +0x038 */
};

struct qkey {                             /* 0x01C = 28 bytes */
    char           pname[PNAMSIZ];        /* +0x000 */
    short          qnum;                  /* +0x01A */
};

#ifndef GALPNQ_DATA
#define GALPNQ_DATA extern __declspec(dllimport)
#endif

extern DFAFILE * __import timebb;
extern DFAFILE * __import abb;
extern DFAFILE * __import pbb;
extern DFAFILE * __import sbb;
extern DFAFILE * __import tbb;
extern DFAFILE * __import qbb;
GALPNQ_DATA HMCVFILE polmb;
GALPNQ_DATA char *truefalse[3];
GALPNQ_DATA char *yesno[3];
GALPNQ_DATA char *pstat[4];
GALPNQ_DATA void (*pollModified)(struct pollrec);

int init__galpnq(void);

#ifdef __cplusplus
}
#endif

#endif /* GALPNQ_H */
