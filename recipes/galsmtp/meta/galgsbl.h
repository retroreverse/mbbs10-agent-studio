/*
 * galgsbl.h -- GALGSBL.DLL imports for galsmtp.dll.
 * All imported functions appear in THUNKS (no __declspec(dllimport)).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btubsz(int chn, int isiz, int osiz);
int btuech(int chn, int mode);
int btuinj(int chn, unsigned char status);
int btutrg(int chn, int nbyt);
int btuica(int chn, char *inbuff, int siz);
int btucli(int chn);
unsigned long hrtval(void);
unsigned short btuTicker(void);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
