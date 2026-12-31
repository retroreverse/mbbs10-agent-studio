/* wgsint.h - Public exported API and structure declarations for WGSINT. */
#ifndef WGSINT_H
#define WGSINT_H

#ifndef RC_INVOKED
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <direct.h>
#include <io.h>

#ifdef __cplusplus
extern "C" {
#endif
#endif /* !RC_INVOKED */

/* --- Resource IDs --- */
#define IDR_MAINFRAME       128
#define IDD_SUTL_DIALOG     102
#define IDD_CONFLICT        129
#define IDD_REGISTER        131
#define IDD_REQUIRES        134

#define IDC_PROGRESS1       1000
#define IDC_INTINFO         1001
#define IDC_CHOICE1         1002
#define IDC_CHOICE2         1003
#define IDC_CHOICE3         1004
#define IDC_CHOICE4         1005
#define IDC_CHOICE5         1006
#define IDC_OPT1            1007
#define IDC_OPT2            1008
#define IDC_OPT3            1009
#define IDC_OPT4            1010
#define IDC_EDIT1           1011
#define IDC_LIST1           1012
#define IDC_BCLOSE          1013

#ifndef RC_INVOKED
/* --- Common constants --- */
#define FNSIZE              13
#define MAXTFS              129
#define MAX_MODS            256

#ifndef _A_NORMAL
#define _A_NORMAL           0x00
#define _A_RDONLY           0x01
#define _A_HIDDEN           0x02
#define _A_SYSTEM           0x04
#define _A_VOLID            0x08
#define _A_SUBDIR           0x10
#define _A_ARCH             0x20
#endif

/* --- MFC 4.2 CWnd layout wrapper for WGSUTIL.dll wgsmsx() --- */
struct CWndMfc42 {
    void *vtable;
    char pad[0x18];
    HWND m_hWnd;
    char pad2[0x18];
    void *m_pCtrlSite;
};

/* --- Win32 find block (must match gcommlib / include/wgserver.h) --- */
struct ffblk {
    long           ff_reserved;
    long           ff_fsize;
    unsigned long  ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    char           ff_name[260];
};

typedef struct dfablk DFAFILE;

/* --- Module integration structures --- */
#define DNMSIZ      25
#define MNMSIZ      21
#define FNEXSZ      13
#define DELIMS      ", \t;"
#define MAXDLL      5
#define MAXMDF      5
#define ALLMDF      "Everyone"
#define MMMODN      "Menuing System"

#define UNCOND      0x01
#define INTERN      0x02
#define REQUIR      0x04
#define HASCLX      0x08
#define ISINRF      0x10
#define CSONLY      0x20
#define CSTART      0x40
#define HADIND      0x80

struct lingo {
    char name[32];
    char descr[80];
    char extans[16];
    char extasc[16];
    char extibm[16];
    char editor[32];
    char yesno[16];
};

struct moddat {
    char modnam[42];
    char mdfnam[FNSIZE];
    char devnam[DNMSIZ];
    char instal[FNSIZE];
    char usrtxt[FNEXSZ];
    char dllnam[MAXDLL][FNSIZE];
    char mdfreq[MAXMDF][FNSIZE];
    char mdfrep[MAXMDF][FNSIZE];
    char ineed[MAXMDF][FNSIZE];
    char needme[MAXMDF][FNSIZE];
    char defico[FNSIZE];
    int flags;
    int btrfls;
    int nrefs;
    struct lingo *lp;
    char *msgs;
    char *stfunc;
    char *clxexe;
    char *clxspt;
};

struct refstf {
    int nmods;
    struct ffblk fb;
};

/* --- GCOMMLIB.DLL imports --- */
void *alcmem(size_t n);
void *alczer(size_t n);
char *alcdup(const char *s);
void *alcrsz(void *p, size_t oldsz, size_t newsz);
void catastro(const char *fmt, ...);
char *stzcpy(char *dst, const char *src, size_t max);
int sameas(const char *s1, const char *s2);
int sameto(const char *pfx, const char *s);
int samein(const char *sub, const char *str);
char *skpwht(const char *s);
int rmvwht(char *s);
char *depad(char *s);
char *spr(const char *fmt, ...);
int fnd1st(struct ffblk *fb, const char *pattern, int attrib);
int fndnxt(struct ffblk *fb);
int isrunpgm(struct ffblk *fb, const char *name);

int tfsopn(const char *fname);
int tfsrdl(void);
void tfsabt(void);
int tfspfx(const char *prefix);
void tfsdpr(void);
#define TFSDUN 0
#define TFSBGN 1
#define TFSBOF 2
#define TFSLIN 3
#define TFSEOF 4
__declspec(dllimport) extern char tfsbuf[MAXTFS];
__declspec(dllimport) extern char *tfspst;
__declspec(dllimport) extern struct ffblk tfsfb;

DFAFILE *dfaOpen(const char *filnam, unsigned short maxlen, const char *owner);
void dfaClose(DFAFILE *dfap);
void dfaSetBlk(DFAFILE *dfap);
void dfaRstBlk(void);
int dfaAcqLock(void *recptr, const void *key, short keynum, unsigned short obtopt, unsigned short loktyp);
int dfaAcqNPLock(void *recptr, int chkcas, unsigned short anpopt, unsigned short loktyp);
void dfaUpdateV(void *recptr, unsigned short length);
void dfaInsertV(void *recptr, unsigned short length);
void dfaDelete(void);
unsigned short dfaLastLen(void);
void dfaStop(void);

#define dfaAcqEQ(r, k, n)   dfaAcqLock((r), (k), (n), 5, 0)
#define dfaAcqLO(r, n)      dfaAcqLock((r), NULL, (n), 12, 0)
#define dfaAcqNX(r)         dfaAcqNPLock((r), 1, 6, 0)

/* --- wgsint_btr.c (wgserv2.dat helpers) --- */
void opn_wgserv2(void);
void cls_wgserv2(void);
unsigned short get_wgserv2(const char *key, char *buf, unsigned short max_len);
unsigned short get_wgserv2_sub(const char *key, const char *subkey, char *buf, unsigned short max_len);
void put_wgserv2(const char *key, const char *val, unsigned short len);

/* --- External DLL imports --- */
extern short __cdecl CheckReg(short isService);

/* --- Global state --- */
extern HWND g_hMainDlg;
extern HWND g_hStatusText;
extern HWND g_hProgress1;
extern int g_isService;
extern int g_redo;
extern int g_btr_mode;
extern char g_req_missing[4096];
extern struct moddat *g_moddat;
extern int g_nmdfs;

/* --- Subsystem entry points --- */
int is_wg_active(int *is_svc_out);
void copyvirs(void);
void copyActivehVirs(const char *dirname);
void iconchek(void);
void iconrev(void);
int anychg(int update_ref);
void iniint(void);
void finint(void);
void wrtmjr(void);
void wrtact(void);
void regntxt(void);
int refsok(void);
void clrefs(void);
void ctrefs(void);
void set_status_text(const char *text);
void step_progress(void);
void set_progress_range(int lo, int hi);
int show_conflict_dialog(const char *mod1, const char *mdf1, const char *mod2, const char *mdf2,
                         char *new_name_out, size_t new_name_sz);
void show_requires_dialog(const char *missing_list);
void write_wgsint_ref(void);
void free_icon_list(void);
int is_wg_service(void);
int lng_load(const char *filename, const char *optname, char *out_buf, size_t out_sz);

#ifdef __cplusplus
}
#endif
#endif /* !RC_INVOKED */

#endif /* WGSINT_H */
