/*
 * galtcpip.h -- GALTCPIP.DLL imports and structures used by GALDMA.DLL.
 */
#ifndef GALTCPIP_H
#define GALTCPIP_H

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

#define IJRFULL     1
#define IJRSHUT     2
#define IJRDENY     3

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

struct tcpipinf {                   /* 0xD8 bytes */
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

/*--- [DATA] imports -----------------------------------------------------*/

#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA int ijreas;
GALTCPIP_DATA int clskt;
GALTCPIP_DATA struct tcpipinf *tcpipinf;

/*--- Thunked function imports -------------------------------------------*/

void init__tcpip(void);
void regtcpsvr(const char *name, int port, int backlog,
               void (*incall)(int gotchn));
void rejinc(const char *svrname, const char *reason);
void tcpsnd(struct tcpipinf *tp);
void audtcptfc(const char *label, long bytes);
void sktnfy(int type, int skt, void (*evthdl)(void *), void *ptr, int unum);
void sktcnc(int type, int skt);
void byetcp(int msgnum, ...);
int iskopen(void);
void iskclose(int sav);
int __allow_cdi_interrupts(void);
void __restore_cdi_interrupts(int savifl);
void svrfail(int unum, const char *op, int port);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
