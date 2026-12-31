/* galtcpip.h - MajorBBS v10 TCP/IP subsystem (GALTCPIP.DLL) imported socket and network APIs. */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#ifndef DLLIMP
#define DLLIMP __declspec(dllimport)
#endif

#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>
#include "wgserver.h"

#define TCPOSZ  128
#define TNFRECV 0

struct tcpipinf {
    struct bufstm outsnk;
    char outstg[TCPOSZ];
    struct datstm *cdidst;
    void *server;
    struct in_addr inaddr;
    int port;
    int socket;
    int unum;
    char flags;
    long bytcnt;
    unsigned long tckcon;
    char spare[216 - 200];
};

DLLIMP extern struct tcpipinf *tcpipinf;
DLLIMP extern int clskt;

void init__tcpip(void);
int regtcpsvr(const char *name, int port, int backlog, void (*incall)(int gotchn));
void rejinc(const char *svr, const char *why);
void tcpinc(struct tcpipinf *tip);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void byetcp(int msgnum, ...);

#endif
