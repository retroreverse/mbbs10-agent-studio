/*
 * galtcpip.h -- Public API, constants, data exports, recovered structs, and
 *               message-number definitions for GALTCPIP.DLL.
 */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#include <stdio.h>

#if !defined(_WINSOCKAPI_) && !defined(_WINSOCK2API_)
#ifdef FD_SETSIZE
#undef FD_SETSIZE
#endif
#define FD_SETSIZE 512
#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*--- Message-number definitions derived from "GALTCPIP.msg" -------------*/

#define HOSTDENY    1
#define IPADDR      3
#define AUDINC      4
#define AUDREJ      5
#define AUDTRM      6
#define AUDSVERR    7
#define CNTFIL      8
#define SNDWIN     10
#define RCVWIN     11
#define SOCKMEM    12
#define DBGTCP     13
#define DBGTCPFN   14
#define DBGTCPHP   15
#define DBGTSKEP   16

/*--- General constants --------------------------------------------------*/

#ifndef INET_ADDR_ERR
#define INET_ADDR_ERR 0xFFFFFFFFUL
#endif

#ifndef __DATSTM_DEFINED
#define __DATSTM_DEFINED
struct datstm {                                                       /* 0x18 bytes */
    unsigned short (*snkwin)(struct datstm *dsp);                     /* 00 */
    void (*hrsone)(struct datstm *dsp, char byte);                    /* 04 */
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc,        /* 08 */
                             unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);       /* 0C */
    char *snkloc;                                                     /* 10 */
    unsigned short snkmax;                                            /* 14 */
    unsigned short flags;                                             /* 16 */
};

struct bufstm {                                                       /* 0x24 bytes */
    struct datstm datstm;                                             /* 00 */
    char *buffer;                                                     /* 18 */
    unsigned int bufsiz;                                              /* 1C */
    unsigned int bufcnt;                                              /* 20 */
};
#endif /* __DATSTM_DEFINED */

#define TCPOSZ      128             /* size of TCP/IP output staging buffer */
#define TCPDSC      0x01            /* disconnect in progress               */

/*--- Socket event notification constants --------------------------------*/

#define TNFRECV     0               /* notify of recv() opportunity         */
#define TNFSEND     1               /* notify of send() opportunity         */
#define TNFACCP     2               /* notify of accept() opportunity       */
#define TNFCONN     3               /* notify of connect() completion       */
#define TNFQUAN     4               /* number of tnftype values             */

#define TNFRA       0               /* inner index for RECV and ACCEPT      */
#define TNFSC       1               /* inner index for SEND and CONNECT     */
#define TNFNUM      2               /* number of inner sktmap rows          */

/*--- Incoming call rejection reasons (ijreas) ---------------------------*/

#define IJRFULL     1               /* no room for incoming call            */
#define IJRSHUT     2               /* server shutting down                 */
#define IJRDENY     3               /* (*hstalw)() rejected                 */
#define IJRNONE     4               /* not rejected: ->incall(1)            */
#define IJRULIM     5               /* user license limit exceeded          */
#define IJRALIM     6               /* app limit on connections (maxstt)    */

/*--- tcpdial() / udpdial() return values --------------------------------*/

#define DLERRS      -1              /* socket() error                       */
#define DLERRI      -2              /* ioctl() error                        */
#define DLERRR      -3              /* setsockopt(SO_REUSEADDR) error       */
#define DLERRB      -5              /* bind() error                         */
#define DLCNOW       6              /* success, socket available now        */
#define DLERRC      -7              /* connect() error                      */
#define DLCING       8              /* connect() deferred, select for send  */

/*--- GCDI interrupt macros ----------------------------------------------*/

#define dealwith_cdi_interrupts   int savifl
#define allow_cdi_interrupts      (savifl = __allow_cdi_interrupts())
#define prevent_cdi_interrupts    (savifl = __prevent_cdi_interrupts())
#define restore_cdi_interrupts    (__restore_cdi_interrupts(savifl))

/*--- Public structures --------------------------------------------------*/

struct callinf {                    /* accepted call info (4 bytes)         */
    int socket;                     /* 00: newly accepted socket            */
};

struct callque {                    /* accepted call queue (12 bytes)       */
    int maxque;                     /* 00: max entries in accept queue      */
    int numque;                     /* 04: current entries in accept queue  */
    struct callinf *que;            /* 08: queue array ([0] = oldest)       */
};

