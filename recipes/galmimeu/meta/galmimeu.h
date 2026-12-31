/* galmimeu.h - MIME encoding/decoding utilities (GALMIMEU.DLL) imported API declarations. */
#ifndef GALMIMEU_H
#define GALMIMEU_H

/* Query-string iterator state for qrs1st()/qrsnxt() */
struct qrsinf {
    char *name;                    /* current field name (decoded)         */
    char *value;                   /* current field value (decoded)        */
    char spare[8];
};

int base64dc(char *inp, char *outp);          /* base64 decode; returns length */
void base64nc(const char *inBuffer, char *outBuffer, int outBufferSize); /* encode */
const char *gmimctyp(const char *ext);        /* extension -> Content-Type   */
void lmimctyp(const char *filnam);            /* load Content-Type table     */
short qrs1st(struct qrsinf *qip, char *qstring);
short qrsnxt(struct qrsinf *qip);
char *decurl(char *url);                      /* decode %XX in place         */

#endif
