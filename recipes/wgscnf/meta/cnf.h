/* cnf.h - Module header declarations for WGSCNF (cnf.h). */
#ifndef CNF_H
#define CNF_H

#include <stdio.h>
#include <string>
#include "GCOMM.H"
#include "option.h"

struct CnfUiCallbacks {
    void (*setRegName)(const char *regName);
    void (*addOption)(const char *curfn, option *ldrop, FILE *rdfp,
                      int optLevel, LONG levelHelpPtr, int levelHelpLen,
                      LONG bytesRead, LONG totalBytes);
    void (*reportStatus)(const char *msg);
    void (*reportError)(const char *msg);
    void (*onSaveStart)(void);
    void (*onSaveProgress)(const char *filename, int pct);
    void (*onSaveEnd)(void);
    void (*onDiskFull)(const char *msg);
};

void CnfSetCallbacks(const CnfUiCallbacks *cb);

VOID init(VOID);
VOID inichlang(VOID);
VOID readfc(VOID);
VOID inilod(VOID);
INT lodnxt(VOID);
VOID fndfls(VOID);
INT chkvis(struct option *opt);
INT outmsg(VOID);
VOID zapmcv(VOID);
INT mlingo(struct msgfil *mfp, INT lngidx);
VOID closeMsgFiles(VOID);
VOID addlang(struct msgfil *mfp, INT ilingo);
INT Pct(int part, int total);
const CHAR *eltokn(INT n);
CHAR *l2ah(LONG lnum);

extern CHAR **langchoose;
extern std::string bbsTitle;
extern msgfil mfhead;
extern msgfil *mftail;
extern option *ophead;
extern option *optail;
extern option *op;
extern INT nfiles;
extern INT outbsz;
extern LONG allbytes;
extern LONG ldgbytes;
extern std::string UpdateDir;

#endif
