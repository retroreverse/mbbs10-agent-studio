/* galtntd.h - Module header declarations for GALRLGN (galtntd.h). */
#ifndef GALTNTD_H
#define GALTNTD_H

#ifdef __cplusplus
extern "C" {
#endif

#define TNTCHN 0x01
#define SBBUFSIZ 10

struct tnoscb {
    unsigned char state;               /* 0x00 */
    unsigned char opt;                 /* 0x01 */
    int (*opthdl)(int type, int val);  /* 0x04 */
    unsigned char sbsiz;               /* 0x08 */
    unsigned char sbcnt;               /* 0x09 */
    unsigned long flags;               /* 0x0C */
    unsigned char sbbuf[SBBUFSIZ];     /* 0x10 */
};

struct tntinf {
    struct tnoscb tnoscb;              /* 0x00 */
    char rsv1c;                        /* 0x1C */
    unsigned char flags;               /* 0x1D */
    long bytlon;                       /* 0x20 */
    unsigned short crflag;             /* 0x24 */
};

extern __declspec(dllimport) struct tntinf *tntinf;

void init__galtntd(void);

#ifdef __cplusplus
}
#endif

#endif /* GALTNTD_H */
