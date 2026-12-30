/*
 * galgsbl.h -- GALGSBL.DLL imports for galtlc.dll.
 *
 * All imported functions are called via thunks (declared without __declspec(dllimport)).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

int btuchi(int chn, char (*rouadr)(int chn, int c));
int btucli(int chn);
int btuclo(int chn);
int btumil(int chn, int maxinl);
int btuxnf(int chn, int xon, int xoff, ...);
void chiinp(int chn, char c);
void chiout(int chn, char c);
void chious(int chn, char *str);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
