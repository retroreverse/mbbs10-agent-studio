/*
 * galgsbl.h -- Minimal GALGSBL.DLL declarations for GALPNQ.DLL.
 *
 * All imported GSBL functions used by galpnq are in THUNKS (no dllimport).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btumil(int chn, int maxinl);
int btuinj(int chn, unsigned char status);
int btulok(int chn, int onoff);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
