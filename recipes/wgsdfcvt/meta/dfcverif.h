/* dfcverif.h -- Conversion template verification definitions */

#ifndef __DFCVERIF_H
#define __DFCVERIF_H

#include "dfcapi2.h"

#define DFCBUFSIZ        2000
#define DFC_PLATFORMS    2
#define DFC_REMARK       ';'
#define CNV_TYPES        7

#define DFC_SUCCESS           0
#define DFC_NOFILE            1
#define DFC_FILEOPEN          2
#define DFC_ENDOFFILE         3
#define DFC_BUFFERSIZE        4
#define DFC_TWODESCRIPTIONS   5
#define DFC_TWOCUSTOMCONVERTS 6
#define DFC_TWODEVELOPERS     7
#define DFC_NOBEGINFILE       8
#define DFC_UNKNOWNTEXT       9
#define DFC_CUSTOMNOTFOUND    10
#define DFC_BEGINARGS         11
#define DFC_INVALIDPLATFORM   12
#define DFC_INVALIDFILENAME   13
#define DFC_INVALIDFILEFORMAT 14
#define DFC_INVALIDFIELDNAME  15
#define DFC_FIELDNAMEEXISTS   16
#define DFC_INVALIDTYPE       17
#define DFC_INVALIDPARAMATER  18
#define DFC_TYPEDEFINED       19
#define DFC_PARAMBEFORETYPE   20
#define DFC_ELEMENTSDEFINED   21
#define DFC_INVALIDELEMENTS   22
#define DFC_NOENDSTRUCTURE    23
#define DFC_NODESCRIPTION     24
#define DFC_NODEVELOPER       25
#define DFC_NULLFILE          26
#define DFC_NULLSTRUCT        27
#define DFC_NOTYPEDEFINED     28
#define DFC_INITIALIZED       29
#define DFC_JUSTIFYTRUNCATE   30
#define DFC_TRUNCATESET       31
#define DFC_JUSTIFYSET        32
#define DFC_UNKNOWNJUSTIFY    33
#define DFC_UNKNOWNTRUNCATE   34
#define DFC_PADBEFOREJUSTIFY  35
#define DFC_INVALIDPADVALUE   36
#define DFC_VARIABLE_LAST     37
#define DFC_VARIABLE_STRUCT   38
#define DFC_TWOMODULENAMES    39

#define DFCFIELD_VARIABLE       1
#define DFCFIELD_TRUNCATE_RIGHT 2
#define DFCFIELD_TRUNCATE_LEFT  4
#define DFCFIELD_JUSTIFY_LEFT   8
#define DFCFIELD_JUSTIFY_RIGHT  16

typedef struct tagDFCFIELDINFO {
    CHAR Name[DFC_NAMSIZ];
    INT Flags;
    LONG MaxElems;
    CHAR Pad;
} DFCFIELDINFO, *pDFCFIELDINFO;

typedef struct tagDFCCVTFILE {
    CHAR File[GCMAXPTH];
    CHAR *Description;
    CHAR *Developer;
    CHAR *CustomProgram;
    CHAR *ModuleName;
    pDFCLIST fillst;
    GBOOL Generic;
} DFCCVTFILE, *pDFCCVTFILE;

extern DFCCVTFILE cf;
extern INT LinesRead;
extern CHAR dfcbuf[DFCBUFSIZ];

pDFCFIELDINFO dfcGetFieldInfo(INT Platform, const CHAR *FileName, const CHAR *ItemName);
CHAR *dfcErrorStg(INT err);
INT dfcVerifyFile(const CHAR *File);
VOID dfcVerifyFree(VOID);

#endif
