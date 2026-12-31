/* galdns.h - MajorBBS v10 DNS resolver (GALDNS.DLL) imported API declarations. */
#ifndef GALDNS_H
#define GALDNS_H

#ifndef _WINSOCK2API_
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

extern __declspec(dllimport) char dnsemg[];

void dnshelp(void);
int dnsn2a(struct dns *dnsptr);
void dnsabt(void);

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
