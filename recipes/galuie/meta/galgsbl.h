/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

#define STSCRSTG 3

/* All called via IAT thunks in galuie.dll -- declared without dllimport */
int btutsw(int chn, int width);
int btuinj(int chn, unsigned char status);
int btuoes(int chn, int onoff);

#endif /* GALGSBL_H */
