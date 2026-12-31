/* galrlgnd.h - Module header declarations for GALRLGN (galrlgnd.h). */
#ifndef GALRLGND_H
#define GALRLGND_H

#ifdef __cplusplus
extern "C" {
#endif

#define LGNCHN 0x01

struct lgndinf {
    int nnuls;
    int nbsofar;
    unsigned char flags;
    long bytlon;
};

extern __declspec(dllimport) struct lgndinf *lgndinf;

#ifdef __cplusplus
}
#endif

#endif /* GALRLGND_H */
