/* vdirpriv.h - Module header declarations for GALVDIR (vdirpriv.h). */
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NONSTDC_NO_DEPRECATE
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <direct.h>
#include <io.h>
#include <stddef.h>
#define __BUILDVDIR
#include "galvdir.h"
#include "galfil.h"
int roodir(void);
int roo1st(char*fspec);
int roonxt(void);
int dirspec(char*dir);
__declspec(noinline)int subtrg(char*dir, char*pfx);
int svchance(struct vdirsvc*svc, char*dir);
int libdir(void);
int lib1st(char*fspec);
int libnxt(void);
char*libinf(int type);
char*libpth(void);
void librcd(int nml, long numbyt);
int liblog(char*desc);
int libdel(void);
int librnm(char*newnam);
__declspec(noinline)void delfile(void);
__declspec(noinline)int libfile(void);
int libwrap(int found);
char*libpthutl(char*fname);
__declspec(noinline)short canosget(void);
__declspec(noinline)short canosput(void);
__declspec(noinline)short canosvis(void);
int dosdir(void);
int dos1st(char*fspec);
int dosnxt(void);
char*dosinf(int type);
char*dospth(void);
int doslog(char*desc);
int dosdel(void);
int dosrnm(char*newnam);
int dosmkd(void);
int dosrmd(void);
int dpwrap(int found);
__declspec(noinline)char*ospthutl(char*fname);
