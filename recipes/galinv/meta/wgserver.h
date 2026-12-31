/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#define ACTUSR 6                   /* usrcls: logged on and active        */
#define INVISB 0x00004000L         /* flags: user is "invisible" to others */

/* Leading portion of the per-channel user record (MAJORBBS.H struct user) */
struct user {
    unsigned long flags;           /* runtime flags (INVISB, ...)          */
    unsigned long tckrst;
    unsigned long tckonl;
    long baud;
    int usrcls;                    /* user class (ACTUSR, ...)             */
    int *keys;
    int state;
    int substt;
};

#define DLLIMP __declspec(dllimport)

DLLIMP extern int nterms;
DLLIMP extern void (*tlcInvisRou)(int unum); /* tele invisible-change notify hook */

void rtkick(int delay, void (*dstrou)(void));
void *alczer(unsigned int nbytes);
void galfree(void *ptr);
void hook_shutdown(void (*finrou)(void));
struct user *usroff(int unum);

#endif
