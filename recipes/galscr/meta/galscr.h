/* galscr.h - Public exported API and structure declarations for GALSCR. */
#ifndef GALSCR_H
#define GALSCR_H

#include <stdio.h>
#include "wgserver.h"

#define NUMWAT      8               /* max number of WATCHes                */
#define NUMLFS      (NUMWAT + 1)    /* look-for strings: WATCHes + WAITFOR  */
#define LFSSIZ      30              /* max length of a look-for string      */
#define LFLSIZ      30              /* max length of a WATCH label          */
#define LOGTFN      "SCR*.LOG"      /* temporary log file name template     */
#define MAXELN      21              /* max length of a screrr() message     */
#define WFOIDX      NUMWAT          /* look-for slot used by WAITFOR        */

#define SCFUSR      0x0001          /* flags: USER ON                       */
#define SCFTRC      0x0002          /* flags: TRACE ON                      */
#define SCFCIG      0x0004          /* flags: CASE IGNORE                   */

#define SCMSIZ      32              /* max length of a command word         */

#define CNTPSCR     0               /* pump result: continue the script     */
#define ENDPSCR     1               /* pump result: script ended            */
#define KILCHAN     2               /* pump result: kill the session too    */

/* State of a running script (one per session) */
struct scrinf {
    FILE *scrfp;                   /* script file (NULL = script over)     */
    /* output to server / client, device command, error report */
    void (*svrp)(struct scrinf *scrptr, unsigned int len, char *bytes);
    void (*clip)(struct scrinf *scrptr, unsigned int len, char *bytes);
    void (*devp)(struct scrinf *scrptr, char *stg);
    void (*admp)(struct scrinf *scrptr, char *stg);
    unsigned int lin;              /* current script line number           */
    char inplin[INPSIZ];           /* last line read from the script       */
    unsigned int tosecs;           /* TIMEOUT seconds (0 = none)           */
    unsigned long tostart;         /* when TIMEOUT started (hrtval)        */
    unsigned int pausecs;          /* PAUSE seconds (0 = none)             */
    unsigned long paustart;        /* when PAUSE started (hrtval)          */
    char lfstgs[NUMLFS][LFSSIZ];   /* look-for strings ("" = unused)       */
    int lfcnts[NUMLFS];            /* chars matched so far, per string     */
    char lflbls[NUMLFS][LFLSIZ];   /* WATCH labels                         */
    unsigned int flags;            /* SCFxxx                               */
    FILE *logfp;                   /* log file (NULL = not logging)        */
    char logpth[GCMAXPTH];         /* log file name                        */
    char logtmp[GCMAXPTH];         /* temporary log file name ("" = none)  */
    int chan;                      /* for the caller's use (e.g. usrnum)   */
    char spare[50];
};

extern int (*scrpvec)(struct scrinf *scrptr);

void init__galscr(void);
void initwc__galscr(void);
short begscr(struct scrinf *scrptr, char *scrfil,
             void (*svrp)(struct scrinf *scrptr, unsigned int len, char *bytes),
             void (*clip)(struct scrinf *scrptr, unsigned int len, char *bytes),
             void (*devp)(struct scrinf *scrptr, char *stg),
             void (*admp)(struct scrinf *scrptr, char *stg));
int pumpscr(struct scrinf *scrptr);
void scrinp(struct scrinf *scrptr, int len, char *inp);
short endscr(struct scrinf *scrptr);
void register_scrcmd(char *cmd, int (*crou)(struct scrinf *scrptr));
void screrr(struct scrinf *scrptr, char *errmsg);
short go2lbl(struct scrinf *scrptr, char *lbl);
void psnstg(char *stgptr);

#endif /* GALSCR_H */
