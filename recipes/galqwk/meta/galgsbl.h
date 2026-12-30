/*
 * galgsbl.h -- GALGSBL.DLL imports for GALQWK.DLL.
 * All functions appear in THUNKS (declared without __declspec(dllimport)).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btuxnf(int chn, char xon, int xoff, ...);
int btuinj(int chn, unsigned char status);
int btuoba(int chn);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
