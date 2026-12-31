/* edtoff.h - Module header declarations for WGSCNF (edtoff.h). */
#ifndef __EDTOFF_H
#define __EDTOFF_H

#include "GCOMM.H"

#define EONOTME -1
#define EOERROR 0
#define EOABORT 1
#define EONOCHG 2
#define EOTRUNC 3
#define EOSAVE  4
#define EOLATER 5
#define EOWHICH 0x07
#define EOPGUP  0x80
#define EOPGDN  0x40

extern INT nedts;
extern LONG ibsize;
extern INT edtskp;
extern INT edtkey;
extern CHAR edterr[];

typedef INT EDTHANDLER(CHAR *command, CHAR *txtbuf, UINT sizbuf);

extern EDTHANDLER **edthandlers;

VOID regedtoff(EDTHANDLER *edthdl);
VOID eospawn(VOID);
INT edtoff(CHAR *command, CHAR *txtbuf, UINT sizbuf, CHAR *tfn);
BOOL ExternalEditorActive(void);
BOOL Finish(int &rc);

#endif
