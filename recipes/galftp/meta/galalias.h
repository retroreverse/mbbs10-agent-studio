/*
 * galalias.h -- Public API and data imports for GALALIAS.DLL used by GALFTP.DLL.
 */
#ifndef GALALIAS_H
#define GALALIAS_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALALIAS_INTERNAL
#define GALALIAS_DATA extern __declspec(dllimport)
#else
#define GALALIAS_DATA extern
#endif

GALALIAS_DATA char *(*alsofusr)(char *userid);

#ifdef __cplusplus
}
#endif

#endif /* GALALIAS_H */
