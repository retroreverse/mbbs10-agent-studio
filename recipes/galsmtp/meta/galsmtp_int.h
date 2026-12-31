/* galsmtp_int.h - Internal structs, globals, and private prototypes for GALSMTP. */
#define SMTP_RECIPIENT_LIMIT 100
/*
 * galsmtp_int.h -- Shared internal definitions, structures, and declarations
 *                 across the galsmtp.dll compilation units.
 */
#ifndef GALSMTP_INT_H
#define GALSMTP_INT_H

#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define GALSMTP_INTERNAL

#include <ctype.h>
#include <io.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/timeb.h>
#include <time.h>

#include "galgsbl.h"
#include "galdns.h"
#include "galme.h"
#include "galtcpip.h"
#include "galalias.h"
#include "galmimeu.h"
#include "galsmtp.h"
#include "galsmtpd.h"

#define NOINL __declspec(noinline)

/*--------------------------------------------------------------------------*/
/* Disk-queued SMTP message structures                                      */
/*--------------------------------------------------------------------------*/
struct smtp_msghdr {
    char       magic[8];       /* 0x000: "SMTP"                            */
    char       from[256];      /* 0x008                                    */
    char       attpath[261];   /* 0x108                                    */
    char       attname[13];    /* 0x20D                                    */
    char       mid[78];        /* 0x21A                                    */
    __time64_t sent_time;      /* 0x268                                    */
    __time64_t next_try;       /* 0x270                                    */
    short      flags;          /* 0x278: bit 0=hdrs, bit 1=att             */
    short      ntry;           /* 0x27A                                    */
    int        local_rcp;      /* 0x27C                                    */
    int        remote_rcp;     /* 0x280                                    */
    long       hdr_off;        /* 0x284                                    */
    long       body_off;       /* 0x288                                    */
    long       end_off;        /* 0x28C                                    */
};                             /* total 0x290 (656) bytes                  */

struct smtp_rcphdr {
    short flags;               /* 0x000: bit 0=active, bit 1=bounce/done   */
    char  to[256];             /* 0x002                                    */
};                             /* total 0x102 (258) bytes                  */

/* Receiver VDA structure (0x1B68 bytes) */
struct smtd_vda {
    FILE               *fp;            /* 0x0000 */
    long                msglen;        /* 0x0004 */
    int                 inlen;         /* 0x0008 */
    int                 hops;          /* 0x000C */
    int                 dns_state;     /* 0x0010 */
    int                 rcperr;        /* 0x0014 */
    unsigned short      ticker;        /* 0x0018 */
    short               linetoobig;    /* 0x001A */
    short               islocal;       /* 0x001C */
    char                inbuf[4096];   /* 0x001E */
    char                fname[261];    /* 0x101E */
    char                from[256];     /* 0x1123 */
    char                sender[256];   /* 0x1223 */
    char                xmailfrom[256];/* 0x1323 */
    char                revhost[256];  /* 0x1423 */
    char                dnsbuf[256];   /* 0x1523 (+1 pad -> 0x1624) */
    struct dns          dns;           /* 0x1624 (0x11C bytes) */
    struct dnshstex     dnshst;        /* 0x1740 (0x90 bytes) */
    struct smtp_msghdr  hdr;           /* 0x17D0 (0x290 bytes) */
    struct smtp_rcphdr  rcp;           /* 0x1A60 (0x102 bytes -> padded to 0x1B68) */
};

