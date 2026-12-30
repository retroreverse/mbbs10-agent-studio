/*
 * galdns.h -- Public API and data exports for GALDNS.DLL.
 */
#ifndef GALDNS_H
#define GALDNS_H

#if !defined(_WINSOCKAPI_) && !defined(_WINSOCK2API_)
#ifndef WINSOCK_API_LINKAGE
#define WINSOCK_API_LINKAGE
#endif
#include <winsock2.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define DNSNSZ (255 + 1)

struct dns {
    char name[DNSNSZ];                  /* 0x000 */
    char *dmnsfx;                       /* 0x100 */
    void (*callbk)(struct dns *dnsptr); /* 0x104 */
    int status;                         /* 0x108 */
    unsigned char atm;                  /* 0x10C */
    int atmsec;                         /* 0x110 */
    int numaddr;                        /* 0x114 */
    struct in_addr inaddr[1];           /* 0x118 */
};

#ifndef GALDNS_DATA
#define GALDNS_DATA extern __declspec(dllimport)
#endif

GALDNS_DATA char dnsemg[];
GALDNS_DATA char *domain;
GALDNS_DATA char *hostnam;
GALDNS_DATA char *hstdom;

int dnsn2a(struct dns *dnsptr);
void dnsabt(void);

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
