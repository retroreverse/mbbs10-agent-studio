/*
 * galgsbl.h -- GALGSBL.DLL thunked imports used by GALDMA.DLL.
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

long bturep(int chn, int which);
void btutsw(int chn, int width);
void btumil(int chn, int maxinl);
void btuinj(int chn, int code);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
