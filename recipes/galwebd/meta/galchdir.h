/*
 * galchdir.h -- Public API for GALCHDIR.DLL (thunked in GALWEBD.DLL).
 */
#ifndef GALCHDIR_H
#define GALCHDIR_H

#ifdef __cplusplus
extern "C" {
#endif

void chdmak(void);
char *chdpath(char *filespec);

#ifdef __cplusplus
}
#endif

#endif /* GALCHDIR_H */
