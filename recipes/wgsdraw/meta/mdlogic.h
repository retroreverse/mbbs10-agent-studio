/* mdlogic.h - Module header declarations for WGSDRAW (mdlogic.h). */
#ifndef WGSDRAW_MDLOGIC_H
#define WGSDRAW_MDLOGIC_H

#ifdef __cplusplus
extern "C" {
#endif

extern CHAR *scnbuf;
extern CHAR *tmpbuf;
extern CHAR *blobuf;
extern CHAR filnam[100];

extern INT mddone;
extern INT changed;
extern INT finalx, finaly;
extern INT finalc;
extern INT scropt;
extern INT savwcs;
extern INT lastx, lasty;
extern INT cur_x, cur_y;
extern INT cur_attr;
extern INT fksinu;
extern INT qrftog;
extern INT blinkm;
extern INT ylim;
extern INT kfromh;
extern INT insmod;
extern INT dlbidx;

struct marker {
    INT line;
    INT startx;
    INT endx;
    INT select;
};

extern struct marker *markers;
extern INT nmarks;

#define MARKCH 255
#define MXMARK 100

struct txtvar {
    INT line;
    INT startx;
    INT endx;
    INT attr;
    CHAR name[TVRSIZ];
    CHAR just;
    CHAR length;
};

extern struct txtvar *tvars;
extern INT nvars;

#define TVARCH 1
#define MXTXTV 256
#define MXRDLN 6

extern CHAR dlines[MXRDLN][80 * 2];
extern CHAR *justbl[];
extern CHAR justlt[];
extern CHAR *tryext[3][3];
extern INT tabtbl[10];
extern INT fkxtbl[10][10];
extern unsigned char scntbl[6][4000];

#define HLPSCN 0
#define COLSCN 1
#define INTSCN 2
#define MSCSCN 3
#define TXVSCN 4
#define ERRSCN 5

#define IBMFIL 0
#define ANSFIL 1
#define ASCFIL 2

#define ULX 0
#define ULY 0
#define LRX 79
#define LRY 24

#define hidecursor() locate(0, 25)

/* mdlogic_buf.c */
struct marker *kminxy(INT kx, INT ky);
struct txtvar *tvinxy(INT vx, INT vy);
VOID delkm(struct marker *mptr);
INT stoeol(INT lx, INT ly);
INT is80lin(INT line);
INT endscn(INT fromy);
CHAR *xlta2a(INT old, INT newval);
INT mdload(INT isbuff, CHAR *fnorbf);
INT dwaatr(INT catr, CHAR *stg);
VOID dwamov(CHAR *stg);
VOID ldabyt(INT c);
VOID clrfxyc(VOID);
VOID saveans(CHAR *savnam);
VOID fmttxv(CHAR *cptr, INT con);
VOID ptvons(struct txtvar *vptr);
VOID dsptvs(VOID);
GBOOL valfln(INT c, CHAR *stg);
VOID inlutl(INT iy);
VOID rmlutl(INT ry);
INT empton(INT ex, INT ey);
INT cbrkpt(INT max);
VOID shfllf(VOID);

/* mdlogic_edit.c */
VOID inimdl(VOID);
VOID mdesc(VOID);
INT xmdnow(VOID);
VOID mdmain(GBOOL accmrk, VOID (*xitrou)(INT c));
VOID shwqrf(VOID);
VOID hidqrf(VOID);
VOID updqrf(VOID);
VOID keymrk(VOID);
VOID addtxv(VOID);
VOID zaptxv(VOID);
VOID colbox(VOID);
VOID block(VOID);
VOID joilin(VOID);
VOID divlin(VOID);
VOID inslin(VOID);
VOID rmvlin(VOID);
VOID rstlin(VOID);
VOID withcs(VOID);
VOID cvt2asc(VOID);
VOID clrall(VOID);
VOID setfxyc(VOID);
VOID getload(VOID);
VOID rfrlin(VOID);
VOID rfrscn(VOID);
VOID adjbdr(VOID);
VOID shofxyc(VOID);
VOID shwkmk(VOID);
VOID intro(VOID);
VOID movcur(INT dx, INT dy);
VOID jmp2eol(VOID);
VOID putit(INT c);
VOID setbdr(INT color);
GBOOL blowoff(VOID);
VOID initWinHelp(const char *fname, ULONG id);
VOID closeWinHelp(VOID);

/* mdloff.c */
VOID mdmtdraw(CHAR *fpassd, INT shoid, VOID (*exirou)(INT c));
VOID exitmd(VOID);
VOID savemd(VOID);
INT needibm(VOID);
INT needans(VOID);
VOID savebin(CHAR *savnam);
VOID saveasc(CHAR *savnam);
INT getchq(VOID);

#ifdef __cplusplus
}
#endif

#endif
