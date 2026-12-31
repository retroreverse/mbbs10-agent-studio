/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define INPSIZ       256
#define GCMAXPTH     261
#define GCPART_PATH  0

#define DLLIMP extern __declspec(dllimport)

DLLIMP int margc;
DLLIMP char input[];
DLLIMP char *margv[];

/* Functions in THUNKS -- declared without __declspec(dllimport) */
short depad(char *string);
int newarr(int incsiz, unsigned int elemsiz);
void *add2arr(int arrhdl, void *newelem);
void rstrin(void);
void parsin(void);
void *arrelem(int arrhdl, int index);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *spr(const char *ctlstg, ...);
short sameto(const char *shorts, const char *longs);
short sameas(const char *stg1, const char *stg2);
char *firstwd(char *string);
const char *nctime(unsigned short time);
const char *ncdate(unsigned short date);
unsigned short now(void);
unsigned short today(void);
char *uniqfn(char *fspec);
char *fileparts(short filpart, const char *fullname, char *dstbuf, short dstsiz);
int ninarr(int arrhdl);

#endif /* WGSERVER_H */