struct svrinf {                     /* registered server info (0x28 bytes)  */
    char *name;                     /* 00: server name (e.g. "FTP")         */
    struct svrinf *next;            /* 04: next server in svrhead list      */
    int port;                       /* 08: TCP listening port               */
    int backlog;                    /* 0C: listen() backlog                 */
    int svrskt;                     /* 10: server listening socket          */
    void (*incall)(int gotchn);     /* 14: incoming call callback           */
    int maxstt;                     /* 18: max concurrent connections       */
    struct callque callque;         /* 1C: accepted call queue              */
};

struct tcpipinf {                   /* per-channel TCP/IP info (0xD8 bytes) */
    struct bufstm outsnk;           /* 00: output sink (MUST BE FIRST)      */
    char outstg[TCPOSZ];            /* 24: output staging buffer            */
    struct datstm *cdidst;          /* A4: GSBL input sink from btucdi()    */
    struct svrinf *server;          /* A8: handling server (NULL if none)   */
    struct in_addr inaddr;          /* AC: client IPv4 address              */
    int port;                       /* B0: client port (network byte order) */
    int socket;                     /* B4: client socket handle             */
    int unum;                       /* B8: user/channel number              */
    char flags;                     /* BC: TCPDSC                           */
    long bytcnt;                    /* C0: extra bytes transferred          */
    unsigned long tckcon;           /* C4: lngtck when connection accepted  */
    char spare[200 - 187];          /* C8: padding/reserved (total 0xD8)    */
};

struct sktmap {                     /* socket event handler entry (8 bytes) */
    void (*evthdl)(void *);         /* 00: event handler callback           */
    void *ptr;                      /* 04: app-specific callback argument   */
};

#define sktmapped(idx, skt) sktmap[(idx) * FD_SETSIZE + (skt)]

struct ftc {                        /* TCP file transfer control (0x78 B)   */
    char filnam[80];                /* 00: file pathname                    */
    int socket;                     /* 50: TCP socket (-1 when closed)      */
    void (*cb)(int status);         /* 54: completion/status callback       */
    short flags;                    /* 58: bit 0=send(1)/recv(0), bit 1=app */
    char *buf;                      /* 5C: transfer buffer (sndfiltcp)      */
    int bufsiz;                     /* 60: transfer buffer size             */
    unsigned int bufcnt;            /* 64: valid bytes in buf               */
    unsigned long maxsiz;           /* 68: max receive byte limit           */
    FILE *fp;                       /* 6C: open FILE stream                 */
    unsigned long tck;              /* 70: hrtval() at last I/O             */
    unsigned long bytcnt;           /* 74: total bytes transferred          */
};

/*--- Exported data ------------------------------------------------------*/

#ifndef GALTCPIP_INTERNAL
#ifndef GALTCPIP_API
#define GALTCPIP_API
#endif
#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA void *tcpmg;
GALTCPIP_DATA char *ipaddr;
GALTCPIP_DATA unsigned long ipaddrb;
GALTCPIP_DATA unsigned long iproutb;
GALTCPIP_DATA unsigned long netmaskb;
GALTCPIP_DATA unsigned int netmtu;
GALTCPIP_DATA char audinc;
GALTCPIP_DATA char audrej;
GALTCPIP_DATA char audtrm;
GALTCPIP_DATA int sndwin;
GALTCPIP_DATA int rcvwin;
GALTCPIP_DATA char *hostdeny;
GALTCPIP_DATA struct svrinf *svrhead;
GALTCPIP_DATA struct tcpipinf *tcpipinf;
GALTCPIP_DATA struct sockaddr_in claddr;
GALTCPIP_DATA int clskt;
GALTCPIP_DATA int nfyskt;
GALTCPIP_DATA int sndact;
GALTCPIP_DATA char *tcposb;
GALTCPIP_DATA unsigned long selewb;
GALTCPIP_DATA unsigned long accewb;
GALTCPIP_DATA char tcpip_kid[];
GALTCPIP_DATA int tnfidx[TNFQUAN];
GALTCPIP_DATA int tnfclosed;
GALTCPIP_DATA short (*hstalw)(unsigned long hostip);
GALTCPIP_DATA int ijreas;
GALTCPIP_DATA int selflags[TNFQUAN];
GALTCPIP_DATA int numnfy;
GALTCPIP_DATA void *sktsel;
GALTCPIP_DATA fd_set *fdscptr;
GALTCPIP_DATA unsigned int fdscbits;
GALTCPIP_DATA unsigned int fdscmsk;
GALTCPIP_DATA char fdscj;
GALTCPIP_DATA int fdscskt;
GALTCPIP_DATA struct sktmap *sktmap;
GALTCPIP_DATA int *sktarr;
GALTCPIP_DATA int *sktunm;
GALTCPIP_DATA int numfrcv;
GALTCPIP_DATA int numfsnd;
#else
#define GALTCPIP_API
#endif

