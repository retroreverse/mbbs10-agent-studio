/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

#ifdef __cplusplus
extern "C" {
#endif

struct viad {
    unsigned short (*outspace)(struct viad *v);
    void (*inchar)(struct viad *v, char c);
    unsigned short (*inblk)(struct viad *v, char *buf, unsigned short n);
    void (*outdone)(struct viad *v, unsigned short n);
    char *outptr;
    unsigned short outsiz;
    unsigned short rsv16;
};

struct viad *btucdi(int chn, struct viad *vp);
void btupcc(int chn, int pcc);

#ifdef __cplusplus
}
#endif

#endif /* GALGSBL_H */
