/*
 * galtcpip.h -- Public API and data exports for GALTCPIP.DLL.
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

#define TNFRECV     0
#define TNFSEND     1
#define TNFACCP     2
#define TNFCONN     3

#define DLCNOW      6
#define DLCING      8

#ifndef GALTCPIP_API
#define GALTCPIP_API
#endif
#ifndef GALTCPIP_DATA
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA int rcvwin;

GALTCPIP_API int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
GALTCPIP_API int tcpdial(struct in_addr inaddr, unsigned int port,
                         unsigned int fromport, int *psocket);
GALTCPIP_API void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr,
                         int unum);
GALTCPIP_API void sktcnc(int tnftype, int skt);
GALTCPIP_API int clsskt(int skt);
GALTCPIP_API char *tcpErrStg(int tcperrno);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
