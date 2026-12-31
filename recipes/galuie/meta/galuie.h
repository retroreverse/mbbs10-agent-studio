/* galuie.h - Public exported API and structure declarations for GALUIE. */
#ifndef GALUIE_H
#define GALUIE_H

/* wgssup.msg message numbers used by galuie.dll */
#define ADERKEY   19
#define ADEWKEY   20
#define MINCXF    24
#define CHGBDY    36
#define LAHEAD    58
#define LAFOOT    61
#define LAFOOTA   62
#define LAPERM    63
#define LAAUTO    64
#define UCREDS    97
#define ULBDAY1   98
#define UINMNU1   99
#define UINMNU2   100
#define UINMNU3   101
#define UINMNUSA  102
#define UINMNSAT  103
#define UINMNSAL  104
#define UINMSATL  105
#define UINMNU9   106
#define UINEASK   107
#define UINSAV    108
#define UINNOCH   109
#define UINQIT    110
#define UINFENI   111
#define UINFEDD   112
#define PSWWRN    116
#define CREDTR    117
#define NOCRDX2   118
#define CSNOCRDX  119
#define NUMBAD    120
#define NUMBADX   121
#define NOTENO    122
#define RANOUT    123
#define UIDEN     124
#define NOTSELF   125
#define QYNPRE    126
#define QUERYN    127
#define ACCDEL    128
#define INVACC    129
#define NOENOT    130
#define DATATR    131
#define SENDUS    132
#define NOTICE    133
#define CDXABO    134
#define USHINFO3  140
#define UEDANSI4  141
#define UEDNHLP2  142
#define UEDNANS3  143

void init__galuie(void);
void initwc__galuie(void);

#endif /* GALUIE_H */
