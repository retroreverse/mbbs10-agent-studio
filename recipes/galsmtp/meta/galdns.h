/*
 * galdns.h -- GALDNS.DLL imports for galsmtp.dll.
 * Functions are in THUNKS (no dllimport); [DATA] globals use dllimport.
 */
#ifndef GALDNS_H
#define GALDNS_H

#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DNSNSZ  256
#define MAXHSTS 16

struct dns {
    char name[DNSNSZ];
    char *dmnsfx;
    void (*callbk)(struct dns *dnsptr);
    int status;
    unsigned char atm;
    int atmsec;
    int numaddr;
    struct in_addr inaddr[1];
};

struct dnshstex {
    char *buf;
    unsigned int bufsiz;
    unsigned int maxofhst;
    int numofhst;
    struct {
        unsigned int prefval;
        char *hostname;
    } host[MAXHSTS];
};

#define DNSQRY  5
#define DNSANS  4
#define DNSLOK  3
#define DNSNOK  2
#define DNSHOK  1
#define DNSSOK  0
#define DNSNOX (-1)
#define DNSUNK (-2)
#define DNSRNA (-3)
#define DNSTNC (-4)
#define DNSTMO (-5)
#define DNSERR (-6)
#define DNSERS (-7)
#define DNSOVL (-8)
#define DNSABT (-9)
#define DNSSTX (-10)

#ifndef GALDNS_DATA
#define GALDNS_DATA extern __declspec(dllimport)
#endif

GALDNS_DATA char *hostnam;
GALDNS_DATA char *domain;
GALDNS_DATA char  dnsemg[];
GALDNS_DATA char *hstdom;

short dnsabt(void);
int dnsn2at(struct dns *dnsptr, short type);
int dnsn2ex(struct dns *dnsptr, short type, struct dnshstex *dnsexptr);
void dnsfre(int dns_chn);
int dnsfvc(void);

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
