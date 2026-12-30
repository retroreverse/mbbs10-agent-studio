/*
 * wgserver.h -- WGSERVER.EXE imports, constants, and structs for galmhs.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 * [DATA] imports use extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define UIDSIZ    30
#define GCMAXPTH  261

#define GSH_DENYRW 0x10

typedef short GBOOL;
typedef void *HMCVFILE;

struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
};

#ifndef WGSERVER_DATA
#define WGSERVER_DATA extern __declspec(dllimport)
#endif

/* Imported [DATA] variables */
WGSERVER_DATA long  numfils;
WGSERVER_DATA char *prfbuf;
WGSERVER_DATA int   usrnum;
WGSERVER_DATA int   vdasiz;
WGSERVER_DATA char *vdatmp;

/* Imported functions (all via thunks) */
int onsys(const char *uid);
int injoth(void);
char *getMsgBlk(int msgnum);
void shocst(const char *brief, const char *detail, ...);
GBOOL fnd1st(struct ffblk *fbptr, const char *filspc, int attr);
void prfmsg(int msgnum, ...);
void galfree(void *block);
GBOOL uidxst(const char *uid);
char *unpad(char *cp);
char *skpwht(const char *cp);
char *stlcat(char *dst, const char *src, unsigned int num);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *spr(const char *ctlstg, ...);
GBOOL sameto(const char *shorts, const char *longs);
GBOOL sameas(const char *stg1, const char *stg2);
void catastro(const char *string, ...);
void *alczer(unsigned int nbytes);
void *alcmem(unsigned int size);
char *alcdup(const char *stg);
void rtkick(int delay, void (*dstrou)(void));
void hook_shutdown(void (*finrou)(void));
void hook_cleanup(void (*mcurou)(void));
void mfytask(int taskid, void (*tskaddr)(int taskid));
int initask(void (*tskaddr)(int taskid));
void prfmlt(int msgnum, ...);
void clrmlt(void);
char *stpans(char *str);
void clrprf(void);
GBOOL fndnxt(struct ffblk *fbptr);
GBOOL isfile(const char *fname);
char *normspec(char *dest, const char *src);
FILE *gcfsopen(const char *filename, const char *mode, unsigned short shflag);
void cntdir(const char *path);
unsigned short dcdate(const char *datstr);
unsigned short dctime(const char *timstr);
HMCVFILE opnmsg(const char *mcvfil);
void clsmsg(HMCVFILE mbptr);
void setmbk(HMCVFILE mb);
void rstmbk(void);
int numopt(int msgnum, int floor, int ceiling);
GBOOL ynopt(int msgnum);
char *stgopt(int msgnum);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
