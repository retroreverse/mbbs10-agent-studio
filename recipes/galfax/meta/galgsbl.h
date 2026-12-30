/*
 * galgsbl.h -- GALGSBL.DLL thunked function imports used by galfax.dll.
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

#define STSCRSTG 3

int btuica(int chn, char *inbuff, int siz);
int btuxct(int chn, int nbyt, char *datstg);
int btutrg(int chn, int nbyt);
int btuoba(int chn);
int btuinj(int chn, unsigned char status);
int btuibw(int chn);
int btucmd(int chn, char *cmdstg);
int btubsz(int chn, int isiz, int osiz);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
