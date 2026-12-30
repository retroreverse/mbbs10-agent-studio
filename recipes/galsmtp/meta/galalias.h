/*
 * galalias.h -- GALALIAS.DLL imports for galsmtp.dll.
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
GALALIAS_DATA char *(*usrofals)(const char *alias);

#ifdef __cplusplus
}
#endif

#endif /* GALALIAS_H */
