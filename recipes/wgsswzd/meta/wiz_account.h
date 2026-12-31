/* wiz_account.h - Module header declarations for WGSSWZD (wiz_account.h). */
#ifndef WGSSWZD_WIZ_ACCOUNT_H
#define WGSSWZD_WIZ_ACCOUNT_H

#include <windows.h>
#include "GCOMM.H"

#ifdef __cplusplus
extern "C" {
#endif

INT GetAccount(GBOOL *wasrun);
VOID SetAccount(INT model);
BOOL ValidIP(const char *ipval);
int EnumLocalIps(char ips[][16], int maxIps, char *hostOut, size_t hostOutSize);

#ifdef __cplusplus
}
#endif

#endif
