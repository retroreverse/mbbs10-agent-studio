/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MNMSIZ
#define MNMSIZ 25
#endif

struct datstm {
    unsigned short (*snkwin)(struct datstm *dsp);
    void (*hrsone)(struct datstm *dsp, char byte);
    unsigned short (*moveit)(struct datstm *dsp, char *srcloc, unsigned short nwant);
    void (*didmov)(struct datstm *dsp, unsigned short nactual);
    char *snkloc;
    unsigned short snkmax;
    unsigned short flags;
};

struct bufstm {
    struct datstm datstm;
    char *buffer;
    unsigned int bufsiz;
    unsigned int bufcnt;
};

#pragma pack(push, 4)
struct module {
    char descrp[MNMSIZ];
    int (*lonrou)(void);
    int (*sttrou)(void);
    void (*stsrou)(void);
    int (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *);
    void (*finrou)(void);
};
#pragma pack(pop)

/* WGSERVER.EXE [DATA] imports */
extern __declspec(dllimport) struct module **module;
extern __declspec(dllimport) void *mjrmb;
extern __declspec(dllimport) void (*loncdi)(void);
extern __declspec(dllimport) void (*hdlrst)(void);
extern __declspec(dllimport) char grtype[];
extern __declspec(dllimport) int *grpnum;
extern __declspec(dllimport) char *grtsub[];
extern __declspec(dllimport) int usrnum;
extern __declspec(dllimport) char *usaptr;
extern __declspec(dllimport) void (*syscyc)(void);

/* WGSERVER.EXE thunked function imports */
void shocst(const char *brief, const char *detail, ...);
void setmbk(void *mbk);
short sameas(const char *stg1, const char *stg2);
int numopt(int msgnum, int floor, int ceiling);
unsigned short swbufs(struct datstm *dsp);
void hobufs(struct datstm *dsp, char byte);
void dmbufs(struct datstm *dsp, unsigned short nactual);
void catastro(const char *string, ...);
char *rawmsg(int msgnum);
void bbsdsc(int chn);
int bbscon(int chn);
void *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
void stlcpy(char *dst, const char *src, int maxlen);
void *alcmem(unsigned int size);
short ynopt(int msgnum);
int tokopt(int msgnum, ...);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
