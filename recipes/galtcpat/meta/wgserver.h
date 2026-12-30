/*
 * wgserver.h -- WGSERVER.EXE ordinal imports and structures used by GALTCPAT.DLL.
 *
 * All imported functions appear in GALTCPAT.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef VACANT
#define VACANT 0
#endif

#ifndef NOHDWE
#define NOHDWE 0x00000008L
#endif
#ifndef IS2698
#define IS2698 0x00000080L
#endif

typedef short GBOOL;

struct datstm;

struct user {
    unsigned long flags;     /* 0x00 */
    unsigned long tckrst;    /* 0x04 */
    unsigned long tckonl;    /* 0x08 */
    long baud;               /* 0x0C */
    int usrcls;              /* 0x10 */
    int *keys;               /* 0x14 */
    int state;               /* 0x18 */
    int substt;              /* 0x1C */
    int lofstt;              /* 0x20 */
    int usetmr;              /* 0x24 */
    int minut4;              /* 0x28 */
    int countr;              /* 0x2C */
    int pfnacc;              /* 0x30 */
    int nazapc;              /* 0x34 */
};

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) int *grpnum;
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) struct user *usrptr;
extern __declspec(dllimport) unsigned long lngtck;
extern __declspec(dllimport) int whomon;
extern __declspec(dllimport) void (*ftscope)(int type, ...);
extern __declspec(dllimport) unsigned char grtype[];
extern __declspec(dllimport) char *grtsub[];
extern __declspec(dllimport) void (*hdlrst)(void);
extern __declspec(dllimport) int outbsz;
extern __declspec(dllimport) void (*syscyc)(void);
extern __declspec(dllimport) int actdet;

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

void shocst(const char *brief, const char *detail, ...);
struct user *usroff(int unum);
void curusr(int uno);
int memstp(char *block, int nbytes, char byt);
void hviad(struct datstm *dsp, char byte);
char *strstp(char *str, char ch);
void hobufs(struct datstm *dsp, char byte);
void *alczer(unsigned int nbytes);
char *l2as(long longin);
GBOOL sameas(const char *stg1, const char *stg2);
GBOOL alldgs(const char *string);
GBOOL sameto(const char *shorts, const char *longs);
char *spr(const char *ctlstg, ...);
char *skpwht(const char *cp);
int scanch(char *buf, char ch, int nbytes);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
