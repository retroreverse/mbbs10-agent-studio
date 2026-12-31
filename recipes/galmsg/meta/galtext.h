/* galtext.h - MajorBBS v10 text variable engine (GALTEXT.DLL) imported API declarations. */
#ifndef GALTEXT_H
#define GALTEXT_H

#ifdef __cplusplus
extern "C" {
#endif

#define FMTDSCSZ 11
#define RTFSTKSZ 10

#ifndef _GBOOL_DEFINED
#define _GBOOL_DEFINED
typedef short GBOOL;
#endif

typedef GBOOL (txtdetf)(const char *srcstr);
typedef GBOOL (txtcvtf)(const char *srcbuf, char *dstbuf, unsigned int dstsiz);
typedef GBOOL (txtinsf)(GBOOL endflg, const char *srcbuf, char *dstbuf, unsigned int dstsiz);

struct fmthlr {
    char fmtdesc[FMTDSCSZ];
    int flags;
    txtdetf *detect;
    txtcvtf *toasc;
    txtinsf *insasc;
    txtcvtf *stpfmt;
};

void init__galtext(void);
void initwc__galtext(void);
void register_fmthlr(struct fmthlr *fmthlr);
int nfmthlr(void);
struct fmthlr const * const *fharr(void);
GBOOL isfmtted(const char *srcstr);
const char *fmtname(const char *fmtstr);
GBOOL cvt2asc(const char *fmtsrc, char *ascdst, unsigned int dstsiz);
GBOOL insasc(GBOOL endflg, const char *srcbuf, char *dstbuf, unsigned int dstsiz);
GBOOL stripfmt(const char *fmtsrc, char *ascdst, unsigned int dstsiz);

void initrtf(int stksiz);
GBOOL isrtf(const char *srcstr);
int rtf2asc(const char *srcbuf, char *dstbuf, unsigned int dstsiz);
GBOOL rtfinasc(GBOOL endflg, const char *srcbuf, char *dstbuf, unsigned int dstsiz);
char *asc2rtf(const char *srcbuf, char *dstbuf, unsigned int dstsiz);
int striprtf(const char *srcbuf, char *dstbuf, unsigned int dstsiz);

#ifdef __cplusplus
}
#endif

#endif /* GALTEXT_H */
