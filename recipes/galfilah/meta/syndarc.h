/* syndarc.h - Module header declarations for GALFILAH (syndarc.h). */
#ifndef SYNDARC_H
#define SYNDARC_H

#include "galfilah_int.h"
#include "filtvb.h"

class synArchiveDetail : public filSynthesis {
public:
    struct lib tmplib;              /* 44C..69F */
    struct flfileRec tmpfile;       /* 6A0..A7B */
    struct ffblk fb;                /* A7C..B8B */
    char fB8C[0x98];                /* B8C..C23 */
    string sC24;                    /* C24 */
    bool fC28;                      /* C28 */
    char padC29[3];                 /* C29 */
    char *fC2C;                       /* C2C */
    char *fC30[8];                /* C30..C4F */
    int fC50;                       /* C50 */
    int fC54;                       /* C54 */
    bool fC58;                      /* C58 */
    char padC59[3];                 /* C59 */

    synArchiveDetail(acthSession *sess, bool anon, int argIdx);
    virtual ~synArchiveDetail();
    virtual short proceed();
    virtual short step();

    void closeArchive();
    void splitRow();
    void setRow();
    bool findFile(const char *fname, bool checkDisk);
    int getErrMsgNum();
}; /* 0xC5C bytes */

class synSetPrefs : public filSynthesis {
public:
    void parseOverride(const char *list);
    bool hasOverride;               /* 44C */
    bool f44D;
    string prefLib;
    int libOrder, fileOrder, searchType;
    bool changeFrames, changeLib, changeLibOrder, changeFileOrder, changeSearch;
    void save();                /* 44D..467 */

    synSetPrefs(acthSession *sess, bool anon, int argIdx);
    virtual ~synSetPrefs();
    virtual short proceed();
    virtual short step();

    int getErrMsgNum();
}; /* 0x468 bytes */

class synFileUp : public filSynthesis {
public:
    struct flfileRec f44C;
    struct lib *lp;
    string library, original, file, reserved, description;
    int mode;
    bool overwrite, cancelled, held;
    string tempName, tempPath;
    ofstream *dest;
    istream *source;
    char buffer[2048];
    struct ffblk fb;
    bool writing, complete, pending;
    string message;
    bool fileExists(const char *name);
    bool duplicate(const char *name);
    bool haveSpace();
    bool readBlock();
    void keepAlive();
    bool beginUpload();
    bool stageFile();
    void closeCopy();
    bool getFilename();
    bool allowOverwrite();
    bool checkOwner();
    void removeRecord();
    void removeKeyword();
    void indexFile(const char *lib, const char *name, const char *desc);
    char *approvalDate(struct lib *lp);
    void releaseUpload();               /* 44C..116F */

    synFileUp(acthSession *sess, bool anon, int argIdx);
    virtual ~synFileUp();
    virtual short proceed();
    virtual short step();

    int getErrMsgNum();
}; /* 0x1170 bytes */

class synFileDwn : public filSynthesis {
public:
    int f44C;
    char key[0x98];
    struct flfileRec record;
    struct lib tmplib;
    string file, library, path;
    int sending, cost;
    long size;
    char uploader[30];
    bool findFile();
    bool checkCost();
    void sendHeaders();
    void finish(bool success);
    virtual void abort();               /* 44C..B4F */

    synFileDwn(acthSession *sess, bool anon, int argIdx);
    virtual ~synFileDwn();
    virtual short proceed();
    virtual short step();

    int getErrMsgNum();
}; /* 0xB50 bytes */

#endif /* SYNDARC_H */
