/*
 * galtext.h -- GALTEXT.DLL imports for galme.dll.
 * isfmtted and cvt2asc are in THUNKS and declared without __declspec(dllimport).
 */
#ifndef GALTEXT_H
#define GALTEXT_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GBOOL_DEFINED
#define GBOOL_DEFINED
typedef short GBOOL;
#endif

GBOOL isfmtted(const char *srcstr);
GBOOL cvt2asc(const char *fmtsrc, char *ascdst, unsigned int dstsiz);

#ifdef __cplusplus
}
#endif

#endif /* GALTEXT_H */
