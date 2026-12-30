/*
 * galvdir.h -- Virtual Directory API (GALVDIR.DLL) for GALFTPD.DLL
 *
 * All GALVDIR.DLL functions appear in GALFTPD.DLL's THUNKS table and must
 * be declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef GALVDIR_H
#define GALVDIR_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define VDIREXP
#ifndef VDIREXPV
#define VDIREXPV extern __declspec(dllimport)
#endif

#define VDRFNAME    (8 + 1 + 3)
#define VDRPFIX     60
#define VDRFSPEC    (VDRPFIX + VDRFNAME)

#define DOSSL       '\\'
#define UNIXSL      '/'

/* VDIR file seeking flags */
#define VDSAWE      0x0001
#define VDSASD      0x0002
#define VDSWLD      0x0004
#define VDSITW      0x0008

/* VDIR file information type codes */
#define VDFDSC      0
#define VDFWHO      1
#define VDFGRP      2

/* VDIR directory information type codes */
#define VDDNAM      101
#define VDDDSC      102

/* Virtual Directory privilege flags */
#define VDPEXIS     0x01
#define VDPVSBL     0x02
#define VDPREAD     0x04
#define VDPWRIT     0x08

#define MAXROOM     0xFFFFFFFFUL

struct vdirsvc {
    struct vdirsvc *next;
    char *dirpfx;
    int (*vdsdir)(void);
    int (*vds1st)(char *fspec);
    int (*vdsnxt)(void);
    char *(*vdsinf)(int type);
    char *(*vdspth)(void);
    void (*vdsrcd)(int nml, long numbyt);
    int (*vdslog)(char *desc);
    int (*vdsdel)(void);
    int (*vdsrnm)(char *newnam);
    int (*vdsmkd)(void);
    int (*vdsrmd)(void);
    int credat;
    int cretim;
};

struct vdirscb {
    char curdir[VDRPFIX + 1];
    char trgdir[VDRPFIX + 1];
    long curnum;
    long trgnum;
    struct vdirsvc *cursvc;
    struct vdirsvc *trgsvc;
    struct ffblk fb;
    union {
        struct vdirsvc *ll;
        int misc;
    } j;
    char flags;
};

/* Exported globals */
VDIREXPV struct vdirsvc *vdshead;
VDIREXPV struct vdirsvc  vdirroot;
VDIREXPV int             vdircase;
VDIREXPV char           *osvkey;
VDIREXPV char           *osgkey;
VDIREXPV char           *ospkey;
VDIREXPV char           *libkey;
VDIREXPV struct vdirsvc  vdirlib;
VDIREXPV char           *ospath;
VDIREXPV struct vdirsvc  vdiros;

VDIREXPV struct vdirscb *vdirscb;
VDIREXPV int             vdflags;
VDIREXPV int             vdirbad;
VDIREXPV unsigned long   vdirroom;

/* Exported API routines (thunked) */
VDIREXP void  init__galvdir(void);
VDIREXP void  initwc__galvdir(void);

VDIREXP void  regvds(struct vdirsvc *vds);
VDIREXP int   vdsdir(char *dir);
VDIREXP int   vds1st(char *fspec, int flags);
VDIREXP int   vdsnxt(void);
VDIREXP char *vdsinf(int type);
VDIREXP char *vdspth(void);
VDIREXP void  vdsrcd(int nml, long numbyt);
VDIREXP int   vdslog(char *desc);
VDIREXP int   vdsdel(void);
VDIREXP int   vdsrnm(char *newnam);
VDIREXP int   vdsmkd(void);
VDIREXP int   vdsrmd(void);

VDIREXP char *samsls(char *stg, char slash);
VDIREXP char *direduce(char *stg);
VDIREXP char *caseset(char *pth);
VDIREXP char *autwex(char *fspec);

#ifdef __cplusplus
}
#endif

#endif /* GALVDIR_H */
