/*
 * galsmtp.h -- Public API, message constants, structs, data exports, and function
 *              prototypes for GALSMTP.DLL.
 *
 * Exported functions are called via link-time thunks (no __declspec(dllimport)).
 * Exported DATA globals use __declspec(dllimport) for consumers.
 */
#ifndef GALSMTP_H
#define GALSMTP_H

#include <stdio.h>
#include "galme.h"

#ifdef __cplusplus
extern "C" {
#endif

/*--------------------------------------------------------------------------*/
/* Message-number definitions derived from "galsmtp.msg"                    */
/*--------------------------------------------------------------------------*/
#define SMTKEY      1
#define SMTCHG      2
#define SMTATKY     3
#define SMTATCH     4
#define SMTPKCH     5
#define SMTPONL     7
#define SMTPFX      8
#define SMTNAM      9
#define SMTDSC     10
#define SMTXMP     11
#define SMTHELP    12
#define SMTOBD     13
#define SMTRSD     14
#define SMTUND     15
#define SMTNOUT    16
#define SMTTMO     17
#define SMTAUD     18
#define SMTAUDE    19
#define SMTIHST    20
#define SMTTMZ     21
#define USESMRT    22
#define SMTSMRT    23
#define SMRTPORT   24
#define SMTRQA     25
#define AUTHNAME   26
#define AUTHPASS   27
#define ATTINC     29
#define SMTDNE     30
#define SMTEXP     31
#define SMTEXP1    32
#define SMTRERR    33
#define SMTPMWR    34
#define BADATT     35
#define BININC1    36
#define ASCINC1    37
#define SMTLOG     39
#define SMTLNAM    40

/*--------------------------------------------------------------------------*/
/* Public structures & constants                                            */
/*--------------------------------------------------------------------------*/
#define INUIDSZ 64

struct addrinf {
    char usrals[INUIDSZ];
    char domain[MAXADR - INUIDSZ - 1];
};

/*--------------------------------------------------------------------------*/
/* Exported DATA variables                                                  */
/*--------------------------------------------------------------------------*/
#ifdef GALSMTP_INTERNAL
#define GALSMTP_DATA extern
#else
#define GALSMTP_DATA extern __declspec(dllimport)
#endif

GALSMTP_DATA GBOOL smtihst;
GALSMTP_DATA char  smtfpx[8];
GALSMTP_DATA char *smttmz;
GALSMTP_DATA char *smtdpuid;
GALSMTP_DATA GBOOL usemgi;
GALSMTP_DATA GBOOL smtdonl;
GALSMTP_DATA GBOOL smtdcvtf;
GALSMTP_DATA GBOOL smtponl;

/*--------------------------------------------------------------------------*/
/* Exported API function prototypes (no __declspec(dllimport))              */
/*--------------------------------------------------------------------------*/
void  init__galsmtp(void);
void  initwc__galsmtp(void);
char *crpstr(char *str, char c);
char *smtpHost(void);
GBOOL xltGME2Int(char *addr);
GBOOL makeUniqueFName(char *path, const char *ext);
char *nmsgid(char *dst);
void  parseIntAddr(const char *address, struct addrinf *addrinf);
GBOOL parseAddrLine(const char *line, struct addrinf *addrinf);
GBOOL extractAddr(char *dst, const char *line);
char *cvtDate(unsigned short tim, unsigned short dat);
GBOOL smtval(const char *addr);
void  gmimid(char *dst, const char *userid);
void  hookAddrXlat(int type, void *fn);
int   xltInt2GME(char *addr, void *aux);
GBOOL mimecode(FILE *inp, FILE *outp, const char *eol, int eollen);
GBOOL ourHost(const char *host);
char *smtpCvtFrom(char *adrbuf, const struct addrinf *addrinf);
GBOOL smtpHook(short type, void *fn, short pri);

#ifdef __cplusplus
}
#endif

#endif /* GALSMTP_H */
