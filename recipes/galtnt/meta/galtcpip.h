/*
 * galtcpip.h -- Public API, constants, data exports, and recovered structs
 *               for GALTCPIP.DLL used by GALTNT.DLL.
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

/*--- Socket event notification constants --------------------------------*/

#define TNFRECV     0
#define TNFSEND     1
#define TNFACCP     2
#define TNFCONN     3
#define TNFQUAN     4

/*--- tcpdial() / udpdial() return values --------------------------------*/

#define DLERRS      -1
#define DLERRI      -2
#define DLERRR      -3
#define DLERRB      -5
#define DLCNOW       6
#define DLERRC      -7
#define DLCING       8

/*--- Exported data ------------------------------------------------------*/

#ifndef GALTCPIP_INTERNAL
#define GALTCPIP_DATA extern __declspec(dllimport)
#else
#define GALTCPIP_DATA extern __declspec(dllexport)
#endif

GALTCPIP_DATA int sndact;
GALTCPIP_DATA int tnfclosed;

/*--- Exported API (all thunked in GALTNT.DLL) ---------------------------*/

void init__tcpip(void);
int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
int tcpdial(struct in_addr inaddr, unsigned int port,
            unsigned int fromport, int *psocket);
void oobinline(int skt);
void rwnmgr(int socket, int nroom, int *curwin);
int rwnadj(int socket, int bufsiz, int bufavl, int hyster, int *curwin);
int setrcvwin(int socket, int rwin);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void sktcnc(int tnftype, int skt);
int clsskt(int skt);
char *tcpErrStg(int tcperrno);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
