/*
 * galalias.h -- Public data exports for GALALIAS.DLL.
 */
#ifndef GALALIAS_H
#define GALALIAS_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALALIAS_DATA
#define GALALIAS_DATA extern __declspec(dllimport)
#endif

GALALIAS_DATA char *(*alsofusr)(char *userid);

#ifdef __cplusplus
}
#endif

#endif /* GALALIAS_H */
