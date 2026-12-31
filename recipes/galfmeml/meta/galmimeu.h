/* galmimeu.h - MIME encoding/decoding utilities (GALMIMEU.DLL) imported API declarations. */
#ifndef GALMIMEU_H
#define GALMIMEU_H

#ifdef __cplusplus
extern "C" {
#endif

/* Query-string iterator (GALMIMEU.DLL): yields name/value pairs */
struct qrsinf {
    char *name;
    char *value;
    char spare[8];
};

short qrs1st(struct qrsinf *qip, char *qstring);
short qrsnxt(struct qrsinf *qip);
char *decurl(char *url);            /* URL-decode (%XX) in place            */

#ifdef __cplusplus
}
#endif

#endif
