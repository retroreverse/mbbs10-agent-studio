/* httpup.h - Active HTML HTTP multipart file upload helper declarations. */
#ifndef HTTPUP_H
#define HTTPUP_H

#include <stdio.h>
#include "galacth.h"

void __httpup();

class httpUpload {
public:
    short dosNames;             /* 0004 */
    char dosFilename[0x105];    /* 0006 */
    long lenBody;               /* 010C */
    long bytesRead;             /* 0110 */
    char buf[0x4000];           /* 0114 */
    char rawBuf[0x4000];        /* 4114 */
    long bufLen;                /* 8114 */
    long bufPos;                /* 8118 */
    char boundary[0x400];       /* 811C */
    char lineBuf[0x400];        /* 851C */
    int state;                  /* 891C */
    long linePos;               /* 8920 */
    char filename[0x20A];       /* 8924 */
    char libname[0x105];    /* 8B2E */
    char description[0x400];        /* 8C33 */
    short isFile;               /* 9034 */
    short isDescription;        /* 9036 */
    short isLibname;            /* 9038 */
    FILE *extFile;              /* 903C */
    long matchIdx;              /* 9040 */
    long boundaryLen;           /* 9044 */
    char writeBuf[0x1000];      /* 9048 */
    long writeBufLen;           /* A048 */
    acthSession *sess;          /* A04C */
    long bytesWritten;          /* A050 */
    unsigned int echoLen;               /* A054 */
    unsigned int echoPos;               /* A058 */
    short ownFile;              /* A05C */
    short stripCrLf;            /* A05E */
    char dir[0x105];            /* A060 */

    httpUpload(acthSession *s, const char *updir, short dos);
    virtual ~httpUpload();
    virtual short openFile();
    virtual short writeFile(const char *data, int len);
    virtual short closeFile();

    void init(const char *updir);
    short setFile(FILE *f);
    void setStripCrLf(short flag);
    int process(short echo);
    short getBoundary();
    void parseData();
    void parseHeaderLine(const char *line);
    void setFilename(const char *fn);
    void parseContentDisp(const char *hdr, char *nameBuf, char *fnBuf);
    void extractAttrVal(const char *src, char *dst);
    void makeFilename(const char *src, char *dst);
    short matchBoundary(char c);
    short bufferWrite(const char *data, int len);
    void trimWhite(char *s);
    void appendChar(char *buf, char c, int maxsiz);
    int nextChar();
    void unreadChar(char c);
    void unreadData(const char *data, int len);
    void flushWriteBuf();
    void setState(int st);
    const char *getFilename();
    const char *getDosFilename();
    long getBytesWritten();
    const char *getLibname();
    const char *getDir();
    const char *getDescription();
    void cleanLibname();
    void cleanDescription();
    void cleanField(char *s);
    short isIE3Form();
    short getDirCopy(char *d, int maxsiz);
    int findUploadedFile(struct fndfil *ff);
    int hasUpload();
};

#endif /* HTTPUP_H */
