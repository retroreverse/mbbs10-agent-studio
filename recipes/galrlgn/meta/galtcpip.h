/* galtcpip.h - MajorBBS v10 TCP/IP subsystem (GALTCPIP.DLL) imported socket and network APIs. */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#ifndef _WINSOCK2API_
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

extern __declspec(dllimport) int sndact;
extern __declspec(dllimport) unsigned long ipaddrb;

void init__tcpip(void);
int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
void nonblock(int skt);
int rwnadj(int socket, int bufsiz, int bufavl, int hyster, int *curwin);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void sktcnc(int tnftype, int skt);
int clsskt(int skt);
char *tcpErrStg(int tcperrno);

#ifdef __cplusplus
}
#endif

#endif /* GALTCPIP_H */
