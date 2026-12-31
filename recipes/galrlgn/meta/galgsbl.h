/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btubsz(int chn, int isiz, int osiz);
int btuech(int chn, int mode);
int btuhwh(int chn, int inpcut);
int btuinj(int chn, int status);
int btuoba(int chn);
int btuxct(int chn, int nbyt, char *datstg);
int btutrg(int chn, int nbyt);
int btuica(int chn, char *inbuff, int siz);
short btuTicker(void);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
