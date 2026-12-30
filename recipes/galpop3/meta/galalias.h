/*
 * galalias.h -- GALALIAS.DLL imports for galpop3.dll.
 * [DATA] globals use __declspec(dllimport).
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
GALALIAS_DATA char *(*usrofals)(char *alias);

#ifdef __cplusplus
}
#endif

#endif /* GALALIAS_H */
