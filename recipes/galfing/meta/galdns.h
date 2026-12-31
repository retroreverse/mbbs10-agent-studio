/* galdns.h - MajorBBS v10 DNS resolver (GALDNS.DLL) imported API declarations. */
#ifndef GALDNS_H
#define GALDNS_H

#define DNSNSZ 256

struct dns {
    char name[DNSNSZ];
    char *dmnsfx;
    void (*callbk)(struct dns *dnsptr);
    int status;
    char atm;
    int atmsec;
    int numaddr;
    struct in_addr inaddr[1];
};

extern __declspec(dllimport) char dnsemg[];

void dnshelp(void);
int dnsn2a(struct dns *dnsptr);
void dnsabt(void);

#endif
