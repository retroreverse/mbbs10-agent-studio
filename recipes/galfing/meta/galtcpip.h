/* galtcpip.h - MajorBBS v10 TCP/IP subsystem (GALTCPIP.DLL) imported socket and network APIs. */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#define TNFRECV 0
#define TNFSEND 1
#define TNFACCP 2
#define TNFCONN 3

#define DLCNOW  6
#define DLCING  8

extern __declspec(dllimport) char *ipaddr;
extern __declspec(dllimport) int rcvwin;
extern __declspec(dllimport) int sndact;

void init__tcpip(void);
int sndmgr(char *buffer, unsigned int *bufcnt, int socket);
int tcpdial(struct in_addr inaddr, unsigned int port, unsigned int fromport, int *psocket);
void rwnmgr(int socket, int nroom, int *curwin);
int rwnadj(int socket, int bufsiz, int bufavl, int hyster, int *curwin);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void sktcnc(int tnftype, int skt);
int clsskt(int skt);
char *tcpErrStg(int tcperrno);

#endif
