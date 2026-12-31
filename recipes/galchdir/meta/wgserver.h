/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define FA_DIREC 0x10               /* fndfile() attribute: directory       */

/* fndfile() search block (SDK: struct ffblk) */
struct fndfil {
    long handle;
    unsigned long ff_fsize;
    unsigned long ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char ff_name[260];
};

/*
 * Module interface block (MAJORBBS.H struct module), reduced to the one
 * field used here.  descrp[25] pads to 0x1C, followed by nine routine
 * pointers, so offset 0x3C is finrou, the system-shutdown routine.
 */
struct module {
    char pad_00[0x3C];             /* descrp .. dlarou (unused here)       */
    void (*finrou)(void);          /* finish-up (sys shutdown) routine     */
};

#define DLLIMP __declspec(dllimport)

DLLIMP extern char deldirerr[];    /* reason for last deldir() failure     */
DLLIMP extern long numbytp;        /* bytes counted by last cntdirs()      */
DLLIMP extern struct module **module;
DLLIMP extern int nterms;
DLLIMP extern int usrnum;
DLLIMP extern int *channel;        /* usrnum -> hardware channel number    */

short cntdirs(char *filespec);
long dskfre(char *path);
short isdir(char *path);
short fndfile(struct fndfil *ffb, char *filespec, int attr);
short deldir(char *path);
void *opnmsg(char *filename);
void clsmsg(void *msgfile);
long lngopt(int msgnum, long minval, long maxval);
char *stgopt(int msgnum);
void catastro(char *fmt, ...);
char *spr(char *fmt, ...);
int haskey(char *key);

#endif
