/* galtcpip.h - MajorBBS v10 TCP/IP subsystem (GALTCPIP.DLL) imported socket and network APIs. */
#ifndef GALTCPIP_H
#define GALTCPIP_H

#define TCPOSZ  128
#define TCPDSC  0x01

#define TNFRECV 0
#define TNFSEND 1

#define IJRFULL 1
#define IJRSHUT 2
#define IJRDENY 3

struct datstm {
    unsigned short (*snkwin)(struct datstm *dsp);                                      /* 0x00 */
    void (*hrsone)(struct datstm *dsp, char byte);                                     /* 0x04 */
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc, unsigned short nwant);  /* 0x08 */
    void (*didmov)(struct datstm *dsp, unsigned short nactual);                        /* 0x0C */
    char *snkloc;                                                                      /* 0x10 */
    unsigned short snkmax;                                                             /* 0x14 */
    unsigned short flags;                                                              /* 0x16 */
};

struct bufstm {
    struct datstm datstm;                                                              /* 0x00 */
    char *buffer;                                                                      /* 0x18 */
    unsigned int bufsiz;                                                               /* 0x1C */
    unsigned int bufcnt;                                                               /* 0x20 */
};

struct svrinf {
    char *name;                                                                        /* 0x00 */
    struct svrinf *next;                                                               /* 0x04 */
    int port;                                                                          /* 0x08 */
    int backlog;                                                                       /* 0x0C */
    int svrskt;                                                                        /* 0x10 */
    void (*incall)(int gotchn);                                                        /* 0x14 */
};

struct tcpipinf {
    struct bufstm outsnk;                                                              /* 0x00 */
    char outstg[TCPOSZ];                                                               /* 0x24 */
    struct datstm *cdidst;                                                             /* 0xA4 */
    struct svrinf *server;                                                             /* 0xA8 */
    struct in_addr inaddr;                                                             /* 0xAC */
    int port;                                                                          /* 0xB0 */
    int socket;                                                                        /* 0xB4 */
    int unum;                                                                          /* 0xB8 */
    char flags;                                                                        /* 0xBC */
    long bytcnt;                                                                       /* 0xC0 */
    unsigned long tckcon;                                                              /* 0xC4 */
    char spare[216 - 200];                                                             /* 0xC8 (total 0xD8) */
};

#ifdef GALTCPIP_EXPORTS
#define GALTCPIP_DATA extern __declspec(dllexport)
#else
#define GALTCPIP_DATA extern __declspec(dllimport)
#endif

GALTCPIP_DATA struct tcpipinf *tcpipinf;
GALTCPIP_DATA int clskt;
GALTCPIP_DATA int ijreas;

void init__tcpip(void);
int regtcpsvr(const char *name, int port, int backlog, void (*incall)(int gotchn));
void rejinc(const char *svr, const char *why);
void tcpsnd(struct tcpipinf *tip);
void audtcptfc(const char *title, long bytcnt);
int sndop(struct tcpipinf *tip, void *buf, int len);
void sktnfy(int tnftype, int skt, void (*evthdl)(), void *ptr, int unum);
void sktcnc(int tnftype, int skt);
int iskopen(void);
void iskclose(int oldicx);
int __allow_cdi_interrupts(void);
void __restore_cdi_interrupts(int savifl);
void svrfail(int unum, const char *type, int port);

#endif
