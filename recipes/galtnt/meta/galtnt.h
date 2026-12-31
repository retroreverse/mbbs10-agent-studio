/* galtnt.h - Public exported API and structure declarations for GALTNT. */
//  Message-number definitions derived from "galtnt.msg"
#ifndef GALTNT_H
#define GALTNT_H

#define TNTCHG      1
#define TNTKCHG     2
#define PORTKEY     3
#define ABTKEY      4
#define BNCKEY      5
#define MAXTNT      7
#define TNTGO       8
#define CONTWT      9
#define ABTSTG     10
#define ABTSEC     11
#define XITSTG     12
#define AUDCON     13
#define AUDDSC     14
#define TNTHOST    16
#define TNTSHOST   17
#define TNTHLP1    18
#define TNTHLPP1   19
#define TNTHLP4    20
#define TNTHLPP4   21
#define TNTCONFL   22
#define TNTNOPAG   23
#define TNTMANY    24
#define TNTZMANY   25
#define CANTBNC    26
#define CANTPRT    27
#define BADPRT     28
#define LOOKING    29
#define CONNING    30
#define LUPERR     31
#define CONNED     32
#define DISCHELP   33
#define DISCAHLP   34
#define NOSGA      35
#define AYTREPL    36
#define OPOVFL     37
#define SOCKERR    38
#define IOCLERR    39
#define CONNERR    40
#define IMMERR     41
#define RCVERR     42
#define SNDERR     43
#define IRUPT      44
#define SVREND     45
#define SVRDISC    46
#define ABORTED    47
#define CONTMO     48

/* VDA flags bits */
#define TNC_ASCII   0x01
#define TNC_FLOW    0x02
#define TNC_BS      0x04
#define TNC_RK      0x08
#define TNC_RS      0x10
#define TNC_LASTCR  0x20
#define TNC_NB      0x40

#define TNCOBSZ     256

struct tncinf {                        /* 0x270 bytes */
    struct tnoscb tnoscb;              /* 0x000 */
    char rsv01c;                       /* 0x01C */
    char outbuf[TNCOBSZ];              /* 0x01D */
    unsigned int outcnt;               /* 0x120 */
    int socket;                        /* 0x124 */
    int port;                          /* 0x128 */
    unsigned long abttck;              /* 0x12C */
    int abtidx;                        /* 0x130 */
    unsigned short contck;             /* 0x134 */
    struct dns dns;                    /* 0x138 */
    unsigned long tckcon;              /* 0x254 */
    long bytcnt;                       /* 0x258 */
    int rcvwin;                        /* 0x25C */
    int binret;                        /* 0x260 */
    int rembincnt;                     /* 0x264 */
    int locbincnt;                     /* 0x268 */
    unsigned long flags;               /* 0x26C */
};

#ifndef GALTNT_INTERNAL
#define GALTNT_DATA extern __declspec(dllimport)
#else
#define GALTNT_DATA extern
#endif

GALTNT_DATA int tncstt;

void init__galtnt(void);
void initwc__galtnt(void);
int sndopc(char *buf, int len);
void tncrcv(struct tncinf *tnc);
void tncsnd(struct tncinf *tnc);

#endif /* GALTNT_H */