/* Sender task control block (0x1470 bytes) */
struct smtp_task {
    int                 used;          /* 0x0000 */
    int                 phase;         /* 0x0004 */
    int                 sstate;        /* 0x0008 */
    int                 state;         /* 0x000C */
    int                 attstate;      /* 0x0010 */
    int                 socket;        /* 0x0014 */
    unsigned short      ticker;        /* 0x0018 */
    int                 dns_req;       /* 0x001C */
    FILE               *fp;            /* 0x0020 */
    FILE               *attfp;         /* 0x0024 */
    short               att_bin;       /* 0x0028 */
    long                rcpoff;        /* 0x002C */
    char                fname[261];    /* 0x0030 */
    char                outbuf[2048];  /* 0x0135 */
    char                inbuf[1024];   /* 0x0935 (+3 pad -> 0x0D38) */
    int                 outcnt;        /* 0x0D38 */
    unsigned int        incnt;         /* 0x0D3C */
    long                linepos;       /* 0x0D40 */
    long                bytcnt;        /* 0x0D44 */
    struct smtp_msghdr  hdr;           /* 0x0D48 (0x290 bytes) */
    struct smtp_rcphdr  rcp;           /* 0x0FD8 (0x102 bytes + 2 pad -> 0x10DC) */
    struct dns          dns;           /* 0x10DC (0x11C bytes) */
    struct in_addr      dns_extra[MAXHSTS - 1]; /* 0x11F8 (0x3C bytes -> 0x1234) */
    struct dnshstex     dnshst;        /* 0x1234 (0x90 bytes -> 0x12C4) */
    char                dnshst_buf[256]; /* 0x12C4 (0x100 bytes -> 0x13C4) */
    int                 curaddr;       /* 0x13C4 */
    int                 curhost;       /* 0x13C8 */
    char                err_title[33]; /* 0x13CC */
    char                err_detail[128];/* 0x13ED..0x146C (+3 pad -> 0x1470) */
};

/*--------------------------------------------------------------------------*/
/* Cross-TU shared data & helper functions                                  */
/*--------------------------------------------------------------------------*/
/* <common> uninitialized globals */
extern int            xlat_int2gme_arr;   /* 10012BF8 */
extern int            xlat_gme2int_arr;   /* 10012BF4 */
extern char           smtp_wrkdir[GCMAXPTH]; /* 10012C20 */
extern GBOOL          sndlog_enabled;     /* 10012C10 */
extern char          *sndlog_name;        /* 10012C0C */
extern GBOOL          use_smarthost;      /* 10012C08 */
extern char          *smarthost_user;     /* 10012C04 */
extern char          *smarthost_pass;     /* 10012C00 */
extern unsigned short smarthost_port;     /* 10012BFE */
extern GBOOL          use_smarthost_auth; /* 10012BFC */
extern void          *smtd_gme_extra;     /* 10013D64 */
extern int            smtd_nhosts;        /* 10013D60 */
extern char           smtd_hosts[16][256];/* 10012D60 */
extern unsigned int   smtd_maxtim;        /* 10012D40 */
extern unsigned int   smtd_imintim;       /* 10012D3C */
extern unsigned int   smtd_izertim;       /* 10012D38 */
extern unsigned int   smtd_irsptim;       /* 10012D34 */
extern unsigned int   smtd_imaxtim;       /* 10012D30 */

/* Cross-TU internal helpers using exact symbol names */
extern HMCVFILE smtp_mcv;
extern int smtp_task_chn;

GBOOL hookHandleExp(void *res, void *a1, void *a2, void *a3, void *a4, int a5);
void  ini_smtrcv(void);
void  logsmtd(int chn, const char *str, int dir);
void  shologd(int chn, const char *title, const char *fmt, ...);

extern char *smtd_relay_spec;
extern char *smtd_block_spec;
GBOOL isBlockedIP(unsigned long ip);
GBOOL isLocalIP(unsigned long ip);
void logsmt(int idx, const char *str, int dir);
void sholog(int idx, const char *title, const char *fmt, ...);

void  initAddrXlat(void);
struct ip_range_ent {
    unsigned long lo;
    unsigned long hi;
};
struct ip_timestamp {
    unsigned short date;
    unsigned short time;
};
void  iprCheckFile(const char *fname, struct ip_range_ent **plist, int *pcount,
             struct ip_timestamp *fdate);
char *stpbkt(char *str);
char *stpcr(char *str);

#endif /* GALSMTP_INT_H */
