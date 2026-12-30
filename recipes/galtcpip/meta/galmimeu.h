/*
 * galmimeu.h -- GALMIMEU.DLL imports used by GALTCPIP.DLL (thunked).
 */
#ifndef GALMIMEU_H
#define GALMIMEU_H

#ifdef __cplusplus
extern "C" {
#endif

struct qrsinf {
    char *name;
    char *value;
    char spare[8];
};

int base64dc(char *inp, char *outp);
void base64nc(const char *inBuffer, char *outBuffer, int outBufferSize);
const char *gmimctyp(const char *ext);
void lmimctyp(const char *filnam);
short qrs1st(struct qrsinf *qip, char *qstring);
short qrsnxt(struct qrsinf *qip);
char *decurl(char *url);

#ifdef __cplusplus
}
#endif

#endif /* GALMIMEU_H */
