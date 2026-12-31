/* galflmah_int.h - Internal structs, globals, and private prototypes for GALFLMAH. */
#ifndef GALFLMAH_INT_H
#define GALFLMAH_INT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <strstrea.h>
#include <cstring.h>

#include "wgserver.h"
#include "galfil.h"
#include "galacth.h"
#include "galgsbl.h"
#include "galflmah.h"
#include "enctvb.h"

extern HMCVFILE flmanMsg;
extern char *hlmankey;
extern int timslc;

typedef class libraryAPI libapi;
typedef class libManVar flmanTvb;
typedef class libManSynthesis libSynthesis;
typedef class libManAgent flmanAgent;
typedef class libDelSynthesis ldelSynthesis;
typedef class libEditSynthesis leditSynthesis;
typedef class fileEditSynthesis feditSynthesis;
typedef struct libdisk lib;

class library : public lib {
public:
    int cycstate;               /* 3E4 */
    string ldescStr;       /* 3E8 */
    char curfile[13];           /* 3EC..3F8 */
    struct ffblk ff;            /* 3F9..508 */
    char loggedFname[13];       /* 509..515 */
    short logState;             /* 516 */
    string srcPath;        /* 518 */
    string dstPath;        /* 51C */
    string libPathStr;     /* 520 */
    char tmpPath[261];          /* 524..628 */
    FILE *srcFp;                /* 62C */
    FILE *dstFp;                /* 630 */

    library();
    library(const char *name);
    ~library();

    bool load();
    bool remove();
    bool exists();
    bool create();
    bool save();
    int nextFile();
    const char *getLongDesc();
    bool setLongDesc(const char *desc);
    short getUlCnt(short day);
    short totalUlCnt();
    bool lock(int *slot);
    void unlock();
    struct libdisk *find();
    int logFiles(const char *uploader, char **outFname, bool approve, const char *path);
    void logFile(const char *uploader, char **outFname, bool approve);
    const char *getPath();
};

class file : public flfile {
public:
    char keyLib[9];             /* 3DC..3E4 */
    char keyFname[13];          /* 3E5..3F1 */
    short state;                /* 3F2..3F3 */
    int w2slot;                 /* 3F4..3F7 */
    int lockSlot;               /* 3F8..3FB */
    char newFname[13];          /* 3FC..408 */
    char pad409;                /* 409 */
    short flags;                /* 40A..40B */

    file();
    file(const char *lib, const char *fn);
    ~file();

    bool lock(int *slot);
    void unlock();
    bool exists();
    bool approve(unsigned short dt = 0);
    bool unapprove();
    bool insert(bool approve);
    bool unlog();
    bool insertRec();
    bool updateRec();
    void setDesc(const char *d);
    bool delKeywords(const char *fn);
    void addKeywords(const char *fn);
    int renameStep();
    int saveStep();
    bool deleteRec();
    void unlinkFile();
    void renameFile(const char *oldFn, const char *newFn);
    int deleteFile();
    void makeKey();
    void setNewName(const char *fn);
    bool isValidName();
};

class libraryAPI {
public:
    struct libdisk *lp;
    libraryAPI();
    ~libraryAPI();

    bool outOfLibs();
    bool makeDir(const char *path);
    bool isValidName(const char *name, const char *uid);
    bool libExists(const char *name);
    struct libdisk *nextJoinable(const char *libname, const char *afterLib);
    struct libdisk *nextJoined(const char *libname, const char *afterLib);
};

class libManVar {
public:
    int _pad[2];
    libManVar();
    ~libManVar();

    void setLib(library *lp);
    void setFile(file *fp);
    void setDefaults();
    void clearAll();
};

class libManSynthesis : public acthSynthesis {
public:
    acthUserID *user;           /* 0010 */
    dnfHandler *handler;        /* 0014 */
    flmanTvb *tvb;              /* 0018 */
    libapi *api;                /* 001C */
    char buf[0x4000];           /* 0020..401F */
    timer tmr;                  /* 4020..402B */
    int paramIdx;               /* 402C..402F */
    short state;                /* 4030..4031 */
    string errMsg;         /* 4032..4035 */
    bool hasErr;                /* 4036 */
    char pad4037;               /* 4037 */
    library *lib;               /* 4038 */
    file *fil;                  /* 403C */

    libManSynthesis(acthSession *s);
    virtual ~libManSynthesis();
    virtual int proceed();
    virtual int step();

    int setupTvb();
    void updateTvbHandler();
    int init();
    void setHandler(dnfMap *map);
    bool hasAccess();
    bool isLibOp();
    bool isSysop();
    void setError(int code);
    void setErrorMsg(int msgnum, const char *p1 = NULL, const char *p2 = NULL);
    void updateErrTvb();
    bool getLibParam(bool required = false);
};

class joinSynthesis : public libSynthesis {
public:
    library *joinLib;           /* 4040 */
    const char *curLibName;     /* 4044 */
    char curLibBuf[10];         /* 4048..4051 */
    short rowCnt;               /* 4052 */
    bool tableDone;             /* 4054 */
    bool isUnjoin;              /* 4055 */

    joinSynthesis(acthSession *s);
    virtual ~joinSynthesis();
    virtual int proceed();
    virtual int step();
    void setNotFoundErr(const char *libname);
};

class logSynthesis : public libSynthesis {
public:
    char *loggedFname;          /* 4040 */
    bool tableDone;             /* 4044 */
    char pad4045;               /* 4045 */
    short rowCnt;               /* 4046 */
    string logPath;        /* 4048 */

    logSynthesis(acthSession *s);
    virtual ~logSynthesis();
    virtual int proceed();
    virtual int step();
};

class libDelSynthesis : public libSynthesis {
public:
    libDelSynthesis(acthSession *s);
    virtual ~libDelSynthesis();
    virtual int proceed();
};

class libEditSynthesis : public libSynthesis {
public:
    libEditSynthesis(acthSession *s);
    virtual ~libEditSynthesis();
    virtual int proceed();

    bool saveLib();
    bool parseShortDesc();
    bool parseLongDesc();
    bool parseAltPath();
    bool parseFlags();
    bool parseRoyalty();
    bool parseMaxFiles();
    bool parseMaxBytes();
    bool parseMaxUpload();
    bool parseDnlChargeFile();
    bool parseDnlChargeK();
    bool parseLibOp();
    bool parseKeys();
    bool parseKeyParam(const char *paramName, char *dst);
};

class fileEditSynthesis : public libSynthesis {
public:
    bool renamed;               /* 4040 */
    char pad4041;               /* 4041 */
    short nparams;              /* 4042 */
    short curParam;             /* 4044 */

    fileEditSynthesis(acthSession *s);
    virtual ~fileEditSynthesis();
    virtual int proceed();

    bool getFileParam(bool fromParam);
    bool parseRename();
    bool parseUploader();
    bool parseDownloads();
    bool parseDateAdded();
    bool parseTimeAdded();
    bool parseDesc();
    bool hasFileParam();
};

class libManAgent : public acthAgent {
public:
    libManAgent();
    virtual ~libManAgent();
    virtual acthSynthesis *synthesize(acthSession *sess);
};

#endif /* GALFLMAH_INT_H */
