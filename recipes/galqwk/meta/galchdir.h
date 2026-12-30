/*
 * galchdir.h -- GALCHDIR.DLL imports for GALQWK.DLL.
 * Both functions appear in THUNKS (declared without __declspec(dllimport)).
 */
#ifndef GALCHDIR_H
#define GALCHDIR_H

#ifdef __cplusplus
extern "C" {
#endif

void  chdmak(void);
char *uchdpath(int chn, char *file);

#ifdef __cplusplus
}
#endif

#endif /* GALCHDIR_H */
