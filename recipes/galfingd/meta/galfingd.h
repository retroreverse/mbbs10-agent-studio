/* galfingd.h - Public exported API and structure declarations for GALFINGD. */
//  Message-number definitions derived from "galfingd.msg"  

#define FNGDREG     1   /* show Registry of Users info? */
#define FNGDKEY     2   /* key required to be fingerable */
#define FNGDHIDE    3   /* key that hides a user from finger */
#define FNGDONL     5   /* provide Finger service? */
#define FNGDREJ     6   /* send reject message if offline? */
#define MAXFNGD     7   /* max simultaneous Finger connections */
#define AUDFNGD     8   /* audit successful requests? */
#define AUDFNGDE    9   /* audit invalid requests? */
#define FNGDPATC   10   /* inactivity timeout, seconds (0 = none) */
#define FNGDHDR    12   /* online list: header */
#define FNGDLIN    13   /* online list: one user line */
#define FNGDNONE   14   /* online list: "nobody online" */
#define FNGDFTR    15   /* online list: footer */
#define FNGDUHDR   16   /* user report: header */
#define FNGDUONL   17   /* user report: "online now" info */
#define FNGDUFTR   18   /* user report: footer */
#define FNGDUNOT   19   /* user report: no such (visible) user */
#define FNGDFOR    20   /* forwarding (user@host) refused */
#define BBSFULL    21   /* no TCP/IP channels free */
#define BBSSHUT    22   /* system not available */
#define FNGNOTON   23   /* Finger service disabled */
#define FNGDMANY   24   /* too many Finger connections */

#ifndef GALFINGD_H
#define GALFINGD_H

#define FNGPORT     79          /* Finger TCP port                      */
#define FNGNAME     "Finger"    /* server name (regtcpsvr, rejinc)      */
#define FNGBACKLOG  5           /* listen() backlog                     */

/* Per-channel data (vdaptr) for a Finger session */
struct fngdusr {
    int unum;                      /* next channel to list                 */
    int nusers;                    /* users listed so far                  */
    unsigned short sttime;         /* activity timer, 1/16 sec units       */
};

#define fngdptr ((struct fngdusr *)vdaptr)

extern void (*hdlfrq)(void);       /* Finger request handler vector        */
extern void (*usrrpt)(char *usrnam); /* per-user report vector            */

void init__galfingd(void);
void initwc__galfingd(void);

#endif
