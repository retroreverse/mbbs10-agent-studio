/* galreg.h - MajorBBS v10 Registry/Questionnaire module (GALREG.DLL) imported API declarations. */
#ifndef GALREG_H
#define GALREG_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAXFDS  30
#define MAXANS  900
#define SUMSIZ  40

struct reginf {
    int offset;
    int length;
};

struct regrec {
    char userid[UIDSIZ];
    char summary[SUMSIZ];
    char answers[MAXANS];
};

extern __declspec(dllimport) HMCVFILE regmb;
extern DFAFILE * __import regbb;
extern __declspec(dllimport) struct reginf reginf[];
extern __declspec(dllimport) int numfds;
extern char * __import regkey;
extern char * __import viewkey;
extern char * __import delkey;

void init__galreg(void);

#ifdef __cplusplus
}
#endif

#endif /* GALREG_H */
