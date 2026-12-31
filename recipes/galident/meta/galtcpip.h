/* galtcpip.h - MajorBBS v10 TCP/IP subsystem (GALTCPIP.DLL) imported socket and network APIs. */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#define AF_INET      2
#define SOCKET_ERROR (-1)
#define TNFRECV      0               /* sktnfy(): notify on data received    */

struct in_addr {
    unsigned long s_addr;
};

struct sockaddr {
    unsigned short sa_family;
    char sa_data[14];
};

struct sockaddr_in {
    short sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    char sin_zero[8];
};

int __stdcall getsockname(unsigned int s, struct sockaddr *name, int *namelen);
char * __stdcall inet_ntoa(struct in_addr in);
unsigned short __stdcall ntohs(unsigned short netshort);
int __stdcall send(unsigned int s, const char *buf, int len, int flags);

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

/* Per-channel TCP/IP session information */
struct tcpipinf {
    struct bufstm outsnk;
    char outstg[128];
    struct datstm *cdidst;
    void *server;
    struct in_addr inaddr;
    int port;
    int socket;
    int unum;
    char flags;
    long bytcnt;
    unsigned long tckcon;
    char spare[200 - 187];
};

extern __declspec(dllimport) struct tcpipinf *tcpipinf;
extern __declspec(dllimport) int *sktunm;     /* socket index -> usrnum (-1 = none) */
extern __declspec(dllimport) int clskt;       /* socket of the incoming call   */

void init__tcpip(void);
/* Register a TCP listener; incall(gotchn) is called for each connection */
int regtcpsvr(const char *name, int port, int backlog, void (*incall)(int gotchn));
void rejinc(const char *svr, const char *why); /* log a rejected incoming call */
void tcpinc(struct tcpipinf *tip);
void sktnfy(int tnftype, int skt, void (*evthdl)(struct tcpipinf *), void *ptr, int unum);
int getIdxSkt(int idx);            /* socket handle for socket index       */

#endif
