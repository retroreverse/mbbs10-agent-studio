/*
 * galgsbl.h -- GALGSBL.DLL imports for galmjd.dll.
 *
 * All GALGSBL.DLL functions imported by galmjd.dll appear in THUNKS and must
 * be declared WITHOUT __declspec(dllimport).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

#define STSCRSTG 3
#define STSCMDOK 12
#define STSSTOVF 0xFE
#define STSCMOVF 0xFF

int btubsz(int chn, int isiz, int osiz);
int btuxmt(int chn, char *outstg);
int btumil(int chn, int maxinl);
int btuinj(int chn, unsigned char status);
int btuoba(int chn);
int btuibw(int chn);
int btuxct(int chn, int nbyt, char *datstg);
int btutrg(int chn, int nbyt);
int btuica(int chn, char *inbuff, int siz);
int btulok(int chn, int onoff);
int btuclo(int chn);
int btucli(int chn);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
