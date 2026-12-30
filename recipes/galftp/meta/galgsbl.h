/*
 * galgsbl.h -- Public API declarations for GALGSBL.DLL used by GALFTP.DLL.
 * All imported functions appear in THUNKS (declared without __declspec(dllimport)).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btuoba(int chn);
int btuxmt(int chn, char *outstg);
int btuclo(int chn);
int btuxnf(int chn, char xon, int xoff, ...);
int btuech(int chn, int mode);
unsigned long hrtval(void);
int btuinj(int chn, unsigned char status);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
