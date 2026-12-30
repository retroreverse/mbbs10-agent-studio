/*
 * galgsbl.h -- GALGSBL.DLL thunked imports used by WGSFSE.DLL.
 *
 * All 16 imported functions appear in WGSFSE.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btupbc(int chn, char pausch);
void chious(int chn, char *str);
int btuxmt(int chn, char *outstg);
int btuchi(int chn, char (*rouadr)(int chn, int c));
int btuche(int chn, int onoff);
int btutsw(int chn, int width);
int btumil(int chn, int maxinl);
int btuech(int chn, int mode);
int btuxnf(int chn, char xon, int xoff);
int btutru(int chn, char trunch);
int btuinj(int chn, unsigned char status);
int btuoes(int chn, int onoff);
int btuoba(int chn);
int btucli(int chn);
void chiinj(int chn, unsigned char s);
void chiout(int chn, char c);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
