/* galfing.h - Public exported API and structure declarations for GALFING. */
//  Message-number definitions derived from "galfing.msg"  
#ifndef GALFING_H
#define GALFING_H

#define FNGCHG      1   /* credits charged per request */
#define MAXFNG      3   /* max outgoing Finger requests */
#define FNGGO       4   /* allow /finger shorthand for /go finger? */
#define FNGTWT      5   /* connect wait, seconds (-1 = forever) */
#define AUDFNG      6   /* audit outgoing requests? */
#define FNGWHAT     8   /* prompt; also substt: awaiting request */
#define FNGHLP1     9   /* help text, part 1 */
#define FNGHLP3    10   /* help text, part 3 (DNS help between) */
#define FNGNOPAG   11   /* Sysop: /finger did not reach module */
#define FNGMANY    12   /* too many users fingering */
#define FNGZMANY   13   /* Finger client disabled (MAXFNG=0) */
#define NOCREDS    14   /* not enough credits */
#define LOOKING    15   /* "Looking up..."; also substt */
#define CONNING    16   /* "Connecting..."; also substt */
#define LUPERR     17   /* DNS lookup failed */
#define CONNED     18   /* "Connected"; also substt */
#define CONNERR    19   /* connect failed */
#define CONTMO     20   /* connect timed out */
#define IMMERR     21   /* connection refused/failed */
#define RCVERR     22   /* receive error */
#define SNDERR     23   /* send error */
#define SVREND     24   /* server closed connection */
#define SVRDISC    25   /* server reset connection */

#define FNGOSIZ     256         /* request (send) buffer size           */
#define FNGISIZ     2048        /* receive buffer size (vdatmp)         */

/* Per-channel Finger client session (vdaptr) */
struct fnginf {
    char sndbuf[FNGOSIZ];   /* 0x000 request to send ("user\r\n")   */
    unsigned int sbfcnt;    /* 0x100 bytes left to send             */
    struct in_addr inaddr;  /* 0x104 */
    int socket;             /* 0x108 socket, -1 = none               */
    unsigned short sttime;  /* 0x10C connect start time (1/16 sec)  */
    struct dns dns;         /* 0x110 DNS lookup block               */
    unsigned long tckonl;   /* 0x22C connect time (for audit)       */
    unsigned long byttfc;   /* 0x230 bytes of traffic               */
    int rcvwin;             /* 0x234 current TCP receive window     */
    int lstoba;             /* 0x238 last btuoba() seen             */
};

#define fngptr ((struct fnginf *)vdaptr)

void init__galfing(void);

#endif