/*--- Exported API -------------------------------------------------------*/

GALTCPIP_API void init__tcpip(void);
GALTCPIP_API void init__galtcpip(void);
GALTCPIP_API void initwc__galtcpip(void);

GALTCPIP_API int regtcpsvr(char *name, int port, int backlog,
                           void (*incall)(int gotchn));
GALTCPIP_API void svrMaxque(int maxque);
GALTCPIP_API void svrMaxstt(int maxstt);
GALTCPIP_API void rejinc(char *svr, char *why);

GALTCPIP_API unsigned short tcpmit(struct datstm *dsp, char *srcloc,
                                   unsigned short nwant);
GALTCPIP_API unsigned short tcpskw(struct datstm *dsp);
GALTCPIP_API void tcpdmv(struct datstm *dsp, unsigned short nactual);

GALTCPIP_API void tcpinc(struct tcpipinf *tip);
GALTCPIP_API void tcpsnd(struct tcpipinf *tip);
GALTCPIP_API int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
GALTCPIP_API void audtcptfc(char *title, long bytcnt);

GALTCPIP_API int tcpdial(struct in_addr inaddr, unsigned int port,
                         unsigned int fromport, int *psocket);
GALTCPIP_API int udpdial(unsigned int fromport, int *psocket);

GALTCPIP_API void nonblock(int skt);
GALTCPIP_API void oobinline(int skt);
GALTCPIP_API unsigned long recvbw(int skt);
GALTCPIP_API unsigned int sendba(int skt);
GALTCPIP_API void rwnmgr(int socket, int nroom, int *curwin);
GALTCPIP_API int rwnadj(int socket, int bufsiz, int bufavl, int hyster,
                        int *curwin);
GALTCPIP_API int setsndwin(int socket, int swin);
GALTCPIP_API int setrcvwin(int socket, int rwin);

GALTCPIP_API int dftnetmask(unsigned long ipaddr_n, unsigned long *netmask);
GALTCPIP_API int chknetmask(unsigned long netmask);

GALTCPIP_API int sndop(struct tcpipinf *tip, char *bytes, int nbytes);
GALTCPIP_API void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr,
                         int unum);
GALTCPIP_API void sktcnc(int tnftype, int skt);
GALTCPIP_API void clssvr(int unum, int skt, int port);
GALTCPIP_API int clsskt(int skt);
GALTCPIP_API void byetcp(int msgnum, ...);

GALTCPIP_API int iskopen(void);
GALTCPIP_API void iskclose(int oldicx);
GALTCPIP_API int __allow_cdi_interrupts(void);
GALTCPIP_API int __prevent_cdi_interrupts(void);
GALTCPIP_API void __restore_cdi_interrupts(int savifl);
GALTCPIP_API void __socklst(void);

GALTCPIP_API void svrcatast(char *type, int port);
GALTCPIP_API void svrfail(int unum, char *type, int port);
GALTCPIP_API void tcpfail(int unum, char *fmt, ...);
GALTCPIP_API char *tcpErrStg(int tcperrno);

GALTCPIP_API int addSktIdx(int skt);
GALTCPIP_API int getSktIdx(int skt);
GALTCPIP_API int getIdxSkt(int idx);
GALTCPIP_API void rmvSktIdx(int skt);
GALTCPIP_API int getTCPConnectInfo(int unum, char *ipstr, int *pport);

GALTCPIP_API int cntftc(void);
GALTCPIP_API void ftcabt(void);
GALTCPIP_API int rcvfiltcp(struct ftc *f);
GALTCPIP_API int sndfiltcp(struct ftc *f);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
