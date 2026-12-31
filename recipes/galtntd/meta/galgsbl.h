/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

#define CNTCHR  0

int bturep(int chn, int statid);
int btuclo(int chn);
int btucli(int chn);
int btuolk(int chn, int onoff);
int btuopl(int chn);

#endif
