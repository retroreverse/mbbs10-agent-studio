/*
 * galtcpip.h -- GALTCPIP.DLL imports for galpop3.dll.
 * Functions are in THUNKS (no dllimport); [DATA] globals use dllimport.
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

#define TCPOSZ 128

#ifndef __DATSTM_DEFINED
#define __DATSTM_DEFINED
struct datstm {
    unsigned short (*snkwin)(struct datstm *dsp);
    void (*hrsone)(struct datstm *dsp, char byte);
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc, unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);
    char *snkloc;
    unsigned short snkmax;
    unsigned short flags;
};

struct bufstm {
    struct datstm datstm;
    char *buffer;
    unsigned int bufsiz;
    unsigned int bufcnt;
};
#endif

struct svrinf;

struct tcpipinf {                   /* per-channel TCP/IP info (0xD8 bytes) */
    struct bufstm   outsnk;         /* 0x00 */
    char            outstg[TCPOSZ]; /* 0x24 */
    struct datstm  *cdidst;         /* 0xA4 */
    struct svrinf  *server;         /* 0xA8 */
    struct in_addr  inaddr;         /* 0xAC */
    int             port;           /* 0xB0 */
    int             socket;         /* 0xB4 */
    int             unum;           /* 0xB8 */
    char            flags;          /* 0xBC */
    long            bytcnt;         /* 0xC0 */
    unsigned long   tckcon;         /* 0xC4 */
    char            spare[16];      /* 0xC8..0xD7 */
};

#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA struct tcpipinf *tcpipinf;
GALTCPIP_DATA int              clskt;

void init__tcpip(void);
int  regtcpsvr(char *name, int port, int backlog, void (*incall)(int gotchn));
void rejinc(char *svr, char *why);
void tcpinc(struct tcpipinf *tip);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void sktcnc(int tnftype, int skt);
void byetcp(int msgnum, ...);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
