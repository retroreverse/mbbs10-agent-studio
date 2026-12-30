/*
 * galfil.h -- GALFIL.DLL imports and structures for GALVDIR.DLL
 *
 * All GALFIL.DLL functions used by GALVDIR are called through linker
 * jmp [IAT] thunks and must be declared WITHOUT __declspec(dllimport).
 * All imported DATA globals must use extern __declspec(dllimport).
 */
#ifndef GALFIL_H
#define GALFIL_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define FLNAMESZ    9
#define FLDESCSZ    41
#define FLFILENM    13
#define FLKEYSIZ    13
#define FLNMCATS    10
#define DATESZ      8
#define DESCSIZ     902
#define SDESCLN     50
#define NUMSZ       8
#define ULDAYS      7

#define FLGCBD      0x00000001L
#define FLGRDO      0x00000002L
#define FLGDOS      0x00000040L
#define FLGHID      0x00000080L
#define LIBCHN      0x00000100L

#define COMPLF      1
#define COMPFL_K    1
#define NOCONFLICT  (-1)

struct reserve;

struct fllib {
    char           libname[FLNAMESZ];
    long           flags;
    short          day;
    short          time;
    char           libdesc[FLDESCSZ];
    short          appwait;
    char           keyreq[KEYSIZ];
    char           libop[KEYSIZ];
    char           autoap[KEYSIZ];
    char           dlkey[KEYSIZ];
    char           ulkey[KEYSIZ];
    char           overw[KEYSIZ];
    char           cat[FLNMCATS][FLNAMESZ];
    char           path[GCSTRPTH];
    long           dlchge;
    long           kdlchge;
    long           numfiles;
    long           totfiles;
    short          royal;
    short          libs;
    long           maxfil;
    long           maxbyt;
    long           maxbup;
    char           primary[UIDSIZ];
    short          newfiles[ULDAYS];
    long           totbytes;
    unsigned short cluster;
};

struct flfile {
    char           libname[FLNAMESZ];
    char           filname[FLFILENM];
    char           udate[DATESZ];
    char           numdls[NUMSZ];
    char           fdate[DATESZ];
    long           siz;
    unsigned short tim;
    char           ulby[UIDSIZ];
    unsigned short utime;
    char           desc[DESCSIZ];
};

#define flf ((struct flfile *)(flfdat->data))

/* Data imports */
#ifdef __BUILDGALFIL
#define FILDATA extern
#else
#define FILDATA extern __declspec(dllimport)
#endif
FILDATA struct reserve *librsv;
FILDATA int chgabt;
FILDATA int numoflib;
FILDATA int longsrch;
FILDATA char *flsysop;
FILDATA DFAFILE *flkdat;
FILDATA DFAFILE *flfdat;

/* Function imports (thunked) */
void          dnlcount(char *libname, char *filname, long ct);
int           w2writ(char *grp, char *fil, int lkn);
int           w2read(char *grp, char *fil);
int           isflop(struct fllib *libptr);
long          dnlprc(long siz, struct fllib *libptr);
struct fllib *libfind(const char *libname);
struct fllib *liboff(int libnum);
void          addkw(const char *keyword, const char *filname, const char *libname);
void          chuldate(struct fllib *libptr, const char *date, int add);
int           haslibkey(struct fllib *libptr, char *keyname);
int           notapped(const char *udate);
char         *compkey(const char *libname, const char *filname);
int           okfname(const char *filename);
char         *ddat2srt(unsigned short dosDate);
char         *rcompkey(const char *libname, const char *filname);
void          setrsv(struct reserve *rsv);

#ifdef __cplusplus
}
#endif

#endif /* GALFIL_H */
