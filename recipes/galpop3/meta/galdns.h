/*
 * galdns.h -- GALDNS.DLL imports for galpop3.dll.
 * [DATA] globals use __declspec(dllimport).
 */
#ifndef GALDNS_H
#define GALDNS_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALDNS_INTERNAL
#define GALDNS_DATA extern __declspec(dllimport)
#else
#define GALDNS_DATA extern
#endif

GALDNS_DATA char *domain;
GALDNS_DATA char *hstdom;

#ifdef __cplusplus
}
#endif

#endif /* GALDNS_H */
