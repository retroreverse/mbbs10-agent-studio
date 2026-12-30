/*
 * galmimeu.h -- GALMIMEU.DLL imports for galsmtp.dll.
 * Functions are in THUNKS (no dllimport).
 */
#ifndef GALMIMEU_H
#define GALMIMEU_H

#ifdef __cplusplus
extern "C" {
#endif

int base64dc(const char *inbuf, char *outbuf);
const char *gmimctyp(const char *ext);

#ifdef __cplusplus
}
#endif

#endif /* GALMIMEU_H */
