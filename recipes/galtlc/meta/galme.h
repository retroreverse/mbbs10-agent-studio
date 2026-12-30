/*
 * galme.h -- GALME.DLL imports for galtlc.dll.
 *
 * All imported functions are called via thunks (declared without __declspec(dllimport)).
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

int fididx(int fid);
const char *getftpc(unsigned short fid);
GBOOL faccok(int forum);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
