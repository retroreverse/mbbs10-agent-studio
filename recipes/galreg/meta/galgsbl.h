/*
 * galgsbl.h -- GALGSBL.DLL imports for galreg.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btumil(int chn, int maxinl);
int btuinj(int chn, unsigned char status);
int btuoba(int chn);
int btuclo(int chn);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
