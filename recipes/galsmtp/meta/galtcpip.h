/*
 * galtcpip.h -- GALTCPIP.DLL imports for galsmtp.dll.
 * Functions are in THUNKS (no dllimport); [DATA] globals use dllimport.
 */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TCPOSZ 128

#define IJRFULL 1
#define IJRSHUT 2
#define IJRDENY 3
#define DLCNOW  6
#define DLCING  8

struct datstm;

struct bufstm {
    char         unused[0x24];
};

struct svrinf;

struct tcpipinf {
    struct bufstm   outsnk;        /* 0x00 */
    char            outstg[TCPOSZ];/* 0x24 */
    struct datstm  *cdidst;        /* 0xA4 */
    struct svrinf  *server;        /* 0xA8 */
    struct in_addr  inaddr;        /* 0xAC */
    int             port;          /* 0xB0 */
    int             socket;        /* 0xB4 */
    int             unum;          /* 0xB8 */
    char            flags;         /* 0xBC */
    long            bytcnt;        /* 0xC0 */
    unsigned long   tckcon;        /* 0xC4 */
    char            spare[16];     /* 0xC8..0xD7 */
};

#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA struct tcpipinf *tcpipinf;
GALTCPIP_DATA int              clskt;
GALTCPIP_DATA int              ijreas;
GALTCPIP_DATA int              sndact;
GALTCPIP_DATA char            *ipaddr;

void init__tcpip(void);
int regtcpsvr(char *name, int port, int backlog,
              void (*incall)(int gotchn));
void rejinc(char *svr, char *why);
void tcpinc(struct tcpipinf *tip);
void sktnfy(int tnftype, int skt, void (*evthdl)(void *), void *ptr, int unum);
void byetcp(int msgnum, ...);
int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
int tcpdial(struct in_addr inaddr, unsigned int port,
            unsigned int fromport, int *psocket);
void sktcnc(int tnftype, int skt);
int clsskt(int skt);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
