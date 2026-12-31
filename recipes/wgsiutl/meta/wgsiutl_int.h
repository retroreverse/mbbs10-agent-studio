/* wgsiutl_int.h - Internal structs, globals, and private prototypes for WGSIUTL. */
#ifndef WGSIUTL_INT_H
#define WGSIUTL_INT_H

#include "wgsiutl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef __cplusplus
extern "C" {
#endif

/* String & phase helpers (strphase.cpp) */
short sameas(const char *s1, const char *s2);            /* s_9140 */
short samein(const char *sub, const char *str);          /* s_9184 */
short sameend(const char *str, const char *suf);         /* s_91D4 */
short sameto(const char *pfx, const char *str);          /* s_921C */
char *skpspc(const char *s);                             /* s_925C */
char *skpwht(const char *s);                             /* s_926C */
char *skp2sp(const char *s);                             /* s_9288 */
char *spr(const char *fmt, ...);                         /* s_92A0 */
int chrin(const char *s, char c);                        /* s_92F4 */
char *movcpy(char *dst, const char *src, int maxlen);    /* s_9320 */
char *movcat(char *dst, const char *src, int maxlen);    /* s_9352 */
void movstg(char *dst, const char *src);                 /* s_937C */
int trmlen(const char *s);                               /* s_939C */
char *strxcpy(char *dst, const char *src, int maxlen);   /* s_93D0 */
char *strxcat(char *dst, const char *src, int maxlen);   /* s_940C */

/* CvtData helpers (cvtdata.cpp) */
struct FDA;
int cvtData(void *dst, const void *src, int len, struct FDA *fda, int srcFlags, int dstFlags, int chan);
int cvtDataIP(void *buf, int len, struct FDA *fda, int srcFlags, int dstFlags, int chan);
int cvtp2u(void *dst, const void *src, int len, struct FDA *fda, int xflags, int chan, int *out_dst_used, int *out_align, short *out_unbounded);
int cvtu2p(void *dst, const void *src, int len, struct FDA *fda, int xflags, int chan, int *out_src_used, int *out_align);
char *alcstg(const char *s);                             /* s_58C8 */
void *alcmem(size_t size);                               /* s_58F4 */
void *realcmem(void *old, size_t oldsz, size_t newsz);   /* s_5914 */
void *alczmem(size_t size);                              /* s_5958 */
void *wgs_malloc(size_t size);                           /* s_7F0C */
void wgs_free(void *ptr);                                /* s_7F75 */
/* Memory & pointer helpers (memutil.cpp) */
void wgs_sleep(DWORD ms);                                /* s_8008 */
size_t chk_ptr_read(const void *ptr, size_t len);        /* s_8018 */
short chk_str_ptr(const char *s);                        /* s_8064 */
short chk_code_ptr(const void *p);                       /* s_8096 */
short chk_rw_ptr(void *p);                               /* s_80D6 */
size_t chk_vmem(const void *ptr);                        /* s_8124 */
char *nth_field(const char *s, int n, const char *delim);/* s_8164 */
char *nth_line(const char *s, int n);                    /* s_826E */
int count_fields(const char *s, const char *delim);      /* s_8286 */
int count_lines(const char *s);                          /* s_82C0 */
int wgs_getch(void);                               /* s_82D8 */
char *trim_both(char *s);                                /* s_82EC */

/* Lingo helpers (lingo.cpp) */
struct LingoInfo;
void inilingo(void);                                     /* s_8343 */
void parse_yes_no(struct LingoInfo *info, char *line);   /* s_853E */
void alloc_languages(void);                              /* s_85CC */
int find_lingo(const char *name);                        /* s_85E1 */
int find_lingo_ext(int idx, const char *base);           /* s_8640 */

/* TFScan & Phase helpers (strphase.cpp) */
int tfs_open(const char *path);                          /* s_9434 */
int tfs_next(void);                                      /* s_952E */
short tfs_match(const char *key);                        /* s_9630 */
void tfs_shift(void);                                    /* s_9682 */
void tfs_close(void);                                    /* s_9696 */
char *trmstg(char *s);                                   /* s_96B4 */

/* Catastro helpers (catastro.cpp) */
void catastro(const char *fmt, ...);                     /* s_96CC */
void out_of_mem(void);                                   /* s_974D */
void cat_abort(void);                                    /* s_981B */
void cat_enter(void);                                    /* s_984E */
void cat_exit_cleanup(void);                             /* s_98D4 */
void cat_report(short is_fatal, const char *msg);        /* s_991E */
void cat_draw_box(short is_fatal);                       /* s_99D5 */

/* Console helpers (console.cpp) */
void con_gotoxy(int x, int y);                           /* s_9FC1 */
void con_cursor_mode(int mode);                          /* s_9FFB */
void con_setcursor(int mode);                            /* s_A041 */
int con_wherex(void);                                    /* s_A0F6 */
int con_wherey(void);                                    /* s_A101 */
void con_textattr(int attr);                             /* s_A10D */
int con_printf(const char *fmt, ...);                    /* s_A230 */
void con_window(int a, int b, int c, int d, int e, int f); /* s_9EF1 */
void hw_gotoxy(unsigned short pos);                     /* s_A28B */
unsigned short hw_wherexy(void);                        /* s_A2D0 */
void con_putchar(char c);                                /* s_AA08 */
short caninstall_check(void);                            /* s_B1AA */
short set_event_dacl(HANDLE h);                          /* s_B3C8 */
short write_exception_report(CONTEXT *ctx, const char *msg, void *addr, const char *fname); /* s_B809 */

/* Date/time helpers (dateutil.cpp) */
short is_digits(const char *s);                          /* s_597C */
void strip_comments(char *line);                            /* s_647C */
unsigned short get_cur_date(void);                                     /* s_64A8 */
unsigned short get_cur_dow(void);                                      /* s_64E4 */
unsigned short get_cur_time(void);                                     /* s_650A */
char *get_date_str(unsigned short d);                                  /* s_6546 */
char *get_time_str(unsigned short t);                                  /* s_65BA */
void parse_date_str(const char *s, int *yr, int *mo, int *dy); /* s_6703 */
void parse_time_str(const char *s, int *hr, int *mn, int *sc); /* s_6806 */
int pack_date_str(const char *s);                           /* s_68BE */
int pack_time_str(const char *s);                           /* s_6915 */
int count_mult_between(int lo, int hi, int step);           /* s_696B */
int years_to_days(int y1, int y2);                          /* s_69A1 */
int days_between(int y1, int m1, int d1, int y2, int m2, int d2); /* s_6A2A */
void add_days_to_date(int days, int *yr, int *mo, int *dy); /* s_6B14 */
int dos_date_to_days(unsigned short dosdate);               /* s_6BDC */
unsigned short days_to_dos_date(unsigned short days);       /* s_6C17 */
char *format_date(int y, int m, int d, char *buf, int maxlen, int fmt, char sep); /* s_6C69 */
char *format_time(int h, int m, int s, char *buf, int maxlen, int fmt); /* s_6DFE */
int is_valid_date(int y, int m, int d);                     /* s_709E */
int is_valid_time(int h, int m, int s);                     /* s_70E5 */
int days_in_month(int m, int y);                            /* s_7173 */
int read_cstr(char *buf, int maxlen, FILE *fp);             /* s_7E30 */
const char *find_last_str(const char *sub, const char *s);  /* s_7E80 */
char *get_phase_str(void);                               /* s_5A50 */
/* MsgRead helpers (msgread.cpp) */
struct MsgBlock;
int find_lingo_sub(int idx, const char *sub);            /* s_86A5 */
void set_fb_lang(int lang);                              /* s_8705 */
int next_fb_lang(void);                                  /* s_871A */
void set_msgbuf_size(int sz);                            /* s_878E */
struct MsgBlock *inimsg(const char *fname);              /* s_87D5 */
int seek_msg(int msgnum);                                /* s_8AB5 */
char *getmsg(int msgnum);                                /* s_8C2F */
void clsmsg(struct MsgBlock *mb);                        /* s_8CAD */
void push_mbk(struct MsgBlock *mb);                      /* s_8D15 */
void pop_mbk(void);                                      /* s_8D4F */
long lngopt(int msgnum, long minval, long maxval);       /* s_8D6E */
unsigned short hexopt(int msgnum, long minval, long maxval); /* s_8DE3 */
int numopt(int msgnum, int minval, int maxval);          /* s_8E55 */
short ynopt(int msgnum);                                   /* s_8E6B */
int chropt(int msgnum);                                  /* s_8EBB */
char *stgopt(int msgnum);                                /* s_8ED3 */
char *patopt(int msgnum);                                /* s_8F04 */
int tokopt(int msgnum, ...);                             /* s_8F7D */
char *get_msg_loc(void);                                 /* s_8FCB */

/* Misc helpers from other TUs */
char *stgfnam(int flag, char *path, char *ext, int maxext); /* s_20CC */
short wgs_findfirst(void *fb, const char *path, int attr);  /* s_28C7 */
short wgs_findnext(void *fb);                               /* s_28E5 */
short is_dir_sep(char c);                                   /* s_30DB */
short is_digits(const char *s);                          /* s_597C */
void strip_comments(char *line);                            /* s_647C */
int read_cstr(char *buf, int maxlen, FILE *fp);             /* s_7E30 */

/* MsgFile editor helpers (msgmrg.cpp) */
  struct MsgFile {
    FILE*fp;
    unsigned int nopts;
    unsigned int nlangs;
    struct MsgOpt* *opts;
    short dirty;
    unsigned int cur_opt;
    FILE*tmpfp;
    short has_group;
    char*group_str;
    char filename[64];
    char*lang_header;
    short fatal_on_err;
  };
struct MsgFile *openmsg_file(const char *path, short fatal_on_err); /* s_3CAC */
char *get_msg_cmt(struct MsgFile *mf, int idx);              /* s_4464 */
int find_msg_opt_idx(struct MsgFile *mf, const char *name);  /* s_4502 */
char get_msg_opt_type(struct MsgFile *mf, int idx);          /* s_4580 */
char *get_msg_help(struct MsgFile *mf, int idx);             /* s_459D */
int find_msg_opt(struct MsgFile *mf, const char *name);      /* s_4638 */
char *get_msg_val_str(struct MsgFile *mf, int idx);          /* s_464B */
char *get_msg_text_lang(struct MsgFile *mf, int idx, int lang); /* s_47C7 */
char *get_msg_desc_lang(struct MsgFile *mf, int idx, int lang); /* s_48DD */
char *get_msg_enum_list(struct MsgFile *mf, int idx);        /* s_49FD */
char *get_msg_hinge(struct MsgFile *mf, int idx);            /* s_4B55 */
void set_msg_opt_val(struct MsgFile *mf, int idx, int lang, const char *val); /* s_4C67 */
short close_msg_file(struct MsgFile *mf);                    /* s_4D44 */
short validate_msg_opt_default(struct MsgFile *mf, int idx); /* s_531A */
short validate_msg_opt(struct MsgFile *mf, int idx, const char *hinge); /* s_5332 */

/* File helpers (fileutil.cpp) */
char *uniqfnam_int(short cat_on_fail, char *path);           /* s_2E31 */
short copy_files(const char *src, const char *dst, short del_src); /* s_3590 */
short copy_single_file(const char *src, const char *dst);    /* s_3604 */
short deldir(const char *dir);                               /* s_2BEB */
void get_file_dostime(const char *path, unsigned short *ftime, unsigned short *fdate); /* s_278B */
void dir_stats(char *spec);                                  /* s_2513 */
void dir_tree_stats(char *spec);                             /* s_2597 */

/* Update / Merge / Activation helpers (wgsupd.cpp) */
int mergemsg_int(short fatal, const char *f1, const char *f2, const char *f3, short unused); /* s_563 */
int updatemdf_int(short fatal, const char *f1, const char *f2, const char *f3); /* s_1018 */
void freeupdmem_int(void);                                   /* s_1222 */
short vldactcod_int(const char *code);                       /* s_190B */
int patchGSBL_int(const char *code);                         /* s_1919 */
extern char *upd_err_buf;
const char *get_upd_err_txt(void);                           /* upderrtxt helper */

/* Exception helpers (excep.cpp) */
struct ServerInfo;
void get_server_info(struct ServerInfo *si);             /* s_CAE0 */
short is_rw_ptr_len(void *ptr, int len);                 /* s_CC3A */
int chk_rw_ptr_len(void *ptr, int len);                  /* s_CC6F */
short is_valid_str(const char *s);                       /* s_CC9E */
void copy_crlf(char *dst, const char *src, int maxlen);  /* s_CCBC */
void find_nearest_exports(DWORD addr, char *names, DWORD *addrs); /* s_CCF3 */
short get_pe_exports(DWORD base, DWORD **funcs, WORD **ords, DWORD **names, int *nfuncs, int *nnames); /* s_CEA5 */
short is_win_nt(void);                                   /* s_CF40 */

#ifdef __cplusplus
}
#endif

#endif /* WGSIUTL_INT_H */
