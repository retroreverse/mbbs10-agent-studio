/* galfil_int.h - Internal structs, globals, and private prototypes for GALFIL. */
#ifndef GALFIL_INT_H
#define GALFIL_INT_H

#define _CRT_SECURE_NO_WARNINGS
#ifndef _CRT_NONSTDC_NO_DEPRECATE
#define _CRT_NONSTDC_NO_DEPRECATE
#endif
#define BUILDING_GALFIL

#include <ctype.h>
#include <direct.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "wgserver.h"
#include "galgsbl.h"
#include "galfil.h"

/* Internal function declarations */
int amstub(const char *s1, const char *s2);
int tagusr(const char *s1, const char *s2);
int profane(const char *fname);
int libroom(struct lib *lp);
void chkjoin(void);
void entrdesc(void);
char *dat2srtu(int yr, int mo, int dy);
char *srt2datu(const char *s, int mode);
int addkwnow(void);
GBOOL psislibop(int usrno, const char *key);
void purgecpy(int full);
void regtvars(void);
GBOOL lsinp(void);
GBOOL lslon(void);
void lsclean(void);
void lsdel(char *uid);
void lsend(void);
void lshang(void);
void lssta(void);
void filread(int flag, const char *req);
void filwrite(const char *req, unsigned short flag, const char *arg);
void filxdone(void);
void filabort(void);
int readline(FILE *fp);
void zipline(const char *fname, short nlen, long usize, const char *meth,
             long csize, unsigned short date, unsigned short time,
             unsigned long crc, short tz);
int dizread(unsigned char *buf);
int fend(unsigned char *buf, long *pos, int *done, long len);
void flush(unsigned int n);
void init_galfiluz(void);
int openzip(void);
struct zip_local_hdr;
void zipext(int utype, unsigned char *buf, struct zip_local_hdr *lh);
int zpprfr(void);
void iniopts(void);
void init_cslib(void);
void libkick(void);
void countupl(void);
void cleanit(int flag);
int libchg(void);
void genlon(void);
void genhup(void);
void csunapan(void);
int cslibrsv(const char *lib, const char *fname);
int weirddir(const char *path);
void loadlibs(void);
void mopitup(void);
int dnlchg(long fsize, const char *lib);
int dnlsecl(long fsize, struct lib *lp);
const char *fzer(long kb);
const char *dnlmin(long bytes);
int uwaitcpy(int usrno);
int inpfunc(void);
void retmenu(int arg);
void buildview(int arg);
void rebuild(int arg);
void mainmenu(void);
void promptin(void);
int notify(int arg);
void csclean(int usrno);
int alrtag(const char *s1, const char *s2);
void notifu(void);
void deresume(void);
void marktags(void);
void checkoth(void);
int usrupd(void);
void inicount(const char *key);
int ulfileq(int mode);
int tryMove(void);
int wldgetag(void);
const char *protocol(void);
void dncfin(int ok, long bytes, struct lib *lp);
void rstcrd(void);
void retoin(void);
struct lib *chkfile(const char *lib, const char *fname, int *res);
void keywdaut(int taskid);
struct lib *nxtlib(void);
int srcincx(void);
void srcoff(void);
void ulcount(void);
int valpath(const char *path);
int zapcrd(int freeflag, long bytes, const char *lib);
int keywordy(void);
char *nextsrc(int flag);
void srcukey(const char *lib, const char *fname);
void rset(void);
int srcnext(void);
int srcgood(void);
int tshlist(int code);
void strcrep(char *s, char och, char nch);
void bubkwds(void);
char *wldstuff(char *buf);
int keyfig(void);
int keysin(int arg);
void bgnfiled(int mode);
void copyaut(int taskid);
void dsearch(int mode, int arg);
void fileditd(short flag);
void fileditp(int msgnum, int extra, int mode);
int fileditv(int fld, char *buf);
int isansiu(void);
int findbest(int arg);
void touch(const char *src, const char *dst);
void wipetag(void);
void srcinit(int mode, const char *s);
int kwdout(void);
void approve(const char *arg);
void cntview(void);
void copywait(void);
int csfbest(int mode, int val);
void cskwdins(void);
void csmcfile(void);
void csmvcpy(short ismove, const char *lib);
void cycsrch(void);
void delalib(void);
void delkwds(void);
struct lib *dirlib(int dir, const char *lib, short vis);
void dlerr(void);
void dlibrou(void);
void download(void);
void filfs(int arg);
void filibedt(int arg);
void filinfo(int arg);
void filjoin(int arg);
void finupl(void);
char *flfrsp(short from_flo, short with_desc);
short genchek(const char *op, short ro_err, short no_err);
int gotsrch(void);
short isok2ul(int flag);
void libedup(const char *lib, const char *line);
void maintit(void);
void moddesc(const char *arg);
void rendel(const char *arg);
void renkwds(void);
void reqcond(const char *arg);
void reqconf(const char *arg);
void reqconk(const char *arg);
void searchd(const char *arg, int flag);
void searchf(const char *arg, int flag);
void searchk(const char *arg, int flag);
void searchn(const char *arg, int flag);
void respcdfile(const char *path);
void sendjoin(void);
void sendres(const char *msg);
void srcsmake(void);
void updsuff(const char *arg);
void uplerror(void);
void viewcomp(void);
void viewtext(void);
GBOOL ccycidx(void);
GBOOL initsrc(void);
int fparsrch(const char *s);
void wrtfiled(const char *s);
int srch1(void);
int srch2(void);
int ucanmod(struct lib *lp, struct flfile *fp);
void unbreak(void);
void bgnlibed(void);
void capp(void);
void cautolog(void);
void cbigcpy(void);
void ccopying(void);
void cdellib(void);
void ctaglist(void);
void cfildel(void);
void cfilmova(void);
void clstcyc(void);
void csearch(void);
void cunapp(void);
void cwldsrch(void);
void cwldsys(void);
void cycinp(void);
void dlcant(void);
void doneLog(int flag);
char *dprfm(int msgnum);
int dupefile(void);
int getaufil(int mark, int unapp_mode);
void gosearch(void);
void iappmenu(char opt);
void iclibnam(const char *name);
void idelmenu(char opt);
void idoso(char msgnum);
void ienuadnm(const char *fname);
void imovmenu(char opt);
void imovpath(const char *libname);
char *isedtlib(void);
void iunapp(char opt);
void libeditd(short save);
void libeditp(int scrnum, int mode);
int libeditv(int fld, char *buf);
void listjoin(void);
void locsysfl(const char *fname);
void cdsptags(void);
void newpage(void);
void notidl(void);
void opmenu(void);
int oprmenu(void);
void retoinx(void);
int resetkey(const char *lib, const char *fname);
void retoinl(void);
void setbusy(void);
void statstrt(int arg);
void srcpaus(int arg);
void rstfsd(void);
int joinidx(const char *lib, int idx);
void clstags(void);
int curspos(int idx);
void dcurs(int arg);
int deparse(char *s);
void dispfhdr(int arg);
void dlcharge(long cost, struct lib *lp);
void dnlstart(int arg);
int dotags(int arg);
int editgo(const char *arg);
void exitview(void);
int fspex(const char *fname, const char *lib, int dl);
int ulstart(int mode);
void ibigcopy(char *arg);
int isellib(const char *lib);
int ientdl(char *arg);
int ientret(const char *arg);
int ientul(const char *arg);
int ifilist(const char *arg);
void iflblist(int ch);
void irename(const char *arg);
int idellibn(const char *arg);
int itagman(const char *arg);
int iviewasc(int ch);
const char *lrange(const char *s);
int lsmenu(void);
int keyin(const char *kw);
int maintainFile(void);
void setfull(int flag);
void prtbuild(int a, int b);
void removetg(int idx);
void retoin2(void);
int nlibtagd(void);
void srcdrec(void);
#ifndef GALFIL_STORAGE
extern int max_upload;
extern char shortname_buf[16];
extern char fullpath_buf[96];
extern int in_tshlist;
#endif
extern char lib_fsd_fields[];
extern char fil_fsd_fields[];
extern char lib_fsd_fmt[];
extern char fil_fsd_fmt[];
extern struct module galfil_module;
extern int dpkfda_tbl[22][4];

