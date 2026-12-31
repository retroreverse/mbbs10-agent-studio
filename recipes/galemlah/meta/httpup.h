/* httpup.h - Active HTML HTTP multipart file upload helper declarations. */
#ifndef HTTPUP_H
#define HTTPUP_H

#include <stdio.h>
#include "wgserver.h"
#include "galacth.h"

class httpup {
public:
    short dosName;              /* 0004 */
    char origName[0x105];       /* 0006 */
    long bodyLen;               /* 010C */
    long bodyRead;              /* 0110 */
    char buf1[0x4000];          /* 0114 */
    char buf2[0x4000];          /* 4114 */
    int bufLen;                 /* 8114 */
    int bufPos;                 /* 8118 */
    char boundary[0x400];       /* 811C */
    char lineBuf[0x400];        /* 851C */
    int state;                  /* 891C */
    int linePos;                /* 8920 */
    char fileName[0x105];       /* 8924 */
    char pad_8A29[0x105];       /* 8A29 */
    char libName[0x105];        /* 8B2E */
    char desc[0x400];           /* 8C33 */
    short inFile;               /* 9034 */
    short inDesc;               /* 9036 */
    short inLib;                /* 9038 */
    FILE *fp;                   /* 903C */
    int boundIdx;               /* 9040 */
    int boundLen;               /* 9044 */
    char outBuf[0x1000];        /* 9048 */
    int outPos;                 /* A048 */
    acthSession *sess;          /* A04C */
    unsigned long bytesWritten; /* A050 */
    unsigned int echoLen;                /* A054 */
    unsigned int echoPos;                /* A058 */
    short autoClose;            /* A05C */
    short stripCrLf;            /* A05E */
    char uploadDir[0x105];      /* A060 */

    httpup(acthSession *s, const char *dir = NULL, short dosFlag = 1);
    virtual ~httpup();
    void init(const char *dir);
    short setFile(FILE *f);
    void setStripCrLf(short flag);
    int process(short echo = 0);
    short parseBoundary();
    void parse();
    void parseHeaderLine(const char *line);
    void setFileName(const char *fn);
    void parseContentDisp(const char *s, char *name, char *val);
    void extractParam(const char *s, char *dst);
    void cleanFileName(const char *src, char *dst);
    short matchBoundary(char c);
    short writeData(const char *buf, int len);
    virtual short openOutput();
    virtual short writeOutput(const char *buf, int len);
    void trim(char *s);
    void appendChar(char *dst, char c, int maxLen);
    int nextChar();
    void pushBackChar(char c);
    void pushBack(const char *buf, int len);
    virtual short closeOutput();
    void flushOut();
    void setState(int s);
    const char *getFileName();
    const char *getOrigName();
    unsigned long getBytesWritten();
    const char *getDesc();
    const char *getUploadDir();
    const char *getLibName();
    void cleanDesc();
    void cleanLibName();
    void cleanString(char *s);
    short isMsie3UrlEncoded();
    short setUploadDir(char *dst, int maxLen);
    int findUploadedFile(struct fnddat *fd);
    short hasUpload();
};

void __httpup();

#endif /* HTTPUP_H */
