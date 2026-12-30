/*
 * galgsbl.h -- Public API declarations for GALGSBL.DLL imports used by GALIRC.DLL.
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GALGSBL_API
#define GALGSBL_API
#endif

GALGSBL_API short btuTicker(void);
GALGSBL_API int btuinj(int chn, unsigned char status);
GALGSBL_API int btuoba(int chn);
GALGSBL_API int btuxnf(int chn, char xon, int xoff, ...);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
