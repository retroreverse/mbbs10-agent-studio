/*
 * galgsbl.h -- Public API, constants, and data exports for GALGSBL.DLL
 *              (adjusted for GALTCPAT.DLL's THUNKS table).
 */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

struct datstm;

/*--- btusts() status codes ----------------------------------------------*/

#define STSCMDOK 12

/*--- exported data ------------------------------------------------------*/

#ifndef GALGSBL_API
#define GALGSBL_API
#endif
#ifndef GALGSBL_DATA
#define GALGSBL_DATA extern __declspec(dllimport)
#endif

GALGSBL_DATA int btusrs;

/*--- exported API (thunked in GALTCPAT.DLL) -----------------------------*/

GALGSBL_API unsigned long hrtval(void);
GALGSBL_API int btucli(int chn);
GALGSBL_API int btupcc(int chn, int pcc);
GALGSBL_API struct datstm *btucdi(int chn, struct datstm *outsnk);
GALGSBL_API int btuinj(int chn, unsigned char status);
GALGSBL_API int btuibw(int chn);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
