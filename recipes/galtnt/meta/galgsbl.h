/*
 * galgsbl.h -- Public API, constants, data exports, and recovered structs
 *              for GALGSBL.DLL (Galacticomm Software Breakthrough Library).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btubsz(int chn, int isiz, int osiz);
int btucli(int chn);
int btuech(int chn, int mode);
int btuhwh(int chn, int inpcut);
int btuica(int chn, char *inbuff, int siz);
int btuinj(int chn, unsigned char status);
int btuoba(int chn);
int btutrg(int chn, int nbyt);
int btuxct(int chn, int nbyt, char *datstg);
unsigned long hrtval(void);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
