/*
 * galtcpip.h -- Public API, constants, data exports, and recovered structs
 *               for GALTCPIP.DLL (adjusted for GALWEBD.DLL's THUNKS table).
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

#define TCPOSZ      128
#define TCPDSC      0x01

#define TNFRECV     0
#define TNFSEND     1
#define TNFACCP     2
#define TNFCONN     3
#define TNFQUAN     4

#define IJRFULL     1
#define IJRSHUT     2
#define IJRDENY     3
#define IJRNONE     4
#define IJRULIM     5
#define IJRALIM     6

#define dealwith_cdi_interrupts   int savifl
#define allow_cdi_interrupts      (savifl = __allow_cdi_interrupts())
#define restore_cdi_interrupts    (__restore_cdi_interrupts(savifl))

struct callinf {
    int socket;
};

struct callque {
    int maxque;
    int numque;
    struct callinf *que;
};

struct svrinf {
    char *name;
    struct svrinf *next;
    int port;
    int backlog;
    int svrskt;
    void (*incall)(int gotchn);
    int maxstt;
    struct callque callque;
};

struct tcpipinf {
    struct bufstm outsnk;           /* 00 */
    char outstg[TCPOSZ];            /* 24 */
    struct datstm *cdidst;          /* A4 */
    struct svrinf *server;          /* A8 */
    struct in_addr inaddr;          /* AC */
    int port;                       /* B0 */
    int socket;                     /* B4 */
    int unum;                       /* B8 */
    char flags;                     /* BC */
    long bytcnt;                    /* C0 */
    unsigned long tckcon;           /* C4 */
    char spare[200 - 187];          /* C8 */
};

#ifndef GALTCPIP_API
#define GALTCPIP_API
#endif
#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA struct tcpipinf *tcpipinf;
GALTCPIP_DATA int clskt;
GALTCPIP_DATA int ijreas;

GALTCPIP_API void init__tcpip(void);
GALTCPIP_API int regtcpsvr(char *name, int port, int backlog,
                           void (*incall)(int gotchn));
GALTCPIP_API void svrMaxque(int maxque);
GALTCPIP_API void svrMaxstt(int maxstt);
GALTCPIP_API void rejinc(char *svr, char *why);
GALTCPIP_API void tcpsnd(struct tcpipinf *tip);
GALTCPIP_API void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr,
                         int unum);
GALTCPIP_API void sktcnc(int tnftype, int skt);
GALTCPIP_API int clsskt(int skt);
GALTCPIP_API void byetcp(int msgnum, ...);
GALTCPIP_API int iskopen(void);
GALTCPIP_API void iskclose(int oldicx);
GALTCPIP_API int __allow_cdi_interrupts(void);
GALTCPIP_API void __restore_cdi_interrupts(int savifl);
GALTCPIP_API void svrfail(int unum, char *type, int port);
GALTCPIP_API char *tcpErrStg(int tcperrno);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
