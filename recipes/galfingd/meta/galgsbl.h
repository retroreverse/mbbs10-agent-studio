/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

void btuech(int chn, int echo);
void btuinj(int chn, int sts);
int btuoba(int chn);
unsigned long hrtval(void);

#endif
