/* galtcpip.h - MajorBBS v10 TCP/IP subsystem (GALTCPIP.DLL) imported socket and network APIs. */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#define IPADDR  3

#define TNFRECV 0
#define TNFSEND 1

extern __declspec(dllimport) void *tcpmg;
extern __declspec(dllimport) int nfyskt;

void init__tcpip(void);
int udpdial(unsigned int fromport, int *psocket);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void sktcnc(int tnftype, int skt);
int clsskt(int skt);
char *tcpErrStg(int tcperrno);

#endif /* GALTCPIP_H */
