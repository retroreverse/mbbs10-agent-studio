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

/* Start iterating a query string; FALSE if no fields */
short qrs1st(struct qrsinf *qip, char *qstring);
/* Advance to the next field; FALSE at end */
short qrsnxt(struct qrsinf *qip);

#ifdef __cplusplus
}
#endif

#endif
