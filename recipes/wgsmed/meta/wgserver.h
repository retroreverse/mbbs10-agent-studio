/*
 * wgserver.h -- WGSERVER.EXE ordinal imports used by WGSMED.DLL.
 *
 * All imported functions appear in WGSMED.DLL's THUNKS table, so they are
 * declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

struct mnubb_s {
    unsigned char pad00[0x8C];
    struct mnurec *rec;      /* 0x8C */
};

struct fndblk {
    unsigned char rsv0[12];  /* 0x00 */
    unsigned short ftime;    /* 0x0C */
    unsigned short fdate;    /* 0x0E */
    char name[260];          /* 0x10 */
};

struct fda_item {
    short type;
    short flags;
    int size;
    int offset;
    void *ptr;
};

struct agent_info {
    char name[12];
    void (*req_fn)(int, const char *);
    void (*fin_fn)(const char *, int, void *);
    void (*abort_fn)(void);
    void (*fin2_fn)(void);
};

/*--- WGSERVER.EXE [DATA] imports ----------------------------------------*/

#ifndef WGSERVER_INTERNAL
extern __declspec(dllimport) struct mnubb_s *mnubb;
extern __declspec(dllimport) char *vdatmp;
extern __declspec(dllimport) int usrnum;
#else
extern struct mnubb_s *mnubb;
extern char *vdatmp;
extern int usrnum;
#endif

/*--- WGSERVER.EXE thunked function imports ------------------------------*/

short fnd1st(struct fndblk *fb, const char *pattern, int attr);
short fndnxt(struct fndblk *fb);
void dfaSetBlk(void *blk);
short dfaGetLock(void *dst, const char *key, int a, int b, int c);
short dfaAcqLock(void *dst, const char *key, int a, int b, int c);
unsigned long dfaAbs(void);
void dfaGetAbsLock(void *dst, unsigned long abspos, int a, int b);
void dfaUpdateV(void *rec, unsigned short size);
void dfaInsert(int a);
void dfaDelete(void);
double d2vdat(unsigned short t, unsigned short d);
char *firstwd(const char *s);
short istxvc(int c);
short sameas(const char *s1, const char *s2);
short sameto(const char *s1, const char *s2);
char *spr(const char *fmt, ...);
char *stzcpy(char *dst, const char *src, int maxlen);
char *skpwht(const char *s);
char *skpwrd(const char *s);
void depad(char *s);
void shocst(const char *brief, const char *detail, ...);
void unpack(void *rec);
void repack(void *rec);
short iswrite(void);
void ok2write(const char *path);
void cycleme(void (*fn)(void));
void rsp2read(const void *a, unsigned short b, const void *data, void *fda);
void rsp2write(int ok, int b, const char *msg, void *fda);
short stdchk(const char *s);
void rejectreq(void);
char *cnvs2d(const char *s);
void cnvd2s(const char *s, char *out);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
