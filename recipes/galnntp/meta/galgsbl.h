/*
 * galgsbl.h -- GALGSBL.DLL imports for galnntp.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALGSBL_DATA
#define GALGSBL_DATA extern __declspec(dllimport)
#endif

GALGSBL_DATA short ictact;

int            btubsz(int chn, int isiz, int osiz);
int            btuxmt(int chn, char *outstg);
int            btuech(int chn, int mode);
int            btuinj(int chn, unsigned char status);
int            btuoba(int chn);
int            btuibw(int chn);
int            btutrg(int chn, int nbyt);
int            btuict(int chn, char *inbuff);
unsigned short btuTicker(void);
int            btuica(int chn, char *inbuff, int siz);
unsigned long  hrtval(void);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
