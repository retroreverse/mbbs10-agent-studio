/* galfilah_int.h - Internal structs, globals, and private prototypes for GALFILAH. */
#ifndef GALFILAH_INT_H
#define GALFILAH_INT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <strstrea.h>
#include <fstream.h>

#include "wgserver.h"
#include "galfil.h"
#include "galacth.h"
#include "galgsbl.h"
#include "galfilah.h"
#include "enctvb.h"

void __filagent();
extern "C" void init__galfilah();
void __filtvb();
void __synllibs();
void __synlfils();
void __syndarc();
void __kwdsrch();

bool canSeeLib(acthUserID *uid, int flags, const char *libname);

struct flfileRec {
    char lib[9];            /* 000 */
    char fname[13];         /* 009 */
    char appdate[8];        /* 016 */
    char dnlcnt[8];         /* 01E */
    char uldate[8];         /* 026 */
    char pad2E[2];          /* 02E */
    long fsize;             /* 030 */
    unsigned short ftime;   /* 034 */
    char uploader[30];      /* 036 */
    unsigned short apptime; /* 054 */
    char desc[902];         /* 056 */
}; /* 0x3DC = 988 bytes */

#endif /* GALFILAH_INT_H */
