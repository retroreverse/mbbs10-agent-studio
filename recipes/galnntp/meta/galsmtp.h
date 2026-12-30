/*
 * galsmtp.h -- GALSMTP.DLL imports for galnntp.dll.
 * All imported functions are in THUNKS (no __declspec(dllimport)).
 */
#ifndef GALSMTP_H
#define GALSMTP_H

#include "galme.h"

#ifdef __cplusplus
extern "C" {
#endif

#define INUIDSZ 64

struct addrinf {
    char usrals[INUIDSZ];
    char domain[MAXADR - INUIDSZ - 1];
};

void  init__galsmtp(void);
void  parseIntAddr(const char *address, struct addrinf *addrinf);
GBOOL parseAddrLine(const char *line, struct addrinf *addrinf);
GBOOL extractAddr(char *dst, const char *line);
char *cvtDate(unsigned short tim, unsigned short dat);
GBOOL smtval(const char *addr);
char *smtpHost(void);
GBOOL xltGME2Int(char *addr);
char *smtpCvtFrom(char *adrbuf, const struct addrinf *addrinf);

#ifdef __cplusplus
}
#endif

#endif /* GALSMTP_H */
