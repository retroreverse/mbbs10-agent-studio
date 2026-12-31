/* galfmah.h - Public exported API and structure declarations for GALFMAH. */
#ifndef FMAH_DEFS
#define FMAH_DEFS
//  Message-number definitions derived from "galfmah.msg"  

#define ROOTNAME    1
#define TIMSLC      2
#define IMGPATH     3
#define GRPMT       4
#define GRPFOR      5
#define GRPBLANK    6
#define GRPTRUNK    7
#define GRPBRNCH    8
#define GRPLEAF     9
#define GRPMTALT   10
#define GRPFOALT   11
#define GRPBLALT   12
#define GRPTRALT   13
#define GRPBRALT   14
#define GRPLEALT   15
#define PRECODE    16
#define MIDCODE    17
#define POSTCODE   18
#define ERRKEY     19
#define ERRACC     20
#define ERRUNK     21
#define GENAME     22
#define GENOPAR    23
#define GEDUP      24
#define GE2DEEP    25
#define GE2MANY    26
#define GENOTMT    27
#define GEFGONE    28
#define GE2MNYF    29
#define FENAME     30
#define FEFOROP    31
#define FEMSGLIF   32
#define FECCR      33
#define FECHGWM    34
#define FECHGRM    35
#define FECHGWA    36
#define FECHGRA    37
#define FECHGWAK   38
#define FECHGRAK   39
#define FEPFNLVL   40
#define FEACCLVL   41
#define FEECHO     42
#define FEUSE      43
#define FEDUP      44
#define FENFIL     45
#define FE2MANY    46
#define FENOFID    47
#define FENOMEM    48
#define FEFILPTH   49
#define FEDFT      50

#define fmahTreeCfg treePictures
#define fmahForumLock forumLock
#define fmahAgent fmAgent
#define fmahSynthesis fmSynthesis
#define fmahStaticFile synSendFile
#define fmahGroupList synGrpList
#define fmahGroupBase synGroupURL
#define fmahGroupForm synGrpGetMgr
#define fmahGroupAction synGrpSetMgr
#define fmahCreateGroup synGrpSetCrt
#define fmahModifyGroup synGrpSetMod
#define fmahDeleteGroup synGrpSetDel
#define fmahGroupForumList synGrpForList
#define fmahAllForumsForGroup synGrpForAll
#define fmahGrpForums synGrpForSel
#define fmahForumList synForList
#define fmahForumAction synForSetMgr
#define fmahCreateForumForm synForGetCrt
#define fmahCreateForum synForSetCrt
#define fmahModifyForumForm synForGetMod
#define fmahModifyForum synForSetMod
#define fmahDeleteForumForm synForGetDel
#define fmahDeleteForum synForSetDel
#define fmahNotFound synBadRequest
#define fmahTimeStampTvb fmTimeStampTxv
#define fmahNumTvb fmIntTxv
#define fmahStrTvb fmHTMLTxv
#define fmahUrlTvb fmURLTxv
#define fmahDateTvb fmDateTxv
#define fmahTimeTvb fmTimeTxv
#define fmahTvbBase fmTextVar
#define fmahDynTvb fmEncodedTxv
#define fmahSelectedTvb fmSelectTxv

#endif

#ifdef FMAH_DATE_PACK
#pragma pack(push,1)
class fmahDateTvb:public fmahTvbBase {
  public:char buf[11];
  fmahDateTvb(const char*nm):fmahTvbBase(nm) {
  }
  virtual void set(const char*s) {
  }
  void setDate(unsigned short v);
};
class fmahTimeTvb:public fmahTvbBase {
  public:char buf[9];
  fmahTimeTvb(const char*nm):fmahTvbBase(nm) {
  }
  virtual void set(const char*s) {
  }
  void setTime(unsigned short v);
};
#pragma pack(pop)
#endif
