/* galdns.h - MajorBBS v10 DNS resolver (GALDNS.DLL) imported API declarations. */
//  Message-number definitions derived from "GALDNS.msg"
#ifndef GALDNS_H
#define GALDNS_H

#ifndef _WINSOCK2API_
#include <winsock2.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define HOSTNAM     1
#define DOMAIN      2
#define IPNSVR      3
#define SVRONL      4
#define RSCHED      5
#define ETCHOST     6
#define HOSTGO      7
#define DNSHELP     9
#define DNSIPHLP   10
#define LOOKUP     11
#define HSTNOPAG   12
#define LOOKING    13
#define LUPERR     14
#define LUPNUM     15
#define LUPHOSTS   16
#define LUPDNS     17
#define LUPADDL    18
#define LUPBUST    19

/*--- constants from RFC-1035 --------------------------------------------*/
#define DNSPORT    53              /* TCP/IP port for DNS servers          */
#define INCLASS    1               /* Class for Internet domain space      */
#define TYPENONE   0               /* no lookup in progress                */
#define TYPEA      1               /* address type resource records        */
#define TYPECNAME  5               /* canonical name type resource records */
#define TYPEMX     15              /* mail exchanger type resource records */
#define DNSNSZ     (255 + 1)       /* domain name storage space (incl NUL) */

/*--- DNS header flags from RFC-1035 -------------------------------------*/
#define DNSFQR     0x8000          /* QR: 1=response, 0=query              */
#define DNSFOP     0x7800          /* opcode: 0=standard                   */
#define DNSFAA     0x0400          /* AA: authoritative answer             */
#define DNSFTC     0x0200          /* TC: truncated datagram               */
#define DNSFRD     0x0100          /* RD: recursion desired                */
#define DNSFRA     0x0080          /* RA: recursion available              */
#define DNSFRC     0x000F          /* rcode: 0=no error, 3=name error      */
#define DNSFNE     0x0003          /* name error: rcode=3                  */

struct dns {                       /* DNS information, allocated by appl   */
    char name[DNSNSZ];             /* 0x000: domain name, supplied by appl */
    char *dmnsfx;                  /* 0x100: where domain suffix was added */
    void (*callbk)(struct dns *dnsptr); /* 0x104: app call-back vector     */
    int status;                    /* 0x108: status codes (>=0 is ok)      */
    unsigned char atm;             /* 0x10C: attempt to send, 0..NUMATM-1  */
    int atmsec;                    /* 0x110: seconds til give up attempt   */
    int numaddr;                   /* 0x114: total # of in_addr's to rec   */
    struct in_addr inaddr[1];      /* 0x118: first (or only) address       */
};

#define MAXHSTS    16              /* max host names stored in 'dnshstex'  */

struct dnshstex {                  /* extended DNS info, allocated by appl */
    char *buf;                     /* 0x00: buffer to store host names     */
    unsigned int bufsiz;           /* 0x04: buffer size                    */
    unsigned int maxofhst;         /* 0x08: max number of hosts == MAXHSTS */
    unsigned int numofhst;         /* 0x0C: actual number of hosts         */
    struct {
        unsigned int prefval;      /* preference value for MX lookup       */
        char *hostname;            /* host name                            */
    } host[MAXHSTS];               /* 0x10                                 */
};

/*--- status codes (-error codes) ----------------------------------------*/
#define DNSQRY     5               /* need to send query, wait on select() */
#define DNSANS     4               /* query sent, expecting an answer      */

#define DNSLOK     3               /* address same as "LAST" address       */
#define DNSNOK     2               /* address is literal numeric           */
#define DNSHOK     1               /* address retrieved from HOSTS file!   */
#define DNSSOK     0               /* address retrieved from DNS server!   */

#define DNSNOX    -1               /* nonexistent domain name              */
#define DNSUNK    -2               /* unknown domain name                  */
#define DNSRNA    -3               /* server recursion not available       */
#define DNSTNC    -4               /* server response truncated            */
#define DNSTMO    -5               /* timeout - server down / unresponsive */
#define DNSERR    -6               /* communications error with recvfrom() */
#define DNSERS    -7               /* communications error with sendto()   */
#define DNSOVL    -8               /* overlapping DNS calls                */
#define DNSABT    -9               /* search aborted by operator           */
#define DNSSTX    -10              /* syntax error in name                 */

/*--- public variables ---------------------------------------------------*/
#ifndef GALDNS_INTERNAL
#define GALDNS_DATA extern __declspec(dllimport)
#else
#define GALDNS_DATA extern
#endif

GALDNS_DATA char dnsemg[];
GALDNS_DATA char svronl;
GALDNS_DATA int isdns;
GALDNS_DATA char *domain;
GALDNS_DATA char *hostnam;
GALDNS_DATA char *hdsufx;
GALDNS_DATA char *hstdom;
GALDNS_DATA struct sockaddr_in dnsaddr;

/*--- public functions ---------------------------------------------------*/
void init__galdns(void);
void initwc__galdns(void);
void dnshelp(void);
int dnsn2a(struct dns *dnsptr);
void dnsabt(void);
void dnsfre(int unum);
int dnsn2at(struct dns *dnsptr, short type);
int dnsn2ex(struct dns *dnsptr, short type, struct dnshstex *dnsexptr);
int dnsfvc(void);
short dnsValidDomain(const char *Domain);

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
