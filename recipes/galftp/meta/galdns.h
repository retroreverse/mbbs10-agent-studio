/*
 * galdns.h -- Public API, constants, data exports, and recovered structs
 *             for GALDNS.DLL used by GALFTP.DLL.
 */
#ifndef GALDNS_H
#define GALDNS_H

#ifndef _WINSOCK2API_
#include <winsock2.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define DNSPORT    53
#define DNSNSZ     (255 + 1)

struct dns {                            /* 0x11C bytes */
    char name[DNSNSZ];                  /* 0x000: domain name */
    char *dmnsfx;                       /* 0x100: domain suffix pointer */
    void (*callbk)(struct dns *dnsptr); /* 0x104: app callback */
    int status;                         /* 0x108: status code (>=0 ok) */
    unsigned char atm;                  /* 0x10C: attempt counter */
    int atmsec;                         /* 0x110: seconds til give up */
    int numaddr;                        /* 0x114: number of addresses */
    struct in_addr inaddr[1];           /* 0x118: resolved IPv4 address */
};

#ifndef GALDNS_INTERNAL
#define GALDNS_DATA extern __declspec(dllimport)
#else
#define GALDNS_DATA extern
#endif

GALDNS_DATA char dnsemg[];

void dnshelp(void);
int dnsn2a(struct dns *dnsptr);
void dnsabt(void);

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
