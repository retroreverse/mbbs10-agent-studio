/*
 * galchdir.h -- Public API declarations for GALCHDIR.DLL used by GALFTP.DLL.
 * All imported functions appear in THUNKS (declared without __declspec(dllimport)).
 */
#ifndef GALCHDIR_H
#define GALCHDIR_H

#ifdef __cplusplus
extern "C" {
#endif

void chdmak(void);
char *chdpath(char *file);
long chdroom(void);

#ifdef __cplusplus
}
#endif

#endif /* GALCHDIR_H */
