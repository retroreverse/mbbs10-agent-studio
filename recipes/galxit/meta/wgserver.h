/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define MNMSIZ  25                 /* module name size (MAJORBBS.H)        */
#define WSGCSU  0x01000000L        /* usrptr->flags: user was C/S client   */
                                   /*   (now in ASCII/terminal mode)       */
#define RELOG   241                /* btuinj() re-log-in pseudo-status     */

/* From WGSMAJOR.MSG / wgsmajor.h (RLGKEY=403 matches wgsmajor.h; RUSXIT* / SEEYA are 551..554 in galxit.dll) */
#define RLGKEY  403                /* key required to re-logon at logoff   */
#define RUSXITN 551                /* "Are you sure (Y/N)?"                */
#define RUSXITL 552                /* "Are you sure (Y/N, or R to re-logon)?" */
#define RUSXITC 553                /* C/S user: "return to C/S mode (Y/N)?" */
#define SEEYA   554                /* "Ok, thanks for calling..." goodbye  */

/* Leading portion of the per-channel user record (MAJORBBS.H struct user) */
struct user {
    unsigned long flags;           /* runtime flags (WSGCSU, ...)          */
    unsigned long tckrst;
    unsigned long tckonl;
    long baud;
    int usrcls;
    int *keys;
    int state;                     /* current module (state) number        */
    int substt;                    /* module-private sub-state             */
};

/* Module interface block (MAJORBBS.H struct module) */
struct module {
    char descrp[MNMSIZ];
    short (*lonrou)(void);
    short (*sttrou)(void);
    void (*stsrou)(void);
    short (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *uid);
    void (*finrou)(void);
};

#define DLLIMP __declspec(dllimport)

DLLIMP extern int usrnum;
DLLIMP extern struct user *usrptr;
DLLIMP extern void *mjrmb;
DLLIMP extern char *margv[];
DLLIMP extern int margc;

void dfsthn(void);
void setmbk(void *mb);
char *stzcpy(char *dst, const char *src, unsigned int num);
void outprf(int unum);
void prfmsg(int msgnum, ...);
char lingyn(char c);
char *gmdnam(const char *mdfnam);
int hasmkey(int mnum);
int register_module(struct module *mod);
void byenow(int msgnum, ...);
void bgnlof(void);
void gcs2cs(void);

#endif
