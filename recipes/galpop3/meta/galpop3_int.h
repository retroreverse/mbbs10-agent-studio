/*
 * galpop3_int.h -- Internal definitions, VDA structures, shared globals,
 *                  and helper prototypes for galpop3.dll.
 */
#ifndef GALPOP3_INT_H
#define GALPOP3_INT_H

#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "galgsbl.h"
#include "galdns.h"
#include "galme.h"
#include "galtcpip.h"
#include "galalias.h"
#include "galmimeu.h"
#include "galsmtp.h"
#undef BADATT
#undef BININC1
#undef ASCINC1
#include "galpop3.h"

#define NOINL __declspec(noinline)

#define MAXPOP3MSGS 768

/* Per-message maildrop index entry (16 bytes) */
struct pop3_msg {
    long          file_off;   /* 0x00: byte offset in maildrop file       */
    long          msgid;      /* 0x04: GME message ID (0 for synthetic)   */
    long          size;       /* 0x08: message size in bytes              */
    unsigned char flags;      /* 0x0C: bit 0=deleted, bit 1=binary att    */
    char          pad[3];     /* 0x0D: padding to 16-byte stride          */
};

/* Per-channel POP3 VDA (0x4BB8 bytes) */
struct pop3_vda {
    FILE           *fp;                    /* 0x0000: open maildrop file     */
    char            fname[GCMAXPTH];       /* 0x0004: maildrop file path     */
    unsigned short  ticker;                /* 0x010A: idle timeout ticker    */
    unsigned int    drp_start;             /* 0x010C: maildrop build start   */
    int             inlen;                 /* 0x0110: bytes in inbuf         */
    int             nmsgs;                 /* 0x0114: number of maildrop msgs*/
    int             attstate;              /* 0x0118: pop3mim state          */
    int             del_state;             /* 0x011C: markread state         */
    FILE           *attfp;                 /* 0x0120: open attachment file   */
    char            attpath[GCMAXPTH];     /* 0x0124: attachment path        */
    char            attname[GCMAXFNM];     /* 0x0229: attachment filename    */
    char            inbuf[4096];           /* 0x0236: input command buffer   */
    char            gmewrk[GMEWRKSZ];      /* 0x1236: GME request work area  */
    char            userid[UIDSIZ];        /* 0x1836: authenticated user ID  */
    char            cli_ip[UIDSIZ];        /* 0x1854: "(ip)" display string  */
    char            apop_ts[64];           /* 0x1872: APOP challenge banner  */
    char            boundary[74];          /* 0x18B2: MIME boundary string   */
    long            cur;                   /* 0x18FC: current index / rem B  */
    int             socket;                /* 0x1900: client TCP socket      */
    int             retr_mode;             /* 0x1904: 0=RETR, 1/2=TOP        */
    int             top_lines;             /* 0x1908: remaining TOP lines    */
    long            read_from;             /* 0x190C: starting msgid (emllim)*/
    GBOOL           mark_active;           /* 0x1910: deduct/markread active */
    int             retr_idx;              /* 0x1914: 0-based active msg idx */
    struct message  msg;                   /* 0x1918: GME message buffer     */
    struct pop3_msg msgs[MAXPOP3MSGS];     /* 0x1BB8..0x4BB7: maildrop index */
};

/* MD5 context (RFC 1321) */
typedef struct {
    unsigned long state[4];
    unsigned long count[2];
    unsigned char buffer[64];
} MD5_CTX;

/* MD5 API (md5.c) */
void  MD5Transform(unsigned long state[4], const unsigned char block[64]);
char *strmd5(const char *str);
void  updmd5(MD5_CTX *context, const unsigned char *input, unsigned int inputLen);

/* Shared uninitialized (<common>) globals */
extern GBOOL pop3log;
extern char *pop3lnam;
extern GBOOL pop3newm;

/* POP3 server internal functions (galpop3.c) */
GBOOL pop3inp(void);
void  pop3sts(void);
void  pop3fin(void);
int   blddrop(void);
void  drpsiz(int *nmsgs, long *totbytes);
void  enatmo(void);
void  endmsg(void);
char *getarg(char *line);
int   msg2drop(struct message *msg, char *text);
void  pop3incall(int gotchn);
void  pop3lin(char *line);
void  pop3mim(void);
void  pop3prf(void);
void  popquit(void);
void  prgfin(int msgnum);
GBOOL prpdrop(void);
GBOOL retrmsg(void);
GBOOL valuact(char *userid, const char *secret, GBOOL is_apop);

/* POP3 date formatting and receive log functions (pop3log.c) */
char *cvtdate(unsigned short tim, short dat);
void  logpop3(const char *str, int dir);
void  pop3aud(const char *title, const char *fmt, ...);

#endif /* GALPOP3_INT_H */
