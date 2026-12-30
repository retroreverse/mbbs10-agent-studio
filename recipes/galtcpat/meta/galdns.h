/*
 * galdns.h -- Public API, constants, data exports, and recovered structs
 *             for GALDNS.DLL (adjusted for GALTCPAT.DLL's THUNKS table).
 */
#ifndef GALDNS_H
#define GALDNS_H

#ifndef _WINSOCK2API_
#include <winsock2.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define DNSNSZ     (255 + 1)       /* domain name storage space (incl NUL) */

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

/*--- public variables ---------------------------------------------------*/

#ifndef GALDNS_DATA
#define GALDNS_DATA extern __declspec(dllimport)
#endif

GALDNS_DATA char dnsemg[];

/*--- public functions (thunked in GALTCPAT.DLL) -------------------------*/

int dnsn2a(struct dns *dnsptr);
void dnsabt(void);

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
