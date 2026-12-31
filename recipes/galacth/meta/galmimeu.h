/* galmimeu.h - MIME encoding/decoding utilities (GALMIMEU.DLL) imported API declarations. */
#ifndef GALMIMEU_H
#define GALMIMEU_H

#ifdef __cplusplus
extern "C" {
#endif

int base64dc(char *inp, char *outp);
void base64nc(const char *inBuffer, char *outBuffer, int outBufferSize);
const char *gmimctyp(const char *ext);

#ifdef __cplusplus
}
#endif

#endif
