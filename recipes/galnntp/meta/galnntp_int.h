/*
 * galnntp_int.h -- Shared internal structures, globals, and cross-TU
 *                  prototypes for galnntpd.c and galnntp.c.
 */
#ifndef GALNNTP_INT_H
#define GALNNTP_INT_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef _WINSOCK_DEPRECATED_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#endif

#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>
#include <windows.h>

#include <ctype.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/timeb.h>
#include <time.h>

#include "wgserver.h"
#include "galgsbl.h"
#include "galdns.h"
#include "galme.h"
#include "galtcpip.h"
#include "galsmtp.h"
#include "galalias.h"

#ifdef __cplusplus
extern "C" {
#endif

/* XRF B-tree record (galmsgi3.dat, record size = 0x11C = 284 bytes) */
#pragma pack(push, 1)
struct xrf_dfa_rec {
    struct globid  gmid;        /* 0x00 (sysid, msgid) */
    long           crc;         /* 0x08 */
    long           msgid;       /* 0x0C */
    long           thrid;       /* 0x10 */
    unsigned long  unix_ts;     /* 0x14 */
    unsigned short forum;       /* 0x18 */
    char           mid[258];    /* 0x1A..0x11B (256-byte str + pad to 0x11C) */
};
#pragma pack(pop)

/* Key structures for galmsgi3.dat */
struct xrf_for_msg_key {
    unsigned short forum;       /* 0x00 (+2 pad = 0x04) */
    long           msgid;       /* 0x04 */
};

/* In-memory forum <-> newsgroup cross-reference entry */
#pragma pack(push, 1)
struct xrf_entry {
    unsigned short forum;       /* 0x00 */
    unsigned char  flags;       /* 0x02 (bit 0: NNTP prefix vs local) */
    char           name[1];     /* 0x03 (NUL-terminated newsgroup name) */
};
#pragma pack(pop)

/* Per-channel NNTP daemon VDA (0xD72 + _txtlen bytes) */
struct wildmat_pat {
    char  *incl;                /* 0x00 */
    char  *excl;                /* 0x04 */
    short  neg;                 /* 0x08 (+2 pad = 0x0C) */
};

struct nntpd_vda {
    FILE              *fp;                   /* 0x000 */
    long               line_cnt;             /* 0x004 */
    unsigned short     ticker;               /* 0x008 */
    short              is_post;              /* 0x00A */
    char               wrk_fname[GCMAXPTH];  /* 0x00C */
    char               gmerq[GMEWRKSZ];      /* 0x111 */
    char               nxtfor[FORNSZ + 1];   /* 0x711 */
    int                list_mode;            /* 0x724 */
    long               xover_cur;            /* 0x728 */
    long               cur_art;              /* 0x72C */
    long               prev_art;              /* 0x730 */
    long               range_end;            /* 0x734 */
    unsigned short     cur_forum;            /* 0x738 */
    unsigned short     saved_forum;          /* 0x73A */
    unsigned short     since_date;           /* 0x73C */
    unsigned short     since_time;           /* 0x73E */
    long               newnews_fidx;         /* 0x740 */
    char               xhdr_hdr[513];        /* 0x744 */
    char               wildmat_buf[513];     /* 0x945 */
    struct wildmat_pat wildmat[16];          /* 0xB48 */
    int                nwildmat;             /* 0xC08 */
    short              wildmat_single_pos;   /* 0xC0C */
    FILE              *att_fp;               /* 0xC10 */
    char               att_path[GCMAXPTH];   /* 0xC14 */
    char               att_name[GCMAXFNM];   /* 0xD19 */
    char               pad_d26[70];          /* 0xD26..0xD6B */
    char              *txt_ptr;              /* 0xD6C */
    short              in_data;              /* 0xD70 */
    char               txt[1];               /* 0xD72 */
};

/* On-disk queued NNTP spool header (0x330 = 816 bytes) */
struct nntp_disk_hdr {
    char       magic[8];            /* 0x000 ("NNTP") */
    __time64_t sent_time;           /* 0x008 */
    __time64_t next_try;            /* 0x010 */
    char       att_path[GCMAXPTH];  /* 0x018 */
    char       att_name[GCMAXFNM];  /* 0x11D */
    char       mid[256];            /* 0x12A */
    char       newsgroup[262];      /* 0x22A..0x32F */
};

/* Outbound sender task block (0x1188 bytes) */
struct nntp_send_task {
    int                  taskid;         /* 0x0000 */
    int                  state;          /* 0x0004 */
    int                  sstate;         /* 0x0008 */
    int                  att_state;      /* 0x000C */
    int                  socket;         /* 0x0010 */
    unsigned short       ticker;         /* 0x0014 */
    int                  dns_req;        /* 0x0018 */
    FILE                *fp;             /* 0x001C */
    char                 fname[GCMAXPTH];/* 0x0020 */
    FILE                *attfp;          /* 0x0128 */
    int                  pad_12c;        /* 0x012C */
    struct nntp_disk_hdr hdr;            /* 0x0130 */
    char                 outbuf[2048];   /* 0x0460 */
    char                 inbuf[1024];    /* 0x0C60 */
    unsigned int         outcnt;         /* 0x1060 */
    unsigned int         incnt;          /* 0x1064 */
    struct dns           dns;            /* 0x1068..0x1187 (0x120 bytes) */
};

/* IP access filter entry (12 bytes each, 16 entries = 0xC0 bytes) */
struct ip_filter {
    unsigned long addr;             /* 0x00 */
    unsigned long mask;             /* 0x04 */
    unsigned char allow;            /* 0x08 */
};

/* Shared globals (<common> in .bss and cross-TU globals) */
extern DFAFILE         *xrf_dfa;
extern char             nntp_pfx_colon[PFXSIZ + 1];
extern char             loc_pfx_colon[PFXSIZ + 1];
extern char             nntp_obd[GCMAXPTH];
extern HMCVFILE         nntp_mcv;
extern HMCVFILE         nntpd_mcv;
extern GBOOL            nntdshdr;
extern int              nntdprt;
extern struct ip_filter ip_filters[16];
extern unsigned long    mmaxtim;
extern unsigned long    mmintim;
extern unsigned long    mzertim;
extern unsigned long    mrsptim;
extern unsigned long    mloadpct;

extern short            in_impmsg;

/* Cross-TU functions: galnntpd.c */
void ini_nntrcv(void);

/* Cross-TU functions: galnntp.c */
void  add2db(const struct message *msg, const char *mid);
void  cvtFrom(char *dst, const char *userid);
char *getref(const struct message *msg);
char *crpstr(char *str, unsigned char ch);
GBOOL makeUniqueFName(char *path, const char *ext);
char *nmsgid(char *dst);

/* Public DLL entrypoints */
void init__galnntp(void);
void initwc__galnntp(void);

#ifdef __cplusplus
}
#endif

#endif /* GALNNTP_INT_H */
