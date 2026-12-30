/*
 * galalias.h -- GALALIAS.DLL imports for galnntp.dll.
 * [DATA] function pointers use extern __declspec(dllimport).
 */
#ifndef GALALIAS_H
#define GALALIAS_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALALIAS_DATA
#define GALALIAS_DATA extern __declspec(dllimport)
#endif

GALALIAS_DATA char *(*alsofusr)(const char *userid);

#ifdef __cplusplus
}
#endif

#endif /* GALALIAS_H */
