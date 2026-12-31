/* galsmtp.h - Module header declarations for GALFMEML (galsmtp.h). */
#ifndef GALSMTP_H
#define GALSMTP_H

#include "galme.h"

#ifdef __cplusplus
extern "C" {
#endif

#define INUIDSZ 64

/* Parsed Internet address: user alias and domain */
struct addrinf {
    char usrals[INUIDSZ];
    char domain[MAXADR - INUIDSZ - 1];
};

extern __declspec(dllimport) char smtfpx[];  /* SMTP exporter prefix (e.g. "IN:") */

short smtval(const char *addr);     /* valid Internet address?              */
void parseIntAddr(const char *address, struct addrinf *addrinf);
/* Convert an Internet From: address to exporter format, in place */
char *smtpCvtFrom(char *adrbuf, struct addrinf *addrinf);

#ifdef __cplusplus
}
#endif

#endif
