/*
 * galgsbl.h -- Public API, constants, and recovered structs for GALGSBL.DLL
 *              (adjusted for GALWEBD.DLL's THUNKS table).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

struct datstm;

#ifndef GALGSBL_API
#define GALGSBL_API
#endif

GALGSBL_API int btubsz(int chn, int isiz, int osiz);
GALGSBL_API int btuech(int chn, int mode);
GALGSBL_API int btuinj(int chn, unsigned char status);
GALGSBL_API int btuoes(int chn, int onoff);
GALGSBL_API int btuoba(int chn);
GALGSBL_API int btuibw(int chn);
GALGSBL_API int btuxct(int chn, int nbyt, char *datstg);
GALGSBL_API int btutrg(int chn, int nbyt);
GALGSBL_API int btuica(int chn, char *inbuff, int siz);
GALGSBL_API int btulok(int chn, int onoff);
GALGSBL_API int btuclo(int chn);
GALGSBL_API int btucli(int chn);
GALGSBL_API struct datstm *btucdi(int chn, struct datstm *outsnk);
GALGSBL_API unsigned long hrtval(void);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