const char *tvbyto(void);
const char *tvbytt(void);
const char *tvbytu(void);
const char *tvcomeff(void);
const char *tvctim(void);
const char *tvctiml(void);
const char *tvdesc(void);
const char *tvdesc0(void);
const char *tvdesc1(void);
const char *tvdesc2(void);
const char *tvdesc3(void);
const char *tvdesc4(void);
const char *tvdnlmin(void);
const char *tvfapp(void);
const char *tvfdate(void);
const char *tvfdatel(void);
const char *tvfdates(void);
const char *tvfilt(void);
const char *tvflib(void);
const char *tvfname(void);
const char *tvfnum(void);
const char *tvfsize(void);
const char *tvfsizek(void);
const char *tvftimes(void);
const char *tvfulby(void);
const char *tvinit(void);
const char *tvmisc(void);
const char *tvname(void);
const char *tvtagk(void);
const char *tvtags(void);
const char *tvtshmsg(void);
const char *tvudate(void);
const char *tvudatel(void);

#ifndef GALFIL_STORAGE
extern int kwaut;
extern int stplist;
extern int defslib;
extern int sel_slib;
extern int defallib;
extern int pfnceil;
extern int vdd;
extern char *nonkwds2;
extern void *inp_state;
extern FILE *maint_dstfp;
extern FILE *maint_srcfp;
extern FILE *copy_dstfp;
extern FILE *copy_srcfp;
extern void *srcharr;
extern void *srcpool;
extern void *lcsarr_aux;
extern void *lcsarr;
#endif
struct xlibinfo {
  long totfiles;
  unsigned short addtoday;
  unsigned short addweek;
  long maxfil;
  long maxbyt;
  long maxbup;
  char data[600];
};
#ifndef GALFIL_STORAGE
extern int ulday_count[7];
extern char count_lib[16];
#endif
extern short kick_pending;
#ifndef GALFIL_STORAGE
extern char mv_fname[16];
extern char mv_dstlib[16];
extern char mv_srclib[16];
extern int srcu_idx;
extern void *srcu;
extern int cur_line;
extern char srch_key[32];
#endif
extern char galfil_modname[12];
extern int zip_border[19];
extern unsigned short zip_cplens[31];
extern unsigned short zip_cplext[31];
extern unsigned short zip_cpdist[30];
extern unsigned short zip_cpdext[30];
extern unsigned short zip_mask_bits[17];
extern const char *zip_methods[];

struct ftu_hdr {
    char pad00[0xc];
    int cnt;
};
struct user_f44 {
    char pad00[0x60];
    short flags;
};
struct user_hdr {
    char pad00[0x0c];
    int cps;
    int state;
    char pad14[4];
    int substt;
    int pstate;
    char pad20[0x24];
    struct user_f44 *f44;
};
struct usr_hdr {
    char pad00[0x0c];
    int cps;
};
struct srch_join {
    int count;
    int cur;
    char *a1;
    char *a2;
    int f10;
    char *a3;
};

#endif /* GALFIL_INT_H */
